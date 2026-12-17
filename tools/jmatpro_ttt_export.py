#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""Экспорт конфигов JMatPro 7 для TTT/CCT (волна 27-Г).

Читает сырые ``tttconfig.def``, ``ttpconfig.def``, ``tcconfig.def`` из
установленного JMatPro 7 и пишет детерминированные JSON в
``configs/jmatpro_ttt/``.  Никаких значений не придумывает: все числа
конфигов переносятся как строки (и как float, где это число), строки и
номера строк сохраняются для аудита.

Дополнительно пишет ``steel_model.json`` — числовые константы модели
Киркалди, извлечённые статически из ``hslattt.exe`` (Ghidra 12.2 через REA
6.9.0, 17.12.2026).  Это НЕ сырой конфиг JMatPro, а транскрипт констант
бинарника с адресами.

Запуск из корня рабочего дерева:
    python -B -X utf8 tools/jmatpro_ttt_export.py
    python -B -X utf8 tools/jmatpro_ttt_export.py --source-dir D:\\JMatPro7\\configs
"""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT_DEFAULT = ROOT / "configs" / "jmatpro_ttt"
BIN_DEFAULT = Path(r"D:\JMatPro7")

EXPORTER_VERSION = "1.0"
ATTRIBUTION = (
    "JMatPro 7, Sente Software Ltd. (configs/tttconfig.def, "
    "configs/ttpconfig.def, configs/tcconfig.def, hslattt.exe). The right "
    "holder allowed use of the data in ThermoGar with attribution in the "
    "user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, section 3). "
    "Configuration values are copied unchanged from the JMatPro 7 files; "
    "the hslattt.exe constants are transcribed from static analysis "
    "(Ghidra 12.2)."
)
ATTRIBUTION_RU = (
    "JMatPro 7, Sente Software Ltd. (configs/tttconfig.def, "
    "configs/ttpconfig.def, configs/tcconfig.def, hslattt.exe). "
    "Правообладатель разрешил использование данных в ThermoGar с "
    "атрибуцией в руководстве пользователя (JMatPro Reverse, "
    "PERENOS_FUNKCIONALA.md, §3). Значения конфигов перенесены без "
    "изменений; константы hslattt.exe — транскрипт статического анализа "
    "(Ghidra 12.2)."
)

TTT_PARAM_FIELDS = (
    "n", "Nv", "theta", "k", "alpha", "L0", "DG", "IFE",
)
TTT_RECORD_RE = re.compile(r"^\[([^\]]+)\]\s*=\s*(.*)$")


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _num_or_none(text: str):
    try:
        value = float(text)
    except (TypeError, ValueError):
        return None
    if math.isnan(value) or math.isinf(value):
        return None
    return value


def parse_def(path: Path) -> dict:
    """Разобрать ``[key]=value``-файл JMatPro, сохранив комментарии и строки."""
    raw = path.read_bytes()
    text = raw.decode("utf-8")
    entries = []
    comments = []
    blank = 0
    lines = text.splitlines()
    for lineno, line in enumerate(lines, 1):
        stripped = line.strip()
        if not stripped:
            blank += 1
            continue
        if stripped.startswith("#"):
            comments.append({"line": lineno, "text": stripped})
            continue
        match = TTT_RECORD_RE.match(stripped)
        if not match:
            raise ValueError(f"{path.name}:{lineno}: не разобрана строка {line!r}")
        key, value = match.group(1), match.group(2).strip()
        if "," in key:
            area, param = key.split(",", 1)
            has_comma = True
        else:
            area, param, has_comma = None, None, False
        entries.append({
            "line": lineno,
            "key": key,
            "value": value,
            "value_float": _num_or_none(value),
            "raw": stripped,
            "has_comma": has_comma,
            "area": area,
            "param": param,
        })
    return {
        "source": {
            "file": path.name,
            "bytes": len(raw),
            "sha256": sha256_bytes(raw),
            "lines": len(lines),
        },
        "entry_count": len(entries),
        "comment_count": len(comments),
        "blank_count": blank,
        "comments": comments,
        "entries": entries,
    }


def _split_model_param(param: str):
    """``SIGMA-Nv`` → (``SIGMA``, ``Nv``); ``Name-1``/``nCalc`` — служебные."""
    for field in TTT_PARAM_FIELDS:
        suffix = "-" + field
        if param.endswith(suffix) and len(param) > len(suffix):
            return param[: -len(suffix)], field
    return None, None


def structure_ttt(parsed: dict) -> dict:
    """Сгруппировать записи tttconfig/ttpconfig по сплаву, фазе и модели.

    Имена полей — ровно из файла.  ``nCalc``/``Name-i``/``IFE`` фазы
    остаются в ``phase_level``; индивидуальные модели получают поля из
    записей с префиксом имени модели (для одиночной модели префикс может
    совпадать с базой фазы).
    """
    entries = parsed["entries"]
    alloys: dict[str, dict] = {}
    order: list[str] = []
    for entry in entries:
        area = entry["area"]
        if area is None:
            continue
        if area not in alloys:
            alloys[area] = {
                "nPhases": None,
                "phases": [],
                "phase_bases": [],
                "models": {},
                "phase_level": {},
                "entry_count": 0,
            }
            order.append(area)
        alloys[area]["entry_count"] += 1

    # Первый проход: nPhases и список фаз.
    for entry in entries:
        area, param = entry["area"], entry["param"]
        if area is None:
            continue
        if param == "nPhases":
            alloys[area]["nPhases"] = int(float(entry["value"]))
        elif param == "Ph" or re.fullmatch(r"Ph-\d+", param or ""):
            alloys[area]["phases"].append({
                "key": param, "value": entry["value"], "line": entry["line"],
            })

    # Второй проход: базы фаз (nCalc) и имена моделей (Name-i).
    base_names: dict[str, list[str]] = {}
    ncalc: dict[str, dict[str, int]] = {}
    for entry in entries:
        area, param = entry["area"], entry["param"]
        if area is None or param is None:
            continue
        match = re.match(r"^(.*)-nCalc$", param)
        if match:
            base = match.group(1)
            ncalc.setdefault(area, {})[base] = int(float(entry["value"]))
            base_names.setdefault(area, [])
            if base not in base_names[area]:
                base_names[area].append(base)
    for area in order:
        alloys[area]["phase_bases"] = list(base_names.get(area, []))

    # Имена моделей: Name-1..nCalc.
    model_names: dict[tuple[str, str], list[str]] = {}
    for area in order:
        for base, n_calc in ncalc.get(area, {}).items():
            names = []
            for i in range(1, n_calc + 1):
                wanted = f"{base}-Name-{i}"
                found = next(
                    (e["value"] for e in entries
                     if e["area"] == area and e["param"] == wanted), None)
                names.append(found if found is not None else base)
            model_names[(area, base)] = names

    # Третий проход: поля моделей.
    for entry in entries:
        area, param = entry["area"], entry["param"]
        if area is None or param is None:
            continue
        match = re.match(r"^(.*)-Name-(\d+)$", param)
        if match:
            base, idx = match.group(1), int(match.group(2))
            if base in ncalc.get(area, {}):
                models = alloys[area]["models"]
                names = model_names[(area, base)]
                name = names[idx - 1]
                block = models.setdefault(name, {"base_phase": base})
                block[f"Name-{idx}"] = entry["value"]
                block.setdefault("_source_lines", {})[f"Name-{idx}"] = entry["line"]
            continue
        match = re.match(r"^(.*)-nCalc$", param)
        if match:
            base = match.group(1)
            alloys[area]["phase_level"].setdefault(base, {})["nCalc"] = {
                "value": entry["value"], "float": entry["value_float"],
                "line": entry["line"],
            }
            continue
        prefix, field = _split_model_param(param)
        if prefix is None:
            continue
        # Найти владельца: имя модели или (для одиночной модели) базу фазы.
        owner = None
        for base, names in model_names.items():
            if base[0] != area:
                continue
            if prefix in names:
                owner = prefix
                break
        if owner is None and prefix in ncalc.get(area, {}) and ncalc[area][prefix] == 1:
            owner = model_names[(area, prefix)][0]
        if owner is None:
            # IFE фазы (ttpconfig: M(C,N)-IFE) — кладём в phase_level.
            if prefix in ncalc.get(area, {}):
                alloys[area]["phase_level"].setdefault(prefix, {})[field] = {
                    "value": entry["value"], "float": entry["value_float"],
                    "line": entry["line"],
                }
            continue
        if field in ("nCalc",):
            continue
        block = alloys[area]["models"].setdefault(owner, {"base_phase": prefix})
        block[field] = entry["value_float"]
        block.setdefault("_raw", {})[field] = entry["value"]
        block.setdefault("_source_lines", {})[field] = entry["line"]

    # Добавить имена моделей даже без полей (на случай отсутствия).
    for area in order:
        for base, names in model_names.items():
            if base[0] != area:
                continue
            for i, name in enumerate(names, 1):
                block = alloys[area]["models"].setdefault(
                    name, {"base_phase": base})
                block.setdefault(f"Name-{i}", name)
    return {"alloy_order": order, "alloys": alloys}


def counts_ttt(structured: dict) -> dict:
    models = sum(len(a["models"]) for a in structured["alloys"].values())
    return {
        "alloys": len(structured["alloys"]),
        "phases_declared": sum(
            len(a["phases"]) for a in structured["alloys"].values()),
        "models": models,
    }


def write_json(path: Path, payload: dict) -> None:
    text = json.dumps(payload, ensure_ascii=False, indent=1) + "\n"
    path.write_text(text, encoding="utf-8", newline="\n")


def steel_model() -> dict:
    """Константы steel TTT/CCT, статически извлечённые из hslattt.exe.

    Адреса — виртуальные адреса PE (база 0x400000), как их показывает
    Ghidra/REA.  Все literals — из .rdata/.data бинарника; формулы —
    из декомпиляции и проверены эмуляцией x87 (Unicorn).
    """
    return {
        "schema": "thermogar-jmatpro-ttt-steel-model-1",
        "attribution": ATTRIBUTION,
        "title_ru": (
            "Модель TTT/CCT сталей JMatPro 7 (hslattt.exe): Киркалди F/P/B, "
            "Ms, Bs, правило аддитивности CCT"
        ),
        "binary": {
            "file": "hslattt.exe",
            "origin": "D:\\JMatPro7\\hslattt.exe",
            "bytes": 1427083,
            "sha256": "295c111c72ef09c03efa5de2516d03290db350ed5dcf96b6607b608f93f85625",
            "format": "PE32 x86, MinGW GCC 3.4.5, COFF-символы и x87",
            "analysis": "REA 6.9.0 + Ghidra 12.2 + Unicorn (x87), 17.12.2026",
        },
        "addresses": {
            "calculateTTT": "0x402ac4",
            "calculateCCT": "0x404718",
            "calculateDiffusionF": "0x407512",
            "calculateDiffusionP": "0x40770e",
            "calculateDiffusionB": "0x407820",
            "calculateErrFunc": "0x4078a8",
            "calculateEta": "0x4078f4",
            "calculateRate": "0x407982",
            "calculateMs_string": "0x40903e",
            "calculateMs_string_double": "0x409b40",
            "calculateMs_batch": "0x4099d4",
            "IntegralCalc": "0x40739c",
            "IntegralCalcF": "0x407456",
            "timeCalc": "0x407846",
            "dLinInter": "0x40df9e",
            "_main": "0x401396",
        },
        "units": {
            "temperature": "K",
            "composition": "weight percent (B, C, Co, Cr, Cu, Mn, Mo, N, Ni, Si, V, W, Al, Nb, O, Ta, Ti; Fe is balance and is not read by hslattt.exe)",
            "time": "s",
            "energy": "J/mol (Q in cal/mol * 4.1868)",
        },
        "gas_constant_J_per_mol_K": 8.3144,
        "beta": 0.25,
        "integration": {
            "IntegralCalc_steps": 100000,
            "IntegralCalcF_steps": 10000,
            "note": "right-endpoint rectangles; x_i = i*step для IntegralCalc, x_i=start+i*step для IntegralCalcF",
        },
        "time_calc": {
            "formula": "a*b / (c*d * e**f * 2**((g-1.0)*0.5))",
            "grain_exponent_scale": 0.5,
            "note": "g — глобальная __Grain из входного файла hslattt; это НЕ обязательно ASTM N: бинарь использует 2^((g-1)/2)",
        },
        "diffusion": {
            "ferrite": {
                "formula": "exp(((-23500 - extra) - (1-p5/10)*7500)*4.1868/(R*T))/(0.25 if B<5e-4 else 5.0...; boron factor dBoronEffectF)",
                "terms": [
                    "x=5.0*Cr*Ni*C/2.5; p=pow(10,1-x**5); extra=(1-p/10)*4000",
                    "x=Cr*(0.5+0.3*Mo)/2.5; p=pow(10,1-x**5); extra+=(1-p/10)*5000",
                    "x=(0.175*Cr+Mo+W)*0.5/2.5; p=pow(10,1-x**5); extra+=(1-p/10)*7500",
                    "x=5.0*Mn*Mo/2.5; p=pow(10,1-x**5); extra=(1-p/10)*7000+extra",
                    "p5=pow(10,1-(sum_elements/2.5)**5)",
                ],
                "literals": {
                    "five": 5.0, "two_point_five": 2.5, "ten": 10.0,
                    "extra_4000": 4000.0, "cr_mo_coeff": 0.3, "half": 0.5,
                    "extra_5000": 5000.0, "cr_coeff": 0.175, "extra_7500": 7500.0,
                    "extra_7000": 7000.0, "q_base_cal": 23500.0,
                    "cal_to_J": 4.1868, "R": 8.3144,
                },
            },
            "pearlite": {
                "formula": "1/(exp(154911.6/(R*T))*((2*Mo+Cr+W)*0.015+CrNiC) + exp(115137.0/(R*T))) / dBoronEffectP",
                "CrNiC": "min(Cr,1.0)*0.01*min((0.5*Ni)**3,4.0)*C",
                "literals": {
                    "q1": 115137.0, "q2": 154911.6, "ni_half": 0.5,
                    "cr_cap": 1.0, "ni_cap": 4.0, "crnic_coeff": 0.01,
                    "solute_coeff": 0.015, "R": 8.3144,
                },
            },
            "bainite": {
                "formula": "exp(-115137.0/(R*T)) / dBoronEffectB",
                "literals": {"q": 115137.0, "R": 8.3144},
            },
            "boron": {
                "threshold_C": 0.0005,
                "defaults": {"dBoronEffectF": 1.0, "dBoronEffectP": 1.0,
                             "dBoronEffectB": 1.0},
                "with_B": "if B>0: P=5.0,B=10.0; if B<0.0005: P=1+4*B/0.0005, B=1+9*B/0.0005; F=B",
                "note": "dBoronEffectF=dBoronEffectB; dBoronLimit=0.0005 (0x3f40624dd2f1a9fc); для B=0 все три =1",
            },
        },
        "composition": {
            "qf": {"formula": "3.0 - (W*1.62 + Cr*0.5 + Mo*0.5 + Si)*0.05", "default": 3.0},
            "qp": {"formula": "3.0 - (W*1.62 + Cr*0.5 + Mo*0.5 + Si)*0.05"},
            "sum_elements": {"formula": "2*V + 2*W + 0.3*Si + 1.4*Mo + 0.75*Mn + 0.6*Cr + C",
                             "note": "V и W входят дважды — так в инструкциях hslattt (fadd st(0)); не опечатка транскрипта"},
            "CrMo": {"formula": "Cr*15.0*Mo"},
            "ComF": {"formula": "Cr*600.0*Ni*C + Mn*10.0 + Ni*6.0 + Cr*W*150.0 + C*150.0 + Cr*Mo*150.0"},
            "ComP": {"formula": "(2*Mo + 2*W + Mn + CrMo + min(Ni*25.0*Mo, 40.0))*5.42 + 1.79"},
            "ComB": {"formula": "1e-4 * (10.1*C + 2.34 + 3.8*Cr + 19.0*Mo)",
                     "note": "из x87-стека: Mo остаётся на стеке из ComP; декомпилятор Ghidra терял его и показывал -4e-4"},
            "compo_factor": {"formula": "W*0.2 + Mo*0.2 + Mn*0.25 + Ni*0.25 + 2.0 + Cr*0.25"},
        },
        "martensite_start": {
            "units": "Celsius (main adds 273.15 and clamps at 0 K)",
            "formula": (
                "A=1.5*N**2+0.6*N+C; B=0.5*W+Mo+Cr+Si; "
                "g=10**((0.5*Co+Ni+B)/-15.0); "
                "P=5*A+B*1.25*(1-g)**3+0.5*Co+Ni; "
                "Ms=540-24.8*P+1.095*P**2-0.032*P**3-18*B+1.42*B**2"
                "-267*A-42*Mn+2.25*Mn-0.1*Mn**3+22*Co-7.5*Mo-10*Cu"
            ),
            "element_tokens": ["C", "CO", "CR", "MN", "MO", "N", "NI", "SI", "W", "CU", "AL"],
            "note": "Al входит с коэффициентом 0.0; V, Nb, Ta, Ti, O, B не входят в Ms",
            "source": "calculateMs(std::string) 0x40903e; строки — по токенам compostring",
        },
        "bainite_start": {
            "units": "K, clamp >=0",
            "formula": "TBs=max(0, 693 -150*C -35*Mn -75*Si +18*Si**2 -15*Ni -22*Cr*Ni*C - min(22*Cr*Ni*Mo,40) -9*Mo -15*W -18.6*Cr +273.15)",
            "note": "вычисляется в _main (0x401396), не в calculateBs*",
        },
        "cct": {
            "temperature_step_K": 1.0,
            "temperature_grid": "T_j = startTemp - 1.0 - j, j=0..round(startTemp-max(stopTemp,TMs))-1",
            "cooling_rate_table": [
                0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0,
                1.5, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0,
                15.0, 20.0, 30.0, 40.0, 50.0, 60.0, 70.0, 80.0, 90.0, 100.0,
                150.0, 200.0, 300.0, 400.0, 500.0, 600.0, 700.0, 800.0, 900.0, 1000.0,
                1250.0, 1500.0, 2000.0, 3000.0, 5000.0, 7500.0, 10000.0,
                25000.0, 50000.0, 75000.0, 100000.0, 250000.0, 500000.0,
                750000.0, 1000000.0,
            ],
            "cooling_rate_table_source": "0x44e010, 55 doubles (0x1b8 bytes); копируется memcpy в local_1fc",
            "err_func": {
                "name": "calculateErrFunc(p1,p2)",
                "formula": "0.4406*x**3.725 + 0.886*x, x=(p1-297.0)/(p2-297.0)",
                "constants": {"297.0": 297.0, "0.886": 0.886, "3.725": 3.725, "0.4406": 0.4406},
            },
            "eta": {
                "name": "calculateEta(x,T)",
                "formula": (
                    "a=(18.9*x+23.23)/1000 if x>=0.572 else (55.31*x+3.226)/1000; "
                    "b=(14.99*x+23.23)/1000 if x>=0.826 else (39.87*x+3.226)/1000; "
                    "eta=(T-1116.0)*(a-b)/83.3 + b"
                ),
                "breakpoints": {"x_a": 0.572, "x_b": 0.826, "T0": 1116.0, "dT": 83.3},
                "constants": {"a1_hi": 18.9, "a0_hi": 23.23, "a1_lo": 55.31,
                              "a0_lo": 3.226, "b1_hi": 14.99, "b1_lo": 39.87},
            },
            "rate": {
                "name": "calculateRate(T,eta,err,cooling_param)",
                "formula": "exp(-err**2) * err**3 * ((T-297.0)*2.257*eta) / cooling_param**2",
                "constants": {"297.0": 297.0, "2.257": 2.257},
                "note": "результат — dV/dt (K/s) в правиле аддитивности; таблица 0.1..1e6 — параметр, а не непосредственно скорость",
            },
            "additivity": {
                "ferrite_fractions": "только индекс 0 (x[0]); цикл по долям имеет i==0 условие",
                "pearlite_bainite_fractions": "все x",
                "increment": "1/(rate*K_per_s * tau_phase(T,x))",
                "start": "первое T (сверху вниз), где сумма >=1; T=(sum-1)/(1/(rate*tau))+T_j; time=(startTemp-T)/rate",
                "time_limit": "__maxTime: кривая печатается/считается только если time<=maxTime (local_27c..29c — счётчики)",
                "holes_in_cct": "1e30 (0x44f318) в первом цикле CCT; в TTT -1.0 (0xbff0000000000000)",
            },
        },
        "ttt_cutoff": {
            "nFlagCutOff": "1 — включать отсечение конкурирующих фаз и maxTime; 0 — только maxTime",
            "competing_rule": (
                "если T<=TBs и displayBainite==1 и TPs>0: "
                "если B<F: F=-1; если B<P: P=-1; "
                "и если B[frac=0]>P[frac=1] и P[frac=1]>0 и limit!=0: B[frac=0]=-1"
            ),
            "max_time_rule": "если tau > maxTime: tau=-1",
            "ferrite_special": "при nFlagCutOff==1 IntegralCalcF(MF_Ferrite, x/VeqF(T), 0); иначе IntegralCalcF(MF_Ferrite, x, 0)",
            "pearlite_integral": "IntegralCalc(x, 0.0)",
            "bainite_integral": "IntegralCalc(x, compo_factor)",
            "ferrite_undercooling": "TFs - T",
            "pearlite_undercooling": "TPs - T",
            "bainite_undercooling": "TBs - T",
            "ferrite_unit_power": "qf",
            "pearlite_unit_power": "qp",
            "bainite_unit_power": "2.0",
        },
        "ttt_temperature_grid": {
            "step_K": 10.0,
            "start_from_K": "(round(max(stopTemp,TMs)-273.15) + i*10) + 273.15",
            "n_points": "round(startTemp - max(stopTemp,TMs))/10",
        },
        "inputs_from_hslattt_in": [
            "verbosity (int)", "Grain (double)", "mode (string: '0' или 'a-b')",
            "percentage (double, для mode='0')", "displayFerrite (int)",
            "displayPearlite (int)", "displayBainite (int)", "maxTime (double)",
            "startTemp (double)", "MF_Ferrite (double)", "compostring (string)",
            "TFs (double)", "TPs (double)", "npointsJominy (int)",
            "nFlagCutOff (int)", "dTempInterval (double)", "dStopTemp (double)",
            "nStepNumber = int(round((floor(startTemp)-floor(dStopTemp))/dTempInterval))+1",
            "nStepNumber пар: dTempIn (double), VeqF_percent (double; делится на 100)",
        ],
    }


def build(source_dir: Path, out_dir: Path) -> dict:
    out_dir.mkdir(parents=True, exist_ok=True)
    payloads = {}
    raw_hashes = {}
    for name in ("tttconfig.def", "ttpconfig.def", "tcconfig.def"):
        path = source_dir / name
        if not path.exists():
            raise FileNotFoundError(
                f"нет исходника {path}; укажите --source-dir с configs JMatPro 7")
        parsed = parse_def(path)
        raw_hashes[name] = {
            "sha256": parsed["source"]["sha256"],
            "bytes": parsed["source"]["bytes"],
        }
        stem = name[:-4]
        if stem in ("tttconfig", "ttpconfig"):
            structured = structure_ttt(parsed)
            payload = {
                "schema": f"thermogar-jmatpro-{stem}-1",
                "attribution": ATTRIBUTION,
                "source": parsed["source"],
                "entry_count": parsed["entry_count"],
                "comment_count": parsed["comment_count"],
                "blank_count": parsed["blank_count"],
                "comments": parsed["comments"],
                "alloy_order": structured["alloy_order"],
                "alloys": structured["alloys"],
                "counts": counts_ttt(structured),
                "entries": parsed["entries"],
                "notes": (
                    "tttconfig.def/ttpconfig.def — конфиги KWN/JMA-осаждения "
                    "JMatPro (n,Nv,theta,k,alpha,L0,DG,IFE), не стальовая "
                    "модель Киркалди. DG flag: 0 normal (constant), "
                    "1 unnormal (decreasing) — комментарий ttpconfig.def."
                ),
            }
            payloads[stem + ".json"] = payload
        else:
            entries = parsed["entries"]
            params = {}
            for e in entries:
                params[e["key"]] = {
                    "value": e["value"], "float": e["value_float"],
                    "line": e["line"], "raw": e["raw"],
                }
            payload = {
                "schema": "thermogar-jmatpro-tcconfig-1",
                "attribution": ATTRIBUTION,
                "source": parsed["source"],
                "entry_count": parsed["entry_count"],
                "parameters": params,
                "entries": entries,
                "usage": (
                    "hslattt.exe не читает tcconfig.def и не ссылается на "
                    "n-param-value/excess-param-value: в hslattt.exe нет "
                    "строки tcconfig (поиск по PE и Ghidra). Смысл ключей "
                    "в PDF TTT_CCT_Steels.pdf не описан. В модели сталей "
                    "эти два числа НЕ используются; они сохранены дословно."
                ),
                "derived_guess": (
                    "В OTCHET_DOKI.md §3.2 указано [выведено]: n-param-value "
                    "связан с q-экспонентой, excess-param-value — с избыточным "
                    "членом. Это гипотеза, в бинаре hslattt не подтверждена: "
                    "qf=3.0-(W*1.62+Cr*0.5+Mo*0.5+Si)*0.05 и qp им не равны."
                ),
            }
            payloads["tcconfig.json"] = payload
    model = steel_model()
    payloads["steel_model.json"] = model

    # Пишем, затем манифест с хешами уже записанных файлов.
    files = []
    for name, payload in payloads.items():
        path = out_dir / name
        write_json(path, payload)
        raw = path.read_bytes()
        files.append({"name": name, "bytes": len(raw),
                      "sha256": sha256_bytes(raw)})
    manifest = {
        "schema": "thermogar-jmatpro-ttt-manifest-1",
        "attribution": ATTRIBUTION,
        "exporter": "tools/jmatpro_ttt_export.py",
        "exporter_version": EXPORTER_VERSION,
        "source_directory": str(source_dir),
        "files": files,
        "raw_sources": raw_hashes,
        "binary_hslattt": {
            "file": "hslattt.exe",
            "bytes": 1427083,
            "sha256": "295c111c72ef09c03efa5de2516d03290db350ed5dcf96b6607b608f93f85625",
        },
        "counts": {
            "tttconfig_entries": payloads["tttconfig.json"]["entry_count"],
            "tttconfig_alloys": payloads["tttconfig.json"]["counts"]["alloys"],
            "tttconfig_models": payloads["tttconfig.json"]["counts"]["models"],
            "ttpconfig_entries": payloads["ttpconfig.json"]["entry_count"],
            "ttpconfig_models": payloads["ttpconfig.json"]["counts"]["models"],
            "tcconfig_entries": payloads["tcconfig.json"]["entry_count"],
        },
        "notes_ru": (
            "Данные JMatPro 7 перенесены с атрибуцией. tttconfig/ttpconfig — "
            "параметры осаждения (KWN/JMA); steel_model.json — транскрипт "
            "констант hslattt.exe (Kirkaldy F/P/B, Ms, Bs, CCT additivity)."
        ),
    }
    manifest_path = out_dir / "_manifest.json"
    write_json(manifest_path, manifest)
    return manifest


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-dir", type=Path, default=BIN_DEFAULT / "configs")
    parser.add_argument("--out-dir", type=Path, default=OUT_DEFAULT)
    args = parser.parse_args(argv)
    manifest = build(args.source_dir, args.out_dir)
    print(json.dumps({
        "out_dir": str(args.out_dir),
        "files": [f["name"] for f in manifest["files"]],
        "counts": manifest["counts"],
    }, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    sys.exit(main())

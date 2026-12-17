# -*- coding: utf-8 -*-
"""Экспорт параметров ползучести JMatPro 7 из ``configs/creep.def`` и
``configs/diffusion.def`` в JSON ThermoGar (волна 27-В).

Запуск (из корня рабочего дерева):

    python tools/jmatpro_creep_export.py --src D:\\JMatPro7\\configs

Скрипт только читает текстовые конфигурации и пишет ``configs/jmatpro_creep``.
Коэффициенты не подгоняются и не нормализуются: значение = float(токен из
исходного файла), рядом сохраняются исходная строка и номер строки.
Константы, извлечённые из ``creep.exe`` (Ghidra 12.2 через REA 6.9.0),
записаны отдельным файлом ``model_constants.json`` с адресами и sha256.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ATTR = ("JMatPro 7, Sente Software Ltd. (configs/creep.def, configs/diffusion.def, "
        "creep.exe). The right holder allowed use of the data in ThermoGar with "
        "attribution in the user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, "
        "section 3). Values are copied unchanged from the JMatPro 7 files; the "
        "creep.exe constants are transcribed from static analysis (Ghidra 12.2).")
LINE_RE = re.compile(r"^\s*\[(?P<key>.+?)\]\s*=\s*(?P<value>.*?)\s*$")

#: имена параметров creep.def, не являющиеся коэффициентом элемента <El>-A
CREEP_CORE = {
    "Creep-ISRatio", "NCreep-A", "AIndex-A", "DRatio-A", "ACorr-A", "BCorr-A",
    "ARupture-A", "BRupture-A", "ARupture-P", "BRupture-P", "ARupture-T",
    "BRupture-T",
}


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def read_def(path: Path) -> tuple[dict, bytes]:
    data = path.read_bytes()
    text = data.decode("utf-8-sig")
    out = {
        "sha256": sha256_bytes(data),
        "bytes": len(data),
        "line_count": len(text.splitlines()),
        "entries": [],
        "comments": [],
    }
    for number, line in enumerate(text.splitlines(), 1):
        stripped = line.strip()
        if not stripped:
            continue
        if stripped.startswith("#"):
            out["comments"].append({"line": number, "text": stripped})
            continue
        match = LINE_RE.match(line)
        if not match:
            raise ValueError(f"{path.name}:{number}: не разобрана строка {line!r}")
        key = match.group("key").strip()
        raw = match.group("value").strip()
        out["entries"].append({"line": number, "key": key, "raw": raw})
    return out, data


def _value(raw: str) -> float:
    return float(raw.replace(" ", ""))


def export_creep(src: Path) -> dict:
    parsed, _ = read_def(src / "creep.def")
    alloy_map: dict[str, str] = {}
    areas: dict[str, list[dict]] = {}
    for entry in parsed["entries"]:
        key, line, raw = entry["key"], entry["line"], entry["raw"]
        if "," in key:
            area, param = key.split(",", 1)
            areas.setdefault(area.strip(), []).append(
                {"param": param.strip(), "value": _value(raw), "raw": raw, "line": line})
        else:
            if key in alloy_map:
                raise ValueError(f"creep.def: повтор alloy-карты {key!r}")
            alloy_map[key] = raw
    structures: dict[str, dict] = {}
    total_params = 0
    total_rows = 0
    duplicates: list[dict] = []
    for area, rows in areas.items():
        parameters: dict[str, float] = {}
        raw_values: dict[str, str] = {}
        lines: dict[str, int] = {}
        for row in rows:
            name = row["param"]
            total_rows += 1
            if name in parameters:
                # readConfigFile кладёт значения в std::map: последнее побеждает.
                duplicates.append({
                    "area": area, "param": name, "lines": [lines[name], row["line"]],
                    "first_raw": raw_values[name], "last_raw": row["raw"],
                    "same_value": parameters[name] == row["value"],
                })
            parameters[name] = row["value"]
            raw_values[name] = row["raw"]
            lines[name] = row["line"]
        element_coefficients = {
            name[:-2]: value for name, value in parameters.items()
            if name.endswith("-A") and name not in CREEP_CORE
        }
        # element_coefficients уже исключает CREEP_CORE, поэтому core — все
        # остальные параметры в порядке исходного файла (детерминированно;
        # никаких обходов set).
        core = {name: value for name, value in parameters.items()
                if name not in element_coefficients}
        structures[area] = {
            "parameters": parameters,
            "core": core,
            "element_coefficients": element_coefficients,
            "raw_values": raw_values,
            "lines": lines,
        }
        total_params += len(parameters)
    all_names = sorted({name for st in structures.values() for name in st["parameters"]})
    return {
        "schema": "thermogar-jmatpro-creep-config-1",
        "attribution": ATTR,
        "title_ru": "Параметры вторичной ползучести и времени до разрушения JMatPro 7",
        "source": {
            "file": "creep.def",
            "origin": "D:\\JMatPro7\\configs\\creep.def",
            "bytes": parsed["bytes"],
            "sha256": parsed["sha256"],
            "line_count": parsed["line_count"],
            "comment_count": len(parsed["comments"]),
        },
        "alloy_map": alloy_map,
        "structures": structures,
        "counts": {
            "alloy_map": len(alloy_map),
            "structures": len(structures),
            "parameter_entries": total_rows,
            "unique_parameters": total_params,
            "param_names": len(all_names),
        },
        "duplicates": duplicates,
        "param_names": all_names,
        "semantics": {
            "NCreep-A": "показатель напряжения n; для Single Crystal исполняемый файл заменяет на 5.0",
            "AIndex-A": "десятичный логарифм предэкспоненты A (10^AIndex-A)",
            "DRatio-A": "знаменатель дополнительного диффузионного слагаемого D0/DRatio*exp(-(Q/2)/(R*T))",
            "ACorr-A, BCorr-A": "эмпирическая низкоскоростная поправка rate -> (rate/ACorr)^(1/BCorr), применяется если больше rate",
            "ARupture-A, BRupture-A": "t_r(с) = ARupture * rate^BRupture; печать в часах делением на 3600",
            "ARupture-P/T, BRupture-P/T": "для FCC-NI/FCC-CO при наличии выделений: P при T>=1034 K, иначе T; без выделений ARupture-A/B",
            "Creep-ISRatio": "присутствует в creep.def, но в creep.exe не читается (роль неизвестна; вероятно, fcreep.exe)",
            "<El>-A": "коэффициент элемента в композиционной поправке A; отсутствующий элемент даёт 0, сумма нормируется на сумму долей",
        },
        "notes": [
            "alloy_map — 14 карт сплав→структура из creep.def; в creep.exe для General Steel+Austenitic/Ferritic SS структура заменяется на FCC-FE-GS/BCC-FE-GS.",
            "HCP-ZR и BCC-ZR содержат только DRatio-A; остальные параметры отсутствуют (код извлёк бы 0) — модель ThermoGar для них не применяется.",
            "Исходные комментарии и закомментированные строки creep.def (дуплексная сталь, Re/Ru) не являются активными значениями.",
        ],
    }


def export_diffusion(src: Path) -> dict:
    parsed, _ = read_def(src / "diffusion.def")
    alloy_map: dict[str, str] = {}
    structures: dict[str, dict[str, dict]] = {}
    other: list[dict] = []
    for entry in parsed["entries"]:
        key, line, raw = entry["key"], entry["line"], entry["raw"]
        if "," not in key:
            if key in alloy_map:
                raise ValueError(f"diffusion.def: повтор alloy-карты {key!r}")
            alloy_map[key] = raw
            continue
        area, param = key.split(",", 1)
        area, param = area.strip(), param.strip()
        if not area.startswith("Diff-"):
            other.append(entry)
            continue
        structure = area[len("Diff-"):]
        # <элемент>-D0 / <элемент>-Q; у некоторых элементов пробел перед '=' снят парсером
        if "-" not in param:
            raise ValueError(f"diffusion.def:{line}: неожиданный ключ {key!r}")
        element, prop = param.rsplit("-", 1)
        if prop not in ("D0", "Q"):
            raise ValueError(f"diffusion.def:{line}: неизвестное свойство {prop!r}")
        slot = structures.setdefault(structure, {}).setdefault(element, {})
        if prop in slot:
            raise ValueError(f"diffusion.def: повтор {structure},{element}-{prop}")
        slot[prop] = {"value": _value(raw), "raw": raw, "line": line}
    # проверяем, что у всех пар есть D0 и Q
    for structure, elements in structures.items():
        for element, pair in elements.items():
            if set(pair) != {"D0", "Q"}:
                raise ValueError(f"diffusion.def: неполная пара {structure},{element}: {sorted(pair)}")
    pairs = sum(len(elements) for elements in structures.values())
    return {
        "schema": "thermogar-jmatpro-diffusion-config-1",
        "attribution": ATTR,
        "title_ru": "Коэффициенты диффузии D0, Q JMatPro 7 для расчёта ползучести",
        "source": {
            "file": "diffusion.def",
            "origin": "D:\\JMatPro7\\configs\\diffusion.def",
            "bytes": parsed["bytes"],
            "sha256": parsed["sha256"],
            "line_count": parsed["line_count"],
            "comment_count": len(parsed["comments"]),
        },
        "alloy_map": alloy_map,
        "structures": structures,
        "counts": {
            "alloy_map": len(alloy_map),
            "structures": len(structures),
            "elements": len({el for st in structures.values() for el in st}),
            "d0_q_pairs": pairs,
        },
        "units": {"D0": "m^2/s", "Q": "J/mol"},
        "semantics": {
            "D0_avg": "sum_i f_i*D0_i / sum_i f_i по элементам матрицы, для которых есть D0 и Q",
            "Q_avg": "sum_i f_i*Q_i / sum_i f_i по тем же элементам",
            "D(T)": "D0_avg*exp(-Q_avg/(R*T)), R=8.3144 из creep.exe",
            "D_eff(T)": "D(T) + (D0_avg/DRatio-A)*exp(-(Q_avg/2)/(R*T))",
        },
        "notes": [
            "В diffusion.def 18 alloy-карт и 11 структур (включая FCC-AL, FCC-MG, TET-SN — их нет в creep.def).",
            "Активными считаются только незакомментированные строки; закомментированные альтернативы Re/Ru сохранены в исходнике, но не в JSON.",
            "Пробелы вокруг '=' (например [Diff-BCC-FE,W-Q] =267537) не меняют значение.",
        ],
    }


def constants_payload() -> dict:
    return {
        "schema": "thermogar-jmatpro-creep-constants-1",
        "attribution": ATTR,
        "title_ru": "Константы модели ползучести JMatPro 7, извлечённые из creep.exe",
        "binary": {
            "file": "creep.exe",
            "origin": "D:\\JMatPro7\\creep.exe",
            "bytes": 1542903,
            "sha256": "e56001fc0ddb96245b8bf7753cdf012982aeaad15944ecb6e20052a7c7c79c72",
            "format": "PE32 x86, MinGW, COFF/STABS",
            "analysis": "REA 6.9.0 + Ghidra 12.2 (read-only, ephemeral), 17.12.2026",
        },
        "gas_constant_J_mol_K": 8.3144,
        "burgers_vector_m": {
            "steel_material_types": ["Ferritic Stainless Steel", "Duplex Stainless Steel",
                                     "Austenitic Stainless Steel", "General Steel"],
            "steels": 2.48e-10,
            "titanium_material_types": ["Titanium Alloy"],
            "titanium": 2.86e-10,
            "default": 2.54e-10,
            "hex_values": {"default": "0x3df1746a4e2b8e3d",
                           "steels": "0x3df10adcb5247ac1", "titanium": "0x3df3a75d7e514b7f"},
            "evidence": "readCreepIn 0x40cc5e: запись __b по _sMatType; значения — три double-константы",
        },
        "single_crystal": {
            "applies_to_material_name": "Single Crystal",
            "NCreep-A": 5.0,
            "ARupture-A_raw": 1.3,
            "BRupture-A": -0.8,
            "A_divisors": [0.0004, 9.0],
            "ARupture-A": 0.52,
            "ARupture_divisor": 2.5,
            "A_scale": 277.77777777777777,
            "evidence": "runCreepCalc2 0x40630c: после конфига перезапись local_3c=5.0, local_13c=1.3, local_15c=-0.8; local_6c/=0.0004; /=9.0; local_13c/=2.5",
        },
        "fcc_ni_co": {
            "structures": ["FCC-NI", "FCC-CO"],
            "temperature_correction": {
                "below_K": 1023.15,
                "center_K": 979.15,
                "scale_K": 20.0,
                "formula": "A *= (1+exp((T-979.15)/20))/10 при T<1023.15",
                "low_limit": 0.1,
            },
            "composition_factor": {
                "ratio_if_co_below_ni": "Ni/(Fe+Ni)",
                "ratio_else": "(Ni+Co)/(Fe+Ni+Co)",
                "amplitude": 1250.0,
                "center": 0.5,
                "width": 0.025,
                "formula": "c = 1 + 1250/(1+exp((ratio-0.5)/-0.025))",
            },
            "rate_correction_formula": "cand = ((rate/ACorr)/c)**(1/BCorr); rate = max(rate, cand)",
            "evidence": "runCreepCalc2 0x40630c: exp((T-979.15)/20); exp((r-0.5)/-0.025); 1250; pow((rate/ACorr)/c,1/BCorr)",
        },
        "prefactor_A": {
            "precipitate_offset": 0.005,
            "base": 10.0,
            "min_element_coefficient": 0.01,
            "formula": "A = 10**AIndex / (Vf_prec_group + 0.005) / c_el, Vf_prec_group = total_precip_fraction/(total_precip_fraction+matrix_fraction), c_el = sum(coefficient_i*fraction_i)/sum(fraction_i), c_el = max(c_el,0.01)",
            "evidence": "runCreepCalc2 0x40630c: pow(10.0,AIndex); сумма coeff*frac / сумма frac; отсечка 0.01 (double 0x3f847ae147ae147b); +0.005",
        },
        "back_stress": {
            "relation": "sigma0 = 0.75*sigma if sigma < (4/3)*sigma_p else sigma_p; sigma_p=0 если выделений нет",
            "threshold_factor": 1.333,
            "sigma0_coefficient": 0.75,
            "precipitate_weight_generic": "0.33 + 2*f**4",
            "precipitate_weight_gamma_double_prime": "0.5 + 2*f**4",
            "precipitate_weight_generic_offset": 0.33,
            "precipitate_weight_gamma_double_prime_offset": 0.5,
            "precipitate_weight_power": 4.0,
            "precipitate_weight_multiplier": 2.0,
            "gamma_double_prime_name": "GAMMA\"",
            "sigma_p": "sum_j weight_j * YS_PH_j, МПа (YS_PH — предел текучести выделения, вход модуля)",
            "evidence": "runCreepCalc2 0x40630c: pow(f,4.0); 0.33+2f^4 / 0.5+2f^4 для GAMMA\"; сравнение sigma<sigma_p*1.333; sigma0=0.75*sigma",
        },
        "rate_correction": {
            "formula": "cand = (rate/ACorr)**(1/BCorr); rate = cand if rate < cand else rate",
            "formula_ni_co": "cand = ((rate/ACorr)/c)**(1/BCorr); rate = max(rate,cand)",
            "evidence": "runCreepCalc2 0x40630c: pow(rate/ACorr,1/BCorr); сравнение rate<cand",
        },
        "general_steel_merge": {
            "applies_to_creep_structures": ["FCC-FE-GS", "BCC-FE-GS"],
            "note": "в исполняемом файле общая ветка уже даёт rate1 из конфига FCC-FE-GS; вторая ветка считает rate2 по константам FCC-FE с подмесью Ni и сливает по Cr",
            "second_path_base": {
                "NCreep-A": 4.0, "ACorr-A": 0.010667, "BCorr-A": 0.841369,
                "AIndex-A": 25.3,
                "ni_AIndex-A": 27.7,
                "blend_AIndex": "(Ni*27.7 + Fe*25.3)/(Ni+Fe)",
                "ni_gamma": "только для General Steel: AIndex смешивается по Ni/(Ni+Fe); Cr-вес задаёт слияние rate1/rate2",
            },
            "cr_weight": {
                "low": 0.03, "high": 0.09, "center": 0.06, "scale": 0.006,
                "formula": "w=0 при Cr<=0.03; w=1 при Cr>=0.09; иначе w=1/(1+exp((0.5-(Cr-0.03)/0.06)/0.1))",
                "element_names": ["Cr", "CR"],
            },
            "merge_formula": "rate = rate1**(1-w) * rate2**w = exp((1-w)*ln(rate1)+w*ln(rate2))",
            "merge_center": 0.06,
            "merge_scale": 0.006,
            "evidence": "dMergeRatioSS 0x4135b2; dMergeRate 0x4136ce; runCreepCalc2 0x40630c (ветка local_17c=='FCC-FE-GS')",
            "limitation": "реализована в модуле только для полноты; 316L (Austenitic Stainless Steel) идёт обычной веткой FCC-FE",
        },
        "rupture": {
            "seconds_per_hour": 3600.0,
            "formula": "t_r_seconds = a * rate_per_s**b; t_r_hours = t_r_seconds/3600",
            "ni_co_precip_temperature_K": 1034.0,
            "ni_co_with_precipitates": {"at_or_above_K": ["ARupture-P", "BRupture-P"],
                                        "below_K": ["ARupture-T", "BRupture-T"]},
            "single_crystal": {"a": 0.52, "b": -0.8},
            "evidence": "runCreepCalc2 0x40630c: local_2dc=a*pow(rate,b) (0x40b?); печать: FLD [0x45a400]=3600.0; FDIVP (0x40b2e6..0x40b2ee); выбор P/T при 1034.0; single crystal a=1.3/2.5",
        },
        "not_used_in_creep_exe": {
            "Creep-ISRatio": "строка есть в creep.def и JSON, но в runCreepCalc1/2 не читается",
            "ARupture-P/T для остальных структур": "читаются только для FCC-NI/FCC-CO при наличии выделений",
            "HCP-ZR/BCC-ZR": "в creep.def только DRatio-A; полная модель для них не задана",
        },
        "evidence": [
            {"address": "0x40c85e", "symbol": "_main", "fact": "_main вызывает runCreepCalc2 в обеих ветках; runCreepCalc1 из main недостижим"},
            {"address": "0x40630c", "symbol": "runCreepCalc2", "fact": "рабочая формула вторичной ползучести, поправки, слияние GS, время до разрушения"},
            {"address": "0x4013de", "symbol": "runCreepCalc1", "fact": "почти та же формула, но main её не вызывает"},
            {"address": "0x40cc5e", "symbol": "readCreepIn", "fact": "читает configs/creep.def и configs/diffusion.def, temp/creep.in; выбирает b по типу сплава; берёт ARupture/P/T и A/B/AIndex из конфига"},
            {"address": "0x4116ee", "symbol": "dDiffCalc (6 args, bool)", "fact": "D0avg/Qavg по элементам и D(T); при bool добавляет DRatio-слагаемое"},
            {"address": "0x4121be", "symbol": "dDiffCalc (5 args)", "fact": "обёртка вызывает 6-арг версию с bool=0; основная логика добавляет DRatio-слагаемое отдельно"},
            {"address": "0x412dd2", "symbol": "dDiffCalcEle", "fact": "D0*exp(-Q/(R*T)) для элемента"},
            {"address": "0x4134de", "symbol": "dCalDualCreepRate", "fact": "правило смеси двух матричных фаз по объёмным долям (не для одного FCC 316L)"},
            {"address": "0x4135b2", "symbol": "dMergeRatioSS", "fact": "вес Cr для слияния rate1/rate2 в General Steel"},
            {"address": "0x4136ce", "symbol": "dMergeRate", "fact": "геометрическое смешение rate1^(1-w)*rate2^w"},
            {"address": "0x41005e", "symbol": "hp", "fact": "лицензионная проверка argv[1]; creep.exe не запускался, только статический разбор"},
            {"address": "0x45a400", "symbol": "double 3600.0", "fact": "делитель времени до разрушения при печати в часах; FLD в 0x40b2e6 и 0x40b98f, FDIVP 0x40b2ec"},
        ],
        "not_executed": "creep.exe не запускался: _main вызывает hp(argv[1]) (0x41005e) с проверкой спецстроки; обход лицензионной проверки не делался. Числа модели получены статическим анализом и расчётом ThermoGar; независимого прогона JMatPro в этой волне нет.",
    }


def export_all(src: Path, out: Path) -> None:
    out.mkdir(parents=True, exist_ok=True)
    docs = {
        "creep.json": export_creep(src),
        "diffusion.json": export_diffusion(src),
        "model_constants.json": constants_payload(),
    }
    for name, payload in docs.items():
        text = json.dumps(payload, ensure_ascii=False, indent=1) + "\n"
        (out / name).write_text(text, encoding="utf-8", newline="\n")
    manifest = {
        "schema": "thermogar-jmatpro-creep-manifest-1",
        "attribution": ATTR,
        "exporter": "tools/jmatpro_creep_export.py",
        "exporter_version": "1.0",
        "source_directory": str(src),
        "binary": docs["model_constants.json"]["binary"],
        "files": [],
        "counts": {
            "creep_alloy_map": docs["creep.json"]["counts"]["alloy_map"],
            "creep_structures": docs["creep.json"]["counts"]["structures"],
            "creep_parameter_entries": docs["creep.json"]["counts"]["parameter_entries"],
            "diffusion_alloy_map": docs["diffusion.json"]["counts"]["alloy_map"],
            "diffusion_structures": docs["diffusion.json"]["counts"]["structures"],
            "diffusion_d0_q_pairs": docs["diffusion.json"]["counts"]["d0_q_pairs"],
        },
        "raw_sources": {
            "creep.def": {"sha256": docs["creep.json"]["source"]["sha256"],
                          "bytes": docs["creep.json"]["source"]["bytes"]},
            "diffusion.def": {"sha256": docs["diffusion.json"]["source"]["sha256"],
                              "bytes": docs["diffusion.json"]["source"]["bytes"]},
            "creep.exe": {"sha256": docs["model_constants.json"]["binary"]["sha256"],
                          "bytes": docs["model_constants.json"]["binary"]["bytes"]},
        },
    }
    for name in ("creep.json", "diffusion.json", "model_constants.json"):
        data = (out / name).read_bytes()
        manifest["files"].append({"name": name, "bytes": len(data), "sha256": sha256_bytes(data)})
    (out / "_manifest.json").write_text(
        json.dumps(manifest, ensure_ascii=False, indent=1) + "\n", encoding="utf-8", newline="\n")


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--src", default=os.environ.get("JMATPRO_CONFIG_DIR", r"D:\JMatPro7\configs"))
    ap.add_argument("--out", default=str(ROOT / "configs" / "jmatpro_creep"))
    args = ap.parse_args(argv)
    export_all(Path(args.src), Path(args.out))
    print("exported to", args.out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

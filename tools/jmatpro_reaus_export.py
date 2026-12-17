#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""Экспорт конфигов JMatPro 7 для реаустенитизации (reaus.exe, волна 27-З).

Читает ``configs/reaconfig.def`` из установленного JMatPro 7 и PE-байты
``reaus.exe``, пишет детерминированные JSON в ``configs/jmatpro_reaus/``:

* ``reaconfig.json``  — все 16 записей ``[Reaustenitisation,...]=value``
  дословно (строки, комментарии, raw, значения), с sha256 исходника;
* ``reaus_model.json`` — восстановленные из кода константы с VA и IEEE-754
  hex, глобалы, функции, формула роста и алгоритм ``reAust``;
* ``_manifest.json``  — атрибуция JMatPro 7, sha256 источников и выходов.

Ни одно значение не придумывается: строки конфига копируются как текст,
double-литералы читаются из PE по виртуальному адресу.  exe не запускается
(в ``_main`` 0x42c8be есть ``hp(argv[1])`` — лицензионная проверка).

Запуск из корня рабочего дерева:
    python -B -X utf8 tools/jmatpro_reaus_export.py
    python -B -X utf8 tools/jmatpro_reaus_export.py --source-dir D:\\JMatPro7
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT_DEFAULT = ROOT / "configs" / "jmatpro_reaus"
BIN_DEFAULT = Path(r"D:\JMatPro7\reaus.exe")
CFG_DEFAULT = Path(r"D:\JMatPro7\configs\reaconfig.def")

EXPORTER_VERSION = "1.0"
EXPECTED_BIN_SHA256 = (
    "c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df")
EXPECTED_BIN_BYTES = 2099293
EXPECTED_CFG_SHA256 = (
    "960804806892dc64176d20d4215ca95cc9d9d010e67b34bcc50ac06c08c33de7")
EXPECTED_CFG_BYTES = 743

ATTRIBUTION = (
    "JMatPro 7, Sente Software Ltd. (configs/reaconfig.def, reaus.exe). The right "
    "holder allowed use of the data in ThermoGar with attribution in the user "
    "guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, section 3). Configuration "
    "values are copied unchanged from the JMatPro 7 files; the reaus.exe "
    "constants are transcribed from static analysis (REA 6.9.0 + Ghidra 12.2). "
    "The binary was not executed."
)

# double-литералы reAust / dGrowthCalc / GetNG / GetX по VA (.rdata reaus.exe).
# (VA, имя, смысл).  Самые значения и hex читаются из PE, не из этой таблицы.
LITERALS = (
    ("0x4c17d0", "D0_carbon_diffusion_m2_per_s",
     "D0 диффузии углерода, м²/с; prologue reAust → [EBP-0x20] [В]"),
    ("0x4c17d8", "Q_carbon_diffusion_J_per_mol",
     "Q диффузии углерода, Дж/моль; prologue reAust → [EBP-0x28] [В]"),
    ("0x4c17e0", "ferrite_stage_initial_pearlite_threshold",
     "0.01: при _dAusFraCHT ≥ порога доля (1−f) в ΔG_FATOA заменяется на (1−0.01) [Н]"),
    ("0x4c17e8", "homogenisation_integral_limit_N",
     "3e-7 — порог суммы sqrt для normalized (InitMicroType=0) [Н]"),
    ("0x4c17f0", "homogenisation_integral_limit_Q",
     "6e-8 — порог суммы sqrt для quenched & tempered (InitMicroType=1) [Н]"),
    ("0x4c17f8", "homogenisation_austenite_fraction_threshold",
     "0.95 — накопление sqrt-интеграла и TTAHomogTemp только выше этой доли [Н]"),
    ("0x4c1800", "minus_one_initial_fill",
     "-1.0 — начальное значение времени (вектор _dTimeISO / массивы) [Н]"),
    ("0x4c1808", "ferrite_stage_start_fraction_normalised",
     "0.1 — порог f_PTOA для старта FATOA, если _bNoCm==0; иначе 0.0 [Н]"),
    ("0x4c1810", "completion_fraction",
     "0.999 — доля, при достижении которой PTOA-стадия помечается завершённой и f:=1 [Н]"),
    ("0x4c1818", "reference_temperature_K",
     "298.15 K — нижняя температура CHT-сетки [Н]"),
    ("0x4c1820", "minus_R_gas",
     "-8.3144 — знаменатель экспоненты D(T): exp(Q/(−R·T)) [Н]"),
    ("0x4c1828", "tta_end_fraction",
     "0.99 — порог TTAEndTemp [Н]"),
    ("0x4c1830", "homogenisation_prefactor",
     "0.0003 — множитель под sqrt при накоплении homogenisation-интеграла [Н]"),
    ("0x4c1838", "homogenisation_exponent_K",
     "-33026.640206867516 K — аргумент exp(−A/T) под sqrt [Н]"),
    ("0x4c1840", "grain_growth_prefactor",
     "4.948e13 — множитель зернового роста (в pow 0.25) [Н]"),
    ("0x4c1848", "grain_growth_exponent_K",
     "-63900.0 K — аргумент exp(−A/T) в росте зерна [Н]"),
    ("0x4c1850", "grain_growth_power",
     "0.25 — показатель pow (закон роста зерна n=4) [Н]"),
    ("0x4c1858", "grain_growth_scale",
     "1000.0 — множитель pow-члена в размере зерна [Н]"),
    ("0x4c1860", "grain_growth_offset",
     "6.0 — аддитивный член размера зерна [Н]"),
    ("0x4c1868", "kelvin_to_celsius",
     "273.15 — печать T в °C [Н]"),
    ("0x4c1870", "three_in_GetNG",
     "3.0 — степень L0: L0^(3−p) в GetNG [Н]"),
    ("0x4c1878", "R_gas",
     "8.3144 — газовая постоянная, знаменатель dGrowthCalc [Н]"),
)

# Адреса глобалов — из Ghidra-ссылок reAust (referenced_names).  Тип:
# vector<double> или double/int/bool/string/vector<string>/matrix.
GLOBALS = (
    ("_dGPA", "0x4c7148", "vector<double>",
     "dG pearlite→austenite по температуре (заполняет createIN) [В]"),
    ("_dGFAA", "0x4c7154", "vector<double>",
     "dG ferrite+austenite→austenite по температуре (createIN) [В]"),
    ("_dGTemp", "0x4c7160", "vector<double>",
     "сетка T (K) для _dGPA и _dGFAA (createIN) [В]"),
    ("_dFerFraTPs", "0x4c7170", "double",
     "нормированная доля феррита в исходной структуре (createIN→reAust) [В]"),
    ("_dPeaFraTPs", "0x4c7178", "double",
     "доля перлита в исходной структуре; ≈1−_dFerFraTPs [В]"),
    ("_dTA0", "0x4c7180", "vector<double>",
     "сетка T (K) для равновесной доли аустенита (createIN, 2000 точек) [В]"),
    ("_dAusMFraEq0", "0x4c718c", "vector<double>",
     "равновесная доля аустенита Aeq(T) (createIN) — верхний предел _dAusFraCHT [В]"),
    ("_TMs", "0x4c7198", "double",
     "верхняя граница межкритического интервала (createIN: massive transformation temperature) [В]"),
    ("_TPs", "0x4ba018", "double",
     "Ae1 — нижняя граница; в createIN __TPs=min(__Tcm,__TFs) [В]"),
    ("_bNoCm", "0x4c71a0", "char",
     "1 если перлита/цементита в исходной структуре нет (порог FATOA=0.0) [В]"),
    ("_bNoF", "0x4c71a1", "char",
     "1 если феррита нет — стадия FATOA пропускается [В]"),
    ("_dIniAusFra", "0x4c71a8", "double",
     "начальная доля аустенита (createIN: 1−_dFerFraTPs только при _bNoCm==1, иначе 0) [В]"),
    ("_nNumCHT", "0x4c7200", "int",
     "число шагов CHT: floor((_dTst−298.15)/1.0)+1 [Н]"),
    ("_dAusFraCHT", "0x4c7204", "vector<double>", "доля аустенита на CHT-сетке (K, шаг 1 K) [Н]"),
    ("_dPeaFraCHT", "0x4c7210", "vector<double>", "доля перлита на CHT-сетке [Н]"),
    ("_dFerFraCHT", "0x4c721c", "vector<double>", "доля феррита на CHT-сетке [Н]"),
    ("_dTempCHT", "0x4c7228", "vector<double>", "T на CHT-сетке, K [Н]"),
    ("_dTimeCHT", "0x4c7234", "vector<double>", "t на CHT-сетке, с: (T−298.15)/_dHeatRate [Н]"),
    ("_dAusFraISO", "0x4c7240", "vector<double>", "доля аустенита при изотермической выдержке [Н]"),
    ("_dPeaFraISO", "0x4c724c", "vector<double>", "доля перлита при изотермической выдержке [Н]"),
    ("_dFerFraISO", "0x4c7258", "vector<double>", "доля феррита при изотермической выдержке [Н]"),
    ("_dTempISO", "0x4c7264", "vector<double>", "T изотермической выдержки (__dTst) [Н]"),
    ("_dTimeISO", "0x4c7270", "vector<double>", "время ISO: _dTimeISO[0]=_dTimeCHT[last], далее +i·1 с [Н]"),
    ("_dNewAusFraCHT", "0x4c727c", "vector<vector<double>>",
     "копия _dAusFraCHT по каждой скорости нагрева (для вывода) [Н]"),
    ("_dNewPeaFraCHT", "0x4c7288", "vector<vector<double>>", "копия _dPeaFraCHT по скоростям нагрева [Н]"),
    ("_dNewFerFraCHT", "0x4c7294", "vector<vector<double>>", "копия _dFerFraCHT по скоростям нагрева [Н]"),
    ("_sMatType", "0x4c72b0", "string", "Material type (вывод) [Н]"),
    ("_nCalType", "0x4c72bc", "int",
     "режим: 1 — TTA-сводка temp/tta.out (Start/End/Homog T на скорость), иначе — кривые temp/reaust.out (CHT+ISO) [Н]"),
    ("_InitMicroType", "0x4c72c0", "int",
     "0 — normalized (набор N-, порог 3e-7), 1 — quenched&tempered (набор Q-, порог 6e-8) [Н]"),
    ("_NosHeatingRates", "0x4c72c4", "int", "число скоростей нагрева [Н]"),
    ("_nEleNumMat", "0x4c72c8", "int", "число элементов (вывод) [Н]"),
    ("_sEleInMat", "0x4c72cc", "vector<string>", "имена элементов (вывод) [Н]"),
    ("_dAlloyCompWT", "0x4c72e4", "vector<double>", "состав, масс.% (вывод) [Н]"),
    ("_HeatingRate", "0x4c72f0", "vector<double>", "список скоростей нагрева, K/s [Н]"),
    ("_dHeatRate", "0x4c7300", "double", "текущая скорость нагрева, K/s (из _HeatingRate[j]) [Н]"),
    ("_dTst", "0x4c7308", "double", "конечная T нагрева / T изотермы, K [Н]"),
    ("_dStopTime", "0x4c7310", "double", "время изотермической выдержки, с [Н]"),
    ("_dGrainSize", "0x4c7318", "double", "исходный размер зерна (только печать в заголовке) [Н]"),
)

FUNCTIONS = (
    ("_main", "0x42c8be", "0x42c9ba",
     "hp(argv[1]) → readGUI → createIN → reAust → печать времени CPU; hp — лицензионная проверка"),
    ("createIN", "0x426f9e", "0x42c174",
     "равновесный расчёт (Ae1/Ae3, доли фаз при Ae1, массивы _dGPA/_dGFAA/_dGTemp/_dTA0/_dAusMFraEq0, TMs, _dIniAusFra); вызывает thermo-библиотеку (getSummaryOut/getOnePhaseInfo/findPhaseBoundary/findFractionCurve/findFunctionCurve) — НЕ в reAust"),
    ("reAust", "0x42cb3e", "0x43248c",
     "ядро кинетики: читает reaconfig.def, CHT-цикл по скоростям нагрева, TTA или ISO-продолжение, вывод"),
    ("GetNG", "0x43248c", "0x4324ce",
     "NG = Nv·growth^p·L0^(3−p) (4 double-аргумента: Nv, growth, L0, p)"),
    ("GetX", "0x4324ce", "0x432516",
     "X(NG,x,p) = 1 − exp(−NG·x^p) (KJMA/Avrami); в exe NG берётся с обратным знаком"),
    ("dGrowthCalc", "0x432516", "0x432538",
     "k·D·ΔG/(8.3144·T) (4 double-аргумента: k, D, ΔG, T)"),
    ("readGUI", "0x432efe", "0x433...",
     "читает GUI.in: материал, состав, скорости нагрева, _dTst, _dStopTime, режимы, _dGrainSize"),
    ("dLinInter", "0x4071be", "0x407556",
     "линейная интерполяция по двум vector<double> (копии по значению) и T; вне диапазона — линейная экстраполяция крайним отрезком [В]"),
    ("readConfigFile", "0x40673e", "—", "читает configs/reaconfig.def в таблицу ключ→строка"),
    ("extractValue", "0x406eca", "—", "возвращает double по ключу [Reaustenitisation,...]"),
)


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def read_va(data: bytes, va: int, size: int) -> bytes:
    """Прочитать size байт PE по виртуальному адресу (VA)."""
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\0\0":
        raise ValueError("not a PE file")
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe + 20)[0]
    image_base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
    rva = va - image_base
    for i in range(nsec):
        off = pe + 24 + opt_size + 40 * i
        v_size, v_addr, raw_size, raw_ptr = struct.unpack_from("<IIII", data, off + 8)
        if v_addr <= rva < v_addr + max(v_size, raw_size):
            file_off = raw_ptr + (rva - v_addr)
            chunk = data[file_off:file_off + size]
            if len(chunk) != size:
                raise ValueError("VA %#x: truncated section" % va)
            return chunk
    raise ValueError("VA %#x not mapped" % va)


def read_double(data: bytes, va: int) -> tuple[float, str]:
    raw = read_va(data, va, 8)
    return struct.unpack("<d", raw)[0], raw.hex()


def parse_reaconfig(text: str) -> dict:
    """Разобрать reaconfig.def: активные [key]=value, комментарии, пустые строки."""
    lines = text.split("\n")
    entries: list[dict] = []
    comments: list[dict] = []
    blank = 0
    for lineno, line in enumerate(lines, 1):
        stripped = line.strip()
        if not stripped:
            blank += 1
            continue
        if stripped.startswith("#"):
            comments.append({"line": lineno, "text": stripped})
            continue
        if not (stripped.startswith("[") and "]=" in stripped):
            raise ValueError("непонятная строка reaconfig.def: %d: %r" % (lineno, line))
        key, value = stripped[1:].split("]=", 1)
        parts = key.split(",")
        if len(parts) != 2 or parts[0] != "Reaustenitisation":
            raise ValueError("неожиданный ключ: %r" % key)
        tail = parts[1].split("-")
        if len(tail) != 3:
            raise ValueError("неожиданный параметр: %r" % parts[1])
        set_name, model, param = tail
        entries.append({
            "line": lineno,
            "key": key,
            "param": parts[1],
            "set": set_name,
            "model": model,
            "field": param,
            "value_text": value,
            "value": float(value),
            "raw": stripped,
        })
    return {"entries": entries, "comments": comments, "blank": blank, "line_count": len(lines)}


def build_config(cfg_bytes: bytes, cfg_text: str) -> dict:
    parsed = parse_reaconfig(cfg_text)
    entries = parsed["entries"]
    if len(entries) != 16:
        raise ValueError("ожидалось 16 записей, получено %d" % len(entries))
    sets: dict[str, dict] = {}
    for set_name in ("N", "Q"):
        models: dict[str, dict] = {}
        for model in ("PTOA", "FATOA"):
            model_entries = [e for e in entries if e["set"] == set_name and e["model"] == model]
            if len(model_entries) != 4:
                raise ValueError("не 4 параметра у %s-%s" % (set_name, model))
            models[model] = {e["field"]: e["value"] for e in model_entries}
        sets[set_name] = {
            "title_ru": "normalised (нормализованное состояние)" if set_name == "N"
                       else "quenched & tempered (закалка и отпуск)",
            "models": models,
        }
    return {
        "schema": "thermogar-jmatpro-reaus-config-1",
        "attribution": ATTRIBUTION,
        "title_ru": "configs/reaconfig.def JMatPro 7: 16 параметров реаустенитизации (2 набора × 2 модели × p,Nv,k,L0)",
        "source": {
            "file": "configs/reaconfig.def",
            "origin": r"D:\JMatPro7\configs\reaconfig.def",
            "bytes": len(cfg_bytes),
            "sha256": sha256_bytes(cfg_bytes),
            "lines": parsed["line_count"],
            "newline": "CRLF" if b"\r\n" in cfg_bytes else "LF",
            "encoding": "ascii",
        },
        "comment_lines": parsed["comments"],
        "counts": {
            "entries": len(entries),
            "comments": len(parsed["comments"]),
            "blank": parsed["blank"],
            "sets": 2,
            "models_per_set": 2,
            "fields_per_model": 4,
        },
        "sets": sets,
        "entries": entries,
        "notes_ru": [
            "Строка 1: «Two sets of parameters, N for normalised and Q for quenched & tempered.»",
            "Строки 8 и 18 — закомментированные альтернативные k (N-FATOA-k=1.75e+8, Q-FATOA-k=2.0e+8); активны 1.0e+7 и 2.0e+7.",
            "p=3 во всех четырёх наборах; L0=2.5e-9 во всех; N-PTOA и N-FATOA различаются только k (3.0e7 vs 1.0e7), Q-PTOA и Q-FATOA — k (3.0e7 vs 2.0e7); Nv N=1e18, Q=5e20.",
            "p — показатель Аврами/размерность роста; L0 входит как L0^(3-p) и при p=3 сокращается (L0^0=1).",
        ],
    }


def build_model(bin_bytes: bytes) -> dict:
    literals = []
    for va, name, meaning in LITERALS:
        value, hex_le = read_double(bin_bytes, int(va, 16))
        literals.append({
            "address": va,
            "name": name,
            "value": value,
            "hex_ieee754_le": hex_le,
            "meaning_ru": meaning,
            "authority": "H",
        })
    by_name = {x["name"]: x["value"] for x in literals}
    # Контроль чтения: значения должны совпасть с тем, что видно в листингах.
    expected = {
        "D0_carbon_diffusion_m2_per_s": 1.5e-5,
        "Q_carbon_diffusion_J_per_mol": 136000.0,
        "completion_fraction": 0.999,
        "reference_temperature_K": 298.15,
        "R_gas": 8.3144,
        "minus_R_gas": -8.3144,
        "homogenisation_prefactor": 0.0003,
        "homogenisation_exponent_K": -33026.640206867516,
        "grain_growth_prefactor": 4.948e13,
        "grain_growth_exponent_K": -63900.0,
        "grain_growth_power": 0.25,
        "grain_growth_scale": 1000.0,
        "grain_growth_offset": 6.0,
        "kelvin_to_celsius": 273.15,
        "three_in_GetNG": 3.0,
        "minus_one_initial_fill": -1.0,
        "ferrite_stage_start_fraction_normalised": 0.1,
        "ferrite_stage_initial_pearlite_threshold": 0.01,
        "homogenisation_integral_limit_N": 3e-7,
        "homogenisation_integral_limit_Q": 6e-8,
        "homogenisation_austenite_fraction_threshold": 0.95,
        "tta_end_fraction": 0.99,
    }
    for k, v in expected.items():
        if by_name[k] != v:
            raise ValueError("литерал %s: PE даёт %r, ожидалось %r" % (k, by_name[k], v))

    globals_out = {
        name: {"address": va, "type": typ, "meaning_ru": meaning, "authority": "H" if not name.startswith("_dG") else "H/В"}
        for name, va, typ, meaning in GLOBALS
    }
    functions_out = {
        name: {"address": start, "end": end, "role_ru": role}
        for name, start, end, role in FUNCTIONS
    }
    model = {
        "schema": "thermogar-jmatpro-reaus-model-1",
        "attribution": ATTRIBUTION,
        "title_ru": "Реаустенитизация JMatPro 7 (reaus.exe): модель, аргументы dGrowthCalc, константы с адресами",
        "binary": {
            "file": "reaus.exe",
            "origin": r"D:\JMatPro7\reaus.exe",
            "bytes": len(bin_bytes),
            "sha256": sha256_bytes(bin_bytes),
            "format": "PE32 x86, MinGW GCC, COFF-символы, x87 (float10)",
            "analysis": "REA 6.9.0 + Ghidra 12.2 через `rea function reAust` и `rea decompile-all`; статически, без запуска, 17.12.2026",
        },
        "source_documents": [
            r"D:\Pets\JMatPro Reverse\extract\OTCHET_KOD.md §2",
            r"D:\Pets\JMatPro Reverse\extract\OTCHET_TEKST.md (reaconfig.def)",
            r"D:\Pets\JMatPro Reverse\extract\SVODKA.md",
            r"D:\Pets\JMatPro Reverse\extract\PERENOS_FUNKCIONALA.md",
            r"D:\Pets\JMatPro Reverse\extract\json\configs\reaconfig.def.json",
        ],
        "notation_ru": {
            "N": "normalised — нормализованное состояние (комментарий строки 1 reaconfig.def)",
            "Q": "quenched & tempered — закалка+отпуск (там же)",
            "PTOA": "Pearlite TO Austenite — перлит→аустенит (стадия 1; первая и единственная при _bNoF/_bNoCm)",
            "FATOA": "Ferrite+Austenite TO Austenite — феррит+аустенит→аустенит (стадия 2)",
            "p": "показатель Аврами/размерность роста в GetNG (Nv·g^p·L0^(3−p)) и в GetX (1−exp(−NG·x^p)); во всех наборах 3 [Н+В]",
            "Nv": "эффективная плотность мест зарождения, м^-3 (в GetNG умножает g^p·L0^(3−p)); N=1e18, Q=5e20 [Н+В]",
            "k": "константа скорости роста, множитель D·ΔG/(RT) в dGrowthCalc; PTOA 3e7, FATOA 1e7 (N)/2e7 (Q) [Н+В]",
            "L0": "характерная длина нормировки, м; входит как L0^(3−p); при p=3 не влияет (L0^0=1); 2.5e-9 [Н+В]",
        },
        "functions": functions_out,
        "dGrowthCalc": {
            "address": "0x432516",
            "range": "0x432516-0x432537",
            "signature": "float10 __cdecl dGrowthCalc(double param_1, double param_2, double param_3, double param_4)",
            "formula": "(param_1 * param_2 * param_3) / 8.3144 / param_4",
            "arguments_ru": [
                {"param": "param_1", "caller_local": "local_f4 (PTOA) / local_114 (FATOA)", "value": "k из reaconfig ([N|Q]-[PTOA|FATOA]-k)", "meaning_ru": "[Н] k — константа скорости роста; в произведении с D·ΔG/(RT)"},
                {"param": "param_2", "caller_local": "local_34 (asm [EBP-0x30])", "value": "D(T)=1.5e-5·exp(−136000/(8.3144·T)) м²/с", "meaning_ru": "[В] коэффициент диффузии углерода в аустените; D0 и Q — литералы 0x4c17d0/0x4c17d8, R — 0x4c1878/0x4c1820"},
                {"param": "param_3", "caller_local": "local_17c (PTOA); local_1b4 (FATOA)", "value": "PTOA: dLinInter(_dGTemp,_dGPA,T); FATOA: (1−min(f_A,0.01)?)·dLinInter(_dGTemp,_dGFAA,T), точно: (1−f_A)·ΔG_FAA, а при f_A≥0.01 → 0.99·ΔG_FAA", "meaning_ru": "[В] движущая сила (Дж/моль), зависящая от T; для FATOA умножена на (1−доля аустенита), но снизу ограничена множителем 0.99"},
                {"param": "param_4", "caller_local": "_dTempCHT[i] / _dTempISO[i]", "value": "T, K", "meaning_ru": "[Н] абсолютная температура"},
            ],
            "result_meaning_ru": "Эффективная скорость роста (в коде обозначена local_174/local_18c); [В] размерность м/с, если k имеет размерность 1/м. В exe k — просто число из reaconfig с единицами, не подписанными в коде.",
            "note_ru": "8.3144 — литерал в .rdata по 0x4c1878 (и −8.3144 по 0x4c1820 в экспоненте D).",
        },
        "GetNG": {
            "address": "0x43248c",
            "range": "0x43248c-0x4324cc",
            "signature": "float10 __cdecl GetNG(double param_1, double param_2, double param_3, double param_4)",
            "formula": "param_1 * param_2^param_4 * param_3^(3−param_4)  =  Nv · growth^p · L0^(3−p)",
            "arguments_ru": ["param_1 = Nv (local_ec / local_10c)", "param_2 = growth rate (local_174 / local_18c)", "param_3 = L0 (local_fc / local_11c)", "param_4 = p (local_e4 / local_104)"],
            "meaning_ru": "Коэффициент Аврами NG (размерность с^-p при Nv м^-3, g м/с, L0 м). При p=3: NG=Nv·g^3, L0 не влияет. Множитель 3.0 — литерал 0x4c1870.",
        },
        "GetX": {
            "address": "0x4324ce",
            "range": "0x4324ce-0x432514",
            "signature": "float10 __cdecl GetX(double param_1, double param_2, double param_3)",
            "formula": "1 − exp(−param_1 · param_2^param_3)   (param_1=NG, param_2=x, param_3=p)",
            "meaning_ru": "KJMA/Avrami: доля превращения f=1−exp(−NG·x^p). x — эффективное время/координата Аврами. Ghidra теряет знак (XOR со знаком), но asm/формула: exp(pow(x,p)·(−NG)).",
        },
        "dLinInter": {
            "address": "0x4071be",
            "semantics_ru": "dLinInter(xs, ys, x): линейная интерполяция по соседним узлам (векторы передаются по значению); вне [min,max] — линейная экстраполяция первым/последним отрезком [В].",
            "usage_ru": "PTOA: dLinInter(_dGTemp,_dGPA,T); FATOA: dLinInter(_dGTemp,_dGFAA,T) и dLinInter(_dTA0,_dAusMFraEq0,T).",
        },
        "literals": literals,
        "globals": globals_out,
        "algorithm_ru": {
            "summary": "reAust читает configs/reaconfig.def через readConfigFile, выбирает набор N/Q по _InitMicroType (0→N, 1→Q) и четыре пары (p,Nv,k,L0); для каждой _HeatingRate[j] строит CHT-сетку от 298.15 K до _dTst с шагом 1 K; затем по _nCalType либо пишет TTA-сводку, либо продолжает изотермическую выдержку и пишет temp/reaust.out.",
            "initialization": [
                "R=8.3144; D0=1.5e-5; Qd=136000; _nNumCHT=floor((_dTst−298.15)/1.0)+1; _dTempCHT[i]=298.15+i·1.0 K; _dTimeCHT[i]=(_dTempCHT[i]−298.15)/_dHeatRate; D_i=D0·exp(−Qd/(R·T_i)) (asm: exp(Qd/(−R·T))).",
                "_dAusFraCHT[i]=0; _dPeaFraCHT[i]=_dPeaFraTPs; _dFerFraCHT[i]=_dFerFraTPs; tmpA[i]=tmpC[i]=0 — в начале каждого шага.",
                "Флаги на скорость нагрева: p_not_started=1, f_not_started=1, p_complete=0, f_complete=0; локальные доли f_P=f_F=0; порог старта FATOA local_134 = 0.1 if _bNoCm==0 else 0.0.",
                "Если T_i ≤ _dTPs (Ae1): _dAusFraCHT[i]=_dIniAusFra, _dPeaFraCHT[i]=_dPeaFraTPs, _dFerFraCHT[i]=_dFerFraTPs (равновесные исходные доли).",
                "Если T_i ≥ _dTMs: _dAusFraCHT[i]=1, _dPeaFraCHT[i]=_dFerFraCHT[i]=0, p_complete=f_complete=1.",
            ],
            "pearlite_stage_PTOA": [
                "ΔG=dLinInter(_dGTemp,_dGPA,T_i); g=max(0, dGrowthCalc(k_PTOA,D_i,ΔG,T_i)); NG=GetNG(Nv_PTOA,g,L0_PTOA,p_PTOA); dt=_dTimeCHT[i]−_dTimeCHT[i−1]=1/_dHeatRate.",
                "Первый активный шаг (p_not_started=1): f_P=GetX(NG,dt,p_PTOA); завершение здесь НЕ проверяется.",
                "Последующие шаги: если NG>0: x=(−ln(1−f_P)/NG)^(1/p) [при f_P=1 → x=+∞, GetX→1]; f_old=GetX(NG,x,p); f_new=GetX(NG,x+dt,p); f_P+=f_new−f_old; если f_P≥0.999 → p_complete=1, f_P=1.0.",
                "_dPeaFraCHT[i]=(1−f_P)·_dPeaFraTPs; tmpA[i]=f_P·_dPeaFraTPs. Если p_complete уже был на входе шага: _dPeaFraCHT[i]=0, tmpA[i]=_dPeaFraTPs.",
                "Смысл: это НЕ классическое суммирование — x пересчитывается из текущей доли при текущем NG; NG(T) и f пересчитываются на каждом шаге.",
            ],
            "ferrite_stage_FATOA": [
                "Выполняется, только если f_P ≥ local_134 (0.1 при _bNoCm==0, иначе 0) и _bNoF==0; иначе _dAusFraCHT[i]=tmpA[i] (и феррит остаётся _dFerFraTPs).",
                "ΔG_F=dLinInter(_dGTemp,_dGFAA,T_i); Aeq=dLinInter(_dTA0,_dAusMFraEq0,T_i).",
                "Первый активный шаг (f_not_started=1): _dAusFraCHT[i]=_dAusFraCHT[i−1]+_dIniAusFra; fac=(1−_dAusFraCHT[i]); если _dAusFraCHT[i]≥0.01 → fac=0.99; g=max(0,dGrowthCalc(k_FATOA,D_i,fac·ΔG_F,T_i)); NG=GetNG(Nv_FATOA,g,L0_FATOA,p_FATOA); f_F=GetX(NG,dt,p_FATOA); f_F:=min(f_F,1.0).",
                "Последующие шаги: fac=(1−_dAusFraCHT[i−1]); если _dAusFraCHT[i−1]≥0.01 → fac=0.99; g/NG как выше; x=(−ln(1−f_F)/NG)^(1/p); f_F+=GetX(NG,x+dt,p)−GetX(NG,x,p); f_F:=min(f_F,1.0).",
                "tmpC[i]=f_F·_dFerFraTPs; _dAusFraCHT[i]=tmpA[i]+tmpC[i]+_dIniAusFra; если _dAusFraCHT[i]>Aeq → _dAusFraCHT[i]=Aeq (верхний предел равновесия); _dFerFraCHT[i]=1−_dPeaFraCHT[i]−_dAusFraCHT[i].",
                "Предел fac=0.99 — особенность exe (не (1−f)); в отчёте помечено [Н].",
            ],
            "isothermal_branch": [
                "Выполняется при _nCalType≠1 после CHT-цикла по всем скоростям. Начальные значения ISO берутся из последней скорости нагрева: _dAusFraISO[0]=_dAusFraCHT[last], _dPeaFraISO[0]=_dPeaFraCHT[last], _dFerFraISO[0]=_dFerFraCHT[last], _dTimeISO[0]=_dTimeCHT[last], _dTempISO[0]=_dTst; локальные f_P,f_F,флаги и tmpA/tmpC продолжаются с последнего CHT-шага.",
                "_dTempISO[i]=_dTst; _dTimeISO[i]=_dTimeISO[0]+i·1 с; число шагов floor(_dStopTime/1.0)+1; ветви те же (если _dTst≥_dTMs → полный аустенит сразу).",
                "Для ISO пороги TTA не считаются (TTA-ветка уходит раньше); в reaust.out печатаются CHT- и ISO-таблицы.",
            ],
            "tta_summary_mode": "При _nCalType==1 после CHT для каждой скорости: TTAStartTemp=первая T с _dAusFraCHT>0.01; TTAEndTemp=первая T с _dAusFraCHT>0.99; TTAHomogTemp=первая T с _dAusFraCHT>0.95, для которой накопленный Σ sqrt(0.0003·Δt·exp(−33026.640206867516/T_i)) превысил 3e-7 (N) или 6e-8 (Q). Пишется temp/tta.out.",
            "homogenisation_and_grain_size": [
                "Выходные (второй проход по массивам, для CHT и ISO одинаково): при _dAusFraCHT[i]>0.95 накапливается Hom += sqrt(0.0003·Δt·exp(−33026.640206867516/T_i)); Δt=1/_dHeatRate для CHT, Δt=_dTimeISO[i]·1 для ISO (в ISO в сумму идёт абсолютное время шага, а не разность) [Н].",
                "Флаг Homogenised: Hom > 3e-7 при _InitMicroType==0, либо Hom > 6e-8 при _InitMicroType==1.",
                "Размер зерна при _dAusFraCHT[i]≥0.999: d = 6.0 + 1000.0·pow(K_grain·t_eff·exp(−63900.0/T_i), 0.25), K_grain=4.948e13. t_eff для CHT: первый шаг 1/_dHeatRate, далее t_i−t_start (t_start — время первого достижения 0.999); для ISO: t_i−t_start аналогично. Пока флаг не достигнут, d не обновляется (в reaust.out печатается текущее значение).",
                "Эти формулы относятся к выводу и не влияют на доли фаз.",
            ],
            "output_columns_ru": "temp/reaust.out: Material type, Alloy composition (wt%), Heating rate (1/s), Grain size (m) [исходный __dGrainSize], Number of heating steps, Number of iso time steps; строки CHT и ISO с T(K), time(s), Pearlite, Ferrite, Austenite, Homogenised, Grain size; Label = Temp(K)^time(s)^Pearlite^Ferrite^Austenite^Homogenised^Grain size. temp/tta.out: Heating rate ^ TTAStartTemp ^ TTAEndTemp ^ TTAHomogTemp.",
        },
        "equilibrium_inputs_ru": {
            "who_supplies": "createIN (0x426f9e), вызываемый из _main до reAust, считает равновесие термодинамической библиотекой JMatPro (getSummaryOut/getOnePhaseInfo/findPhaseBoundary/findFractionCurve/findFunctionCurve). reAust.exe сам TDB не читает: он только использует готовые глобалы.",
            "TPs": "Ae1 = min(__Tcm, __TFs), где __Tcm=findPhaseBoundary('CEMENTITE'), __TFs=findPhaseBoundary('FERRITE') (createIN, печать «Ae1 temperature is»).",
            "TMs": "максимальная T межкритического интервала (createIN печатает «A3 temperature is» для max(__Tcm,__TFs); отдельно находит «Massive transformation temperature is» для FERRITE и пишет в __TMs).",
            "phase_fractions": "_dPeaFraTPs и _dFerFraTPs — доли равновесных фаз при Ae1, нормированные на сумму: Fer=Fer/(Fer+Pea), Pea=1−Fer. Если перлита нет (_bNoCm=1): Pea=0, _dIniAusFra=1−Fer. Если феррита нет (__TFs<__Tcm): Fer=0, _bNoF=1 (только перлит).",
            "tables": "_dGTemp/_dGPA/_dGFAA — из getSummaryOut + findFunctionCurve (драйв. силы); _dTA0/_dAusMFraEq0 — из findFractionCurve('AUSTENITE'), 2000 точек; конкретные значения в exe не вшиты, а считаются из базы JMatPro.",
            "tdb_ru": "TDB JMatPro (databases/jmatpro/*.tdb, волна 27-А) — альтернативный источник равновесия для автономного вызова модуля; адаптер pycalphad в модуле даёт только равновесную долю FCC/оценку границ и НЕ заменяет createIN.",
        },
        "open_questions_ru": [
            "Физический смысл k (единицы) в коде не подписан; в формуле он множит D·ΔG/(RT). Мы называем его константой скорости роста; размерность [1/м] получается только если dGrowthCalc — скорость (м/с).",
            "L0 в GetNG входит как L0^(3−p); при всех p=3 из reaconfig он численно сокращается. Альтернативные p не документированы.",
            "Откуда берутся _dGPA/_dGFAA (какая именно термодинамическая величина: разность G фаз, химические потенциалы, нормировка) — в reaus.exe не вычисляется; createIN вызывает термодинамическую библиотеку, её исходники закрыты. Названия таблиц и использование в dGrowthCalc — по коду [В].",
            "Точный смысл «Homogenised» и формула роста зерна (константы 4.948e13, 63900, 0.25, 6, 1000) в документации не подписаны; мы воспроизводим код [Н]. Единицы вывода Grain size в коде не указаны.",
            "TTAHomogTemp — не температура гомогенизации в строгом смысле, а первая T, где f_A>0.95 и накопленный sqrt-интеграл превысил порог; так в коде [Н].",
            "В ISO-ветке при первом достижении f_A≥0.999 размер зерна считается по абсолютному времени шага (t_i−t_start), а накопление homog-интеграла использует абсолютное время шага, не Δt [Н] (может быть особенностью оригинального кода, не баг переноса).",
            "Численная сверка с лицензионным JMatPro не выполнялась (exe не запускался, hp в _main).",
        ],
    }
    return model


def write_json(path: Path, data: dict) -> None:
    text = json.dumps(data, ensure_ascii=False, indent=2) + "\n"
    path.write_bytes(text.encode("utf-8"))


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--source-dir", default=None,
                    help="каталог установки JMatPro 7 (по умолчанию D:\\JMatPro7)")
    ap.add_argument("--out", default=str(OUT_DEFAULT))
    args = ap.parse_args()
    if args.source_dir:
        src = Path(args.source_dir)
        bin_path = src / "reaus.exe"
        cfg_path = src / "configs" / "reaconfig.def"
    else:
        bin_path, cfg_path = BIN_DEFAULT, CFG_DEFAULT
    bin_bytes = bin_path.read_bytes()
    cfg_bytes = cfg_path.read_bytes()
    if len(bin_bytes) != EXPECTED_BIN_BYTES or sha256_bytes(bin_bytes) != EXPECTED_BIN_SHA256:
        raise SystemExit("reaus.exe не совпал с ожидаемым (размер/sha256)")
    if len(cfg_bytes) != EXPECTED_CFG_BYTES or sha256_bytes(cfg_bytes) != EXPECTED_CFG_SHA256:
        raise SystemExit("reaconfig.def не совпал с ожидаемым (размер/sha256)")
    cfg_text = cfg_bytes.decode("ascii").replace("\r\n", "\n")
    if cfg_text.endswith("\n"):
        cfg_text = cfg_text[:-1]
    config = build_config(cfg_bytes, cfg_text)
    model = build_model(bin_bytes)
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    write_json(out / "reaconfig.json", config)
    write_json(out / "reaus_model.json", model)
    files = []
    for name in ("reaconfig.json", "reaus_model.json"):
        blob = (out / name).read_bytes()
        files.append({"name": name, "bytes": len(blob), "sha256": sha256_bytes(blob)})
    manifest = {
        "schema": "thermogar-jmatpro-reaus-manifest-1",
        "attribution": ATTRIBUTION,
        "exporter": "tools/jmatpro_reaus_export.py",
        "exporter_version": EXPORTER_VERSION,
        "source_directory": r"D:\JMatPro7",
        "files": files,
        "raw_sources": {
            "reaus.exe": {"bytes": len(bin_bytes), "sha256": sha256_bytes(bin_bytes)},
            "configs/reaconfig.def": {"bytes": len(cfg_bytes), "sha256": sha256_bytes(cfg_bytes)},
        },
        "counts": {
            "config_entries": config["counts"]["entries"],
            "config_comments": config["counts"]["comments"],
            "config_blank_lines": config["counts"]["blank"],
            "parameter_sets": 2,
            "models_per_set": 2,
            "fields_per_model": 4,
            "literal_doubles": len(model["literals"]),
            "globals": len(model["globals"]),
            "functions": len(model["functions"]),
        },
        "notes_ru": "Данные JMatPro 7 (configs/reaconfig.def, константы reaus.exe) перенесены с атрибуцией; exe не запускался. reaconfig: 16 записей = N/Q × PTOA/FATOA × p,Nv,k,L0; 3 комментария (строки 1, 8, 18), 2 пустые строки. Модель: KJMA/Avrami f=1−exp(−NG·x^p), NG=Nv·g^p·L0^(3−p), g=k·D(T)·ΔG_eff/(R·T), D=D0·exp(−Q/(R·T)).",
    }
    write_json(out / "_manifest.json", manifest)
    print("written:", ", ".join(str(out / n) for n in ("reaconfig.json", "reaus_model.json", "_manifest.json")))
    print("config entries:", config["counts"]["entries"], "literals:", len(model["literals"]), "globals:", len(model["globals"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

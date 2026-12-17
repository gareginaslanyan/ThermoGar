#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""Экспорт конфигов JMatPro 7 для отпуска (temper.exe, волна 27-Ж).

Читает ``configs/sh.cfg`` из установленного JMatPro 7 и пишет
детерминированные JSON в ``configs/jmatpro_temper/``:

* ``sh_cfg.json`` — все 100 записей ``[key]=value`` дословно, с номерами
  строк, комментариями и sha256 сырого файла;
* ``temper_model.json`` — константы и глобалы ``temper.exe``, извлечённые
  статически (Ghidra 12.2 через REA 6.9.0, 17.12.2026), с адресами;
* ``_manifest.json`` — атрибуция JMatPro 7 и sha256 всех файлов.

Ни одно значение не придумывается: числа ``sh.cfg`` переносятся как
строки и как float, литералы ``temper.exe`` читаются из PE по VA.

Запуск из корня рабочего дерева:
    python -B -X utf8 tools/jmatpro_temper_export.py
    python -B -X utf8 tools/jmatpro_temper_export.py --source-dir D:\\JMatPro7\\configs
"""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT_DEFAULT = ROOT / "configs" / "jmatpro_temper"
BIN_DEFAULT = Path(r"D:\JMatPro7\temper.exe")
CFG_DEFAULT = Path(r"D:\JMatPro7\configs\sh.cfg")

EXPORTER_VERSION = "1.0"
ATTRIBUTION = (
    "JMatPro 7, Sente Software Ltd. (configs/sh.cfg, temper.exe). The right "
    "holder allowed use of the data in ThermoGar with attribution in the "
    "user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, section 3). "
    "Configuration values are copied unchanged from the JMatPro 7 files; "
    "the temper.exe constants are transcribed from static analysis "
    "(REA 6.9.0 + Ghidra 12.2). The binary was not executed."
)
ATTRIBUTION_RU = (
    "JMatPro 7, Sente Software Ltd. (configs/sh.cfg, temper.exe). "
    "Правообладатель разрешил использование данных в ThermoGar с "
    "атрибуцией в руководстве пользователя (JMatPro Reverse, "
    "PERENOS_FUNKCIONALA.md, §3). Значения sh.cfg перенесены без "
    "изменений; константы temper.exe — транскрипт статического анализа "
    "(REA 6.9.0 + Ghidra 12.2). Бинарь не запускался."
)

EXPECTED_BIN_SHA256 = (
    "d67100312ee87ef74ad267b70120869163203f0f9cc8391af8d67362663c9d73")
EXPECTED_SHC_SHA256 = (
    "f902d609b7f52fc6260ee20b98e2a9e417c6a7f49be73cda28299762b81e9208")

ENTRY_RE = re.compile(r"^\[([^\]]+)\]\s*=\s*(.*)$")

# Глобалы .data, которые calcTemper читает как физические параметры.
# Значения — начальные байты PE (readConfigFile ключей с такими именами в
# sh.cfg не находит, поэтому они и остаются значениями по умолчанию).
GLOBAL_DEFAULTS = (
    ("TaylorFactor", "0x4e8010", "M — фактор Тейлора (сдвиг↔растяжение) [В]"),
    ("BurgersVector", "0x4e8018", "b — вектор Бюргерса, м [В]"),
    ("NumberNucleationSite", "0x4e8020", "число мест зародышеобразования, м^-3 [В]"),
    ("D0_CarbonDiffusion", "0x4e8028", "D0 диффузии C, м²/с [В]"),
    ("Q_CarbonDiffusion", "0x4e8030", "Q диффузии C со знаком минус, Дж/моль [В]"),
    ("GasConstant", "0x4e8038", "R, Дж/(моль·К) [В]"),
    ("MolarVolumeCementite", "0x4e8040", "Vm цементита, м³/моль [В]"),
    ("InterfacialEnergyCementite", "0x4e8048", "σ цементита (литерал; размерность в коде не выяснена) [В]"),
    ("DeltaCementite", "0x4e8050", "Δ движущая сила цементита [В]"),
    ("CoherencyCementite", "0x4e8058", "когерентность цементита [В]"),
)

# Литералы x87 в calcTemper / dCemStrength / dOrowan (double по адресу).
MODEL_LITERALS = {
    "calcTemper": (
        ("0x4ef210", "pow_exponent_1_over_3"),
        ("0x4ef218", "initial_radius_prefactor"),
        ("0x4ef220", "metres_to_nanometres"),
        ("0x4ef228", "growth_exponent_per_K"),
        ("0x4ef230", "growth_prefactor_s_per_m"),
        ("0x4ef238", "three"),
        ("0x4ef240", "five"),
        ("0x4ef248", "eight"),
        ("0x4ef250", "nine"),
        ("0x4ef258", "kelvin_offset_273_15"),
        ("0x4ef260", "ferrite_strength_slope_per_K"),
        ("0x4ef268", "ferrite_strength_at_273K_MPa"),
        ("0x4ef270", "MPa_to_Pa"),
        ("0x4ef278", "HRc_sqrt_offset_Hv"),
        ("0x4ef280", "square_root_exponent"),
        ("0x4ef288", "HRc_numerator_1659_2"),
        ("0x4ef290", "HRc_intercept_122"),
    ),
    "dCemStrength": (
        ("0x4ec308", "two"),
        ("0x4ec310", "three"),
        ("0x4ec318", "three_halves"),
        ("0x4ec320", "one_half"),
        ("0x4ec328", "three_over_two_pi"),
    ),
    "dOrowan": (
        ("0x4ec2d0", "two"),
        ("0x4ec2d8", "two_pi_over_three"),
        ("0x4ec2e0", "one_point_two_three"),
        ("0x4ec2e8", "sqrt_eight_over_three"),
        ("0x4ec2f0", "one_point_two"),
        ("0x4ec2f8", "two_pi_digits_6_283186"),
        ("0x4ec300", "zero_point_eight_four"),
    ),
    "getEqMFraM3C": (
        ("0x4eef50", "m3c_per_carbon"),
        ("0x4eef58", "hundred"),
        ("0x4eef60", "m3c_intercept"),
    ),
    "getSHValue_wrapper": (
        ("0x4ec000", "temperature_K_298_15"),
    ),
    "ys_to_ts": (
        ("0x4ec0e8", "reference_temperature_K_298_15"),
        ("0x4ec0f0", "fraction_lower_floor_0_0001"),
        ("0x4ec0f8", "base_40"),
        ("0x4ec100", "numerator_12_5"),
    ),
    "ys_to_h": (
        ("0x4ec110", "reference_temperature_K_298_15"),
        ("0x4ec118", "fraction_lower_floor_0_0001"),
        ("0x4ec120", "base_40"),
        ("0x4ec128", "divide_9_8"),
    ),
}

ADDRESSES = {
    "calcTemper": "0x425b2e",
    "iniCoarsenParams": "0x42577a",
    "dCemStrength": "0x403cec",
    "dOrowan": "0x403c4e",
    "getEqMFraM3C": "0x425b0e",
    "getSHValue": "0x4013de",
    "getSHValue_second_overload": "0x4015ce",
    "ys_to_ts": "0x401fc4",
    "ys_to_ts_second_overload": "0x4020ac",
    "ys_to_h": "0x4020d0",
    "getYS": "0x4280ee",
    "readIn": "0x42b9ee",
    "readConfigFile": "0x40272e",
    "_main": "0x42b76e",
}


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


class _PE:
    """Минимальный read-only PE32-маппер VA→файл для double-литералов."""

    def __init__(self, data: bytes):
        self.data = data
        e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
        if data[e_lfanew:e_lfanew + 4] != b"PE\0\0":
            raise ValueError("не PE")
        coff = e_lfanew + 4
        sections = struct.unpack_from("<H", data, coff + 2)[0]
        opt_size = struct.unpack_from("<H", data, coff + 16)[0]
        opt = coff + 20
        magic = struct.unpack_from("<H", data, opt)[0]
        if magic != 0x10B:
            raise ValueError("ожидался PE32")
        self.image_base = struct.unpack_from("<I", data, opt + 28)[0]
        section_table = opt + opt_size
        self.sections = []
        for index in range(sections):
            off = section_table + index * 40
            name = data[off:off + 8].rstrip(b"\0").decode("ascii", "replace")
            vsize, vaddr, raw_size, raw_ptr = struct.unpack_from(
                "<IIII", data, off + 8)
            self.sections.append((name, vaddr, vsize, raw_size, raw_ptr))

    def _offset(self, va: int) -> int:
        rva = va - self.image_base
        for _name, vaddr, vsize, raw_size, raw_ptr in self.sections:
            if vaddr <= rva < vaddr + max(vsize, raw_size):
                return raw_ptr + (rva - vaddr)
        raise ValueError(f"VA {va:#x} не отображён")

    def double(self, va: int) -> float:
        return struct.unpack_from("<d", self.data, self._offset(va))[0]

    def raw8(self, va: int) -> str:
        off = self._offset(va)
        return self.data[off:off + 8].hex()


def _num_or_none(text: str):
    try:
        value = float(text)
    except (TypeError, ValueError):
        return None
    if math.isnan(value) or math.isinf(value):
        return None
    return value


def parse_sh_cfg(path: Path) -> dict:
    raw = path.read_bytes()
    text = raw.decode("utf-8")
    lines = text.splitlines()
    entries = []
    comments = []
    blank = 0
    for lineno, line in enumerate(lines, 1):
        stripped = line.strip()
        if not stripped:
            blank += 1
            continue
        if stripped.startswith("#"):
            comments.append({"line": lineno, "text": stripped})
            continue
        match = ENTRY_RE.match(stripped)
        if not match:
            raise ValueError(f"{path}:{lineno}: не [key]=value: {line!r}")
        key, value_text = match.group(1).strip(), match.group(2).strip()
        group = key.split("-", 1)[0]
        entries.append({
            "line": lineno,
            "key": key,
            "group": group,
            "alloy_or_property": key.split("-", 1)[1] if "-" in key else "",
            "value_text": value_text,
            "value_float": _num_or_none(value_text),
            "raw": stripped,
        })
    by_group: dict[str, dict[str, float]] = {}
    for item in entries:
        if item["value_float"] is not None:
            by_group.setdefault(item["group"], {})[item["alloy_or_property"]] = (
                item["value_float"])
    return {
        "schema": "thermogar-jmatpro-temper-sh-cfg-1",
        "attribution": ATTRIBUTION,
        "title_ru": "configs/sh.cfg JMatPro 7: коэффициенты пересчёта прочности/твёрдости, FStr и верхние пределы",
        "source": {
            "file": "configs/sh.cfg",
            "origin": str(path),
            "bytes": len(raw),
            "sha256": sha256_bytes(raw),
            "lines": len(lines),
            "newline": "CRLF" if b"\r\n" in raw else "LF",
        },
        "entry_count": len(entries),
        "counts": {
            "entries": len(entries),
            "groups": len(by_group),
            "comments": len(comments),
            "blank": blank,
        },
        "comments": comments,
        "entries": entries,
        "by_group": by_group,
        "notes_ru": [
            "Это единственный конфиг, который calcTemper передаёт в readConfigFile (строка 'configs/sh.cfg').",
            "Ключей TaylorFactor/BurgersVector/NumberNucleationSite/D0/Q/GasConstant/MolarVolume/InterfacialEnergy/Delta/Coherency в sh.cfg НЕТ. Эти глобалы берутся из .data temper.exe (см. temper_model.json → global_defaults).",
            "CoefA..E — коэффициенты пересчёта YS→Hv (комментарий файла: A — constant, B — linear, C — log, D — T, E — T^2); смысл T и точную формулу даёт getSHValue (см. temper_model.json).",
            "FStrA/FStrB и maxValue-* используются getSHValue для пересчёта YS→TS и ограничения сверху; точная формула — в temper_model.json.",
        ],
    }


def build_model(binary: Path, sh_cfg_path: Path) -> dict:
    raw = binary.read_bytes()
    digest = sha256_bytes(raw)
    if digest != EXPECTED_BIN_SHA256:
        raise ValueError(
            f"{binary}: sha256 {digest} != ожидаемого {EXPECTED_BIN_SHA256}")
    if sh_cfg_path.exists():
        sh_digest = sha256_bytes(sh_cfg_path.read_bytes())
        if sh_digest != EXPECTED_SHC_SHA256:
            raise ValueError(
                f"{sh_cfg_path}: sha256 {sh_digest} != {EXPECTED_SHC_SHA256}")
    pe = _PE(raw)
    globals_out = {}
    for name, address, meaning in GLOBAL_DEFAULTS:
        va = int(address, 16)
        globals_out[name] = {
            "address": address,
            "value": pe.double(va),
            "hex_ieee754_le": pe.raw8(va),
            "meaning_ru": meaning,
            "authority": "H",
        }
    literals_out = {}
    for function, rows in MODEL_LITERALS.items():
        items = {}
        for address, role in rows:
            va = int(address, 16)
            items[role] = {
                "address": address,
                "value": pe.double(va),
                "hex_ieee754_le": pe.raw8(va),
                "authority": "H",
            }
        literals_out[function] = items
    return {
        "schema": "thermogar-jmatpro-temper-model-1",
        "attribution": ATTRIBUTION,
        "title_ru": "Отпуск JMatPro 7 (temper.exe): восстановленная модель, константы с адресами",
        "binary": {
            "file": "temper.exe",
            "origin": str(binary),
            "bytes": len(raw),
            "sha256": digest,
            "format": "PE32 x86, MinGW GCC, COFF-символы и x87",
            "analysis": "REA 6.9.0 + Ghidra 12.2 (статически, без запуска), 17.12.2026",
        },
        "addresses": ADDRESSES,
        "global_defaults": globals_out,
        "literals": literals_out,
        "globals": {
            "dMatYS": {"address": "0x4f7110", "meaning_ru": "YS матрицы при RT, Па; getYS читает из coldfire.out в МПа и умножает на 1e6; calcTemper напрямую не использует"},
            "dEqMFraM3C0": {"address": "0x4f7148", "meaning_ru": "равновесная мольная доля M3C (результат getEqMFraM3C)"},
            "dMatSM": {"address": "0x4f7118", "meaning_ru": "SM (сдвиговый модуль G) матрицы при RT, Па; getYS 0x4280ee читает из coldfire.out для FERRITE в ГПа и умножает на 1e9; параметр G модели"},
            "dMatYM": {"address": "0x4f7120", "meaning_ru": "YM (модуль Юнга E) матрицы при RT, Па; getYS: ×1e9 из ГПа"},
            "dMatBM": {"address": "0x4f7128", "meaning_ru": "BM (объёмный модуль B) матрицы при RT, Па; getYS: ×1e9 из ГПа"},
            "dMatPR": {"address": "0x4f7130", "meaning_ru": "PR (коэффициент Пуассона ν) матрицы при RT, безразмерный; getYS без масштаба"},
            "nCalType": {"address": "0x4f71a0", "meaning_ru": "0 — сетка T×t, 1 — шаги отпуска"},
            "sAlloyName": {"address": "0x4f71ac", "meaning_ru": "имя сплава для temper.out"},
            "nTpTempStep": {"address": "0x4f71e8", "meaning_ru": "число температур"},
            "nTpTimeStep": {"address": "0x4f71ec", "meaning_ru": "число времён"},
            "dTpTemp": {"address": "0x4f7218", "meaning_ru": "std::vector<double> температур, K"},
            "dTpTime": {"address": "0x4f7224", "meaning_ru": "std::vector<double> времён, с"},
            "dCarbonWT": {"address": "0x4f7230", "meaning_ru": "массовая доля C в стали (0..1), НЕ масс.%; mass.% = value*100"},
            "coefA": {"address": "0x4f7010", "meaning_ru": "текущий CoefA сплава (getSHValue 0x4015ce), используется ys_to_ts/ys_to_h"},
            "coefB": {"address": "0x4f7018", "meaning_ru": "текущий CoefB сплава"},
            "coefC": {"address": "0x4f7020", "meaning_ru": "текущий CoefC сплава; ys_to_h"},
            "coefD": {"address": "0x4f7028", "meaning_ru": "текущий CoefD сплава"},
            "coefE": {"address": "0x4f7030", "meaning_ru": "текущий CoefE сплава"},
        },
        "formulas_ru": {
            "x_C": "В calcTemper __dCarbonWT передаётся прямо в getEqMFraM3C и там умножается на 100.0; это массовая ДОЛЯ (0..1), не масс.%. mass.% = x_C*100. readIn (0x42b9ee) присваивает __dCarbonWT значение C из temp/GUI.dat без масштабирования; следовательно, состав в GUI.dat — массовые доли [В по формуле getEq].",
            "equilibrium_m3c": "f = (x_C*0.15575)*100.0 + (-0.0025)  [getEqMFraM3C 0x425b0e; литералы 0x4eef50/58/60]",
            "initial_radius": "r0 = pow(0.2387318563789152*(f/NumberNucleationSite), 1/3), м; N=5e21 [calcTemper 0x425de7..0x425e14]",
            "diffusivity": "D = exp((Q/GasConstant)/T)*D0; Q=-85000, D0=4.25e-8, R=8.3145; T в K [0x4263ef..0x426464]",
            "growth_factor": "g(T) = 5e-6*exp(0.0069*T) [0x4263ef..0x426429]; физический смысл g не подписан [?]",
            "radius_step": "A = 5.0*(r0/r)^3 + sigma; B = 8.0*D*A*g*Vm; x = B/(9.0*R*T); r_new = pow(pow(pow(x,1/3),3.0)+pow(r,3.0),1/3) [0x4264de..0x4265e5]. Внешний r0 в A — радиус на начало температуры (local_154); r — текущий; шаг k=1..floor(t), k стартует с 1 для каждой пары (T,t); r перед каждой парой сбрасывается в r0.",
            "ferrite_strength": "FerStr = (630.0 - 0.15*(T - 273.15))*1e6, Па [0x42666e..0x4266ac]",
            "d_orowan": "r=two_radius/2; A=(1.23*sqrt(2.0943953333333334/f)-1.632993161855452)*r; ln(max(r,b)/b)*((G*1.2*b)/(A*6.283186)*0.84)*M [dOrowan 0x403c4e]",
            "d_cem_strength": "c=max(r_cur,b); L=(B*3*dG)/(B*3+2*E/(nu+1)); result=dOrowan(2*r_cur,f,b,G,M)+sqrt(f)*((r_ref/c)*coh)^1.5*M*G*L^1.5*sqrt(c/b)*sqrt(0.477464829275686), где r_ref — 11-й аргумент (r0, local_94 после сброса), r_cur=two_radius/2 [dCemStrength 0x403cec]",
            "getSHValue": "getSHValue(0x4013de) конструирует std::string и зовёт 0x4015ce(alloy, from, to, value, 298.15 [0x4ec000]); загружает CoefA..E через extractValue('CoefX-'+alloy); для from='Yield Stress' и to='Tensile Stress' зовёт ys_to_ts(value,298.15), для to='Hardness' — ys_to_h(value,298.15). В calcTemper alloy всегда 'General Steel' (строка 0x4ef034).",
            "ys_to_ts": "f=coefA*exp(coefB*YS)*((T-298.15)^2*coefE+(T-298.15)*coefD+1); при T<298.15 f=coefA*exp(coefB*YS); f=max(f,0.0001); TS=pow(f*12.5/(1-f),f)*(1-f)*YS*pow(40.0,f) [ys_to_ts 0x401fc4]",
            "ys_to_h": "то же f (CoefA,B,D,E); Hv=coefC*YS*pow(40.0,f)/9.8 [ys_to_h 0x4020d0]",
            "hrc_from_hv": "HRc = 122.0 - 1659.2/sqrt(Hv+20.0) [calcTemper 0x426e89..0x426ebb]",
            "outputs": "matrix A=R (м), B=FerStr (Па), C=CohStr=dCemStrength (Па), D=TotYS=FerStr+CohStr (Па), E=TS (Па), F=Hv, G=HRc; печать: Temp(K), Time(s) [для nCalType=0], R(nm), FerStr/1e6, CohStr/1e6, TotYS/1e6, TS/1e6, Hv, HRc.",
        },
        "authority_legend": {
            "H": "наблюдаемо в инструкциях/данных PE (адреса указаны)",
            "V": "вывод/физическая интерпретация, не подписано в exe",
            "?": "не установлено",
        },
        "open_questions_ru": [
            "sigma (InterfacialEnergyCementite, 1.0) складывается с безразмерным 5*(r0/r)^3 и входит множителем в рост r^3; единицы/физический смысл слагаемого в коде не подписаны [?].",
            "g(T)=5e-6*exp(0.0069*T) — эмпирическая величина, в коде без имени; физический смысл [?].",
            "DeltaCementite=0.03096 и CoherencyCementite=0.89 — значения по умолчанию из .data; единицы/смысл [В]/[?].",
            "dCemStrength — название 'CohStr' в печати; отдельные слагаемые (dOrowan и второй член) не подписаны в exe; разложение на Orowan/coherency — [В].",
            "Время в _dTpTime сек; внутренний цикл делает floor(t) шагов по 1 с; при t<1 local_9c не инициализирован [Н], поэтому модуль отказывает t<1.",
            "iniCoarsenParams (0x42577a) вызывается не из calcTemper; это инициализация строк/векторов структуры параметров, в _main temper.exe не вызывается; в модели не используется.",
            "Обратные переходы getSHValue (TS→YS, H→YS и т.п.) идут через Newton; модуль реализует только прямые YS→TS и YS→H, которые вызывает calcTemper.",
        ],
        "in_sh_cfg": [
            "CoefA..E (10 сплавов × 5)",
            "FStrA, FStrB (10 сплавов)",
            "maxValue-{Yield Stress,Hardness,Tensile Stress} (10 сплавов × 3)",
        ],
        "not_in_sh_cfg": [name for name, _a, _m in GLOBAL_DEFAULTS],
    }


def _dump(path: Path, document: dict) -> None:
    text = json.dumps(document, ensure_ascii=False, indent=2) + "\n"
    path.write_text(text, encoding="utf-8", newline="\n")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-dir", default=str(CFG_DEFAULT.parent))
    parser.add_argument("--binary", default=str(BIN_DEFAULT))
    parser.add_argument("--out", default=str(OUT_DEFAULT))
    args = parser.parse_args()
    source_dir = Path(args.source_dir)
    binary = Path(args.binary)
    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)

    sh_cfg_path = source_dir / "sh.cfg"
    sh_document = parse_sh_cfg(sh_cfg_path)
    model_document = build_model(binary, sh_cfg_path)
    _dump(out_dir / "sh_cfg.json", sh_document)
    _dump(out_dir / "temper_model.json", model_document)

    files = []
    for name in ("sh_cfg.json", "temper_model.json"):
        data = (out_dir / name).read_bytes()
        files.append({
            "name": name, "bytes": len(data), "sha256": sha256_bytes(data)})
    manifest = {
        "schema": "thermogar-jmatpro-temper-manifest-1",
        "attribution": ATTRIBUTION,
        "exporter": "tools/jmatpro_temper_export.py",
        "exporter_version": EXPORTER_VERSION,
        "counts": {
            "sh_cfg_entries": sh_document["entry_count"],
            "sh_cfg_groups": sh_document["counts"]["groups"],
            "global_defaults": len(model_document["global_defaults"]),
            "literal_groups": len(model_document["literals"]),
        },
        "files": files,
        "raw_sources": {
            "sh.cfg": {
                "sha256": sh_document["source"]["sha256"],
                "bytes": sh_document["source"]["bytes"],
            },
            "temper.exe": {
                "sha256": model_document["binary"]["sha256"],
                "bytes": model_document["binary"]["bytes"],
            },
        },
    }
    _dump(out_dir / "_manifest.json", manifest)
    print(f"written {out_dir}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

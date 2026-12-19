# -*- coding: utf-8 -*-
"""JMatPro 7 flow stress (кривая течения): параметры и восстановленная модель.

Волна 27-Д.  Данные — JMatPro 7, Sente Software Ltd.; правообладатель разрешил
использование с атрибуцией в руководстве пользователя (см. ``attribution`` в
JSON и ``tasks/WAVE27_D_REPORT.md``).  Модуль не импортирует pycalphad.

Что здесь реализовано
=====================

1. **Прочность твёрдого раствора при комнатной температуре** из
   ``Flow_Stress.CDB`` (ключ ``F_S``).  В CDB это CEF-подобная таблица:
   параметры ``F_S(phase, i:j;degree)`` заданы на подрешётках и умножаются на
   произведение долей видов (для пары — ``y_i*y_j*(y_i-y_j)**degree``).
   Та же семантика CDB, что и в волне 27-Б для E/K/ν/…; формула суммы
   соответствует статье DSS/Al-Casting (``σ = Σ x_i σ_i + Σ x_i x_j Ω_ij``).
   **Это вывод [В]**: в heist.exe строка ``Flow_Stress`` отсутствует — RT
   solid-solution contribution приходит в strength.in готовым числом.

2. **Высокотемпературная прочность твёрдого раствора** — ``dHTSol`` из
   ``heist.exe`` (VA 0x42ae0e, второй вариант 0x42bb94).  Второй double-аргумент
   — НЕ температура, а эталонная прочность (Па).  Для T=298.15 K функция
   возвращает эталон; при нагреве доля (1-exp(...)) вычитается:

       sigma(T) = X - (1 - exp( (-AE/8.314)*(1/298.15 - 1/T) )) *
                        (alpha*X + beta*1e6),           X, sigma в Па

   ``alpha, beta, AE`` — средние по элементам (вес — атомная доля); нормировка
   идёт на сумму долей элементов с ``AE != 0``.  Имена: FCC-NI/FCC-FE/FCC-CO →
   ``FCC``; BCC-FE и BCC-TI без изменений.  Для BCC-FE при доле Fe>=0.99
   (``Fe`` или ``FE``) константы принудительно 0.75 / 0.0 / 5000.0.  Значения
   по умолчанию 0.65 / 100.0 / 3500.0 (адреса 0x50d128/0x50d130/0x50d138).
   ``beta*1e6`` в exe — это beta в МПа в формуле, записанной в Па.

3. **Деформационное упрочнение DDG** — ``dStressStrain(material, mode,
   sigma02, E_GPa, T, strain, strain_rate)`` из ``ttpcn.exe`` (VA 0x405718,
   6-арг обёртка 0x40559e):

       n0 = getWHCoeff(material, sigma02) = CoefA*exp(CoefB*sigma02)
       n  = getWHCoeff(material, sigma02, T)
          = max(1e-4, n0 * f(T)),  f=1 при T<298.15,
            f=1+CoefD*(T-298.15)+CoefE*(T-298.15)^2
       eps_f = FStrA*n0/(1-n0) + FStrB
       K = sigma02 / eps0**n,  eps0=0.002
       eps_el = sigma02/(1000*E_GPa)
       sigma = E_GPa*1000*eps                          если eps<=eps_el
              = K*(eps-eps_el+eps0)**n                 иначе
       sigma *= (eps_dot/3.33e-5)**m,   m=StrainRateSensitivity(структура)

   Это НЕ просто ``K*eps^n*eps_dot^m``: в exe есть упругая ветвь, сдвиг
   пластической деформации на eps_el, proof strain 0.002, T-поправка к n,
   отдельный n0 для деформации разрушения и флаг «strain>fracture strain»
   (стресс всё равно считается!).  Вариант из ``fcreep.exe`` (VA 0x404d0a)
   ДРУГОЙ: делит напряжение на (1+strain) (истинное) и переключается на
   упругую ветвь по eps<=0.002; он не умножает на (eps_dot/3.33e-5)**m.

4. **DDC (дислокационный подъём)** — это ползучесть.  В heist.exe при
   расчёте высокотемпературной прочности «Deform» (DDG) умножается на
   (eps_dot/3.33e-5)**m, а «Creep» (DDC) считается ``dCreepStrCalc`` из
   creep.def/diffusion.def; выбирается МЕНЬШАЯ из двух прочность (колонки
   ``Creep (MPa)``, ``Deform (MPa)`` в strength.out).  Здесь DDC-прочность
   получается обращением вторичной скорости ползучести волны 27-В:
   ``creep_rate(structure,T,sigma,composition,...)=eps_dot`` → sigma.
   Функция ``ddc_stress_from_rate`` — численная инверсия (бисекция) с
   монотонностью по sigma; она не является побайтовым портом
   ``dCreepStrCalc`` (тот работает с теми же creep.def/diffusion.def).

Ограничения
===========
* Нет γ′/γ″-упрочнения, выделений, зерна/Hall–Petch, текстуры, ГПУ-ветки
  dTiStrength (для Titanium Alloy heist вызывает отдельную dTiStrength,
  которая в этой волне не восстановлена; HCP-TI в dHTSol не нормализуется).
* DDC-ветка даёт скалярную прочность на заданной скорости (вторая стадия
  ползучести), без первичной/третичной части кривой; полная кривая ползучести
  (fcreep.exe, strain_calc) не портирована.
* Flow_Stress.CDB в heist.exe не читается (нет строки Flow_Stress); его вклад
  используется как эталонная RT-прочность для dHTSol по нашей реконструкции
  CEF и статье DSS; независимой сверки с JMatPro GUI нет.
* Точный смысл ``beta``/``AE`` за пределами формулы не проверялся; температура
  ниже 298.15 K в dHTSol не клампится (в getWHCoeff — клампится к 1).
"""
from __future__ import annotations

from dataclasses import dataclass
from functools import lru_cache
import json
import math
import os
from pathlib import Path
from typing import Any, Callable, Iterable, Mapping, Sequence

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR_ENV = "THERMOGAR_JMATPRO_FLOW_DIR"

SCHEMA_SRS = "thermogar-jmatpro-flow-srs-1"
SCHEMA_STRCOMP = "thermogar-jmatpro-flow-strcomp-1"
SCHEMA_SHCFG = "thermogar-jmatpro-flow-shcfg-1"
SCHEMA_CDB = "thermogar-jmatpro-flow-stress-cdb-1"
SCHEMA_CONSTANTS = "thermogar-jmatpro-flow-constants-1"
SCHEMA_MANIFEST = "thermogar-jmatpro-flow-manifest-1"

R_DHTSOL = 8.314                 # литерал heist: -8.314 (0x50d160), знак учтён в формуле
T_REFERENCE_K = 298.15
INV_T_REFERENCE = 0.0033540164346805303   # 1/298.15, 0x50d168
EPS0 = 0.002                     # proof strain, 0x50a340
EPS_DOT_REF = 3.33e-5            # 0x50a350; в heist.runHighTemp тоже 3.33e-5
SH_AE_DEFAULT = {"Alpha": 0.65, "Beta": 100.0, "AE": 3500.0}
PURE_FE_LIMIT = 0.99
PURE_FE_OVERRIDE = {"Alpha": 0.75, "Beta": 0.0, "AE": 5000.0}
N_MIN = 1.0e-4

# --- dHTSol-overload 0x42bb94 (ttpcn.exe): γ′/γ″-выделения -------------------
# Порог эталонной прочности выделения, Па: выше 1e8 (100 МПа) используется
# полная формула (alpha/beta/AE), ниже — упрощённая с фиксированными
# константами (множитель 1.15 и «активация» −601.395 = −5000/8.314).
PRECIP_STRENGTH_THRESHOLD_PA = 1.0e8
PRECIP_LOW_STRENGTH_FACTOR = 1.15
PRECIP_LOW_STRENGTH_ACTIVATION = -601.3952369497233
# γ′ (gamma prime): exp-члены local_40 = (X−X2)·exp(B·exp(A/T)).
GAMMA_PRIME_A = -3608.3714216983403
GAMMA_PRIME_B = -176.0
# γ″ (gamma double prime).
GAMMA_DOUBLE_PRIME_A = -3127.2552321385615
GAMMA_DOUBLE_PRIME_B = -30.0

GAMMA_PRIME = "gamma_prime"
GAMMA_DOUBLE_PRIME = "gamma_double_prime"
_GAMMA_PARAMS = {
    GAMMA_PRIME: (GAMMA_PRIME_A, GAMMA_PRIME_B),
    GAMMA_DOUBLE_PRIME: (GAMMA_DOUBLE_PRIME_A, GAMMA_DOUBLE_PRIME_B),
}

#: ключи alloy→structure в srs.def и str_comp.def различаются для General Steel:
#: srs: BCC-FE, str_comp: FCC-FE.  Это не опечатка, см. отчёт.
SRS_STRUCTURES = ("FCC-FE", "BCC-FE", "FCC-NI", "FCC-CO", "BCC-TI")
STRENGTH_AREAS = ("BCC-FE", "FCC", "HCP-TI", "BCC-TI")


class FlowModelError(ValueError):
    """Ошибка входных данных или неизвестный ключ модели."""


class FlowDataError(FlowModelError):
    """Отсутствуют/повреждены конфигурационные JSON."""


def _finite(value: Any, name: str) -> float:
    try:
        number = float(value)
    except (TypeError, ValueError) as error:
        raise FlowModelError(f"{name}: не число {value!r}") from error
    if not math.isfinite(number):
        raise FlowModelError(f"{name}: не конечное число {value!r}")
    return number


@dataclass(frozen=True)
class FlowConfig:
    """Загруженные JSON из configs/jmatpro_flow."""

    directory: str
    srs: Mapping[str, Any]
    str_comp: Mapping[str, Any]
    sh_cfg: Mapping[str, Any]
    flow_stress_cdb: Mapping[str, Any]
    constants: Mapping[str, Any]
    manifest: Mapping[str, Any]


def flow_data_dir(data_dir: str | Path | None = None) -> Path:
    if data_dir is not None:
        return Path(data_dir)
    env = os.environ.get(DATA_DIR_ENV)
    if env:
        return Path(env)
    return ROOT / "configs" / "jmatpro_flow"


def load_manifest(data_dir: str | Path | None = None) -> dict[str, Any]:
    return json.loads((flow_data_dir(data_dir) / "_manifest.json").read_text("utf-8"))


@lru_cache(maxsize=16)
def _load_configs_cached(directory: str) -> FlowConfig:
    root = Path(directory)
    docs: dict[str, dict[str, Any]] = {}
    for name in ("srs.json", "str_comp.json", "sh_cfg.json",
                 "flow_stress_cdb.json", "model_constants.json", "_manifest.json"):
        path = root / name
        if not path.is_file():
            raise FlowDataError(f"нет файла {path}")
        docs[name] = json.loads(path.read_text("utf-8"))
    expect = {
        "srs.json": SCHEMA_SRS, "str_comp.json": SCHEMA_STRCOMP,
        "sh_cfg.json": SCHEMA_SHCFG, "flow_stress_cdb.json": SCHEMA_CDB,
        "model_constants.json": SCHEMA_CONSTANTS, "_manifest.json": SCHEMA_MANIFEST,
    }
    for name, schema in expect.items():
        if docs[name].get("schema") != schema:
            raise FlowDataError(f"{name}: схема {docs[name].get('schema')!r} != {schema!r}")
    return FlowConfig(directory=str(root), srs=docs["srs.json"],
                      str_comp=docs["str_comp.json"], sh_cfg=docs["sh_cfg.json"],
                      flow_stress_cdb=docs["flow_stress_cdb.json"],
                      constants=docs["model_constants.json"],
                      manifest=docs["_manifest.json"])


def load_configs(data_dir: str | Path | None = None) -> FlowConfig:
    return _load_configs_cached(str(flow_data_dir(data_dir).resolve()))


# ---------------------------------------------------------------------------
# element / phase normalization
# ---------------------------------------------------------------------------
_CANON_ELEMENT = {
    "C": "C", "N": "N", "O": "O", "B": "B", "Si": "Si", "Mn": "Mn", "Cr": "Cr",
    "Mo": "Mo", "Ni": "Ni", "Co": "Co", "Cu": "Cu", "Ti": "Ti", "Nb": "Nb",
    "Al": "Al", "Zr": "Zr", "W": "W", "Fe": "Fe", "V": "V", "Ta": "Ta", "Sn": "Sn",
    "RE": "Re", "RU": "Ru", "HF": "Hf", "ZN": "Zn", "MG": "Mg",
}


def canonical_element(symbol: str) -> str:
    """'CR'/'cr' → 'Cr' (в str_comp.def ключи вида C, Si, Mn, Cr, ...)."""
    text = str(symbol).strip()
    if not text:
        raise FlowModelError("пустой символ элемента")
    wanted = text.upper()
    for known in _CANON_ELEMENT.values():
        if known.upper() == wanted:
            return known
    # прочие элементы: первая буква заглавная
    return text[0].upper() + text[1:].lower()


def normalize_phase_area(phase: str) -> str:
    """Область str_comp.def для фазы: FCC-* → FCC; остальные как есть."""
    text = str(phase).strip()
    upper = text.upper()
    if upper in ("FCC-NI", "FCC-FE", "FCC-CO", "FCC"):
        return "FCC"
    if upper in ("BCC-FE", "BCC-TI", "HCP-TI"):
        return upper
    raise FlowModelError(f"фаза {phase!r} не описана в str_comp.def (ожидаются "
                         f"FCC-NI/FCC-FE/FCC-CO/BCC-FE/BCC-TI/HCP-TI)")


# ---------------------------------------------------------------------------
# srs.def: m
# ---------------------------------------------------------------------------
def strain_rate_sensitivity(structure_or_alloy: str,
                            data_dir: str | Path | None = None) -> float:
    """StrainRateSensitivity по ключу структуры ИЛИ сплава (srs.def).

    Для ``General Steel`` srs.def даёт BCC-FE (m=0.018); в heist.exe для
    General Steel есть отдельная логика выбора m по фазе (FCC-FE 0.035 для
    аустенитного состояния).  Здесь буквальная карта srs.def.
    """
    cfg = load_configs(data_dir)
    key = str(structure_or_alloy).strip()
    structures = cfg.srs["structures"]
    if key in structures:
        return float(structures[key]["StrainRateSensitivity"])
    alloy_map = cfg.srs["alloy_to_structure"]
    if key in alloy_map:
        mapped = alloy_map[key]
        if mapped not in structures:
            raise FlowModelError(f"srs.def: {key!r} → {mapped!r}, но значения m нет")
        return float(structures[mapped]["StrainRateSensitivity"])
    raise FlowModelError(f"srs.def: неизвестная структура/сплав {key!r}")


def srs_structure_for_alloy(alloy: str, data_dir: str | Path | None = None) -> str:
    cfg = load_configs(data_dir)
    try:
        return str(cfg.srs["alloy_to_structure"][str(alloy).strip()])
    except KeyError as error:
        raise FlowModelError(f"srs.def: неизвестный тип сплава {alloy!r}") from error


# ---------------------------------------------------------------------------
# sh.cfg: n и деформация разрушения
# ---------------------------------------------------------------------------
def _sh_alloy(material: str, cfg: FlowConfig) -> Mapping[str, float]:
    alloys = cfg.sh_cfg["alloys"]
    if material in alloys:
        return alloys[material]
    raise FlowModelError(f"sh.cfg: неизвестный материал {material!r}")


def work_hardening_exponent(material: str, sigma02_mpa: float,
                            temperature_k: float | None = None,
                            *, data_dir: str | Path | None = None,
                            config: FlowConfig | None = None) -> float:
    """getWHCoeff: n = CoefA*exp(CoefB*sigma02[, T-фактор]); >=1e-4.

    ``temperature_k is None`` — двухаргументная форма (n0 для FStr).
    """
    cfg = config or load_configs(data_dir)
    params = _sh_alloy(material, cfg)
    sigma = _finite(sigma02_mpa, "sigma02_mpa")
    if sigma <= 0.0:
        raise FlowModelError("sigma02_mpa должно быть > 0")
    try:
        n = float(params["CoefA"]) * math.exp(float(params["CoefB"]) * sigma)
    except (KeyError, OverflowError) as error:
        raise FlowModelError(f"sh.cfg: для {material!r} нет CoefA/CoefB") from error
    if temperature_k is not None:
        t = _finite(temperature_k, "temperature_k")
        if t <= 0.0:
            raise FlowModelError("temperature_k должно быть > 0 K")
        delta = t - T_REFERENCE_K
        factor = 1.0 if t < T_REFERENCE_K else (
            1.0 + float(params["CoefD"]) * delta + float(params["CoefE"]) * delta * delta)
        n *= factor
    if n < N_MIN:
        n = N_MIN
    return n


def fracture_strain(material: str, sigma02_mpa: float, *,
                    data_dir: str | Path | None = None,
                    config: FlowConfig | None = None) -> float:
    """eps_f = FStrA * n0/(1-n0) + FStrB (ttpcn dStressStrain)."""
    cfg = config or load_configs(data_dir)
    params = _sh_alloy(material, cfg)
    n0 = work_hardening_exponent(material, sigma02_mpa, None, config=cfg)
    if n0 == 1.0:
        raise FlowModelError("n0=1: U_Str=n/(1-n) не определено")
    try:
        return float(params["FStrA"]) * (n0 / (1.0 - n0)) + float(params["FStrB"])
    except KeyError as error:
        raise FlowModelError(f"sh.cfg: для {material!r} нет FStrA/FStrB") from error


# ---------------------------------------------------------------------------
# Flow_Stress.CDB: CEF-сумма F_S
# ---------------------------------------------------------------------------
def _normalize_sites(site_fractions: Any) -> tuple[dict[str, float], ...]:
    if isinstance(site_fractions, Mapping):
        rows: Sequence[Any] = [site_fractions]
    else:
        rows = list(site_fractions)
    out: list[dict[str, float]] = []
    for row in rows:
        if not isinstance(row, Mapping):
            raise FlowModelError("site_fractions: ожидается отображение или список отображений")
        clean: dict[str, float] = {}
        for species, raw in row.items():
            value = _finite(raw, f"site_fractions[{species!r}]")
            if value < -1e-12:
                raise FlowModelError(f"site_fractions[{species!r}] < 0")
            key = str(species).strip().upper()
            if value > 0.0:
                clean[key] = clean.get(key, 0.0) + value
        total = math.fsum(clean.values())
        if total <= 0.0:
            raise FlowModelError("site_fractions: пустая подрешётка")
        out.append({k: v / total for k, v in clean.items()})
    if not out:
        raise FlowModelError("site_fractions пуст")
    return tuple(out)


def _split_constituent(constituent: str) -> tuple[tuple[str, ...], ...]:
    return tuple(tuple(p.strip().upper() for p in group.split(","))
                 for group in constituent.split(":"))


def _cef_weight(constituents: Sequence[Sequence[str]], degree: int,
                sites: Sequence[Mapping[str, float]]) -> float:
    """Вес CEF-записи (та же семантика, что в thermogar_jmatpro_properties)."""
    if len(constituents) != len(sites):
        return 0.0
    weight = 1.0
    for group, site in zip(constituents, sites):
        values = [site.get(name, 0.0) for name in group]
        if len(group) == 1:
            factor = values[0]
        elif len(group) == 2:
            factor = values[0] * values[1]
            if degree:
                factor *= (values[0] - values[1]) ** degree
        else:
            factor = 1.0
            for value in values:
                factor *= value
            if degree:
                factor *= (values[0] - values[1]) ** degree
        weight *= factor
        if weight == 0.0:
            return 0.0
    return weight


@dataclass(frozen=True)
class SolidSolutionFlowStress:
    phase: str
    sigma_mpa: float
    matched_parameters: int
    endmember_weight: float
    site_fractions: tuple[Mapping[str, float], ...]


def solid_solution_flow_stress(phase: str, site_fractions: Any, *,
                               data_dir: str | Path | None = None,
                               config: FlowConfig | None = None) -> SolidSolutionFlowStress:
    """RT прочность твёрдого раствора: CEF-сумма параметров F_S, МПа.

    ``site_fractions`` — доли подрешёток в формате pycalphad (список словарей).
    Для одной подрешётки можно передать словарь; для двухрешёточной фазы,
    если передан один словарь, вторая подрешётка считается ``{"VA": 1.0}``.
    """
    cfg = config or load_configs(data_dir)
    cdb = cfg.flow_stress_cdb
    phase_key = str(phase).strip().upper()
    sites = list(_normalize_sites(site_fractions))
    if len(sites) == 1 and phase_key in ("FCC_A1", "BCC_A2", "HCP_A3"):
        # FCC_A1 1:1, BCC_A2 1:3, HCP_A3 1:0.5 — интерстициальная подрешётка пустая VA
        sites.append({"VA": 1.0})
    total = 0.0
    matched = 0
    endmember_weight = 0.0
    for par in cdb["parameters"]:
        if par["phase"].upper() != phase_key:
            continue
        if int(par["degree"]) < 0:
            raise FlowDataError("отрицательная степень в Flow_Stress.CDB")
        constituents = _split_constituent(par["constituent"])
        weight = _cef_weight(constituents, int(par["degree"]), sites)
        if weight == 0.0:
            continue
        value = par.get("value")
        if value is None:
            raise FlowDataError(f"F_S({phase_key},{par['constituent']};{par['degree']}): "
                                f"ссылка {par.get('reference')!r} не разрешена")
        matched += 1
        total += weight * float(value)
        if all(len(group) == 1 for group in constituents):
            endmember_weight += weight
    if matched == 0:
        raise FlowModelError(f"Flow_Stress.CDB: для фазы {phase_key} нет ни одного "
                             f"параметра с ненулевым весом")
    return SolidSolutionFlowStress(phase_key, total, matched, endmember_weight,
                                   tuple(sites))


def flow_stress_cdb_lookup(phase: str, constituent: str, degree: int = 0, *,
                           data_dir: str | Path | None = None) -> float | None:
    """Значение F_S по точному ключу (None, если записи нет)."""
    cfg = load_configs(data_dir)
    for par in cfg.flow_stress_cdb["parameters"]:
        if (str(par["phase"]).upper() == str(phase).strip().upper()
                and par["constituent"].upper() == str(constituent).strip().upper()
                and int(par["degree"]) == int(degree)):
            value = par.get("value")
            return None if value is None else float(value)
    return None


# ---------------------------------------------------------------------------
# dHTSol: высокотемпературная прочность твёрдого раствора
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class SolidSolutionTerms:
    area: str
    alpha: float
    beta_mpa: float
    activation_j_mol: float
    weight_sum: float
    pure_fe_override: bool


def solid_solution_terms(phase: str, elements: Sequence[str],
                         fractions: Sequence[float], *,
                         data_dir: str | Path | None = None,
                         config: FlowConfig | None = None) -> SolidSolutionTerms:
    """Средние alpha/beta/AE по dHTSol (до множителя (1-exp))."""
    cfg = config or load_configs(data_dir)
    area = normalize_phase_area(phase)
    if len(elements) != len(fractions):
        raise FlowModelError("elements и fractions разной длины")
    if len(elements) == 0:
        raise FlowModelError("elements пуст")
    table = cfg.str_comp["areas"].get(area)
    if not table:
        raise FlowModelError(f"str_comp.def: нет области {area!r}")
    clean: list[tuple[str, float]] = []
    for raw_el, raw_fr in zip(elements, fractions):
        fr = _finite(raw_fr, f"fraction[{raw_el!r}]")
        if fr < 0.0:
            raise FlowModelError(f"fraction[{raw_el!r}] < 0")
        clean.append((canonical_element(raw_el), fr))
    total_fraction = math.fsum(fr for _, fr in clean)
    if total_fraction <= 0.0:
        raise FlowModelError("сумма fractions <= 0")

    def parameter(element: str, kind: str) -> float:
        row = table.get(element)
        if row is None or kind not in row:
            return float(SH_AE_DEFAULT[kind])
        return float(row[kind])

    values = {"Alpha": [], "Beta": [], "AE": []}
    for element, _ in clean:
        for kind in ("Alpha", "Beta", "AE"):
            values[kind].append(parameter(element, kind))
    weight_sum = math.fsum(fr for (_, fr), ae in zip(clean, values["AE"]) if ae != 0.0)
    if weight_sum <= 0.0:
        raise FlowModelError("все AE=0: нормировка dHTSol невозможна")
    alpha = math.fsum(v * fr for v, (_, fr) in zip(values["Alpha"], clean)) / weight_sum
    beta = math.fsum(v * fr for v, (_, fr) in zip(values["Beta"], clean)) / weight_sum
    ae = math.fsum(v * fr for v, (_, fr) in zip(values["AE"], clean)) / weight_sum
    override = False
    if area == "BCC-FE":
        for element, fr in clean:
            if element.upper() == "FE" and fr / total_fraction >= PURE_FE_LIMIT:
                alpha, beta, ae = (PURE_FE_OVERRIDE["Alpha"], PURE_FE_OVERRIDE["Beta"],
                                   PURE_FE_OVERRIDE["AE"])
                override = True
                break
    return SolidSolutionTerms(area, alpha, beta, ae, weight_sum, override)


def high_temperature_solid_solution_strength(
        temperature_k: float, reference_strength_mpa: float, phase: str,
        elements: Sequence[str], fractions: Sequence[float], *,
        data_dir: str | Path | None = None,
        config: FlowConfig | None = None) -> float:
    """dHTSol в МПа: высокая T из эталонной RT-прочности твёрдого раствора.

    Формула exe (T в K, X в Па): X - (1-exp((-AE/8.314)*(1/298.15-1/T)))*
    (alpha*X+beta*1e6).  Здесь X и beta в МПа, поэтому beta*1e6/1e6=beta.
    """
    cfg = config or load_configs(data_dir)
    t = _finite(temperature_k, "temperature_k")
    x = _finite(reference_strength_mpa, "reference_strength_mpa")
    if t <= 0.0:
        raise FlowModelError("temperature_k должно быть > 0 K")
    if x <= 0.0:
        raise FlowModelError("reference_strength_mpa должно быть > 0")
    terms = solid_solution_terms(phase, elements, fractions, config=cfg)
    exponent = (terms.activation_j_mol / -R_DHTSOL) * (INV_T_REFERENCE - 1.0 / t)
    factor = 1.0 - math.exp(exponent)
    return x - factor * (terms.alpha * x + terms.beta_mpa)


# ---------------------------------------------------------------------------
# dHTSol-overload 0x42bb94: высокотемпературная прочность γ′/γ″-выделений
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class PrecipitateStrength:
    area: str
    temperature_k: float
    solid_solution_rt_mpa: float
    precipitate_rt_mpa: float
    gamma_kind: str
    alpha: float
    beta_mpa: float
    activation_j_mol: float
    precipitate_high_t_mpa: float
    gamma_term_mpa: float
    sigma_mpa: float


def high_temperature_precipitate_strength(
        temperature_k: float, solid_solution_rt_mpa: float,
        precipitate_rt_mpa: float, phase: str, elements: Sequence[str],
        fractions: Sequence[float], *, gamma_kind: str = GAMMA_PRIME,
        data_dir: str | Path | None = None,
        config: FlowConfig | None = None) -> PrecipitateStrength:
    """dHTSol-overload (ttpcn.exe 0x42bb94) — прочность γ′/γ″-выделения, МПа.

    Семиаргументный вариант dHTSol добавляет к прочности выделения член
    γ′/γ″.  Формула восстановлена из ассемблера (все константы — из .rdata):

        X  = эталонная RT-прочность твёрдого раствора (Па)
        X2 = эталонная RT-прочность выделения γ′/γ″ (Па)
        alpha, beta, AE — средние по элементам (как в 5-арг dHTSol); beta в Па

        если X2 > 1e8 Па (100 МПа):
            precip = X2 − (1 − exp((AE/−8.314)·(1/298.15 − 1/T)))·(alpha·X2 + beta)
        иначе:
            precip = X2 − (1 − exp((1/298.15 − 1/T)·(−601.3952)))·(X2·1.15)

        gamma = max(0, (X − X2)·exp(B·exp(A/T))), где
            γ′ :  A = −3608.3714, B = −176.0
            γ″ :  A = −3127.2552, B = −30.0

        σ = precip + gamma  (Па)

    Возвращает МПа.  ``gamma_kind`` — ``gamma_prime`` (γ′) или
    ``gamma_double_prime`` (γ″).  Прочность твёрдого раствора в этой функции
    вычисляется, но в возврат не входит (возвращается только вклад
    выделения), как и в exe.
    """
    cfg = config or load_configs(data_dir)
    t = _finite(temperature_k, "temperature_k")
    x = _finite(solid_solution_rt_mpa, "solid_solution_rt_mpa")
    x2 = _finite(precipitate_rt_mpa, "precipitate_rt_mpa")
    if t <= 0.0:
        raise FlowModelError("temperature_k должно быть > 0 K")
    if x <= 0.0:
        raise FlowModelError("solid_solution_rt_mpa должно быть > 0")
    if x2 <= 0.0:
        raise FlowModelError("precipitate_rt_mpa должно быть > 0")
    if gamma_kind not in _GAMMA_PARAMS:
        raise FlowModelError(
            f"gamma_kind {gamma_kind!r}: ожидается {GAMMA_PRIME!r} или "
            f"{GAMMA_DOUBLE_PRIME!r}")
    terms = solid_solution_terms(phase, elements, fractions, config=cfg)
    x_pa = x * 1.0e6
    x2_pa = x2 * 1.0e6
    beta_pa = terms.beta_mpa * 1.0e6
    # Прочность выделения (local_38) — ветка по эталонной прочности.
    if x2_pa > PRECIP_STRENGTH_THRESHOLD_PA:
        exponent = (terms.activation_j_mol / -R_DHTSOL) * (INV_T_REFERENCE - 1.0 / t)
        factor = 1.0 - math.exp(exponent)
        precip_pa = x2_pa - factor * (terms.alpha * x2_pa + beta_pa)
    else:
        exponent = (INV_T_REFERENCE - 1.0 / t) * PRECIP_LOW_STRENGTH_ACTIVATION
        factor = 1.0 - math.exp(exponent)
        precip_pa = x2_pa - factor * (x2_pa * PRECIP_LOW_STRENGTH_FACTOR)
    if precip_pa < 0.0:
        precip_pa = 0.0
    # Член γ′/γ″ (local_40): (X − X2)·exp(B·exp(A/T)), кламп >= 0.
    a_const, b_const = _GAMMA_PARAMS[gamma_kind]
    gamma_pa = (x_pa - x2_pa) * math.exp(b_const * math.exp(a_const / t))
    if gamma_pa < 0.0:
        gamma_pa = 0.0
    sigma_pa = precip_pa + gamma_pa
    return PrecipitateStrength(terms.area, t, x, x2, gamma_kind, terms.alpha,
                               terms.beta_mpa, terms.activation_j_mol,
                               precip_pa / 1.0e6, gamma_pa / 1.0e6,
                               sigma_pa / 1.0e6)


# ---------------------------------------------------------------------------
# dTiStrength (heist.exe 0x41f0fa): прочность HCP-Ti
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class TiStrength:
    a: float
    b: float
    c: float
    d: float
    e: float
    f: float
    ratio: float
    w1: float
    w2: float
    cross_term: float
    sigma_mpa: float


def ti_strength(a: float, b: float, c: float, d: float, e: float,
                f: float) -> TiStrength:
    """dTiStrength (heist.exe 0x41f0fa) — прочность титанового сплава (HCP-Ti).

    Восстановлено побайтово из псевдокода (6 double, без констант):

        r  = f / e
        w2 = a²·r / (a·r + c)
        w1 = c² / (a·r + c)
        σ  = (1 − w1 − w2)·(c·d + a·b) + w1·d + w2·b

    Единицы — как у входа (в runHighTemp вызывается с элементами массивов
    прочностей фаз и их отношениями, масштабирование отсутствует).  Семантика
    шести скаляров восстановлена до уровня вызова
    ``dTiStrength(local_84c[i][0], local_89c[i][0]/local_84c[i][0],
    local_84c[i][1], dVar1/dVar2, local_94c, local_944)``; физический смысл
    каждого из a…f (какие именно массивы фаз/температур) — частично
    восстановлен, см. ``results/wave30_v/``.
    """
    av = _finite(a, "a")
    bv = _finite(b, "b")
    cv = _finite(c, "c")
    dv = _finite(d, "d")
    ev = _finite(e, "e")
    fv = _finite(f, "f")
    if ev == 0.0:
        raise FlowModelError("e (знаменатель r=f/e) не может быть нулём")
    ratio = fv / ev
    denom = av * ratio + cv
    if denom == 0.0:
        raise FlowModelError("a·r + c = 0: знаменатель dTiStrength не определён")
    w2 = (av * av * ratio) / denom
    w1 = (cv * cv) / denom
    cross = cv * dv + av * bv
    sigma = (1.0 - w1 - w2) * cross + w1 * dv + w2 * bv
    return TiStrength(av, bv, cv, dv, ev, fv, ratio, w1, w2, cross, sigma)


# ---------------------------------------------------------------------------
# DDG: dStressStrain из ttpcn.exe
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class DdgFlowStress:
    material: str
    structure: str
    sigma02_mpa: float
    E_GPa: float
    temperature_k: float
    strain: float
    strain_rate_per_s: float
    sigma_mpa: float
    n: float
    n0: float
    K_mpa: float
    m: float
    elastic_strain: float
    fracture_strain: float
    elastic: bool
    above_fracture_strain: bool


def flow_stress_ddg(material: str, sigma02_mpa: float, E_GPa: float,
                    temperature_k: float, strain: float,
                    strain_rate_per_s: float, *, structure: str | None = None,
                    data_dir: str | Path | None = None,
                    config: FlowConfig | None = None) -> DdgFlowStress:
    """DDG-ветвь ttpcn.dStressStrain (7 аргументов), напряжение в МПа.

    ``material`` — ключ sh.cfg и (по умолчанию) alloy→structure из srs.def.
    ``structure`` можно задать явно (например, ``FCC-FE`` для m=0.035).
    """
    cfg = config or load_configs(data_dir)
    ys = _finite(sigma02_mpa, "sigma02_mpa")
    e = _finite(E_GPa, "E_GPa")
    t = _finite(temperature_k, "temperature_k")
    eps = _finite(strain, "strain")
    rate = _finite(strain_rate_per_s, "strain_rate_per_s")
    if ys <= 0.0 or e <= 0.0 or t <= 0.0:
        raise FlowModelError("sigma02_mpa, E_GPa и temperature_k должны быть > 0")
    if eps < 0.0:
        raise FlowModelError("strain должно быть >= 0")
    if rate <= 0.0:
        raise FlowModelError("strain_rate_per_s должно быть > 0")
    if structure is None:
        structures = cfg.srs["structures"]
        if material in structures:
            structure = material
        elif material in cfg.srs["alloy_to_structure"]:
            structure = cfg.srs["alloy_to_structure"][material]
        else:
            raise FlowModelError(f"srs.def: неизвестный материал/структура {material!r}")
    m = strain_rate_sensitivity(structure, data_dir=cfg.directory)
    n0 = work_hardening_exponent(material, ys, None, config=cfg)
    n = work_hardening_exponent(material, ys, t, config=cfg)
    eps_f = fracture_strain(material, ys, config=cfg)
    K = ys / (EPS0 ** n)
    eps_el = ys / (1000.0 * e)
    elastic = eps <= eps_el
    if elastic:
        base = 1000.0 * e * eps
    else:
        base = K * ((eps - eps_el) + EPS0) ** n
    sigma = base * (rate / EPS_DOT_REF) ** m
    return DdgFlowStress(material, str(structure), ys, e, t, eps, rate,
                         sigma, n, n0, K, m, eps_el, eps_f, elastic,
                         eps > eps_f)


def fcreep_true_stress(material: str, sigma02_mpa: float, E_GPa: float,
                       temperature_k: float, strain: float, *,
                       data_dir: str | Path | None = None,
                       config: FlowConfig | None = None) -> float:
    """Истинное напряжение по 6-арг dStressStrain из fcreep.exe (0x404d0a).

    Отличие от ttpcn: ветка eps<=0.002 (упругая), затем деление на (1+eps);
    множителя скорости нет.  Документируется для полноты, основной API —
    :func:`flow_stress_ddg`.
    """
    cfg = config or load_configs(data_dir)
    ys = _finite(sigma02_mpa, "sigma02_mpa")
    e = _finite(E_GPa, "E_GPa")
    t = _finite(temperature_k, "temperature_k")
    eps = _finite(strain, "strain")
    if ys <= 0.0 or e <= 0.0 or t <= 0.0 or eps < 0.0:
        raise FlowModelError("sigma02, E, T > 0 и strain >= 0")
    n = work_hardening_exponent(material, ys, t, config=cfg)
    K = ys / (EPS0 ** n)
    if eps <= EPS0:
        base = 1000.0 * e * eps
    else:
        base = K * ((eps - ys / (1000.0 * e)) + EPS0) ** n
    return base / (1.0 + eps)


# ---------------------------------------------------------------------------
# DDC: обращение вторичной скорости ползучести (27-В)
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class DdcStressResult:
    structure: str
    temperature_k: float
    target_rate_per_s: float
    sigma_mpa: float
    iterations: int


def invert_rate(rate_function: Callable[[float], float], target_rate_per_s: float,
                *, sigma_low_mpa: float = 1.0e-12, sigma_high_mpa: float = 1.0,
                rel_tol: float = 1e-10, max_iterations: int = 200,
                max_sigma_mpa: float = 1.0e6) -> tuple[float, int]:
    """Обратить монотонно растущую по sigma скорость: rate(sigma)=target.

    Бисекция в линейной шкале sigma.  Возвращает (sigma_mpa, iterations).
    Нижняя граница по умолчанию 1e-12 МПа, а не 0: creep_rate при sigma=0
    отвергает нулевое эффективное напряжение.
    """
    target = _finite(target_rate_per_s, "target_rate_per_s")
    if target <= 0.0:
        raise FlowModelError("target_rate_per_s должно быть > 0")
    lo = _finite(sigma_low_mpa, "sigma_low_mpa")
    hi = _finite(sigma_high_mpa, "sigma_high_mpa")
    if lo < 0.0 or hi <= lo:
        raise FlowModelError("нужно 0 <= sigma_low_mpa < sigma_high_mpa")

    def call(sigma: float) -> float:
        value = float(rate_function(sigma))
        if not math.isfinite(value):
            raise FlowModelError(f"rate_function({sigma}) не конечна")
        return value

    rlo = call(lo)
    rhi = call(hi)
    while rhi < target:
        lo, rlo = hi, rhi
        hi *= 2.0
        if hi > max_sigma_mpa:
            raise FlowModelError("не найден верхний предел sigma: rate<target")
        rhi = call(hi)
    if rlo > target:
        raise FlowModelError("rate(sigma_low)>target: нижний предел sigma слишком велик")
    if rhi == target:
        return hi, 0
    for iteration in range(1, int(max_iterations) + 1):
        mid = 0.5 * (lo + hi)
        rmid = call(mid)
        if rmid < target:
            lo = mid
        else:
            hi = mid
        if (hi - lo) <= rel_tol * max(1.0, abs(mid)):
            return 0.5 * (lo + hi), iteration
    raise FlowModelError(f"обращение не сошлось за {max_iterations} итераций")


def ddc_stress_from_rate(structure: str, temperature_k: float,
                         strain_rate_per_s: float, composition: Mapping[str, float],
                         **creep_kwargs: Any) -> DdcStressResult:
    """DDC-прочность: sigma, при которой вторичная скорость ползучести 27-В
    равна ``strain_rate_per_s``.

    Все остальные аргументы (``sfe_J_m2``, ``E_GPa``, ``G_GPa``, доли фаз,
    ``sigma_p_mpa``, ``precipitates``, ``material_type``, ...) передаются в
    :func:`thermogar_jmatpro_creep.creep_rate`.  Для FCC без ``sfe_J_m2``
    будет FlowModelError/ошибка creep-модуля — SFE в 27-Б нет.
    """
    from thermogar_jmatpro_creep import creep_rate  # локальный импорт: без pycalphad

    if not str(structure).strip():
        raise FlowModelError("structure пуст")
    target = _finite(strain_rate_per_s, "strain_rate_per_s")
    if target <= 0.0:
        raise FlowModelError("strain_rate_per_s должно быть > 0")

    def rate_at(sigma: float) -> float:
        if sigma <= 0.0:
            return 0.0
        return float(creep_rate(structure, temperature_k, sigma, composition,
                                **creep_kwargs).rate_per_s)

    sigma, iterations = invert_rate(rate_at, target)
    return DdcStressResult(str(structure), float(temperature_k), target,
                           sigma, iterations)


# ---------------------------------------------------------------------------
# конкуренция DDG/DDC
# ---------------------------------------------------------------------------
@dataclass(frozen=True)
class ControllingStrength:
    sigma_mpa: float
    mechanism: str
    deform_mpa: float
    creep_mpa: float


def controlling_strength(deform_mpa: float, creep_mpa: float) -> ControllingStrength:
    """Меньшая из DDG (Deform) и DDC (Creep) — как в runHighTemp (min)."""
    deform = _finite(deform_mpa, "deform_mpa")
    creep = _finite(creep_mpa, "creep_mpa")
    if deform < 0.0 or creep < 0.0:
        raise FlowModelError("напряжения должны быть >= 0")
    if deform <= creep:
        return ControllingStrength(deform, "DDG/deform", deform, creep)
    return ControllingStrength(creep, "DDC/creep", deform, creep)


__all__ = [
    "ROOT", "DATA_DIR_ENV", "SCHEMA_SRS", "SCHEMA_STRCOMP", "SCHEMA_SHCFG",
    "SCHEMA_CDB", "SCHEMA_CONSTANTS", "SCHEMA_MANIFEST",
    "R_DHTSOL", "T_REFERENCE_K", "INV_T_REFERENCE", "EPS0", "EPS_DOT_REF",
    "SH_AE_DEFAULT", "PURE_FE_LIMIT", "PURE_FE_OVERRIDE", "N_MIN",
    "PRECIP_STRENGTH_THRESHOLD_PA", "PRECIP_LOW_STRENGTH_FACTOR",
    "PRECIP_LOW_STRENGTH_ACTIVATION",
    "GAMMA_PRIME_A", "GAMMA_PRIME_B",
    "GAMMA_DOUBLE_PRIME_A", "GAMMA_DOUBLE_PRIME_B",
    "GAMMA_PRIME", "GAMMA_DOUBLE_PRIME",
    "FlowModelError", "FlowDataError", "FlowConfig", "flow_data_dir",
    "load_manifest", "load_configs", "canonical_element", "normalize_phase_area",
    "strain_rate_sensitivity", "srs_structure_for_alloy",
    "work_hardening_exponent", "fracture_strain",
    "SolidSolutionFlowStress", "solid_solution_flow_stress",
    "flow_stress_cdb_lookup",
    "SolidSolutionTerms", "solid_solution_terms",
    "high_temperature_solid_solution_strength",
    "PrecipitateStrength", "high_temperature_precipitate_strength",
    "TiStrength", "ti_strength",
    "DdgFlowStress", "flow_stress_ddg", "fcreep_true_stress",
    "DdcStressResult", "invert_rate", "ddc_stress_from_rate",
    "ControllingStrength", "controlling_strength",
]

# -*- coding: utf-8 -*-
"""JMatPro 7: LSW-укрупнение (``coarse.exe``) — восстановленная модель.

Волна 27-Е.  Данные — JMatPro 7, Sente Software Ltd.; правообладатель
разрешил использование с атрибуцией в руководстве пользователя (см.
``attribution`` в JSON и ``tasks/WAVE27_E_REPORT.md``).

Что именно в коде (наблюдение, REA 6.9.0 + Ghidra 12.2, 17.12.2026)
====================================================================

``coarse.exe`` (sha256 ``ce6b52ef…660e``) — PE32 x86 MinGW; ``_main`` VA
0x404f1e читает ``configs/tttconfig.def``, ``configs/diffusion.def``,
``configs/creep.def``, затем ``ReadCoarIn`` (0x4013de) читает
``temp/coarsening.in``, ``diffCalc``/``diffCalc0`` (0x4087a0/0x40890e)
считают диффузию, и для каждой фазы/температуры вызывается
``dCoarsenRateCal`` (0x40656c, x87 ``float10``).

Укрупнение (``dCoarsenRateCal``, 7 double-аргументов; дизассемблер и
псевдокод совпали):

    k = 8*sigma*D_eff*N_alpha*(1-N_alpha)*Vm
        / (9*phi*(N_beta-N_alpha)^2*R*T)
    R = 8.3144,  phi = 2.0 (в ``_main``: local_64 = 2.0)
    K_code = 2 * pow(k, 0.3333) * 1e9 * pow(3600.0, 0.3333)
    dCoarsenRateCal = K_code

Показатель — литерал **0.3333**, не 1/3; 3600 — перевод с в часы; 1e9 —
метры в нанометры; множитель 2 — двойное сложение ``fadd st(0)`` в конце
функции.  ``K_code`` = 2·(3600·k)^(1/3)·10^9 в нм·ч^(−1/3); это
коэффициент для **диаметра**, если r — радиус: D=2r → D³=D0³+8kt, т.е.
2·(k·3600)^(1/3).  Сама ``coarse.exe`` ничего не интегрирует и не хранит
радиус: она печатает коэффициент в ``coarsening.out`` (и в stdout), а
кривую r(t) строит GUI.  Как именно GUI применяет множитель 2, по exe не
установлено; здесь ``K_code`` воспроизводится буквально, а
``radius_from_k`` считает r³ = r0³ + k·t в СИ.

Межфазная энергия ``sigma`` в ``_main``:
* Ni-based / NiFe / Single Crystal: ``sigma = Hm * 7e-6`` — вход ``Hm``
  из ``coarsening.in`` умножен на литерал 7e-6 (local_5c).  По статье
  Coarsening.pdf ур. 6 — это ``sigma = alpha*DeltaHm``; в коде
  alpha = 7e-6 (Дж/м² на Дж/моль).  ``Hm`` — «энтальпия разности γ/γ′»
  по статье; код её не вычисляет.
* Ferritic/Austenitic/Duplex Stainless Steel: ``sigma = extractValue(
  "<alloy>,<phase>-IFE")`` из ``tttconfig.def``.  В ``tttconfig.def``
  IFE есть ТОЛЬКО у Martensitic Stainless Steel (7 фаз); для трёх
  обрабатываемых ``_main`` сталей ключа нет → ``extractValue`` даёт 0 →
  код печатает "Warning: This type of carbide is not included yet!!!" и
  подставляет **0.3 Дж/м²** (0x3fd3333333333333).  Martensitic в
  ветвях ``_main`` нет вовсе.  Это наблюдение, а не рекомендация.
* ``theta`` из ``tttconfig.def`` ``coarse.exe`` НЕ читает (строки theta
  в бинаре нет; в псевдокоде ни одного обращения).  theta — угол
  смачивания KWN-зародышеобразования (27-Г), не межфазная энергия.

Число «долей растворённого» (``matrixMF``/``pptMF``) ``ReadCoarIn``
получает из ``xCom`` входного файла суммированием по спискам элементов:
для Ni-based matrix — ``Al_M,Nb_M,Ti_M``, precipitate — ``Al,Nb,Ti``
(адреса строк 0x45107a..0x45108f; списки другие для каждого семейства
карбидов).  Здесь эти списки вынесены в JSON; функция
``nickel_solute_fraction`` их применят.

Диффузия (``diffCalc0``, 0x40890e; по псевдокоду): структура — из карты
alloy→structure (``diffusion.json``), для каждого элемента
D0/Q из ``Diff-<structure>,<элемент>-D0/Q``; суммы
``D0_avg = Σ x_i D0_i / Σ x_i``, ``Q_avg = Σ x_i Q_i / Σ x_i`` по ВСЕМ
элементам с x_i>0 (отсутствующий в конфиге элемент даёт 0), затем

    D = D0_avg*exp(-Q_avg/(R*T))
        + (D0_avg/DRatio-A)*exp(-(Q_avg/2)/(R*T)),  R=8.3144,

где ``DRatio-A`` читается из ``configs/creep.def``.  Это отличается от
27-В (``effective_diffusivity`` нормирует только на покрытые элементы);
здесь ``coarse_effective_diffusivity`` повторяет именно ``diffCalc0``
(в ветке ``param_3 == 0``; ``_main`` зовёт ``diffCalc(...,1)``).

Всё, что не помечено [Н] в docstring, — вывод/реконструкция [В].
"""
from __future__ import annotations

from functools import lru_cache
import json
import math
import os
from pathlib import Path
from typing import Any, Mapping

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR_ENV = "THERMOGAR_JMATPRO_COARSEN_DIR"

SCHEMA_COARSEN = "thermogar-jmatpro-coarsening-1"
SCHEMA_MANIFEST = "thermogar-jmatpro-coarsening-manifest-1"

NICKEL_GROUP_ALLOYS = (
    "Nickel Based Superalloy", "NiFe Based Superalloy", "Single Crystal",
)
STEEL_GROUP_ALLOYS = (
    "Ferritic Stainless Steel", "Austenitic Stainless Steel",
    "Duplex Stainless Steel",
)


class CoarsenModelError(ValueError):
    """Ошибка входных данных модели укрупнения."""


def coarsen_data_dir(data_dir: str | Path | None = None) -> Path:
    if data_dir is not None:
        return Path(data_dir)
    env = os.environ.get(DATA_DIR_ENV)
    if env:
        return Path(env)
    return ROOT / "configs" / "jmatpro_coarsening"


@lru_cache(maxsize=4)
def _read_json(path: str) -> dict[str, Any]:
    with open(path, "r", encoding="utf-8") as handle:
        document = json.load(handle)
    if not isinstance(document, dict):
        raise CoarsenModelError(f"{path}: ожидался JSON-объект")
    return document


def load_config(data_dir: str | Path | None = None) -> dict[str, Any]:
    path = str(coarsen_data_dir(data_dir) / "coarsening.json")
    config = _read_json(path)
    if config.get("schema") != SCHEMA_COARSEN:
        raise CoarsenModelError("coarsening.json: неожиданная схема")
    return config


def _finite(value: float, name: str) -> float:
    try:
        number = float(value)
    except (TypeError, ValueError) as exc:
        raise CoarsenModelError(f"{name}: не число: {value!r}") from exc
    if not math.isfinite(number):
        raise CoarsenModelError(f"{name}: не конечное число: {value!r}")
    return number


def _constants(data_dir: str | Path | None) -> dict[str, float]:
    raw = load_config(data_dir).get("constants", {})
    required = ("eight", "nine", "gas_constant", "exponent", "time_factor_s",
                "nanometres_per_metre", "return_factor", "phi_main",
                "hm_to_sigma", "missing_ife_fallback")
    missing = [key for key in required if key not in raw]
    if missing:
        raise CoarsenModelError(f"coarsening.json: нет констант {missing}")
    return {key: float(raw[key]) for key in raw
            if isinstance(raw[key], (int, float))}


# ---------------------------------------------------------------------------
# LSW
# ---------------------------------------------------------------------------
def coarsen_rate_k(
    sigma_j_m2: float,
    d_eff_m2_s: float,
    v_molar_m3_mol: float,
    n_alpha: float,
    n_beta: float,
    temperature_k: float,
    *,
    phi: float = 2.0,
    data_dir: str | Path | None = None,
) -> float:
    """k в r³ − r0³ = k·t, м³/с (ур. LSW; без подгонки).

    k = 8·σ·D_eff·Nα(1−Nα)·Vm / (9·φ·(Nβ−Nα)²·R·T).
    R = 8.3144 (литерал ``coarse.exe``), φ по умолчанию 2.0 (как в ``_main``).
    """
    c = _constants(data_dir)
    sigma = _finite(sigma_j_m2, "sigma_j_m2")
    d_eff = _finite(d_eff_m2_s, "d_eff_m2_s")
    vm = _finite(v_molar_m3_mol, "v_molar_m3_mol")
    na = _finite(n_alpha, "n_alpha")
    nb = _finite(n_beta, "n_beta")
    temp = _finite(temperature_k, "temperature_k")
    ph = _finite(phi, "phi")
    if sigma <= 0.0:
        raise CoarsenModelError("sigma_j_m2 должен быть > 0")
    if d_eff <= 0.0:
        raise CoarsenModelError("d_eff_m2_s должен быть > 0")
    if vm <= 0.0:
        raise CoarsenModelError("v_molar_m3_mol должен быть > 0")
    if temp <= 0.0:
        raise CoarsenModelError("temperature_k должен быть > 0")
    if ph <= 0.0:
        raise CoarsenModelError("phi должен быть > 0")
    if not (0.0 <= na <= 1.0 and 0.0 <= nb <= 1.0):
        raise CoarsenModelError("Nα и Nβ — мольные доли, должны быть в [0, 1]")
    if nb == na:
        raise CoarsenModelError("Nβ == Nα: деление на ноль в (Nβ−Nα)²")
    numerator = (c["eight"] * sigma * d_eff * na * (1.0 - na) * vm)
    denominator = (c["nine"] * ph * (nb - na) ** 2 * c["gas_constant"] * temp)
    return numerator / denominator


def d_coarsen_rate_cal(
    sigma_j_m2: float,
    d_eff_m2_s: float,
    n_alpha: float,
    v_molar_m3_mol: float,
    phi: float,
    n_beta: float,
    temperature_k: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """Литеральный порт ``dCoarsenRateCal`` (``coarse.exe`` 0x40656c).

    Порядок аргументов — как в exe (cdecl, x87): sigma, D_eff, N_alpha, Vm,
    phi, N_beta, T.  Возвращает ``K_code`` (нм·ч^(−1/3), см. docstring
    модуля): ``2*pow(k,0.3333)*1e9*pow(3600,0.3333)``.
    """
    c = _constants(data_dir)
    k = coarsen_rate_k(sigma_j_m2, d_eff_m2_s, v_molar_m3_mol, n_alpha,
                       n_beta, temperature_k, phi=phi, data_dir=data_dir)
    root = math.pow(k, c["exponent"])
    seconds_to_hours = math.pow(c["time_factor_s"], c["exponent"])
    value = root * c["nanometres_per_metre"] * seconds_to_hours
    return c["return_factor"] * value


def k_from_code_rate(rate: float, *, data_dir: str | Path | None = None) -> float:
    """Обращение ``dCoarsenRateCal``: k (м³/с) из K_code."""
    c = _constants(data_dir)
    value = _finite(rate, "rate")
    if value <= 0.0:
        raise CoarsenModelError("rate должен быть > 0")
    inner = value / c["return_factor"] / c["nanometres_per_metre"] / math.pow(
        c["time_factor_s"], c["exponent"])
    if inner <= 0.0:
        raise CoarsenModelError("rate даёт неположительный k")
    return math.pow(inner, 1.0 / c["exponent"])


def radius_from_k(r0_m: float, k_m3_s: float, time_s: float) -> float:
    """r(t) = (r0³ + k·t)^(1/3), м.  Время в секундах, k в м³/с."""
    r0 = _finite(r0_m, "r0_m")
    k = _finite(k_m3_s, "k_m3_s")
    t = _finite(time_s, "time_s")
    if r0 <= 0.0:
        raise CoarsenModelError("r0_m должен быть > 0")
    if k < 0.0 or t < 0.0:
        raise CoarsenModelError("k и time_s должны быть >= 0")
    return (r0 ** 3 + k * t) ** (1.0 / 3.0)


def time_to_radius_s(r0_m: float, target_m: float, k_m3_s: float) -> float:
    """t = (r_target³ − r0³)/k, с; r_target >= r0 > 0, k > 0."""
    r0 = _finite(r0_m, "r0_m")
    rt = _finite(target_m, "target_m")
    k = _finite(k_m3_s, "k_m3_s")
    if r0 <= 0.0 or k <= 0.0 or rt < r0:
        raise CoarsenModelError("нужно r0>0, k>0, r_target>=r0")
    return (rt ** 3 - r0 ** 3) / k


def sigma_from_hm(hm: float, *, data_dir: str | Path | None = None) -> float:
    """σ = 7e-6·Hm — буквальный множитель ``_main`` coarse.exe (local_5c)."""
    c = _constants(data_dir)
    value = _finite(hm, "hm")
    if value <= 0.0:
        raise CoarsenModelError("hm должен быть > 0 (иначе σ<=0)")
    return value * c["hm_to_sigma"]


# ---------------------------------------------------------------------------
# Конфигурационные ключи tttconfig и развилки _main
# ---------------------------------------------------------------------------
def tttconfig_ife(alloy: str, phase: str, *,
                  data_dir: str | Path | None = None) -> float | None:
    """IFE из ``tttconfig.def`` (как читает ``_main`` steel-ветки).

    В ``configs/jmatpro_coarsening/coarsening.json`` лежат 7 IFE-записей
    Martensitic Stainless Steel — единственного сплава с IFE в
    ``tttconfig.def``.  Для Ferritic/Austenitic/Duplex ключа нет → None.
    """
    table = (load_config(data_dir).get("interfacial_energy", {})
             .get("tttconfig_ife", {}))
    alloy_row = table.get(alloy, {})
    value = alloy_row.get(phase)
    return None if value is None else float(value)


def interfacial_energy_for_alloy(
    alloy: str,
    phase: str,
    *,
    hm: float | None = None,
    data_dir: str | Path | None = None,
) -> tuple[float, str]:
    """σ (Дж/м²) и как она получена — как в ``_main`` coarse.exe.

    * Ni-based / NiFe / Single Crystal: ``sigma_from_hm(hm)`` (hm обязателен);
      статус ``"hm_x_7e-6"``.
    * Ferritic/Austenitic/Duplex: IFE из tttconfig; если ключа нет —
      заглушка 0.3 Дж/м², статус ``"missing_ife_fallback_0.3"`` (так в коде).
    * прочие alloy — ``CoarsenModelError``: в ``_main`` нет ветки.
    """
    c = _constants(data_dir)
    if alloy in NICKEL_GROUP_ALLOYS:
        if hm is None:
            raise CoarsenModelError(
                f"{alloy}: нужен hm — coarse.exe берёт σ=7e-6·Hm из coarsening.in")
        return sigma_from_hm(hm, data_dir=data_dir), "hm_x_7e-6"
    if alloy in STEEL_GROUP_ALLOYS:
        value = tttconfig_ife(alloy, phase, data_dir=data_dir)
        if value is None:
            return c["missing_ife_fallback"], "missing_ife_fallback_0.3"
        if value <= 0.0:
            return c["missing_ife_fallback"], "missing_ife_fallback_0.3"
        return value, "tttconfig_ife"
    raise CoarsenModelError(
        f"{alloy}: в _main coarse.exe нет ветки расчёта для этого типа сплава")


def _upper_map(mapping: Mapping[str, float]) -> dict[str, float]:
    out: dict[str, float] = {}
    for key, value in mapping.items():
        upper = str(key).strip().upper()
        if upper in out:
            raise CoarsenModelError(f"повторяющийся ключ после верхнего регистра: {key}")
        out[upper] = _finite(value, f"{key}")
    return out


def nickel_solute_fraction(values: Mapping[str, float], kind: str, *,
                           data_dir: str | Path | None = None) -> float:
    """Nα или Nβ для Ni-based по спискам элементов из ``ReadCoarIn``.

    ``kind='matrix'`` → ключи ``Al_M,Nb_M,Ti_M``; ``'precipitate'`` →
    ``Al,Nb,Ti`` (адреса строк 0x45107a..0x45108f).  ``values`` — доли
    элементов, как они приходят в ``coarsening.in`` (xCom).
    """
    cfg = load_config(data_dir)
    lists = cfg.get("nickel_based_solute_keys", {})
    if kind not in ("matrix", "precipitate"):
        raise CoarsenModelError("kind должен быть 'matrix' или 'precipitate'")
    keys = {str(k).upper() for k in lists[kind]}
    upper = _upper_map(values)
    total = sum(v for k, v in upper.items() if k in keys)
    if not (0.0 <= total <= 1.0):
        raise CoarsenModelError(f"N (={total}) вне [0,1]")
    return total


# ---------------------------------------------------------------------------
# Диффузия по diffCalc0 (coarse.exe) — не то же, что 27-В effective_diffusivity
# ---------------------------------------------------------------------------
@lru_cache(maxsize=4)
def _load_creep_json(path: str) -> dict[str, Any]:
    with open(path, "r", encoding="utf-8") as handle:
        return json.load(handle)


def coarse_effective_diffusivity(
    alloy: str,
    composition: Mapping[str, float],
    temperature_k: float,
    *,
    diffusion_json: str | Path | None = None,
    creep_json: str | Path | None = None,
    data_dir: str | Path | None = None,
) -> float:
    """D_eff по ``diffCalc0`` (coarse.exe) из 27-В JSON, м²/с.

    Отличия от ``thermogar_jmatpro_creep.effective_diffusivity``:
    усреднение D0/Q идёт по ВСЕМ элементам состава с x>0; элемент, которого
    нет в ``diffusion.def``, входит в знаменатель, но даёт нулевой вклад
    (в ``diffCalc0`` массивы D0/Q нулевые по умолчанию).  ``DRatio-A``
    берётся из ``creep.json`` (в exe — из ``configs/creep.def``).
    """
    c = _constants(data_dir)
    diff = _load_creep_json(str(diffusion_json or (ROOT / "configs" / "jmatpro_creep" / "diffusion.json")))
    creep = _load_creep_json(str(creep_json or (ROOT / "configs" / "jmatpro_creep" / "creep.json")))
    alloy_map = diff.get("alloy_map", {})
    if alloy not in alloy_map:
        raise CoarsenModelError(f"нет alloy_map[{alloy!r}] в diffusion.json")
    structure = alloy_map[alloy]
    rows = diff.get("structures", {}).get(structure, {})
    by_upper = {str(k).upper(): v for k, v in rows.items()}
    t = _finite(temperature_k, "temperature_k")
    if t <= 0.0:
        raise CoarsenModelError("temperature_k должен быть > 0")
    comp = {str(k).upper(): _finite(v, f"composition[{k}]")
            for k, v in composition.items()}
    total = sum(v for v in comp.values() if v > 0.0)
    if total <= 0.0:
        raise CoarsenModelError("пустой состав")
    sum_d0 = 0.0
    sum_q = 0.0
    for element, fraction in comp.items():
        if fraction <= 0.0:
            continue
        row = by_upper.get(element)
        if row is None:
            continue
        d0 = float(row["D0"]["value"])
        q = float(row["Q"]["value"])
        sum_d0 += fraction * d0
        sum_q += fraction * q
    d0_avg = sum_d0 / total
    q_avg = sum_q / total
    creep_params = creep.get("structures", {}).get(structure, {}).get("parameters", {})
    if "DRatio-A" not in creep_params:
        raise CoarsenModelError(f"нет DRatio-A для {structure}")
    d_ratio = float(creep_params["DRatio-A"])
    if d_ratio <= 0.0:
        raise CoarsenModelError("DRatio-A должен быть > 0")
    r = c["gas_constant"]
    d_lattice = d0_avg * math.exp(-q_avg / (r * t))
    d_pipe = (d0_avg / d_ratio) * math.exp(-(q_avg / 2.0) / (r * t))
    return d_lattice + d_pipe


def coarsening_assessment(
    sigma_j_m2: float,
    d_eff_m2_s: float,
    v_molar_m3_mol: float,
    n_alpha: float,
    n_beta: float,
    temperature_k: float,
    *,
    r0_m: float,
    time_s: float,
    phi: float = 2.0,
    data_dir: str | Path | None = None,
) -> dict[str, float]:
    """Сводка: k (СИ), K_code, r(t) и r0; всё в согласованных единицах."""
    k = coarsen_rate_k(sigma_j_m2, d_eff_m2_s, v_molar_m3_mol, n_alpha, n_beta,
                       temperature_k, phi=phi, data_dir=data_dir)
    rate = d_coarsen_rate_cal(sigma_j_m2, d_eff_m2_s, n_alpha, v_molar_m3_mol,
                              phi, n_beta, temperature_k, data_dir=data_dir)
    return {
        "k_m3_s": k,
        "code_rate_nm_h_minus_one_third": rate,
        "radius_m": radius_from_k(r0_m, k, time_s),
        "r0_m": float(r0_m),
        "time_s": float(time_s),
    }

# -*- coding: utf-8 -*-
"""JMatPro 7: отпуск (``temper.exe``) — восстановленная модель.

Волна 27-Ж.  Данные — JMatPro 7, Sente Software Ltd.; правообладатель
разрешил использование с атрибуцией в руководстве пользователя (см.
``attribution`` в JSON и ``tasks/WAVE27_ZH_REPORT.md``).

Что именно в коде (наблюдение, REA 6.9.0 + Ghidra 12.2, 17.12.2026)
====================================================================

``temper.exe`` (sha256 ``d6710031…c9d73``, PE32 x86 MinGW, COFF-символы,
x87 ``float10``; не запускался — в ``_main`` лицензионная проверка ``hp``).

``calcTemper`` (VA 0x425b2e) читает ``configs/sh.cfg`` через
``readConfigFile``.  Вопреки ожиданию, **физических констант в sh.cfg
нет**: файл содержит только коэффициенты пересчёта прочность↔твёрдость
(``CoefA..E``), ``FStrA/B`` и ``maxValue-*`` (100 записей).  Константы
``TaylorFactor``, ``BurgersVector``, ``NumberNucleationSite``, ``D0``,
``Q``, ``GasConstant``, ``MolarVolumeCementite``,
``InterfacialEnergyCementite``, ``DeltaCementite``,
``CoherencyCementite`` лежат в ``.data`` при 0x4e8010..0x4e8058 как
начальные значения глобалов (см. ``global_defaults`` в JSON).  ``Q``
хранится отрицательным (-85000), а код делает ``exp(Q/(R*T))``.

Последовательность ``calcTemper``:

1. ``f = getEqMFraM3C(x_C) = 0.15575*x_C*100 - 0.0025``, где x_C —
   **массовая доля** углерода (0..1), не масс.%.  ``readIn`` (0x42b9ee)
   присваивает ``__dCarbonWT`` значение C из ``temp/GUI.dat`` без
   масштабирования; ``mass.% = 100*x_C``.  При f<=0 — выход.
2. ``r0 = pow(0.2387318563789152 * f / N, 1/3)``, м (N=5e21).
3. Для каждой температуры T (K) и каждого времени t (с):
     ``D = D0*exp(Q/(R*T))``
     ``g = 5e-6*exp(0.0069*T)``
     ``r = r0``; для k=1..floor(t):
       ``A = 5.0*(r0/r)^3 + sigma``
       ``B = 8.0*D*A*g*Vm``
       ``x = B/(9.0*R*T)``
       ``r = pow(pow(pow(x,1/3),3.0) + pow(r,3.0), 1/3)``
     (внешний ``r0`` в (r0/r)^3 — радиус на начало температуры; перед
      каждым (T,t) он сбрасывается к начальному r0; явный шаг 1 с).
4. ``FerStr = (630.0 - 0.15*(T - 273.15))*1e6`` Па.
5. ``Cem = dCemStrength(2*r, f, b, G, M, B, E, nu, dG, coh, r0)`` Па;
   ``YS = FerStr + Cem``.  Важно: 11-й аргумент — **r0**, а не текущий
   r: к моменту вызова ``local_94`` уже сброшен в ``local_154`` (=r0).
6. ``TS = getSHValue("General Steel", "Yield Stress", "Tensile Stress",
   YS/1e6)*1e6``; ``Hv = getSHValue("General Steel", "Yield Stress",
   "Hardness", YS/1e6)``; ``HRc = 122.0 - 1659.2/sqrt(Hv + 20.0)``.

``dCemStrength`` (0x403cec) = ``dOrowan`` (0x403c4e) + когерентно-
модульный член; оба разбираются в ``results/wave27_zh/reverse_temper.md``.
[Н] — прочитано из инструкций (адреса в JSON), [В] — физическая
интерпретация/названия величин, [?] — не установлено (единицы
``sigma`` внутри dCemStrength, смысл ``g(T)`` и ``DeltaCementite``).
"""
from __future__ import annotations

from dataclasses import dataclass
from functools import lru_cache
import json
import math
import os
from pathlib import Path
from typing import Any, Iterable, Mapping, Sequence

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR_ENV = "THERMOGAR_JMATPRO_TEMPER_DIR"

SCHEMA_MODEL = "thermogar-jmatpro-temper-model-1"
SCHEMA_SH_CFG = "thermogar-jmatpro-temper-sh-cfg-1"


class TemperModelError(ValueError):
    """Ошибка входных данных модели отпуска."""


@dataclass(frozen=True)
class MatrixProperties:
    """Свойства матрицы при комнатной температуре (``temp/coldfire.in``).

    В temper.exe это глобалы ``__dMatSM``, ``__dMatBM``, ``__dMatYM``,
    ``__dMatPR`` (0x4f7118, 0x4f7128, 0x4f7120, 0x4f7130).  Модуль ждёт
    модули в Па (как их использует dOrowan/dCemStrength: G*b даёт Па·м);
    в файле coldfire.out JMatPro печатает SM/BM/YM в ГПа — при чтении
    такого файла умножьте на 1e9.
    """

    shear_modulus_pa: float
    bulk_modulus_pa: float
    youngs_modulus_pa: float
    poisson_ratio: float

    def validated(self) -> "MatrixProperties":
        values = {
            "shear_modulus_pa": _finite(self.shear_modulus_pa, "shear_modulus_pa"),
            "bulk_modulus_pa": _finite(self.bulk_modulus_pa, "bulk_modulus_pa"),
            "youngs_modulus_pa": _finite(self.youngs_modulus_pa, "youngs_modulus_pa"),
            "poisson_ratio": _finite(self.poisson_ratio, "poisson_ratio"),
        }
        if values["shear_modulus_pa"] <= 0.0:
            raise TemperModelError("shear_modulus_pa должен быть > 0")
        if values["bulk_modulus_pa"] <= 0.0:
            raise TemperModelError("bulk_modulus_pa должен быть > 0")
        if values["youngs_modulus_pa"] <= 0.0:
            raise TemperModelError("youngs_modulus_pa должен быть > 0")
        if values["poisson_ratio"] <= -1.0:
            raise TemperModelError("poisson_ratio должен быть > -1")
        return MatrixProperties(**values)


def _finite(value: Any, name: str) -> float:
    try:
        number = float(value)
    except (TypeError, ValueError) as exc:
        raise TemperModelError(f"{name}: не число: {value!r}") from exc
    if not math.isfinite(number):
        raise TemperModelError(f"{name}: не конечное число: {value!r}")
    return number


def temper_data_dir(data_dir: str | Path | None = None) -> Path:
    if data_dir is not None:
        return Path(data_dir)
    env = os.environ.get(DATA_DIR_ENV)
    if env:
        return Path(env)
    return ROOT / "configs" / "jmatpro_temper"


@lru_cache(maxsize=8)
def _read_json(path: str) -> dict[str, Any]:
    with open(path, "r", encoding="utf-8") as handle:
        document = json.load(handle)
    if not isinstance(document, dict):
        raise TemperModelError(f"{path}: ожидался JSON-объект")
    return document


def load_model(data_dir: str | Path | None = None) -> dict[str, Any]:
    path = str(temper_data_dir(data_dir) / "temper_model.json")
    document = _read_json(path)
    if document.get("schema") != SCHEMA_MODEL:
        raise TemperModelError("temper_model.json: неожиданная схема")
    return document


def load_sh_cfg(data_dir: str | Path | None = None) -> dict[str, Any]:
    path = str(temper_data_dir(data_dir) / "sh_cfg.json")
    document = _read_json(path)
    if document.get("schema") != SCHEMA_SH_CFG:
        raise TemperModelError("sh_cfg.json: неожиданная схема")
    return document


def _literal_group(function: str, data_dir: str | Path | None = None) -> dict[str, float]:
    group = load_model(data_dir).get("literals", {}).get(function, {})
    if not group:
        raise TemperModelError(f"temper_model.json: нет литералов {function}")
    return {role: float(item["value"]) for role, item in group.items()}


def exe_defaults(data_dir: str | Path | None = None) -> dict[str, float]:
    """Начальные значения глобалов из .data temper.exe (0x4e8010..0x4e8058)."""
    group = load_model(data_dir).get("global_defaults", {})
    return {name: float(item["value"]) for name, item in group.items()}


# ---------------------------------------------------------------------------
# Углерод, начальный радиус, диффузия
# ---------------------------------------------------------------------------


def carbon_weight_fraction(carbon_wt_percent: float) -> float:
    """Масс.% → массовая доля (0..1).  ``__dCarbonWT`` в exe — доля."""
    value = _finite(carbon_wt_percent, "carbon_wt_percent")
    if not (0.0 < value <= 100.0):
        raise TemperModelError("carbon_wt_percent должен быть в (0, 100]")
    return value / 100.0


def equilibrium_m3c_fraction(
    carbon_weight_fraction_value: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """``getEqMFraM3C`` (0x425b0e): f = 0.15575·x·100 − 0.0025.

    x — массовая доля C (0..1).  По величине f — доля M3C (для 0.42 масс.%
    C f=0.062915 ≈ массовая доля Fe3C), а не мольная доля (мольная была бы
    ≈0.02).  Значение может быть <=0 — тогда ``calcTemper`` печатает
    "No cementite appears in this alloy" и выходит.
    """
    c = _literal_group("getEqMFraM3C", data_dir)
    x = _finite(carbon_weight_fraction_value, "carbon_weight_fraction_value")
    return (x * c["m3c_per_carbon"]) * c["hundred"] + c["m3c_intercept"]


def equilibrium_m3c_from_wt_percent(
    carbon_wt_percent: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """Удобная обёртка: масс.% C → равновесная доля M3C (по формуле — массовая)."""
    return equilibrium_m3c_fraction(
        carbon_weight_fraction(carbon_wt_percent), data_dir=data_dir)


def initial_radius_m(
    mole_fraction_m3c: float,
    *,
    number_nucleation_sites_m3: float | None = None,
    data_dir: str | Path | None = None,
) -> float:
    """Начальный радиус цементита, м (``calcTemper`` 0x425de7..0x425e14).

    r0 = pow(0.2387318563789152 · f / N, 1/3), N по умолчанию 5e21 м^-3.
    """
    c = _literal_group("calcTemper", data_dir)
    defaults = exe_defaults(data_dir)
    f = _finite(mole_fraction_m3c, "mole_fraction_m3c")
    n = (defaults["NumberNucleationSite"] if number_nucleation_sites_m3 is None
         else _finite(number_nucleation_sites_m3, "number_nucleation_sites_m3"))
    if f <= 0.0:
        raise TemperModelError("mole_fraction_m3c должен быть > 0")
    if n <= 0.0:
        raise TemperModelError("number_nucleation_sites_m3 должен быть > 0")
    base = c["initial_radius_prefactor"] * (f / n)
    return math.pow(base, c["pow_exponent_1_over_3"])


def carbon_diffusivity(
    temperature_k: float,
    *,
    d0_m2_s: float | None = None,
    q_j_per_mol: float | None = None,
    gas_constant_j_per_mol_k: float | None = None,
    data_dir: str | Path | None = None,
) -> float:
    """D = D0·exp(Q/(R·T)), м²/с; Q в exe отрицательна (-85000)."""
    defaults = exe_defaults(data_dir)
    temp = _finite(temperature_k, "temperature_k")
    d0 = (defaults["D0_CarbonDiffusion"] if d0_m2_s is None
          else _finite(d0_m2_s, "d0_m2_s"))
    q = (defaults["Q_CarbonDiffusion"] if q_j_per_mol is None
         else _finite(q_j_per_mol, "q_j_per_mol"))
    r_gas = (defaults["GasConstant"] if gas_constant_j_per_mol_k is None
             else _finite(gas_constant_j_per_mol_k, "gas_constant_j_per_mol_k"))
    if temp <= 0.0:
        raise TemperModelError("temperature_k должен быть > 0")
    if r_gas <= 0.0:
        raise TemperModelError("gas_constant_j_per_mol_k должен быть > 0")
    return math.exp((q / r_gas) / temp) * d0


def growth_temperature_factor(
    temperature_k: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """g(T) = 5e-6·exp(0.0069·T) — литерал calcTemper (0x4263ef..0x426429)."""
    c = _literal_group("calcTemper", data_dir)
    temp = _finite(temperature_k, "temperature_k")
    return c["growth_prefactor_s_per_m"] * math.exp(
        c["growth_exponent_per_K"] * temp)


# ---------------------------------------------------------------------------
# dOrowan и dCemStrength
# ---------------------------------------------------------------------------


def d_orowan(
    two_radius_m: float,
    mole_fraction_m3c: float,
    burgers_vector_m: float,
    shear_modulus_pa: float,
    taylor_factor: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """Литеральный порт ``dOrowan`` (0x403c4e), Па.

    r = two_radius_m/2;  A = (1.23·sqrt((2π/3)/f) − sqrt(8/3))·r
    return ln(max(r,b)/b) · (G·1.2·b)/(A·2π·[6.283186]) · 0.84 · M
    """
    c = _literal_group("dOrowan", data_dir)
    two_r = _finite(two_radius_m, "two_radius_m")
    f = _finite(mole_fraction_m3c, "mole_fraction_m3c")
    b = _finite(burgers_vector_m, "burgers_vector_m")
    g = _finite(shear_modulus_pa, "shear_modulus_pa")
    m = _finite(taylor_factor, "taylor_factor")
    if f <= 0.0:
        raise TemperModelError("mole_fraction_m3c должен быть > 0")
    if b <= 0.0:
        raise TemperModelError("burgers_vector_m должен быть > 0")
    r = two_r / c["two"]
    spacing_term = (
        c["one_point_two_three"] * math.sqrt(c["two_pi_over_three"] / f)
        - c["sqrt_eight_over_three"]) * r
    r_log = r if r > b else b
    prefactor = (
        (g * c["one_point_two"] * b) / (spacing_term * c["two_pi_digits_6_283186"])
    ) * c["zero_point_eight_four"]
    return math.log(r_log / b) * prefactor * m


def d_cem_strength(
    two_radius_m: float,
    mole_fraction_m3c: float,
    burgers_vector_m: float,
    shear_modulus_pa: float,
    taylor_factor: float,
    bulk_modulus_pa: float,
    youngs_modulus_pa: float,
    poisson_ratio: float,
    delta_cementite: float,
    coherency_cementite: float,
    reference_radius_m: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """Литеральный порт ``dCemStrength`` (0x403cec), Па.

    Аргументы — в порядке exe (cdecl): 2r, f_M3C, b, G(SM), M, B(BM),
    E(YM), nu(PR), dG(DeltaCementite), coh(CoherencyCementite), r_ref.
    ``reference_radius_m`` — 11-й аргумент exe: ``local_94`` после
    сброса в ``local_154``, т.е. радиус на начало температуры (r0),
    а не текущий радиус.  ``two_radius_m`` — 2·текущего радиуса.

    c = max(r_cur, b)
    L = (B·3·dG)/(B·3 + 2E/(nu+1))
    cem = sqrt(f) · ((r_ref/c)·coh)^1.5 · M · G · L^1.5 · (c/b)^0.5
          · sqrt(0.477464829275686)
    return dOrowan(2·r_cur,f,b,G,M) + cem

    Зависимость cem от текущего радиуса — r_cur^(-1) (при r_cur>b),
    поэтому укрупнение разупрочняет (см. тесты монотонности).
    """
    c = _literal_group("dCemStrength", data_dir)
    two_r = _finite(two_radius_m, "two_radius_m")
    f = _finite(mole_fraction_m3c, "mole_fraction_m3c")
    b = _finite(burgers_vector_m, "burgers_vector_m")
    g = _finite(shear_modulus_pa, "shear_modulus_pa")
    m = _finite(taylor_factor, "taylor_factor")
    bulk = _finite(bulk_modulus_pa, "bulk_modulus_pa")
    young = _finite(youngs_modulus_pa, "youngs_modulus_pa")
    nu = _finite(poisson_ratio, "poisson_ratio")
    dg = _finite(delta_cementite, "delta_cementite")
    coh = _finite(coherency_cementite, "coherency_cementite")
    r_ref = _finite(reference_radius_m, "reference_radius_m")
    if f <= 0.0:
        raise TemperModelError("mole_fraction_m3c должен быть > 0")
    if b <= 0.0:
        raise TemperModelError("burgers_vector_m должен быть > 0")
    if r_ref <= 0.0:
        raise TemperModelError("reference_radius_m должен быть > 0")
    c_local = two_r / c["two"]
    if c_local <= b:
        c_local = b
    term_radius = math.pow((r_ref / c_local) * coh, c["three_halves"])
    term_modulus = (bulk * c["three"] * dg) / (
        bulk * c["three"]
        + (young + young) / (nu + 1.0))
    term_prefactor = term_radius * m * g
    term_cem = (
        math.sqrt(f)
        * (term_prefactor * math.pow(term_modulus, c["three_halves"])
           * math.pow(c_local / b, c["one_half"])
           * math.pow(c["three_over_two_pi"], c["one_half"])))
    return d_orowan(two_r, f, b, g, m, data_dir=data_dir) + term_cem


def ferrite_strength_pa(
    temperature_k: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """σ_феррита = (630.0 − 0.15·(T − 273.15))·1e6 Па (0x426684..0x4266ac)."""
    c = _literal_group("calcTemper", data_dir)
    temp = _finite(temperature_k, "temperature_k")
    return (
        c["ferrite_strength_at_273K_MPa"]
        - (temp - c["kelvin_offset_273_15"]) * c["ferrite_strength_slope_per_K"]
    ) * c["MPa_to_Pa"]


def hrc_from_hv(hv: float, *, data_dir: str | Path | None = None) -> float:
    """HRc = 122.0 − 1659.2/sqrt(Hv + 20.0) (0x426e89..0x426ebb)."""
    c = _literal_group("calcTemper", data_dir)
    value = _finite(hv, "hv")
    return c["HRc_intercept_122"] - c["HRc_numerator_1659_2"] / math.pow(
        value + c["HRc_sqrt_offset_Hv"], c["square_root_exponent"])


# ---------------------------------------------------------------------------
# Пересчёты getSHValue из configs/sh.cfg
# ---------------------------------------------------------------------------


def _sh_lookup(group: str, alloy: str,
               data_dir: str | Path | None = None) -> float:
    table = load_sh_cfg(data_dir).get("by_group", {}).get(group, {})
    if alloy not in table:
        raise TemperModelError(f"sh.cfg: нет {group} для сплава {alloy!r}")
    return float(table[alloy])


def hardness_from_yield_strength(
    alloy: str,
    yield_strength_value: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """Hv = getSHValue(alloy, "Yield Stress", "Hardness", value)."""
    from_prop, to_prop = "Yield Stress", "Hardness"
    return get_sh_value(alloy, from_prop, to_prop, yield_strength_value,
                        data_dir=data_dir)


def tensile_strength_from_yield_strength(
    alloy: str,
    yield_strength_value: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """TS = getSHValue(alloy, "Yield Stress", "Tensile Stress", value)."""
    from_prop, to_prop = "Yield Stress", "Tensile Stress"
    return get_sh_value(alloy, from_prop, to_prop, yield_strength_value,
                        data_dir=data_dir)


def sh_coefficients(
    alloy: str, *, data_dir: str | Path | None = None,
) -> dict[str, float]:
    """CoefA..CoefE сплава из sh.cfg."""
    return {
        letter: _sh_lookup(f"Coef{letter}", alloy, data_dir=data_dir)
        for letter in "ABCDE"
    }


def ys_to_ts(
    yield_strength_mpa: float,
    temperature_k: float = 298.15,
    alloy: str = "General Steel",
    *,
    data_dir: str | Path | None = None,
) -> float:
    """``ys_to_ts`` (0x401fc4): пересчёт YS→TS, значения в МПа.

    f = coefA·exp(coefB·YS)·((T−298.15)²·coefE + (T−298.15)·coefD + 1)
        (при T<298.15 множитель по T равен 1); f=max(f,0.0001)
    TS = pow(f·12.5/(1−f), f)·(1−f)·YS·pow(40.0,f)

    ``calcTemper`` вызывает это через getSHValue с T=298.15 K
    (литерал 0x4ec000 в обёртке getSHValue).
    """
    c = _literal_group("ys_to_ts", data_dir)
    coef = sh_coefficients(alloy, data_dir=data_dir)
    ys = _finite(yield_strength_mpa, "yield_strength_mpa")
    temp = _finite(temperature_k, "temperature_k")
    dt = temp - c["reference_temperature_K_298_15"]
    exponent = coef["A"] * math.exp(coef["B"] * ys)
    local = (
        (dt * dt * coef["E"] + dt * coef["D"] + 1.0) * exponent)
    if temp < c["reference_temperature_K_298_15"]:
        local = exponent
    if local < c["fraction_lower_floor_0_0001"]:
        local = c["fraction_lower_floor_0_0001"]
    if local >= 1.0:
        raise TemperModelError("ys_to_ts: f >= 1 (пересчёт YS→TS не определён)")
    value = (
        math.pow((local * c["numerator_12_5"]) / (1.0 - local), local)
        * ((1.0 - local) * ys)
        * math.pow(c["base_40"], local))
    return value


def ys_to_h(
    yield_strength_mpa: float,
    temperature_k: float = 298.15,
    alloy: str = "General Steel",
    *,
    data_dir: str | Path | None = None,
) -> float:
    """``ys_to_h`` (0x4020d0): пересчёт YS→Hv, значения в МПа → Hv.

    f — то же самое, что в ``ys_to_ts`` (CoefA, B, D, E);
    Hv = coefC·YS·pow(40.0, f)/9.8.
    """
    c = _literal_group("ys_to_h", data_dir)
    coef = sh_coefficients(alloy, data_dir=data_dir)
    ys = _finite(yield_strength_mpa, "yield_strength_mpa")
    temp = _finite(temperature_k, "temperature_k")
    dt = temp - c["reference_temperature_K_298_15"]
    exponent = coef["A"] * math.exp(coef["B"] * ys)
    local = (
        (dt * dt * coef["E"] + dt * coef["D"] + 1.0) * exponent)
    if temp < c["reference_temperature_K_298_15"]:
        local = exponent
    if local < c["fraction_lower_floor_0_0001"]:
        local = c["fraction_lower_floor_0_0001"]
    return ((coef["C"] * ys) * math.pow(c["base_40"], local)) / c["divide_9_8"]


def get_sh_value(
    alloy: str,
    from_property: str,
    to_property: str,
    value: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """Порт ``getSHValue`` (0x4013de → 0x4015ce) для пересчётов sh.cfg.

    Реализуются два перехода, которые вызывает ``calcTemper``:
    "Yield Stress" → "Tensile Stress" и "Yield Stress" → "Hardness".
    Остальные сочетания дают ``TemperModelError``.
    """
    alloy = str(alloy)
    frm = str(from_property)
    to = str(to_property)
    number = _finite(value, "value")
    temperature = _literal_group(
        "getSHValue_wrapper", data_dir)["temperature_K_298_15"]
    if frm == to:
        return number
    if frm in ("Yield Stress", "YS"):
        if to in ("Tensile Stress", "TS"):
            return ys_to_ts(number, temperature, alloy, data_dir=data_dir)
        if to in ("Hardness", "H"):
            return ys_to_h(number, temperature, alloy, data_dir=data_dir)
    raise TemperModelError(
        "getSHValue: реализованы только прямые переходы Yield Stress → "
        "Tensile Stress/Hardness (их вызывает calcTemper); обратные "
        "переходы в exe идут через Newton и в модуле не реализованы")


# ---------------------------------------------------------------------------
# Полный расчёт calcTemper
# ---------------------------------------------------------------------------


def _constants_for_run(data_dir: str | Path | None) -> dict[str, float]:
    defaults = exe_defaults(data_dir)
    literals = _literal_group("calcTemper", data_dir)
    return {**defaults, **literals}


def _radius_step(
    radius_m: float,
    initial_radius_m_value: float,
    temperature_k: float,
    diffusivity_m2_s: float,
    growth_factor: float,
    constants: Mapping[str, float],
) -> float:
    """Один шаг k (1 с) внутреннего цикла calcTemper (0x4264de..0x4265e5)."""
    a = (
        constants["five"] * math.pow(
            initial_radius_m_value / radius_m, constants["three"])
        + constants["InterfacialEnergyCementite"])
    b = (
        ((constants["eight"] * diffusivity_m2_s) * a)
        * growth_factor
    ) * constants["MolarVolumeCementite"]
    n = (constants["nine"] * constants["GasConstant"]) * temperature_k
    x = b / n
    root = math.pow(x, constants["pow_exponent_1_over_3"])
    increment = math.pow(root, constants["three"])
    total = increment + math.pow(radius_m, constants["three"])
    return math.pow(total, constants["pow_exponent_1_over_3"])


def _tempering_radius_series(
    temperature_k: float,
    times_s: Sequence[float],
    f_m3c: float,
    r0_m: float,
    constants: Mapping[str, float],
    *,
    data_dir: str | Path | None = None,
) -> list[tuple[float, int]]:
    """Радиусы и число шагов для одной температуры (как внутренний цикл exe)."""
    diffusivity = carbon_diffusivity(temperature_k, data_dir=data_dir)
    growth = growth_temperature_factor(temperature_k, data_dir=data_dir)
    out: list[tuple[float, int]] = []
    for raw_time in times_s:
        time_s = _finite(raw_time, "time_s")
        if time_s < 1.0:
            raise TemperModelError(
                "time_s < 1: в calcTemper цикл k=1.. начинается с k=1, "
                "при t<1 local_9c не инициализирован (поведение exe не определено)")
        steps = int(math.floor(time_s))
        radius = r0_m
        k = 1
        while time_s >= k:
            radius = _radius_step(radius, r0_m, temperature_k, diffusivity,
                                  growth, constants)
            k += 1
        out.append((radius, steps))
    return out


def tempering_point(
    temperature_k: float,
    time_s: float,
    carbon_wt_percent: float,
    matrix: MatrixProperties,
    *,
    alloy: str = "General Steel",
    data_dir: str | Path | None = None,
) -> dict[str, float]:
    """Одна точка (T, t) модели отпуска — результат ``calcTemper``.

    ``carbon_wt_percent`` — масс.% C (например 0.42 для стали 5140).
    ``matrix`` — свойства матрицы (феррита) при RT в Па.
    Возвращает радиус (м/нм), FerStr, CohStr, TotYS, TS в МПа, Hv, HRc.
    """
    model_const = matrix.validated()
    c = _constants_for_run(data_dir)
    temp = _finite(temperature_k, "temperature_k")
    if temp <= 0.0:
        raise TemperModelError("temperature_k должен быть > 0")
    f = equilibrium_m3c_from_wt_percent(carbon_wt_percent, data_dir=data_dir)
    if f <= 0.0:
        raise TemperModelError(
            "No cementite appears in this alloy. Calculation stops.")
    r0 = initial_radius_m(f, data_dir=data_dir)
    pairs = _tempering_radius_series(
        temp, [time_s], f, r0, c, data_dir=data_dir)
    radius, steps = pairs[0]
    fer = ferrite_strength_pa(temp, data_dir=data_dir)
    cem = d_cem_strength(
        2.0 * radius, f, c["BurgersVector"], model_const.shear_modulus_pa,
        c["TaylorFactor"], model_const.bulk_modulus_pa,
        model_const.youngs_modulus_pa, model_const.poisson_ratio,
        c["DeltaCementite"], c["CoherencyCementite"], r0,
        data_dir=data_dir)
    ys_pa = fer + cem
    ys_mpa = ys_pa / c["MPa_to_Pa"]
    ts_mpa = get_sh_value(alloy, "Yield Stress", "Tensile Stress", ys_mpa,
                          data_dir=data_dir)
    hv = get_sh_value(alloy, "Yield Stress", "Hardness", ys_mpa,
                      data_dir=data_dir)
    hrc = hrc_from_hv(hv, data_dir=data_dir)
    return {
        "temperature_k": temp,
        "time_s": float(time_s),
        "steps": float(steps),
        "mole_fraction_m3c": f,
        "initial_radius_nm": r0 * c["metres_to_nanometres"],
        "radius_m": radius,
        "radius_nm": radius * c["metres_to_nanometres"],
        "ferrite_strength_mpa": fer / c["MPa_to_Pa"],
        "cementite_strength_mpa": cem / c["MPa_to_Pa"],
        "yield_strength_mpa": ys_mpa,
        "tensile_strength_mpa": ts_mpa,
        "hardness_hv": hv,
        "hardness_hrc": hrc,
    }


def calculate_tempering(
    temperatures_k: Iterable[float],
    times_s: Iterable[float],
    carbon_wt_percent: float,
    matrix: MatrixProperties,
    *,
    alloy: str = "General Steel",
    data_dir: str | Path | None = None,
) -> list[dict[str, float]]:
    """Сетка T×t ``calcTemper``: строки в порядке T наружу, t внутрь.

    Для каждой температуры D(T) и g(T) считаются один раз; каждая
    строка (T,t) начинает радиус с r0 и делает floor(t) шагов по 1 с —
    ровно как в exe (см. ``_tempering_radius_series``).
    """
    model_const = matrix.validated()
    c = _constants_for_run(data_dir)
    temps = [_finite(v, "temperature_k") for v in temperatures_k]
    times = [_finite(v, "time_s") for v in times_s]
    if not temps or not times:
        raise TemperModelError("нужны непустые списки температур и времён")
    if any(v <= 0.0 for v in temps):
        raise TemperModelError("temperature_k должен быть > 0")
    f = equilibrium_m3c_from_wt_percent(carbon_wt_percent, data_dir=data_dir)
    if f <= 0.0:
        raise TemperModelError(
            "No cementite appears in this alloy. Calculation stops.")
    r0 = initial_radius_m(f, data_dir=data_dir)
    rows: list[dict[str, float]] = []
    for temp in temps:
        radii = _tempering_radius_series(
            temp, times, f, r0, c, data_dir=data_dir)
        for time_s, (radius, steps) in zip(times, radii):
            fer = ferrite_strength_pa(temp, data_dir=data_dir)
            cem = d_cem_strength(
                2.0 * radius, f, c["BurgersVector"],
                model_const.shear_modulus_pa, c["TaylorFactor"],
                model_const.bulk_modulus_pa,
                model_const.youngs_modulus_pa, model_const.poisson_ratio,
                c["DeltaCementite"], c["CoherencyCementite"], r0,
                data_dir=data_dir)
            ys_pa = fer + cem
            ys_mpa = ys_pa / c["MPa_to_Pa"]
            ts_mpa = get_sh_value(alloy, "Yield Stress", "Tensile Stress",
                                  ys_mpa, data_dir=data_dir)
            hv = get_sh_value(alloy, "Yield Stress", "Hardness", ys_mpa,
                              data_dir=data_dir)
            rows.append({
                "temperature_k": temp,
                "time_s": time_s,
                "steps": float(steps),
                "mole_fraction_m3c": f,
                "initial_radius_nm": r0 * c["metres_to_nanometres"],
                "radius_m": radius,
                "radius_nm": radius * c["metres_to_nanometres"],
                "ferrite_strength_mpa": fer / c["MPa_to_Pa"],
                "cementite_strength_mpa": cem / c["MPa_to_Pa"],
                "yield_strength_mpa": ys_mpa,
                "tensile_strength_mpa": ts_mpa,
                "hardness_hv": hv,
                "hardness_hrc": hrc_from_hv(hv, data_dir=data_dir),
            })
    return rows


__all__ = [
    "TemperModelError", "MatrixProperties", "temper_data_dir", "load_model",
    "load_sh_cfg", "exe_defaults", "carbon_weight_fraction",
    "equilibrium_m3c_fraction", "equilibrium_m3c_from_wt_percent",
    "initial_radius_m", "carbon_diffusivity", "growth_temperature_factor",
    "d_orowan", "d_cem_strength", "ferrite_strength_pa", "hrc_from_hv",
    "get_sh_value", "hardness_from_yield_strength",
    "tensile_strength_from_yield_strength", "sh_coefficients", "ys_to_ts",
    "ys_to_h", "tempering_point", "calculate_tempering",
]

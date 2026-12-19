# -*- coding: utf-8 -*-
"""Реаустенитизация JMatPro 7 по статическому разбору ``reaus.exe`` (волна 27-З).

Что восстановлено из кода
-------------------------
``reAust`` (VA 0x42cb3e) — не «одна формула», а двухстадийная KJMA/Avrami
кинетика на пути нагрева:

1. **PTOA** (pearlite → austenite).  Для каждой температуры CHT-сетки
   (298.15 K … ``_dTst``, шаг 1 K) считается

       D(T)    = 1.5e-5 · exp(-136000 / (8.3144 · T))        [м²/с]
       g(T)    = k_PTOA · D(T) · ΔG_PA(T) / (8.3144 · T)
       NG(T)   = Nv_PTOA · g(T)^p_PTOA · L0_PTOA^(3-p_PTOA)
       f_P(new)= f_P(old) + [1-exp(-NG·(x+dt)^p)]
                           - [1-exp(-NG·x^p)]
       x       = (-ln(1-f_P(old))/NG)^(1/p)

   первый активный шаг: ``f_P = 1-exp(-NG·dt^p)``.

2. **FATOA** (ferrite + austenite → austenite), включается, когда
   ``f_P >= 0.1`` (или ``_bNoCm``).  Та же схема с ``k_FATOA, Nv_FATOA,
   L0_FATOA, p_FATOA`` и движущей силой ``ΔG_FAA(T) · fac``, где
   ``fac = (1 - f_A)``, но при ``f_A >= 0.01`` код жёстко ставит
   ``fac = 0.99``.  Итог ограничивается сверху равновесной долей
   аустенита ``Aeq(T)`` из ``_dTA0/_dAusMFraEq0``.

``dGrowthCalc(a,b,c,d)`` (0x432516): ``a*b*c / 8.3144 / d``; в вызовах
``a = k`` (reaconfig), ``b = D(T)`` (литералы 0x4c17d0/0x4c17d8),
``c = ΔG`` (линейная интерполяция ``_dGPA``/``_dGFAA``), ``d = T`` (K).

``GetNG(Nv,growth,L0,p) = Nv·growth^p·L0^(3-p)``.
``GetX(NG,x,p) = 1-exp(-NG·x^p)``.

Параметры — ``configs/reaconfig.def``: 2 набора × 2 модели × ``p,Nv,k,L0``
(N — normalised, Q — quenched & tempered; PTOA — pearlite→austenite,
FATOA — ferrite+austenite→austenite).  Константы и адреса —
``configs/jmatpro_reaus/reaus_model.json``.  Модуль стандартной библиотекой
читает только JSON (``reaconfig.json``); ``reaus.exe`` не запускается.

Равновесные входы ``TPs=Ae1``, ``TMs``, доли фаз при Ae1, таблицы
``ΔG(T)`` и ``Aeq(T)`` в exe считает ``createIN`` (0x426f9e) через
термодинамическую библиотеку JMatPro и кладёт в глобалы.  ``reAust`` TDB не
читает.  Здесь они передаются явно в :class:`ReaustenitisationInputs`;
опциональный pycalphad-помощник по TDB JMatPro (волна 27-А) даёт только
равновесную долю FCC/фазы и не заменяет ``createIN``.
"""
from __future__ import annotations

import json
import math
from dataclasses import dataclass, replace
from pathlib import Path
from typing import Iterable, Mapping, Sequence

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "configs" / "jmatpro_reaus"

# Литералы reaus.exe (.rdata); см. configs/jmatpro_reaus/reaus_model.json.
R_GAS = 8.3144                 # 0x4c1878; -8.3144 в exp D(T) — 0x4c1820
D0_CARBON_M2_PER_S = 1.5e-5    # 0x4c17d0
Q_CARBON_J_PER_MOL = 136000.0  # 0x4c17d8
START_TEMPERATURE_K = 298.15   # 0x4c1818
CHT_STEP_K = 1.0               # local_1f4 (FLD1)
COMPLETION_FRACTION = 0.999    # 0x4c1810
FERRITE_STAGE_PEARLITE_MIN_NORMALISED = 0.1  # 0x4c1808; при _bNoCm → 0.0
FERRITE_DRIVEN_MASS_FLOOR = 0.01             # 0x4c17e0
TTA_START_FRACTION = 0.01                    # 0x4c17e0
TTA_END_FRACTION = 0.99                      # 0x4c1828
HOMOG_AUS_FRACTION = 0.95                    # 0x4c17f8
HOMOG_LIMIT_NORMALISED = 3e-7                # 0x4c17e8
HOMOG_LIMIT_QUENCHED = 6e-8                  # 0x4c17f0
HOMOG_PREFACTOR = 0.0003                     # 0x4c1830
HOMOG_EXP_K = 33026.640206867516             # 0x4c1838 (exp(-A/T))
GRAIN_PREFACTOR = 4.948e13                   # 0x4c1840
GRAIN_EXP_K = 63900.0                        # 0x4c1848 (exp(-A/T))
GRAIN_POWER = 0.25                           # 0x4c1850
GRAIN_SCALE = 1000.0                         # 0x4c1858
GRAIN_OFFSET = 6.0                           # 0x4c1860
KELVIN_OFFSET = 273.15                       # 0x4c1868
ISO_TIME_STEP_S = 1                          # local_38 (int, =1)

ATTRIBUTION = (
    "JMatPro 7, Sente Software Ltd. (configs/reaconfig.def, reaus.exe). "
    "The right holder allowed use of the data in ThermoGar with attribution "
    "in the user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, section 3). "
    "Parameter values are copied from reaconfig.json (JMatPro 7); constants "
    "are transcribed from static analysis of reaus.exe (REA 6.9.0 + Ghidra "
    "12.2). The binary was not executed."
)


class ReaustenitisationError(ValueError):
    """Некорректный вход/конфиг модели реаустенитизации."""


# ---------------------------------------------------------------------------
# Параметры reaconfig.def
# ---------------------------------------------------------------------------


@dataclass(frozen=True)
class GrowthParameters:
    """Четыре параметра одной модели: ``p, Nv, k, L0``."""

    p: float
    Nv: float
    k: float
    L0: float

    def __post_init__(self) -> None:
        if self.p <= 0.0:
            raise ReaustenitisationError("p должно быть > 0")
        if self.Nv < 0.0 or self.k < 0.0:
            raise ReaustenitisationError("Nv и k должны быть >= 0")
        if self.L0 <= 0.0:
            raise ReaustenitisationError("L0 должно быть > 0")


def load_reaconfig(path: str | Path | None = None) -> dict:
    """Прочитать ``configs/jmatpro_reaus/reaconfig.json``."""
    file_path = Path(path) if path is not None else DATA_DIR / "reaconfig.json"
    try:
        return json.loads(file_path.read_text(encoding="utf-8"))
    except FileNotFoundError as exc:
        raise ReaustenitisationError("нет файла конфига: %s" % file_path) from exc


def growth_parameters(
    microstructure: str = "N",
    model: str = "PTOA",
    *,
    path: str | Path | None = None,
) -> GrowthParameters:
    """Параметры ``{N,Q}`` × ``{PTOA,FATOA}`` из reaconfig.json."""
    microstructure = str(microstructure).upper()
    model = str(model).upper()
    config = load_reaconfig(path)
    try:
        values = config["sets"][microstructure]["models"][model]
    except KeyError as exc:
        raise ReaustenitisationError(
            "нет набора %s-%s (есть N/Q × PTOA/FATOA)" % (microstructure, model)
        ) from exc
    return GrowthParameters(
        p=float(values["p"]),
        Nv=float(values["Nv"]),
        k=float(values["k"]),
        L0=float(values["L0"]),
    )


def parameter_sets_from_config(path: str | Path | None = None) -> dict[str, dict[str, GrowthParameters]]:
    """Все четыре модели: ``{"N": {"PTOA": ..., "FATOA": ...}, "Q": ...}``."""
    return {
        set_name: {
            model: growth_parameters(set_name, model, path=path)
            for model in ("PTOA", "FATOA")
        }
        for set_name in ("N", "Q")
    }


# ---------------------------------------------------------------------------
# Формулы exe
# ---------------------------------------------------------------------------


def carbon_diffusivity(temperature_K: float) -> float:
    """``D(T)=1.5e-5·exp(-136000/(8.3144·T))``, м²/с (prologue reAust)."""
    temperature = float(temperature_K)
    if not temperature > 0.0:
        raise ReaustenitisationError("T должна быть > 0 K")
    return D0_CARBON_M2_PER_S * math.exp(-Q_CARBON_J_PER_MOL / (R_GAS * temperature))


def d_growth_calc(k: float, diffusivity: float, delta_g: float, temperature_K: float) -> float:
    """``dGrowthCalc(a,b,c,d) = a·b·c/(8.3144·d)`` (VA 0x432516).

    Аргументы в вызовах ``reAust``: ``k`` (reaconfig), ``D(T)``,
    ``ΔG`` (Дж/моль) и ``T`` (K).  Возвращается ровно произведение/деление
    в порядке exe: ``(k * D * dG) / 8.3144 / T``.
    """
    temperature = float(temperature_K)
    if not temperature > 0.0:
        raise ReaustenitisationError("T в dGrowthCalc должна быть > 0 K")
    return (float(k) * float(diffusivity) * float(delta_g)) / R_GAS / temperature


def get_ng(nv: float, growth: float, l0: float, p: float) -> float:
    """``GetNG(Nv,growth,L0,p) = Nv·growth^p·L0^(3-p)`` (VA 0x43248c)."""
    growth = float(growth)
    if growth < 0.0:
        growth = 0.0  # вызывающий код сам обнуляет отрицательную скорость
    return float(nv) * (growth ** float(p)) * (float(l0) ** (3.0 - float(p)))


def get_x(ng: float, x: float, p: float) -> float:
    """``GetX(NG,x,p) = 1 - exp(-NG·x^p)`` (VA 0x4324ce), KJMA/Avrami."""
    ng = float(ng)
    x = float(x)
    if ng == 0.0:
        return 0.0
    if math.isinf(x):
        return 1.0
    exponent = -ng * (x ** float(p))
    if math.isinf(exponent) and exponent < 0.0:
        return 1.0
    return 1.0 - math.exp(exponent)


def effective_time_from_fraction(ng: float, fraction: float, p: float) -> float:
    """Обращение GetX: ``x = (-ln(1-f)/NG)^(1/p)``; при f=1 → +∞."""
    ng = float(ng)
    f = float(fraction)
    if ng <= 0.0 or f <= 0.0:
        return 0.0
    if f >= 1.0:
        return math.inf
    return (-math.log1p(-f) / ng) ** (1.0 / float(p))


def linear_interpolate(xs: Sequence[float], ys: Sequence[float], x: float) -> float:
    """Поведение ``dLinInter`` (VA 0x4071be): кусочно-линейно, с экстраполяцией.

    В exe внутри диапазона берётся соседний отрезок; вне диапазона формула
    первого/последнего отрезка применяется как линейная экстраполяция.
    При пустых массивах возвращается 0.0 (как локальная инициализация exe).
    """
    if len(xs) != len(ys):
        raise ReaustenitisationError("xs и ys разной длины")
    n = len(xs)
    if n == 0:
        return 0.0
    if n == 1:
        return float(ys[0])
    xv = float(x)
    ascending = xs[0] < xs[-1]
    if (xv < xs[0] and ascending) or (xs[0] < xv and not ascending):
        i = 0
    elif (xs[-1] < xv and ascending) or (xv < xs[-1] and not ascending):
        i = n - 2
    else:
        i = 0
        for j in range(n - 1):
            if xs[j] <= xv <= xs[j + 1] or xs[j + 1] <= xv <= xs[j]:
                i = j
                break
    dx = xs[i + 1] - xs[i]
    if dx == 0.0:
        return float(ys[i])
    return ys[i] + ((ys[i + 1] - ys[i]) / dx) * (xv - xs[i])


def homogenisation_increment(temperature_K: float, delta_time_s: float) -> float:
    """Приращение ``sqrt(0.0003·Δt·exp(-33026.640206867516/T))`` (второй проход)."""
    return math.sqrt(
        HOMOG_PREFACTOR * float(delta_time_s)
        * math.exp(-HOMOG_EXP_K / float(temperature_K))
    )


def grain_size_from_exposure(temperature_K: float, exposure_s: float) -> float:
    """Размер зерна exe: ``6 + 1000·(4.948e13·t·exp(-63900/T))^0.25``."""
    if exposure_s < 0.0:
        raise ReaustenitisationError("время роста зерна < 0")
    return GRAIN_OFFSET + GRAIN_SCALE * (
        GRAIN_PREFACTOR * float(exposure_s) * math.exp(-GRAIN_EXP_K / float(temperature_K))
    ) ** GRAIN_POWER


# ---------------------------------------------------------------------------
# Входы и результат
# ---------------------------------------------------------------------------


@dataclass(frozen=True)
class ReaustenitisationInputs:
    """Равновесные входы ``createIN`` + расписание нагрева/выдержки.

    Поля с префиксом ``ae1``/``full_austenite`` — глобалы ``_TPs``/``_TMs``.
    Таблицы должны быть парами (сетка, значения) одинаковой длины.
    ``b_no_cm`` = ``_bNoCm`` (перлита/цементита нет), ``b_no_f`` = ``_bNoF``.
    """

    ae1_K: float
    full_austenite_K: float
    pearlite_fraction: float
    ferrite_fraction: float
    initial_austenite_fraction: float = 0.0
    b_no_cm: bool = False
    b_no_f: bool = False
    driving_force_temperature_K: Sequence[float] = ()
    dG_pearlite_to_austenite_J_per_mol: Sequence[float] = ()
    dG_ferrite_plus_austenite_to_austenite_J_per_mol: Sequence[float] = ()
    equilibrium_austenite_temperature_K: Sequence[float] = ()
    equilibrium_austenite_fraction: Sequence[float] = ()
    heating_rates_K_per_s: Sequence[float] = (1.0,)
    final_temperature_K: float = 1173.15
    isothermal_stop_time_s: int = 0
    calc_type: int = 0          # _nCalType: 1 = TTA-сводка, иначе curves (CHT+ISO)
    microstructure_type: int = 0  # _InitMicroType: 0 = N, 1 = Q

    def __post_init__(self) -> None:
        for field_name in (
            "driving_force_temperature_K",
            "dG_pearlite_to_austenite_J_per_mol",
            "dG_ferrite_plus_austenite_to_austenite_J_per_mol",
            "equilibrium_austenite_temperature_K",
            "equilibrium_austenite_fraction",
            "heating_rates_K_per_s",
        ):
            object.__setattr__(self, field_name, tuple(float(v) for v in getattr(self, field_name)))
        if self.ae1_K <= 0.0 or self.full_austenite_K <= 0.0:
            raise ReaustenitisationError("Ae1/A3 должны быть положительными K")
        if self.ae1_K >= self.full_austenite_K:
            raise ReaustenitisationError("нужно ae1_K < full_austenite_K")
        if self.ae1_K < START_TEMPERATURE_K:
            raise ReaustenitisationError("модель exe не рассчитана для Ae1 ниже 298.15 K")
        if not 0.0 <= self.pearlite_fraction <= 1.0:
            raise ReaustenitisationError("pearlite_fraction вне [0,1]")
        if not 0.0 <= self.ferrite_fraction <= 1.0:
            raise ReaustenitisationError("ferrite_fraction вне [0,1]")
        if not 0.0 <= self.initial_austenite_fraction <= 1.0:
            raise ReaustenitisationError("initial_austenite_fraction вне [0,1]")
        if not self.heating_rates_K_per_s or any(r <= 0.0 for r in self.heating_rates_K_per_s):
            raise ReaustenitisationError("heating_rates_K_per_s должны быть > 0")
        if self.final_temperature_K < self.ae1_K:
            # Для CHT-сетки это допустимо (все шаги в исходной структуре), но
            # тогда расчёт вырожден; предупреждаем исключением, как в createIN
            # («ISOTHERMAL HOLDING TEMPERATURE IS BELOW AUSTENITE REGION»).
            raise ReaustenitisationError("final_temperature_K ниже Ae1 — расчёт вырожден")
        if self.calc_type not in (0, 1):
            raise ReaustenitisationError("calc_type должен быть 0 или 1")
        if self.microstructure_type not in (0, 1):
            raise ReaustenitisationError("microstructure_type должен быть 0 или 1")
        if int(self.isothermal_stop_time_s) < 0:
            raise ReaustenitisationError("isothermal_stop_time_s < 0")
        n_t = len(self.driving_force_temperature_K)
        if n_t < 2:
            raise ReaustenitisationError("нужна таблица ΔG(T) минимум из 2 точек")
        if len(self.dG_pearlite_to_austenite_J_per_mol) != n_t:
            raise ReaustenitisationError("длина dG_PTOA не равна длине сетки T")
        if len(self.dG_ferrite_plus_austenite_to_austenite_J_per_mol) != n_t:
            raise ReaustenitisationError("длина dG_FATOA не равна длине сетки T")
        if len(self.equilibrium_austenite_temperature_K) < 2:
            raise ReaustenitisationError("нужна таблица Aeq(T) минимум из 2 точек")
        if len(self.equilibrium_austenite_fraction) != len(self.equilibrium_austenite_temperature_K):
            raise ReaustenitisationError("длина Aeq(T) не равна сетке T")


@dataclass(frozen=True)
class ReaustenitisationCurve:
    """Траектория превращения: CHT-нагрев или изотермическая выдержка."""

    temperature_K: tuple[float, ...]
    time_s: tuple[float, ...]
    pearlite: tuple[float, ...]
    ferrite: tuple[float, ...]
    austenite: tuple[float, ...]
    homogenised: tuple[bool, ...]
    grain_size: tuple[float, ...]
    heating_rate_K_per_s: float | None = None

    def index_at_temperature(self, temperature_K: float) -> int:
        """Индекс CHT-сетки, ближайший к T (сетка 298.15 + i·1 K)."""
        return min(range(len(self.temperature_K)),
                   key=lambda i: abs(self.temperature_K[i] - float(temperature_K)))

    def austenite_at_temperature(self, temperature_K: float) -> float:
        return self.austenite[self.index_at_temperature(temperature_K)]

    def index_at_time(self, time_s: float) -> int:
        return min(range(len(self.time_s)), key=lambda i: abs(self.time_s[i] - float(time_s)))

    def austenite_at_time(self, time_s: float) -> float:
        return self.austenite[self.index_at_time(time_s)]

    def as_dicts(self) -> list[dict]:
        return [
            {
                "T_K": self.temperature_K[i], "t_s": self.time_s[i],
                "pearlite": self.pearlite[i], "ferrite": self.ferrite[i],
                "austenite": self.austenite[i],
                "homogenised": self.homogenised[i], "grain_size": self.grain_size[i],
            }
            for i in range(len(self.temperature_K))
        ]


@dataclass(frozen=True)
class TTAResult:
    heating_rate_K_per_s: float
    start_temperature_K: float | None
    end_temperature_K: float | None
    homogenisation_temperature_K: float | None


@dataclass(frozen=True)
class ReaustenitisationResult:
    mode: str
    microstructure_type: int
    continuous: tuple[ReaustenitisationCurve, ...]
    isothermal: ReaustenitisationCurve | None = None
    tta: tuple[TTAResult, ...] | None = None
    active_curve: ReaustenitisationCurve | None = None

    def tta_by_rate(self) -> dict[float, TTAResult]:
        return {r.heating_rate_K_per_s: r for r in (self.tta or ())}


@dataclass
class _StageState:
    f_p: float = 0.0
    f_f: float = 0.0
    p_not_started: bool = True
    f_not_started: bool = True
    p_complete: bool = False
    f_complete: bool = False
    tmp_a_last: float = 0.0
    tmp_c_last: float = 0.0


def _parameters_for(inputs: ReaustenitisationInputs) -> tuple[GrowthParameters, GrowthParameters]:
    set_name = "N" if inputs.microstructure_type == 0 else "Q"
    return growth_parameters(set_name, "PTOA"), growth_parameters(set_name, "FATOA")


def _step_intermediate(
    inputs: ReaustenitisationInputs,
    p_params: GrowthParameters,
    f_params: GrowthParameters,
    state: _StageState,
    temperature: float,
    dt: float,
    prev_aus: float,
    prev_pea: float,
    prev_fer: float,
) -> tuple[float, float, float, float, float]:
    """Один шаг в межкритическом интервале (CHT или ISO)."""
    pea_total = inputs.pearlite_fraction
    fer_total = inputs.ferrite_fraction
    ini = inputs.initial_austenite_fraction
    aus = 0.0
    pea = pea_total
    fer = fer_total
    tmp_a = 0.0
    tmp_c = 0.0

    if not state.p_complete:
        dg = linear_interpolate(
            inputs.driving_force_temperature_K,
            inputs.dG_pearlite_to_austenite_J_per_mol, temperature)
        growth = d_growth_calc(p_params.k, carbon_diffusivity(temperature), dg, temperature)
        if growth < 0.0:
            growth = 0.0
        ng = get_ng(p_params.Nv, growth, p_params.L0, p_params.p)
        if state.p_not_started:
            state.f_p = get_x(ng, dt, p_params.p)
        else:
            x = effective_time_from_fraction(ng, state.f_p, p_params.p)
            old = get_x(ng, x, p_params.p)
            new = get_x(ng, x + dt, p_params.p)
            state.f_p = state.f_p + (new - old)
            if state.f_p >= COMPLETION_FRACTION:
                state.f_p = 1.0
                state.p_complete = True
        state.p_not_started = False
        pea = (1.0 - state.f_p) * pea_total
        tmp_a = state.f_p * pea_total
    else:
        pea = 0.0
        tmp_a = pea_total

    ferrite_gate = (0.0 if inputs.b_no_cm
                    else FERRITE_STAGE_PEARLITE_MIN_NORMALISED)
    if state.f_p < ferrite_gate or inputs.b_no_f:
        aus = tmp_a
        # феррит остаётся инициализированным fer_total, как в exe
    elif not state.f_complete:
        dg_f = linear_interpolate(
            inputs.driving_force_temperature_K,
            inputs.dG_ferrite_plus_austenite_to_austenite_J_per_mol, temperature)
        aeq = linear_interpolate(
            inputs.equilibrium_austenite_temperature_K,
            inputs.equilibrium_austenite_fraction, temperature)
        if state.f_not_started:
            aus = prev_aus + ini
            fac = 1.0 - aus
            if aus >= FERRITE_DRIVEN_MASS_FLOOR:
                fac = 1.0 - FERRITE_DRIVEN_MASS_FLOOR
            growth = d_growth_calc(f_params.k, carbon_diffusivity(temperature),
                                   fac * dg_f, temperature)
            if growth < 0.0:
                growth = 0.0
            ng = get_ng(f_params.Nv, growth, f_params.L0, f_params.p)
            state.f_f = get_x(ng, dt, f_params.p)
        else:
            fac = 1.0 - prev_aus
            if prev_aus >= FERRITE_DRIVEN_MASS_FLOOR:
                fac = 1.0 - FERRITE_DRIVEN_MASS_FLOOR
            growth = d_growth_calc(f_params.k, carbon_diffusivity(temperature),
                                   fac * dg_f, temperature)
            if growth < 0.0:
                growth = 0.0
            ng = get_ng(f_params.Nv, growth, f_params.L0, f_params.p)
            x = effective_time_from_fraction(ng, state.f_f, f_params.p)
            old = get_x(ng, x, f_params.p)
            new = get_x(ng, x + dt, f_params.p)
            state.f_f = state.f_f + (new - old)
        state.f_not_started = False
        if state.f_f >= COMPLETION_FRACTION:
            state.f_f = 1.0
        tmp_c = state.f_f * fer_total
        aus = tmp_a + tmp_c + ini
        if aus > aeq:
            aus = aeq
        fer = 1.0 - pea - aus
    else:
        aus = prev_aus
        pea = prev_pea
        fer = prev_fer
    return aus, pea, fer, tmp_a, tmp_c


def _output_measures_cht(
    inputs: ReaustenitisationInputs,
    temperature: tuple[float, ...],
    time_s: tuple[float, ...],
    austenite: tuple[float, ...],
    heating_rate: float,
) -> tuple[tuple[bool, ...], tuple[float, ...]]:
    """Второй проход exe по CHT-кривой: Homogenised и Grain size."""
    hom_acc = 0.0
    hom_flag = False
    grain = 0.0
    t_start = 0.0
    full_seen = False
    limit = (HOMOG_LIMIT_NORMALISED if inputs.microstructure_type == 0
             else HOMOG_LIMIT_QUENCHED)
    flags: list[bool] = []
    grains: list[float] = []
    dt = 1.0 / float(heating_rate)
    for i in range(len(temperature)):
        if austenite[i] > HOMOG_AUS_FRACTION:
            hom_acc += homogenisation_increment(temperature[i], dt)
            if hom_acc > limit:
                hom_flag = True
        if austenite[i] >= COMPLETION_FRACTION:
            if not full_seen:
                grain = grain_size_from_exposure(temperature[i], dt)
                t_start = time_s[i]
                full_seen = True
            else:
                grain = grain_size_from_exposure(temperature[i], time_s[i] - t_start)
        flags.append(hom_flag)
        grains.append(grain)
    return tuple(flags), tuple(grains)


def _integrate_cht(
    inputs: ReaustenitisationInputs,
    p_params: GrowthParameters,
    f_params: GrowthParameters,
    heating_rate: float,
) -> tuple[ReaustenitisationCurve, _StageState, dict]:
    n = int((float(inputs.final_temperature_K) - START_TEMPERATURE_K) / CHT_STEP_K) + 1
    if n < 1:
        raise ReaustenitisationError("CHT-сетка пуста")
    temperatures = [START_TEMPERATURE_K + i * CHT_STEP_K for i in range(n)]
    times = [(t - START_TEMPERATURE_K) / float(heating_rate) for t in temperatures]
    aus_arr: list[float] = [0.0] * n
    pea_arr: list[float] = [0.0] * n
    fer_arr: list[float] = [0.0] * n
    state = _StageState()
    ini = inputs.initial_austenite_fraction
    pea_total = inputs.pearlite_fraction
    fer_total = inputs.ferrite_fraction
    for i in range(n):
        temperature = temperatures[i]
        aus_arr[i] = 0.0
        pea_arr[i] = pea_total
        fer_arr[i] = fer_total
        if temperature <= inputs.ae1_K:
            aus_arr[i] = ini
            pea_arr[i] = pea_total
            fer_arr[i] = fer_total
        elif temperature >= inputs.full_austenite_K:
            aus_arr[i] = 1.0
            pea_arr[i] = 0.0
            fer_arr[i] = 0.0
            state.p_complete = True
            state.f_complete = True
        else:
            if i == 0:
                raise ReaustenitisationError(
                    "межкритический интервал начинается на i=0: exe читал бы _dTimeCHT[-1]")
            dt = times[i] - times[i - 1]
            aus, pea, fer, ta, tc = _step_intermediate(
                inputs, p_params, f_params, state, temperature, dt,
                aus_arr[i - 1], pea_arr[i - 1], fer_arr[i - 1])
            aus_arr[i], pea_arr[i], fer_arr[i] = aus, pea, fer
            state.tmp_a_last, state.tmp_c_last = ta, tc
    hom, grain = _output_measures_cht(
        inputs, tuple(temperatures), tuple(times), tuple(aus_arr), heating_rate)
    curve = ReaustenitisationCurve(
        temperature_K=tuple(temperatures), time_s=tuple(times),
        pearlite=tuple(pea_arr), ferrite=tuple(fer_arr),
        austenite=tuple(aus_arr), homogenised=hom, grain_size=grain,
        heating_rate_K_per_s=float(heating_rate))
    return curve, state, {"hom_acc": hom_acc_from(curve, heating_rate), "hom_flag": hom[-1] if hom else False}


def hom_acc_from(curve: ReaustenitisationCurve, heating_rate: float) -> float:
    """Накопленный hom-интеграл CHT (для продолжения ISO в exe)."""
    acc = 0.0
    dt = 1.0 / float(heating_rate)
    for T, f in zip(curve.temperature_K, curve.austenite):
        if f > HOMOG_AUS_FRACTION:
            acc += homogenisation_increment(T, dt)
    return acc


def _continue_iso(
    inputs: ReaustenitisationInputs,
    p_params: GrowthParameters,
    f_params: GrowthParameters,
    last_curve: ReaustenitisationCurve,
    state: _StageState,
    cht_hom_acc: float,
    cht_hom_flag: bool,
) -> ReaustenitisationCurve:
    """Продолжение изотермической выдержкой после последнего CHT-нагрева."""
    n_steps = int(inputs.isothermal_stop_time_s) // ISO_TIME_STEP_S
    t_iso0 = last_curve.time_s[-1]
    n = len(last_curve.temperature_K)
    temps = [float(inputs.final_temperature_K)] * (n_steps + 1)
    times = [t_iso0 + i * float(ISO_TIME_STEP_S) for i in range(n_steps + 1)]
    aus_arr: list[float] = [0.0] * (n_steps + 1)
    pea_arr: list[float] = [0.0] * (n_steps + 1)
    fer_arr: list[float] = [0.0] * (n_steps + 1)
    # index 0 = последний шаг CHT (exe копирует из _d*FraCHT[last]).
    aus_arr[0] = last_curve.austenite[-1]
    pea_arr[0] = last_curve.pearlite[-1]
    fer_arr[0] = last_curve.ferrite[-1]
    for i in range(1, n_steps + 1):
        temperature = temps[i]
        if inputs.full_austenite_K <= inputs.final_temperature_K:
            aus_arr[i] = 1.0
            pea_arr[i] = 0.0
            fer_arr[i] = 0.0
            state.p_complete = True
            state.f_complete = True
        else:
            dt = times[i] - times[i - 1]
            aus, pea, fer, ta, tc = _step_intermediate(
                inputs, p_params, f_params, state, temperature, dt,
                aus_arr[i - 1], pea_arr[i - 1], fer_arr[i - 1])
            aus_arr[i], pea_arr[i], fer_arr[i] = aus, pea, fer
            state.tmp_a_last, state.tmp_c_last = ta, tc
    return _output_measures_iso(
        inputs, tuple(temps), tuple(times), tuple(aus_arr), tuple(pea_arr), tuple(fer_arr),
        cht_hom_acc, cht_hom_flag, last_curve)


def _output_measures_iso(
    inputs: ReaustenitisationInputs,
    temperatures: tuple[float, ...],
    times: tuple[float, ...],
    aus: tuple[float, ...],
    pea: tuple[float, ...],
    fer: tuple[float, ...],
    cht_hom_acc: float,
    cht_hom_flag: bool,
    cht_curve: ReaustenitisationCurve,
) -> ReaustenitisationCurve:
    """Второй проход exe по ISO-таблице (с переносом состояния из CHT)."""
    limit = (HOMOG_LIMIT_NORMALISED if inputs.microstructure_type == 0
             else HOMOG_LIMIT_QUENCHED)
    hom_flag = bool(cht_hom_flag)
    # exe не сбрасывает local_44/local_50/local_6a4/t_start/full_seen между
    # CHT- и ISO-частями второго прохода (см. reverse_reaus.md).
    hom_acc = float(cht_hom_acc)
    grain = float(cht_curve.grain_size[-1]) if cht_curve.grain_size else 0.0
    t_start = 0.0
    full_seen = False
    # Восстановить t_start/full_seen из CHT-кривой: первый индекс с f≥0.999.
    for i, f in enumerate(cht_curve.austenite):
        if f >= COMPLETION_FRACTION:
            t_start = cht_curve.time_s[i]
            full_seen = True
            break
    hom_flags: list[bool] = [hom_flag]
    grains: list[float] = [grain]
    for i in range(1, len(temperatures)):
        # exe: local_4c = local_44 + sqrt(0.0003*(local_38*i)*exp(-33026.64/T))
        # (не накапливает заново; local_44 остаётся итогом CHT).
        if aus[i] > HOMOG_AUS_FRACTION:
            measure = hom_acc + homogenisation_increment(
                temperatures[i], float(ISO_TIME_STEP_S * i))
            if measure > limit:
                hom_flag = True
        if aus[i] >= COMPLETION_FRACTION:
            if not full_seen:
                # exe сначала считает local_6a4 по (t_i - t_start_CHT), затем
                # всё равно перезаписывает печатаемое local_64 на 6.0 (dt=0).
                t_start = times[i]
                grain = grain_size_from_exposure(temperatures[i], 0.0)
            else:
                grain = grain_size_from_exposure(temperatures[i], times[i] - t_start)
            full_seen = True
        hom_flags.append(hom_flag)
        grains.append(grain)
    return ReaustenitisationCurve(
        temperature_K=temperatures, time_s=times, pearlite=pea, ferrite=fer,
        austenite=aus, homogenised=tuple(hom_flags), grain_size=tuple(grains),
        heating_rate_K_per_s=None)


def tta_from_curve(curve: ReaustenitisationCurve, microstructure_type: int) -> TTAResult:
    """TTA-сводка (start/end/homog) для одной CHT-кривой (как ``_nCalType==1``)."""
    rate = float(curve.heating_rate_K_per_s)
    start = None
    end = None
    homog = None
    hom_acc = 0.0
    dt = 1.0 / rate
    limit = (HOMOG_LIMIT_NORMALISED if microstructure_type == 0 else HOMOG_LIMIT_QUENCHED)
    for i, f in enumerate(curve.austenite):
        T = curve.temperature_K[i]
        if start is None and f > TTA_START_FRACTION:
            start = T
        if end is None and f > TTA_END_FRACTION:
            end = T
        if f > HOMOG_AUS_FRACTION:
            hom_acc += homogenisation_increment(T, dt)
            if homog is None and hom_acc > limit:
                homog = T
    return TTAResult(rate, start, end, homog)


#: прежнее имя (27-З) — оставлено для совместимости
_tta_from_curve = tta_from_curve


def simulate_continuous_heating(
    inputs: ReaustenitisationInputs,
    heating_rate_K_per_s: float,
) -> ReaustenitisationCurve:
    """CHT-кривая для одной скорости нагрева (свежий старт, как в exe)."""
    if heating_rate_K_per_s <= 0.0:
        raise ReaustenitisationError("скорость нагрева должна быть > 0")
    p_params, f_params = _parameters_for(inputs)
    curve, _state, _aux = _integrate_cht(inputs, p_params, f_params, float(heating_rate_K_per_s))
    return curve


def calculate_reaustenitisation(inputs: ReaustenitisationInputs) -> ReaustenitisationResult:
    """Полный расчёт ``reAust``: CHT по всем скоростям, TTA или ISO-продолжение.

    * ``calc_type == 1`` — режим TTA: для каждой скорости возвращается
      ``TTAResult`` (T первой доли >0.01, >0.99 и T гомогенизации >0.95);
      ``isothermal`` не считается.
    * ``calc_type != 1`` — режим кривых: exe печатает CHT последней скорости
      и изотермическую выдержку, начатую из неё.  Все CHT-кривые также
      возвращаются в ``continuous``; ``active_curve`` — последняя из них.
    """
    p_params, f_params = _parameters_for(inputs)
    curves = []
    states = []
    auxes = []
    for rate in inputs.heating_rates_K_per_s:
        curve, state, aux = _integrate_cht(inputs, p_params, f_params, float(rate))
        curves.append(curve)
        states.append(state)
        auxes.append(aux)
    tta: tuple[TTAResult, ...] | None = None
    iso: ReaustenitisationCurve | None = None
    if inputs.calc_type == 1:
        tta = tuple(tta_from_curve(c, inputs.microstructure_type) for c in curves)
        return ReaustenitisationResult(
            mode="tta", microstructure_type=inputs.microstructure_type,
            continuous=tuple(curves), tta=tta, active_curve=curves[-1])
    last_curve = curves[-1]
    last_state = states[-1]
    last_aux = auxes[-1]
    if int(inputs.isothermal_stop_time_s) >= 0:
        iso = _continue_iso(
            inputs, p_params, f_params, last_curve, last_state,
            last_aux["hom_acc"], last_aux["hom_flag"])
    return ReaustenitisationResult(
        mode="curves", microstructure_type=inputs.microstructure_type,
        continuous=tuple(curves), isothermal=iso, active_curve=last_curve)


# ---------------------------------------------------------------------------
# Необязательный адаптер равновесия по TDB JMatPro (pycalphad; тяжёлый)
# ---------------------------------------------------------------------------


def mass_to_mole(composition_wt: Mapping[str, float], database) -> dict[str, float]:
    """Массовые проценты → мольные доли по массе элементов из TDB."""
    moles: dict[str, float] = {}
    for element, value in composition_wt.items():
        if value <= 0:
            continue
        mass = float(database.refstates[element.upper()]["mass"])
        moles[element.upper()] = float(value) / mass
    total = sum(moles.values())
    if total <= 0.0:
        raise ReaustenitisationError("пустой состав")
    return {el: n / total for el, n in sorted(moles.items())}


def equilibrium_phase_fractions_pycalphad(
    composition_wt: Mapping[str, float],
    temperature_K: float,
    *,
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = ("FCC_A1", "BCC_A2", "CEMENTITE"),
    pdens: int = 200,
    database=None,
) -> dict[str, float]:
    """Равновесные мольные доли фаз при T по TDB JMatPro (pycalphad).

    Это НЕ ``createIN``: результат зависит от выбранных фаз, шага и TDB.
    Нужен только как необязательный источник ``Aeq(T)``/границ для автономного
    расчёта; драйв. силы ``_dGPA/_dGFAA`` здесь не вычисляются.
    """
    from pycalphad import Database, equilibrium, variables as v  # lazy
    import numpy as np

    if database is None:
        if tdb_path is None:
            tdb_path = ROOT / "databases" / "jmatpro" / "Fe.tdb"
        database = Database(str(tdb_path))
    comp = {k.upper(): float(val) for k, val in composition_wt.items()
            if val is not None and float(val) > 0.0}
    if "FE" not in comp:
        known = sum(val for key, val in comp.items() if key != "VA")
        if known < 100.0:
            comp["FE"] = 100.0 - known
    comp.pop("VA", None)
    components = sorted(comp) + ["VA"]
    mole = mass_to_mole(comp, database)
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: float(temperature_K)}
    for el, value in mole.items():
        if el != "FE":
            conditions[v.X(el)] = value
    from thermogar_jmatpro_fe_equilibrium import jmatpro_fe_equilibrium_phases
    working_phases, _excluded = jmatpro_fe_equilibrium_phases(
        database, components, candidate_phases=list(phases))
    result = equilibrium(database, components, working_phases, conditions,
                         calc_opts={"pdens": int(pdens)})
    phase_names = np.asarray(result.Phase.squeeze().values).ravel()
    amounts = np.asarray(result.NP.squeeze().values).ravel()
    out: dict[str, float] = {}
    for name, amount in zip(phase_names, amounts):
        key = str(name).strip().upper()
        if not key or key == "NAN":
            continue
        out[key] = out.get(key, 0.0) + float(amount)
    return out


__all__ = [
    "ATTRIBUTION", "DATA_DIR", "R_GAS", "D0_CARBON_M2_PER_S",
    "Q_CARBON_J_PER_MOL", "START_TEMPERATURE_K", "CHT_STEP_K",
    "COMPLETION_FRACTION", "FERRITE_STAGE_PEARLITE_MIN_NORMALISED",
    "FERRITE_DRIVEN_MASS_FLOOR", "TTA_START_FRACTION", "TTA_END_FRACTION",
    "HOMOG_AUS_FRACTION", "HOMOG_LIMIT_NORMALISED", "HOMOG_LIMIT_QUENCHED",
    "HOMOG_PREFACTOR", "HOMOG_EXP_K", "GRAIN_PREFACTOR", "GRAIN_EXP_K",
    "GRAIN_POWER", "GRAIN_SCALE", "GRAIN_OFFSET", "KELVIN_OFFSET",
    "ISO_TIME_STEP_S", "ReaustenitisationError", "GrowthParameters",
    "load_reaconfig", "growth_parameters", "parameter_sets_from_config",
    "carbon_diffusivity", "d_growth_calc", "get_ng", "get_x",
    "effective_time_from_fraction", "linear_interpolate",
    "tta_from_curve",
    "homogenisation_increment", "grain_size_from_exposure",
    "ReaustenitisationInputs", "ReaustenitisationCurve", "TTAResult",
    "ReaustenitisationResult", "simulate_continuous_heating",
    "calculate_reaustenitisation", "mass_to_mole",
    "equilibrium_phase_fractions_pycalphad",
]

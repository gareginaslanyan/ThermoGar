# -*- coding: utf-8 -*-
"""JMatPro 7 steel TTT/CCT (hslattt.exe) — восстановленная модель Киркалди.

Волна 27-Г.  Модуль самостоятельный: для расчёта стальных диаграмм не
требует pycalphad/kawin.  Константы прочитаны из ``configs/jmatpro_ttt``
(транскрипт ``hslattt.exe``) и атрибутированы JMatPro 7 / Sente Software Ltd.

Что реализовано (адреса — из Ghidra 12.2, PE32 x86):

* ``calculateDiffusionF/P/B`` (0x407512/0x40770e/0x407820) — эффективные
  коэффициенты диффузии, эмпирические формулы hslattt.exe (не
  ``diffusion.def``!);
* ``IntegralCalc`` / ``IntegralCalcF`` (0x40739c/0x407456) — численный
  интеграл Киркалди (100000/10000 шагов, прямоугольники);
* ``timeCalc`` (0x407846) — τ= a*b/(c*d*e^f*2^((g-1)/2));
* ``calculateTTT`` (0x402ac4) — феррит/перлит/бейнит по долям x,
  отсечение конкурирующих фаз (nFlagCutOff=1), maxTime;
* ``calculateCCT`` (0x404718) — TTT на сетке 1 K и правило аддитивности
  Шейля для 55 табличных параметров охлаждения; ``calculateErrFunc``,
  ``calculateEta``, ``calculateRate`` (0x4078a8/0x4078f4/0x407982);
* Ms (``calculateMs(std::string)`` 0x40903e), Bs (в ``_main`` 0x401396).

Что НЕ делает модель hslattt.exe: она не вычисляет движущую силу из TDB.
Ферритный/перлитный старт ``TFs``/``TPs``, таблица равновесной доли
феррита ``VeqF(T)`` и ``MF_Ferrite`` — входные данные JMatPro
(``temp/hslattt.in``).  Для автономного расчёта используйте
``thermo_inputs_pycalphad`` (ниже, ленивый импорт pycalphad) или передайте
свои TFs/TPs/VeqF.  ``tttconfig.def``/``ttpconfig.def`` — конфиги
KWN/JMA-осаждения, к стальной модели Киркалди они не относятся; модуль
даёт их загрузчик (``load_precipitation_config``) и JMA-оценку
(``kwn_time_to_fraction``) без подгонки неизвестных коэффициентов.
"""
from __future__ import annotations

import json
import math
import struct
from dataclasses import dataclass, field
from functools import lru_cache
from pathlib import Path
from typing import Any, Iterable, Mapping, Sequence

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "configs" / "jmatpro_ttt"

ATTRIBUTION = (
    "JMatPro 7, Sente Software Ltd. (configs/tttconfig.def, "
    "configs/ttpconfig.def, configs/tcconfig.def, hslattt.exe). The right "
    "holder allowed use of the data in ThermoGar with attribution in the "
    "user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, section 3)."
)

R_GAS = 8.3144
BETA = 0.25
_STEP_MAIN = 100000
_STEP_F = 10000
_HOLE_TTT = -1.0
_HOLE_CCT = 1.0e30

# Элементы, которые hslattt.exe читает из compostring (порядок ветвления _main).
ELEMENT_TOKENS = (
    "B", "C", "CO", "CR", "CU", "MN", "MO", "N", "NI", "SI", "V", "W",
    "AL", "NB", "O", "TA", "TI",
)
MS_ELEMENTS = ("C", "CO", "CR", "MN", "MO", "N", "NI", "SI", "W", "CU", "AL")


class TttModelError(ValueError):
    """Ошибка входных данных/конфигурации TTT/CCT."""


def f32(x: float) -> float:
    """Округлить до float32 (литералы .rdata, загружаемые x87 как dword)."""
    return struct.unpack("<f", struct.pack("<f", float(x)))[0]


def _finite(x: float) -> float:
    if not math.isfinite(x):
        raise TttModelError(f"нечисловое значение: {x!r}")
    return float(x)


def normalize_composition(composition: Mapping[str, float]) -> dict[str, float]:
    """Верхний регистр; массовые проценты; отсутствующие элементы = 0.

    Fe — баланс; hslattt.exe его не читает и в формулах не использует.
    Неизвестные ключи игнорируются (как в _main: неизвестный элемент
    печатает предупреждение, но расчёт продолжается).
    """
    result = {el: 0.0 for el in ELEMENT_TOKENS}
    for key, value in composition.items():
        el = str(key).upper()
        if el == "FE":
            continue
        if el not in result:
            continue
        if value is None:
            continue
        val = _finite(float(value))
        if val < 0.0:
            raise TttModelError(f"отрицательная концентрация {el}={val}")
        result[el] = val
    return result


@lru_cache(maxsize=None)
def _load_bundle(data_dir: str | None = None) -> dict:
    directory = Path(data_dir) if data_dir else DATA_DIR
    with open(directory / "steel_model.json", encoding="utf-8") as handle:
        steel = json.load(handle)
    with open(directory / "tcconfig.json", encoding="utf-8") as handle:
        tcconfig = json.load(handle)
    return {"steel": steel, "tcconfig": tcconfig, "dir": str(directory)}


def load_model_constants(data_dir: str | Path | None = None) -> dict:
    """Вернуть steel_model.json (атрибуция, адреса, константы)."""
    return _load_bundle(str(data_dir) if data_dir else None)["steel"]


def load_tcconfig(data_dir: str | Path | None = None) -> dict:
    """tcconfig.def (n-param-value=1.0, excess-param-value=22.5) дословно.

    В hslattt.exe эти два ключа не используются; см. поле ``usage`` JSON.
    """
    return _load_bundle(str(data_dir) if data_dir else None)["tcconfig"]


def load_precipitation_config(kind: str = "ttpconfig",
                              data_dir: str | Path | None = None) -> dict:
    """tttconfig.json (10 сплавов, 843 записи) или ttpconfig.json (18 записей).

    ``kind``: "ttpconfig" (M(C,N) в аустените, 2 модели) или "tttconfig".
    """
    if kind not in ("ttpconfig", "tttconfig"):
        raise TttModelError("kind должен быть 'ttpconfig' или 'tttconfig'")
    directory = Path(data_dir) if data_dir else DATA_DIR
    with open(directory / f"{kind}.json", encoding="utf-8") as handle:
        return json.load(handle)


def precipitation_model(payload: dict, alloy: str, model: str) -> dict:
    """Вытащить поля одной KWN-модели (n,Nv,theta,k,alpha,L0,DG,IFE).

    ``IFE`` для ttpconfig лежит на уровне фазы (``phase_level[base]['IFE']``)
    и приписывается каждой модели той же фазы.
    """
    try:
        alloys = payload["alloys"]
        block = alloys[alloy]["models"][model]
    except KeyError as exc:
        raise TttModelError(f"нет модели {alloy!r}/{model!r}") from exc
    result = {key: block[key] for key in
              ("n", "Nv", "theta", "k", "alpha", "L0", "DG", "IFE")
              if key in block}
    base = block.get("base_phase")
    if "IFE" not in result and base:
        level = payload["alloys"][alloy].get("phase_level", {}).get(base, {})
        if "IFE" in level:
            result["IFE"] = level["IFE"]["float"]
            result["IFE_phase_level"] = True
    result["name"] = model
    result["base_phase"] = base
    return result


# ---------------------------------------------------------------------------
# Композиционные параметры (все — из hslattt.exe, _main / calculateMs)
# ---------------------------------------------------------------------------


def composition_parameters(composition: Mapping[str, float]) -> dict[str, float]:
    """qf, qp, sum_elements, CrMo, ComF, ComP, ComB, compo_factor."""
    c = normalize_composition(composition)
    C, Cr, Mn, Mo, Ni, Si, V, W = (
        c["C"], c["CR"], c["MN"], c["MO"], c["NI"], c["SI"], c["V"], c["W"])
    qbase = (W * 1.62 + Cr * 0.5 + Mo * 0.5 + Si) * 0.05
    qf = 3.0 - qbase
    qp = 3.0 - qbase
    # V и W входят ДВАЖДЫ: так в инструкциях hslattt (fadd st(0) дублирует).
    sum_elements = (2.0 * V + 2.0 * W + Si * 0.3 + Mo * 1.4 + Mn * 0.75
                    + Cr * 0.6 + C)
    CrMo = Cr * 15.0 * Mo
    ComF = (Cr * 600.0 * Ni * C + Mn * 10.0 + Ni * 6.0 + Cr * W * 150.0
            + C * 150.0 + Cr * Mo * 150.0)
    ni_mo = Ni * 25.0 * Mo
    if ni_mo > 40.0:
        ni_mo = 40.0
    ComP = (2.0 * Mo + 2.0 * W + Mn + CrMo + ni_mo) * 5.42 + 1.79
    # Внимание: НЕ 1e-4 * (-4). Mo остаётся на x87-стеке из ComP; см. steel_model.json.
    ComB = 1.0e-4 * (10.1 * C + 2.34 + 3.8 * Cr + 19.0 * Mo)
    compo_factor = (W * 0.2 + Mo * 0.2 + Mn * 0.25 + Ni * 0.25 + 2.0
                    + Cr * 0.25)
    return {
        "qf": qf, "qp": qp, "sum_elements": sum_elements, "CrMo": CrMo,
        "ComF": ComF, "ComP": ComP, "ComB": ComB,
        "compo_factor": compo_factor,
    }


def _boron_factors(comp: Mapping[str, float]) -> tuple[float, float, float]:
    """(dBoronEffectF, dBoronEffectP, dBoronEffectB) — _main 0x4022..."""
    B = float(comp.get("B", 0.0))
    effect_p = 1.0
    effect_b = 1.0
    if B > 0.0:
        effect_p = 5.0
        effect_b = 10.0
        if B < 0.0005:
            effect_b = (B * 9.0) / 0.0005 + 1.0
            effect_p = (B * 4.0) / 0.0005 + 1.0
    return effect_b, effect_p, effect_b


# ---------------------------------------------------------------------------
# Диффузия (закалённые формулы hslattt.exe, НЕ diffusion.def)
# ---------------------------------------------------------------------------


def diffusion_ferrite(T_K: float, composition: Mapping[str, float]) -> float:
    """D_F(T) — calculateDiffusionF (0x407512)."""
    c = normalize_composition(composition)
    T = _finite(float(T_K))
    if T <= 0.0:
        raise TttModelError("T должна быть > 0 K")
    C, Cr, Mn, Mo, Ni, W = c["C"], c["CR"], c["MN"], c["MO"], c["NI"], c["W"]
    factor_f, _, _ = _boron_factors(c)

    x = (5.0 * Cr * Ni * C) / 2.5
    p = 10.0 ** (1.0 - x ** 5)
    extra = (1.0 - p / 10.0) * 4000.0

    x = Cr * (0.5 + 0.3 * Mo) / 2.5
    p = 10.0 ** (1.0 - x ** 5)
    extra += (1.0 - p / 10.0) * 5000.0

    x = (0.175 * Cr + Mo + W) * 0.5 / 2.5
    p = 10.0 ** (1.0 - x ** 5)
    extra += (1.0 - p / 10.0) * 7500.0

    x = (5.0 * Mn * Mo) / 2.5
    p = 10.0 ** (1.0 - x ** 5)
    extra = (1.0 - p / 10.0) * 7000.0 + extra

    sum_elements = composition_parameters(c)["sum_elements"]
    p2 = 10.0 ** (1.0 - (sum_elements / 2.5) ** 5)
    exponent = ((-23500.0 - extra) - (1.0 - p2 / 10.0) * 7500.0) * 4.1868 \
        / (T * 8.3144)
    try:
        value = math.exp(exponent)
    except OverflowError:
        value = math.inf
    return value / factor_f


def diffusion_pearlite(T_K: float, composition: Mapping[str, float]) -> float:
    """D_P(T) — calculateDiffusionP (0x40770e), формула последовательного сопротивления."""
    c = normalize_composition(composition)
    T = _finite(float(T_K))
    if T <= 0.0:
        raise TttModelError("T должна быть > 0 K")
    C, Cr, Mn, Mo, Ni, W = c["C"], c["CR"], c["MN"], c["MO"], c["NI"], c["W"]
    _, factor_p, _ = _boron_factors(c)
    cr_eff = min(Cr, 1.0)
    ni_eff = min((Ni * 0.5) ** 3, 4.0)
    crnic = ni_eff * 0.01 * cr_eff * C
    solute = (Mo + Mo + Cr + W) * 0.015 + crnic
    term_hi = math.exp(154911.6 / (8.3144 * T)) * solute
    term_lo = math.exp(115137.0 / (8.3144 * T))
    return (1.0 / (term_hi + term_lo)) / factor_p


def diffusion_bainite(T_K: float, composition: Mapping[str, float]) -> float:
    """D_B(T) — calculateDiffusionB (0x407820)."""
    c = normalize_composition(composition)
    T = _finite(float(T_K))
    if T <= 0.0:
        raise TttModelError("T должна быть > 0 K")
    _, _, factor_b = _boron_factors(c)
    return math.exp(-115137.0 / (T * 8.3144)) / factor_b


# ---------------------------------------------------------------------------
# Bs, Ms
# ---------------------------------------------------------------------------


def bainite_start_K(composition: Mapping[str, float]) -> float:
    """TBs из _main (0x401396), K, с отсечением снизу нулём."""
    c = normalize_composition(composition)
    C, Cr, Mn, Mo, Ni, Si, W = (
        c["C"], c["CR"], c["MN"], c["MO"], c["NI"], c["SI"], c["W"])
    crnimo = Cr * 22.0 * Ni * Mo
    if crnimo > 40.0:
        crnimo = 40.0
    tbs = (693.0 - C * 150.0 - Mn * 35.0 - Si * 75.0 + Si * Si * 18.0
           - Ni * 15.0 - Cr * 22.0 * Ni * C - crnimo
           - Mo * 9.0 - W * 15.0 - Cr * 18.6 + 273.15)
    return max(0.0, tbs)


def martensite_start_C(composition: Mapping[str, float]) -> float:
    """Ms (°C) — calculateMs(std::string) 0x40903e (до +273.15)."""
    c = normalize_composition(composition)
    C, Co, Cr, Cu, Mn, Mo, N, Ni, Si, W = (
        c["C"], c["CO"], c["CR"], c["CU"], c["MN"], c["MO"], c["N"],
        c["NI"], c["SI"], c["W"])
    A = 1.5 * N * N + 0.6 * N + C
    B = 0.5 * W + Mo + Cr + Si
    g = 10.0 ** ((0.5 * Co + Ni + B) / -15.0)
    P = 5.0 * A + B * 1.25 * (1.0 - g) ** 3 + 0.5 * Co + Ni
    ms = (540.0 - 24.8 * P + 1.095 * P * P - 0.032 * P ** 3
          - 18.0 * B + 1.42 * B * B - 267.0 * A
          - 42.0 * Mn + 2.25 * Mn - 0.1 * Mn ** 3 + 22.0 * Co
          - 7.5 * Mo + 0.0 * c["AL"] - 10.0 * Cu)
    return ms


def martensite_start_K(composition: Mapping[str, float]) -> float:
    """TMs = max(0, Ms_C + 273.15), K."""
    return max(0.0, martensite_start_C(composition) + 273.15)


# ---------------------------------------------------------------------------
# Интегралы Киркалди, timeCalc, интерполяция
# ---------------------------------------------------------------------------


def _kernel(x: float, q: float) -> float:
    if not (0.0 < x < 1.0):
        if x == 1.0:
            return math.inf
        raise TttModelError(f"точка интеграла вне (0,1): {x!r}")
    return math.exp(q * x * x) / (x ** (2.0 * (1.0 - x) / 3.0)
                                 * (1.0 - x) ** (2.0 * x / 3.0))


def integral_calc(p: float, q: float) -> float:
    """IntegralCalc(p,q) — 0x40739c: ∫_0^p exp(q x²)/[x^(2(1-x)/3)(1-x)^(2x/3)] dx.

    Прямоугольники с правой точкой, 100000 шагов (как в бинаре).
    """
    p = float(p)
    q = float(q)
    if p < 0.0:
        raise TttModelError("IntegralCalc: p<0")
    if p == 0.0:
        return 0.0
    step = p / _STEP_MAIN
    total = 0.0
    for i in range(1, _STEP_MAIN + 1):
        x = i * step
        total += step * _kernel(x, q)
    return total


def integral_calc_F(start: float, width: float, q: float) -> float:
    """IntegralCalcF(start,width,q) — 0x407456, 10000 шагов по [start,start+width]."""
    start = float(start)
    width = float(width)
    q = float(q)
    if width == 0.0:
        return 0.0
    step = width / _STEP_F
    total = 0.0
    for i in range(1, _STEP_F + 1):
        x = start + i * step
        total += step * _kernel(x, q)
    return total


def time_calc(a: float, b: float, c: float, d: float, e: float, f: float,
              g: float) -> float:
    """timeCalc(a,b,c,d,e,f,g) — 0x407846.

    a*b / (c*d*e**f * 2**((g-1.0)*0.5)).  Аргументы из calculateTTT/CCT:
    (I, Com, beta, D, undercooling, q, Grain).
    """
    return a * b / (c * d * (e ** f) * (2.0 ** ((g - 1.0) * 0.5)))


def dlin_inter(x_values: Sequence[float], y_values: Sequence[float],
               x: float) -> float:
    """Линейная интерполяция/экстраполяция dLinInter (0x40df9e)."""
    xs = [float(v) for v in x_values]
    ys = [float(v) for v in y_values]
    if len(xs) != len(ys) or len(xs) == 0:
        raise TttModelError("dLinInter: длины/пустота")
    if len(xs) == 1:
        return ys[0]
    x = float(x)
    increasing = xs[0] < xs[-1]
    if (x < xs[0] and increasing) or (x > xs[0] and not increasing):
        return ys[0] + (ys[1] - ys[0]) / (xs[1] - xs[0]) * (x - xs[0])
    if (x > xs[-1] and increasing) or (x < xs[-1] and not increasing):
        return (ys[-1] + (ys[-1] - ys[-2]) / (xs[-1] - xs[-2])
                * (x - xs[-1]))
    for i in range(len(xs) - 1):
        a, b = xs[i], xs[i + 1]
        if (a <= x <= b) or (b <= x <= a):
            return ys[i] + (ys[i + 1] - ys[i]) / (b - a) * (x - a)
    return ys[-1]


def _round_half_away(x: float) -> int:
    """C-ROUND: округление половины от нуля."""
    if x >= 0.0:
        return int(math.floor(x + 0.5))
    return -int(math.floor(-x + 0.5))


# ---------------------------------------------------------------------------
# TTT
# ---------------------------------------------------------------------------


@dataclass
class TttResult:
    """Массивы TTT: ``times[phase][ifrac][itemp]`` в секундах; -1 — HOLE."""

    temperatures_K: list[float]
    fractions: tuple[float, ...]
    times: dict[str, list[list[float]]]
    bainite_start_K: float
    martensite_start_K: float
    ferrite_start_K: float
    pearlite_start_K: float
    diagnostics: dict[str, Any] = field(default_factory=dict)

    def start_time(self, phase: str, temperature_K: float,
                   fraction_index: int = 0) -> float | None:
        """Время для ближайшей точки сетки (или None для HOLE)."""
        phase_key = {"ferrite": "ferrite", "pearlite": "pearlite",
                     "bainite": "bainite"}[phase.lower()]
        temps = self.temperatures_K
        if not temps:
            return None
        idx = min(range(len(temps)), key=lambda i: abs(temps[i] - temperature_K))
        value = self.times[phase_key][fraction_index][idx]
        return None if value < 0.0 else value

    def nose(self, phase: str, fraction_index: int = 0
             ) -> tuple[float, float] | None:
        """(T_K, минимальное время) среди не-HOLE точек."""
        arr = self.times[phase.lower()][fraction_index]
        best = None
        for T, tau in zip(self.temperatures_K, arr):
            if tau >= 0.0 and (best is None or tau < best[1]):
                best = (T, tau)
        return best


def ttt_temperature_grid(start_temp_K: float, stop_temp_K: float,
                         martensite_start_K: float
                         ) -> list[float]:
    """Сетка calculateTTT: 10 K, от round(max(stop,TMs)) вверх до < startTemp."""
    low = max(float(stop_temp_K), float(martensite_start_K))
    n = int(_round_half_away((float(start_temp_K) - low))) // 10
    if n <= 0:
        return []
    base_c = _round_half_away(low - 273.15)
    return [float(base_c + i * 10) + 273.15 for i in range(n)]


def _prepare_composition_inputs(composition: Mapping[str, float]):
    c = normalize_composition(composition)
    params = composition_parameters(c)
    return c, params


def _phase_time_arrays(
    comp: Mapping[str, float],
    params: Mapping[str, float],
    temperatures_K: Sequence[float],
    fractions: Sequence[float],
    grain: float,
    TFs: float,
    TPs: float,
    TBs: float,
    veq_T: Sequence[float] | None,
    veq_F: Sequence[float] | None,
    *,
    sentinel: float,
    n_flag_cutoff: int,
    cct_mode: bool = False,
    ferrite_only_first_fraction: bool = False,
    tms: float | None = None,
) -> dict[str, list[list[float]]]:
    """Общая часть calculateTTT/первого цикла calculateCCT."""
    nT = len(temperatures_K)
    nf = len(fractions)
    F = [[sentinel] * nT for _ in range(nf)]
    P = [[sentinel] * nT for _ in range(nf)]
    B = [[sentinel] * nT for _ in range(nf)]
    x = [float(v) for v in fractions]
    qf, qp = params["qf"], params["qp"]
    compo_factor = params["compo_factor"]
    ComF, ComP, ComB = params["ComF"], params["ComP"], params["ComB"]
    # Интегралы перлита и бейнита не зависят от T.
    I_P = [integral_calc(xi, 0.0) for xi in x]
    I_B = [integral_calc(xi, compo_factor) for xi in x]
    for i, xi in enumerate(x):
        for j, T in enumerate(temperatures_K):
            T = float(T)
            DF = diffusion_ferrite(T, comp)
            DP = diffusion_pearlite(T, comp)
            DB = diffusion_bainite(T, comp)
            # --- феррит ---
            do_ferrite = not (ferrite_only_first_fraction and i != 0)
            if do_ferrite:
                if cct_mode:
                    validF = (TFs > 0.0 and T >= 0.0 and T < TFs - 1.0
                              and (tms is None or T >= tms))
                else:
                    validF = TFs > 0.0 and T < TFs
                if validF:
                    if n_flag_cutoff == 1:
                        # VeqF(T) линейно интерполируется из таблицы JMatPro; <0 ->0.
                        if not veq_T or not veq_F:
                            raise TttModelError(
                                "для nFlagCutOff=1 нужна таблица VeqF(T)")
                        veq = dlin_inter(veq_T, veq_F, T)
                        if veq < 0.0:
                            veq = 0.0
                        if veq != 0.0 and veq >= xi:
                            IF = integral_calc_F(_MF_FERRITE, xi / veq, 0.0)
                            F[i][j] = time_calc(
                                IF, ComF, BETA, DF, TFs - T, qf, grain)
                    else:
                        IF = integral_calc_F(_MF_FERRITE, xi, 0.0)
                        F[i][j] = time_calc(
                            IF, ComF, BETA, DF, TFs - T, qf, grain)
            # --- перлит ---
            if TPs > 0.0 and (T < TPs - 1.0 if cct_mode else T < TPs):
                P[i][j] = time_calc(
                    I_P[i], ComP, BETA, DP, TPs - T, qp, grain)
            # --- бейнит ---
            if TBs > 0.0 and (T < TBs - 1.0 if cct_mode else T < TBs):
                B[i][j] = time_calc(
                    I_B[i], ComB, BETA, DB, TBs - T, 2.0, grain)
    return {"ferrite": F, "pearlite": P, "bainite": B}


# MF_Ferrite — глобальная double из temp/hslattt.in (0x452350).
# Реализация хранит её как параметр модуля; по умолчанию 0.0 (JMatPro
# обычно передаёт долю феррита в точке начала; для nFlagCutOff=0
# IntegralCalcF(...,x,0) от MF_Ferrite также зависит!).  См. ниже:
_MF_FERRITE = 0.0


def calculate_ttt(
    composition: Mapping[str, float],
    *,
    TFs: float | None = None,
    TPs: float | None = None,
    start_temp_K: float = 1073.15,
    stop_temp_K: float | None = None,
    grain: float = 8.0,
    fractions: Sequence[float] = (0.001, 0.999),
    veq_T: Sequence[float] | None = None,
    veq_F: Sequence[float] | None = None,
    MF_Ferrite: float = 0.0,
    max_time: float = 1.0e30,
    n_flag_cutoff: int = 1,
    display_ferrite: bool = True,
    display_pearlite: bool = True,
    display_bainite: bool = True,
    TMs: float | None = None,
    TBs: float | None = None,
    apply_cutoff: bool = True,
) -> TttResult:
    """Полный TTT расчёт hslattt.exe (calculateTTT) для стального сплава.

    ``TFs``/``TPs`` — равновесные старты феррита/перлита (K) из JMatPro
    (или pycalphad-адаптера).  ``veq_T``/``veq_F`` — таблица равновесной
    доли феррита (доли, не %) при nFlagCutOff=1.  ``fractions`` — доли
    превращённой аустенитной фазы (0..1); по умолчанию 0.001/0.999
    (режим JMatPro «0.1-99.9»).
    """
    global _MF_FERRITE
    c, params = _prepare_composition_inputs(composition)
    if TFs is None or TPs is None:
        raise TttModelError(
            "TFs и TPs обязательны (из JMatPro или thermo_inputs_pycalphad)")
    TFs = float(TFs)
    TPs = float(TPs)
    if TMs is None:
        TMs = martensite_start_K(c)
    if TBs is None:
        TBs = bainite_start_K(c)
    if stop_temp_K is None:
        stop_temp_K = TMs
    temps = ttt_temperature_grid(start_temp_K, stop_temp_K, TMs)
    fractions = tuple(float(v) for v in fractions)
    if not fractions or any(not (0.0 < v < 1.0) for v in fractions):
        raise TttModelError("fractions должны быть в (0,1)")
    # Как в бинаре: MF_Ferrite — общая double, её читает _phase_time_arrays.
    _MF_FERRITE = float(MF_Ferrite)
    times = _phase_time_arrays(
        c, params, temps, fractions, float(grain), TFs, TPs, TBs,
        veq_T, veq_F, sentinel=_HOLE_TTT, n_flag_cutoff=int(n_flag_cutoff),
        cct_mode=False,
    )
    diagnostics: dict[str, Any] = {
        "TFs": TFs, "TPs": TPs, "TBs": TBs, "TMs": TMs,
        "grain": float(grain), "beta": BETA,
        "n_flag_cutoff": int(n_flag_cutoff), "max_time": float(max_time),
        "MF_Ferrite": float(MF_Ferrite),
    }
    # ---------------------------------------------------------------- cutoff
    if apply_cutoff:
        F, P, B = times["ferrite"], times["pearlite"], times["bainite"]
        nf, nT = len(fractions), len(temps)
        if int(n_flag_cutoff) == 1:
            for j, T in enumerate(temps):
                if not display_bainite or not (TPs > 0.0) or T > TBs:
                    continue
                for i in range(nf):
                    if B[i][j] < F[i][j]:
                        F[i][j] = _HOLE_TTT
                    if B[i][j] < P[i][j]:
                        P[i][j] = _HOLE_TTT
                if nf > 1:
                    # Так в бинаре: B[frac=0] сравнивается с P[frac=1].
                    if B[0][j] > P[1][j] and P[1][j] > 0.0:
                        B[0][j] = _HOLE_TTT
        for j in range(nT):
            for i in range(nf):
                for phase in (F, P, B):
                    if phase[i][j] > float(max_time):
                        phase[i][j] = _HOLE_TTT
    return TttResult(
        temperatures_K=list(temps), fractions=fractions, times=times,
        bainite_start_K=TBs, martensite_start_K=TMs, ferrite_start_K=TFs,
        pearlite_start_K=TPs, diagnostics=diagnostics)


# ---------------------------------------------------------------------------
# CCT: независимая рекуррентная проверка формулы, затем additivity
# ---------------------------------------------------------------------------


def err_func_973(T_K: float) -> float:
    """calculateErrFunc(973.15, T) — 0x4078a8 (эталонная точка 973.15 K)."""
    x = (973.15 - 297.0) / (float(T_K) - 297.0)
    return 0.4406 * x ** 3.725 + 0.886 * x


def eta_cooling(cooling_param: float, T_K: float) -> float:
    """calculateEta(cooling_param, T) — 0x4078f4."""
    x = float(cooling_param)
    if x >= 0.572:
        a = (x * 18.9 + 23.23) / 1000.0
    else:
        a = (x * 55.31 + 3.226) / 1000.0
    if x >= 0.826:
        b = (x * 14.99 + 23.23) / 1000.0
    else:
        b = (x * 39.87 + 3.226) / 1000.0
    return ((float(T_K) - 1116.0) * (a - b)) / 83.3 + b


def cooling_rate_K_per_s(T_K: float, eta: float, err: float,
                         cooling_param: float) -> float:
    """calculateRate(T,eta,err,cooling_param) — 0x407982; результат K/s."""
    return (math.exp(-err * err) * (err ** 3)
            * ((float(T_K) - 297.0) * 2.257 * float(eta))
            / (float(cooling_param) ** 2))


@dataclass
class CctPhaseCrossing:
    temperature_K: float
    time_s: float
    additivity: float


@dataclass
class CctCurve:
    cooling_param: float
    cooling_rate_K_per_s: float
    # phase -> fraction index -> crossing | None
    crossings: dict[str, list[CctPhaseCrossing | None]]


@dataclass
class CctResult:
    start_temp_K: float
    temperatures_K: list[float]
    fractions: tuple[float, ...]
    curves: list[CctCurve]
    bainite_start_K: float
    martensite_start_K: float
    errors: dict[str, Any] = field(default_factory=dict)


def calculate_cct(
    composition: Mapping[str, float],
    *,
    TFs: float,
    TPs: float,
    start_temp_K: float,
    stop_temp_K: float | None = None,
    grain: float = 8.0,
    fractions: Sequence[float] = (0.001, 0.999),
    veq_T: Sequence[float] | None = None,
    veq_F: Sequence[float] | None = None,
    MF_Ferrite: float = 0.0,
    max_time: float = 1.0e30,
    TMs: float | None = None,
    TBs: float | None = None,
    cooling_table: Sequence[float] | None = None,
) -> CctResult:
    """CCT по восстановленному calculateCCT (0x404718): 55 кривых аддитивности.

    Сетка T_j = start_temp_K - 1 - j (1 K).  Для феррита бинарь считает
    только первую долю x[0]; перлит/бейнит — по всем долям.
    """
    global _MF_FERRITE
    c, params = _prepare_composition_inputs(composition)
    TFs = float(TFs); TPs = float(TPs)
    if TMs is None:
        TMs = martensite_start_K(c)
    if TBs is None:
        TBs = bainite_start_K(c)
    if stop_temp_K is None:
        stop_temp_K = TMs
    low = max(float(stop_temp_K), TMs)
    nT = int(_round_half_away(float(start_temp_K) - low))
    temperatures = [float(start_temp_K) - 1.0 - j for j in range(max(0, nT))]
    fractions = tuple(float(v) for v in fractions)
    if cooling_table is None:
        cooling_table = load_model_constants()["cct"]["cooling_rate_table"]
    cooling_table = [float(v) for v in cooling_table]
    _MF_FERRITE = float(MF_Ferrite)
    if nT <= 0:
        return CctResult(float(start_temp_K), [], fractions, [], TBs, TMs)
    times = _phase_time_arrays(
        c, params, temperatures, fractions, float(grain), TFs, TPs, TBs,
        veq_T, veq_F, sentinel=_HOLE_CCT, n_flag_cutoff=1,
        cct_mode=True, ferrite_only_first_fraction=True,
        tms=TMs,
    )
    F, P, B = times["ferrite"], times["pearlite"], times["bainite"]
    err = err_func_973(float(start_temp_K))
    curves: list[CctCurve] = []
    nf = len(fractions)
    start = float(start_temp_K)
    for cooling_param in cooling_table:
        eta = eta_cooling(cooling_param, start)
        rate = cooling_rate_K_per_s(start, eta, err, cooling_param)
        crossings: dict[str, list[CctPhaseCrossing | None]] = {
            "ferrite": [None] * nf, "pearlite": [None] * nf,
            "bainite": [None] * nf,
        }
        if rate <= 0.0 or not math.isfinite(rate):
            curves.append(CctCurve(cooling_param, rate, crossings))
            continue
        for i in range(nf):
            # --- феррит: только i==0 ---
            if i == 0:
                acc = 0.0
                for j, T in enumerate(temperatures):
                    tau = F[0][j]
                    if tau >= _HOLE_CCT or tau <= 0.0:
                        continue
                    acc += 1.0 / (rate * tau)
                    if acc >= 1.0:
                        T_at = (acc - 1.0) / (1.0 / (rate * tau)) + T
                        time = (start - T_at) / rate
                        crossings["ferrite"][0] = CctPhaseCrossing(
                            T_at, time, acc)
                        break
            for phase_name, arr in (("pearlite", P), ("bainite", B)):
                acc = 0.0
                for j, T in enumerate(temperatures):
                    tau = arr[i][j]
                    if tau >= _HOLE_CCT or tau <= 0.0:
                        continue
                    acc += 1.0 / (rate * tau)
                    if acc >= 1.0:
                        T_at = (acc - 1.0) / (1.0 / (rate * tau)) + T
                        time = (start - T_at) / rate
                        crossings[phase_name][i] = CctPhaseCrossing(
                            T_at, time, acc)
                        break
                # Для феррита/бейнита/перлита maxTime в бинаре считает
                # счётчики, но сами Crossing остаются; здесь храним time
                # как есть, а maxTime-фильтр применяем только к печати.
        curves.append(CctCurve(cooling_param, rate, crossings))
    return CctResult(
        start_temp_K=start, temperatures_K=temperatures, fractions=fractions,
        curves=curves, bainite_start_K=TBs, martensite_start_K=TMs,
        errors={
            "err_973_start": err, "TFs": TFs, "TPs": TPs, "TBs": TBs,
            "TMs": TMs, "grain": float(grain),
        })


# ---------------------------------------------------------------------------
# JMA/KWN оценка для TTP M(C,N) (только по опубликованному уравнению)
# ---------------------------------------------------------------------------


def kwn_time_to_fraction(x: float, n0: float, growth_rate_m_per_s: float,
                         avrami_n: float = 3.0, shape_factor: float = math.pi / 3.0
                         ) -> float:
    """Время достижения доли x для site-saturation JMA (Ni-superalloys-2008 eq.6).

    X = 1 - exp(-(π/3) f N0 (Gr t)^n).  Для сферического роста n=3.
    Это опубликованное уравнение; ``Nv`` из ttpconfig — кандидат на N0
    (m^-3), ``n`` конфига = 2.25 не равно 3, поэтому его нельзя подставлять
    сюда без дополнительного правила (см. отчёт, «неизвестно»).
    ``growth_rate_m_per_s`` должен быть вычислен из термодинамики/диффузии;
    функция НЕ извлекает его из k,alpha,L0,theta,IFE — это не восстановлено.
    """
    if not (0.0 < x < 1.0):
        raise TttModelError("x должно быть в (0,1)")
    if n0 <= 0.0 or growth_rate_m_per_s <= 0.0 or avrami_n <= 0.0:
        raise TttModelError("N0, Gr, n должны быть >0")
    return ((-math.log(1.0 - x))
            / (shape_factor * n0 * growth_rate_m_per_s ** avrami_n)
            ) ** (1.0 / avrami_n)


# ---------------------------------------------------------------------------
# Термодинамический адаптер на pycalphad (ленивый импорт; не обязателен)
# ---------------------------------------------------------------------------


def mass_to_mole(composition_wt: Mapping[str, float], database) -> dict[str, float]:
    """Массовые % → мольные доли; база pycalphad Database (refstates)."""
    moles = {}
    for el, value in composition_wt.items():
        if value <= 0:
            continue
        mass = float(database.refstates[el.upper()]["mass"])
        moles[el.upper()] = float(value) / mass
    total = sum(moles.values())
    return {el: n / total for el, n in sorted(moles.items())}


def ferrite_fraction_pycalphad(
    composition_wt: Mapping[str, float],
    temperature_K: float,
    *,
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = ("FCC_A1", "BCC_A2"),
    pdens: int = 200,
    database=None,
) -> float:
    """Равновесная мольная доля BCC_A2 при T по JMatPro TDB (pycalphad).

    Выбор фаз по умолчанию — только FCC_A1+BCC_A2 (движущая сила γ→α без
    карбидов); можно передать расширенный набор.  Тяжёлая функция: базу
    лучше переиспользовать (аргумент ``database``).
    """
    from pycalphad import equilibrium, variables as v  # lazy
    import numpy as np
    if database is None:
        from pycalphad import Database
        if tdb_path is None:
            tdb_path = ROOT / "databases" / "jmatpro" / "Fe.tdb"
        database = Database(str(tdb_path))
    comp = {k.upper(): float(val) for k, val in composition_wt.items()
            if val and float(val) > 0}
    if "FE" not in comp:
        known = sum(val for k, val in comp.items())
        if known < 100.0:
            comp["FE"] = 100.0 - known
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
    fractions = np.asarray(result.NP.squeeze().values).ravel()
    bcc = sum(float(np_) for ph, np_ in zip(phase_names, fractions)
              if str(ph).upper() in ("BCC_A2", "BCC_A2#1"))
    return float(bcc)


def thermo_inputs_pycalphad(
    composition_wt: Mapping[str, float],
    *,
    tdb_path: str | Path | None = None,
    phases: Sequence[str] = ("FCC_A1", "BCC_A2", "CEMENTITE"),
    start_temp_K: float = 1173.15,
    stop_temp_K: float = 873.15,
    step_K: float = 25.0,
    thresholds: tuple[float, float] = (0.01, 0.01),
    pdens: int = 200,
    database=None,
) -> dict:
    """Адаптер JMatPro-входов TTT из pycalphad (эвристика, НЕ бинарь JMatPro).

    Сканирует T сверху вниз, считает долю BCC:
      * ``TFs`` — верхняя T, где доля BCC превышает ``thresholds[0]`` (1%);
      * ``TPs`` — нижняя T, где доля FCC ещё превышает ``thresholds[1]``
        (оценка Ae1; для высоколегированных сталей может быть неверна);
      * ``VeqF(T)`` — таблица долей BCC (0..1) на той же сетке.
    Возвращает словарь, который можно передать в ``calculate_ttt``.
    """
    from pycalphad import Database, equilibrium, variables as v
    import numpy as np
    if database is None:
        if tdb_path is None:
            tdb_path = ROOT / "databases" / "jmatpro" / "Fe.tdb"
        database = Database(str(tdb_path))
    comp = {k.upper(): float(val) for k, val in composition_wt.items()
            if val and float(val) > 0}
    if "FE" not in comp:
        comp["FE"] = 100.0 - sum(comp.values())
    components = sorted(comp) + ["VA"]
    mole = mass_to_mole(comp, database)
    from thermogar_jmatpro_fe_equilibrium import jmatpro_fe_equilibrium_phases
    working_phases, excluded_phases = jmatpro_fe_equilibrium_phases(
        database, components, candidate_phases=list(phases))
    temps = []
    rows = []
    T = float(start_temp_K)
    while T >= float(stop_temp_K) - 1e-9:
        conditions = {v.N: 1.0, v.P: 101325.0, v.T: T}
        for el, value in mole.items():
            if el != "FE":
                conditions[v.X(el)] = value
        result = equilibrium(database, components, working_phases, conditions,
                             calc_opts={"pdens": int(pdens)})
        ph = np.asarray(result.Phase.squeeze().values).ravel()
        frac = np.asarray(result.NP.squeeze().values).ravel()
        bcc = sum(float(x) for a, x in zip(ph, frac)
                  if str(a).upper() == "BCC_A2")
        fcc = sum(float(x) for a, x in zip(ph, frac)
                  if str(a).upper() == "FCC_A1")
        temps.append(T)
        rows.append({"T_K": T, "bcc_fraction": float(bcc),
                     "fcc_fraction": float(fcc)})
        T -= float(step_K)
    # Сетка в бинаре должна идти по возрастанию T (dLinInter поддерживает
    # любой порядок, но для единообразия сортируем).
    pairs = sorted(zip(temps, [r["bcc_fraction"] for r in rows]))
    veq_T = [p[0] for p in pairs]
    veq_F = [p[1] for p in pairs]
    hi_thr, lo_thr = thresholds
    tfs = None
    for row in rows:  # сверху вниз
        if row["bcc_fraction"] > hi_thr:
            tfs = row["T_K"]
            break
    # TPs — нижняя граница области FCC (Ae1-подобная).  Если FCC не
    # исчезает в просканированном интервале (например, взяты только
    # FCC_A1+BCC_A2 без карбидов), возвращаем 0.0 = «перлита нет».
    present = [row["T_K"] for row in rows if row["fcc_fraction"] > lo_thr]
    lowest = min(row["T_K"] for row in rows) if rows else 0.0
    below = [row for row in rows
             if row["T_K"] < (min(present) if present else lowest)
             and row["fcc_fraction"] <= lo_thr]
    tps = min(present) if present and below else 0.0
    # В бинаре TPs — температура начала перлита; при отсутствии перлита
    # JMatPro мог передать 0.  Здесь адаптер возвращает верхнюю границу
    # существования FCC (Ae1-подобную).
    if tfs is None:
        tfs = float(start_temp_K)
    if tps is None:
        tps = 0.0
    return {
        "TFs": float(tfs), "TPs": float(tps),
        "veq_T": veq_T, "veq_F": veq_F,
        "temperatures_K": temps, "rows": rows,
        "tdb": str(tdb_path) if tdb_path is not None else "databases/jmatpro/Fe.tdb",
        "phases": list(working_phases), "excluded_phases": list(excluded_phases),
        "pdens": int(pdens),
        "thresholds": {"ferrite_start_bcc": hi_thr, "fcc_present": lo_thr},
    }


__all__ = [
    "ATTRIBUTION", "DATA_DIR", "R_GAS", "BETA", "ELEMENT_TOKENS",
    "MS_ELEMENTS", "TttModelError", "TttResult", "CctResult", "CctCurve",
    "CctPhaseCrossing", "f32", "normalize_composition",
    "load_model_constants", "load_tcconfig", "load_precipitation_config",
    "precipitation_model", "composition_parameters", "diffusion_ferrite",
    "diffusion_pearlite", "diffusion_bainite", "bainite_start_K",
    "martensite_start_C", "martensite_start_K", "integral_calc",
    "integral_calc_F", "time_calc", "dlin_inter", "ttt_temperature_grid",
    "calculate_ttt", "err_func_973", "eta_cooling",
    "cooling_rate_K_per_s", "calculate_cct", "kwn_time_to_fraction",
    "mass_to_mole", "ferrite_fraction_pycalphad", "thermo_inputs_pycalphad",
]

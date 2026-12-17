# -*- coding: utf-8 -*-
"""JMatPro 7: малоцикловая усталость по Coffin–Manson (волна 27-Е).

Волна 27-Е.  Источник — ``Strain_life_relationship.pdf`` (Z. Guo, N. Saunders,
P. Miodownik, J.-P. Schille, "Modelling the strain-life relationship of
commercial alloys", CREEP8/PVP2007-26074, 2007) и справка JMatPro
``docs/html/fatiguebox.html`` / ``fatigueplot.html``.

Что даёт документ (и что НЕ даёт код)
=====================================

* Формула Coffin–Manson (ур. 2):

      Δε/2 = (σf'/E)·(2N)^b + εf'·(2N)^c

  плюс циклическое уравнение Ramberg–Osgood (ур. 1):
  Δε/2 = Δσ/(2E) + (Δσ/(2K'))^(1/n').

* JMatPro подставляет в ур. 2 **монотонные** свойства, посчитанные при
  температуре и эквивалентной скорости деформации: ``σf' = σu`` (предел
  прочности), ``εf' = εf`` (пластичность разрушения), ``E`` — модуль Юнга.
  Показатели ``b`` и ``c`` в этой работе — **константы-фиты** для сплава,
  не зависящие от T и скорости деформации.  Для сплавов из статьи:

      Hastelloy X       b = -0.07,  c = -0.75
      Haynes 230        b = -0.07,  c = -0.90
      Stainless 304     b = -0.087, c = -0.45

  Таблицы 1–3 статьи (σf', E, εf', b, c по температурам/скоростям) лежат в
  ``configs/jmatpro_fatigue/fatigue.json`` дословно.

* Справка JMatPro (``fatigueplot.html``) прямо говорит: вкладка Plot
  «taking into account the remaining b and c parameters which remain
  user-defined. The values of these parameters can be set in the bottom
  toolbar».  То есть **b и c в JMatPro задаёт пользователь**, а не
  подбирает программа.  ``fatiguebox.html``: сначала считается High
  Temperature Strength, затем вводятся амплитуда деформации, частота и T.

* Численного кода Coffin–Manson среди нативных модулей JMatPro нет:
  строки "fatigue" есть только в ``JMatPro.exe`` (15 281 152 байта;
  Excelsior JET-нативный образ без Java class-файлов; в нём строки
  классов ``FatiguePlot``/``FatigueTweaker``/``fatigueCalc``).  Этот
  бинарь в волне 27-Е не декомпилировался, поэтому модель ниже —
  **только формула и таблицы из PDF + справка**, без [Н]-кода.

* В статье также сказано, что «эквивалентная скорость деформации»
  вычисляется как ``2∆ε/ν`` (OCR; ν — частота, Гц).  Размерно должно быть
  ``2·Δε·ν``; в статье, судя по использованным 0.02 с⁻¹ при Δε=0.01 и
  частоте 1 Гц, взято именно произведение.  Эта величина в модуль не
  входит: это вход для σu/εf из high-temperature strength (27-Г/27-Д), а
  не часть Coffin–Manson.

Здесь реализованы сама формула, обращение (N по амплитуде), разложение на
упругую/пластическую часть и разбор таблиц-пресетов PDF.  Никаких
подогнанных чисел, кроме приведённых в PDF, нет.
"""
from __future__ import annotations

from dataclasses import dataclass
from functools import lru_cache
import json
import math
import os
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR_ENV = "THERMOGAR_JMATPRO_FATIGUE_DIR"

SCHEMA_FATIGUE = "thermogar-jmatpro-fatigue-1"
SCHEMA_MANIFEST = "thermogar-jmatpro-fatigue-manifest-1"


class FatigueModelError(ValueError):
    """Ошибка входных данных/параметров Coffin–Manson."""


@dataclass(frozen=True)
class CoffinMansonParameters:
    """Параметры ур. 2: σf' (МПа), E (ГПа), εf' (−), b (−), c (−)."""

    sigma_f_prime_mpa: float
    youngs_modulus_gpa: float
    epsilon_f_prime: float
    b: float
    c: float

    def __post_init__(self) -> None:
        for name in ("sigma_f_prime_mpa", "youngs_modulus_gpa", "b", "c"):
            value = float(getattr(self, name))
            if not math.isfinite(value):
                raise FatigueModelError(f"{name}: не конечное число")
        for name in ("sigma_f_prime_mpa", "youngs_modulus_gpa", "epsilon_f_prime"):
            if float(getattr(self, name)) <= 0.0:
                raise FatigueModelError(f"{name} должно быть > 0")
        if float(self.epsilon_f_prime) < 0.0:
            raise FatigueModelError("epsilon_f_prime не может быть < 0")


@dataclass(frozen=True)
class CoffinMansonDecomposition:
    reversals: float
    elastic_amplitude: float
    plastic_amplitude: float
    total_amplitude: float
    total_range: float


def fatigue_data_dir(data_dir: str | Path | None = None) -> Path:
    if data_dir is not None:
        return Path(data_dir)
    env = os.environ.get(DATA_DIR_ENV)
    if env:
        return Path(env)
    return ROOT / "configs" / "jmatpro_fatigue"


@lru_cache(maxsize=4)
def _read_json(path: str) -> dict[str, Any]:
    with open(path, "r", encoding="utf-8") as handle:
        document = json.load(handle)
    if not isinstance(document, dict):
        raise FatigueModelError(f"{path}: ожидался JSON-объект")
    return document


def load_config(data_dir: str | Path | None = None) -> dict[str, Any]:
    config = _read_json(str(fatigue_data_dir(data_dir) / "fatigue.json"))
    if config.get("schema") != SCHEMA_FATIGUE:
        raise FatigueModelError("fatigue.json: неожиданная схема")
    return config


def _check_reversals(reversals: float) -> float:
    value = float(reversals)
    if not math.isfinite(value) or value <= 0.0:
        raise FatigueModelError("2N (число обращений) должно быть > 0")
    return value


def strain_amplitude(
    parameters: CoffinMansonParameters,
    reversals: float,
) -> float:
    """Δε/2 в долях единицы: σf'/E·(2N)^b + εf'·(2N)^c."""
    rev = _check_reversals(reversals)
    elastic = parameters.sigma_f_prime_mpa / (parameters.youngs_modulus_gpa * 1000.0)
    return (elastic * rev ** parameters.b
            + parameters.epsilon_f_prime * rev ** parameters.c)


def strain_range(parameters: CoffinMansonParameters, reversals: float) -> float:
    """Δε = 2·(Δε/2)."""
    return 2.0 * strain_amplitude(parameters, reversals)


def strain_life(
    parameters: CoffinMansonParameters,
    reversals: float,
) -> CoffinMansonDecomposition:
    """Полное Δε/2, его упругая и пластическая части при данном 2N."""
    rev = _check_reversals(reversals)
    elastic = (parameters.sigma_f_prime_mpa
               / (parameters.youngs_modulus_gpa * 1000.0) * rev ** parameters.b)
    plastic = parameters.epsilon_f_prime * rev ** parameters.c
    return CoffinMansonDecomposition(rev, elastic, plastic, elastic + plastic,
                                     2.0 * (elastic + plastic))


def reversals_to_failure(
    parameters: CoffinMansonParameters,
    amplitude: float,
    *,
    tolerance: float = 1e-12,
) -> float:
    """Обращение ур. 2: 2N по амплитуде Δε/2 (доли единицы).

    При b<0, c<0 правая часть монотонно убывает с 2N.  Бисекция в
    логарифме 2N ∈ [2, 1e30]; если амплитуда не меньше значения при 2N=2
    или не больше нуля — FatigueModelError (жизнь вне диапазона).
    """
    a = float(amplitude)
    if not math.isfinite(a) or a <= 0.0:
        raise FatigueModelError("амплитуда должна быть конечной и > 0")
    if parameters.b >= 0.0 or parameters.c >= 0.0:
        # Для b или c >= 0 правая часть не убывает монотонно; корень всё
        # ещё можно искать, но гарантии единственности нет.
        raise FatigueModelError("b и c должны быть < 0 (иначе 2N не определено однозначно)")
    top = strain_amplitude(parameters, 2.0)
    if a >= top:
        raise FatigueModelError(
            f"амплитуда {a} >= Δε/2(2N=2)={top}: жизнь меньше одного цикла")
    lo, hi = 2.0, 1.0e30
    f_hi = strain_amplitude(parameters, hi) - a
    if f_hi > 0.0:
        raise FatigueModelError("амплитуда слишком мала: корень вне [2, 1e30]")
    log_lo, log_hi = math.log(lo), math.log(hi)
    for _ in range(200):
        mid = 0.5 * (log_lo + log_hi)
        f_mid = strain_amplitude(parameters, math.exp(mid)) - a
        if abs(f_mid) <= tolerance * max(1.0, a):
            return math.exp(mid)
        if f_mid > 0.0:
            log_lo = mid
        else:
            log_hi = mid
        if log_hi - log_lo < 1e-15:
            break
    return math.exp(0.5 * (log_lo + log_hi))


def cycles_to_failure(
    parameters: CoffinMansonParameters,
    amplitude: float,
) -> float:
    """N (в циклах) по амплитуде Δε/2."""
    return reversals_to_failure(parameters, amplitude) / 2.0


def life_from_strain_range(
    parameters: CoffinMansonParameters,
    total_strain_range: float,
) -> float:
    """N по полному размаху Δε (доли единицы)."""
    return cycles_to_failure(parameters, float(total_strain_range) / 2.0)


def from_tensile(
    ultimate_tensile_mpa: float,
    fracture_ductility: float,
    youngs_modulus_gpa: float,
    b: float,
    c: float,
) -> CoffinMansonParameters:
    """σf'=σu, εf'=εf — подход статьи; b, c — константы-фиты пользователя."""
    return CoffinMansonParameters(ultimate_tensile_mpa, youngs_modulus_gpa,
                                  fracture_ductility, b, c)


def preset(
    alloy: str,
    temperature_c: float,
    *,
    row: int = 0,
    data_dir: str | Path | None = None,
) -> CoffinMansonParameters:
    """Параметры из таблиц PDF (``presets`` в fatigue.json).

    ``alloy``: ``"Hastelloy X"``, ``"Haynes 230"``, ``"Stainless Steel 304"``.
    Для первых двух ``row`` игнорируется (одна строка на температуру);
    для 304 при одной T есть строки разных частот/скоростей — ``row``
    0-based в порядке таблицы 3.
    """
    config = load_config(data_dir)
    presets = config.get("presets", {})
    if alloy not in presets:
        raise FatigueModelError(f"нет пресета {alloy!r}; есть {sorted(presets)}")
    entries = presets[alloy]["rows"]
    matches = [item for item in entries
               if abs(float(item["temperature_c"]) - float(temperature_c)) < 1e-6]
    if not matches:
        raise FatigueModelError(f"{alloy}: нет строки при T={temperature_c} °C")
    if row >= len(matches):
        raise FatigueModelError(f"{alloy} {temperature_c}°C: row={row} вне {len(matches)} строк")
    item = matches[row]
    return CoffinMansonParameters(
        float(item["sigma_f_prime_mpa"]), float(item["youngs_modulus_gpa"]),
        float(item["epsilon_f_prime"]), float(item["b"]), float(item["c"]))

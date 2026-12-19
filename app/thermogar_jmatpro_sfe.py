# -*- coding: utf-8 -*-
"""JMatPro 7: энергия дефектов упаковки (SFE) и антифазных границ (APB).

Волна 27-Е.  Данные — JMatPro 7, Sente Software Ltd.; правообладатель
разрешил использование с атрибуцией в руководстве пользователя (см.
``attribution`` в JSON и ``tasks/WAVE27_E_REPORT.md``).  Модуль не импортирует
pycalphad на уровне импорта: термодинамический помощник подгружает его лениво.

Что здесь реализовано и на чём основано
========================================

1. **APB[111] для упорядоченной L1₂-фазы — ``dCalcAPBE`` из ``heist.exe``**
   (VA 0x4250fe, манглированное ``__Z9dCalcAPBESt6vectorISsSaISsEES_IdSaIdEEdd``).
   Это НАБЛЮДЕНИЕ кода, а не вывод из статьи.  Функция получает вектор имён
   элементов, вектор долей и два double.  Код:

       x   = сумма долей элементов, НЕ входящих в {NI, CO, FE}   (регистр не важен)
       s   = 1 - x
       E1  = p3 / 1.075
       E2  = p4 - E1
       A   = (((s*E2)/x + E1*3.0) / (s*x*(-199.5456)))
       W1  = A*0.75
       W2  = (s*E2 - x*E1) / (s*x*99.7728*x)
       W3  = A*0.125
       APB = (((W3*4.0 + (W1 - W2*3.0))*0.013806) / 0.2244672) / 1000.0

   Если ``s == 0`` или ``s == 1``, exe печатает "Total solute cannot be zero
   or one!" и выходит с кодом 1 — здесь это ``SfeModelError``.

   Сверка с ``CALPHAD-Ni-super.pdf`` (Saunders, Fahrmann, Small, Superalloys
   2000, стр. 5, ур. 1–4; читано по отрендеренной странице, OCR текстового
   слоя ур. не передаёт):

       (1) W1 = W_AB - (W_AA - W_BB)/2
       (2) APB[hkl] = W1 * a^-2 * h / sqrt(h^2+k^2+l^2)
       (3) APB[111] = a^-2 * (1/3)^(-1/2) * [W1 - 3W2 + 4W3 - ...]
       (4) APB[001] = a^-2 * [-W2 + 4W3 - ...]

   Структура ``dCalcAPBE`` — та же линейная комбинация
   ``W1 - 3W2 + 4W3`` (ур. 3); W3/W1 в коде жёстко равно 1/6
   (0.125/0.75).  Итоговый множитель кода ``0.013806/0.2244672/1000`` не
   разлагается в ``a^-2 (1/3)^(-1/2)`` из статьи: в статье нет ни
   численного перехода J/mol -> J/m^2, ни значения a.  Поэтому ур. 1–4
   реализованы отдельными функциями (``apb_l12_*``) в единицах
   энергия/нм^2, переведённых в Дж/м^2 через N_A, и НЕ смешиваются с
   коэффициентом exe.

   Смысл двух double в коде не подписан (в ``runHighTemp`` они читаются из
   ``temp/strength.in``).  По статье это «energy of formation of the γ phase
   and the subsequent ordering energy to γ′».  Здесь параметры названы
   ``energy_gamma_j_mol`` и ``energy_gamma_prime_j_mol`` — это ИНТЕРПРЕТАЦИЯ
   [В]; в примере 1000 K они равны энергиям образования FCC и L1₂ из
   TDB JMatPro (pycalphad), см. ``results/wave27_e/``.  Независимой сверки
   с GUI JMatPro нет.

2. **SFE из разности энергий Гиббса FCC и HCP.**  В документации JMatPro
   есть только качественное утверждение: «γSFE at the creep temperature is
   calculated from the Gibbs energy difference between fcc and hcp
   structures» (Creep.pdf, стр. 3; то же в Ni-overview.pdf).  Численного
   уравнения в доступных PDF НЕТ; в CALPHAD-Ni-super.pdf есть только
   APB-уравнения (ур. 1–4, стр. 5), SFE там лишь упоминается во введении.

   Классическая термодинамическая форма (Olson–Cohen, Metall. Trans. A 7
   (1976) 1897, DOI 10.1007/BF02659822; Miodownik, CALPHAD 2 (1978) 207,
   DOI 10.1016/0364-5916(78)90010-X; Allain et al., Mater. Sci. Eng. A
   387–389 (2004) 158, DOI 10.1016/j.msea.2004.01.059):

       γ_ISF = 2·ρ·ΔG^(γ→ε) + 2·σ^(γ/ε)

   где ρ = 4/(√3·a²·N_A) = 1/A_111 — мольная поверхностная плотность
   атомов (111) [моль/м²]; ΔG^(γ→ε) = G_HCP − G_FCC на моль атомов;
   σ^(γ/ε) — энергия границы γ/ε (литература 5–15 мДж/м², чаще 8).
   Множитель 2 — у внутреннего дефекта упаковки две границы.

   Здесь реализована эта форма:

       a_μ = (4*Vm/NA)^(1/3)                       — параметр решётки по Vm
       A_111 = sqrt(3)*a_μ^2*NA/4                  — площадь (111) на моль атомов
       γ_SFE = coefficient * (G_HCP - G_FCC) / A_111 + 2 * sigma_interface

   ``coefficient`` по умолчанию 2.0; ``sigma_interface_j_m2`` по умолчанию
   0.0 (значение σ из источника передаётся явно, по умолчанию не
   подставляется — правило «Источники»).

   Проверка против эксперимента (волна 28-З): при ``coefficient=2.0``
   чистый Ag 300 K даёт 17.9 мДж/м² против 16.3±1.7 (Cockayne, Jenkins,
   Ray, Phil. Mag. 24 (1971) 1383, DOI 10.1080/14786437108217419); чистый
   Cu 300 K — 38.8 против 41±9 (там же).  Чистый Ni даёт 220 мДж/м²
   против 120–130 (Carter & Holmes, Phil. Mag. 35 (1977) 1161, DOI
   10.1080/14786437708232942) — завышение из-за ненадёжной решёточной
   стабильности HCP в Ni.tdb (известная проблема CALPHAD), а не из-за
   коэффициента.  Модель остаётся [В]: сверки с JMatPro FaultBox нет.

3. **Только для чистого элемента** есть ленивый помощник
   ``pure_element_sfe_from_tdb``: он берёт GM FCC_A1 и HCP_A3 из TDB
   (pycalphad ``calculate`` в одной точке состава) и Vm FCC_A1 из 27-Б.
   Для многокомпонентного сплава нужно само равновесие/состав, его этот
   модуль не считает.

Все функции валидируют вход и не «подправляют» числа.
"""
from __future__ import annotations

from functools import lru_cache
import json
import math
import os
from pathlib import Path
from typing import Any, Mapping, Sequence

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR_ENV = "THERMOGAR_JMATPRO_SFE_DIR"

SCHEMA_APB = "thermogar-jmatpro-sfe-apb-1"
SCHEMA_SFE = "thermogar-jmatpro-sfe-model-1"
SCHEMA_MANIFEST = "thermogar-jmatpro-sfe-manifest-1"

AVOGADRO = 6.02214076e23
NICKEL_GROUP = frozenset({"NI", "CO", "FE"})


class SfeModelError(ValueError):
    """Ошибка входных данных модели SFE/APB."""


def sfe_data_dir(data_dir: str | Path | None = None) -> Path:
    if data_dir is not None:
        return Path(data_dir)
    env = os.environ.get(DATA_DIR_ENV)
    if env:
        return Path(env)
    return ROOT / "configs" / "jmatpro_sfe"


@lru_cache(maxsize=8)
def _read_json(path: str) -> dict[str, Any]:
    with open(path, "r", encoding="utf-8") as handle:
        document = json.load(handle)
    if not isinstance(document, dict):
        raise SfeModelError(f"{path}: ожидался JSON-объект")
    return document


def _load(directory: str | Path | None, name: str) -> dict[str, Any]:
    return _read_json(str(sfe_data_dir(directory) / name))


def load_apb_config(data_dir: str | Path | None = None) -> dict[str, Any]:
    """JSON с константами ``dCalcAPBE`` (``apb.json``)."""
    config = _load(data_dir, "apb.json")
    if config.get("schema") != SCHEMA_APB:
        raise SfeModelError("apb.json: неожиданная схема")
    return config


def load_sfe_config(data_dir: str | Path | None = None) -> dict[str, Any]:
    """JSON с описанием [В]-реконструкции SFE (``sfe.json``)."""
    config = _load(data_dir, "sfe.json")
    if config.get("schema") != SCHEMA_SFE:
        raise SfeModelError("sfe.json: неожиданная схема")
    return config


def _finite(value: float, name: str) -> float:
    try:
        number = float(value)
    except (TypeError, ValueError) as exc:
        raise SfeModelError(f"{name}: не число: {value!r}") from exc
    if not math.isfinite(number):
        raise SfeModelError(f"{name}: не конечное число: {value!r}")
    return number


# ---------------------------------------------------------------------------
# APB (dCalcAPBE, heist.exe)
# ---------------------------------------------------------------------------
def apb_solute_fraction(elements: Sequence[str], fractions: Sequence[float]) -> float:
    """x = сумма долей элементов вне группы NI/CO/FE (как в ``dCalcAPBE``)."""
    if len(elements) != len(fractions):
        raise SfeModelError("elements и fractions разной длины")
    total = 0.0
    for raw_name, raw_fraction in zip(elements, fractions):
        if not isinstance(raw_name, str) or not raw_name.strip():
            raise SfeModelError(f"пустое имя элемента: {raw_name!r}")
        fraction = _finite(raw_fraction, f"fraction[{raw_name}]")
        if fraction < 0.0:
            raise SfeModelError(f"отрицательная доля {raw_name}: {fraction}")
        if raw_name.strip().upper() not in NICKEL_GROUP:
            total += fraction
    s = 1.0 - total
    if s == 0.0 or s == 1.0:
        raise SfeModelError("Total solute cannot be zero or one! (s == 0 или s == 1)")
    if not (0.0 < total < 1.0):
        raise SfeModelError(f"сумма долей вне NI/CO/FE должна быть в (0, 1): {total}")
    return total


def apb_weights(
    elements: Sequence[str],
    fractions: Sequence[float],
    energy_gamma_j_mol: float,
    energy_gamma_prime_j_mol: float,
    *,
    data_dir: str | Path | None = None,
) -> tuple[float, float, float]:
    """W1, W2, W3 из двух энергий — литеральная алгебра ``dCalcAPBE``.

    ``x`` — сумма долей всех элементов вне {NI, CO, FE}.  Обе энергии —
    те же два double, что exe читает из ``temp/strength.in``; их смысл в
    коде не подписан (см. docstring модуля).  Возвращаются W в тех же
    единицах, что и энергии (в примере — Дж/моль).
    """
    constants = load_apb_config(data_dir)["constants"]
    x = apb_solute_fraction(elements, fractions)
    e_a = _finite(energy_gamma_j_mol, "energy_gamma_j_mol")
    e_b = _finite(energy_gamma_prime_j_mol, "energy_gamma_prime_j_mol")
    s = 1.0 - x
    e1 = e_a / float(constants["p3_divisor"])
    e2 = e_b - e1
    base = (((s * e2) / x + e1 * float(constants["term3"]))
            / (s * x * float(constants["w1_denominator"])))
    w1 = base * float(constants["w1_factor"])
    w2 = ((s * e2 - e1 * x)
          / (s * x * float(constants["w2_denominator"]) * x))
    w3 = base * float(constants["w3_factor"])
    return w1, w2, w3


def apb_energy_111(
    elements: Sequence[str],
    fractions: Sequence[float],
    energy_gamma_j_mol: float,
    energy_gamma_prime_j_mol: float,
    *,
    data_dir: str | Path | None = None,
) -> float:
    """APB[111] в Дж/м² ровно как ``dCalcAPBE`` (heist.exe, VA 0x4250fe).

    Возвращаемое число — та же величина, что возвращает exe (его
    вызывающий код пишет её как ``#I APB energy_``).  Единицы: статья
    говорит об энергии на площадь; множитель кода даёт Дж/м² при
    энергиях в Дж/моль (проверено размерно в отчёте).
    """
    constants = load_apb_config(data_dir)["constants"]
    w1, w2, w3 = apb_weights(elements, fractions, energy_gamma_j_mol,
                             energy_gamma_prime_j_mol, data_dir=data_dir)
    bracket = w3 * float(constants["w3_energy_factor"]) + (
        w1 - w2 * float(constants["w2_energy_factor"]))
    return (((bracket * float(constants["numerator"])) / float(constants["geometry"]))
            / float(constants["scale"]))


def apb_l12_111_j_m2(w1: float, w2: float, w3: float, lattice_parameter_nm: float) -> float:
    """Ур. (3) статьи: APB[111] = a^-2 (1/3)^(-1/2) [W1 - 3W2 + 4W3].

    W — в Дж/моль, a — в нм; результат в Дж/м² (через N_A).  Члены выше W3
    отброшены (в статье многоточие).
    """
    a = _finite(lattice_parameter_nm, "lattice_parameter_nm")
    if a <= 0.0:
        raise SfeModelError("lattice_parameter_nm должен быть > 0")
    bracket = _finite(w1, "w1") - 3.0 * _finite(w2, "w2") + 4.0 * _finite(w3, "w3")
    prefactor = math.sqrt(3.0) / (a * a)          # нм^-2
    return prefactor * bracket * 1.0e18 / AVOGADRO


def apb_l12_001_j_m2(w2: float, w3: float, lattice_parameter_nm: float) -> float:
    """Ур. (4): APB[001] = a^-2 [-W2 + 4W3 - ...], W в Дж/моль, a в нм."""
    a = _finite(lattice_parameter_nm, "lattice_parameter_nm")
    if a <= 0.0:
        raise SfeModelError("lattice_parameter_nm должен быть > 0")
    bracket = -_finite(w2, "w2") + 4.0 * _finite(w3, "w3")
    return bracket / (a * a) * 1.0e18 / AVOGADRO


def apb_first_neighbour_j_m2(w1: float, lattice_parameter_nm: float,
                             h: int, k: int, l: int) -> float:
    """Ур. (2): APB[hkl] = W1 a^-2 h / sqrt(h^2+k^2+l^2) (только 1-е соседи)."""
    a = _finite(lattice_parameter_nm, "lattice_parameter_nm")
    if a <= 0.0:
        raise SfeModelError("lattice_parameter_nm должен быть > 0")
    if h == k == l == 0:
        raise SfeModelError("индексы (h,k,l) не могут быть все нулевыми")
    return (_finite(w1, "w1") / (a * a) * h / math.sqrt(h * h + k * k + l * l)
            * 1.0e18 / AVOGADRO)


# ---------------------------------------------------------------------------
# SFE из ΔG(fcc - hcp)
# ---------------------------------------------------------------------------
def fcc_lattice_parameter_m(molar_volume_m3_mol: float) -> float:
    """a = (4 Vm / N_A)^(1/3) для FCC (4 атома на элементарную ячейку)."""
    vm = _finite(molar_volume_m3_mol, "molar_volume_m3_mol")
    if vm <= 0.0:
        raise SfeModelError("molar_volume_m3_mol должен быть > 0")
    return (4.0 * vm / AVOGADRO) ** (1.0 / 3.0)


def molar_area_111_m2_per_mol(molar_volume_m3_mol: float) -> float:
    """Площадь плоскости (111) FCC на моль атомов: sqrt(3)*a^2*N_A/4."""
    a = fcc_lattice_parameter_m(molar_volume_m3_mol)
    return math.sqrt(3.0) * a * a * AVOGADRO / 4.0


def sfe_from_gibbs(
    g_fcc_j_mol: float,
    g_hcp_j_mol: float,
    molar_volume_m3_mol: float,
    *,
    coefficient: float = 2.0,
    sigma_interface_j_m2: float = 0.0,
) -> float:
    """γ_SFE = coefficient·(G_HCP − G_FCC)/A₁₁₁ + 2·σ_interface, Дж/м².

    ``g_fcc_j_mol`` и ``g_hcp_j_mol`` — энергии Гиббса ТОГО ЖЕ состава и T
    на моль атомов (pycalphad GM).  ``molar_volume`` — Vm FCC-фазы, м³/моль
    (27-Б).  ``coefficient`` по умолчанию 2.0 — множитель 2 классической
    формы γ=2ρΔG+2σ (две границы дефекта; Olson–Cohen 1976, Miodownik 1978,
    Allain 2004).  ``sigma_interface_j_m2`` — энергия ОДНОЙ границы γ/ε,
    Дж/м² (литература 5–15 мДж/м², чаще 8); её вклад ``2·σ`` добавляется
    отдельно, по умолчанию σ=0 (значение без источника не подставляется).
    """
    area = molar_area_111_m2_per_mol(molar_volume_m3_mol)
    delta = _finite(g_hcp_j_mol, "g_hcp_j_mol") - _finite(g_fcc_j_mol, "g_fcc_j_mol")
    coeff = _finite(coefficient, "coefficient")
    sigma = _finite(sigma_interface_j_m2, "sigma_interface_j_m2")
    return coeff * delta / area + 2.0 * sigma


@lru_cache(maxsize=4)
def _load_tdb(path: str) -> Any:
    from pycalphad import Database  # лениво: модуль импортируется без pycalphad
    return Database(path)


def _pure_gm(tdb_path: str | Path, element: str, phase: str, temperature_k: float) -> float:
    import numpy as np
    from pycalphad import calculate

    el = element.strip().upper()
    db = _load_tdb(str(Path(tdb_path).resolve()))
    result = calculate(db, [el, "VA"], phase, T=float(temperature_k),
                       P=101325.0, N=1.0, pdens=1, output="GM")
    values = np.asarray(result.GM.values, dtype=float).ravel()
    finite = values[np.isfinite(values)]
    if finite.size == 0:
        raise SfeModelError(f"pycalphad: нет конечных GM для {el}/{phase}")
    if finite.size > 1 and float(finite.max() - finite.min()) > 1e-6 * max(1.0, abs(float(finite[0]))):
        raise SfeModelError(
            f"pycalphad: для чистого {el}/{phase} получено {finite.size} разных GM")
    return float(finite.mean())


def pure_gibbs_fcc_hcp(tdb_path: str | Path, element: str,
                       temperature_k: float) -> tuple[float, float]:
    """G_FCC_A1 и G_HCP_A3 чистого элемента (Дж/моль) из TDB через pycalphad.

    Ленивый импорт pycalphad.  Для чистого элемента ``calculate`` с
    компонентами [element, VA] даёт одну точку.  Модель HCP в TDB JMatPro
    может быть экстраполяцией; для Ni при 1000 K это −40 363.53 против
    FCC −44 814.73 Дж/моль.
    """
    t = _finite(temperature_k, "temperature_k")
    if t <= 0.0:
        raise SfeModelError("temperature_k должен быть > 0")
    return (_pure_gm(tdb_path, element, "FCC_A1", t),
            _pure_gm(tdb_path, element, "HCP_A3", t))


def pure_element_sfe_from_tdb(
    tdb_path: str | Path,
    element: str,
    temperature_k: float,
    *,
    coefficient: float = 2.0,
    sigma_interface_j_m2: float = 0.0,
    data_dir: str | Path | None = None,
) -> float:
    """γ_SFE чистого элемента: GM(FCC), GM(HCP) из TDB + Vm FCC из 27-Б.

    Это демонстрационный помощник для чистого элемента; для сплава нужны
    активности/равновесные составы, которых здесь нет.  ``coefficient``
    по умолчанию 2.0 (см. :func:`sfe_from_gibbs`).
    """
    el = element.strip().upper()
    t = _finite(temperature_k, "temperature_k")
    g_fcc, g_hcp = pure_gibbs_fcc_hcp(tdb_path, el, t)
    if str(ROOT / "app") not in os.sys.path:
        os.sys.path.insert(0, str(ROOT / "app"))
    from thermogar_jmatpro_properties import phase_property

    value = phase_property("molar_volume", "FCC_A1", ({el: 1.0}, {"VA": 1.0}), t)
    if value.value is None:
        raise SfeModelError(f"27-Б: нет молярного объёма FCC_A1({el}) при {t} K")
    return sfe_from_gibbs(g_fcc, g_hcp, float(value.value),
                          coefficient=coefficient,
                          sigma_interface_j_m2=sigma_interface_j_m2)

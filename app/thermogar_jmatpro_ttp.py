# -*- coding: utf-8 -*-
"""JMatPro 7 TTP M(C,N) (ttpcn.exe) — восстановленная модель зарождения/роста.

Волна 30-Б.  Модуль самостоятельный: кинетика TTP (Temperature-Time-
Precipitation) карбонитридов M(C,N) в аустените по конфигу
``configs/jmatpro_ttt/ttpconfig.json`` (JMatPro 7, атрибутировано).
Численная связь параметров ``n, Nv, theta, k, alpha, L0, DG, IFE`` с
зарождением ``Nr`` и ростом ``Gr`` восстановлена статически из
``ttpcn.exe`` (sha256 ``10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7``,
2 554 659 байт, PE32 x86 MinGW; REA 6.9.0 + Ghidra 12.2; exe не запускался —
в ``_main`` проверка ``hp(argv[1])``).  Адреса и разбор —
``results/wave30_b/reverse_ttpcn.md``, константы с адресами —
``configs/jmatpro_ttp/ttp_model.json``.

Восстановленная модель (все адреса — VA ttpcn.exe):

* Y(T)   = f(θ)·(16π/3)·α³·ΔHm(T)³/ΔGm(T)²          (nucCalc 0x43862e);
* Nr(T)  = Nv·D(T)·exp(−Y/(R·T)) / a0² · dNrRatio     (0x5152cc);
* Gr(T)  = k·D(T)·ΔGm(T)/(R·T)                        (growthCalc 0x437bce);
* K1     = Nr·Gr^(n−1)·L0^(4−n)/n                     (GetNG 0x43397a, flag=0);
* K2     = Nv·Gr^(n−1)·L0^(4−n)                       (GetNG, flag=1);
* t(X,T) = (−ln(1−X)/K1)^(1/n),  а при Nr·t > n·Nv —
           t = (−ln(1−X)/K2)^(1/(n−1))                (TTTCalc 0x43448e);
* f(θ)   = (2 − 3·cosθ + cos³θ)/4,  θ в радианах      (nucCalc);
* D(T)   = D0_avg·exp(−Q_avg/(R·T)) — смешение diffusion.def
           (diffCalc0 0x4037be; pipe-ветка при флагах не активна);
* dNrRatio = 50·(x_V + x_Ti + x_Nb), при < 1e-12 → 1.0 (createIN 0x44038e,
           0x441505–0x44161a) — фактор мест зарождения по микролегированию.

X — доля превращённого продукта ОТ равновесного количества:
X = percentage/(100·MF·Veq(T)) (MF — мольная доля матрицы).  Гварды
TTTCalc: |T−Tst| < 1 K → HOLE; Veq(T)=0 → HOLE; K1 ≤ 1e-60 → HOLE;
X ≥ 1 → HOLE (HOLE = −1.0).

Константы: R = 8.3144 (0x50d6f0), a0 = 3.515e-10 м (0x50d6e8),
16π = 50.26544 (0x50d6c8), порог K = 1e-60 (0x50d5a8), HOLE = −1.0
(0x50d5a0).

Что НЕ делает модуль (как и exe без закрытой термобиблиотеки): не
вычисляет Veq(T), ΔGm(T), ΔHm(T) и Tst — их считает ``createIN`` (закрытый
термодинамический код JMatPro).  Для автономного расчёта используйте
``ttp_thermo_inputs_pycalphad`` (ленивый pycalphad, «оценка») или передайте
готовые таблицы.  ``IFE`` (уровень фазы в ttpconfig.def) и DG-флаг модели в
``ttpcn.exe`` НЕ читаются — зафиксировано как отличие от документации.
Непрерывное охлаждение (``CCTCalc`` 0x42ee0e, с ``dNucCalc``/``dGrowthCalc``)
не портировано.
"""
from __future__ import annotations

import json
import math
from dataclasses import dataclass, field
from functools import lru_cache
from pathlib import Path
from typing import Any, Mapping, Sequence

from thermogar_jmatpro_ttt import (
    DATA_DIR as TTT_DATA_DIR,
    TttModelError,
    load_precipitation_config,
    precipitation_model,
)

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "configs" / "jmatpro_ttp"
CREEP_DATA_DIR = ROOT / "configs" / "jmatpro_creep"

ATTRIBUTION = (
    "JMatPro 7, Sente Software Ltd. (configs/ttpconfig.def, configs/diffusion.def, "
    "ttpcn.exe). The right holder allowed use of the data in ThermoGar with "
    "attribution in the user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, "
    "section 3). Constants transcribed from static analysis of ttpcn.exe "
    "(Ghidra 12.2)."
)

# Константы ttpcn.exe (адреса — .rdata, VA).
R_GAS = 8.3144            # 0x50d6f0 (+), 0x50d6e0 (−R)
A0_M = 3.515e-10          # 0x50d6e8 — период решётки (атомное расстояние) a0
PI_JM = 3.1415926         # 0x50d6a0
SIXTEEN_PI = 50.26544     # 0x50d6c8 (=16π), /3.0 (0x50d6b0)
K_MIN = 1.0e-60           # 0x50d5a8 — порог K в TTTCalc
HOLE = -1.0               # 0x50d5a0 — «дырка» (нет превращения)
NR_RATIO_CONST = 50.0     # 0x505048 — dNrRatioConstant (createIN)
NR_RATIO_ELEMENTS = ("V", "TI", "NB")  # 0x50db2c/2e/31
NR_RATIO_FLOOR = 1.0e-12  # createIN: dNrRatio < 1e-12 → 1.0

#: Структура диффузии для аустенита (Austenitic Stainless Steel → FCC).
DEFAULT_DIFFUSION_STRUCTURE = "FCC-FE"


class TtpModelError(TttModelError):
    """Ошибка входных данных/конфигурации TTP M(C,N)."""


# ---------------------------------------------------------------------------
# Конфиг ttpconfig.json и константы модели
# ---------------------------------------------------------------------------


@lru_cache(maxsize=None)
def _load_ttp_bundle(data_dir: str | None = None) -> dict:
    directory = Path(data_dir) if data_dir else DATA_DIR
    with open(directory / "ttp_model.json", encoding="utf-8") as handle:
        return json.load(handle)


def load_ttp_model_constants(data_dir: str | Path | None = None) -> dict:
    """ttp_model.json: транскрипт констант/формул ttpcn.exe с адресами."""
    return _load_ttp_bundle(str(data_dir) if data_dir else None)


def load_ttp_config(data_dir: str | Path | None = None) -> dict:
    """ttpconfig.json (18 записей, 2 модели M(C,N) GB/Matrix) — 27-Г."""
    directory = Path(data_dir) if data_dir else TTT_DATA_DIR
    with open(directory / "ttpconfig.json", encoding="utf-8") as handle:
        return json.load(handle)


def ttp_models(payload: dict | None = None, *,
               alloy: str = "Austenitic Stainless Steel",
               data_dir: str | Path | None = None) -> dict[str, dict]:
    """Поля обеих моделей M(C,N) (n,Nv,theta,k,alpha,L0,DG,IFE) из ttpconfig."""
    if payload is None:
        payload = load_ttp_config(data_dir)
    return {
        name: precipitation_model(payload, alloy, name)
        for name in ("M(C,N) GB", "M(C,N) Matrix")
    }


# ---------------------------------------------------------------------------
# Диффузия (diffusion.def, diffCalc0 0x4037be)
# ---------------------------------------------------------------------------


def diffusion_averages(structure: str, composition: Mapping[str, float],
                       *, data_dir: str | Path | None = None
                       ) -> tuple[float, float]:
    """(D0_avg, Q_avg) по diffusion.json (diffusion.def JMatPro 7).

    Формула diffCalc0: средние по элементам, у которых пара ``D0>0`` И
    ``Q>0``; нормировка на сумму долей именно этих элементов
    (``Σ xᵢ·D0ᵢ/Σ xᵢ``, ``Σ xᵢ·Qᵢ/Σ xᵢ``); остальные элементы не разбавляют
    среднее.  Ключи diffusion.def — ``Diff-<Элемент>,D0`` / ``,Q``.
    """
    directory = Path(data_dir) if data_dir else CREEP_DATA_DIR
    with open(directory / "diffusion.json", encoding="utf-8") as handle:
        diffusion = json.load(handle)
    structures = diffusion.get("structures", {})
    if structure not in structures:
        raise TtpModelError(
            f"Нет диффузионных данных для {structure!r}; есть {sorted(structures)}")
    rows = {str(k).strip().upper(): v
            for k, v in structures[structure].items()}
    sum_d0 = 0.0
    sum_q = 0.0
    covered = 0.0
    missing: list[str] = []
    for element, fraction in composition.items():
        element = str(element).strip().upper()
        if fraction is None or float(fraction) <= 0.0:
            continue
        pair = rows.get(element)
        if pair is None:
            missing.append(element)
            continue
        d0 = float(pair["D0"]["value"])
        q = float(pair["Q"]["value"])
        if not (math.isfinite(d0) and math.isfinite(q)) or d0 <= 0.0 or q <= 0.0:
            missing.append(element)
            continue
        covered += float(fraction)
        sum_d0 += float(fraction) * d0
        sum_q += float(fraction) * q
    if covered <= 0.0:
        raise TtpModelError(
            f"В составе нет элементов с D0/Q для {structure!r}: {missing}")
    return sum_d0 / covered, sum_q / covered


def lattice_diffusivity_m2_s(structure: str, composition: Mapping[str, float],
                             temperature_k: float, *,
                             data_dir: str | Path | None = None) -> float:
    """D(T) = D0_avg·exp(−Q_avg/(R·T)), м²/с (диффузионная ветвь diffCalc0)."""
    temperature_k = float(temperature_k)
    if temperature_k <= 0.0:
        raise TtpModelError("temperature_k должна быть > 0 K")
    d0_avg, q_avg = diffusion_averages(structure, composition, data_dir=data_dir)
    return d0_avg * math.exp(-q_avg / (R_GAS * temperature_k))


# ---------------------------------------------------------------------------
# Кинетика TTP (формулы ttpcn.exe)
# ---------------------------------------------------------------------------


def wetting_factor(theta_deg: float) -> float:
    """f(θ) = (2 − 3·cosθ + cos³θ)/4 (nucCalc; θ в градусах → радианы)."""
    theta = float(theta_deg) * PI_JM / 180.0
    cos = math.cos(theta)
    return (2.0 - 3.0 * cos + cos ** 3) / 4.0


def nucleation_energy_factor(theta_deg: float, alpha: float) -> float:
    """f(θ)·(16π/3)·α³ — множитель барьера зарождения (nucCalc 0x515338×0x515344)."""
    return wetting_factor(theta_deg) * (SIXTEEN_PI / 3.0) * float(alpha) ** 3


def nr_ratio_default(composition: Mapping[str, float]) -> float:
    """dNrRatio = 50·(x_V+x_Ti+x_Nb); < 1e-12 → 1.0 (createIN 0x44038e).

    Состав — массовые проценты (x_V и т.п. — доли из GUI.dat).
    """
    total = sum(float(v) for v in composition.values() if v and float(v) > 0.0)
    if total <= 0.0:
        raise TtpModelError("пустой состав")
    ratio = 0.0
    for element, fraction in composition.items():
        if str(element).strip().upper() in NR_RATIO_ELEMENTS:
            ratio += float(fraction)
    ratio = NR_RATIO_CONST * ratio
    if ratio < NR_RATIO_FLOOR:
        ratio = 1.0
    return ratio


def nucleation_rate_per_m3_s(temperature_k: float, *,
                             nv_per_m3: float,
                             diffusivity_m2_s: float,
                             delta_hm_j_mol: float,
                             delta_gm_j_mol: float,
                             theta_deg: float,
                             alpha: float,
                             dnr_ratio: float = 1.0) -> float:
    """Nr(T) = Nv·D·exp(−Y/(R·T))/a0²·dNrRatio,  Y = f(θ)·(16π/3)·α³·ΔHm³/ΔGm².

    Восстановлено из внутреннего цикла nucCalc (0x43862e, массив 0x5152cc)
    и dNucCalc (0x43a968).  Размерность Nr — 1/(м³·с).
    ``delta_gm_j_mol``/``delta_hm_j_mol`` — положительные величины движущей
    силы и энтальпии (в ttp_mcn.in DG/HM — величины, Gr = k·D·DG/(R·T) > 0).
    """
    t = float(temperature_k)
    for name, value in (("ΔHm", delta_hm_j_mol), ("ΔGm", delta_gm_j_mol)):
        if float(value) <= 0.0:
            raise TtpModelError(f"{name} <= 0: зарождение не определено")
    y = (nucleation_energy_factor(theta_deg, alpha)
         * float(delta_hm_j_mol) ** 3 / float(delta_gm_j_mol) ** 2)
    return (float(nv_per_m3) * float(diffusivity_m2_s)
            * math.exp(-y / (R_GAS * t)) / (A0_M ** 2) * float(dnr_ratio))


def growth_rate_m_per_s(temperature_k: float, *,
                        kappa: float,
                        diffusivity_m2_s: float,
                        delta_gm_j_mol: float) -> float:
    """Gr(T) = k·D·ΔGm/(R·T), м/с (growthCalc 0x437bce, dGrowthCalc 0x437df2)."""
    t = float(temperature_k)
    if t <= 0.0:
        raise TtpModelError("temperature_k должна быть > 0 K")
    if float(delta_gm_j_mol) <= 0.0:
        raise TtpModelError("ΔGm <= 0: рост не определён (нужна величина)")
    return (float(kappa) * float(diffusivity_m2_s)
            * float(delta_gm_j_mol) / (R_GAS * t))


def rate_constant(nr: float, gr: float, n: float, nv: float, l0: float, *,
                  saturated: bool) -> float:
    """K = Nr·Gr^(n−1)·L0^(4−n)/n (непрерывный режим) или
    K = Nv·Gr^(n−1)·L0^(4−n) (насыщение мест) — GetNG 0x43397a."""
    common = float(gr) ** (n - 1.0) * float(l0) ** (4.0 - n)
    if saturated:
        return float(nv) * common
    return float(nr) * common / n


def time_to_fraction(fraction_x: float, *, nr: float, gr: float,
                     n: float, nv_per_m3: float, l0_m: float) -> float:
    """t(X,T) по TTTCalc 0x43448e: два режима (непрерывный/насыщение).

    ``fraction_x`` — X = доля от равновесного количества (0..1).  Возвращает
    −1.0 (HOLE), если X ≥ 1 или K1 ≤ 1e-60 (гварды TTTCalc).
    """
    x = float(fraction_x)
    if x >= 1.0:
        return HOLE
    k1 = rate_constant(nr, gr, n, nv_per_m3, l0_m, saturated=False)
    if k1 <= K_MIN:
        return HOLE
    t1 = (-math.log(1.0 - x) / k1) ** (1.0 / n)
    # Переключение режима: Nr·t > n·Nv — места зарождения насытились.
    if nr * t1 <= n * nv_per_m3:
        return t1
    k2 = rate_constant(nr, gr, n, nv_per_m3, l0_m, saturated=True)
    if k2 <= K_MIN:
        return HOLE
    return (-math.log(1.0 - x) / k2) ** (1.0 / (n - 1.0))


# ---------------------------------------------------------------------------
# Кривые TTP по T
# ---------------------------------------------------------------------------


@dataclass
class TtpPoint:
    """Одна точка TTP: Nr, Gr, K1/K2 и времена долей (с; −1 = HOLE)."""

    temperature_k: float
    veq: float
    delta_gm_j_mol: float
    delta_hm_j_mol: float
    diffusivity_m2_s: float
    nucleation_rate_per_m3_s: float
    growth_rate_m_per_s: float
    times: dict[str, float] = field(default_factory=dict)
    saturated: dict[str, bool] = field(default_factory=dict)

    def time(self, fraction: str) -> float:
        return self.times.get(fraction, HOLE)


@dataclass
class TtpResult:
    """Кривая TTP одной модели: точки по T, времена долей (с)."""

    model: str
    temperatures_K: list[float]
    fractions: tuple[float, ...]
    points: list[TtpPoint]
    solution_temperature_k: float | None
    diagnostics: dict[str, Any] = field(default_factory=dict)

    def time(self, temperature_k: float, fraction: str) -> float | None:
        """Время для ближайшей точки сетки (None для HOLE)."""
        if not self.points:
            return None
        point = min(self.points, key=lambda p: abs(p.temperature_k - temperature_k))
        value = point.time(fraction)
        return None if value < 0.0 else value

    def nose(self, fraction: str) -> tuple[float, float] | None:
        """(T_K, минимальное время) среди не-HOLE точек."""
        best = None
        for point in self.points:
            tau = point.time(fraction)
            if tau >= 0.0 and (best is None or tau < best[1]):
                best = (point.temperature_k, tau)
        return best


def ttp_curve(model: Mapping[str, float], *,
              temperatures_K: Sequence[float],
              veq: Sequence[float],
              delta_gm_j_mol: Sequence[float],
              delta_hm_j_mol: Sequence[float],
              structure: str = DEFAULT_DIFFUSION_STRUCTURE,
              composition: Mapping[str, float] | None = None,
              fractions: Sequence[float] = (0.001, 0.999),
              solution_temperature_k: float | None = None,
              dnr_ratio: float | None = None,
              data_dir: str | Path | None = None,
              ) -> TtpResult:
    """Кривая TTP одной модели M(C,N) (формулы ttpcn.exe, TTTCalc).

    ``temperatures_K/veq/delta_gm_j_mol/delta_hm_j_mol`` — таблицы по T
    (столбцы ``T Veq DG HM`` файла ttp_mcn.in; у нас — из pycalphad-адаптера
    или вручную).  ``fractions`` — X, доли от равновесного количества.
    Гварды TTTCalc: |T−Tst| < 1 K, Veq=0, X·Veq ≥ Veq (X ≥ 1), K1 ≤ 1e-60
    → HOLE (−1.0).  ``dnr_ratio`` — фактор мест зарождения; по умолчанию
    50·(x_V+x_Ti+x_Nb) (createIN).
    """
    n_points = len(temperatures_K)
    if not (len(veq) == len(delta_gm_j_mol) == len(delta_hm_j_mol) == n_points):
        raise TtpModelError("длины таблиц T/Veq/DG/HM должны совпадать")
    if n_points == 0:
        raise TtpModelError("пустая таблица температур")
    fractions = tuple(float(f) for f in fractions)
    if not fractions or any(not (0.0 < f < 1.0) for f in fractions):
        raise TtpModelError("fractions должны быть в (0,1)")
    n = float(model["n"])
    nv = float(model["Nv"])
    kappa = float(model["k"])
    theta = float(model["theta"])
    alpha = float(model["alpha"])
    l0 = float(model["L0"])
    if not (1.0 < n < 4.0):
        raise TtpModelError(
            f"n = {n} вне (1,4): формула Gr^(n−1)·L0^(4−n) не определена")
    if dnr_ratio is None:
        if composition is None:
            raise TtpModelError("нужен composition для dNrRatio по умолчанию")
        dnr_ratio = nr_ratio_default(composition)
    points: list[TtpPoint] = []
    for index, t_k in enumerate(temperatures_K):
        t_k = float(t_k)
        v = float(veq[index])
        dg = float(delta_gm_j_mol[index])
        hm = float(delta_hm_j_mol[index])
        point = TtpPoint(t_k, v, dg, hm, 0.0, 0.0, 0.0)
        if solution_temperature_k is not None \
                and abs(t_k - float(solution_temperature_k)) < 1.0:
            points.append(point)
            continue
        if v == 0.0 or v < 0.0:
            points.append(point)
            continue
        if dg <= 0.0 or hm <= 0.0:
            # ΔGm/ΔHm не определены (нет пересыщения) — HOLE, как при Veq=0.
            points.append(point)
            continue
        d_m2_s = lattice_diffusivity_m2_s(
            structure, composition or {}, t_k, data_dir=data_dir)
        nr = nucleation_rate_per_m3_s(
            t_k, nv_per_m3=nv, diffusivity_m2_s=d_m2_s,
            delta_hm_j_mol=hm, delta_gm_j_mol=dg,
            theta_deg=theta, alpha=alpha, dnr_ratio=dnr_ratio)
        gr = growth_rate_m_per_s(
            t_k, kappa=kappa, diffusivity_m2_s=d_m2_s, delta_gm_j_mol=dg)
        point.diffusivity_m2_s = d_m2_s
        point.nucleation_rate_per_m3_s = nr
        point.growth_rate_m_per_s = gr
        for fraction in fractions:
            tau = time_to_fraction(fraction, nr=nr, gr=gr, n=n, nv_per_m3=nv,
                                   l0_m=l0)
            point.times[f"{fraction:g}"] = tau
            point.saturated[f"{fraction:g}"] = (
                tau >= 0.0 and nr * tau > n * nv)
        points.append(point)
    return TtpResult(
        model=model.get("name", "?"),
        temperatures_K=[float(t) for t in temperatures_K],
        fractions=fractions,
        points=points,
        solution_temperature_k=float(solution_temperature_k)
        if solution_temperature_k is not None else None,
        diagnostics={
            "n": n, "Nv": nv, "theta_deg": theta, "k": kappa,
            "alpha": alpha, "L0_m": l0, "structure": structure,
            "dnr_ratio": dnr_ratio,
            "f_theta": wetting_factor(theta),
            "factor_16pi3_alpha3": nucleation_energy_factor(theta, alpha),
        })


# ---------------------------------------------------------------------------
# Термодинамический адаптер на pycalphad (ленивый импорт; «оценка»)
# ---------------------------------------------------------------------------


def ttp_thermo_inputs_pycalphad(
    composition_wt: Mapping[str, float],
    *,
    tdb_path: str | Path | None = None,
    matrix_phase: str = "FCC_A1",
    precipitate_phase: str = "FCC_A1__M_C_N",
    start_temp_K: float = 1423.15,
    stop_temp_K: float = 873.15,
    step_K: float = 25.0,
    pdens: int = 1,
    database=None,
) -> dict:
    """Таблицы Veq(T), ΔGm(T), ΔHm(T) M(C,N) в аустените (pycalphad-адаптер).

    Это НЕ выгрузка JMatPro: JMatPro считает их закрытым кодом ``createIN``.
    Адаптер — эвристика ThermoGar («оценка»): на каждом T решаются два
    равновесия — матрица+карбонитрид и только матрица (состав сплава
    фиксирован); движущая сила и энтальпия выделения отнесены к мольной доле
    карбонитрида:

    * ``Veq`` — мольная доля ``precipitate_phase`` в равновесии;
    * ``DG``  = Σ Xᵢ·(μᵢ(матрица при составе сплава) − μᵢ(равн.)) — аффинность
      образования одного моля карбонитрида, Дж/моль (положительна при
      пересыщении);
    * ``HM``  = DG − T·dDG/dT (тождество Гиббса–Гельмгольца, центральные
      разности по таблице DG).

    Тяжёлая функция; базу переиспользуйте через ``database``.
    Валидация физичности: вершина карбонитрида принимается, только если
    аффинность > 0 (иначе это численный артефакт решателя — точка получает
    Veq=0/DG=0/HM=0, то есть «дырку»).  В базах JMatPro фаза M(C,N) часто
    уходит в нефизичные локальные минимумы решателя pycalphad — в этом
    случае все точки пустые, и блок честно недоступен.
    """
    from pycalphad import Database, equilibrium, variables as v
    import numpy as np
    if database is None:
        from pycalphad import Database
        if tdb_path is None:
            raise TtpModelError("нужен tdb_path или готовый database")
        database = Database(str(tdb_path))
    if not isinstance(database, object):  # pragma: no cover
        raise TtpModelError("database должен быть объектом pycalphad Database")
    comp = {str(k).upper(): float(val) for k, val in composition_wt.items()
            if val and float(val) > 0}
    if "FE" not in comp:
        known = sum(comp.values())
        if known < 100.0:
            comp["FE"] = 100.0 - known
    components = sorted(comp) + ["VA"]
    from thermogar_jmatpro_ttt import mass_to_mole
    mole = mass_to_mole(comp, database)

    def conditions(t_k: float) -> dict:
        conds = {v.N: 1.0, v.P: 101325.0, v.T: float(t_k)}
        for element, value in mole.items():
            if element != "FE":
                conds[v.X(element)] = value
        return conds

    temps: list[float] = []
    rows: list[dict[str, float]] = []
    t_k = float(start_temp_K)
    while t_k >= float(stop_temp_K) - 1e-9:
        result_both = equilibrium(database, components,
                                  (matrix_phase, precipitate_phase),
                                  conditions(t_k),
                                  calc_opts={"pdens": int(pdens)})
        result_matrix = equilibrium(database, components, (matrix_phase,),
                                    conditions(t_k),
                                    calc_opts={"pdens": int(pdens)})
        raw_phases = np.asarray(result_both.Phase.squeeze().values).ravel()
        raw_np = np.asarray(result_both.NP.squeeze().values).ravel()
        mask = np.asarray([str(p) != "" and not np.isnan(x)
                           for p, x in zip(raw_phases, raw_np)])
        phases_both = [str(p) for p in raw_phases[mask]]
        np_both = raw_np[mask]
        mu_dims = [str(q) for q in result_both.MU.dims
                   if q not in ("N", "P", "T", "component")]
        mu_b = np.asarray(result_both.MU.squeeze().values).ravel()
        mu_m = np.asarray(result_matrix.MU.squeeze().values).ravel()
        xv = np.asarray(result_both.X.squeeze().values)
        veq = 0.0
        dg = 0.0
        for index, phase in enumerate(phases_both):
            if str(phase).upper() != precipitate_phase.upper():
                continue
            affinity = float(sum(
                xv[index][j] * (mu_m[j] - mu_b[j])
                for j in range(len(mu_dims))))
            if affinity <= 0.0:
                # Нефизичная вершина карбонитрида (артефакт решателя) —
                # точка без выделения.
                break
            veq = float(np_both[index])
            dg = affinity
        temps.append(t_k)
        rows.append({"T_K": t_k, "Veq": veq, "DG": dg, "HM": 0.0})
        t_k -= float(step_K)
    temps.reverse()
    rows.reverse()
    # HM — энтальпия выделения из термодинамического тождества
    # ΔH = ΔG − T·dΔG/dT (центральные разности по таблице DG).  В JMatPro
    # HM считает закрытый createIN; это эвристика ThermoGar («оценка»).
    for index, row in enumerate(rows):
        if row["DG"] <= 0.0 or row["Veq"] <= 0.0:
            continue
        if 0 < index < len(rows) - 1:
            dg_hi = rows[index + 1]["DG"]
            dg_lo = rows[index - 1]["DG"]
            d_t = rows[index + 1]["T_K"] - rows[index - 1]["T_K"]
            d_dg_dt = (dg_hi - dg_lo) / d_t if d_t != 0.0 else 0.0
            row["HM"] = row["DG"] - row["T_K"] * d_dg_dt
        else:
            row["HM"] = row["DG"]
    # Solvus-оценка: самая высокая T, где Veq ещё > 0.
    present = [r["T_K"] for r in rows if r["Veq"] > 0.0]
    solvus = max(present) if present else None
    return {
        "temperatures_K": temps,
        "veq": [r["Veq"] for r in rows],
        "delta_gm_j_mol": [r["DG"] for r in rows],
        "delta_hm_j_mol": [r["HM"] for r in rows],
        "solvus_K": solvus,
        "tdb": str(tdb_path) if tdb_path is not None else None,
        "matrix_phase": matrix_phase,
        "precipitate_phase": precipitate_phase,
        "rows": rows,
        "pdens": int(pdens),
    }


__all__ = [
    "ATTRIBUTION", "DATA_DIR", "R_GAS", "A0_M", "PI_JM", "SIXTEEN_PI",
    "K_MIN", "HOLE", "NR_RATIO_CONST", "NR_RATIO_ELEMENTS",
    "DEFAULT_DIFFUSION_STRUCTURE", "TtpModelError",
    "load_ttp_model_constants", "load_ttp_config", "ttp_models",
    "diffusion_averages", "lattice_diffusivity_m2_s", "wetting_factor",
    "nucleation_energy_factor", "nr_ratio_default",
    "nucleation_rate_per_m3_s", "growth_rate_m_per_s", "rate_constant",
    "time_to_fraction", "ttp_curve", "ttp_thermo_inputs_pycalphad",
    "TtpPoint", "TtpResult",
]

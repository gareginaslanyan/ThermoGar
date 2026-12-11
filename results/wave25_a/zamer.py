#!/usr/bin/env python3
"""Волна 25-А (BL-5): сколько стоит исключение ``C15_LAVES`` для дуплексной стали.

Объект замера — документированный бенчмарк дуплексной стали SEW 410 Nb:
марка SEW 410 W.Nr. 1.4517 (супердуплекс, 25 Cr / 6 Ni / 3 Mo / Cu / N)
с добавкой ниобия. Состав взят из таблицы 1 статьи:

    W. S. Cardoso, R. C. Baptista. Laves phase precipitation and sigma phase
    transformation in a duplex stainless steel microalloyed with niobium.
    Matéria (Rio J.) 27(2), 2022. DOI 10.1590/S1517-707620220002.1300.
    Раздел 2.1 и таблица 1 («Number of PREN and chemical composition of the
    analyzed steels»); открытый доступ CC BY 4.0.

Из таблицы берётся вариант 0,51 мас.% Nb — центральный случай работы: авторы
наблюдали фазу Лавеса именно при 0,5 и 1,5 % Nb и не наблюдали при 0,2 %.
Числа не подбирались и не округлялись: они перенесены из таблицы как есть.

Считаются три конфигурации одним и тем же кодом на одной сетке температур
600–900 K с шагом 25 K:

* ``release``          — как выпускается: патченная база, ``C15_LAVES`` снята
  политикой ``thermogar_release_policy.effective_release_phases``;
* ``exclusion_lifted`` — патченная база, ``C15_LAVES`` разрешена: цена самого
  исключения из кода, отдельно от патча;
* ``as_database``      — непатченный двойник ``databases/diagnostic/fe/``,
  ``C15_LAVES`` разрешена: как лежит в базе, без патча и без исключения.

Набор фаз — «ядро», найденное на рабочих температурах полным списком
совместимых фаз базы: BCC_B2, FCC_A1, SIGMA, LAVES_PHASE, M6C, G_PHASE,
GAMMA_PRIME, ZET и (в разрешающих конфигурациях) C15_LAVES. Следовые P и S
(0,03 и 0,01 мас.%) из состава сняты: они дают фазы M2P/M3P/MNS_Q, с которыми
решатель pycalphad 0.11.2 теряет сходимость на этой композиции, а на вопрос о
C15_LAVES следы не влияют. Полный список фаз (с P и S) на 650–700 K не
сходится и возвращает пустой результат: решатель печатает «(not converged)» и
выбрасывает набор. Ядро из восьми фаз воспроизводит полный список на 750 и
873 K по долям. Сетка расчёта — pdens=25: на ней сходятся точки, которые не
берутся на 300; если точка не сходится и на ней, перебираются 100 и 300. В
таблицу попадают только сошедшиеся точки, сетка каждой записана.

Отдельная сверка ``--full-check`` повторяет точки полным списком фаз там,
где он сходится (600/750/873 K), и показывает, что ядро не прячет C15_LAVES.

Результат: ``results/wave25_a/zamer.json`` (машиночитаемо) и
``results/wave25_a/zamer.txt`` (таблица и вывод).

Запуск:
    D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe -B -X utf8 \\
        results\\wave25_a\\zamer.py
"""

from __future__ import annotations

import argparse
import hashlib
import json
import platform
import sys
import time
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[2]
for _entry in (ROOT / "app", ROOT / "tools"):
    if str(_entry) not in sys.path:
        sys.path.insert(0, str(_entry))

import numpy as np  # noqa: E402
import pycalphad  # noqa: E402
from pycalphad import Database, equilibrium, variables as v  # noqa: E402
from pycalphad.core.utils import filter_phases, unpack_species  # noqa: E402

from thermogar_app_common import (  # noqa: E402
    build_input,
    drop_unbuildable_order_disorder,
    filter_for_mode,
)
from thermogar_release_policy import effective_release_phases  # noqa: E402

BALANCE = "FE"
UNITS = "wt"

# composition_wt, %: SEW 410 W.Nr. 1.4517 + 0.51 Nb, таблица 1 статьи.
# Следовые P (0,03) и S (0,01) из таблицы в счёт не входят: они дают фазы
# M2P/M3P/MNS_Q, с которыми решатель pycalphad 0.11.2 теряет сходимость на
# этой композиции, а на вопрос о C15_LAVES следы не влияют. Отступление
# названо в отчёте волны.
COMPOSITION_WT: dict[str, float] = {
    "C": 0.03,
    "CR": 25.8,
    "NI": 6.3,
    "MO": 3.2,
    "CU": 3.0,
    "MN": 1.4,
    "SI": 0.8,
    "N": 0.22,
    "NB": 0.51,
}

# Элементы таблицы, снятые из счёта, — для честности в zamer.json/zamer.txt.
OMITTED_TRACE_ELEMENTS: dict[str, float] = {"P": 0.03, "S": 0.01}

COMPOSITION_SOURCE = (
    "Cardoso W.S., Baptista R.C. Laves phase precipitation and sigma phase "
    "transformation in a duplex stainless steel microalloyed with niobium. "
    "Materia (Rio J.) 27(2), 2022, DOI 10.1590/S1517-707620220002.1300, "
    "Table 1 (variant 0.51 wt.% Nb)"
)

TEMPERATURES_K: tuple[float, ...] = tuple(600.0 + 25.0 * step for step in range(13))

# Ядро фаз: всё, что держит доли на рабочих температурах полным списком, плюс
# C15_LAVES (её наличие/отсутствие и есть предмет замера). Фосфиды и сульфид
# (M2P, M3P, MNS_Q) в ядро не входят: они появляются только от P и S, которых
# в счёте нет. Керн проверен сверкой с полным списком на 600/750/873 K.
CORE_PHASES: tuple[str, ...] = (
    "BCC_B2",
    "C15_LAVES",
    "FCC_A1",
    "GAMMA_PRIME",
    "G_PHASE",
    "LAVES_PHASE",
    "M6C",
    "SIGMA",
    "ZET",
)

# Фазы, выведенные из ядра, — только для справки в отчёте и zamer.txt.
EXCLUDED_FROM_CORE: tuple[str, ...] = ("M2P", "M3P", "MNS_Q")

PATCHED_RELATIVE = "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"
UNPATCHED_RELATIVE = (
    "databases/diagnostic/fe/mc_fe_v2062_unpatched_with_mobility.thermogar.tdb"
)

PDENS_PRIMARY = 25
PDENS_FALLBACKS: tuple[int, ...] = (100, 300)

CONFIGS: tuple[dict[str, Any], ...] = (
    {
        "name": "release",
        "database": PATCHED_RELATIVE,
        "allow_c15": False,
        "note": "как выпускается: патченная база, C15_LAVES снята политикой",
    },
    {
        "name": "exclusion_lifted",
        "database": PATCHED_RELATIVE,
        "allow_c15": True,
        "note": "патченная база, C15_LAVES разрешена: цена исключения из кода",
    },
    {
        "name": "as_database",
        "database": UNPATCHED_RELATIVE,
        "allow_c15": True,
        "note": "непатченный двойник: как в базе, без патча и без исключения",
    },
)


def sha256_file(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            digest.update(chunk)
    return digest.hexdigest()


def phase_set(
    db: Database,
    components: list[str],
    *,
    allow_c15: bool,
    core: bool = True,
) -> list[str]:
    """Список фаз конфигурации тем же кодом, что у приложения.

    ``filter_phases`` -> ``filter_for_mode`` -> (политика выпуска) ->
    ``drop_unbuildable_order_disorder``. Для ``core`` список сужается до
    ``CORE_PHASES``; политика применяется настоящей функцией
    ``effective_release_phases``, чтобы мерить именно её.
    """

    phases = sorted(filter_phases(db, unpack_species(db, components)))
    phases = filter_for_mode(phases, "fe", "metastable")
    if not allow_c15:
        phases = effective_release_phases("fe", phases)
    phases, _unbuildable = drop_unbuildable_order_disorder(db, components, phases)
    if core:
        phases = [phase for phase in phases if phase in CORE_PHASES]
    return sorted(dict.fromkeys(phases))


def aggregate(eq: Any) -> dict[str, float]:
    names = np.asarray(eq.Phase.values, dtype=str).ravel()
    amounts = np.asarray(eq.NP.values, dtype=float).ravel()
    result: dict[str, float] = {}
    for name, amount in zip(names, amounts):
        if name and np.isfinite(amount) and amount > 1e-12:
            result[str(name)] = result.get(str(name), 0.0) + float(amount)
    return {name: value for name, value in sorted(result.items()) if value > 0.0}


def molar_gibbs(eq: Any) -> float | None:
    values = np.asarray(eq.GM.values, dtype=float).ravel()
    if not len(values) or not np.all(np.isfinite(values)):
        return None
    return float(values[0])


def solve(
    db: Database,
    components: list[str],
    conditions: dict[Any, float],
    phases: list[str],
    temperature_k: float,
    pdens_chain: tuple[int, ...],
) -> dict[str, Any]:
    """Равновесие в точке с перебором сетки, пока не появится результат."""

    attempts: list[dict[str, Any]] = []
    for pdens in pdens_chain:
        started = time.perf_counter()
        conditions_now = {v.N: 1.0, v.P: 101325.0, v.T: float(temperature_k)}
        conditions_now.update(conditions)
        eq = equilibrium(
            db,
            components,
            list(phases),
            conditions_now,
            calc_opts={"pdens": int(pdens)},
        )
        fractions = aggregate(eq)
        total = float(sum(fractions.values()))
        attempts.append(
            {
                "pdens": int(pdens),
                "seconds": round(time.perf_counter() - started, 1),
                "phase_sum": total,
                "phases": fractions,
            }
        )
        if fractions and abs(total - 1.0) < 1e-5:
            return {
                "ok": True,
                "pdens": int(pdens),
                "phases": fractions,
                "gm_j_per_mol": molar_gibbs(eq),
                "attempts": attempts,
            }
    return {
        "ok": False,
        "pdens": None,
        "phases": {},
        "gm_j_per_mol": None,
        "attempts": attempts,
    }


def full_check_point(
    db: Database,
    components: list[str],
    conditions: dict[Any, float],
    phases: list[str],
    temperature_k: float,
) -> dict[str, Any]:
    """Точка полным списком совместимых фаз — там, где он сходится."""

    started = time.perf_counter()
    point = solve(
        db,
        components,
        conditions,
        phases,
        temperature_k,
        (PDENS_PRIMARY,),
    )
    point["seconds"] = round(time.perf_counter() - started, 1)
    point["phase_count"] = len(phases)
    return point


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--output", default=str(ROOT / "results" / "wave25_a"))
    parser.add_argument("--temperatures", default="")
    parser.add_argument("--quick", action="store_true", help="только 700 K, для проверки")
    parser.add_argument(
        "--full-check",
        action="store_true",
        help="сверить ядро с полным списком фаз на 600/750/873 K",
    )
    args = parser.parse_args()

    output = Path(args.output)
    output.mkdir(parents=True, exist_ok=True)

    temperatures = list(TEMPERATURES_K)
    if args.temperatures:
        temperatures = [float(part) for part in args.temperatures.split(",")]
    if args.quick:
        temperatures = [700.0]

    databases: dict[str, Database] = {}
    database_meta: dict[str, dict[str, Any]] = {}
    for config in CONFIGS:
        relative = str(config["database"])
        if relative in databases:
            continue
        path = ROOT / relative
        started = time.perf_counter()
        databases[relative] = Database(str(path))
        database_meta[relative] = {
            "relative_path": relative,
            "sha256": sha256_file(path),
            "size_bytes": path.stat().st_size,
            "parse_seconds": round(time.perf_counter() - started, 1),
        }

    points: list[dict[str, Any]] = []
    # Контрольная точка: каждая посчитанная точка сразу пишется в JSONL, чтобы
    # перезапуск среды не отнимал уже посчитанное. Повторный запуск продолжает
    # с места обрыва.
    checkpoint_path = output / "zamer.points.jsonl"
    known: dict[tuple[str, float], dict[str, Any]] = {}
    if checkpoint_path.is_file():
        for line in checkpoint_path.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            try:
                record = json.loads(line)
            except ValueError:
                continue
            known[(str(record["config"]), float(record["temperature_k"]))] = record
        if known:
            print(f"Продолжение: в журнале уже {len(known)} точек", flush=True)
    started_all = time.perf_counter()
    for config in CONFIGS:
        relative = str(config["database"])
        db = databases[relative]
        available = sorted(el for el in db.elements if el != "VA")
        components, conditions, overall_x, overall_w = build_input(
            db, available, dict(COMPOSITION_WT), UNITS, BALANCE
        )
        phases = phase_set(db, components, allow_c15=bool(config["allow_c15"]))
        print(
            f"[{config['name']}] фаз в ядре: {len(phases)}; "
            f"C15_LAVES в наборе: {'C15_LAVES' in phases}",
            flush=True,
        )
        for temperature in temperatures:
            key = (config["name"], temperature)
            if key in known:
                points.append(known[key])
                print(
                    f"  {config['name']:16s} T={temperature:7.2f} K  "
                    f"(уже в журнале)",
                    flush=True,
                )
                continue
            point = solve(
                db,
                components,
                conditions,
                phases,
                temperature,
                (PDENS_PRIMARY, *PDENS_FALLBACKS),
            )
            c15 = point["phases"].get("C15_LAVES", 0.0)
            print(
                f"  {config['name']:16s} T={temperature:7.2f} K  "
                f"pdens={point['pdens']}  ok={point['ok']}  "
                f"C15={c15:.6f}  GM={point['gm_j_per_mol']}",
                flush=True,
            )
            record = {
                "config": config["name"],
                "database": relative,
                "temperature_k": temperature,
                "phase_list": phases,
                "phase_count": len(phases),
                "c15_in_list": "C15_LAVES" in phases,
                "c15_fraction": c15,
                "ok": point["ok"],
                "pdens": point["pdens"],
                "phases": point["phases"],
                "phase_sum": float(sum(point["phases"].values())),
                "gm_j_per_mol": point["gm_j_per_mol"],
                "attempts": point["attempts"],
            }
            points.append(record)
            with checkpoint_path.open("a", encoding="utf-8") as handle:
                handle.write(
                    json.dumps(record, ensure_ascii=False, default=str) + "\n"
                )

    full_points: list[dict[str, Any]] = []
    if args.full_check:
        for config in CONFIGS[:2]:
            relative = str(config["database"])
            db = databases[relative]
            available = sorted(el for el in db.elements if el != "VA")
            components, conditions, _x, _w = build_input(
                db, available, dict(COMPOSITION_WT), UNITS, BALANCE
            )
            phases = phase_set(db, components, allow_c15=bool(config["allow_c15"]), core=False)
            for temperature in (600.0, 750.0, 873.15):
                point = full_check_point(db, components, conditions, phases, temperature)
                print(
                    f"[full] {config['name']:16s} T={temperature:7.2f}  "
                    f"фаз={len(phases)}  ok={point['ok']}  "
                    f"C15={point['phases'].get('C15_LAVES', 0.0):.6f}",
                    flush=True,
                )
                full_points.append(
                    {
                        "config": config["name"],
                        "database": relative,
                        "temperature_k": temperature,
                        "phase_count": len(phases),
                        "ok": point["ok"],
                        "phases": point["phases"],
                        "gm_j_per_mol": point["gm_j_per_mol"],
                        "seconds": point["seconds"],
                    }
                )

    elapsed = round(time.perf_counter() - started_all, 1)
    payload = {
        "wave": "25-А",
        "backlog_item": "BL-5",
        "purpose": (
            "сколько стоит исключение C15_LAVES для дуплексной стали; "
            "цена самого патча и цена исключения из кода измеряются отдельно"
        ),
        "composition": {
            "balance": BALANCE,
            "units": UNITS,
            "wt_percent": COMPOSITION_WT,
            "source": COMPOSITION_SOURCE,
            "omitted_trace_elements": OMITTED_TRACE_ELEMENTS,
        },
        "temperatures_k": temperatures,
        "core_phases": list(CORE_PHASES),
        "excluded_from_core": list(EXCLUDED_FROM_CORE),
        "pdens": {
            "primary": PDENS_PRIMARY,
            "fallbacks": list(PDENS_FALLBACKS),
            "note": (
                "сетка pycalphad; на непатченной базе с параметром -9e6 "
                "равновесие на pdens=100/300 может не сходиться, поэтому у "
                "точки бывает другая сетка — она записана в каждой точке"
            ),
        },
        "configs": [dict(config) for config in CONFIGS],
        "databases": database_meta,
        "points": points,
        "full_check": full_points,
        "environment": {
            "python": sys.version.split()[0],
            "platform": platform.platform(),
            "pycalphad": pycalphad.__version__,
            "numpy": np.__version__,
            "project_root": str(ROOT),
        },
        "elapsed_seconds": elapsed,
    }

    json_path = output / "zamer.json"
    json_path.write_text(
        json.dumps(payload, ensure_ascii=False, indent=1, default=str), "utf-8"
    )

    lines: list[str] = []
    lines.append("Волна 25-А (BL-5): цена исключения C15_LAVES для SEW 410 Nb")
    lines.append("=" * 78)
    lines.append("Состав, мас.%: " + ", ".join(f"{k}={v:g}" for k, v in COMPOSITION_WT.items()))
    lines.append(
        "Сняты следовые: "
        + ", ".join(f"{k}={v:g}" for k, v in OMITTED_TRACE_ELEMENTS.items())
        + " (их фазы M2P/M3P/MNS_Q роняют сходимость, на C15_LAVES не влияют)"
    )
    lines.append("Источник состава: " + COMPOSITION_SOURCE)
    lines.append("")
    lines.append("Конфигурации:")
    for config in CONFIGS:
        lines.append(f"  {config['name']:16s} — {config['note']} ({config['database']})")
    lines.append(
        "Ядро фаз: "
        + ", ".join(CORE_PHASES)
        + "; вне ядра: "
        + ", ".join(EXCLUDED_FROM_CORE)
    )
    lines.append("")
    header = f"{'T, K':>7} | {'C15 release':>11} | {'C15 lifted':>11} | {'C15 as_db':>10} | {'max|ΔA-B|':>9} | {'max|ΔA-C|':>9} | {'ΔGM A-B':>10} | {'ΔGM A-C':>10}"
    lines.append(header)
    lines.append("-" * len(header))
    by_key: dict[tuple[str, float], dict[str, Any]] = {}
    for point in points:
        by_key[(point["config"], point["temperature_k"])] = point

    def diff(left: dict[str, Any], right: dict[str, Any]) -> str:
        if not (left["ok"] and right["ok"]):
            return "—"
        names = set(left["phases"]) | set(right["phases"])
        value = max(
            (
                abs(left["phases"].get(name, 0.0) - right["phases"].get(name, 0.0))
                for name in names
            ),
            default=0.0,
        )
        return f"{value:9.6f}"

    def c15_cell(point: dict[str, Any]) -> str:
        if not point["ok"]:
            return "—"
        return f"{point['c15_fraction']:11.6f}"

    for temperature in temperatures:
        release = by_key[("release", temperature)]
        lifted = by_key[("exclusion_lifted", temperature)]
        raw = by_key[("as_database", temperature)]

        def gm_delta(left: dict[str, Any], right: dict[str, Any]) -> str:
            if left["gm_j_per_mol"] is None or right["gm_j_per_mol"] is None:
                return "—"
            return f"{left['gm_j_per_mol'] - right['gm_j_per_mol']:+.1f}"

        lines.append(
            f"{temperature:7.2f} | {c15_cell(release)} | "
            f"{c15_cell(lifted)} | {c15_cell(raw)} | "
            f"{diff(release, lifted)} | {diff(release, raw)} | "
            f"{gm_delta(release, lifted):>10} | {gm_delta(release, raw):>10}"
        )

    lines.append("")
    lines.append("Доли фаз по конфигурациям, мольные доли:")
    for temperature in temperatures:
        lines.append(f"  T = {temperature:.2f} K")
        for name in ("release", "exclusion_lifted", "as_database"):
            point = by_key[(name, temperature)]
            phases = ", ".join(
                f"{phase}={value:.5f}" for phase, value in point["phases"].items()
            ) or "— (равновесие не сошлось)"
            lines.append(f"    {name:16s} pdens={point['pdens']} GM={point['gm_j_per_mol']} {phases}")
    if full_points:
        lines.append("")
        lines.append("Сверка полным списком фаз (там, где он сходится):")
        for point in full_points:
            lines.append(
                f"  {point['config']:16s} T={point['temperature_k']:.2f} "
                f"фаз={point['phase_count']} ok={point['ok']} "
                f"C15={point['phases'].get('C15_LAVES', 0.0):.6f}"
            )
    lines.append("")
    lines.append(f"Время счёта: {elapsed:.0f} с")
    txt_path = output / "zamer.txt"
    txt_path.write_text("\n".join(lines) + "\n", "utf-8")
    print(f"\nЗаписано: {json_path}\nЗаписано: {txt_path}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

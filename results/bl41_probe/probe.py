"""BL-41: чего стоит умолчание ``DP(фаза,*)`` для растворённых элементов.

В физической базе у фазы есть запись-умолчание ``DP(фаза,*)``: в ``FCC_A1`` это
``D0BCC_FE+DTFEFCC``, то есть плотность железа, в ``HCP_A3`` — титана. Элемент,
у которого нет собственной записи ``DP(фаза,X:VA)``, получает в этой фазе
плотность матрицы. ``element_density`` (правило смеси, BL-39) такой подмены не
делает — речь только о прямых DP-моделях фаз.

Проба отвечает на два вопроса числами:

1. **Кто наследует умолчание.** Для фаз ``FCC_A1``, ``BCC_A2``, ``LIQUID``,
   ``HCP_A3`` и набора элементов: есть ли у элемента собственная запись, какую
   плотность получает конечный член ``X:VA`` от модели фазы и какова
   собственная плотность элемента. Разница объёмов показана в процентах.
2. **Во что это обходится плотности фазы.** Для ``FCC_A1`` с цирконием
   (1, 2, 5 ат.%) считается плотность фазы моделью базы и плотность с
   собственным объёмом циркония — по тому же правилу аддитивных объёмов,
   которым считает сама ``density_from_site_fractions``.

Запуск:

    python results/bl41_probe/probe.py
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from thermogar_physical import (  # noqa: E402
    OVERRIDES_OFF_BY_USER,
    PhysicalDensityDatabase,
    _ATOMIC_MASSES,
)

PDB = ROOT / "databases" / "physical" / "original" / "physical_data_v103.pdb"
PHASES = ("FCC_A1", "BCC_A2", "LIQUID", "HCP_A3")
ELEMENTS = ("NI", "FE", "CR", "AL", "TI", "MO", "MN", "SI", "NB", "ZR", "HF", "Y", "SC")
TEMPERATURES = (300.15, 1000.0)
FCC_CASES = (("ZR", 0.01), ("ZR", 0.02), ("ZR", 0.05), ("HF", 0.02), ("Y", 0.02))


def sublattice_sites(phase: str, element: str, database: PhysicalDensityDatabase) -> list[dict[str, float]]:
    parameters = database.parameters_by_phase.get(phase, [])
    from thermogar_physical import _phase_sublattice_count

    count = _phase_sublattice_count(phase, parameters)
    sites = [{element: 1.0}]
    sites.extend({"VA": 1.0} for _ in range(count - 1))
    return sites


def own_record(database: PhysicalDensityDatabase, phase: str, element: str) -> bool:
    return bool(database._own_element_parameters(phase, element))  # noqa: SLF001


def inherited_rows(database: PhysicalDensityDatabase) -> list[dict[str, object]]:
    rows: list[dict[str, object]] = []
    for temperature in TEMPERATURES:
        for phase in PHASES:
            for element in ELEMENTS:
                if own_record(database, phase, element):
                    continue
                density, coverage, _warnings = database.density_from_site_fractions(
                    phase, sublattice_sites(phase, element, database), temperature
                )
                own = database.element_density_model(element, temperature)
                own_density = round(float(own[0]), 1) if own else None
                volume_error = None
                if density and own_density:
                    volume_error = round(
                        ((1.0 / density) - (1.0 / own_density)) / (1.0 / own_density) * 100.0, 2
                    )
                rows.append({
                    "T_K": temperature,
                    "phase": phase,
                    "element": element,
                    "phase_model_density": None if density is None else round(float(density), 1),
                    "element_own_density": own_density,
                    "volume_error_pct": volume_error,
                })
    return rows


def fcc_with_solute(database: PhysicalDensityDatabase, solute: str, fraction: float,
                    temperature: float) -> dict[str, object]:
    """Плотность FCC_A1 моделью базы и с собственным объёмом растворённого."""
    sites = [{"NI": 1.0 - fraction, solute: fraction}, {"VA": 1.0}]
    model_density, _coverage, _warnings = database.density_from_site_fractions(
        "FCC_A1", sites, temperature
    )
    base_density, _coverage, _warnings = database.density_from_site_fractions(
        "FCC_A1", [{"NI": 1.0}, {"VA": 1.0}], temperature
    )
    own = database.element_density_model(solute, temperature)
    own_density = float(own[0]) if own else None
    corrected = None
    if base_density and own_density:
        mass_ni = (1.0 - fraction) * _ATOMIC_MASSES["NI"]
        mass_x = fraction * _ATOMIC_MASSES.get(solute, 0.0)
        if mass_x > 0.0:
            volume = mass_ni / base_density + mass_x / own_density
            corrected = round((mass_ni + mass_x) / volume, 1)
    return {
        "T_K": temperature,
        "phase": "FCC_A1",
        "solute": solute,
        "at_fraction": fraction,
        "model_density": None if model_density is None else round(float(model_density), 1),
        "corrected_density": corrected,
        "delta_pct": None if not corrected or not model_density else round(
            (float(model_density) - corrected) / corrected * 100.0, 3
        ),
    }


def main() -> int:
    # Поправки проекта выключены: оценивается семантика самой базы.
    database = PhysicalDensityDatabase(PDB, overrides=OVERRIDES_OFF_BY_USER)
    report = {
        "pdb": str(PDB.relative_to(ROOT)),
        "pdb_sha256": database.sha256,
        "overrides": "off",
        "defaults": {
            phase: [
                {"constituents": ":".join(",".join(group) for group in parameter.constituent_array),
                 "expression": parameter.expression}
                for parameter in database.parameters_by_phase.get(phase, [])
                if not parameter.is_interaction
                and any(group == ("*",) for group in parameter.constituent_array)
            ]
            for phase in PHASES
        },
        "inherited": inherited_rows(database),
        "fcc_cases": [
            fcc_with_solute(database, solute, fraction, temperature)
            for temperature in TEMPERATURES
            for solute, fraction in FCC_CASES
        ],
    }
    out = HERE / "itogi.json"
    out.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")

    print("=== умолчания фаз ===")
    for phase, items in report["defaults"].items():
        for item in items:
            print(f"  {phase:8} {item['constituents']:10} = {item['expression']}")
    print("=== элементы без своей записи ===")
    for row in report["inherited"]:
        own_density = row["element_own_density"]
        error = row["volume_error_pct"]
        print(f"  T={row['T_K']:>6} {row['phase']:8} {row['element']:3} "
              f"модель={row['phase_model_density']} своя={own_density} объём {error}%")
    print("=== FCC_A1 с растворённым элементом ===")
    for row in report["fcc_cases"]:
        print(f"  T={row['T_K']:>6} {row['solute']} {row['at_fraction']:.0%} "
              f"модель={row['model_density']} с поправкой={row['corrected_density']} "
              f"разница {row['delta_pct']}%")
    print(f"-> {out.name}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

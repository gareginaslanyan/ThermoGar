"""Волна 25-В (BL-50): что дала бы достройка эндмемберов `LAVES_PHASE`.

Мастер спросил цифры для решения, а не правку. Считаются два варианта для
18Ni300 при 25 °C:

* **сейчас** — `LAVES_PHASE` не покрыта, плотности сплава нет;
* **достройка по формуле самой базы** `0.66*D0(A)+0.34*D0(B)+DTFEBCC` на
  недостающие эндмемберы `NI:MO` и `SI:MO` (D0 берётся в эталонной структуре
  элемента: Ni — `D0FCC_NI`, Si — `D0DIAM_SI`, Mo — `D0BCC_MO`; так же
  записаны существующие записи базы: Cr/Fe — `D0BCC`, Ti — `D0HCP`);
* справочно — подстановка плотностей реальных соединений того же состава
  (Ni₂Mo Pt₂Mo-типа ≈ 9,5 г/см³, MoSi₂ C11b 6,24 г/см³), которая НЕ вносится.

Ничего в файл поправок не пишется: это арифметика для отчёта.

Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave25_v/scripts/laves_ocenka.py
"""

from __future__ import annotations

import json
import math
import sys
from itertools import product
from pathlib import Path

from pycalphad import Database, equilibrium, variables as v
from pycalphad.core.utils import filter_phases, unpack_species

ROOT = Path(__file__).resolve().parents[3]
for entry in (ROOT / "app", ROOT / "tools"):
    if str(entry) not in sys.path:
        sys.path.insert(0, str(entry))

import thermogar_database_repair as repair  # noqa: E402
import thermogar_physical as physical  # noqa: E402

OUT = ROOT / "results/wave25_v/laves_ocenka.json"
TEXT = ROOT / "results/wave25_v/laves_ocenka.txt"
PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"
FE_TDB = ROOT / "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb"

MARKA = "18Ni300"
ELEMENTS = ["AL", "C", "CO", "FE", "MN", "MO", "NI", "SI", "TI"]
X = {"AL": 0.0021365435823375097, "C": 0.0007199427891761388,
     "CO": 0.08803793637650825, "FE": 0.6882791651415885,
     "MN": 0.0005246661594764159, "MO": 0.02974035265724042,
     "NI": 0.1817068560756253, "SI": 0.0010263168762440925,
     "TI": 0.007828220341803319}
TEMPERATURE_K = 298.15

# Эталонная структура элемента для D0-функции: та же, что в существующих
# записях LAVES_PHASE базы (Cr/Fe/Nb/Mo/W — bcc, Ti — hcp).
D0_BY_ELEMENT = {
    "CO": "D0FCC_CO", "CR": "D0BCC_CR", "FE": "D0BCC_FE", "MN": "D0HCP_MN",
    "MO": "D0BCC_MO", "NB": "D0BCC_NB", "NI": "D0FCC_NI", "SI": "D0DIAM_SI",
    "TI": "D0HCP_TI", "V": "D0BCC_V", "W": "D0BCC_W",
}

# Справочный вариант «плотность реального соединения того же состава».
REAL_COMPOUND = {("NI", "MO"): 9500.0, ("SI", "MO"): 6240.0}


def laves_density(pdb: physical.PhysicalDensityDatabase,
                  site_fractions: list[dict[str, float]],
                  mode: str) -> tuple[float | None, list[dict]]:
    """Плотность LAVES_PHASE по подрешёточным долям; mode = base|real."""

    parameters = [p for p in pdb.parameters_by_phase["LAVES_PHASE"]
                  if not p.is_interaction]
    lists = [list(site.keys()) for site in site_fractions]
    rows = []
    mass_sum = 0.0
    volume_sum = 0.0
    covered = 0.0
    for endmember in product(*lists):
        weight = math.prod(
            site_fractions[i][species] for i, species in enumerate(endmember))
        if weight <= 1e-14:
            continue
        mass = sum(physical._ATOMIC_MASSES.get(species, 0.0)
                   for species in endmember)
        # Своя запись базы, если она есть.
        density = None
        for parameter in parameters:
            pattern = parameter.constituent_array
            if len(pattern) != len(endmember):
                continue
            if all(group[0] in {"*", species}
                   for group, species in zip(pattern, endmember)):
                density = pdb.parameter_value(parameter, TEMPERATURE_K)
                break
        source = "запись базы"
        if density is None:
            if mode == "real" and tuple(endmember) in REAL_COMPOUND:
                density = REAL_COMPOUND[tuple(endmember)]
                source = "плотность реального соединения (не вносится)"
            else:
                first = pdb.function_value(D0_BY_ELEMENT[endmember[0]], TEMPERATURE_K)
                second = pdb.function_value(D0_BY_ELEMENT[endmember[1]], TEMPERATURE_K)
                density = (0.66 * first + 0.34 * second
                           + pdb.function_value("DTFEBCC", TEMPERATURE_K))
                source = "формула базы 0.66*D0(A)+0.34*D0(B)+DTFEBCC"
        rows.append({
            "endmember": ":".join(endmember),
            "weight": weight,
            "density_kg_m3": density,
            "source": source,
        })
        mass_sum += weight * mass
        volume_sum += weight * mass / density
        covered += weight
    if volume_sum <= 0.0:
        return None, rows
    return mass_sum / volume_sum, rows


def alloy_density(mass_fractions: dict[str, float],
                  densities: dict[str, float]) -> float:
    volume = sum(mass_fractions[name] * 0.01 / densities[name]
                 for name in mass_fractions)
    return 1.0 / volume


def main() -> int:
    database = Database(str(FE_TDB))
    repair.repair_database(database, database_label=FE_TDB.name)
    pdb = physical.PhysicalDensityDatabase(PDB)
    components = list(ELEMENTS) + ["VA"]
    phases = sorted(filter_phases(database, unpack_species(database, components)))
    phases, _removed = repair.drop_broken_order_disorder(
        database, components, phases)
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: TEMPERATURE_K}
    conditions.update({v.X(element): value for element, value in X.items()
                       if element != "FE"})
    eq = equilibrium(database, components, phases, conditions,
                     calc_opts={"pdens": 50})
    result = physical.calculate_physical_properties(
        database, eq, list(ELEMENTS), TEMPERATURE_K, pdb)

    names = [str(name).upper() for name in
             __import__("numpy").asarray(eq.Phase.values, dtype=str).ravel()]
    amounts = [float(value) for value in
               __import__("numpy").asarray(eq.NP.values, dtype=float).ravel()]
    index = names.index("LAVES_PHASE")
    y_values = __import__("numpy").asarray(eq.Y.values, dtype=float)
    y_row = y_values.reshape((-1, y_values.shape[-1]))[index]
    site_fractions = physical._site_fractions_from_equilibrium(
        database, components, "LAVES_PHASE", y_row)
    for site in site_fractions:
        for species in sorted(list(site)):
            if site[species] < 1e-8:
                del site[species]

    table = result.phase_table.set_index("Фаза")
    mass_fractions = {
        name: float(table.loc[name, "Массовая доля, %"]) for name in table.index}
    densities = {
        name: float(table.loc[name, "Плотность фазы, кг/м³"])
        for name in table.index
        if table.loc[name, "Плотность фазы, кг/м³"] == table.loc[name, "Плотность фазы, кг/м³"]
    }

    out = {
        "marka": MARKA, "T_K": TEMPERATURE_K,
        "pokrytie_mole_pct": result.mole_coverage_pct,
        "pokrytie_mass_pct": result.mass_coverage_pct,
        "plotnost_splyava_seychas": result.alloy_density_kg_m3,
        "laves_mole_pct": 100.0 * amounts[index],
        "laves_mass_pct": mass_fractions["LAVES_PHASE"],
        "laves_site_fractions": site_fractions,
        "variants": {},
    }
    for mode in ("base", "real"):
        density, rows = laves_density(pdb, [dict(site) for site in site_fractions], mode)
        densities_with = dict(densities)
        densities_with["LAVES_PHASE"] = density
        out["variants"][mode] = {
            "laves_density_kg_m3": density,
            "endmembers": rows,
            "alloy_density_kg_m3": alloy_density(mass_fractions, densities_with),
            "deviation_from_datasheet_pct":
                100.0 * (alloy_density(mass_fractions, densities_with) / 8100.0 - 1.0),
        }
    OUT.write_text(json.dumps(out, ensure_ascii=False, indent=1), encoding="utf-8")

    lines = [
        "Волна 25-В (BL-50). Оценка достройки эндмемберов LAVES_PHASE (18Ni300, 25 °C)",
        "Ничего не внесено: это арифметика для решения мастера.",
        "",
        f"Сейчас: покрытие {result.mole_coverage_pct:.3f} мол.% / "
        f"{result.mass_coverage_pct:.3f} масс.%, плотности сплава нет.",
        f"LAVES_PHASE: {100.0 * amounts[index]:.4f} мол.% "
        f"({mass_fractions['LAVES_PHASE']:.4f} масс.%)",
        "подрешётки: " + "; ".join(
            ", ".join(f"{s}={y:.6f}" for s, y in sorted(site.items()))
            for site in site_fractions),
        "",
        "Вес недостающих эндмемберов и плотность, которая из них следует:",
    ]
    for mode, label in (("base", "формула самой базы"),
                        ("real", "плотности реальных соединений (НЕ вносится)")):
        variant = out["variants"][mode]
        lines.append(f"  вариант «{label}»:")
        for row in variant["endmembers"]:
            lines.append(f"    {row['endmember']:<8} вес {row['weight']:.6f} "
                         f"ρ={row['density_kg_m3']:.1f} кг/м³ ({row['source']})")
        lines.append(f"    ρ(LAVES_PHASE) = {variant['laves_density_kg_m3']:.1f} кг/м³")
        lines.append(f"    ρ(сплава) = {variant['alloy_density_kg_m3']:.1f} кг/м³ "
                     f"({variant['deviation_from_datasheet_pct']:+.2f} % к датащиту 8,1)")
        lines.append("")
    TEXT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

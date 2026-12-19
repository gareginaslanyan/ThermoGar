#!/usr/bin/env python3
"""BL-85, волна 28-Д: сверка всех эндмемберов LAVES_PHASE с Molar_Volume JMatPro.

Строит:
  results/wave28_d/endmembers_before_after.json|txt — плотности эндмемберов
      до (формула базы / оценка 25-В) и после (M_V JMatPro 7) при 25/200/400/600 °C;
  results/wave28_d/matching_audit.json — сопоставление всех конечных членов
      LAVES_PHASE эффективной физической базы с параметрами PHASE LAVES JMatPro.

«До» — снимок файла поправок results/wave28_d/overrides_before_wave28d.json
(12 записей: состояние волны 27), «после» — штатный файл поправок (21 запись).
Байты .pdb не меняются.
"""

from __future__ import annotations

import hashlib
import json
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from thermogar_physical import (  # noqa: E402
    PhysicalDensityDatabase,
    _ATOMIC_MASSES,
)

OUT = ROOT / "results/wave28_d"
PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"
OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"
BEFORE = OUT / "overrides_before_wave28d.json"
MOLAR_VOLUME = ROOT / "configs/jmatpro_properties/Molar_Volume.json"
TEMPERATURES_C = [25, 200, 400, 600]
EXPECTED_BEFORE_IDS = {
    "laves-crmo-jmatpro-molar-volume",
    "laves-crnb-jmatpro-molar-volume",
    "laves-crti-jmatpro-molar-volume",
    "laves-crw-jmatpro-molar-volume",
    "laves-fenb-jmatpro-molar-volume",
    "laves-feti-jmatpro-molar-volume",
    "laves-few-jmatpro-molar-volume",
    "laves-nimo-jmatpro-molar-volume",
    "laves-simo-jmatpro-molar-volume",
}


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main() -> int:
    table = json.loads(MOLAR_VOLUME.read_text(encoding="utf-8"))
    laves_parameters = [p for p in table["parameters"] if p.get("phase") == "LAVES"]
    jmatpro_pairs: dict[tuple[str, str], list[dict]] = {}
    for parameter in laves_parameters:
        groups = tuple(tuple(str(x).upper() for x in group)
                       for group in parameter["constituents"])
        if len(groups) != 2 or any(len(group) != 1 for group in groups):
            continue
        if int(parameter.get("degree", 0)) != 0:
            continue
        jmatpro_pairs.setdefault((groups[0][0], groups[1][0]), []).append(parameter)

    before = PhysicalDensityDatabase(PDB, overrides=BEFORE)
    after = PhysicalDensityDatabase(PDB)
    plain = PhysicalDensityDatabase(PDB, overrides=None)
    assert len(before.applied_overrides) == 12
    assert len(after.applied_overrides) == 21

    # Все конечные члены LAVES_PHASE эффективной базы «после» — в порядке появления.
    seen: list[tuple[str, str]] = []
    for parameter in after.parameters_by_phase["LAVES_PHASE"]:
        if parameter.is_interaction:
            continue
        array = parameter.constituent_array
        if len(array) == 2 and all(len(group) == 1 for group in array):
            pair = (array[0][0], array[1][0])
            if pair not in seen:
                seen.append(pair)

    records = []
    missing_jmatpro: list[str] = []
    missing_override: list[str] = []
    ambiguous_jmatpro: list[str] = []
    for a, b in seen:
        name = f"{a}:{b}"
        matches = jmatpro_pairs.get((a, b), [])
        if not matches:
            missing_jmatpro.append(name)
            continue
        if len(matches) != 1:
            ambiguous_jmatpro.append(name)
            continue
        parameter = matches[0]
        coefficients = {int(k): float(c) for k, c in parameter["polynomial"]}
        mass_g = 2.0 * _ATOMIC_MASSES[a] + _ATOMIC_MASSES[b]
        mass_kg = mass_g * 1e-3
        old_params = [
            p for p in before.parameters_by_phase["LAVES_PHASE"]
            if p.constituent_array == ((a,), (b,))
        ]
        plain_params = [
            p for p in plain.parameters_by_phase["LAVES_PHASE"]
            if p.constituent_array == ((a,), (b,))
        ]
        new_params = [
            p for p in after.parameters_by_phase["LAVES_PHASE"]
            if p.constituent_array == ((a,), (b,))
        ]
        matching_overrides = [
            entry for entry in after.applied_overrides
            if entry.kind == "density_parameter"
            and entry.phase == "LAVES_PHASE"
            and entry.constituents == ((a,), (b,))
        ]
        override_id = matching_overrides[-1].identifier if matching_overrides else None
        if override_id is None or not override_id.endswith("-jmatpro-molar-volume"):
            missing_override.append(name)
        points = []
        for tc in TEMPERATURES_C:
            tk = tc + 273.15
            vm = sum(c * tk ** k for k, c in coefficients.items())
            rho_jm = mass_kg / vm
            rho_before = before.parameter_value(old_params[-1], tk)
            rho_after = after.parameter_value(new_params[-1], tk)
            rho_formula = plain.parameter_value(plain_params[0], tk) if plain_params else None
            points.append({
                "T_C": tc, "T_K": tk,
                "Vm_m3_mol": vm,
                "rho_jmatpro_kg_m3": rho_jm,
                "rho_before_wave28d_kg_m3": rho_before,
                "rho_after_wave28d_kg_m3": rho_after,
                "rho_after_minus_jmatpro": rho_after - rho_jm,
                "rho_pdb_base_formula_kg_m3": rho_formula,
                "delta_after_before_kg_m3": rho_after - rho_before,
                "delta_pct": 100.0 * (rho_after / rho_before - 1.0),
            })
        expression = new_params[-1].expression
        if not expression.startswith(f"{mass_kg:.12g}/"):
            missing_override.append(name + " (выражение не M/Vm)")
        records.append({
            "endmember": name,
            "pair": [a, b],
            "formula": f"{a}2{b}",
            "molar_mass_g_mol": mass_g,
            "molar_mass_kg_mol": mass_kg,
            "in_pdb": bool(plain_params),
            "jmatpro_raw_expression": parameter["raw_expression"],
            "jmatpro_polynomial": parameter["polynomial"],
            "jmatpro_tlow_K": parameter["tlow"],
            "jmatpro_thigh_K": parameter["thigh"],
            "before_expression": old_params[-1].expression,
            "after_expression": expression,
            "override_id": override_id,
            "changed_in_wave28d": override_id in EXPECTED_BEFORE_IDS,
            "points": points,
        })

    # Проверка: у каждого из десяти эндмемберов JMatPro есть ровно одна запись.
    assert not missing_jmatpro, missing_jmatpro
    assert not ambiguous_jmatpro, ambiguous_jmatpro
    assert not missing_override, missing_override
    assert len(records) == 10, len(records)
    assert {r["endmember"] for r in records if r["changed_in_wave28d"]} == {
        "CR:MO", "CR:NB", "CR:TI", "CR:W", "FE:NB", "FE:TI", "FE:W", "NI:MO", "SI:MO"
    }

    # Для каждого «до»-выражения проверяем, что это ожидаемая формула базы/оценка 25-В.
    for record in records:
        if record["changed_in_wave28d"]:
            assert record["before_expression"].startswith("0.66*"), record
            assert record["after_expression"] != record["before_expression"]

    # Прочие параметры LAVES JMatPro, которых нет в эффективной базе: не добавляем.
    effective_pairs = set(seen)
    jmatpro_only = sorted(
        f"{a}:{b}" for (a, b) in jmatpro_pairs if (a, b) not in effective_pairs
    )
    reversed_alternatives = {}
    for a, b in seen:
        if (b, a) in jmatpro_pairs:
            rev = jmatpro_pairs[(b, a)][0]
            fwd = jmatpro_pairs[(a, b)][0]
            reversed_alternatives[f"{a}:{b}"] = {
                "reversed_pair": f"{b}:{a}",
                "same_polynomial": rev["polynomial"] == fwd["polynomial"],
                "used": f"{a}:{b}",
            }

    audit = {
        "phase": "LAVES_PHASE",
        "pdb_sha256": sha256(PDB),
        "molar_volume_json_sha256": sha256(MOLAR_VOLUME),
        "molar_volume_cdb_sha256": table["source"]["sha256"],
        "overrides_before_sha256": sha256(BEFORE),
        "overrides_after_sha256": sha256(OVERRIDES),
        "overrides_before_count": len(before.applied_overrides),
        "overrides_after_count": len(after.applied_overrides),
        "effective_laves_endmembers": [f"{a}:{b}" for a, b in seen],
        "effective_laves_endmember_count": len(seen),
        "jmatpro_laves_parameter_rows": len(laves_parameters),
        "jmatpro_laves_ordered_pairs": len(jmatpro_pairs),
        "matched_exact_ordered": [record["endmember"] for record in records],
        "matched_exact_ordered_count": len(records),
        "without_jmatpro_equivalent": missing_jmatpro,
        "ambiguous_jmatpro": ambiguous_jmatpro,
        "without_jmatpro_override_after_wave28d": missing_override,
        "jmatpro_only_not_in_effective_base_count": len(jmatpro_only),
        "jmatpro_only_not_in_effective_base": jmatpro_only,
        "reversed_order_pairs_present": reversed_alternatives,
        "wave28d_changed_endmembers": [
            record["endmember"] for record in records if record["changed_in_wave28d"]
        ],
    }
    (OUT / "matching_audit.json").write_text(
        json.dumps(audit, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

    report = {
        "wave": "28-Д (BL-85)",
        "temperatures_C": TEMPERATURES_C,
        "before_snapshot": str(BEFORE.relative_to(ROOT)).replace("\\", "/"),
        "records": records,
    }
    (OUT / "endmembers_before_after.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

    lines = [
        "BL-85, волна 28-Д. Все эндмемберы LAVES_PHASE: формула базы/оценка 25-В -> M_V JMatPro 7",
        "«До» — снимок поправок волны 27 (12 записей), «после» — штатный файл волны 28-Д (21 запись).",
        "JMatPro: configs/jmatpro_properties/Molar_Volume.json (CDB sha256 " + audit["molar_volume_cdb_sha256"] + ").",
        "",
        "Сводка при 25 °C (кг/м³) и отклонение после от до:",
        f"{'эндмембер':>10} {'A2B':>9} {'M, г/моль':>10} {'до':>11} {'после':>11} {'Δ, кг/м³':>10} {'Δ, %':>8}  {'изменён':>8}",
    ]
    for record in records:
        p25 = record["points"][0]
        lines.append(
            f"{record['endmember']:>10} {record['formula']:>9} {record['molar_mass_g_mol']:>10.3f} "
            f"{p25['rho_before_wave28d_kg_m3']:>11.2f} {p25['rho_after_wave28d_kg_m3']:>11.2f} "
            f"{p25['delta_after_before_kg_m3']:>+10.2f} {p25['delta_pct']:>+8.3f} "
            f"{'да' if record['changed_in_wave28d'] else 'нет (волна 27)':>8}"
        )
    lines += ["", "Подробно по температурам (кг/м³):"]
    for record in records:
        lines.append("")
        lines.append(f"{record['endmember']} ({record['formula']}), "
                     f"M = {record['molar_mass_g_mol']:.3f} г/моль; "
                     f"до: {record['before_expression']}")
        lines.append(f"  после: {record['after_expression']}")
        lines.append(f"  JMatPro raw: {record['jmatpro_raw_expression']}")
        lines.append(f"  {'T, °C':>6} {'Vm, м³/моль':>14} {'до':>11} {'JMatPro':>11} "
                     f"{'после (база)':>13} {'Δ, кг/м³':>10} {'Δ, %':>8}")
        for point in record["points"]:
            lines.append(
                f"  {point['T_C']:>6} {point['Vm_m3_mol']:>14.10e} "
                f"{point['rho_before_wave28d_kg_m3']:>11.2f} {point['rho_jmatpro_kg_m3']:>11.2f} "
                f"{point['rho_after_wave28d_kg_m3']:>13.2f} "
                f"{point['delta_after_before_kg_m3']:>+10.2f} {point['delta_pct']:>+8.3f}"
            )
        if not record["changed_in_wave28d"]:
            p0 = record["points"][0]
            lines.append(
                f"  (FE:MO уже заменён волной 27; формула .pdb давала {p0['rho_pdb_base_formula_kg_m3']:.2f} кг/м³ при 25 °C)")
    lines += [
        "",
        "Сопоставление (matching_audit.json):",
        f"  эндмемберов LAVES_PHASE в эффективной базе: {audit['effective_laves_endmember_count']}",
        f"  строк PHASE LAVES в Molar_Volume.CDB: {audit['jmatpro_laves_parameter_rows']}, "
        f"упорядоченных пар (degree 0): {audit['jmatpro_laves_ordered_pairs']}",
        f"  сопоставлено точно по порядку подрешёток: {audit['matched_exact_ordered_count']}",
        f"  без эквивалента JMatPro: {audit['without_jmatpro_equivalent'] or 'нет'}",
        f"  без JMatPro-поправки после волны 28-Д: {audit['without_jmatpro_override_after_wave28d'] or 'нет'}",
        f"  пар JMatPro вне эффективной базы (не добавлялись): {audit['jmatpro_only_not_in_effective_base_count']}",
        f"  байты .pdb sha256: {audit['pdb_sha256']}",
    ]
    (OUT / "endmembers_before_after.txt").write_text(
        "\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

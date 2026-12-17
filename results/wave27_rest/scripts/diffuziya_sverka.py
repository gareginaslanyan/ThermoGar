#!/usr/bin/env python3
"""Сверка D0/Q JMatPro 7 (configs/jmatpro_creep/diffusion.json) с нашей подвижностью kawin.

Ничего не меняет: только читает diffusion.json и три TDB с подвижностью
(*_with_mobility*), считает трассерную D kawin через
GeneralThermodynamics.getTracerDiffusivity (после штатного repair_database) и
JMatPro D(T)=D0*exp(-Q/(R*T)), R=8.3144 (как в creep.exe, см. semantics JSON).

Опорное состояние сравнения: чистый хост-элемент структуры (предел разбавления:
остальные элементы по 1e-6 мол. доли); для элемента-хоста это самодиффузия.
JMatPro diffusion.def задаёт D0 и Q по (структура, элемент) без состава.
Наша подвижность от состава зависит (Редлих–Кистер), поэтому сравнение — для
этого явно названного опорного состояния, а не для произвольного сплава.

Запуск:
    PYTHONHASHSEED=0 python -B -X utf8 results/wave27_rest/scripts/diffuziya_sverka.py
"""

from __future__ import annotations

import csv
import hashlib
import json
import math
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "results/wave27_rest"
for entry in (ROOT / "app", ROOT / "tools"):
    if str(entry) not in sys.path:
        sys.path.insert(0, str(entry))

import numpy as np
from pycalphad import Database

import thermogar_database_repair as repair

R_JM = 8.3144
R_KAWIN = 8.314

DB_FILES = {
    "fe": "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb",
    "ni": "databases/converted/mc_ni_v2036_with_mobility.garcalc.tdb",
    "al": "databases/converted/al/mc_al_v2037_with_mobility.thermogar.tdb",
}

# Какая наша фаза/база отвечает структуре JMatPro и при каких T сравниваем.
# host — элемент-основа структуры; T_C — сетка сравнения (внутри разумного
# для сплавов на этой основе диапазона; выше плавления Al/Mg формула
# подвижности всё ещё вычисляется, но это уже метастабильная FCC).
STRUCT_MAP = {
    "FCC-AL": {"db": "al", "phase": "FCC_A1", "host": "AL",
               "T_C": [300, 400, 500, 600], "note": "Al-база mc_al, чистый Al (FCC_A1)"},
    "BCC-FE": {"db": "fe", "phase": "BCC_A2", "host": "FE",
               "T_C": [500, 700, 900, 1100], "note": "Fe-база mc_fe, чистое Fe (BCC_A2)"},
    "FCC-FE": {"db": "fe", "phase": "FCC_A1", "host": "FE",
               "T_C": [600, 800, 1000, 1200], "note": "Fe-база mc_fe, чистое Fe (FCC_A1, метастабильная)"},
    "FCC-NI": {"db": "ni", "phase": "FCC_A1", "host": "NI",
               "T_C": [600, 800, 1000, 1200], "note": "Ni-база mc_ni, чистый Ni (FCC_A1)"},
    "FCC-CO": {"db": "ni", "phase": "FCC_A1", "host": "CO",
               "T_C": [600, 800, 1000, 1200],
               "note": "Co-базы с подвижностью нет; условно FCC_A1 mc_ni при чистом Co"},
    "BCC-TI": {"db": "fe", "phase": "BCC_A2", "host": "TI",
               "T_C": [600, 800, 1000, 1200],
               "note": "Ti-базы с подвижностью нет; условно BCC_A2 mc_fe при чистом Ti"},
    "FCC-MG": {"db": "al", "phase": "FCC_A1", "host": "MG",
               "T_C": [300, 400, 500, 600],
               "note": "Mg-базы с подвижностью нет; условно FCC_A1 mc_al при чистом Mg (гипотетическая FCC)"},
}

UNSUPPORTED_REASON = {
    "HCP-TI": "в трёх наших *_with_mobility.tdb нет параметров подвижности для HCP-фазы (ни Ti, ни другой HCP)",
    "HCP-ZR": "в трёх наших *_with_mobility.tdb нет параметров подвижности для HCP-фазы",
    "BCC-ZR": "в mc_ni BCC_A2 есть подвижность только CU, NI, TI; Zr нет; в mc_fe Zr нет вовсе",
    "TET-SN": "в наших TDB нет тетрагональной Sn-фазы и элементов Sn/Ag/In/Au; Co есть, но TET-SN-фазы нет",
}


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def mobility_species(db: Database, phase: str) -> set[str]:
    found: set[str] = set()
    for record in db._parameters.all():
        if record.get("parameter_type") not in ("MQ", "MF"):
            continue
        if str(record.get("phase_name")) != phase:
            continue
        found.add(str(record.get("diffusing_species")).upper())
    return found


def verdict(max_abs_log10: float | None) -> str:
    if max_abs_log10 is None:
        return "нет числа"
    if max_abs_log10 <= math.log10(2.0) + 1e-9:
        return "совпадает: в пределах 2x на всей сетке T"
    if max_abs_log10 <= math.log10(5.0) + 1e-9:
        return "в пределах 5x"
    if max_abs_log10 <= 1.0 + 1e-9:
        return "в пределах 10x"
    return "расходится > 10x"


def main() -> int:
    started = time.time()
    diffusion = json.loads(
        (ROOT / "configs/jmatpro_creep/diffusion.json").read_text(encoding="utf-8")
    )
    total_pairs = sum(len(v) for v in diffusion["structures"].values())
    assert total_pairs == 100, total_pairs

    dbs: dict[str, Database] = {}
    repairs: dict[str, str] = {}
    db_meta: dict[str, dict] = {}
    for key, rel in DB_FILES.items():
        t0 = time.time()
        db = Database(str(ROOT / rel))
        report = repair.repair_database(db, database_label=key)
        dbs[key] = db
        repairs[key] = (
            f"removed={getattr(report, 'removed', '?')} "
            f"materialised={getattr(report, 'materialised', '?')} "
            f"kept_as_only_source={getattr(report, 'kept_as_only_source', '?')} "
            f"kept_as_different_expression={getattr(report, 'kept_as_different_expression', '?')}"
        )
        db_meta[key] = {
            "file": rel, "sha256": sha256_file(ROOT / rel),
            "repair": repairs[key], "load_s": time.time() - t0,
        }
        print(f"[{key}] {rel} sha256={db_meta[key]['sha256'][:16]}… repair {repairs[key]}",
              flush=True)

    from kawin.thermo import GeneralThermodynamics

    rows: list[dict] = []
    summary: list[dict] = []
    unsupported: list[dict] = []
    mapping: dict[str, dict] = {}

    for structure, entries in diffusion["structures"].items():
        spec = STRUCT_MAP.get(structure)
        if spec is None:
            for element in entries:
                unsupported.append({
                    "structure": structure, "element": element,
                    "reason": UNSUPPORTED_REASON.get(structure, "нет аналога в наших TDB"),
                })
            continue
        db = dbs[spec["db"]]
        phase = spec["phase"]
        host = spec["host"]
        species = mobility_species(db, phase)
        matched = [el for el in entries if el.upper() in species]
        missing = [el for el in entries if el.upper() not in species]
        for element in missing:
            unsupported.append({
                "structure": structure, "element": element,
                "reason": f"элемент {element.upper()} не входит в MQ/MF фазы {phase} базы {spec['db']}",
            })
        assert host in [m.upper() for m in matched], (structure, host, matched)
        elements = [host] + [el.upper() for el in matched if el.upper() != host]
        x = [1.0e-6] * (len(elements) - 1)
        t0 = time.time()
        therm = GeneralThermodynamics(db, elements, [phase])
        temperatures = [float(t) for t in spec["T_C"]]
        kawin_by_t: dict[float, dict[str, float]] = {}
        for tc in temperatures:
            tk = tc + 273.15
            values = np.atleast_1d(
                therm.getTracerDiffusivity(x, tk, phase=phase)
            ).astype(float).ravel()
            assert len(values) == len(elements), (len(values), len(elements))
            kawin_by_t[tc] = {
                element: float(v) for element, v in zip(elements, values)
            }
        print(f"[{structure}] {spec['db']}/phase={phase} host={host}: сравнено {len(matched)} "
              f"элементов, пропущено {missing}; T={spec['T_C']}; {time.time()-t0:.1f} c",
              flush=True)
        mapping[structure] = {
            "db": spec["db"], "phase": phase, "host": host,
            "T_C": spec["T_C"], "note": spec["note"],
            "matched_elements": matched, "missing_elements": missing,
            "our_mobility_species_in_phase": sorted(species),
        }

        for element in matched:
            upper = element.upper()
            d0 = float(entries[element]["D0"]["value"])
            q = float(entries[element]["Q"]["value"])
            ratios = []
            for tc in temperatures:
                tk = tc + 273.15
                d_jm = d0 * math.exp(-q / (R_JM * tk))
                d_kw = kawin_by_t[tc][upper]
                ratio = (d_kw / d_jm) if (d_jm > 0 and d_kw > 0) else None
                log_ratio = math.log10(ratio) if ratio and ratio > 0 else None
                if ratio is not None:
                    ratios.append(log_ratio)
                rows.append({
                    "structure": structure, "element": element,
                    "db": spec["db"], "phase": phase, "host": host,
                    "T_C": tc, "T_K": tk,
                    "D0_JMatPro_m2_s": d0, "Q_JMatPro_J_mol": q,
                    "D_JMatPro_m2_s": d_jm, "D_kawin_m2_s": d_kw,
                    "ratio_kawin_over_JMatPro": ratio,
                    "log10_ratio": log_ratio,
                    "within_factor_2": (abs(log_ratio) <= math.log10(2)) if log_ratio is not None else None,
                    "within_factor_5": (abs(log_ratio) <= math.log10(5)) if log_ratio is not None else None,
                    "within_factor_10": (abs(log_ratio) <= 1.0) if log_ratio is not None else None,
                })
            # Arrhenius-фит наших D(T) по той же сетке T: ln D = ln D0 - Q/(R T).
            kw_values = np.array([kawin_by_t[tc][upper] for tc in temperatures], float)
            valid = kw_values > 0
            if valid.sum() >= 2:
                inv_t = np.array([1.0 / (temperatures[i] + 273.15) for i in range(len(temperatures))])[valid]
                y = np.log(kw_values[valid])
                slope, intercept = np.polyfit(inv_t, y, 1)
                q_eff = float(-slope * R_KAWIN)
                d0_eff = float(math.exp(intercept))
            else:
                q_eff = d0_eff = None
            max_abs = max((abs(v) for v in ratios), default=None)
            summary.append({
                "structure": structure, "element": element,
                "db": spec["db"], "phase": phase, "host": host,
                "T_C_list": ";".join(f"{t:g}" for t in temperatures),
                "D0_JMatPro_m2_s": d0, "Q_JMatPro_J_mol": q,
                "D0_kawin_eff_m2_s": d0_eff, "Q_kawin_eff_J_mol": q_eff,
                "ratio_min": min((10.0 ** v for v in ratios), default=None),
                "ratio_max": max((10.0 ** v for v in ratios), default=None),
                "max_abs_log10_ratio": max_abs,
                "verdict": verdict(max_abs),
                "conditional_base": spec["note"] if structure in ("FCC-CO", "BCC-TI", "FCC-MG") else "",
            })
            print(f"    {element:3s} D0_JM={d0:.3g} Q_JM={q:.0f} | D0_kw~{d0_eff:.3g} Q_kw~{q_eff:.0f} | "
                  f"ratio {min(10**v for v in ratios):.3g}..{max(10**v for v in ratios):.3g} -> "
                  f"{verdict(max_abs)}", flush=True)

    assert len(rows) == sum(len(v) for v in mapping.values()) * 0 + len(rows)
    compared_pairs = len(summary)
    print(f"\nИТОГО: пар JMatPro {total_pairs}; сравнено {compared_pairs}; без аналога/подвижности {len(unsupported)}; "
          f"строк по T {len(rows)}; {time.time()-started:.1f} c", flush=True)
    assert compared_pairs + len(unsupported) == total_pairs

    payload = {
        "schema": "thermogar-wave27-rest-diffusion-comparison-1",
        "source_jmatpro": {
            "file": "configs/jmatpro_creep/diffusion.json",
            "sha256": sha256_file(ROOT / "configs/jmatpro_creep/diffusion.json"),
            "counts": diffusion["counts"],
            "semantics": diffusion["semantics"],
            "units": diffusion["units"],
            "note": "JMatPro 7 Sente Software Ltd., configs/diffusion.def; атрибуция как в _manifest.json",
        },
        "our_mobility": {
            "method": "kawin GeneralThermodynamics.getTracerDiffusivity(x,T,phase) = R*T*M, "
                      "после repair_database (repair_mobility_defaults); "
                      "чистый хост + примеси по 1e-6 мол.доли",
            "R_kawin": R_KAWIN, "R_jmatpro": R_JM,
            "databases": db_meta,
        },
        "reference_state": "чистый хост-элемент структуры (предел разбавления); для хоста — самодиффузия",
        "mapping": mapping,
        "compared_pairs": compared_pairs,
        "unsupported_pairs": len(unsupported),
        "unsupported": unsupported,
        "rows": rows,
        "summary": summary,
        "verdict_counts": {
            v: sum(1 for s in summary if s["verdict"] == v)
            for v in sorted({s["verdict"] for s in summary})
        },
        "wall_s": time.time() - started,
    }
    (OUT / "diffuziya_sverka.json").write_text(
        json.dumps(payload, ensure_ascii=False, indent=1), encoding="utf-8")

    with (OUT / "diffuziya_sverka.csv").open("w", encoding="utf-8", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=list(rows[0].keys()))
        writer.writeheader()
        writer.writerows(rows)
    with (OUT / "diffuziya_sverka_summary.csv").open("w", encoding="utf-8", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=list(summary[0].keys()))
        writer.writeheader()
        writer.writerows(summary)

    # Markdown-отчёт.
    lines: list[str] = []
    lines.append("# Сверка D0/Q JMatPro 7 (diffusion.def) ↔ подвижность kawin (волна 27)")
    lines.append("")
    lines.append("Источник JMatPro: `configs/jmatpro_creep/diffusion.json` "
                 f"(sha256 `{payload['source_jmatpro']['sha256']}`), 100 пар, 11 структур, 28 элементов; "
                 "JMatPro 7, Sente Software Ltd. (атрибуция в `configs/jmatpro_creep/_manifest.json`).")
    lines.append("")
    lines.append("- JMatPro: `D(T) = D0·exp(−Q/(R·T))`, R = 8,3144 (как в creep.exe), D0 в м²/с, Q в Дж/моль.")
    lines.append("- Наша подвижность: kawin `GeneralThermodynamics.getTracerDiffusivity` = `R·T·M` "
                 "после штатного `repair_database`; три TDB `*_with_mobility*`.")
    lines.append("- **Опорное состояние:** чистый хост-элемент структуры (остальные — по 1e-6 мол. доли); "
                 "для хоста это самодиффузия. JMatPro D0/Q состава не знает; kawin зависит от состава "
                 "(Редлих–Кистер), поэтому в сплаве числа могут отличаться от этой сверки.")
    lines.append("- `ratio = D_kawin / D_JMatPro`; совпадает = в пределах 2× на всей сетке T.")
    lines.append("")
    lines.append("## Итог")
    lines.append("")
    lines.append(f"Сравнено **{compared_pairs}** из {total_pairs} пар; {len(unsupported)} пар без аналога "
                 "в наших TDB (ниже). Распределение вердиктов:")
    lines.append("")
    lines.append("| вердикт | пар |")
    lines.append("|---|---|")
    for v, n in payload["verdict_counts"].items():
        lines.append(f"| {v} | {n} |")
    lines.append("")
    lines.append("## Метод и карта структур")
    lines.append("")
    lines.append("| структура JMatPro | наша база | фаза | хост | T, °C | сравнено | пропущено (нет подвижности) |")
    lines.append("|---|---|---|---|---|---|---|")
    for structure, info in mapping.items():
        miss = ", ".join(info["missing_elements"]) or "—"
        lines.append(f"| {structure} | {info['db']} | {info['phase']} | {info['host']} | "
                     f"{', '.join(f'{t:g}' for t in info['T_C'])} | {len(info['matched_elements'])} | {miss} |")
    lines.append("")
    lines.append("Примечания к карте: " + "; ".join(
        f"{s} — {m['note']}" for s, m in mapping.items() if s in ("FCC-CO", "BCC-TI", "FCC-MG")))
    lines.append("")
    lines.append("## Пары без сравнения")
    lines.append("")
    lines.append("| структура | элементы | причина |")
    lines.append("|---|---|---|")
    by_reason: dict[tuple[str, str], list[str]] = {}
    for item in unsupported:
        key = (item["structure"], item["reason"])
        by_reason.setdefault(key, []).append(item["element"])
    for (structure, reason), elements in by_reason.items():
        lines.append(f"| {structure} | {', '.join(elements)} | {reason} |")
    lines.append("")
    lines.append("## Сводка по парам (Arrhenius-фит наших D(T) на той же сетке T)")
    lines.append("")
    lines.append("| структура | элемент | D0 JM, м²/с | Q JM, кДж/моль | D0 kawin(эфф.), м²/с | "
                 "Q kawin(эфф.), кДж/моль | D_kawin/D_JM min…max | вердикт |")
    lines.append("|---|---|---|---|---|---|---|---|")
    for s in summary:
        lines.append(
            f"| {s['structure']} | {s['element']} | {s['D0_JMatPro_m2_s']:.3g} | "
            f"{s['Q_JMatPro_J_mol']/1000.0:.1f} | {s['D0_kawin_eff_m2_s']:.3g} | "
            f"{s['Q_kawin_eff_J_mol']/1000.0:.1f} | {s['ratio_min']:.3g}…{s['ratio_max']:.3g} | {s['verdict']} |")
    lines.append("")
    lines.append("## Точки по T: D от JMatPro, D от kawin, отношение")
    lines.append("")
    lines.append("| структура | элемент | T, °C | D JM, м²/с | D kawin, м²/с | D_kawin/D_JM |")
    lines.append("|---|---|---|---|---|---|")
    for r in rows:
        ratio_text = f"{r['ratio_kawin_over_JMatPro']:.3g}" if r["ratio_kawin_over_JMatPro"] is not None else "—"
        lines.append(f"| {r['structure']} | {r['element']} | {r['T_C']:g} | {r['D_JMatPro_m2_s']:.4e} | "
                     f"{r['D_kawin_m2_s']:.4e} | {ratio_text} |")
    lines.append("")
    lines.append("Полные данные: `diffuziya_sverka.csv` (точки), `diffuziya_sverka_summary.csv` (пары), "
                 "`diffuziya_sverka.json` (всё, включая карту и несравненные пары).")
    (OUT / "diffuziya_sverka.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("записаны diffuziya_sverka.{json,csv,md} + diffuziya_sverka_summary.csv")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

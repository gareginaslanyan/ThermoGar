"""24-А, шаг 3: структурные наблюдения по трём базам и сверка с паспортами.

Считает по каждой базе: пары «порядок/беспорядок» из ``model_hints``, число
фаз с реципрокными параметрами, исключённые паспортом фазы и — отдельно для
стали — подтверждение патча по непатченному двойнику: в поставляемом файле
реципрокный параметр ``C15_LAVES`` выключен, в диагностическом он есть.

Запуск:

    python results/wave24_a/issues_zamer.py
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_database_catalog as catalog  # noqa: E402
import thermogar_database_issues as issues  # noqa: E402

DIAGNOSTIC_TWIN = "databases/diagnostic/fe/mc_fe_v2062_unpatched_with_mobility.thermogar.tdb"
# Наборы компонентов — свои для каждой базы: проверка пар зависит от того,
# какие элементы активны, поэтому чужой набор ничего не значит.
COMPONENT_SETS: dict[str, list[tuple[str, list[str]]]] = {
    "ni": [
        ("Ni–Cr–Al с углеродом", ["NI", "CR", "AL", "C"]),
        ("Ni–Cr–Al без углерода", ["NI", "CR", "AL"]),
    ],
    "al": [
        ("Al–Cu–Mg", ["AL", "CU", "MG"]),
        ("Al–Cu–Mg–Si", ["AL", "CU", "MG", "SI"]),
    ],
    "fe": [
        ("Fe–Cr–C", ["FE", "CR", "C"]),
        ("Fe–Cr", ["FE", "CR"]),
    ],
}


def main() -> int:
    from pycalphad import Database

    passports = catalog.load_catalog(ROOT)
    lines: list[str] = []
    summary: dict[str, object] = {}
    for key, passport in passports.items():
        report = issues.database_issues(passport, ROOT)
        summary[key] = report
        lines.append(f"--- {key}")
        lines.append(f"пар порядок/беспорядок: {len(report['pairs'])} — {report['pairs']}")
        lines.append(f"фаз с реципрокными параметрами: {report['reciprocal_count']}")
        lines.append(f"исключено паспортом: {report['excluded_phases'] or 'нет'}; "
                     f"видно в базе: {report['excluded_present_in_base'] or 'нет'}")
        lines.append(f"патчи паспорта: {report['patches'] or 'нет'}")
        database = Database.from_file(ROOT / passport.relative_path)
        for label, components in COMPONENT_SETS.get(key, []):
            broken = issues.broken_pairs(database, components)
            verdict = sorted(broken) if broken else "строится"
            lines.append(f"  набор «{label}» ({', '.join(components)}): {verdict}")
        lines.append("")

    twin = ROOT / DIAGNOSTIC_TWIN
    confirmation: dict[str, object] = {}
    if twin.is_file():
        text = twin.read_text(encoding="utf-8-sig", errors="replace")
        counts = issues.reciprocal_parameters(text)
        confirmation = {
            "twin": DIAGNOSTIC_TWIN,
            "c15_laves_reciprocal": counts.get("C15_LAVES", 0),
            "shipped_c15_laves_reciprocal": summary["fe"]["reciprocal_count"] and
            issues.reciprocal_parameters(
                (ROOT / passports["fe"].relative_path).read_text(
                    encoding="utf-8-sig", errors="replace"
                )
            ).get("C15_LAVES", 0),
        }
        lines.append("--- подтверждение патча стали по непатченному двойнику")
        lines.append(f"двойник: {DIAGNOSTIC_TWIN}")
        lines.append(f"реципрокных у C15_LAVES в двойнике: {confirmation['c15_laves_reciprocal']}; "
                     f"в поставляемом файле: {confirmation['shipped_c15_laves_reciprocal']}")
        summary["patch_confirmation"] = confirmation

    (HERE / "issues_zamer.txt").write_text("\n".join(lines), encoding="utf-8")
    (HERE / "issues_zamer.json").write_text(
        json.dumps(summary, ensure_ascii=False, indent=2, default=str), encoding="utf-8"
    )
    for key, report in summary.items():
        if key == "patch_confirmation" or not isinstance(report, dict):
            continue
        print(f"{key}: пар {len(report['pairs'])}, реципрокных фаз {report['reciprocal_count']}, "
              f"исключено {len(report['excluded_phases'])}, видно в базе "
              f"{report['excluded_present_in_base'] or 'нет'}")
    if confirmation:
        print(f"C15_LAVES в двойнике: {confirmation['c15_laves_reciprocal']}, "
              f"в поставке: {confirmation['shipped_c15_laves_reciprocal']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

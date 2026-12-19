"""28-А: проверка привязки новой базы через проверяемый загрузчик.

Проверяет, что ``bind_selected_database`` (тот же путь, что у боковой панели
приложения) привязывает новую JMatPro-базу и собирает её фазовую политику без
KeyError по подписи. Без расчёта равновесия.
"""

from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "app"))

import thermogar_verified_loaders as vl  # noqa: E402
from thermogar_app_common import _verified_tdb_declared_phases  # noqa: E402


class _Paths:
    pass


def main() -> int:
    catalog = vl.ArtifactCatalog.from_policy(
        ROOT,
        vl.canonical_release_manifest(),
        phase_provider=_verified_tdb_declared_phases,
    )
    for key in ("jm_al", "jm_ni", "jm_fe"):
        context = vl.bind_selected_database(
            {"database_key": key, "include_physical_pdb": False},
            catalog,
            _Paths(),
        )
        print(
            f"{key}: label={context.display_label!r} "
            f"phases={len(context.phase_policy.eligible_phases)} "
            f"patch_id={context.patch_id} profile_key={context.profile_key}"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

"""Прямые тайминги по секциям первого прогона (без AppTest).

Измеряет, во что обходится первый (холодный) прогон по секциям, в одном
процессе, стенными часами:

1. импорт pycalphad;
2. ``catalog.overview(project_root, None)`` целиком — ровно то, что раздел
   «Базы» вызывает на первом рендере (загружает ВСЕ 14 баз через
   ``Database.from_file`` без дискового кэша);
3. разбор каждой из 14 баз ``Database.from_file`` по отдельности — чтобы видно
   было, какие базы (jm_*) дороже всего.

Запуск:
    D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe -B -X utf8 ^
        results\\wave36_x\\profile_sections.py
"""

from __future__ import annotations

import os
import sys
import time
from pathlib import Path

WORKTREE = Path(__file__).resolve().parent.parent.parent
APP = WORKTREE / "app"
sys.path.insert(0, str(APP))

os.environ["PYTHONHASHSEED"] = "0"


def _tick(label: str) -> float:
    print(f"[{time.strftime('%H:%M:%S')}] {label}", flush=True)
    return time.monotonic()


def main() -> None:
    t_import_start = _tick("import pycalphad ...")
    from pycalphad import Database  # noqa: E402
    t_import = time.monotonic() - t_import_start
    print(f"  import pycalphad: {t_import:.2f} s\n", flush=True)

    import thermogar_database_catalog as catalog  # noqa: E402

    # 1. Разбор каждой базы по отдельности (то, что делает overview).
    passports = catalog.load_catalog(WORKTREE)
    print("parse each database (Database.from_file):", flush=True)
    per_db: list[tuple[str, float]] = []
    for key, passport in passports.items():
        path = catalog.database_path(passport, WORKTREE)
        start = time.monotonic()
        Database.from_file(str(path))
        elapsed = time.monotonic() - start
        per_db.append((key, elapsed))
        print(f"  {key:10s} {path.name:30s} {elapsed:6.2f} s", flush=True)
    total_parse = sum(e for _k, e in per_db)
    print(f"  SUM Database.from_file (14 баз): {total_parse:.2f} s\n", flush=True)

    # 2. catalog.overview целиком (свежий вызов: lru_cache ещё не тёплый для
    #    этого корня? load_catalog уже тёплый, но _overview_for_root — нет).
    start = time.monotonic()
    items = catalog.overview(WORKTREE, None)
    elapsed = time.monotonic() - start
    print(f"catalog.overview(14 баз): {elapsed:.2f} s, items={len(items)}\n", flush=True)

    summary = [
        f"import_pycalphad_s: {t_import:.2f}",
        f"sum_database_from_file_14_s: {total_parse:.2f}",
        f"catalog_overview_14_s: {elapsed:.2f}",
    ]
    (WORKTREE / "results" / "wave36_x" / "profile_sections.txt").write_text(
        "\n".join(summary) + "\n\nper_db:\n" +
        "\n".join(f"  {k}: {e:.2f}" for k, e in per_db) + "\n",
        encoding="utf-8",
    )
    print("done", flush=True)


if __name__ == "__main__":
    main()

"""BL-3: счётчик фаз в отчётах конвертации стали → 132, переподпись закреплений.

Отчёт конвертации ``mc_fe_v2062_with_mobility.thermogar.tdb.json`` (и такой же
диагностический, непропатченный) записал ``thermodynamic_phase_count`` = 136.
Число 136 — счёт построчным поиском ``^PHASE`` по всему файлу, который задевал
ещё и записи библиографии; правильный счёт (метод ``declared_phases`` из
``scripts/thermogar_merge_matcalc_ddb_v3.py``: только активные ``PHASE`` до
``LIST_OF_REFERENCES``, уникальные имена) — 132. Это зафиксировано в
``*.phase_count.json`` (поле ``superseded_count`` = 136), но сам отчёт не
переписывался, потому что его SHA-256 и размер закреплены в контракте
NE03/NE04 как release-blocking drift.

Скрипт правит только поле счётчика в двух отчётах и переподписывает то, что на
них закреплено:

* ``configs/ne03_wave2b_database_profiles.json`` — sha256 и размер отчётов в
  двух профилях семьи fe, плюс блок ``report_observation`` (drift 4 → 0,
  release_blocking true → false, reported 136 → 132, статус — как у ni и al);
* ``configs/ne04_fe_diagnostic_domain_v4.json`` — sha256 и размер отчёта;
* ``databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.phase_count.json``
  — ``conversion_report_phase_count`` 136 → 132, ``is_stale`` true → false,
  причина устаревания переписана.

Запуск:

    python results/bl3_fix/popravka.py [--proverit]
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

REPORTS = (
    "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb.json",
    "databases/diagnostic/fe/mc_fe_v2062_unpatched_with_mobility.thermogar.tdb.json",
)
NE03 = "configs/ne03_wave2b_database_profiles.json"
NE04 = "configs/ne04_fe_diagnostic_domain_v4.json"
NOTE = "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.phase_count.json"

BAD_COUNT = 136
GOOD_COUNT = 132
CONSISTENT_STATUS = "PINNED_LEGACY_ABSOLUTE_PATHS_PHASE_COUNT_CONSISTENT"
STALE_REASON_OLD = (
    "The report SHA-256 and byte size are pinned by the runtime loaders and by the "
    "ne03/ne04 config domains. Re-signing the report cascades into files outside one "
    "wave's ownership, so the stale field is documented here instead of rewritten."
)
STALE_REASON_NEW = (
    "Corrected 07.12.2026 (BL-3): the report now carries 132, the count this note "
    "computes; its SHA-256 and byte size are re-pinned in the ne03 and ne04 config "
    "domains. The report still embeds legacy absolute paths (/Volumes/Disk/...)."
)


def read(relative: str) -> str:
    return (ROOT / relative).read_text(encoding="utf-8")


def write(relative: str, text: str) -> None:
    (ROOT / relative).write_bytes(text.encode("utf-8"))


def replace_once(text: str, old: str, new: str, where: str) -> str:
    count = text.count(old)
    if count != 1:
        raise SystemExit(f"{where}: ожидалось одно вхождение, найдено {count}: {old[:80]!r}")
    return text.replace(old, new)


def digest(relative: str) -> tuple[str, int]:
    data = (ROOT / relative).read_bytes()
    return hashlib.sha256(data).hexdigest(), len(data)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--proverit", action="store_true",
                        help="только проверить, что всё уже сходится")
    args = parser.parse_args()

    if args.proverit:
        problems = []
        for relative in REPORTS:
            data = json.loads(read(relative))
            if data.get("thermodynamic_phase_count") != GOOD_COUNT:
                problems.append(f"{relative}: {data.get('thermodynamic_phase_count')}")
        ne03 = read(NE03)
        for relative in REPORTS:
            sha, size = digest(relative)
            if sha not in ne03:
                problems.append(f"{relative}: sha256 не закреплён в ne03 ({sha})")
        print("расхождений нет" if not problems else "\n".join(problems))
        return 0 if not problems else 1

    old_pins: dict[str, tuple[str, int]] = {}
    for relative in REPORTS:
        old_pins[relative] = digest(relative)
        text = read(relative)
        text = replace_once(text, f'"thermodynamic_phase_count": {BAD_COUNT}',
                            f'"thermodynamic_phase_count": {GOOD_COUNT}', relative)
        write(relative, text)
        json.loads(read(relative))  # структура осталась разбираемой
    new_pins = {relative: digest(relative) for relative in REPORTS}

    # ne03: закрепления отчётов и блоки наблюдения
    ne03 = read(NE03)
    for relative in REPORTS:
        old_sha, old_size = old_pins[relative]
        new_sha, new_size = new_pins[relative]
        ne03 = replace_once(
            ne03,
            f'"path":"{relative}","sha256":"{old_sha}","size_bytes":{old_size}',
            f'"path":"{relative}","sha256":"{new_sha}","size_bytes":{new_size}',
            f"{NE03}: закрепление {relative}",
        )
    observation_old = (
        f'"phase_count_drift":{BAD_COUNT - GOOD_COUNT},"release_blocking":true,'
        f'"reported_phase_count":{BAD_COUNT},"runtime_phase_count":{GOOD_COUNT},'
        '"status":"PINNED_FE_REPORT_COUNT_AND_PATH_DRIFT_INTERNAL_ONLY"'
    )
    observation_new = (
        '"phase_count_drift":0,"release_blocking":false,'
        f'"reported_phase_count":{GOOD_COUNT},"runtime_phase_count":{GOOD_COUNT},'
        f'"status":"{CONSISTENT_STATUS}"'
    )
    if ne03.count(observation_old) != 2:
        raise SystemExit(f"{NE03}: ожидалось два блока наблюдения fe, "
                         f"найдено {ne03.count(observation_old)}")
    ne03 = ne03.replace(observation_old, observation_new)
    write(NE03, ne03)
    json.loads(read(NE03))

    # ne04: закрепление отчёта патча
    ne04 = read(NE04)
    relative = REPORTS[0]
    old_sha, old_size = old_pins[relative]
    new_sha, new_size = new_pins[relative]
    ne04 = replace_once(
        ne04,
        f'"relative_path": "{relative}",\n        "sha256": "{old_sha}",\n        "bytes": {old_size}',
        f'"relative_path": "{relative}",\n        "sha256": "{new_sha}",\n        "bytes": {new_size}',
        f"{NE04}: закрепление {relative}",
    )
    write(NE04, ne04)
    json.loads(read(NE04))

    # записка о счётчике
    note = read(NOTE)
    note = replace_once(note, f'"conversion_report_phase_count": {BAD_COUNT}',
                        f'"conversion_report_phase_count": {GOOD_COUNT}', NOTE)
    note = replace_once(note, '"conversion_report_is_stale": true',
                        '"conversion_report_is_stale": false', NOTE)
    note = replace_once(note, f'"{STALE_REASON_OLD}"', f'"{STALE_REASON_NEW}"', NOTE)
    write(NOTE, note)
    json.loads(read(NOTE))

    print("отчёты:", *(f"{relative}: {old_pins[relative]} -> {new_pins[relative]}"
                      for relative in REPORTS), sep="\n  ")
    print(f"ne03, ne04 и записка переподписаны; статус наблюдения — {CONSISTENT_STATUS}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

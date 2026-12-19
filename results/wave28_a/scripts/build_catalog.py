"""28-А: сгенерировать 11 паспортов JMatPro в ``configs/databases/``.

Читает ``databases/jmatpro/<Sys>.tdb`` (sha256, размер, элементы без ``VA``) и
записывает ``configs/databases/jm_<id>.json`` по схеме
``THERMOGAR-DATABASE-PASSPORT-1``. Статичные поля (порядок, подпись, умолчания)
заданы таблицей ниже; числа в паспорте — из файла, а не из манифеста.

Запуск (из корня дерева):

    PYTHONHASHSEED=0 python -B -X utf8 results/wave28_a/scripts/build_catalog.py
"""

from __future__ import annotations

import hashlib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent.parent
JMATPRO = ROOT / "databases" / "jmatpro"
CATALOG = ROOT / "configs" / "databases"

ELEMENT_RE = re.compile(r"^ELEMENT\s+([A-Z][A-Z0-9]*)\s+SER\s", re.M)

SCHEMA = "THERMOGAR-DATABASE-PASSPORT-1"
LICENSE = {"name": "JMatPro 7 attribution", "relative_path": "licenses/jmatpro-attribution.txt"}

# id -> (system, order, label, balance, units, temperature, t_min, t_max, t_step)
# Префикс ``jm_`` — не пересекается с ni/al/fe; ``order`` — после трёх
# существующих баз (4..14). Подписи — черновики без слова «JMatPro» (интерфейс
# чистый); атрибуция — в руководстве пользователя, не в подписи.
BASES: dict[str, tuple[str, int, str, str, str, float, float, float, float]] = {
    "jm_fe": ("Fe", 4, "Железо и сплавы — база Fe", "FE", "wt", 700.0, 500.0, 900.0, 100.0),
    "jm_ss": ("ss", 5, "Нержавеющие стали — база ss", "FE", "wt", 700.0, 500.0, 900.0, 100.0),
    "jm_gs": ("gs", 6, "Углеродистые стали — база gs", "FE", "wt", 700.0, 500.0, 900.0, 100.0),
    "jm_ci": ("ci", 7, "Чугуны — база ci", "FE", "wt", 700.0, 500.0, 900.0, 100.0),
    "jm_ni": ("Ni", 8, "Никелевые сплавы — база Ni", "NI", "at", 700.0, 500.0, 1200.0, 25.0),
    "jm_al": ("Al", 9, "Алюминиевые сплавы — база Al", "AL", "at", 500.0, 200.0, 700.0, 25.0),
    "jm_mg": ("Mg", 10, "Магниевые сплавы — база Mg", "MG", "at", 400.0, 200.0, 650.0, 25.0),
    "jm_ti": ("Ti", 11, "Титановые сплавы — база Ti", "TI", "wt", 700.0, 500.0, 1200.0, 25.0),
    "jm_zr": ("Zr", 12, "Циркониевые сплавы — база Zr", "ZR", "wt", 700.0, 500.0, 1200.0, 25.0),
    "jm_co": ("Co", 13, "Кобальтовые сплавы — база Co", "CO", "at", 700.0, 500.0, 1200.0, 25.0),
    "jm_solder": ("Solder", 14, "Припои — база Solder", "SN", "wt", 250.0, 100.0, 350.0, 25.0),
}

RESTRICTIONS = [
    "Без mobility: база содержит только G / L / TC / BMAGN, подвижность не конвертировалась (диффузия и кинетика недоступны).",
    "H298 и S298 отсутствуют в исходных данных и положены нулями; на расчёт равновесий это не влияет.",
    "Данные JMatPro 7 разрешены владельцем 16.12.2026; атрибуция — в руководстве пользователя, не в интерфейсе.",
]


def _passport(identifier: str, system: str, order: int, label: str) -> dict:
    path = JMATPRO / f"{system}.tdb"
    data = path.read_bytes()
    text = data.decode("utf-8")
    elements = sorted(set(ELEMENT_RE.findall(text)))
    return {
        "schema_version": SCHEMA,
        "id": identifier,
        "order": order,
        "label": label,
        "database_filename": f"{system}.tdb",
        "relative_path": f"databases/jmatpro/{system}.tdb",
        "sha256": hashlib.sha256(data).hexdigest(),
        "size_bytes": len(data),
        "elements": elements,
        "licenses": [LICENSE],
        "provenance": {
            "upstream": "JMatPro 7 (Sente Software)",
            "version": "7",
            "converted_by": "tools/hser_to_tdb.py",
            "note": "Разрешено владельцем 16.12.2026; атрибуция — в руководстве пользователя, не в интерфейсе",
        },
        "restrictions": list(RESTRICTIONS),
        "patches": [],
        "excluded_phases": [],
    }


def main() -> None:
    written: list[str] = []
    for identifier, (system, order, label, *_rest) in BASES.items():
        payload = _passport(identifier, system, order, label)
        target = CATALOG / f"{identifier}.json"
        target.write_text(
            json.dumps(payload, ensure_ascii=False, indent=2) + "\n",
            encoding="utf-8",
        )
        written.append(
            f"{identifier:10s} {system:8s} order={order:2d} "
            f"elems={len(payload['elements']):2d} "
            f"sha256={payload['sha256']} bytes={payload['size_bytes']}"
        )
    print("\n".join(written))


if __name__ == "__main__":
    sys.exit(main())

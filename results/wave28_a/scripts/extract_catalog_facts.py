"""28-А: извлечь факты каталога из 11 TDB JMatPro для построения паспортов.

Читает каждый ``databases/jmatpro/<Sys>.tdb``, извлекает:
* sha256 и size_bytes из байтов файла (не из манифеста — паспорт должен
  сходиться с файлом);
* элементы из строк ``ELEMENT <SYM> SER`` (без вакансии ``VA``);
* имена фаз из строк ``PHASE <NAME> %``.
Выводит JSON, который затем читает ``build_catalog.py``. Ничего не меняет.
"""

from __future__ import annotations

import hashlib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent.parent
JMATPRO = ROOT / "databases" / "jmatpro"

ELEMENT_RE = re.compile(r"^ELEMENT\s+([A-Z][A-Z0-9]*)\s+SER\s", re.M)
PHASE_RE = re.compile(r"^PHASE\s+([A-Z0-9_]+)\s", re.M)

SYSTEMS = ["Al", "ci", "Co", "Fe", "gs", "Mg", "Ni", "Solder", "ss", "Ti", "Zr"]


def main() -> None:
    facts: dict[str, dict] = {}
    for system in SYSTEMS:
        path = JMATPRO / f"{system}.tdb"
        data = path.read_bytes()
        text = data.decode("utf-8")
        elements = sorted(set(ELEMENT_RE.findall(text)))
        phases = PHASE_RE.findall(text)
        facts[system] = {
            "system": system,
            "sha256": hashlib.sha256(data).hexdigest(),
            "size_bytes": len(data),
            "elements": elements,
            "elements_count": len(elements),
            "phases": phases,
            "phases_count": len(phases),
        }
    payload = json.dumps(facts, ensure_ascii=False, indent=2, sort_keys=True)
    out = Path(__file__).resolve().parent.parent / "catalog_facts.json"
    out.write_text(payload + "\n", encoding="utf-8")
    for system in SYSTEMS:
        item = facts[system]
        print(
            f"{system:8s} elems={item['elements_count']:2d} "
            f"phases={item['phases_count']:2d} "
            f"bytes={item['size_bytes']:8d} "
            f"sha256={item['sha256']} "
            f"elems={','.join(item['elements'])}"
        )


if __name__ == "__main__":
    sys.exit(main())

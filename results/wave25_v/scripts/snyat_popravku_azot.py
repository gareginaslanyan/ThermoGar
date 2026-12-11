"""Снять поправку по азоту с ветки до сверки PDF (решение мастера 11.12.2026).

Запись `n-solid-solution` вынимается из файла поправок целиком и кладётся в
`results/wave25_v/popravka_n_gotovaya.json` — готовой к возврату одной вставкой.
После снятия файл поправок обязан совпасть байт в байт с состоянием `main`
(sha256 eb3b5e5b…), это и проверяется.
"""

from __future__ import annotations

import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"
OUT = ROOT / "results/wave25_v/popravka_n_gotovaya.json"
EXPECTED_SHA = "eb3b5e5b573530bbc869115205ee7cd671bc73df215bc196c7ecdbea26d03fa7"

text = OVERRIDES.read_text(encoding="utf-8")
document = json.loads(text)
entry = next(item for item in document["overrides"]
             if item["id"] == "n-solid-solution")

start_marker = '    {\n      "id": "n-solid-solution",'
start = text.index(start_marker)
# Запятая перед объектом относится к предыдущей записи.
comma = text.rindex(",", 0, start)
end_marker = "\n    }\n  ],"
end = text.index(end_marker, start) + len("\n    }")
new_text = text[:comma] + text[end:]

check = json.loads(new_text)
assert [item["id"] for item in check["overrides"]] == ["cr-thermal-expansion"]

OUT.write_text(json.dumps(entry, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
data = new_text.encode("utf-8")
OVERRIDES.write_bytes(data)
sha = hashlib.sha256(data).hexdigest()
print("новый sha256 файла поправок:", sha)
print("совпал с main:", sha == EXPECTED_SHA)
print("запись сохранена:", OUT, len(OUT.read_bytes()), "байт")

"""Вернуть поправку по азоту с исправленной ссылкой (PDF сверен 11.12.2026).

Значение подтверждено по тексту статьи: подпись таблицы 3 на с. 4155 (колонцифра)
статьи Akhlaghi et al., Philosophical Magazine 95 (2015) 4143-4160; там же
сказано, что величина выведена в первоисточнике [61] — Ferguson, Jack,
Proceedings of Heat Treatment '81 (1983), p. 158, у которого DOI нет.

Скрипт: правит запись `n-solid-solution` в `popravka_n_gotovaya.json` и
вставляет её в файл поправок последней.
"""

from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
READY = ROOT / "results/wave25_v/popravka_n_gotovaya.json"
OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"

entry = json.loads(READY.read_text(encoding="utf-8"))
assert entry["id"] == "n-solid-solution"

source = entry["source"]
source["оценка"]["что взято"] = (
    "текст подписи таблицы 3, с. 4155 по колонцифре (не ячейка таблицы): "
    "«the partial molar volume of nitrogen in iron (V̄N) was deduced from the "
    "expansion of the ferrite lattice due to nitrogen dissolution [61] as "
    "5.12 cm3/mol»"
)
source["оценка"]["страница"] = "4155 (колонцифра), статья 4143-4160"
source["оценка"].pop("вторая величина той же таблицы", None)
source["оценка"]["вторая величина там же"] = (
    "V̄(N) в никеле = 6,73 см³/моль — не используется: покрываемая фаза "
    "BCC_DISL железная"
)
source["первоисточник"] = (
    "P. Ferguson, K.H. Jack, «Quenched-aging and Strain-aging of Nitrogen-Ferrite», "
    "Proceedings of Heat Treatment '81, The Metals Society, London, 1983, p. 158 — "
    "ссылка [61] самой статьи, откуда величина выведена. DOI у трудов конференции "
    "нет, в сети не находится; значение приведено в открытой статье 2015 года."
)
source["проверка"] = (
    "PDF получен владельцем 11.12.2026 (19 страниц), текст сверен дословно: "
    "results/wave25_v/istochniki/akhlaghi2015.pdf, с. 4155. Подпись таблицы 3 "
    "описывает величины, использованные в расчёте, — там и стоит 5,12 см³/моль; "
    "в самих ячейках таблицы другие числа."
)

entry["status_note"] = (
    "Заполнено в волне 25-В (BL-50) и подтверждено по PDF 11.12.2026. В физической "
    "базе азота нет вовсе: ни DP-записи, ни D0-функции, ни DT-функции. Поэтому любая "
    "фаза, в которой равновесие ставит азот, выпадала из покрытия целиком: у 316L так "
    "пропадала фаза BCC_DISL (0,57 мол.%), и плотность сплава не выводилась. Правка "
    "заводит функцию плотности азота в твёрдом растворе; число взято из парциального "
    "молярного объёма азота в феррите по статье 2015 года, а не из плотности сплава и "
    "не подгонкой."
)

entry["evidence"] = [item for item in entry["evidence"]]
entry["evidence"].append(
    "Сверка по PDF 11.12.2026: Akhlaghi et al., Philosophical Magazine 95 (2015), "
    "с. 4155 — «…the partial molar volume of nitrogen in iron (V̄N) was deduced from "
    "the expansion of the ferrite lattice due to nitrogen dissolution [61] as "
    "5.12 cm3/mol». Первоисточник [61] — Ferguson, Jack, Heat Treatment '81 (1983), "
    "p. 158, DOI нет."
)

entry["user_message"] = (
    "Плотность азота в твёрдом растворе — поправка проекта ThermoGar, а не данные "
    "физической базы: в базе азота нет. Взято из статьи (Philosophical Magazine 95 "
    "(2015) 4143–4160, doi:10.1080/14786435.2015.1115906, с. 4155): парциальный "
    "молярный объём азота в феррите 5,12 см³/моль, то есть плотность 2735,7 кг/м³ "
    "(первоисточник — Ferguson, Jack, Heat Treatment '81, 1983, с. 158). Без этой "
    "величины фаза с азотом выпадала из расчёта плотности целиком. На плотность "
    "сплава влияние меньше 0,01 %: азота в 316L 0,05 масс.%."
)

READY.write_text(json.dumps(entry, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

document = json.loads(OVERRIDES.read_text(encoding="utf-8"))
assert "n-solid-solution" not in [item["id"] for item in document["overrides"]]
document["overrides"].append(entry)
OVERRIDES.write_text(
    json.dumps(document, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
print("вставлено; записей:", [item["id"] for item in document["overrides"]])

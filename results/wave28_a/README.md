# Результаты волны 28-А

Подключение 11 термобаз JMatPro к каталогу и к выбору базы ThermoGar.

## Файлы

- `scripts/extract_catalog_facts.py` — извлекает sha256/размер/элементы/фазы из
  `databases/jmatpro/*.tdb` в `catalog_facts.json` (без pycalphad).
- `scripts/build_catalog.py` — генерирует 11 паспортов
  `configs/databases/jm_*.json` из TDB-файлов (воспроизводимо).
- `scripts/run_equilibrium_new_base.py` — равновесие на новых базах (см. ниже).
- `catalog_facts.json` — факты каталога (sha256, размер, элементы, фазы).
- `equilibrium_new_base.json` — результат расчёта равновесия на двух новых базах.

## Равновесие на новых базах (pdens=500, PYTHONHASHSEED=0)

| База | Состав (ат.%) | T, °C | Фазы (NP) |
|---|---|---|---|
| jm_al | Al–4Cu | 500 | FCC_A1 0.921997; AL2CU 0.078003 |
| jm_ni | Ni–15Al–10Cr | 700 | GAMMA_PRIME 0.880296; FCC_A1 0.119704 |

Составы фаз (мольные доли, из `equilibrium_new_base.json`):

- jm_al, 500 °C: `FCC_A1` = Al 98.378 / Cu 1.622 ат.%;
  `AL2CU` = Al 67.887 / Cu 32.113 ат.% (близко к стехиометрии Al₂Cu).
- jm_ni, 700 °C: `GAMMA_PRIME` = Al 16.407 / Cr 9.012 / Ni 74.581 ат.%;
  `FCC_A1` = Al 4.650 / Cr 17.267 / Ni 78.083 ат.% (γ′ богата Al, γ богата Cr —
  классическая пара γ/γ′ жаропрочного сплава).

GM: jm_al −30 631.867802 Дж/моль (500 °C); jm_ni −67 018.509838 Дж/моль
(700 °C). Суммы NP сходятся к 1.

## Итоговые строки тестов

См. `tasks/WAVE28_A_REPORT.md`.

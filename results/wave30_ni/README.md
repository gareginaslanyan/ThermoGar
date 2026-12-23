# results/wave30_ni — волна 30-Е (jm_ni по умолчанию)

Ветка `wave30-ni` от `main` d75df327, дерево `D:\Pets\ThermoGar-w30ni`.
Отчёт руководителю — `tasks/WAVE30_E_OTCHET_RUKOVODITELU.md`, полный отчёт —
`tasks/WAVE30_E_REPORT.md`.

## Что лежит

* `evidence/summary_jm_ni.md` — сводка замеров (до/после, mobility, что
  работает/не работает на jm_ni, цифры и цитаты сообщений).
* `evidence/default_before.json`, `default_after.json` — какой ключ и подпись
  выбраны в новом сеансе до и после правки (и полный экран: вкладки, ошибки).
* `evidence/jm_ni_probe.json` — первый ролевой пробник jm_ni: свежий сеанс,
  виды Кинетики (однофазная / гомогенизация / покрытие подвижности), попытка
  «Одной температуры», состав `AL=15`.
* `evidence/jm_ni_probe_more.json` — остальные основные кнопки на jm_ni по
  одной; экранные ошибки, новые записи `logs/stage14/errors.jsonl`, время.
* `evidence/jm_ni_confirm.json` — подтверждение ключей результата для
  «Плотность по T» (29 проекций) и «Термофизические свойства» JMatPro.
* `scripts/probe_default.py` — снимок выбора базы нового сеанса.
* `scripts/probe_jm_ni.py`, `probe_jm_ni_more.py`, `probe_jm_ni_confirm.py` —
  поведенческие пробники; папки состояния временные, вне дерева.
* `logs/` — журналы финальных прогонов тестов (см. `logs/README.txt`).

## Воспроизведение

Из корня `D:\Pets\ThermoGar-w30ni`, Python —
`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`,
переменная `PYTHONHASHSEED=0`:

```powershell
$env:PYTHONHASHSEED = '0'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
& $py -B -X utf8 results\wave30_ni\scripts\probe_default.py after
& $py -B -X utf8 results\wave30_ni\scripts\probe_jm_ni.py
& $py -B -X utf8 results\wave30_ni\scripts\probe_jm_ni_more.py
& $py -B -X utf8 results\wave30_ni\scripts\probe_jm_ni_confirm.py
```

Пробники запускают настоящее приложение через `streamlit.testing.AppTest` и
пишут только в свою временную папку состояния (`THERMOGAR_STATE_ROOT`),
установленную программу и `%LOCALAPPDATA%\ThermoGar` не трогают. Первый
холодный запуск AppTest занимает ~4–5 мин (разбор TDB), повторные на том же
кэше — меньше.

Тесты:

```powershell
& $py -B -X utf8 -m pytest tools/test_ui_databases.py tools/test_ui_databases_jm.py `
  tools/test_tab_models.py tools/test_wave21_m.py tools/test_version_consistency.py `
  -q -p no:cacheprovider
```

Фактические итоговые числа — в журналах `logs/` и в отчёте.

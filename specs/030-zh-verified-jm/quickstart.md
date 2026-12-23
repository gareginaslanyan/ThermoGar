# Quickstart: проверка волны 30-Ж

Запуск из worktree `D:\Pets\ThermoGar-w30zh`, Python
`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8`, `PYTHONHASHSEED=0`.

## 1. Лёгкие unit-тесты (без тяжёлого AppTest)

```powershell
$env:PYTHONHASHSEED = "0"
D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8 -m pytest tools\test_ui_databases_jm.py tools\test_tab_models.py tools\test_version_consistency.py -q
```

Ожидание: зелёные; `test_version_consistency` — счётчик нагрузки прежний
(новых файлов поставки нет).

## 2. Числа на jm_ni (ручная проверка через AppTest-пробник)

- «Одна температура» (чистый Ni и `AL=15`) → история «Равновесие при одной
  температуре», таблица фаз, нет `DATABASE_KEY_REJECTED`.
- «Свойства → Плотность, одна температура» → плотность ≈ 8714 кг/м³ (чистый Ni),
  нет `DATA_UNAVAILABLE`.
- «Свойства → Покрытие/Проверка чтения физической базы» → понятное сообщение +
  ссылка на «Термофизические свойства».
- «Свойства → Упругие свойства → Получить фазовые доли» → фазовые доли + E/ν/Vm.
- «Модели → Ползучесть/ЭДУ» (чистый Ni) → результат, нет
  `ValueError: Number of degrees of freedom is not zero`.

## 3. Полный набор обязательных тестов

`test_tab_models`, `test_ui_databases_jm`, `test_version_consistency`,
`test_wave21_m`, `test_ui_*` — зелёные (журналы в `results/wave30_zh/logs/`).

## 4. Правила

- `git diff a6c5693b -- databases` пуст.
- Новых файлов поставки нет; счётчик нагрузки не менялся.

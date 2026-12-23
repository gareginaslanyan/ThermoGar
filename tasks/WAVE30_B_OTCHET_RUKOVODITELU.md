# Волна 30-Б — отчёт руководителю проекта

Дата: 23.12.2026. Ветка `wave30-ttp` (запушена), база `main` = `d551b9b0`.
Рабочее дерево — `D:\Pets\ThermoGar-w30b`; в `main` ничего не сливалось.

## Вердикт одной строкой

Численная связь параметров `ttpconfig` с кинетикой TTP M(C,N) полностью
восстановлена из `ttpcn.exe` (все адреса и формулы), модель реализована в
`app/thermogar_jmatpro_ttp.py`, подблок «TTP M(C,N)» подключён к вкладке
«Модели» рядом с TTT/CCT, тесты зелёные (22+24+184), нагрузка поставки
164→167; термодинамические входы Veq/DG/HM остались закрытой частью
JMatPro (createIN) — адаптер pycalphad честно помечен «оценкой» и даёт
«недоступно» там, где решатель нефизичен.

## Ветка и хеш коммита

- Ветка **`wave30-ttp`**, коммит кода/тестов/результатов — **`5a4ef90b`**
  (+ правка тестов `13409da2`; полный хеш и `git log` — в разделе «Git»).
  Отчёт, строка реестра и раздел «Git» — последующие docs-коммиты этой же
  ветки. В `main` не сливалось.

## Что сделано

- **Статический разбор `ttpcn.exe`** (REA 6.9.0 + Ghidra 12.2; бинарь не
  запускался — `hp(argv[1])`): поток `readGUI → createIN → readTTTIn →
  diffCalc0 → nucCalc → growthCalc → TTTCalc`; вход ttp_mcn.in «T Veq DG
  HM»; диффузия D0_avg/Q_avg из diffusion.def; каждому параметру
  ttpconfig приписан адрес и формула (n→0x5152f0, Nv→0x5152fc,
  theta→0x515320, k→0x5152e4, alpha→0x51532c, L0→0x515308, DG→0x5152d8).
- **Реализация**: `app/thermogar_jmatpro_ttp.py` — Nr, Gr, K1/K2, время
  до доли X с двумя режимами (непрерывное зарождение / насыщение мест),
  кривые TTP по T, гварды TTTCalc, pycalphad-адаптер с валидацией;
  `build_ttp_report`; подблок «TTP M(C,N)» (7 подвкладок «Модели»,
  сразу после TTT/CCT; тексты экрана не менялись, новые подписи —
  черновики); `configs/jmatpro_ttp/` (ttp_model.json с адресами +
  _manifest.json).
- **Записаны отличия от документации**: Nr-префактор — Nv (не
  16π/3·D·Xα·N/a0² из статьи); n=2.25 используется как есть; **IFE и
  DG-флаг в ttpcn.exe не читаются**; деформационный N0=0.5·ρ^1.5 только
  печатается; dNrRatio=50·(xV+xTi+xNb).

## Доказательства

### Тесты

| Набор | Итог |
|---|---|
| `tools/test_jmatpro_ttp.py` (новый) | **22 passed in 0.34s** |
| `tools/test_tab_models.py` (существующий) | **24 passed in 19.73s** (было 21, +3 TTP) |
| `tools/test_version_consistency.py` | **184 passed in 0.97s**; `assert len(payload) == 167` прошёл |

Журналы: `results/wave30_b/test_jmatpro_ttp.txt`,
`test_tab_models.txt`, `test_version_consistency.txt`.

### Пример TTP-чисел (демо, синтетические Veq/DG/HM)

Состав Fe–18Cr–12Ni–1.5Mn–0.5Mo–0.5Si–0.08C–0.02N–0.4Nb, Tst=1300 K,
solvus 1200 K; доли 0.1 %/99 % от равновесного количества:

| T, K | GB t(0.1%), с | GB t(99%), с | Matrix t(0.1%), с |
|---:|---:|---:|---:|
| 1150 | 1693 | 1.995e6 | 1.579e6 |
| 1100 | 2975 | 3.506e6 | 9.728 |
| 1050 | 7875 | 9.280e6 | 17.10 |
| 950 | 1.160e5 | 1.367e8 | 251.8 |

Носы (0.1 %): GB — 1150 K/1693 с; Matrix — 1100 K/9.73 с; C-форма
проверяется тестом. Все числа — расчёт ThermoGar по восстановленной
модели, не выгрузка JMatPro.

### Адреса (VA ttpcn.exe)

`_main` 0x43b9ee, `createIN` 0x44038e (dNrRatio 0x441505–0x44161a),
`diffCalc0` 0x4037be, `nucCalc` 0x43862e, `growthCalc` 0x437bce,
`dNucCalc` 0x43a968, `dGrowthCalc` 0x437df2, `GetNG` 0x43397a,
`revN` 0x433c20, `TTTCalc` 0x43448e, `CCTCalc` 0x42ee0e. Константы:
R 0x50d6f0, a0 0x50d6e8, HOLE −1.0 (0x50d5a0), 1e-60 (0x50d5a8),
50.26544 (0x50d6c8). Разбор — `results/wave30_b/reverse_ttpcn.md`,
тексты декомпилятора — `results/wave30_b/evidence/`.

## Что проверено / не проверено

**Проверено:** формулы Nr/Gr/t по ассемблеру (x87-порядок, включая
GetNG/revN и условие переключения режимов); тождественность D0_avg/Q_avg
creep-модулю 27-В (тест); форма кривых (C-образность, Matrix быстрее GB);
гварды; ошибки входа; нагрузка поставки 167; байты `databases/` не
менялись (`git diff --stat main -- databases/` пуст); существующие тесты
экранов не сломаны.

**Не проверено:** живой UI/`test_ui_f` не прогонялись (другие системы);
сверки с запущенным JMatPro нет (hp-лицензия); pycalphad-адаптер на
реальных составах/базах даёт хрупкие решения для M(C,N) — см. риски.

## Риски и что осталось

- **Термодинамические входы Veq/DG/HM/Tst — закрытый createIN JMatPro.**
  Адаптер pycalphad (два равновесия на T, аффинность через химические
  потенциалы, HM через тождество ΔH=ΔG−T·dΔG/dT) — «оценка»; на
  JMatPro-базах решатель для FCC_A1__M_C_N часто уходит в нефизичные
  минимумы (например, Ni-богатые вершины в ss.tdb) — адаптер валидирует
  аффинность>0 и блок честно «недоступен»; демо использует явно
  помеченные синтетические таблицы (как 27-З с ручными ΔG reaus).
- `CCTCalc` (непрерывное охлаждение) не портирован — формулы
  задокументированы.
- Pipe-ветка диффузии (Q−63000, DRatio) активна только при флагах
  вызова, которых в главном потоке нет; не реализована.
- Новые подписи подблока — черновики (утверждение текстов — отдельное
  действие владельца, как в 28-В/29-Д).

## Пути к доказательствам

- Разбор: `results/wave30_b/reverse_ttpcn.md`; ассемблер/псевдокод:
  `results/wave30_b/evidence/` (README внутри).
- Числа: `results/wave30_b/examples.txt|json`, `scripts/demo_ttp.py`.
- Код: `app/thermogar_jmatpro_ttp.py`; экран:
  `app/thermogar_tab_models.py` (`_render_ttp_block`),
  `app/thermogar_jmatpro_models_report.py` (`build_ttp_report`).
- Конфиги: `configs/jmatpro_ttp/ttp_model.json`, `_manifest.json`;
  параметры — `configs/jmatpro_ttt/ttpconfig.json`.
- Тесты: `tools/test_jmatpro_ttp.py`; логи —
  `results/wave30_b/test_*.txt`; хеши — `hashes.sha256`.
- Полный отчёт: `tasks/WAVE30_B_REPORT.md`.

## Git

Коммит кода, конфигов, тестов и результатов: `5a4ef90b`
(правка ожиданий тестов — `13409da2`). `git log --oneline main..HEAD` на
момент этого docs-коммита:

```
13409da2 fix(30-B): test expectations and payload counter 167
5a4ef90b feat(30-B): JMatPro 7 TTP M(C,N) from ttpcn.exe, configs, tab block, tests
```

`git status --short` на конец работы (перед docs-коммитом этого раздела):

```
 M tasks/REGISTER.md
?? tasks/WAVE30_B_REPORT.md
?? tasks/WAVE30_B_OTCHET_RUKOVODITELU.md
```

Этот раздел записан в следующем docs-коммите, поэтому в выводе выше его
ещё нет; итоговый журнал с ним — в сообщении о сдаче задания (`git log`
ветки после пуша). В `main` ничего не сливалось; ветка `wave30-ttp`
пушится после последнего коммита.

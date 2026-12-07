Свободная память и диск на момент начала: TotalVisibleMemorySize = 16 470 588 KB (~15,7 GiB), FreePhysicalMemory = 8 650 300 KB (~8,25 GiB); Get-PSDrive D — Used = 129 187 205 120 B (~120,3 GiB), Free = 572 670 844 928 B (~533,3 GiB).

# WAVE17_A_REPORT — восстановление рабочего места ThermoGar после переустановки Windows

Задача: 17-А. Дата выполнения: 17.09.2026. Машина: Windows 10 Home Single Language 10.0.19045.
Расчёты не запускались. Ничего не удалялось. В `D:\Pets\Lilith` не заходил и не трогал (папка исключена из всех поисков).

**Итог коротко: распаковка прошла без ошибок, но рабочее место НЕ восстановлено.** Три независимые потери:
1. В архиве нет каталога `.git` — репозитория как такового нет (ни ветвей, ни истории, ни stash).
2. В архиве нет ни одного файла в корне `ThermoGar/` (README.md, CHANGELOG.md, .gitignore, SOURCES.txt, RUN_*.cmd и т. д.).
3. На машине нет ни `git`, ни установленного Python; `.venv-windows` сломан (нет `pyvenv.cfg`).
Ничего не починено — только зафиксировано, как и предписано.

---

## 1. Распаковка `D:\Pets\ThermoGar.zip` → `D:\Pets\`

Исходный архив: `D:\Pets\ThermoGar.zip`, размер 3 168 426 877 B (~2,95 GiB), LastWriteTime 17.09.2026 10:24:32.

Предварительный осмотр архива (без распаковки):
- всего записей: 205 492
- записей-каталогов: 18 764
- записей-файлов: 186 728
- суммарный несжатый размер: 7 654 956 570 B (~7,13 GiB)
- верхний уровень архива: единственный элемент `ThermoGar/` — папка `D:\Pets\ThermoGar` ожидалась и получена.

Распаковка выполнена поэлементно через `System.IO.Compression.ZipFile` / `ZipFileExtensions::ExtractToFile` (перебор всех записей с перехватом ошибок на каждой, чтобы сбой одной записи не прерывал остальные).

Результат:
```
ExtractedFiles: 186728
ExtractedDirs: 18764
ErrorCount: 0
DONE
```

Проверка распакованного дерева `D:\Pets\ThermoGar` (с учётом скрытых, `-Force`):
- число файлов: **186 728** (совпадает с числом файловых записей в архиве)
- общий размер: **7 654 956 570 B = 7,129 GiB** (совпадает с несжатым размером в архиве байт-в-байт)
- **ошибок распаковки: 0**

То есть распаковка целостна и полна относительно содержимого архива. Всё, что описано ниже как пропавшее, **отсутствовало в самом архиве**, а не потерялось при распаковке — это проверено прямым перечислением записей zip.

### 1.1. Чего нет в самом архиве (проверено по списку записей zip)

- `ThermoGar/.git*` — **ни одной записи**. Запрос по шаблону `ThermoGar/.git*` дал: `NO entries matching ThermoGar/.git* in the zip`.
- Файлов непосредственно в корне `ThermoGar/` — **ни одной записи**. Проверка «записи глубины 1» дала единственный результат `ThermoGar/` (каталог). Проверка «файлы-прямые-потомки `ThermoGar/`» дала: `NONE — zip has no root-level files under ThermoGar/`. При этом все 24 подкаталога первого уровня на месте, и в них файлы есть (например, `ThermoGar/tasks/REGISTER.md`, `ThermoGar/tasks/RULES.md` и т. д. присутствуют нормально).
- `ThermoGar/.venv-windows/pyvenv.cfg` — отсутствует. Единственный `pyvenv.cfg` во всём архиве: `ThermoGar/_archive_codex/TG-NE02-WINRUN/.venv-windows/pyvenv.cfg`.

Характер пропуска узкий и странный: «нет прямых файлов» касается только двух каталогов — корня `ThermoGar/` и корня `ThermoGar/.venv-windows/`. Остальные каталоги с нулём прямых файлов (`databases/original`, `dist`, `results/wave13_r`, `user_data`, `.venv-windows/Lib`, `.venv-windows/share`, `_archive_codex/work` и пр.) и так по своей структуре содержат только подкаталоги — это нормально. Причину пропуска установить нельзя: доступен только готовый zip, лога его создания нет. Не чинил.

### 1.2. Какие файлы корня репозитория, судя по всему, утрачены

Восстановить их нельзя, но состав можно назвать: рабочие деревья `ThermoGar-w*` внутри архива сохранили свои корни целиком. Корень `ThermoGar-w15e` (самое свежее дерево) содержит:

| Файл | Размер, B |
|---|---|
| `.git` (файл-указатель) | 71 |
| `.gitattributes` | 97 |
| `.gitignore` | 190 |
| `CHANGELOG.md` | 79 402 |
| `HANDOFF.md` | 29 464 |
| `PHYSICAL_DATA_README.md` | 2 757 |
| `PLAN_CLAUDE_2026-09-02.md` | 15 940 |
| `QUICK_START_THERMOGAR.md` | 3 464 |
| `README.md` | 17 275 |
| `requirements_thermogar.txt` | 92 |
| `RUN_TESTS_WINDOWS.cmd` | 594 |
| `RUN_THERMOGAR_WINDOWS.cmd` | 683 |
| `SOURCES.txt` | 6 215 |
| `TESTS_BASELINE.md` | 9 946 |
| `TESTS_RELEASE_0.3.0.md` | 16 124 |
| `TESTS_RELEASE_0.3.1.md` | 18 890 |
| `THIRD_PARTY_NOTICES.txt` | 696 801 |
| `USER_DATA_README.txt` | 2 236 |
| `USER_GUIDE_THERMOGAR.md` | 37 979 |

Эти же файлы есть в корнях `ThermoGar-w9`, `ThermoGar-w13b1`, `ThermoGar-w14a`, `ThermoGar-w15a`, `ThermoGar-w15d`, `ThermoGar-w15o`. Важно: это состояние **старых деревьев** (w15e — волна 15-Э и раньше), а не корня `main`/`wave15-release` на момент архивации. Содержимое может отставать. Копировать что-либо из них в корень я не стал — это решение мастера.

---

## 2. Осмотр репозитория (git в `D:\Pets\ThermoGar`)

**Ни одну из запрошенных команд выполнить невозможно, по двум независимым причинам.**

### 2.1. Причина первая: на машине нет git

```
git --version  ->  The term 'git' is not recognized as the name of a cmdlet, function, script file, or operable program.
```

Поиск исполняемого файла:
- `C:\Program Files\Git\cmd\git.exe` — нет
- `C:\Program Files\Git\bin\git.exe` — нет
- `C:\Program Files (x86)\Git\cmd\git.exe` — нет
- `C:\Users\gareg\AppData\Local\Programs\Git\cmd\git.exe` — нет
- рекурсивный поиск `git.exe` по `C:\Program Files`, `C:\Program Files (x86)`, `C:\Users\gareg\AppData\Local\Programs`, `C:\Users\gareg\AppData\Local` — пусто
- рекурсивный поиск `git.exe` по всему `C:\Users\gareg\AppData` (все уровни) — пусто
- рекурсивный поиск `git.exe` по `D:\` (глубина 5, `D:\Pets\Lilith` исключён) — пусто

`PATH` текущей сессии — «голый», как после чистой установки Windows:
```
C:\Windows\system32
C:\Windows
C:\Windows\System32\Wbem
C:\Windows\System32\WindowsPowerShell\v1.0\
C:\Windows\System32\OpenSSH\
C:\Program Files\dotnet\
C:\Users\gareg\AppData\Local\Microsoft\WindowsApps
```
Git не устанавливал — это выход за рамки задачи.

### 2.2. Причина вторая: нет и самого репозитория

Даже при наличии git команды нечем было бы выполнять: каталога `.git` в `D:\Pets\ThermoGar` нет. Подтверждения:

- Листинг верхнего уровня `D:\Pets\ThermoGar` с `-Force` (24 элемента, все — каталоги, файлов ноль):
```
.venv-windows            ThermoGar-w13b1
app                      ThermoGar-w14a
Claude outputs           ThermoGar-w15a
configs                  ThermoGar-w15d
databases                ThermoGar-w15e
dist                     ThermoGar-w15o
docs                     ThermoGar-w9
licenses                 tools
packaging                uliki_576
results                  user_data
scripts                  _archive_codex
tasks
ThermoGar-Installer-Assets
```
`.git` в списке отсутствует.

- Рекурсивный поиск `HEAD` по всему дереву `D:\Pets\ThermoGar` — **ни одного файла** `HEAD`.
- Рекурсивный поиск `*.pack` по всему дереву — **ни одного** pack-файла.
- Рекурсивный поиск `.git*` нашёл только: `.gitkeep`/`.git_archival.txt` внутри site-packages (`pydeck`, `setuptools_scm`) — мусор пакетов; и в корнях семи деревьев `ThermoGar-w*` — файлы `.git`, `.gitattributes`, `.gitignore`.

Вывод: **база объектов git отсутствует целиком.** Поэтому не могут быть выполнены и не имеют ответа:
- `git status --short | head -50` — **невозможно** (нет git, нет репозитория)
- `git branch -a` — **невозможно**
- `git worktree list` — **невозможно**
- `git log --oneline -5` для `main`, `wave15-release`, `wave15-bl38`, `wave16-lilith` — **невозможно**; какие ветви существовали, установить нельзя, ref'ов нет
- `git stash list` — **невозможно**; stash хранился в `.git/refs/stash` и `.git/logs/refs/stash` — утрачен вместе с `.git`

### 2.3. Старые рабочие деревья: что удалось узнать без git

Вместо `git worktree list` прочитал файлы-указатели `.git` в корнях деревьев (это обычные текстовые файлы, чтение безопасно):

| Дерево (папка внутри `D:\Pets\ThermoGar`) | Содержимое файла `.git` |
|---|---|
| `ThermoGar-w9` | `gitdir: C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/ThermoGar-w9` |
| `ThermoGar-w13b1` | `gitdir: C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/ThermoGar-w13b1` |
| `ThermoGar-w14a` | `gitdir: C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/ThermoGar-w14a` |
| `ThermoGar-w15a` | `gitdir: C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/ThermoGar-w15a` |
| `ThermoGar-w15d` | `gitdir: C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/ThermoGar-w15d` |
| `ThermoGar-w15e` | `gitdir: C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/ThermoGar-w15e` |
| `ThermoGar-w15o` | `gitdir: C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/ThermoGar-w15o` |

Расхождение с ожиданием из задания: ожидалось, что деревья указывают на `C:\Users\gareg\Desktop\ThermoGar-w*`. Фактически сами деревья **лежали** по путям `Desktop\ThermoGar-w*`, а их файлы `.git` указывают на служебные каталоги внутри основного репозитория `C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/...`. Основной репозиторий был на `C:\Users\gareg\Desktop\ThermoGar`.

Состояние старого места:
```
C:\Users\gareg\Desktop  ->  только desktop.ini  (-a-hs-)
C:\Users\gareg\OneDrive\Desktop  ->  не существует
```
Диск `C:` после переустановки чист; восстановить `.git` оттуда нельзя. `prune` не делал (и нечем, и незачем — целей prune не существует).

Сами деревья `ThermoGar-w*` в архиве сохранены как обычные папки с файлами (рабочие копии): w9 — 327 файлов, w13b1 — 577, w14a — 1 161, w15a — 1 373, w15d — 2 467, w15e — 2 456, w15o — 1 467. Это единственный уцелевший «снимок» части истории — но только как рабочие файлы, без коммитов и без информации о том, на какой ветви/коммите каждое дерево стояло.

---

## 3. Отчёты двух последних задач

### 3.1. Наличие файлов

| Запрошенный путь | Есть? | Размер | mtime | Первая строка |
|---|---|---|---|---|
| `tasks/WAVE15_E2_REPORT.md` | **ДА** | 16 797 B | 17.09.2026 06:29:32 | см. ниже |
| `tasks/WAVE16_A_REPORT.md` | **НЕТ** | — | — | — |
| `results/wave16_a/PROGRESS.md` | **НЕТ** | — | — | — |
| `results/wave16_a/16A_thermogar.csv` | **НЕТ** | — | — | — |

Каталог `results/wave16_a` **отсутствует целиком**. Содержимое `D:\Pets\ThermoGar\results` (верхний уровень):
```
d  hn62m_tech          d  wave11L
d  hn62m_wave12        d  wave13_f
d  hn62m_wave13        d  wave13_r
d  validation
-  ni15al_gamma_prime_solvus_refined.csv
-  ni15al_temperature_scan_coarse.csv
-  ni_al_700C_gamma_scan.csv
```
Ни `wave15_*`, ни `wave16_*` в `results/` нет.

Первая строка `tasks/WAVE15_E2_REPORT.md` (дословно):

> `**Итог: сделано.** `wave15-bl38` (`b03a280`) влита в `wave15-release` коммитом `ed8f989` без конфликтов; `databases/` не менялись. Утверждённая оговорка добавлена в текст 3 (`f1fde19`), `tools/test_density.py -k "note or density_is_not"` — **19 passed**. BL-39 закрыт, BL-41 заведён, 15-Ш и 15-Э в таблице волны, «Ошибка мастера (15-Ш)» записана. В `CHANGELOG.md` 0.4.2 — подраздел BL-39. Правка `SOURCES.txt` из 16-Б применена, `docs/DATABASES.md` §3.2 исправлен (`1a707cd`). Расчётов и запуска приложения не было.`

### 3.2. Что есть в `tasks/` по волнам 15–17

Всего в `tasks/` 170 файлов. Отчёты волн 15/16/17:

| Файл | Размер, B | mtime |
|---|---|---|
| `WAVE15_A_OPUS.md` | 8 221 | 15.09.2026 17:52:02 |
| `WAVE15_A_REPORT.md` | 32 648 | 15.09.2026 17:52:02 |
| `WAVE15_B_REPORT.md` | 43 532 | 16.09.2026 10:07:26 |
| `WAVE15_CH_REPORT.md` | 25 081 | 16.09.2026 20:17:36 |
| `WAVE15_D_REPORT.md` | 30 996 | 16.09.2026 14:52:44 |
| `WAVE15_E_REPORT.md` | 22 742 | 16.09.2026 14:30:16 |
| `WAVE15_E2_REPORT.md` | 16 797 | **17.09.2026 06:29:32** |
| `WAVE15_F_REPORT.md` | 30 350 | 16.09.2026 19:52:26 |
| `WAVE15_G_REPORT.md` | 27 005 | 16.09.2026 14:05:00 |
| `WAVE15_G2_REPORT.md` | 16 286 | 16.09.2026 14:20:04 |
| `WAVE15_H_REPORT.md` | 13 578 | 16.09.2026 19:23:36 |
| `WAVE15_I_REPORT.md` | 17 349 | 16.09.2026 14:48:22 |
| `WAVE15_K_REPORT.md` | 13 478 | 16.09.2026 15:06:10 |
| `WAVE15_L_REPORT.md` | 17 519 | 16.09.2026 15:17:34 |
| `WAVE15_M2_REPORT.md` | 15 907 | 16.09.2026 15:39:14 |
| `WAVE15_N2_REPORT.md` | 25 109 | 16.09.2026 16:03:10 |
| `WAVE15_O_REPORT.md` | 35 034 | 16.09.2026 17:55:20 |
| `WAVE15_P_REPORT.md` | 18 418 | 16.09.2026 16:31:26 |
| `WAVE15_R_REPORT.md` | 8 808 | 16.09.2026 17:19:44 |
| `WAVE15_S_REPORT.md` | 13 627 | 16.09.2026 17:34:04 |
| `WAVE15_SH_REPORT.md` | 29 400 | 16.09.2026 21:59:00 |
| `WAVE15_SHCH_REPORT.md` | 12 832 | 16.09.2026 21:28:50 |
| `WAVE15_T_REPORT.md` | 7 863 | 16.09.2026 17:59:58 |
| `WAVE15_TS_REPORT.md` | 23 449 | 16.09.2026 19:59:46 |
| `WAVE15_U_REPORT.md` | 29 792 | 16.09.2026 19:02:36 |
| `WAVE15_U2_REPORT.md` | 15 535 | 16.09.2026 19:16:28 |
| `WAVE15_V_OPUS.md` | 11 236 | 16.09.2026 13:43:12 |
| `WAVE15_V_REPORT.md` | 56 706 | 16.09.2026 13:43:12 |
| `WAVE15_Z_REPORT.md` | 26 817 | 16.09.2026 15:43:42 |
| `WAVE16_B_REPORT.md` | 16 218 | **17.09.2026 06:21:12** |

`WAVE16_A_*` — нет ни отчёта, ни `_OPUS`-задания. `WAVE17_*` до этого отчёта — нет.

Самые свежие файлы в `tasks/` — `WAVE16_B_REPORT.md` (06:21) и `WAVE15_E2_REPORT.md` (06:29) от 17.09.2026, то есть архив снят после 15-Э/16-Б, но следов работы 16-А в нём нет.

### 3.3. Поиск следов 16-А по всему дереву

Поиск по имени (`wave16|16a_|16-a|lilith`, исключая `site-packages` и `runtime-*`) дал ровно это:
```
D:\Pets\ThermoGar\tasks\lilith_16A
D:\Pets\ThermoGar\tasks\lilith_16A\paket_16A_2026-09-16.zip
D:\Pets\ThermoGar\tasks\WAVE16_B_REPORT.md
D:\Pets\ThermoGar\ThermoGar-w15d\results\wave16_b
D:\Pets\ThermoGar\ThermoGar-w15d\tasks\WAVE16_B_OPUS.md
D:\Pets\ThermoGar\ThermoGar-w15d\tasks\WAVE16_B_REPORT.md
D:\Pets\ThermoGar\ThermoGar-w15e\results\wave16_b
D:\Pets\ThermoGar\ThermoGar-w15e\tasks\WAVE16_B_OPUS.md
D:\Pets\ThermoGar\ThermoGar-w15e\tasks\WAVE16_B_REPORT.md
```

Итог: **входной пакет 16-А уцелел, результатов 16-А нет нигде.** Содержимое `tasks/lilith_16A`:

| Элемент | Размер, B | mtime |
|---|---|---|
| `calphad_layer` (папка) | — | 17.09.2026 23:19:42 |
| `calphad_layer.sha256` | 557 | 16.09.2026 21:38:40 |
| `isklyucheniya_faz.md` | 8 852 | 16.09.2026 21:38:44 |
| `marki_16A.csv` | 50 554 | 16.09.2026 21:38:46 |
| `metod_solidus_lilit.py` | 9 367 | 16.09.2026 21:38:46 |
| `OTVET_MASTERA_LILIT_16_09_2026.md` | 6 086 | 16.09.2026 21:38:48 |
| `paket_16A_2026-09-16.zip` | 82 067 | 16.09.2026 21:38:48 |
| `plotnosti_izmerennye.csv` | 6 559 | 16.09.2026 21:38:46 |
| `README_16A.md` | 13 784 | 16.09.2026 21:38:38 |
| `SHA256SUMS` | 1 071 | 16.09.2026 21:38:38 |

Состав `paket_16A_2026-09-16.zip` (13 записей, только перечислил, не распаковывал):
```
calphad_layer.sha256              557 b
calphad_layer/__init__.py         647 b
calphad_layer/atomic_masses.py    2 208 b
calphad_layer/granicy.py          26 807 b
calphad_layer/manifest.json       28 911 b
calphad_layer/pochinka.py         29 173 b
calphad_layer/raschet.py          67 650 b
isklyucheniya_faz.md              8 852 b
marki_16A.csv                     50 554 b
metod_solidus_lilit.py            9 367 b
plotnosti_izmerennye.csv          6 559 b
README_16A.md                     13 784 b
SHA256SUMS                        1 071 b
```
Всё это уже распаковано рядом в `tasks/lilith_16A/` — контрольные суммы не сверял (не просили).

### 3.4. Запрошенные сравнения ветвей

- `git log --oneline dbd7e11..wave15-release` — **невозможно**: нет git и нет `.git`.
- `git log --oneline wave15-release..wave16-lilith` — **невозможно** по той же причине.
- «Если ветки `wave16-lilith` нет — искать в `git stash` и по `git fsck --lost-found`» — **невозможно**: `git stash` и `git fsck` работают только по базе объектов, которой нет. Существовала ли ветвь `wave16-lilith` вообще, по имеющимся данным установить нельзя. Косвенно: работа 16-А не оставила в дереве ни отчёта, ни `results/wave16_a`, ни каталога-дерева `ThermoGar-w16*`.
- Коммит `dbd7e11` и все прочие SHA проверить нечем.

---

## 4. Среда

### 4.1. Python

**Установленного Python на машине нет вообще.**

- `py -0p` — **невозможно**: `The term 'py' is not recognized...` — лаунчера `py` нет.
- `where py` — `INFO: Could not find files for the given pattern(s).`
- `where python` — `C:\Users\gareg\AppData\Local\Microsoft\WindowsApps\python.exe`. Это **заглушка Microsoft Store**, а не интерпретатор: размер файла 0 B, при запуске:
```
python --version
Python was not found; run without arguments to install from the Microsoft Store,
or disable this shortcut from Settings > Apps > Advanced app settings > App execution aliases.
```
- Каталоги установки — все отсутствуют: `C:\Python310`, `C:\Python311`, `C:\Python312`, `C:\Program Files\Python311`, `C:\Program Files\Python312`, `C:\Users\gareg\AppData\Local\Programs\Python`.
- Реестр: `HKLM:\SOFTWARE\Python\PythonCore` — нет; `HKCU:\SOFTWARE\Python\PythonCore` — нет.
- `conda`, `mamba`, `micromamba`, `uv`, `pyenv` — ни одного в PATH; каталоги `C:\ProgramData\Anaconda3`, `C:\ProgramData\miniconda3`, `C:\Users\gareg\anaconda3`, `C:\Users\gareg\miniconda3`, `C:\Users\gareg\AppData\Local\miniforge3`, `D:\Python`, `D:\Python311` — отсутствуют.

**Единственный Python 3.11 на машине — внутри самого репозитория**, в виде встраиваемых (embeddable) сборок, и он работает:
```
D:\Pets\ThermoGar\ThermoGar-Installer-Assets\runtime-clean-3119\python.exe -V  ->  Python 3.11.9
D:\Pets\ThermoGar\ThermoGar-Installer-Assets\runtime-probe-3119\python.exe -V  ->  Python 3.11.9
```
Там же лежит `ThermoGar-Installer-Assets\python-3.11.9-embeddable-amd64.zip` (11 243 893 B). Оба runtime содержат в `Lib\site-packages` и `pycalphad` (0.11.2), и `kawin` (0.5.0). Проверял только `-V`; `import pycalphad, kawin` в этих runtime **не запускал** — просили проверить именно `.venv-windows`, а лишние импорты я трактовал как выход за рамки «расчётов не запускать».

### 4.2. `.venv-windows` внутри репозитория

Есть: `D:\Pets\ThermoGar\.venv-windows` (18 442 файла, 733,9 MiB). **Сломан.**

- `D:\Pets\ThermoGar\.venv-windows\pyvenv.cfg` — **ОТСУТСТВУЕТ** (и в архиве его не было, см. п. 1.1).
- `Scripts\` на месте:
```
activate       1 816 B
activate.bat   1 049 B
Activate.ps1  26 199 B
pip.exe      108 440 B
pip3.11.exe  108 440 B
pip3.exe     108 440 B
python.exe   274 712 B
pythonw.exe  263 448 B
```
- Запрошенная проверка:
```
.venv-windows\Scripts\python.exe -c "import pycalphad, kawin; print(pycalphad.__version__, kawin.__version__)"
```
Результат — **не запускается**, вывод целиком:
```
No pyvenv.cfg file
```
(код возврата 106). До импорта дело не доходит: venv'овский `python.exe` — это стартер, который читает `pyvenv.cfg`, чтобы найти базовый интерпретатор; файла нет.

Расхождение с ожиданием из задания: ожидалось, что venv сломан из-за путей на старый `C:\Users\gareg`. Фактическая причина иная и более грубая — **нет `pyvenv.cfg`**. Более того, даже если бы файл был, он указывал бы на базовый Python 3.11, которого на машине нет (п. 4.1), так что «путь к старому `C:\Users\gareg`» стал бы вторым препятствием. Не чинил: `pyvenv.cfg` не создавал, Python не устанавливал.

Дополнительно, к сведению мастера: в `.venv-windows\Lib\site-packages` есть `pycalphad` (`pycalphad-0.11.2.dist-info`), но **`kawin` отсутствует** — каталогов `kawin`/`kawin-*.dist-info` в этом venv нет. То есть запрошенный импорт не прошёл бы и по составу пакетов, а не только из-за `pyvenv.cfg`. `kawin 0.5.0` в дереве есть, но только в других местах: оба `ThermoGar-Installer-Assets\runtime-*-3119` и восемь копий в `_archive_codex` (`TG-NE02-WINRUN\.venv-windows`, `ThermoGar-Stage\runtime`, `ThermoGar-Stage-R2\runtime`, `ThermoGar-Stage-R2.R13-quarantine\runtime`, `ThermoGar-Stage.failed-json-overload-20260831T0823Z\runtime`, `ThermoGar_Windows_1C-R2_smoke_bundle\runtime`).

### 4.3. Прочий инструментарий

- `git` — нет (подробно в п. 2.1).
- `dotnet` — в PATH присутствует (`C:\Program Files\dotnet\`).
- PATH «голый» — машина после переустановки, ничего для работы не доставлено.

---

## 5. Что лежит в `D:\Pets\ThermoGar` (для уборки)

Итого по дереву: **186 728 файлов, 7 654 956 570 B (7,129 GiB)**. Все 24 элемента первого уровня — каталоги (файлов в корне нет, см. п. 1.1). Размеры по каждому каталогу первого уровня, по убыванию:

| Каталог первого уровня | Файлов | MiB | GiB |
|---|---:|---:|---:|
| `_archive_codex` | 116 374 | 4 181,5 | 4,083 |
| `ThermoGar-Installer-Assets` | 41 072 | 1 340,9 | 1,309 |
| `.venv-windows` | 18 442 | 733,9 | 0,717 |
| `dist` | 29 | 455,7 | 0,445 |
| `ThermoGar-w15d` | 2 467 | 112,5 | 0,110 |
| `ThermoGar-w15e` | 2 456 | 111,8 | 0,109 |
| `ThermoGar-w15o` | 1 467 | 96,7 | 0,094 |
| `ThermoGar-w15a` | 1 373 | 90,4 | 0,088 |
| `ThermoGar-w14a` | 1 161 | 56,4 | 0,055 |
| `ThermoGar-w13b1` | 577 | 42,3 | 0,041 |
| `results` | 512 | 30,4 | 0,030 |
| `ThermoGar-w9` | 327 | 21,4 | 0,021 |
| `docs` | 81 | 9,5 | 0,009 |
| `databases` | 31 | 5,4 | 0,005 |
| `app` | 57 | 4,2 | 0,004 |
| `tasks` | 170 | 3,0 | 0,003 |
| `tools` | 65 | 2,5 | 0,002 |
| `Claude outputs` | 13 | 1,4 | 0,001 |
| `scripts` | 10 | 0,2 | 0,000 |
| `packaging` | 10 | 0,2 | 0,000 |
| `configs` | 13 | 0,1 | 0,000 |
| `licenses` | 3 | 0,0 | 0,000 |
| `uliki_576` | 18 | 0,0 | 0,000 |
| `user_data` | **0** | 0,0 | 0,000 |

Сумма по каталогам: 7 300,4 MiB.

### 5.1. Отдельно запрошенные позиции

| Позиция | Состояние |
|---|---|
| `.git` | **0 B — отсутствует полностью** (см. п. 2.2) |
| `results/` | 512 файлов, 30,4 MiB. Подкаталоги: `hn62m_tech`, `hn62m_wave12`, `hn62m_wave13`, `validation`, `wave11L`, `wave13_f`, `wave13_r` + 3 CSV в корне (`ni15al_gamma_prime_solvus_refined.csv`, `ni15al_temperature_scan_coarse.csv`, `ni_al_700C_gamma_scan.csv`). `wave16_a` нет. |
| `dist/` | 29 файлов, 455,7 MiB. Вся масса — три установщика: `release-0.3.0\ThermoGar-0.3.0-win64.exe` 112,9 MiB, `release-0.3.1\ThermoGar-0.3.1-win64.exe` 113,0 MiB + `ThermoGar-0.3.1-win64.zip` 116,4 MiB, `release-0.4.1\ThermoGar-0.4.1-win64.exe` 113,0 MiB. Остальное — мелкие json/md/log/png/xlsx/csv в `smoke-screens`, `validation-stage13_2` и подкаталогах релизов. |
| `_archive_codex/` | 116 374 файла, 4 181,5 MiB — **самая крупная позиция, 57 % объёма дерева.** Разбивка ниже. |
| `user_data/` | **пусто по файлам**: 0 файлов, 0 B; внутри только пустой каталог `projects`. |
| `Claude outputs/` | 13 файлов, 1,4 MiB. 4 пустых подкаталога (`wave15_l`, `wave15_m`, `wave15_n`, `wave15_r`) + файлы: `ISTOCHNIKI_NALICHIE.md` 4,5 KiB, `OPYTNYE_DANNYE_STUPEN1.md` 9,2 KiB, `OPYTNYE_DANNYE_STUPEN2.md` 11,7 KiB, `OTVETY_MASTERA_THERMOGAR_16_09_2026.md` 29,7 KiB, `SKACHAT.md` 1,4 KiB, `SKACHAT_2.md` 5,8 KiB, `SKACHAT_3.md` 6,5 KiB, `after.png` 157,5 KiB, `before.png` 153,8 KiB, `b1_after.png` 249,5 KiB, `b1_depl_after.png` 251,7 KiB, `k9_after.png` 256,3 KiB, `k9_size_after.png` 262,6 KiB. |

### 5.2. `_archive_codex` — разбивка первого уровня

Каталоги:

| Элемент | Файлов | MiB |
|---|---:|---:|
| `TG-NE02-WINRUN` | 26 079 | 771,6 |
| `ThermoGar_Windows_1C-R2_smoke_bundle` | 25 405 | 760,7 |
| `ThermoGar-Stage-R2.R13-quarantine` | 15 047 | 560,7 |
| `ThermoGar-Stage` | 15 041 | 557,2 |
| `ThermoGar-Stage-R2` | 15 041 | 557,2 |
| `ThermoGar-Stage.failed-json-overload-20260831T0823Z` | 15 032 | 551,7 |
| `dist` | 4 | 226,9 |
| `work` | 442 | 120,0 |
| `TG-NE02` | 2 053 | 28,3 |
| `results` | 1 831 | 18,8 |
| `tools` | 68 | 2,8 |
| `app_dead` | 19 | 1,8 |
| `root_tdb` | 4 | 1,5 |
| `packaging` | 21 | 0,8 |
| `docs` | 51 | 0,6 |
| `wave7_logs` | 54 | 0,5 |
| `wave4b_logs` | 34 | 0,2 |
| `baseline_logs` | 24 | 0,1 |
| `notebooks` | 7 | 0,1 |
| `ThermoGar-Evidence-R5` | 7 | 0,1 |
| `ThermoGar_Windows_OnePage_R2_diagnostic_bundle` | 8 | 0,1 |
| `ThermoGar_Windows_Steel_R7_smoke_bundle` | 9 | 0,0 |
| `ThermoGar_Windows_Unified_R1_diagnostic_bundle` | 8 | 0,0 |
| `templates` | 1 | 0,0 |
| `wave13_worktree_logs` | 6 | 0,0 |
| `projects` | **0** | 0,0 |

Файлы в корне `_archive_codex`: 63 штуки, из них крупный только `INVENTORY_BEFORE.txt` (19,3 MiB); остальные — мелкие (< 0,05 MiB) заметки и протоколы этапов: `.DS_Store`, `baseline_rerun_prearchive.json`, `baseline_runs.jsonl`, `BUNDLE_CONTENTS_STAGE12.txt`, `BUNDLE_CONTENTS_STAGE13.txt`, `BUNDLE_CONTENTS_STAGE13_2.txt`, `CHECKSUMS_STAGE9/10/11/12/13/13_2.txt`, `CODEX_STAGE3_NOTE.txt`, `CODEX_STAGE4_NOTE_1/2/3.txt`, `CODEX_THERMOGAR_NOTE.md`, `CURRENT_PROGRAM_PLAN.md`, `FE_DATABASE_C15_LAVES_NOTICE.md`, `FIRST_BLOCK_STATUS_STAGE10.md`, `HANDOFF_CODEX_2026-08-24.md`, `HIG_AUDIT_STAGE10.md`, `HIG_AUDIT_STAGE11.md`, `INSTALL_STAGE5…14.txt`, `INSTALL_STAGE12_MAC.command`, `LEAD_RESPONSE_1A_TEST_GATE.md`, `MOVE_LOG_dirs.txt`, `PREBUILD_AUDIT_STAGE13_2.txt`, `README_THERMOGAR.md`, `repair_thermogar_databases_mac.sh`, `requirements-stage7.txt`, `RUN_TESTS_MAC.command`, `SECOND_BLOCK_STATUS_STAGE11…14.md`, `SPRAVKA_LILIT_SVERKA_BAZ.md`, `STAGE9…14` acceptance/tests/properties, `STATIC_AUDIT_STAGE9…13.txt`, `UPSTREAM_QUERY_C15_LAVES.md`, `WHATS_NEW_STAGE5…14.txt`.

Заметно для уборки: `ThermoGar-Stage`, `ThermoGar-Stage-R2`, `ThermoGar-Stage.failed-json-overload-...`, `ThermoGar-Stage-R2.R13-quarantine` — четыре почти идентичных дерева по ~15 тыс. файлов и ~555 MiB каждое (~2,2 GiB суммарно). Вместе с `TG-NE02-WINRUN` и `ThermoGar_Windows_1C-R2_smoke_bundle` (по ~760 MiB, внутри полные runtime со своими `site-packages`) это ~3,7 GiB из 4,18 GiB всего `_archive_codex`. Ничего не удалял — решение мастера.

---

## 6. Расхождения с ожиданием (сводка, без исправлений)

1. **Нет `.git`.** Ожидался git-репозиторий в `D:\Pets\ThermoGar` — его нет, каталог `.git` не попал в архив. Ни ветвей, ни истории, ни stash, ни worktree-метаданных. Все команды п. 2 и все сравнения ветвей п. 3.4 невыполнимы. Старое место (`C:\Users\gareg\Desktop\ThermoGar`) стёрто переустановкой — на Desktop только `desktop.ini`. Источника для восстановления истории в пределах `D:\Pets` (кроме `Lilith`, куда не заходил) не найдено: ни одного `HEAD`, ни одного `*.pack`.
2. **Нет файлов в корне репозитория.** README.md, CHANGELOG.md, SOURCES.txt, HANDOFF.md, requirements_thermogar.txt, RUN_*.cmd, .gitignore, .gitattributes и т. д. в архиве отсутствуют; их старые версии есть только в корнях деревьев `ThermoGar-w*`.
3. **Нет git на машине.** Установить негде — PATH чистый, git.exe нигде не найден.
4. **Нет Python.** Ни установки, ни лаунчера `py`, ни conda; `where python` указывает на пустую заглушку Store. Рабочий Python 3.11.9 существует только как встраиваемые сборки внутри `ThermoGar-Installer-Assets\runtime-clean-3119` и `runtime-probe-3119`.
5. **`.venv-windows` сломан не по ожидаемой причине.** Ожидались битые пути на старый `C:\Users\gareg`; фактически отсутствует `pyvenv.cfg`, из-за чего `python.exe` падает с `No pyvenv.cfg file`. Вторично: в этом venv нет `kawin`, так что запрошенный импорт не прошёл бы и после починки `pyvenv.cfg`.
6. **16-А не оставила результатов.** `tasks/WAVE16_A_REPORT.md`, `results/wave16_a/PROGRESS.md`, `results/wave16_a/16A_thermogar.csv` — нет; каталога `results/wave16_a` нет; задания `WAVE16_A_OPUS.md` тоже нет. Уцелел только входной пакет `tasks/lilith_16A/` (10 элементов, включая `paket_16A_2026-09-16.zip`). Существовала ли ветвь `wave16-lilith`, установить нечем.
7. **Расхождение по путям worktree.** Ожидалось `C:\Users\gareg\Desktop\ThermoGar-w*`; файлы-указатели `.git` деревьев ведут на `C:/Users/gareg/Desktop/ThermoGar/.git/worktrees/<имя>`, т. е. основной репозиторий был `C:\Users\gareg\Desktop\ThermoGar`. `prune` не делался.
8. **`user_data` пуст** (0 файлов, только пустой `projects`) — если там были пользовательские проекты, их в архиве нет.

Ничего не удалено, ничего не починено, расчёты не запускались, `D:\Pets\Lilith` не открывался. Этот отчёт в git не коммитился — коммитить некуда (см. п. 1).

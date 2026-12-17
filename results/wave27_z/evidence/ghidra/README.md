# Псевдокод и листинг Ghidra 12.2 для `reaus.exe` (волна 27-З)

Статический разбор REA 6.9.0 + Ghidra 12.2, 17.12.2026.  Бинарь
`D:\JMatPro7\reaus.exe`, sha256
`c4a32e4677be4b1b059bdd0637100450598f5c266d16bac57b54fcae9574a0df`,
2 099 293 байта.  **Не запускался** (в `_main` 0x42c8be есть `hp(argv[1])` —
лицензионная проверка).

Получено двумя one-shot вызовами REA CLI (общая MCP-сессия не занималась):

```powershell
$env:GHIDRA_INSTALL_DIR='D:\Soft\ghidra_12.2_PUBLIC'; $env:JAVA_HOME='D:\Soft\jdk-25'
node "$env:APPDATA\npm\node_modules\rea-agents\scripts\rea.mjs" function `
  D:\JMatPro7\reaus.exe --procedure reAust --format json > ...\reAust.json
node "$env:APPDATA\npm\node_modules\rea-agents\scripts\rea.mjs" decompile-all `
  D:\JMatPro7\reaus.exe --output ...\decompile_all --format json
```

`decompile-all`: selected 2486, written 2399, external 87, failed 0.
Полные ответы/журнал (2399 `.c`, `reAust.json`, `decompile-index.json`) —
временные, в репозиторий не входят; лежат в `_to_delete/wave27_z/rea_tmp/`
с описью sha256.

| Файл | Функция | VA | Что важно |
|---|---|---:|---|
| `0x42cb3e.c` / `0x42cb3e.asm` | `reAust` — псевдокод и 3931 строка инструкций | 0x42cb3e | 195 локальных, 273 блока; asm — источник истины для порядка x87, адресов литералов и глобал |
| `0x432516.c` | `dGrowthCalc` | 0x432516 | `(p1*p2*p3)/8.3144/p4` |
| `0x43248c.c` | `GetNG` | 0x43248c | `Nv*growth^p*L0^(3-p)` |
| `0x4324ce.c` | `GetX` | 0x4324ce | `1-exp(-NG*x^p)` (Ghidra теряет знак — сверено с asm вызовов) |
| `0x4071be.c` | `dLinInter` | 0x4071be | интерполяция/экстраполяция; индексы в псевдокоде потеряны, поведение выведено по ветвям |
| `0x42c8be.c` | `_main` | 0x42c8be | `hp(argv[1]) → readGUI → createIN → reAust` |
| `0x432efe.c` | `readGUI` | 0x432efe | чтение GUI.in (материал, состав, скорости, Tst, StopTime, режимы) |
| `0x426f9e.c` | `createIN` | 0x426f9e | равновесные входы: Ae1/Ae3, фазовые доли, `_dGPA/_dGFAA/_dGTemp/_dTA0/_dAusMFraEq0`, `TMs`, `_dIniAusFra` |

Неточности Ghidra, учтённые при переносе (подробно — `../reverse_reaus.md`):

* В `reAust` аргументы `vector::operator[]` восстановлены по asm: `this` —
  адрес глобала (`0x4c7204` и т.д.) или локального вектора; в псевдокоде
  часть вызовов идёт с `extraout_ECX`.
* `GetX`: Ghidra показывает `pow(param_2,param_3,param_1,...)` и XOR знака;
  в asm `exp(pow(x,p)*(−NG))`, результат `1−exp(−NG*x^p)`.
* Ветка `local_160=1` в псевдокоде FATOA не подтверждается asm: записей
  байта `[EBP−0x15c]` (кроме init=0 и `T≥TMs`) нет.  Модуль следует asm.
* Сравнения x87 `FUCOMPP/JA/JNC` передают строгие/нестрогие пороги
  (`>0.01`, `>0.99`, `>0.95`, `≥0.999`) — проверено по парам
  `FLD/FXCH/FUCOMPP` в asm.
* `local_44/local_4c/local_64/local_6a4` — разные локальные переменные
  второго прохода; в отчёте описано, какая печатается в CHT и какая в ISO.
* `_dStopTime` в asm загружается как 32-bit int (`CDQ; IDIV`), а не double,
  несмотря на имя `_d`.
* Номера строк в `reaconfig.def` — 1-based; активные 16 записей,
  комментарии 1/8/18, пустые 11/21.

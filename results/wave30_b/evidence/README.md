# Evidence 30-Б: декомпиляция ttpcn.exe (REA 6.9.0 + Ghidra 12.2)

Цель: `D:\JMatPro7\ttpcn.exe`, 2 554 659 байт, sha256
`10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7`,
PE32 x86 MinGW (COFF-символы). Бинарь НЕ запускался: в `_main` (0x43b9ee)
проверка `hp(argv[1])` (лицензия). Анализ полностью статический.

Рабочие файлы Ghidra лежали вне worktree (`D:\Pets\w30b_scratch`, полный
`decompile-all` — 2818 функций — не входит в git). Сюда скопированы
выбранные тексты: ассемблер ключевых функций (из полных досье
`rea function`), псевдокод Ghidra и извлечённые строки `.rdata`/данных.

Это вывод декомпилятора, не исходный код. Числа в отчёте
(`reverse_ttpcn.md`) — транскрипт инструкций; x87-порядок операндов
проверялся по ассемблеру, как в волне 27-Г.

| Файл | Что |
|---|---|
| `asm_f_dNucCalc.txt` | Nr на лету (CCT-путь, 0x43a968): экспоненты барьера и диффузии, a0², dNrRatio |
| `asm_f_dGrowthCalc.txt` | Gr на лету (0x437df2): κ·D·ΔGm/(R·T) |
| `asm_f_growthCalc.txt` | Gr-массив TTT-пути (0x437bce): k×D×DG/(R·T) |
| `asm_f_nucCalc.txt` | разбор ttpconfig.def (0x43862e): ключи → массивы, f(θ), (16π/3)α³, Nr-массив |
| `asm_f_TTTCalc.txt` | время t(X,T) (0x43448e): GetNG/revN, гварды, переключение режимов |
| `asm_f_diffCalc0.txt` | диффузия (0x4037be): D0_avg/Q_avg, pipe-ветка (−63000), DRatio |
| `asm_f_createIN.txt` | закрытая термодинамика + dNrRatio = 50·(xV+xTi+xNb) (0x44038e) |
| `asm_f_CCTCalc.txt` | непрерывное охлаждение (0x42ee0e, не портировано) |
| `0x*.c` | псевдокод Ghidra тех же функций (включая `_main`, `GetNG`, `revN`) |
| `ttpcn_all_strings.txt` | строки секций (ключи конфигов, форматы «T Veq DG HM», сообщения) |

sha256 всех файлов — в `../hashes.sha256` (родительский каталог).

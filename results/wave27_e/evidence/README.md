# Evidence волны 27-Е

REA 6.9.0 → Ghidra 12.2 (Windows P0, ephemeral read-only), 17.12.2026.  exe
не запускались: `coarse.exe` `_main` начинается с `hp(argv[1])`
(лицензионная строка), как и остальные solver-модули JMatPro.

| Файл | Что это |
|---|---|
| `heist_dCalcAPBE.c` | псевдокод `dCalcAPBE` (VA 0x4250fe), heist.exe; 0x4250fe по COFF-символу `__Z9dCalcAPBE…` |
| `coarse_dCoarsenRateCal.c` | псевдокод `dCoarsenRateCal` (VA 0x40656c), coarse.exe (текст Ghidra) |
| `coarse_main.c` | псевдокод `_main` coarse.exe (VA 0x404f1e) |
| `coarse_diffCalc0.c` | псевдокод `diffCalc0` coarse.exe (VA 0x40890e) |
| `calphad_p5_eq1_2.png` | рендер стр. 5 CALPHAD-Ni-super.pdf, уравнения (1)–(2) |
| `calphad_p5_eq3_4.png` | рендер стр. 5 CALPHAD-Ni-super.pdf, уравнения (3)–(4) |

Как получено:

* `coarse.exe` открыт через `mcp__rea__open_binary`; `search_procedures` по
  шаблону `coars` нашёл `dCoarsenRateCal` (0x40656c) и
  `std::__convert_to_v<float>` (не по делу). `procedure_pseudo_code`
  0x40656c, `procedure_callers` → 0x404f1e (`_main`).
* `_main`, `ReadCoarIn` (0x4013de), `diffCalc` (0x4087a0) и `diffCalc0`
  (0x40890e) дополнительно декомпилированы REA CLI с `--snapshot`
  (`GHIDRA_INSTALL_DIR=D:\Soft\ghidra_12.2_PUBLIC`, `JAVA_HOME=D:\Soft\jdk-25`);
  полный псевдокод `ReadCoarIn` не приложен (122 тыс. символов шаблонного
  C++), его выводы — в `results/wave27_e/reverse_wave27e_exe.md`.
* `heist.exe` открыт через `mcp__rea__open_binary`; `dCalcAPBE` найден по
  COFF-таблице имён (`__Z9dCalcAPBESt6vectorISsSaISsEES_IdSaIdEEdd`,
  Value=0x240fe, .text RVA 0x1000 → VA 0x4250fe); псевдокод — REA CLI.
* Строки и таблицы констант читаны из файла PE по RVA (Python `struct`,
  `capstone 5.0.7`); независимая сверка псевдокода — дизассемблер
  `dCoarsenRateCal` (см. `results/wave27_e/reverse_wave27e_exe.md`).
* Страницы PDF отрендерены `Windows.Data.Pdf` (PowerShell 5.1) в PNG
  6000×7765; обрезанные области — уравнения.  Текстовый слой PDF сам
  содержит буквы, но ур. 1–4 в нём перемешаны; читано по картинке.

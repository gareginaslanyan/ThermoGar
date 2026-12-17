# Псевдокод Ghidra 12.2 для `temper.exe` (волна 27-Ж)

Статический разбор REA 6.9.0 + Ghidra 12.2, 17.12.2026.  Бинарь
`D:\JMatPro7\temper.exe` (sha256
`d67100312ee87ef74ad267b70120869163203f0f9cc8391af8d67362663c9d73`)
не запускался.  Для каждой функции рядом с псевдокодом (`.c`) лежит
листинг инструкций Ghidra (`.asm`) — именно по нему сверялись порядок
x87-операций, адреса double-литералов и вызовы.

| Файл | Функция | VA |
|---|---|---|
| `0x425b2e.c/.asm` | `calcTemper` (главный цикл) | 0x425b2e |
| `0x425b0e.c/.asm` | `getEqMFraM3C` | 0x425b0e |
| `0x403cec.c/.asm` | `dCemStrength` | 0x403cec |
| `0x403c4e.c/.asm` | `dOrowan` | 0x403c4e |
| `0x4013de.c/.asm` | `getSHValue` — обёртка (char*→std::string) | 0x4013de |
| `0x4015ce.c/.asm` | `getSHValue` — логика, загрузка CoefA..E | 0x4015ce |
| `0x401fc4.c/.asm` | `ys_to_ts` | 0x401fc4 |
| `0x4020d0.c/.asm` | `ys_to_h` | 0x4020d0 |
| `0x4280ee.c/.asm` | `getYS` (берёт `__dMat*` из coldfire.out) | 0x4280ee |
| `0x42b9ee.c/.asm` | `readIn` (читает `temp/GUI.dat`: C, T, t) | 0x42b9ee |
| `0x42577a.c/.asm` | `iniCoarsenParams` (в `_main`/`calcTemper` не вызывается) | 0x42577a |
| `0x42b76e.c/.asm` | `_main` (hp→readIn→getYS→calcTemper) | 0x42b76e |

Полные JSON-ответы REA (с evidence_id и потоками ссылок) — временные,
в репозиторий не входят; они лежат в `_to_delete/wave27_zh/` (перечень
sha256 рядом).  При необходимости воспроизводятся командой:

```powershell
node "$env:APPDATA\npm\node_modules\rea-agents\scripts\rea.mjs" function `
  D:\JMatPro7\temper.exe --procedure calcTemper --format json
```

Неточности Ghidra, которые учтены в модуле:

* `local_94` после `pow` Ghidra местами путает с `local_9c`; в asm
  результат шага — `local_9c` (пишется в матрицу R), затем `local_94 =
  local_154` (сброс в r0) перед `dCemStrength`.
* Псевдокод `calcTemper` теряет аргументы x87 `pow`/`exp`; порядок
  восстановлен по `.asm` (см. `reverse_temper.md`, §4).
* `dCemStrength` возвращает `float10`, но все вычисления double; в
  Python-порте — `float` (double).

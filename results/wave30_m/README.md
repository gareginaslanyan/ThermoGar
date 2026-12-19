# Волна 30-Д — результаты: MCP-сервер ThermoGar

Локальный MCP-сервер (`app/thermogar_mcp_server.py`) по stdio, JSON-RPC 2.0,
только стандартная библиотека. Инструменты: `list_databases`, `equilibrium`,
`properties`, `creep`, `ttt_cct`, `flow_stress`, `temper`, `reaus`,
`sfe_lsw_fatigue` — поверх существующих функций `thermogar_jmatpro_inputs` и
моделей 27-Б…27-З.

## Файлы

* `scripts/demo_mcp.py` — демо-клиент: поднимает сервер подпроцессом и делает
  `initialize`, `tools/list`, `list_databases`, `equilibrium`, `properties`,
  `creep`, неверный ввод.
* `test_mcp_server.txt` — журнал `tools/test_mcp_server.py` (**9 passed**).
* `test_version_consistency.txt` — журнал `test_version_consistency.py` +
  `test_ui_databases_jm.py` (**191 passed, 182 subtests passed**; нагрузка
  164 → 165: `+app/thermogar_mcp_server.py`).

## Ключевые числа (316L на `jm_fe`, 900 °C)

| Величина | Значение |
|---|---|
| Фазовые доли NP | FCC_A1 0.979769 + CHI_A12 0.018869 + M23C6 0.001362 |
| Главная фаза | FCC_A1 |
| E (сплав, 27-Б/28-Б) | 128,317 ГПа |
| λ (сплав) | 25,120 Вт/(м·К) |
| Hall–Petch k | 0,220 МПа·м^½ (покр. 0,9798); σ_y = 69,57 МПа при d = 10 мкм |
| Ползучесть 100 МПа (FCC-FE, SFE coefficient=2) | ε̇ = 7,21·10⁻⁶ 1/с, t_r = 3,51 ч |
| Кривая течения ε=0.1, ε̇=3.33·10⁻⁵ | DDG = 136,835 МПа, DDC = 137,957 МПа → DDG/deform |
| Отпуск 500 °C, 1 ч (C=0.023) | YS = 569,73 / TS = 806,12 МПа / Hv = 255,23 / HRc = 21,99 |
| SFE (coefficient=2, 28-З) | γ = 150,08 мДж/м², ΔG = 2616,66 Дж/моль |

Равновесные доли — репродукция волны 28-Г; E/λ/Hall–Petch — смесь по фазам
слоя 28-Б (E сплава больше E матрицы FCC из 28-Г, это разные величины).
Ползучесть/DDC посчитаны с SFE после калибровки 28-З (`coefficient=2`), поэтому
числа отличаются от примера 28-В (там `coefficient=1`); DDG от SFE не зависит и
совпадает с 28-В (136,835 ≈ 136,84). SFE 150,08 = 2 × 75,041 (множитель 2 формы
γ=2ρΔG+2σ, 28-З). Демо-скрипт прогоняет все девять инструментов.

# Implementation Plan: Чистая установка 0.7.0 — пустой старт и healthcheck

**Branch**: `wave32-clean` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Два связанных дефекта выпуска 0.7.0: (1) на свежем старте с `jm_ni` и пустым составом
«Кинетика → Выделения» поднимает `UserValueError` («Укажите хотя бы одну добавку»), который
пишется в `errors.jsonl` как ошибка; (2) `launcher.pyw` не успевает дождаться готовности
`script-health-check` за 240 с (exit 8), поэтому healthcheck не даёт HEALTHY. Чиним пустой старт
(подсказка вместо исключения), измеряем и чиним таймаут launcher, пересобираем установщик 0.7.0.

## Technical Context

**Language/Version**: Python (Streamlit-приложение) + PowerShell (сборка).

**Primary Dependencies**: `app/thermogar_precipitation.py` (секция «Кинетика»),
`packaging/launcher.pyw` (`_discover_ui`, `_http_health`, `script-health-check`),
`packaging/healthcheck.py`, `packaging/build_installer.ps1`, рантайм `runtime-clean-3119`.

**Testing**: `test_wave21_m`, `test_ui_h`, `test_wave15_z`, `test_precipitation_grid`,
`test_version_consistency`, `test_wave21_x`, `test_ui_databases_jm`; новый тест пустого старта.

## Constitution Check

- **I (данные)**: байты `databases/` не меняются; расчёты не меняются (только пустой старт).
- **II (ничего не удаляем)**: лишнее — в `_to_delete/wave32_b/` с sha256.
- **III (число с доказательством)**: замеры script-health-check (время, exit code) — из команд.
- **IV (ворота)**: версия 0.7.0 не меняется; тег/публикация — вне волны.
- **V (слова экрана)**: новая подсказка пустого состава — отметить как черновик на «да» владельца;
  правка «семи → девяти» — фактическая, отмечена в отчёте.
- **VI (одно дерево)**: worktree `wave32-clean`; в `main` не сливаем.

## Project Structure

```text
specs/038-clean-install/{spec,plan,tasks}.md
app/thermogar_precipitation.py        # пустой состав → подсказка, не UserValueError
app/ThermoGar_app.py                  # сайдбар «девяти разделам»
packaging/launcher.pyw                # (если потребуется) причина таймаута
tools/test_wave21_m.py, tools/test_ui_h.py  # обновление ожиданий пустого состава
results/wave32_b/, tasks/WAVE32_B_REPORT.md, tasks/WAVE32_B_OTCHET_RUKOVODITELU.md, tasks/REGISTER.md
dist/ThermoGar-0.7.0-win64.exe        # пересборка, новый sha256
```

## Риски

1. Таймаут launcher — не пустой старт, а сон машины (рантайм `-B`, холодный рендер > 240 с).
   Если так — исправлять бюджет launcher (`UI_DISCOVERY_SECONDS`) или документировать.
2. Новый текст подсказки требует «да» владельца (конституция V) — отметить в отчёте.
3. `smoke_installed.ps1` требует UAC — в headless-сессии окно может быть недоступно; тогда
   документировать команду для владельца и проверку вручную.

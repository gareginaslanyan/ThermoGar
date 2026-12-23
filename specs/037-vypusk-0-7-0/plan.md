# Implementation Plan: Версия 0.7.0 + сборка + проверка на чистой папке

**Branch**: `wave32-version` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Поднять версию 0.6.0 → 0.7.0 в 14 файлах (код, документы, оболочка, тест-пин), пересобрать HTML
руководства и оболочку Tauri, собрать установщик, проверить на чистой папке (установка →
healthcheck → приложение → снимки), прогнать тесты, оформить отчёты и запушь ветку. Тег/публикация
и слияние в `main` — вне этой волны.

## Technical Context

**Language/Version**: Python (Streamlit-приложение) + Rust/Tauri 2 (оболочка) + PowerShell (сборка).

**Primary Dependencies**: `packaging/build_installer.ps1` (+ `stage_payload.ps1`, `generate_notices.ps1`),
`tools/make_guide_screens.py --html`, `cargo` 1.99.1, NSIS (makensis), рантайм `runtime-clean-3119`.

**Storage**: git worktree `D:\Pets\ThermoGar-w32v` (ветка `wave32-version` от `main` `7abefbd2`).

**Testing**: `tools/test_version_consistency.py`, `tools/test_wave21_x.py`, `tools/test_ui_databases_jm.py`,
`packaging/healthcheck.py`, `packaging/smoke_installed.ps1`.

**Target Platform**: Windows (настольное приложение + NSIS-установщик).

**Performance Goals**: сборка установщика ~10 мин (стадия + makensis + хеш); установка/healthcheck —
минуты (первый запуск ~70 с).

**Constraints**: машина засыпает — длинные прогоны в фон; `PYTHONHASHSEED=0`; байты баз не менять;
ничего не удалять.

## Constitution Check

- **I (данные)**: байты `databases/` не меняются — только версионные строки в коде/документах.
- **II (ничего не удаляем)**: старый HTML не удаляется физически насовсем, а переименовывается
  (git mv); лишнего не создаём.
- **III (число с доказательством)**: SHA-256/размер/нагрузка — из команд, а не из памяти; тесты
  численные.
- **IV (ворота)**: все пункты ворот до версии закрыты (см. `tasks/DOROZHNAYA_KARTA_VYPUSKA.md`);
  тег/публикация — отдельная волна.
- **V (слова экрана)**: тексты экрана не меняются, кроме строки номера версии в подписи боковой
  панели.
- **VI (одно дерево)**: работа в worktree `wave32-version`; в `main` не сливаем; мастер принимает.

## Project Structure

```text
specs/037-vypusk-0-7-0/{spec,plan,tasks}.md
app/thermogar_release_policy.py          # APP_STAGE / APP_VERSION
app/ThermoGar_app.py                     # подпись боковой панели
packaging/{product-version.json,build_installer.ps1}
desktop/src-tauri/{Cargo.toml,tauri.conf.json,Cargo.lock}
tools/{make_guide_screens.py,test_wave21_x.py}
README.md, USER_GUIDE_THERMOGAR.md, QUICK_START_THERMOGAR.md, docs/FEATURES.md, docs/guide/README.md
docs/guide/ThermoGar_Guide_0.6.0.html -> ThermoGar_Guide_0.7.0.html
results/wave32_v/, tasks/WAVE32_V_REPORT.md, tasks/WAVE32_V_OTCHET_RUKOVODITELU.md, tasks/REGISTER.md
dist/ThermoGar-0.7.0-win64.exe (+ .build.json)
```

## Риски

1. Пересборка оболочки: если cargo в worktree не переиспользует кэш `target/` (абсолютные пути в
   отпечатках) — полная пересборка зависимостей (в фон). Падение — версия ресурса exe остаётся
   0.6.0 (отступление, назвать в отчёте).
2. Проверка на чистой папке требует установки в `%ProgramFiles%` (повышение) и порта UI — если
   среда/порты заняты, healthcheck/smoke отложить или задокументировать.
3. Снимки — модель не видит изображения: проверяются программно (файл не пуст, приложение живо),
   визуально — мастер.

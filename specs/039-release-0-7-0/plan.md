# Implementation Plan: Выпуск 0.7.0 — CHANGELOG и релизный коммит

**Branch**: `wave33-release` | **Date**: 2026-12-24 | **Spec**: [spec.md](./spec.md)

## Summary

Записать раздел `## 0.7.0 — 2026-12-24` первой секцией `CHANGELOG.md` в стиле 0.6.0 (абзац-суть,
блоки с жирным началом), сверив каждую позицию с отчётами волн 27–32 и дорожной картой; доказать
неизменность кода/версии/баз (`git diff`, `git grep`); прогнать `test_version_consistency`;
оформить `results/wave33_r/`, отчёты и строку REGISTER; закоммитить в `wave33-release` и запушить
без тега.

## Technical Context

**Language/Version**: Markdown (документы), git.

**Primary Dependencies**: git worktree `D:\Pets\ThermoGar-w33r` (ветка `wave33-release` от `main`
`21b0ee60`), `tools/test_version_consistency.py` (Python `D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`).

**Storage**: worktree `D:\Pets\ThermoGar-w33r`; в `main` не сливаем.

**Testing**: `python -B -X utf8 tools/test_version_consistency.py` (PYTHONHASHSEED=0).

**Target Platform**: Windows.

**Constraints**: тег не ставить; код/версию/базы не менять; ничего не удалять; `CHANGELOG.md` —
только новая секция сверху.

## Constitution Check

- **I (данные)**: байты баз не трогаются — правки только в `CHANGELOG.md` и новых
  `specs/tasks/results`.
- **II (ничего не удаляем)**: файлы не удаляются.
- **III (число с доказательством)**: каждая позиция CHANGELOG — из отчётов/дорожной карты; версия
  0.7.0 и размер установщика (158 395 589 Б) — из `WAVE32_B_OTCHET_RUKOVODITELU.md`.
- **IV (ворота)**: ворота до выпуска закрыты (smoke 8/8 PASS, healthcheck HEALTHY); тег — за мастером.
- **V (слова экрана)**: текстов экрана не меняем.
- **VI (одно дерево)**: работа в worktree `wave33-release`; в `main` не сливаем.

## Project Structure

```text
specs/039-release-0-7-0/{spec,plan,tasks}.md
CHANGELOG.md                              # + ## 0.7.0 — 2026-12-24
tasks/WAVE33_R_REPORT.md, tasks/WAVE33_R_OTCHET_RUKOVODITELU.md, tasks/REGISTER.md
results/wave33_r/
```

## Риски

1. CHANGELOG вне нагрузки установщика — `test_version_consistency` не затрагивает.
2. `git grep 0.6.0` даёт много исторических совпадений — критерий: только не поставляемые файлы.

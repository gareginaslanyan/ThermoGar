# Implementation Plan: Design research — layout/spacing

**Branch**: `wave30-design-research` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Волна-ресёрч без правок кода: собрать нормы layout/spacing из 6 дизайн-систем, сравнить их, перенести на ThermoGar (Streamlit 1.62) и дать проверяемый чек-лист для будущей Дизайн-30. Технический подход — извлечение текста источников (markdown/SSR-рендер/headless-рендер), фиксация тезисов с ссылками, честная пометка недоступных источников (правило «Источники»).

## Technical Context

**Language/Version**: — (код не пишется); анализ читает `app/*.py`, `app/style.css`, `.streamlit/config.toml`, `app/thermogar_palette.py`.

**Primary Dependencies**: Streamlit 1.62.0 (приложение), curl/Playwright 1.62 из `.venv-windows` (только для извлечения источников).

**Storage**: — (документы в `tasks/`, `results/wave30_design_research/`, `specs/032-design-research/`).

**Testing**: — (кода нет); приёмка по критериям `spec.md` (SC-001…SC-007).

**Target Platform**: документ; ThermoGar — desktop-браузер (Streamlit).

**Project Type**: research/documentation.

**Performance Goals**: — .

**Constraints**: не менять `app/`, `databases/`, версию/установщик; не сливать в `main`; числа без источника не подставлять.

**Scale/Scope**: 6 источников → 1 основной документ + выдержки + отчёт руководителя.

## Constitution Check

Соответствует `tasks/RULES.md` и `.specify/memory/constitution.md`:
- Данные неизменны — `databases/` не трогаем (SC-006).
- Ничего не удаляем — только новые файлы.
- Число с доказательством — тезисы только из текста доступных источников (FR-001, SC-007).
- Слова экрана после «да» — правок слов экрана нет (только предложения).
- Волна = дерево + мастер-приёмка — ветка `wave30-design-research`, worktree `D:\Pets\ThermoGar-wdres`.

## Project Structure

```text
specs/032-design-research/
├── spec.md              # этот пакет: цель, критерии приёмки
├── plan.md              # этот файл
├── tasks.md             # выполняемые шаги (с отметками [x])
└── research.md          # (необязательно; тезисы живут в tasks/DESIGN_RESEARCH_LAYOUT.md)

tasks/
├── DESIGN_RESEARCH_LAYOUT.md            # основной документ
└── WAVE30_DESIGN_RESEARCH_OTCHET_RUKOVODITELU.md

results/wave30_design_research/
├── sources.md           # сводка: статус каждого источника + ссылки
├── excerpts_apple.md
├── excerpts_fluent.md
├── excerpts_material.md
├── excerpts_atlassian_tokens.md
├── excerpts_carbon.md   # честная пометка «не извлечено»
└── excerpts_x_post.md   # честная пометка «недоступен»
```

## Complexity Tracking

Нарушений нет.

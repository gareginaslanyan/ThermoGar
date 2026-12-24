# Волна 33-Р — выпуск 0.7.0: CHANGELOG и релизный коммит

Дата: 24.12.2026. Ветка `wave33-release` (от `main` `21b0ee60`), worktree
`D:\Pets\ThermoGar-w33r`. В `main` не сливалось; тег v0.7.0 НЕ ставился.

## Spec Kit

`specs/039-release-0-7-0/{spec,plan,tasks}.md` — spec.md (требования + измеримые критерии
SC-001…SC-005) → plan.md → tasks.md → implement.

## Что сделано

1. **CHANGELOG 0.7.0.** В `CHANGELOG.md` первой секцией добавлен `## 0.7.0 — 2026-12-24` в
   стиле 0.6.0: абзац-суть + 11 блоков с жирным началом. Каждая позиция сверена с отчётами волн
   27–32 и `tasks/DOROZHNAYA_KARTA_VYPUSKA.md`; неподтверждённое не писалось. Перечень блоков — в
   отчёте руководителю.
2. **Проверка неизменности.**
   - `git diff main...HEAD --stat` — только `CHANGELOG.md` + `specs/039-release-0-7-0/*` (после
     финального docs-коммита ещё `tasks/WAVE33_R_*`, `tasks/REGISTER.md`, `results/wave33_r/`);
     ни одного файла кода/версии/баз.
   - `git grep -n "0\.6\.0"` вне исторических путей (`tasks/`, `results/`, `specs/`, `CHANGELOG.md`,
     `HANDOFF.md`) — только `desktop/src-tauri/Cargo.lock` (сторонние пакеты `ico` 0.6.0,
     `ndk-sys` 0.6.0+11769913, `urlpattern` 0.6.0). Поставляемых файлов нет.
3. **Тест.** `tools/test_version_consistency.py` — 190 passed (нагрузка не изменилась).
4. **Оформление.** `results/wave33_r/`, отчёты, строка REGISTER «Выпуск 0.7.0».

## Строки тестов (дословно)

```
$ python -m pytest tools/test_version_consistency.py -q
........................................................................ [ 37%]
........................................................................ [ 75%]
..............................................                           [100%]
190 passed in 4.43s
```

(Повторный прогон в `results/wave33_r/test_version_consistency.txt` — те же 190 passed.)

## Файлы

- `CHANGELOG.md`, `specs/039-release-0-7-0/{spec,plan,tasks}.md`
- `tasks/WAVE33_R_REPORT.md` (этот), `tasks/WAVE33_R_OTCHET_RUKOVODITELU.md`, `tasks/REGISTER.md`
- `results/wave33_r/{README.md,test_version_consistency.txt,grep_0_6_0.txt,diff_main_head.txt}`

## git log --oneline (ветка, на момент отчёта)

```
924a8d46 feat(33): CHANGELOG 0.7.0 + Spec Kit 039
21b0ee60 docs(25): смоук 0.7.0 OVERALL PASS (8/8), ворота до выпуска закрыты
```

## git status --short (на момент отчёта, до коммита отчёта)

```
 M tasks/REGISTER.md
?? results/wave33_r/
?? tasks/WAVE33_R_OTCHET_RUKOVODITELU.md
?? tasks/WAVE33_R_REPORT.md
```

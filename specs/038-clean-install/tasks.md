# Tasks: Чистая установка 0.7.0 — пустой старт и healthcheck

**Input**: `specs/038-clean-install/spec.md`, `plan.md`.

## Format: `[ID] [P?] Описание`; выполнение помечается `[x]`.

## Phase 1: Пустой старт и сайдбар

- [x] T001 `app/thermogar_precipitation.py` — пустой состав (не demo) → `st.info`-подсказка +
  `return`, без `_composition_vectors`/`UserValueError`.
- [x] T002 `app/ThermoGar_app.py` — сайдбар «девяти рабочим разделам» (было «семи»).
- [ ] T003 Обновить ожидания пустого состава в `tools/test_wave21_m.py` и `tools/test_ui_h.py`;
  новый тест пустого старта jm_ni (нет UserValueError, есть подсказка).

## Phase 2: healthcheck на чистой папке

- [ ] T004 Замерить: сколько идёт первый прогон (script-health-check), где висит; воспроизвести
  таймаут launcher (exit 8) на распакованном stage.
- [ ] T005 Исправить причину таймаута (launcher.pyw и/или прогрев) и довести
  `healthcheck.py --json` до HEALTHY.
- [ ] T006 `smoke_installed.ps1` — прогнать (все шаги PASS) или задокументировать UAC + ручная
  проверка (распакованный stage → запуск из чужого cwd → health → stop).

## Phase 3: Пересборка и тесты

- [ ] T007 Пересобрать установщик `build_installer.ps1 -Version 0.7.0`; новый размер/sha256;
  положить в `dist` основного дерева.
- [ ] T008 Тесты: `test_version_consistency` (190), `test_wave21_x` (6), `test_ui_databases_jm`
  (11+182), затронутые + новый тест пустого старта.

## Phase 4: Оформление и пуш

- [ ] T009 `results/wave32_b/`, `tasks/WAVE32_B_REPORT.md`, `tasks/WAVE32_B_OTCHET_RUKOVODITELU.md`,
  строка REGISTER (32-Б).
- [ ] T010 Commit + push `wave32-clean`; `git log --oneline` и `git status --short` в отчёте.

## Notes

- Расчёты/байты `databases/`/версию 0.7.0 не менять; тег/публикацию не делать; ничего не удалять.
- Новая подсказка пустого состава — черновик на «да» владельца (конституция V).

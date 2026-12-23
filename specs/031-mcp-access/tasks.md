# Tasks: MCP-доступ пользователя — сетевой транспорт с токеном и настройки

**Input**: spec.md, plan.md (specs/031-mcp-access/).

**Tests**: включены (задание требует). Запуск из корня worktree `D:\Pets\ThermoGar-w30mcp`:

```powershell
$env:PYTHONHASHSEED='0'
$env:THERMOGAR_STATE_ROOT='D:\Pets\ThermoGar-w30mcp\_test_state'   # для UI-тестов вне MSIX
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools/test_mcp_access.py tools/test_mcp_server.py tools/test_version_consistency.py -v
```

## Phase 1: Настройки и токен (stdlib-only)

- [ ] T001 [P] Создать `app/thermogar_mcp_access.py`: `DEFAULT_HOST="127.0.0.1"`,
  `DEFAULT_PORT`, `TOKEN_BYTES=32`, `generate_token()` (`secrets.token_urlsafe(32)`),
  `default_settings()`, `load_settings(paths)`, `save_settings(paths, settings)`
  (атомарно, 0o600), `sanitize_settings()` (host принудительно 127.0.0.1, порт 1..65535),
  `ensure_token()`, путь `paths.workspace_root / "mcp_access.json"`.
- [ ] T002 [P] Добавить поле `mcp_access_path` в `app/thermogar_paths.py` (без
  изменения существующих полей и поведения).

## Phase 2: Streamable HTTP в сервере

- [ ] T003 [US1] В `app/thermogar_mcp_server.py` разбить `_handle` на
  `dispatch(message) -> dict | None`; `main()` (stdio) пишет результат через `_send`.
  Поведение stdio не меняется.
- [ ] T004 [US1] Добавить `run_http_server()`: `ThreadingHTTPServer` на
  `127.0.0.1:<port>`, `daemon_threads`; `enabled=false` → печать в stderr и выход без
  bind; обработчик `/mcp` (POST/GET) с Bearer-авторизацией (`secrets.compare_digest`),
  лимитом `MAX_INPUT_BYTES` (413), `Cache-Control: no-store`, `MCP-Protocol-Version`,
  `401`+`WWW-Authenticate`, `403` на нелокальный Origin; настройки читаются на каждый
  запрос; `--http` в `main()`.

## Phase 3: Раздел настроек в приложении

- [ ] T005 [US2] В `app/ThermoGar_app.py` добавить 9-ю вкладку «Настройки» с
  подразделом «MCP-доступ»: статус, вкл/выкл, адрес/порт, поле токена
  (показать/скрыть, скопировать, сгенерировать заново), готовые конфиги stdio/HTTP,
  предупреждения. Подписи — черновики (`# Подписи — черновики`).
- [ ] T006 [US2] Рендер безопасен на каждом прогоне: только чтение настроек и проба
  порта с таймаутом; записи/spawn — только по клику кнопок.

## Phase 4: Тесты

- [ ] T007 [US1] `tools/test_mcp_access.py`: `test_no_token_401`, `test_initialize_and_tools_list_with_token`,
  `test_wrong_token_401`, `test_token_not_in_logs`, `test_regenerate_invalidates_old`,
  `test_disabled_does_not_listen`, `test_binds_localhost_only`, `test_generate_token_length`,
  `test_request_size_limit_413`.
- [ ] T008 [US2] `tools/test_mcp_access.py` AppTest: `test_settings_section`
  (вкладка «Настройки», подраздел «MCP-доступ», статус, переключатель, поле токена,
  конфиги stdio/HTTP).

## Phase 5: Документация и поставка

- [ ] T009 Обновить `USER_GUIDE_THERMOGAR.md` §10: как включить, где взять токен, как
  вставить конфиг (stdio и HTTP), что нужно для HTTP.
- [ ] T010 Обновить `tools/test_version_consistency.py`: нагрузка 169 → 170
  (+`app/thermogar_mcp_access.py`) и комментарий-историю.
- [ ] T011 Добавить строку 30-З в `tasks/REGISTER.md` (таблица «Волна 30 — ворота 0.7.0»).

## Phase 6: Прогоны и отчёты

- [ ] T012 Прогнать `test_mcp_access.py`, `test_mcp_server.py`, `test_version_consistency.py`;
  занести журналы в `results/wave30_mcp_access/`.
- [ ] T013 Оформить `results/wave30_mcp_access/README.md`, `tasks/WAVE30_Z_REPORT.md`,
  `tasks/WAVE30_Z_OTCHET_RUKOVODITELU.md` (вердикт, ветка/хеш, доказательства по
  каждому критерию, проверено/не проверено, риски, файлы, `git log --oneline`,
  `git status --short`).
- [ ] T014 Коммит в `wave30-mcp-access`, push на GitHub; в `main` не сливать.

## Dependencies & Execution Order

- T001, T002 — параллельно (разные файлы). T003/T004 зависят от T001 (импорт
  `thermogar_mcp_access`). T005/T006 зависят от T001. T007/T008 — после T003–T006.
  T009–T011 — после реализации. T012–T014 — финал.

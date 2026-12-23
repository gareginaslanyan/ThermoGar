# Волна 30-З — отчёт: сетевой MCP-доступ с токеном и настройки

Дата: 23.12.2026. Ветка `wave30-mcp-access`, база `main` = `64be359d`.
В `main` не сливалось; основной каталог не менялся.

## Вердикт одной строкой

Готово: к stdio MCP-серверу 30-Д добавлен сетевой транспорт Streamable HTTP
(`--http`) на `127.0.0.1` с Bearer-токеном (`secrets.token_urlsafe(32)`,
по умолчанию выключен, без/с чужим токеном — 401), добавлен раздел
«Настройки → MCP-доступ» в приложении и обновлён §10 руководства; тесты зелёные.

## Спецификация (Spec Kit)

* `specs/031-mcp-access/spec.md` — требования и 11 измеримых критериев приёмки (SC-001…SC-011);
* `specs/031-mcp-access/plan.md` — план и решения;
* `specs/031-mcp-access/tasks.md` — задачи (T001…T014).

## Что сделано

### 1. Сетевой транспорт Streamable HTTP (`app/thermogar_mcp_server.py`)

* Рефактор: диспетчер вынесен в `dispatch(message) -> dict | None` — общий для
  stdio и HTTP; stdio-цикл (`_run_stdio`) пишет результат, поведение stdio не
  изменилось (регрессия `test_mcp_server.py` зелёная).
* Режим `--http` (`run_http_server`): `ThreadingTCPServer` на `127.0.0.1:<порт>`
  из настроек, один endpoint `/mcp` (POST + GET), `daemon_threads`.
* Авторизация до чтения тела: `Authorization: Bearer <токен>`, сравнение
  `secrets.compare_digest`; нет/чужой токен → HTTP 401 + `WWW-Authenticate: Bearer`.
* Настройки читаются **на каждый запрос**: перегенерация токена инвалидирует
  старый сразу; `enabled=false` → 503; между запросами сервер опрашивает флаг
  и при выключении закрывает сокет (порт освобождается).
* Лимит запроса `MAX_INPUT_BYTES` (4 МиБ): `Content-Length` больше лимита → 413
  (тело дренируется ограниченно, чтобы клиент прочитал ответ без RST).
* Заголовки: `Cache-Control: no-store`, `X-Content-Type-Options: nosniff`,
  `MCP-Protocol-Version`, `Connection: close`. Таймаут тяжёлого вызова — общий
  `THERMOGAR_MCP_TIMEOUT_SECONDS`.
* Отклонение нелокального `Origin` (403) — защита от DNS rebinding, сверх задания.

### 2. Настройки и токен (`app/thermogar_mcp_access.py`, новый)

* Только стандартная библиотека (+ `thermogar_paths`): `load_settings`,
  `save_settings` (атомарно, temp + `os.replace`, 0o600), `sanitize_settings`
  (host принудительно 127.0.0.1, порт 1..65535), `generate_token`
  (`secrets.token_urlsafe(32)` = 43 символа), `ensure_token`.
* Файл состояния `%LOCALAPPDATA%\ThermoGar\workspace\mcp_access.json` — вне
  репозитория, в коммиты не попадает. Поле `mcp_access_path` добавлено в
  `ThermoGarPaths` (существующие поля/поведение не тронуты).

### 3. Раздел «Настройки → MCP-доступ» (`app/ThermoGar_app.py`)

Новая 9-я вкладка «Настройки» с подразделом «MCP-доступ»:
статус (выкл/работает — проба порта), переключатель вкл/выкл (+ best-effort
подъём сервера отдельным процессом), адрес/порт (порт редактируется), поле
токена (показать/скрыть, копирование кнопкой блока `st.code`, сгенерировать
заново), готовые конфиги stdio и HTTP, предупреждения (токен = все девять
инструментов; не передавать; только локально). Подписи — **черновики** на «да»
владельца (конституция V); слово «JMatPro» на экран не попадает.

### 4. Руководство §10 (`USER_GUIDE_THERMOGAR.md`)

Обновлено: два транспорта (stdio/HTTP), команда `--http`, «Сетевой доступ
(Streamable HTTP)» — как включить, где взять токен, что нужно для HTTP, готовый
сетевой конфиг.

## Доказательства по критериям приёмки (spec.md)

| Критерий | Да/нет | Чем доказано |
|---|---|---|
| SC-001 без токена → 401 | да | `tools/test_mcp_access.py::test_no_token_401` |
| SC-002 с токеном → initialize/tools/list (9) | да | `test_initialize_and_tools_list_with_token` |
| SC-003 чужой токен → 401 | да | `test_wrong_token_401` |
| SC-004 токен не в логах | да | `test_token_not_in_logs` (stdout+stderr) |
| SC-005 перегенерация инвалидирует старый | да | `test_regenerate_invalidates_old` |
| SC-006 выключенный не слушает порт | да | `test_disabled_does_not_listen` |
| SC-007 раздел «Настройки → MCP-доступ» | да | `test_settings_section` (AppTest) |
| SC-008 токен ≥ 32 байт (`len==43`) | да | `test_generate_token_length` |
| SC-009 только 127.0.0.1 | да | `test_binds_localhost_only` |
| SC-010 лимит 4 МиБ → 413 | да | `test_request_size_limit_413` |
| SC-011 version_consistency 169 → 170 | да | `test_version_consistency.py` (188 passed) |

Строки тестов (полные журналы — `results/wave30_mcp_access/test_*.txt`):

* `tools/test_mcp_access.py` — **10 passed** (9 HTTP-тестов подпроцессом + 1
  AppTest-тест раздела настроек, 279.76s);
* `tools/test_mcp_server.py` — **9 passed in 49.60s** (stdio-регрессия 30-Д);
* `tools/test_version_consistency.py` — **188 passed** (нагрузка 169 → 170:
  +`app/thermogar_mcp_access.py`).

## Что проверено / не проверено

Проверено: 401 без/с чужим токеном; initialize/tools/list с верным токеном
(9 инструментов); токен отсутствует в stdout/stderr сервера; перегенерация
инвалидирует старый; выключенный сервер завершается без bind; сервер слушает
127.0.0.1; длина токена 43; 413 на тело > 4 МиБ; раздел настроек рендерится в
AppTest (вкладка «Настройки», подраздел «MCP-доступ», статус/адрес, переключатель,
порт, готовый конфиг); stdio-регрессия и состав поставки.

Не проверено: живой агентский клиент (Claude Desktop/Cursor) — совместимость
проверена протокольно (рукопожатие/список по HTTP подпроцессом); реальный запуск
сервера кнопкой «включить» из работающего приложения (спавн best-effort, проверен
косвенно: сервер по `--http` поднимается и отвечает); `ttt_cct`/`reaus` через HTTP
(зовут те же функции, что и stdio).

## Риски и что осталось

* **Отступление от спецификации Authorization** (spec 2025-06-18 советует OAuth
  2.1 / Dynamic Client Registration): задание явно задаёт статический
  Bearer-токен, поэтому полный OAuth-поток не реализован. Названо отдельно
  (RULES: расхождение задания и правила называется в отчёте).
* **GET-стрим**: сервер без серверных сообщений открывает SSE-поток и сразу
  закрывает его (метод поддерживается, но уведомлений нет).
* **Порт по умолчанию 8301**: при занятости «включить» не даёт «работает» —
  статус честно остаётся «выкл».
* Подписи раздела настроек — черновики до «да» владельца (конституция V);
  Дизайн-30 — следующая волна.
* `ttt_cct`/`reaus` (стальные pycalphad-сканы) по HTTP не гонялись — как в 30-Д.

## Файлы

* `app/thermogar_mcp_access.py` (новый) — настройки/токен;
* `app/thermogar_mcp_server.py` — `dispatch()` + Streamable HTTP `--http`;
* `app/thermogar_paths.py` — поле `mcp_access_path`;
* `app/ThermoGar_app.py` — вкладка «Настройки → MCP-доступ»;
* `tools/test_mcp_access.py` (новый), `tools/test_version_consistency.py` (169→170);
* `USER_GUIDE_THERMOGAR.md` §10; `tasks/REGISTER.md` (строка 30-З);
* `specs/031-mcp-access/{spec,plan,tasks}.md`; `results/wave30_mcp_access/`.

## git log --oneline и git status --short (дословно)

```
c20bc517 feat(30-З): Streamable HTTP MCP-доступ с Bearer-токеном + раздел «Настройки → MCP-доступ»
```

Последний коммит ветки — docs-коммит с этим отчётом, отчётом руководителю и
строкой реестра 30-З. `git status --short` на конец работы — пусто (всё
закоммичено; `git log --oneline main..HEAD` показывает два коммита: feat выше
плюс docs-коммит).

# Волна 30-З — отчёт руководителю проекта

Дата: 23.12.2026. Ветка `wave30-mcp-access` (будет запушена), база `main` = `64be359d`.
В `main` не сливалось; основной каталог не менялся.

## Вердикт одной строкой

Готово: к stdio MCP-серверу 30-Д добавлен сетевой транспорт Streamable HTTP
(`--http`) на `127.0.0.1` с Bearer-токеном (по умолчанию выключен; без/с чужим
токеном — 401; токен `secrets.token_urlsafe(32)` хранится в пользовательском
состоянии вне репозитория и в логи не пишется; перегенерация инвалидирует
старый), добавлен раздел «Настройки → MCP-доступ» в приложении и обновлён §10
руководства; тесты зелёные.

## Ветка и хеш

* Ветка `wave30-mcp-access`; база `main` = `64be359d`.
* Коммит кода `c20bc517` (feat); отчёт, отчёт руководителю и строка реестра —
  последний docs-коммит ветки.

## Что сделано

| Часть | Файлы | Суть |
|---|---|---|
| Streamable HTTP | `app/thermogar_mcp_server.py` | `--http` на `127.0.0.1:<порт>`, endpoint `/mcp` (POST+GET), Bearer-авторизация (`secrets.compare_digest`), лимит 4 МиБ (413), таймаут, `Cache-Control: no-store`, `MCP-Protocol-Version`, отклонение нелокального `Origin`; диспетчер `dispatch()` общий для stdio/HTTP |
| Настройки/токен | `app/thermogar_mcp_access.py` (новый) | `load/save_settings`, `generate_token` (`token_urlsafe(32)`=43 симв.), файл `%LOCALAPPDATA%\ThermoGar\workspace\mcp_access.json` вне репозитория |
| Раздел настроек | `app/ThermoGar_app.py` | 9-я вкладка «Настройки → MCP-доступ»: статус, вкл/выкл, порт, токен (показать/скрыть/скопировать/сгенерировать), конфиги stdio+HTTP, предупреждения. Подписи — **черновики** на «да» владельца |
| Руководство | `USER_GUIDE_THERMOGAR.md` §10 | как включить, где токен, как вставить конфиг, что нужно для HTTP |

## Доказательства по критериям приёмки

Спецификация: `specs/031-mcp-access/spec.md` (SC-001…SC-011). По каждому — «да»:

| Критерий | Да/нет | Доказательство |
|---|---|---|
| SC-001 без токена → 401 | да | `test_no_token_401` |
| SC-002 с токеном → initialize/tools/list (9) | да | `test_initialize_and_tools_list_with_token` |
| SC-003 чужой токен → 401 | да | `test_wrong_token_401` |
| SC-004 токен не в логах | да | `test_token_not_in_logs` |
| SC-005 перегенерация инвалидирует старый | да | `test_regenerate_invalidates_old` |
| SC-006 выключенный не слушает порт | да | `test_disabled_does_not_listen` |
| SC-007 раздел «Настройки → MCP-доступ» | да | `test_settings_section` (AppTest) |
| SC-008 токен ≥ 32 байт | да | `test_generate_token_length` (`len==43`) |
| SC-009 только 127.0.0.1 | да | `test_binds_localhost_only` |
| SC-010 лимит 4 МиБ → 413 | да | `test_request_size_limit_413` |
| SC-011 version_consistency 169 → 170 | да | `test_version_consistency.py` 188 passed |

Строки тестов (полные журналы — `results/wave30_mcp_access/test_*.txt`):

* `tools/test_mcp_access.py` — **10 passed** (9 HTTP + 1 AppTest, 279.76s);
* `tools/test_mcp_server.py` — **9 passed in 49.60s** (stdio 30-Д не сломан);
* `tools/test_version_consistency.py` — **188 passed** (нагрузка 169 → 170).

## Что проверено / не проверено

Проверено: рукопожатие и список инструментов по HTTP с токеном; 401 без/с чужим
токеном; токен отсутствует в stdout/stderr; перегенерация инвалидирует старый;
выключенный сервер не слушает порт; только 127.0.0.1; длина токена; 413; раздел
настроек рендерится; stdio-регрессия; состав поставки.

Не проверено: живой агентский клиент (совместимость — протокольно); запуск
сервера кнопкой «включить» из работающего приложения (spawn best-effort);
`ttt_cct`/`reaus` по HTTP (те же функции, что stdio).

## Риски и что осталось

* Отступление от спецификации Authorization (OAuth 2.1) — задание задаёт
  статический Bearer-токен; полный OAuth-поток не реализован (названо в отчёте).
* Подписи раздела — черновики до «да» владельца; Дизайн-30 — следующая волна.
* Порт по умолчанию 8301; при занятости статус честно «выкл».

## Где лежит

* `app/thermogar_mcp_server.py` (HTTP), `app/thermogar_mcp_access.py` (новый),
  `app/thermogar_paths.py`, `app/ThermoGar_app.py`;
* `tools/test_mcp_access.py` (новый), `tools/test_version_consistency.py`;
* `specs/031-mcp-access/`, `results/wave30_mcp_access/`, `USER_GUIDE_THERMOGAR.md` §10;
* `tasks/WAVE30_Z_REPORT.md` (полный отчёт), `tasks/REGISTER.md` (строка 30-З),
  этот файл.

## git log --oneline и git status --short (дословно)

```
c20bc517 feat(30-З): Streamable HTTP MCP-доступ с Bearer-токеном + раздел «Настройки → MCP-доступ»
```

Последний коммит ветки — docs-коммит с этим отчётом и строкой реестра 30-З.
`git status --short` на конец работы — пусто (всё закоммичено).

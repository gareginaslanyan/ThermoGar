# Implementation Plan: MCP-доступ пользователя — сетевой транспорт с токеном и настройки

**Branch**: `wave30-mcp-access` | **Date**: 2026-12-23 | **Spec**: [spec.md](./spec.md)

## Summary

Добавить к существующему stdio MCP-серверу `app/thermogar_mcp_server.py` сетевой
транспорт Streamable HTTP на `127.0.0.1` с Bearer-токеном, и раздел
«Настройки → MCP-доступ» в приложении. Токен (≥ 32 байт, `secrets.token_urlsafe`)
хранится в пользовательском состоянии вне repo, в логах не светится, перегенерация
инвалидирует старый. Доступ по умолчанию выключен. Новый модуль
`app/thermogar_mcp_access.py` — единый источник настроек/токена для приложения и
сервера (только стандартная библиотека).

## Technical Context

**Language/Version**: Python 3.x (venv `.venv-windows`), запуск `-B -X utf8`, `PYTHONHASHSEED=0`.

**Primary Dependencies**: Streamlit (AppTest), стандартная библиотека
(`http.server`, `socketserver`, `secrets`, `json`, `socket`); расчётные модули JMatPro
27-Б…27-З импортируются лениво (как в 30-Д).

**Storage**: файл `%LOCALAPPDATA%\ThermoGar\workspace\mcp_access.json` (вне repo);
разрешение путей — `app/thermogar_paths.py` (`ThermoGarPaths`, только стандартная
библиотека).

**Testing**: `pytest` в `tools/`; новый `tools/test_mcp_access.py` (подпроцесс
`--http` + `http.client`); AppTest для раздела настроек; `test_version_consistency`.

**Target Platform**: Windows desktop (Streamlit-приложение ThermoGar).

**Project Type**: desktop-app (Streamlit GUI + stdio/HTTP MCP-сервер без GUI).

**Performance Goals**: HTTP-запросы `initialize`/`tools/list` — миллисекунды;
`tools/call` ограничен таймаутом `THERMOGAR_MCP_TIMEOUT_SECONDS` (300 с), как в stdio.

**Constraints**: байты `databases/` не менять; версию/установщик не трогать; ничего не
удалять; новые тексты экрана — черновики; слово «JMatPro» на экран не выводить;
тяжёлый расчётный поток один.

**Scale/Scope**: один endpoint `/mcp`, один файл настроек, один новый модуль
`app/thermogar_mcp_access.py` (нагрузка установщика 169 → 170), одна новая вкладка
«Настройки» с подразделом «MCP-доступ».

## Constitution Check

*GATE: пройдено.*

- **I (данные неприкосновенны)**: правки только `app/*.py`, `tools/*.py`, `specs/`,
  `USER_GUIDE_THERMOGAR.md`, `tasks/`, `results/`. `databases/` не трогаем. Соблюдено.
- **II (ничего не удаляется)**: только добавления/правки; удалений нет. Соблюдено.
- **III (число с доказательством)**: длина токена, `401`/`413`, список из 9
  инструментов — всё численно проверяется тестами. Соблюдено.
- **IV (ворота)**: тесты + реестр + отчёт. Соблюдено.
- **V (тексты экрана)**: новые подписи вкладки «Настройки → MCP-доступ» — черновики
  на «да» владельца; помечены комментарием `# Подписи — черновики`. Соблюдено.
- **VI (одна волна — одно дерево)**: worktree `D:\Pets\ThermoGar-w30mcp`, ветка
  `wave30-mcp-access`, в `main` не сливаем. Соблюдено.
- **Поставка**: новый файл `app/thermogar_mcp_access.py` в нагрузке → счётчик
  `test_version_consistency` 169 → 170; прогнать тест. Соблюдено.

## Project Structure

### Documentation (this feature)

```text
specs/031-mcp-access/
├── spec.md              # требования и критерии приёмки
├── plan.md              # этот файл
└── tasks.md             # задачи
```

### Source Code (repository root)

```text
app/
├── thermogar_mcp_access.py   # НОВЫЙ: настройки/токен (stdlib-only)
├── thermogar_mcp_server.py   # правка: dispatch() + Streamable HTTP (--http)
└── ThermoGar_app.py          # правка: вкладка «Настройки → MCP-доступ»
tools/
├── test_mcp_access.py        # НОВЫЙ: тесты HTTP/Bearer/настроек
└── test_version_consistency.py  # правка: нагрузка 169 -> 170
USER_GUIDE_THERMOGAR.md       # правка: §10
tasks/REGISTER.md             # правка: строка 30-З
```

## Ключевые решения

1. **Один источник настроек.** `app/thermogar_mcp_access.py` (только stdlib +
   `thermogar_paths`) даёт `load_settings`/`save_settings`/`generate_token`/
   `ensure_token`/`sanitize`. Его импортируют и приложение, и сервер. Файл
   `workspace/mcp_access.json` — атомарная запись (temp + `os.replace`, `0o600`).

2. **Рефактор диспетчера.** В `thermogar_mcp_server.py` функция `_handle` (пишет в
   stdout) разбивается на `dispatch(message) -> dict | None` (возвращает JSON-RPC
   ответ или `None` для уведомлений) + `main()` (stdio цикл пишет результат).
   HTTP-обработчик использует тот же `dispatch` — поведение stdio не меняется
   (существующий `test_mcp_server.py` остаётся зелёным).

3. **Streamable HTTP.** `ThreadingHTTPServer` (daemon_threads) на `127.0.0.1:<port>`,
   обработчик `BaseHTTPRequestHandler` для `/mcp`:
   * `POST` — читает тело с лимитом `MAX_INPUT_BYTES` (413 при превышении),
     `dispatch`, отвечает `application/json` + `MCP-Protocol-Version` +
     `Cache-Control: no-store`;
   * `GET` — авторизация, затем `text/event-stream` (сервер без серверных
     сообщений: комментарий и закрытие);
   * авторизация до тела: `Authorization: Bearer <токен>`, сравнение
     `secrets.compare_digest`; нет/неверно → `401` + `WWW-Authenticate: Bearer`;
   * настройки читаются **заново на каждый запрос** (перегенерация инвалидирует
     старый токен сразу; `enabled=false` → `503`);
   * Origin-заголовок: нелокальный `http(s)://` Origin отклоняется `403`
     (защита от DNS rebinding, сверх задания).

4. **Жизненный цикл.** `enabled=false` на старте → сервер печатает «disabled» в
   stderr и завершается **без bind** («выключенный не слушает порт»). Раздел
   настроек: «включить» = `enabled=true` + обеспечить токен + (best-effort) поднять
   процесс; «выключить» = `enabled=false` + завершить pid; статус «работает» =
   `enabled` и сокет реально принимает соединение (проба с таймаутом).

5. **UI-тексты — черновики.** Новая вкладка «Настройки» и все подписи внутри —
   черновики (комментарий в коде); слово «JMatPro» на экран не попадает.

## Риски

* **AppTest с новой вкладкой.** Вкладка рендерится на каждом прогоне приложения;
  рендер делает только чтение настроек + проба порта (короткий таймаут), без записи
  и без spawn до клика. Существующие AppTest-тесты (`test_wave21_m`, …) ищут вкладки
  по уникальным подписям — новая «Настройки» им не мешает.
* **Порт по умолчанию.** Выбран `8301`; при занятости включение честно показывает
  «выкл» и причину, а не падает.
* **OAuth 2.1.** Спецификация Authorization советует полный OAuth-поток; задание
  задаёт статический Bearer-токен — отступление названо в отчёте и spec.md.
* **GET-стрим.** Сервер без серверных сообщений закрывает SSE-поток сразу; клиентам,
  ждущим серверных уведомлений, это не нужно (read-only сервер).

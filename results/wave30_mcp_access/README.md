# Волна 30-З — результаты: сетевой MCP-доступ с токеном и настройки

Каталог свидетельств волны 30-З (`wave30-mcp-access`). Сервер stdio 30-Д
дополнен транспортом Streamable HTTP (`--http`) на `127.0.0.1` с Bearer-токеном,
добавлен раздел «Настройки → MCP-доступ» в приложении.

## Файлы

* `test_mcp_access.txt` — журнал `tools/test_mcp_access.py` (HTTP/Bearer/настройки);
* `test_mcp_server.txt` — журнал `tools/test_mcp_server.py` (stdio-регрессия 30-Д);
* `test_version_consistency.txt` — журнал `tools/test_version_consistency.py` (нагрузка 169 → 170).

## Как воспроизвести

```powershell
cd D:\Pets\ThermoGar-w30mcp
$env:PYTHONHASHSEED = '0'
& 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe' -B -X utf8 -m pytest tools/test_mcp_access.py tools/test_mcp_server.py tools/test_version_consistency.py -v
```

## Критерии приёмки (spec.md) — см. `tasks/WAVE30_Z_REPORT.md`

| Критерий | Статус |
|---|---|
| SC-001 без токена → 401 | да |
| SC-002 с токеном → initialize/tools/list (9 инструментов) | да |
| SC-003 чужой токен → 401 | да |
| SC-004 токен не в логах | да |
| SC-005 перегенерация инвалидирует старый | да |
| SC-006 выключенный не слушает порт | да |
| SC-007 раздел «Настройки → MCP-доступ» (AppTest) | да |
| SC-008 токен ≥ 32 байт (`len == 43`) | да |
| SC-009 только 127.0.0.1 | да |
| SC-010 лимит 4 МиБ → 413 | да |
| SC-011 version_consistency 169 → 170 | да |

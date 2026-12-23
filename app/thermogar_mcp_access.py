# -*- coding: utf-8 -*-
"""Настройки сетевого MCP-доступа ThermoGar (волна 30-З).

Единый источник настроек и токена для приложения и MCP-сервера.  Только
стандартная библиотека (+ ``thermogar_paths``), чтобы сервер по HTTP и по stdio
оставался самодостаточным и не тянул Streamlit/научный стек.

Файл состояния — ``%LOCALAPPDATA%\\ThermoGar\\workspace\\mcp_access.json``
(вне репозитория, в коммиты не попадает).  Токен — секрет: генерируется
``secrets.token_urlsafe(32)`` (32 байта энтропии, 43 символа), в логи не пишется;
сравнение токена — только ``secrets.compare_digest`` (постоянное время).

Схема настроек::

    {
      "enabled": false,          # сетевой доступ выключен по умолчанию
      "host": "127.0.0.1",       # принудительно loopback, другое не принимается
      "port": 8301,              # 1..65535
      "token": ""                # secrets.token_urlsafe(32), 43 символа
    }
"""
from __future__ import annotations

import json
import os
import secrets
import tempfile
from pathlib import Path
from typing import Any, Mapping

from thermogar_paths import ThermoGarPaths

#: Адрес принудительно loopback — сервер никогда не слушает внешние интерфейсы.
DEFAULT_HOST = "127.0.0.1"

#: Порт по умолчанию (переопределяется в настройках).
DEFAULT_PORT = 8301

#: Энтропия токена в байтах; ``token_urlsafe(32)`` даёт 43 символа.
TOKEN_BYTES = 32

#: Минимальная длина токена в символах: 43 символа == 32 байта urlsafe-base64.
MIN_TOKEN_CHARS = 43


def mcp_access_path(paths: ThermoGarPaths) -> Path:
    """Путь к файлу настроек MCP-доступа в пользовательском состоянии."""
    return paths.mcp_access_path


def generate_token() -> str:
    """Новый токен: 32 байта энтропии через ``secrets.token_urlsafe`` (43 символа)."""
    return secrets.token_urlsafe(TOKEN_BYTES)


def default_settings() -> dict[str, Any]:
    """Настройки по умолчанию: выключено, loopback, порт по умолчанию, без токена."""
    return {"enabled": False, "host": DEFAULT_HOST, "port": DEFAULT_PORT, "token": ""}


def _coerce_port(value: Any) -> int:
    try:
        port = int(value)
    except (TypeError, ValueError):
        return DEFAULT_PORT
    if not 1 <= port <= 65535:
        return DEFAULT_PORT
    return port


def sanitize_settings(settings: Mapping[str, Any] | None) -> dict[str, Any]:
    """Привести настройки к валидной схеме: host всегда loopback, порт 1..65535.

    Любое повреждение файла состояния не роняет вызывающий код: неизвестные
    ключи отбрасываются, невалидные значения заменяются умолчаниями.
    """
    result = default_settings()
    if not isinstance(settings, Mapping):
        return result
    result["enabled"] = bool(settings.get("enabled", False))
    result["host"] = DEFAULT_HOST
    result["port"] = _coerce_port(settings.get("port"))
    token = settings.get("token", "")
    result["token"] = token if isinstance(token, str) else ""
    return result


def load_settings(paths: ThermoGarPaths) -> dict[str, Any]:
    """Прочитать настройки; отсутствующий/битый файл — умолчания без исключений."""
    path = mcp_access_path(paths)
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return default_settings()
    return sanitize_settings(data)


def save_settings(paths: ThermoGarPaths, settings: Mapping[str, Any]) -> None:
    """Атомарно записать настройки (temp + ``os.replace``, права 0o600)."""
    path = mcp_access_path(paths)
    try:
        path.parent.mkdir(parents=True, exist_ok=True)
    except OSError:
        pass
    payload = (
        json.dumps(sanitize_settings(settings), ensure_ascii=False,
                   indent=2, sort_keys=True)
        + "\n"
    )
    data = payload.encode("utf-8")
    descriptor, temporary = tempfile.mkstemp(
        prefix=".mcp_access.", suffix=".tmp", dir=str(path.parent)
    )
    try:
        with os.fdopen(descriptor, "wb") as handle:
            handle.write(data)
            handle.flush()
            os.fsync(handle.fileno())
        try:
            os.chmod(temporary, 0o600)
        except OSError:
            pass
        os.replace(temporary, path)
    except BaseException:
        try:
            os.unlink(temporary)
        except OSError:
            pass
        raise


def ensure_token(settings: Mapping[str, Any] | None) -> dict[str, Any]:
    """Вернуть настройки с валидным токеном (сгенерировать, если пуст/короток).

    Файл не пишет: вызывающий код решает, когда сохранять.  Сервер использует
    это при старте (записать токен, если его ещё нет), приложение — при
    включении доступа и по кнопке «сгенерировать заново».
    """
    result = sanitize_settings(settings)
    if not result["token"] or len(result["token"]) < MIN_TOKEN_CHARS:
        result["token"] = generate_token()
    return result

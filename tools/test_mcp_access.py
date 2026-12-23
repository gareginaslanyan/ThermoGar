# -*- coding: utf-8 -*-
"""Тесты сетевого MCP-доступа ThermoGar (волна 30-З): Streamable HTTP + Bearer.

Сервер ``app/thermogar_mcp_server.py --http`` поднимается подпроцессом на
временном состоянии (``THERMOGAR_STATE_ROOT``), с известным токеном, и получает
HTTP-запросы через ``http.client``.  Проверяются критерии приёмки spec.md:

* без токена → 401; с токеном → initialize/tools/list; чужой токен → 401;
* токен не попадает в stdout/stderr сервера;
* перегенерация токена инвалидирует старый (сервер читает настройки на запрос);
* выключенный сервер не слушает порт;
* сервер слушает только 127.0.0.1; токен ≥ 32 байт; лимит размера → 413;
* раздел «Настройки → MCP-доступ» рендерится в AppTest.

Запуск из корня worktree::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_mcp_access.py -v
"""
from __future__ import annotations

import http.client
import json
import os
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
APP = ROOT / "app"
if str(APP) not in sys.path:
    sys.path.insert(0, str(APP))

from thermogar_mcp_access import (  # noqa: E402
    DEFAULT_HOST,
    generate_token,
    load_settings,
    save_settings,
)
from thermogar_mcp_server import MAX_INPUT_BYTES  # noqa: E402
from thermogar_paths import ThermoGarPaths  # noqa: E402

TOOL_NAMES = [
    "list_databases", "equilibrium", "properties", "creep", "ttt_cct",
    "flow_stress", "temper", "reaus", "sfe_lsw_fatigue",
]


def _free_port() -> int:
    with socket.socket() as sock:
        sock.bind(("127.0.0.1", 0))
        return int(sock.getsockname()[1])


def _port_listening(port: int) -> bool:
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=0.25):
            return True
    except OSError:
        return False


def _write_access(state_root: Path, *, enabled: bool, token: str, port: int) -> ThermoGarPaths:
    paths = ThermoGarPaths(state_root)
    save_settings(paths, {"enabled": enabled, "host": DEFAULT_HOST,
                          "port": port, "token": token})
    return paths


def _start(state_root: Path, *, enabled: bool = True,
           token: str | None = None, port: int | None = None):
    port = port if port is not None else _free_port()
    token = token if token is not None else generate_token()
    _write_access(state_root, enabled=enabled, token=token, port=port)
    env = dict(os.environ, PYTHONHASHSEED="0",
               THERMOGAR_STATE_ROOT=str(state_root))
    proc = subprocess.Popen(
        [sys.executable, "-B", "-X", "utf8",
         str(APP / "thermogar_mcp_server.py"), "--http"],
        cwd=str(ROOT), env=env,
        stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
    )
    return proc, port, token


def _wait_port(port: int, *, up: bool = True, timeout: float = 10.0) -> bool:
    deadline = time.time() + timeout
    while time.time() < deadline:
        if _port_listening(port) == up:
            return True
        time.sleep(0.05)
    return _port_listening(port) == up


def _rpc(method: str, params: dict | None = None, request_id: int = 1) -> str:
    message: dict = {"jsonrpc": "2.0", "id": request_id, "method": method}
    if params is not None:
        message["params"] = params
    return json.dumps(message, ensure_ascii=False)


def _request(port: int, body: str | bytes, headers: dict | None = None):
    if isinstance(body, str):
        body = body.encode("utf-8")
    conn = http.client.HTTPConnection("127.0.0.1", port, timeout=15.0)
    conn.request("POST", "/mcp", body=body, headers=headers or {})
    response = conn.getresponse()
    status = response.status
    data = response.read()
    response_headers = {k.lower(): v for k, v in response.getheaders()}
    conn.close()
    return status, response_headers, data


def _auth(token: str) -> dict:
    return {"Authorization": f"Bearer {token}", "Content-Type": "application/json"}


def _initialize_params() -> dict:
    return {
        "protocolVersion": "2024-11-05",
        "capabilities": {},
        "clientInfo": {"name": "pytest-http", "version": "0"},
    }


def test_no_token_401(tmp_path: Path) -> None:
    proc, port, _token = _start(tmp_path, enabled=True)
    try:
        assert _wait_port(port)
        status, _, _ = _request(port, _rpc("initialize", _initialize_params()),
                                {"Content-Type": "application/json"})
        assert status == 401
    finally:
        proc.terminate()
        proc.wait(timeout=5)


def test_initialize_and_tools_list_with_token(tmp_path: Path) -> None:
    proc, port, token = _start(tmp_path, enabled=True)
    try:
        assert _wait_port(port)
        status, headers, data = _request(
            port, _rpc("initialize", _initialize_params()), _auth(token))
        assert status == 200, data
        payload = json.loads(data)
        assert payload["result"]["serverInfo"]["name"] == "thermogar-mcp"
        assert payload["result"]["protocolVersion"] == "2024-11-05"
        assert "mcp-protocol-version" in headers

        status, _, data = _request(port, _rpc("tools/list"), _auth(token))
        assert status == 200, data
        tools = json.loads(data)["result"]["tools"]
        assert [tool["name"] for tool in tools] == TOOL_NAMES
    finally:
        proc.terminate()
        proc.wait(timeout=5)


def test_wrong_token_401(tmp_path: Path) -> None:
    proc, port, token = _start(tmp_path, enabled=True)
    try:
        assert _wait_port(port)
        status, _, _ = _request(port, _rpc("tools/list"),
                                _auth("not-the-" + token))
        assert status == 401
    finally:
        proc.terminate()
        proc.wait(timeout=5)


def test_token_not_in_logs(tmp_path: Path) -> None:
    proc, port, token = _start(tmp_path, enabled=True)
    try:
        assert _wait_port(port)
        _request(port, _rpc("tools/list"), _auth(token))
    finally:
        proc.terminate()
        proc.wait(timeout=5)
        stdout, stderr = proc.communicate(timeout=5)
        for stream in (stdout, stderr):
            assert token not in stream.decode("utf-8", errors="replace")


def test_regenerate_invalidates_old(tmp_path: Path) -> None:
    proc, port, token = _start(tmp_path, enabled=True)
    try:
        assert _wait_port(port)
        assert _request(port, _rpc("tools/list"), _auth(token))[0] == 200
        # «Сгенерировать заново» в приложении: новый токен в файле состояния.
        new_token = generate_token()
        assert new_token != token
        _write_access(tmp_path, enabled=True, token=new_token, port=port)
        # Сервер читает настройки на каждый запрос → старый токен сразу недействителен.
        deadline = time.time() + 10.0
        while time.time() < deadline:
            if _request(port, _rpc("tools/list"), _auth(token))[0] == 401:
                break
            time.sleep(0.05)
        assert _request(port, _rpc("tools/list"), _auth(token))[0] == 401
        assert _request(port, _rpc("tools/list"), _auth(new_token))[0] == 200
    finally:
        proc.terminate()
        proc.wait(timeout=5)


def test_disabled_does_not_listen(tmp_path: Path) -> None:
    port = _free_port()
    proc, _port2, _token = _start(tmp_path, enabled=False, port=port)
    try:
        proc.wait(timeout=10)
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait(timeout=5)
    assert proc.returncode == 0
    assert not _port_listening(port)


def test_binds_localhost_only(tmp_path: Path) -> None:
    proc, port, _token = _start(tmp_path, enabled=True)
    try:
        assert _wait_port(port)
        # Настройки принудительно держат host = 127.0.0.1.
        settings = load_settings(ThermoGarPaths(tmp_path))
        assert settings["host"] == "127.0.0.1"
        # Сервер принимает соединения именно на loopback.
        assert _port_listening(port)
    finally:
        proc.terminate()
        proc.wait(timeout=5)


def test_generate_token_length() -> None:
    token = generate_token()
    assert len(token) == 43  # secrets.token_urlsafe(32) = 43 символа
    assert len(token) >= 32  # ≥ 32 байт энтропии


def test_request_size_limit_413(tmp_path: Path) -> None:
    proc, port, token = _start(tmp_path, enabled=True)
    try:
        assert _wait_port(port)
        oversized = b"x" * (MAX_INPUT_BYTES + 1)
        status, _, _ = _request(port, oversized, _auth(token))
        assert status == 413
    finally:
        proc.terminate()
        proc.wait(timeout=5)


# ---------------------------------------------------------------------------
# Раздел настроек (AppTest)
# ---------------------------------------------------------------------------
def test_settings_section(tmp_path: Path) -> None:
    from streamlit.testing.v1 import AppTest

    os.environ["THERMOGAR_STATE_ROOT"] = str(tmp_path)
    app = AppTest.from_file(str(APP / "ThermoGar_app.py"), default_timeout=900)
    app.session_state["thermogar_database_key"] = "jm_ni"
    app.run()
    assert not app.exception, [e.message for e in app.exception]

    # Вкладка «Настройки» и подраздел «MCP-доступ».
    assert "Настройки" in [tab.label for tab in app.tabs]
    assert "MCP-доступ" in [s.value for s in app.subheader]

    captions = [c.value for c in app.caption]
    assert any(c.startswith("Статус:") for c in captions)
    assert any(c.startswith("Адрес:") for c in captions)

    # Переключатель вкл/выкл и поле порта.
    assert "mcp_access_enabled" in [t.key for t in app.toggle]
    assert "mcp_access_port" in [n.key for n in app.number_input]

    # Готовые конфиги (stdio и/или HTTP) содержат "mcpServers".
    assert any("mcpServers" in c.value for c in app.code)

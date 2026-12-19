# -*- coding: utf-8 -*-
"""Тесты MCP-сервера ThermoGar (волна 30-Д): подпроцесс по stdio.

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_mcp_server.py -v

Сервер поднимается подпроцессом (``app/thermogar_mcp_server.py``) и получает
JSON-RPC 2.0 по newline-delimited JSON: ``initialize``, ``tools/list`` (имена),
``tools/call``.  Проверяются равновесие 316L на ``jm_fe`` (900 °C), свойства и
ползучесть, а также неверные входы (база/температура).  Числа равновесия —
репродукция волны 28-Г (FCC_A1 0.979769 + CHI_A12 0.018869 + M23C6 0.001362),
не подгонка.

Тяжёлая часть — три равновесия pycalphad на ``databases/jmatpro/Fe.tdb`` (база
грузится один раз и переиспользуется из кэша сервера).  Каждый вызов ограничен
таймаутом сервера (по умолчанию 300 с).
"""
from __future__ import annotations

import json
import os
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
APP = ROOT / "app"
if str(APP) not in sys.path:
    sys.path.insert(0, str(APP))

# 316L (27-Б/28-Г): Fe баланс, Cr 17.3, Ni 13.1, Mo 2.66, Mn 1.74, Si 0.73, C 0.023.
COMP_316L = {
    "FE": 64.447, "CR": 17.3, "NI": 13.1, "MO": 2.66,
    "MN": 1.74, "SI": 0.73, "C": 0.023,
}

TOOL_NAMES = [
    "list_databases", "equilibrium", "properties", "creep", "ttt_cct",
    "flow_stress", "temper", "reaus", "sfe_lsw_fatigue",
]


class McpClient:
    """Клиент сервера MCP по stdio (один процесс на сессию тестов)."""

    def __init__(self) -> None:
        env = dict(os.environ, PYTHONHASHSEED="0")
        self.process = subprocess.Popen(
            [sys.executable, "-B", "-X", "utf8", "app/thermogar_mcp_server.py"],
            cwd=str(ROOT), stdin=subprocess.PIPE, stdout=subprocess.PIPE,
            stderr=subprocess.PIPE, env=env,
        )
        self._id = 0

    def request(self, method: str, params: dict | None = None) -> dict:
        self._id += 1
        message: dict = {"jsonrpc": "2.0", "id": self._id, "method": method}
        if params is not None:
            message["params"] = params
        self.process.stdin.write(
            (json.dumps(message, ensure_ascii=False) + "\n").encode("utf-8"))
        self.process.stdin.flush()
        line = self.process.stdout.readline()
        assert line, "сервер закрыл stdout раньше ответа"
        return json.loads(line.decode("utf-8"))

    def notify(self, method: str, params: dict | None = None) -> None:
        message: dict = {"jsonrpc": "2.0", "method": method}
        if params is not None:
            message["params"] = params
        self.process.stdin.write(
            (json.dumps(message, ensure_ascii=False) + "\n").encode("utf-8"))
        self.process.stdin.flush()

    def call(self, name: str, arguments: dict) -> tuple[object, bool]:
        response = self.request("tools/call", {"name": name, "arguments": arguments})
        result = response.get("result", {})
        content = result.get("content", [])
        text = content[0].get("text", "") if content else ""
        is_error = bool(result.get("isError", False))
        if is_error:
            return text, True
        return json.loads(text), False

    def close(self) -> None:
        self.process.stdin.close()
        try:
            self.process.wait(timeout=10.0)
        except subprocess.TimeoutExpired:
            self.process.kill()


@pytest.fixture(scope="module")
def client():
    proc = McpClient()
    proc.request("initialize", {
        "protocolVersion": "2024-11-05",
        "capabilities": {},
        "clientInfo": {"name": "pytest", "version": "0"},
    })
    proc.notify("notifications/initialized")
    yield proc
    proc.close()


def test_initialize_handshake(client: McpClient) -> None:
    response = client.request("initialize", {
        "protocolVersion": "2024-11-05",
        "capabilities": {},
        "clientInfo": {"name": "pytest", "version": "0"},
    })
    result = response["result"]
    assert result["protocolVersion"] == "2024-11-05"
    assert result["capabilities"]["tools"]["listChanged"] is False
    assert result["serverInfo"]["name"] == "thermogar-mcp"
    assert "version" in result["serverInfo"]


def test_tools_list_names(client: McpClient) -> None:
    response = client.request("tools/list")
    names = [tool["name"] for tool in response["result"]["tools"]]
    assert names == TOOL_NAMES
    # у каждого инструмента есть описание и схема входов
    for tool in response["result"]["tools"]:
        assert tool["description"]
        assert tool["inputSchema"]["type"] == "object"


def test_list_databases(client: McpClient) -> None:
    payload, is_error = client.call("list_databases", {})
    assert not is_error
    assert isinstance(payload, dict)
    keys = [row["key"] for row in payload["databases"]]
    assert "jm_fe" in keys
    assert "fe" in keys
    by_key = {row["key"]: row for row in payload["databases"]}
    assert by_key["jm_fe"]["jmatpro"] is True
    assert by_key["fe"]["jmatpro"] is False


def test_equilibrium_316l_900(client: McpClient) -> None:
    payload, is_error = client.call("equilibrium", {
        "database": "jm_fe", "composition": COMP_316L,
        "units": "wt", "temperature_c": 900.0,
    })
    assert not is_error, payload
    fractions = payload["phase_fractions_np"]
    # 28-Г: FCC_A1 0.979769 + CHI_A12 0.018869 + M23C6 0.001362
    assert fractions["FCC_A1"] == pytest.approx(0.979769, abs=2e-4)
    assert fractions["CHI_A12"] == pytest.approx(0.018869, abs=2e-4)
    assert fractions["M23C6"] == pytest.approx(0.001362, abs=5e-4)
    assert payload["dominant_phase"] == "FCC_A1"
    assert payload["quality"]["phase_fractions"] == "данные"
    assert payload["temperature_k"] == pytest.approx(1173.15, abs=1e-9)


def test_properties_316l(client: McpClient) -> None:
    payload, is_error = client.call("properties", {
        "database": "jm_fe", "composition": COMP_316L,
        "units": "wt", "temperature_c": 900.0, "grain_size_um": 10.0,
    })
    assert not is_error, payload
    assert payload["has_any_data"] is True
    youngs = payload["properties"]["youngs_modulus"]
    assert youngs["unit"] == "ГПа"
    assert 100.0 < youngs["value"] < 200.0  # аустенит
    thermal = payload["properties"]["thermal_conductivity"]
    assert thermal["unit"] == "Вт/(м·К)"
    assert 10.0 < thermal["value"] < 40.0
    hall_petch = payload["hall_petch"]
    assert hall_petch["sigma_y_MPa"] is not None
    assert hall_petch["sigma_y_MPa"] > 0.0


def test_creep_316l(client: McpClient) -> None:
    payload, is_error = client.call("creep", {
        "database": "jm_fe", "composition": COMP_316L,
        "units": "wt", "temperature_c": 900.0, "sigma_mpa": 100.0,
    })
    assert not is_error, payload
    assert payload["rate_per_s"] > 0.0
    assert payload["rupture_hours"] > 0.0
    assert payload["structure"]
    assert payload["units"]["rate_per_s"] == "1/с"


def test_invalid_database(client: McpClient) -> None:
    message, is_error = client.call("equilibrium", {
        "database": "no_such_db", "composition": COMP_316L,
        "units": "wt", "temperature_c": 900.0,
    })
    assert is_error is True
    assert "неизвестная база" in message


def test_invalid_temperature(client: McpClient) -> None:
    message, is_error = client.call("equilibrium", {
        "database": "jm_fe", "composition": COMP_316L,
        "units": "wt", "temperature_c": -300.0,
    })
    assert is_error is True
    assert "temperature_c" in message


def test_invalid_composition_over_100(client: McpClient) -> None:
    message, is_error = client.call("equilibrium", {
        "database": "jm_fe",
        "composition": {"FE": 50.0, "CR": 60.0},
        "units": "wt", "temperature_c": 900.0,
    })
    assert is_error is True
    assert "> 100" in message

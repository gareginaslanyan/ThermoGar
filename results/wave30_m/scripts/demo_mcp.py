# -*- coding: utf-8 -*-
"""Демо MCP-сервера ThermoGar (волна 30-Д): вызовы через stdio.

Запуск из корня рабочего дерева:

    $env:PYTHONHASHSEED='0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 results/wave30_m/scripts/demo_mcp.py

Скрипт поднимает ``app/thermogar_mcp_server.py`` подпроцессом, шлёт JSON-RPC
2.0 по newline-delimited JSON и печатает ответы (initialize, tools/list,
list_databases, equilibrium, properties, creep).  Числа — репродукция волн
27-Б…28-Г на 316L (jm_fe), не подгонка.
"""
from __future__ import annotations

import json
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
PYTHON = sys.executable


class McpClient:
    def __init__(self, timeout: float = 600.0) -> None:
        env = dict(os.environ, PYTHONHASHSEED="0")
        self.process = subprocess.Popen(
            [PYTHON, "-B", "-X", "utf8", "app/thermogar_mcp_server.py"],
            cwd=str(ROOT), stdin=subprocess.PIPE, stdout=subprocess.PIPE,
            stderr=subprocess.PIPE, env=env,
        )
        self._id = 0
        self.timeout = timeout

    def send(self, method: str, params: dict | None = None, *, notify: bool = False):
        self._id += 1
        message: dict = {"jsonrpc": "2.0", "method": method}
        if not notify:
            message["id"] = self._id
        if params is not None:
            message["params"] = params
        self.process.stdin.write(
            (json.dumps(message, ensure_ascii=False) + "\n").encode("utf-8"))
        self.process.stdin.flush()
        if notify:
            return None
        line = self.process.stdout.readline()
        if not line:
            err = self.process.stderr.read().decode("utf-8", "ignore")
            raise RuntimeError("сервер закрыл stdout раньше ответа; stderr: " + err)
        return json.loads(line.decode("utf-8"))

    def call(self, name: str, arguments: dict):
        response = self.send("tools/call", {"name": name, "arguments": arguments})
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


COMP_316L = {
    "FE": 64.447, "CR": 17.3, "NI": 13.1, "MO": 2.66,
    "MN": 1.74, "SI": 0.73, "C": 0.023,
}


def main() -> None:
    client = McpClient()
    try:
        init = client.send("initialize", {
            "protocolVersion": "2024-11-05",
            "capabilities": {},
            "clientInfo": {"name": "demo", "version": "0"},
        })
        print("initialize:", json.dumps(init["result"], ensure_ascii=False))
        client.send("notifications/initialized", notify=True)

        listed = client.send("tools/list")
        print("tools:", [t["name"] for t in listed["result"]["tools"]])

        dbs, is_error = client.call("list_databases", {})
        print("list_databases is_error:", is_error)
        print("databases:", [d["key"] for d in dbs["databases"]])

        eq, is_error = client.call("equilibrium", {
            "database": "jm_fe", "composition": COMP_316L,
            "units": "wt", "temperature_c": 900.0,
        })
        print("equilibrium is_error:", is_error)
        print("equilibrium:", json.dumps(eq, ensure_ascii=False))

        props, is_error = client.call("properties", {
            "database": "jm_fe", "composition": COMP_316L,
            "units": "wt", "temperature_c": 900.0, "grain_size_um": 10.0,
        })
        print("properties is_error:", is_error)
        print("properties E:", props["properties"]["youngs_modulus"]["value"],
              props["properties"]["youngs_modulus"]["unit"])
        print("properties lambda:", props["properties"]["thermal_conductivity"]["value"],
              props["properties"]["thermal_conductivity"]["unit"])
        print("hall_petch:", json.dumps(props["hall_petch"], ensure_ascii=False))

        creep, is_error = client.call("creep", {
            "database": "jm_fe", "composition": COMP_316L,
            "units": "wt", "temperature_c": 900.0, "sigma_mpa": 100.0,
        })
        print("creep is_error:", is_error)
        if not is_error:
            print("creep rate_per_s:", creep["rate_per_s"],
                  "rupture_hours:", creep["rupture_hours"])

        flow, is_error = client.call("flow_stress", {
            "database": "jm_fe", "composition": COMP_316L,
            "units": "wt", "temperature_c": 900.0,
            "strain": 0.1, "strain_rate_per_s": 3.33e-5,
        })
        print("flow_stress is_error:", is_error)
        if not is_error:
            print("flow DDG/DDC:", flow["ddg_mpa"], flow["ddc_mpa"],
                  "controlling:", flow["controlling_mpa"], flow["mechanism"])

        temper, is_error = client.call("temper", {
            "database": "jm_fe", "composition": COMP_316L,
            "units": "wt", "temperature_c": 500.0, "time_h": 1.0,
        })
        print("temper is_error:", is_error)
        if not is_error:
            print("temper YS/TS/Hv/HRc:", temper["yield_strength_mpa"],
                  temper["tensile_strength_mpa"], temper["hardness_hv"],
                  temper["hardness_hrc"])

        sfe, is_error = client.call("sfe_lsw_fatigue", {
            "database": "jm_fe", "composition": COMP_316L,
            "units": "wt", "temperature_c": 900.0,
        })
        print("sfe_lsw_fatigue is_error:", is_error)
        if not is_error:
            print("SFE gamma/DeltaG:", sfe["sfe"]["values"]["sfe_mJ_m2"],
                  sfe["sfe"]["values"]["delta_g_j_mol"])

        bad, is_error = client.call("equilibrium", {
            "database": "no_such_db", "composition": COMP_316L,
            "units": "wt", "temperature_c": 900.0,
        })
        print("bad_db is_error:", is_error, "message:", bad if is_error else "")
    finally:
        client.close()


if __name__ == "__main__":
    main()

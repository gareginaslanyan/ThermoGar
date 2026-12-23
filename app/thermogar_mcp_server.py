# -*- coding: utf-8 -*-
"""MCP-сервер ThermoGar (волна 30-Д): расчёты JMatPro-моделей по stdio.

Точка запуска локального Model Context Protocol (MCP) сервера, через который
агент видит инструменты ThermoGar и вызывает расчёты.  Сервер самодостаточен
по транспорту: только стандартная библиотека Python, свой разбор JSON-RPC 2.0
— по newline-delimited JSON на stdin/stdout (без пакета ``mcp``, без сети и
без записи файлов) либо в режиме ``--http`` — Streamable HTTP на 127.0.0.1 с
Bearer-токеном (волна 30-З).  Расчётные модули (``thermogar_jmatpro_inputs``,
``thermogar_jmatpro_report``, ``thermogar_jmatpro_models_report`` и лежащие
под ними 27-Б…27-З) импортируются лениво, внутри вызова инструмента.

Поддерживаемые методы JSON-RPC 2.0:

* ``initialize`` — рукопожатие (версия протокола, возможности, имя сервера);
* ``notifications/initialized`` — уведомление клиента (без ответа);
* ``ping`` — проверка живости;
* ``tools/list`` — перечень инструментов с JSON-схемами входов;
* ``tools/call`` — вызов инструмента (ответ в ``content[].text`` как JSON).

Инструменты (все read-only, JSON-вход/выход):

* ``list_databases`` — список баз с флагом поддержки моделей;
* ``equilibrium`` — равновесие pycalphad (фазовые доли NP) по базе/составу/T;
* ``properties`` — λ, E/K/ν, Vm, Hall–Petch, η, σ (27-Б/28-Б);
* ``creep`` — ε̇ и t_r (27-В);
* ``ttt_cct`` — Ms/Bs/TFs/TPs и кривые TTT/CCT (27-Г, стали);
* ``flow_stress`` — DDG/DDC и что управляет (27-Д/27-В);
* ``temper`` — YS/TS/Hv/HRc (27-Ж, отпуск);
* ``reaus`` — Ae1/полный аустенит и Aeq(T) (27-З, стали);
* ``sfe_lsw_fatigue`` — SFE (27-Е [В]), LSW-укрупнение, усталость Coffin–Manson.

Безопасность.  Сервер читает только stdin и пишет только stdout; никаких
«изменить/удалить».  Гигантский ввод отсекается лимитом длины строки
(``MAX_INPUT_BYTES``); тяжёлый вызов ограничен таймаутом
(``THERMOGAR_MCP_TIMEOUT_SECONDS``, по умолчанию 300 с), после которого клиент
получает понятную ошибку, а рабочий поток остаётся демоном и не держит
завершение процесса.  Запросы обрабатываются строго по одному.

Слово «JMatPro» в интерфейсе приложения не показывается (решение владельца
16.12.2026); MCP — не пользовательский интерфейс, поэтому атрибуция здесь
может называть источник прямо (поле ``attribution`` каждого ответа).  Тексты
экранов приложения этот файл не меняет.

Запуск:

    python -B -X utf8 app/thermogar_mcp_server.py            # stdio (локально)
    python -B -X utf8 app/thermogar_mcp_server.py --http     # Streamable HTTP

Режим ``--http`` читает настройки и токен из пользовательского состояния
(``thermogar_mcp_access``); по умолчанию выключен и порт не слушает.
"""
from __future__ import annotations

import http.server
import json
import math
import os
import queue
import secrets
import socketserver
import sys
import threading
from pathlib import Path
from typing import Any, Mapping

APP_DIR = Path(__file__).resolve().parent
ROOT = APP_DIR.parent
if str(APP_DIR) not in sys.path:
    sys.path.insert(0, str(APP_DIR))

PROTOCOL_VERSION = "2024-11-05"
SERVER_NAME = "thermogar-mcp"
SERVER_VERSION = "1.0.0"

#: Лимит длины одного JSON-RPC сообщения (защита от гигантского ввода).
MAX_INPUT_BYTES = 4 * 1024 * 1024  # 4 МиБ

#: Таймаут тяжёлого вызова в секундах; переопределяется переменной окружения.
DEFAULT_TIMEOUT_SECONDS = 300.0

#: JSON-RPC 2.0 коды ошибок.
PARSE_ERROR = -32700
INVALID_REQUEST = -32600
METHOD_NOT_FOUND = -32601
INVALID_PARAMS = -32602
INTERNAL_ERROR = -32603

#: Фазы-кандидаты для равновесия входов (матрица + обычные выделения);
#: пересекаются с фактическими фазами выбранной базы (как в ``thermogar_tab_models``).
PHASE_CANDIDATES: tuple[str, ...] = (
    "FCC_A1", "BCC_A2", "HCP_A3", "GAMMA_PRIME", "M23C6", "CHI_A12", "CEMENTITE",
)

#: Элемент-основа по семейству JMatPro (для автодобавки баланса в масс.%).
FAMILY_BASE: dict[str, str | None] = {
    "fe": "FE", "ss": "FE", "gs": "FE", "ci": "FE",
    "ni": "NI", "al": "AL", "co": "CO", "mg": "MG",
    "ti": "TI", "zr": "ZR", "solder": None,
}

#: Семейства, для которых стальная модель TTT/отпуск/реаустенитизация уместна.
STEEL_FAMILIES: frozenset[str] = frozenset({"fe", "ss", "gs", "ci"})

ATTRIBUTION = (
    "Данные и модели JMatPro 7, Sente Software Ltd. (databases/jmatpro/*.tdb; "
    "configs/jmatpro_*). Источник и атрибуция — в руководстве пользователя ThermoGar."
)


# ---------------------------------------------------------------------------
# мелкие помощники
# ---------------------------------------------------------------------------
def _finite(value: Any, name: str) -> float:
    try:
        number = float(value)
    except (TypeError, ValueError) as error:
        raise ToolError(f"{name} не число: {value!r}") from error
    if not math.isfinite(number):
        raise ToolError(f"{name} не конечно: {value!r}")
    return number


class ToolError(ValueError):
    """Ошибка входных данных инструмента (понятный текст для клиента)."""


def _temperature_k(celsius: Any) -> float:
    t_c = _finite(celsius, "temperature_c")
    t_k = t_c + 273.15
    if t_k <= 0.0:
        raise ToolError("temperature_c должно быть > -273.15 °C")
    return t_k


_passport_cache: dict[str, dict[str, Any]] = {}


def _passports() -> dict[str, dict[str, Any]]:
    """Паспорта баз из ``configs/databases/*.json`` (лёгкое чтение, без pycalphad)."""
    if _passport_cache:
        return _passport_cache
    directory = ROOT / "configs" / "databases"
    for path in sorted(directory.glob("*.json")):
        try:
            payload = json.loads(path.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        key = payload.get("id")
        if key:
            _passport_cache[str(key)] = payload
    return _passport_cache


def _database_key(key: Any) -> str:
    value = str(key).strip().lower()
    if value not in _passports():
        raise ToolError(
            f"неизвестная база {key!r}; есть {sorted(_passports())}"
        )
    return value


_db_cache: dict[str, Any] = {}


def _resolve_database(key: Any) -> dict[str, Any]:
    """Разрешить ключ базы в (database, tdb_path, family, is_jmatpro, label)."""
    resolved = _database_key(key)
    passport = _passports()[resolved]
    relative = str(passport.get("relative_path", ""))
    is_jmatpro = resolved.startswith("jm_")
    family = resolved[3:] if is_jmatpro else None
    if is_jmatpro:
        from thermogar_jmatpro_inputs import FAMILY_TDB, JMATPRO_DB_DIR

        if family not in FAMILY_TDB:
            raise ToolError(f"семейство JMatPro {family!r} не найдено")
        tdb_path = str(JMATPRO_DB_DIR / FAMILY_TDB[family])
    else:
        tdb_path = str(ROOT / relative) if relative else ""
    if resolved not in _db_cache:
        if is_jmatpro:
            from thermogar_jmatpro_inputs import jmatpro_database

            _db_cache[resolved] = jmatpro_database(family=family)
        else:
            from pycalphad import Database

            _db_cache[resolved] = Database(tdb_path)
    return {
        "key": resolved,
        "database": _db_cache[resolved],
        "tdb_path": tdb_path,
        "family": family,
        "is_jmatpro": is_jmatpro,
        "label": str(passport.get("label", resolved)),
    }


def _model_phases(database: Any) -> tuple[str, ...]:
    known = {str(p).upper() for p in database.phases}
    phases = tuple(p for p in PHASE_CANDIDATES if p in known)
    if not phases:
        raise ToolError("база не содержит ни одной из известных фаз модели")
    return phases


def _composition_wt(
    database: Any,
    composition: Mapping[str, float],
    units: str,
    family: str | None,
) -> dict[str, float]:
    """Состав → масс.% (нормированный/с автобалансом основы)."""
    raw: dict[str, float] = {}
    for element, value in composition.items():
        name = str(element).strip().upper()
        if name == "VA":
            continue
        number = _finite(value, f"composition[{element!r}]")
        if number < 0.0:
            raise ToolError(f"composition[{element!r}] < 0")
        if number > 0.0:
            raw[name] = number
    if not raw:
        raise ToolError("пустой состав (все доли <= 0)")
    unit = str(units).strip().lower()
    if unit == "at":
        masses: dict[str, float] = {}
        for element, fraction in raw.items():
            try:
                masses[element] = float(database.refstates[element]["mass"])
            except KeyError as error:
                raise ToolError(f"в базе нет элемента {element!r}") from error
        total_mass = math.fsum(fraction * masses[element] for element, fraction in raw.items())
        if total_mass <= 0.0:
            raise ToolError("суммарная атомная масса состава <= 0")
        return {element: 100.0 * fraction * masses[element] / total_mass
                for element, fraction in sorted(raw.items())}
    if unit in ("wt", "mass"):
        total = math.fsum(raw.values())
        if total > 100.0 + 1e-6:
            raise ToolError(f"сумма состава {total} мас.% > 100 %")
        base = FAMILY_BASE.get(family or "") if family else None
        if base and base not in raw and total < 100.0 - 1e-6:
            raw[base] = 100.0 - total
        return {element: value for element, value in sorted(raw.items())}
    raise ToolError(f"неизвестные единицы состава {units!r}; нужно 'wt' или 'at'")


def _require_jmatpro(info: Mapping[str, Any], tool: str) -> None:
    if not info["is_jmatpro"]:
        raise ToolError(
            f"инструмент {tool!r} работает только с базами JMatPro (jm_*); "
            f"база {info['key']!r} — MatCalc-производная, моделей/свойств для неё нет"
        )


# ---------------------------------------------------------------------------
# JSON-RPC / транспорт
# ---------------------------------------------------------------------------
def _send(message: Mapping[str, Any]) -> None:
    data = json.dumps(message, ensure_ascii=False, separators=(",", ":")).encode("utf-8")
    sys.stdout.buffer.write(data + b"\n")
    sys.stdout.buffer.flush()


def _response_dict(request_id: Any, result: Any) -> dict[str, Any]:
    return {"jsonrpc": "2.0", "id": request_id, "result": result}


def _error_dict(request_id: Any, code: int, message: str) -> dict[str, Any]:
    return {"jsonrpc": "2.0", "id": request_id,
            "error": {"code": code, "message": message}}


def _timeout_seconds() -> float:
    raw = os.environ.get("THERMOGAR_MCP_TIMEOUT_SECONDS")
    if raw:
        try:
            value = float(raw)
            if value > 0.0:
                return value
        except ValueError:
            pass
    return DEFAULT_TIMEOUT_SECONDS


def _run_with_timeout(function, *args: Any, timeout: float):
    """Выполнить ``function(*args)`` в потоке-демоне с таймаутом.

    Возвращает ``("ok", value)`` или ``("error", exception)``; при превышении
    таймаута — ``("timeout", None)``.  Поток-демон не держит завершение
    процесса, если расчёт ещё идёт.
    """
    result_queue: queue.Queue[tuple[str, Any]] = queue.Queue(maxsize=1)

    def worker() -> None:
        try:
            result_queue.put(("ok", function(*args)))
        except BaseException as error:  # noqa: BLE001 — вернуть клиенту текст
            result_queue.put(("error", error))

    thread = threading.Thread(target=worker, daemon=True)
    thread.start()
    try:
        kind, value = result_queue.get(timeout=timeout)
    except queue.Empty:
        return "timeout", None
    return kind, value


def _tool_text(payload: Any) -> dict[str, Any]:
    return {
        "content": [
            {"type": "text", "text": json.dumps(payload, ensure_ascii=False,
                                               separators=(",", ":"))}
        ],
        "isError": False,
    }


def _tool_error(message: str) -> dict[str, Any]:
    return {
        "content": [{"type": "text", "text": message}],
        "isError": True,
    }


# ---------------------------------------------------------------------------
# описания инструментов (tools/list)
# ---------------------------------------------------------------------------
def _composition_schema() -> dict[str, Any]:
    return {
        "type": "object",
        "description": (
            "Состав: символ элемента → доля. При units=wt — массовые %, "
            "при units=at — атомные %."
        ),
        "additionalProperties": {"type": "number"},
    }


def _database_property() -> dict[str, Any]:
    return {
        "type": "string",
        "description": "Ключ базы (например 'jm_fe', 'jm_ss', 'jm_ni'); см. list_databases.",
    }


def _units_property(default: str = "wt") -> dict[str, Any]:
    return {
        "type": "string",
        "enum": ["wt", "at"],
        "description": "Единицы состава: wt — массовые %, at — атомные %.",
        "default": default,
    }


def _temperature_property() -> dict[str, Any]:
    return {"type": "number", "description": "Температура, °C."}


def _common_inputs(required: list[str], *, with_temperature: bool = True,
                   units_default: str = "wt") -> tuple[dict[str, Any], list[str]]:
    properties: dict[str, Any] = {
        "database": _database_property(),
        "composition": _composition_schema(),
        "units": _units_property(units_default),
    }
    required = list(required)
    if with_temperature:
        properties["temperature_c"] = _temperature_property()
        if "temperature_c" not in required:
            required.append("temperature_c")
    return properties, required


def _tool_definitions() -> list[dict[str, Any]]:
    common = ("database", "composition")

    eq_props, eq_required = _common_inputs(["database", "composition"])
    props_props, props_required = _common_inputs(["database", "composition"])
    props_props["grain_size_um"] = {
        "type": "number",
        "description": "Размер зерна для σ_y = k/√d (мкм, необязательно).",
    }

    creep_props, creep_required = _common_inputs(["database", "composition"])
    creep_props["sigma_mpa"] = {"type": "number", "description": "Напряжение σ, МПа."}
    creep_required.append("sigma_mpa")
    creep_props["alloy"] = {
        "type": "string",
        "description": "Семейство сплава creep.def; по умолчанию 'General Steel'.",
        "default": "General Steel",
    }

    ttt_props, ttt_required = _common_inputs(
        ["database", "composition"], with_temperature=False)
    ttt_props["austenitisation_c"] = {
        "type": "number",
        "description": "Температура аустенитизации, °C (по умолчанию 850).",
        "default": 850.0,
    }
    ttt_props["grain"] = {
        "type": "number",
        "description": "Размер зерна (параметр модели), усл. ед. (по умолчанию 8).",
        "default": 8.0,
    }

    flow_props, flow_required = _common_inputs(["database", "composition"])
    flow_props["strain"] = {"type": "number", "description": "Деформация ε."}
    flow_props["strain_rate_per_s"] = {"type": "number", "description": "Скорость деформации ε̇, 1/с."}
    flow_required.extend(["strain", "strain_rate_per_s"])
    flow_props["alloy"] = {
        "type": "string",
        "description": "Семейство сплава; по умолчанию 'General Steel'.",
        "default": "General Steel",
    }

    temper_props, temper_required = _common_inputs(
        ["database", "composition"], with_temperature=False)
    temper_props["temperature_c"] = {
        "type": "number", "description": "Температура отпуска, °C (по умолчанию 500).",
        "default": 500.0,
    }
    temper_props["time_h"] = {
        "type": "number", "description": "Время отпуска, ч (по умолчанию 1).",
        "default": 1.0,
    }
    temper_props["bulk_gpa"] = {
        "type": "number",
        "description": "Объёмный модуль матрицы B, ГПа (ручной ввод, по умолчанию 170).",
        "default": 170.0,
    }

    reaus_props, reaus_required = _common_inputs(["database", "composition"])
    reaus_props["start_temp_c"] = {
        "type": "number", "description": "Верхняя граница скана, °C (по умолчанию 926.85).",
        "default": 926.85,
    }
    reaus_props["stop_temp_c"] = {
        "type": "number", "description": "Нижняя граница скана, °C (по умолчанию 426.85).",
        "default": 426.85,
    }
    reaus_props["step_c"] = {
        "type": "number", "description": "Шаг скана, °C (по умолчанию 25).",
        "default": 25.0,
    }

    sfe_props, sfe_required = _common_inputs(["database", "composition"])
    sfe_props["lsw"] = {
        "type": "object",
        "description": "Входы LSW-укрупнения (необязательно).",
        "properties": {
            "alloy": {"type": "string", "default": "General Steel"},
            "sigma_j_m2": {"type": "number", "description": "Межфазная энергия σ, Дж/м²."},
            "r0_nm": {"type": "number", "description": "Начальный радиус, нм."},
            "time_h": {"type": "number", "description": "Время, ч."},
            "n_alpha": {"type": "number", "description": "Растворимость в матрице Nα."},
            "n_beta": {"type": "number", "description": "Растворимость в частице Nβ."},
            "v_molar_m3_mol": {"type": "number", "description": "Молярный объём Vm, м³/моль."},
        },
    }
    sfe_props["fatigue"] = {
        "type": "object",
        "description": "Входы усталости Coffin–Manson (необязательно).",
        "properties": {
            "sigma_u_mpa": {"type": "number", "description": "Предел прочности σu, МПа."},
            "epsilon_f_prime": {"type": "number", "description": "Пластичность разрушения εf′."},
            "E_GPa": {"type": "number", "description": "Модуль Юнга E, ГПа."},
            "b": {"type": "number", "description": "Показатель b."},
            "c": {"type": "number", "description": "Показатель c."},
            "total_strain_range": {"type": "number", "description": "Размах деформации Δε."},
        },
    }

    return [
        {
            "name": "list_databases",
            "description": "Список доступных термодинамических баз ThermoGar с подписями и флагом поддержки JMatPro-моделей.",
            "inputSchema": {"type": "object", "properties": {}},
        },
        {
            "name": "equilibrium",
            "description": "Равновесие pycalphad по базе, составу (мас.% или ат.%) и температуре °C: фазовые доли (мольные, NP), матричная фаза, мольные доли.",
            "inputSchema": {"type": "object", "properties": eq_props, "required": eq_required},
        },
        {
            "name": "properties",
            "description": "Физические свойства по равновесию: теплопроводность λ, E/K/ν, молярный объём Vm, Hall–Petch k (и σ_y=k/√d при размере зерна), вязкость η, поверхностное натяжение σ.",
            "inputSchema": {"type": "object", "properties": props_props, "required": props_required},
        },
        {
            "name": "creep",
            "description": "Установившаяся скорость ползучести ε̇ и время до разрушения t_r по структуре creep.def.",
            "inputSchema": {"type": "object", "properties": creep_props, "required": creep_required},
        },
        {
            "name": "ttt_cct",
            "description": "Диаграммы TTT/CCT (сталь, модель Киркалди): Ms, Bs, начало феррита/перлита, носы TTT и кривые CCT.",
            "inputSchema": {"type": "object", "properties": ttt_props, "required": ttt_required},
        },
        {
            "name": "flow_stress",
            "description": "Кривая течения: напряжение по деформации DDG и по ползучести DDC, и что из них управляет.",
            "inputSchema": {"type": "object", "properties": flow_props, "required": flow_required},
        },
        {
            "name": "temper",
            "description": "Отпуск стали: предел текучести YS, прочности TS, твёрдость HV и HRC, радиус цементита.",
            "inputSchema": {"type": "object", "properties": temper_props, "required": temper_required},
        },
        {
            "name": "reaus",
            "description": "Реаустенитизация (сталь): температура Ae1, температура полного аустенита и равновесная доля аустенита Aeq(T).",
            "inputSchema": {"type": "object", "properties": reaus_props, "required": reaus_required},
        },
        {
            "name": "sfe_lsw_fatigue",
            "description": "Энергия дефектов упаковки SFE (γ, ΔG), опционально LSW-укрупнение r(t) и усталость Coffin–Manson N(Δε).",
            "inputSchema": {"type": "object", "properties": sfe_props, "required": sfe_required},
        },
    ]


# ---------------------------------------------------------------------------
# реализации инструментов
# ---------------------------------------------------------------------------
def _wrap_errors(function, *args: Any) -> dict[str, Any]:
    """Выполнить инструмент в потоке с таймаутом и завернуть исключения в текст."""
    kind, value = _run_with_timeout(function, *args, timeout=_timeout_seconds())
    if kind == "timeout":
        return _tool_error(
            f"таймаут: расчёт не уложился в {_timeout_seconds():.0f} с "
            "(THERMOGAR_MCP_TIMEOUT_SECONDS); попробуйте другой состав/T или увеличьте лимит"
        )
    if kind == "error":
        message = str(value) if value else "внутренняя ошибка расчёта"
        return _tool_error(message)
    return _tool_text(value)


def tool_list_databases(arguments: Mapping[str, Any] | None = None) -> dict[str, Any]:
    del arguments  # входных параметров нет
    rows: list[dict[str, Any]] = []
    for key, passport in sorted(_passports().items(), key=lambda item: (item[1].get("order", 999), item[0])):
        rows.append({
            "key": key,
            "label": passport.get("label", key),
            "jmatpro": key.startswith("jm_"),
            "elements": list(passport.get("elements", [])),
        })
    return {"databases": rows, "attribution": ATTRIBUTION}


def tool_equilibrium(arguments: Mapping[str, Any]) -> dict[str, Any]:
    from thermogar_jmatpro_inputs import run_equilibrium

    info = _resolve_database(arguments.get("database"))
    units = str(arguments.get("units", "wt"))
    temperature_k = _temperature_k(arguments.get("temperature_c"))
    composition = arguments.get("composition")
    if not isinstance(composition, Mapping) or not composition:
        raise ToolError("composition должен быть непустым объектом {элемент: доля}")
    comp_wt = _composition_wt(info["database"], composition, units, info["family"])
    phases = _model_phases(info["database"])
    run = run_equilibrium(comp_wt, temperature_k, database=info["database"],
                          family=info["family"], tdb_path=info["tdb_path"], phases=phases)
    return {
        "tool": "equilibrium",
        "database": info["key"],
        "label": info["label"],
        "temperature_c": round(temperature_k - 273.15, 4),
        "temperature_k": round(temperature_k, 4),
        "composition_wt_pct": dict(run.composition_wt),
        "mole_fractions": dict(run.mole_fractions),
        "phase_fractions_np": dict(run.phase_fractions),
        "dominant_phase": run.dominant_phase(),
        "units": {
            "temperature": "K",
            "composition_wt": "мас. %",
            "mole_fractions": "мольная доля",
            "phase_fractions_np": "мольная доля (NP)",
        },
        "quality": {"phase_fractions": "данные"},
        "sources": {"phase_fractions": "pycalphad equilibrium на " + info["tdb_path"]},
        "attribution": ATTRIBUTION,
    }


def tool_properties(arguments: Mapping[str, Any]) -> dict[str, Any]:
    from thermogar_jmatpro_report import (
        PROPERTY_DISPLAY_NAMES, PROPERTY_UNITS, build_jmatpro_report,
    )
    from thermogar_jmatpro_inputs import run_equilibrium

    info = _resolve_database(arguments.get("database"))
    _require_jmatpro(info, "properties")
    units = str(arguments.get("units", "wt"))
    temperature_k = _temperature_k(arguments.get("temperature_c"))
    composition = arguments.get("composition")
    if not isinstance(composition, Mapping) or not composition:
        raise ToolError("composition должен быть непустым объектом {элемент: доля}")
    comp_wt = _composition_wt(info["database"], composition, units, info["family"])
    phases = _model_phases(info["database"])
    run = run_equilibrium(comp_wt, temperature_k, database=info["database"],
                          family=info["family"], tdb_path=info["tdb_path"], phases=phases)
    grain = arguments.get("grain_size_um")
    grain_um = None if grain is None else _finite(grain, "grain_size_um")
    report = build_jmatpro_report(run.phases, temperature_k, grain_size_um=grain_um)

    properties: dict[str, Any] = {}
    for name in ("thermal_conductivity", "molar_volume", "youngs_modulus",
                 "bulk_modulus", "poissons_ratio", "hall_petch", "viscosity",
                 "surface_tension"):
        record = report["alloy"][name]
        properties[name] = {
            "display": PROPERTY_DISPLAY_NAMES[name],
            "value": record["value"],
            "unit": PROPERTY_UNITS[name],
            "covered_fraction": record["covered_fraction"],
            "missing_phases": list(record["missing_phases"]),
            "note": record["note"],
        }
    hall_petch = report["hall_petch"]
    return {
        "tool": "properties",
        "database": info["key"],
        "label": info["label"],
        "temperature_c": round(temperature_k - 273.15, 4),
        "temperature_k": round(temperature_k, 4),
        "has_any_data": report["has_any_data"],
        "phases": [
            {"phase": p["phase"], "fraction_pct": round(p["fraction_pct"], 6)}
            for p in report["phases"]
        ],
        "properties": properties,
        "hall_petch": {
            "k_MPa_sqrt_m": hall_petch["k_alloy"],
            "k_covered_fraction": hall_petch["k_covered_fraction"],
            "grain_size_um": hall_petch["grain_size_um"],
            "sigma_y_MPa": hall_petch["sigma_y_MPa"],
            "unit_sigma_y": "МПа (σ_y = k/√d)",
        },
        "quality": {name: "данные" for name in properties},
        "sources": {
            name: "таблица физических свойств JMatPro 7 (configs/jmatpro_properties)"
            for name in properties
        },
        "attribution": ATTRIBUTION,
    }


def _equilibrium_inputs(arguments: Mapping[str, Any]) -> dict[str, Any]:
    """Общие входы (равновесие + E/G/ν/σ_y/σp/SFE) для creep/flow/temper/sfe."""
    import thermogar_jmatpro_inputs as ji

    info = _resolve_database(arguments.get("database"))
    _require_jmatpro(info, "models")
    units = str(arguments.get("units", "wt"))
    temperature_k = _temperature_k(arguments.get("temperature_c"))
    composition = arguments.get("composition")
    if not isinstance(composition, Mapping) or not composition:
        raise ToolError("composition должен быть непустым объектом {элемент: доля}")
    comp_wt = _composition_wt(info["database"], composition, units, info["family"])
    phases = _model_phases(info["database"])
    known = {str(p).upper() for p in info["database"].phases}
    compute_sfe = "FCC_A1" in known and "HCP_A3" in known
    inputs = ji.equilibrium_inputs(comp_wt, temperature_k, database=info["database"],
                                   family=info["family"], tdb_path=info["tdb_path"],
                                   phases=phases, compute_sfe=compute_sfe)
    return {
        "info": info, "composition_wt": comp_wt, "inputs": inputs,
        "temperature_k": temperature_k, "compute_sfe": compute_sfe,
    }


def tool_creep(arguments: Mapping[str, Any]) -> dict[str, Any]:
    from thermogar_jmatpro_creep import resolve_structure
    import thermogar_jmatpro_models_report as mr

    common = _equilibrium_inputs(arguments)
    info = common["info"]
    inputs = common["inputs"]
    alloy = str(arguments.get("alloy", mr.DEFAULT_ALLOY))
    structure = resolve_structure(alloy)
    sigma_mpa = _finite(arguments.get("sigma_mpa"), "sigma_mpa")
    block = mr.build_creep_report(
        common["composition_wt"], structure=structure,
        temperature_k=common["temperature_k"], sigma_mpa=sigma_mpa,
        E_GPa=inputs.youngs_modulus_gpa, G_GPa=inputs.shear_modulus_gpa,
        sfe_J_m2=inputs.sfe.sfe_j_m2 if inputs.sfe else None,
        sigma_p_mpa=inputs.sigma_p_mpa,
    )
    if not block.get("available"):
        raise ToolError(block.get("reason") or "ползучесть недоступна для этого состава")
    values = block["values"]
    return {
        "tool": "creep",
        "database": info["key"],
        "alloy": alloy,
        "structure": values["structure"],
        "temperature_k": values["temperature_k"],
        "sigma_mpa": values["sigma_mpa"],
        "rate_per_s": values["rate_per_s"],
        "rupture_hours": values["rupture_hours"],
        "E_GPa": values["E_GPa"],
        "G_GPa": values["G_GPa"],
        "sfe_J_m2": values["sfe_J_m2"],
        "sigma_p_mpa": values["sigma_p_mpa"],
        "units": {"rate_per_s": "1/с", "rupture_hours": "ч", "sigma_mpa": "МПа",
                  "E_GPa": "ГПа", "G_GPa": "ГПа", "sfe_J_m2": "Дж/м²"},
        "quality": block["quality"],
        "sources": block["sources"],
        "note": block["note"],
        "attribution": ATTRIBUTION,
    }


def tool_ttt_cct(arguments: Mapping[str, Any]) -> dict[str, Any]:
    import thermogar_jmatpro_models_report as mr
    import thermogar_jmatpro_ttt as jttt

    info = _resolve_database(arguments.get("database"))
    _require_jmatpro(info, "ttt_cct")
    if info["family"] not in STEEL_FAMILIES:
        raise ToolError(
            f"TTT/CCT — стальная модель; база {info['key']!r} не является стальной "
            "(нужны jm_fe/jm_ss/jm_gs/jm_ci)")
    units = str(arguments.get("units", "wt"))
    composition = arguments.get("composition")
    if not isinstance(composition, Mapping) or not composition:
        raise ToolError("composition должен быть непустым объектом {элемент: доля}")
    comp_wt = _composition_wt(info["database"], composition, units, info["family"])
    if not mr.is_steel_composition(comp_wt):
        raise ToolError("модель стальная: нужен состав с Fe и C (мас.%)")
    austenitisation_c = _finite(arguments.get("austenitisation_c", 850.0),
                                "austenitisation_c")
    grain = _finite(arguments.get("grain", 8.0), "grain")
    start_temp_k = austenitisation_c + 273.15
    thermo = jttt.thermo_inputs_pycalphad(
        comp_wt, tdb_path=info["tdb_path"],
        start_temp_K=start_temp_k, stop_temp_K=start_temp_k - 300.0, step_K=25.0,
    )
    block = mr.build_ttt_report(
        comp_wt, TFs_K=thermo["TFs"], TPs_K=thermo["TPs"],
        veq_T=thermo["veq_T"], veq_F=thermo["veq_F"],
        start_temp_K=start_temp_k, grain=grain,
    )
    if not block.get("available"):
        raise ToolError(block.get("reason") or "TTT/CCT недоступна для этого состава")
    return {
        "tool": "ttt_cct",
        "database": info["key"],
        "values": block["values"],
        "ttt_nose": block["ttt_nose"],
        "cct": block["cct"],
        "quality": block["quality"],
        "sources": block["sources"],
        "note": block["note"],
        "attribution": ATTRIBUTION,
    }


def tool_flow_stress(arguments: Mapping[str, Any]) -> dict[str, Any]:
    from thermogar_jmatpro_creep import resolve_structure
    import thermogar_jmatpro_models_report as mr

    common = _equilibrium_inputs(arguments)
    info = common["info"]
    inputs = common["inputs"]
    alloy = str(arguments.get("alloy", mr.DEFAULT_ALLOY))
    structure = resolve_structure(alloy)
    strain = _finite(arguments.get("strain"), "strain")
    strain_rate = _finite(arguments.get("strain_rate_per_s"), "strain_rate_per_s")
    block = mr.build_flow_report(
        common["composition_wt"], material=alloy, structure=structure,
        temperature_k=common["temperature_k"], strain=strain,
        strain_rate_per_s=strain_rate, sigma02_mpa=inputs.sigma_y_mpa,
        E_GPa=inputs.youngs_modulus_gpa, G_GPa=inputs.shear_modulus_gpa,
        sfe_J_m2=inputs.sfe.sfe_j_m2 if inputs.sfe else None,
        sigma_p_mpa=inputs.sigma_p_mpa,
    )
    values = block["values"]
    return {
        "tool": "flow_stress",
        "database": info["key"],
        "alloy": alloy,
        "structure": structure,
        "temperature_k": values["temperature_k"],
        "strain": values["strain"],
        "strain_rate_per_s": values["strain_rate_per_s"],
        "sigma02_mpa": values["sigma02_mpa"],
        "E_GPa": values["E_GPa"],
        "ddg_mpa": values["ddg_mpa"],
        "ddc_mpa": values["ddc_mpa"],
        "controlling_mpa": values["controlling_mpa"],
        "mechanism": values["mechanism"],
        "units": {"stress": "МПа", "strain_rate_per_s": "1/с"},
        "quality": block["quality"],
        "sources": block["sources"],
        "note": block["note"],
        "attribution": ATTRIBUTION,
    }


def tool_temper(arguments: Mapping[str, Any]) -> dict[str, Any]:
    import thermogar_jmatpro_models_report as mr
    import thermogar_jmatpro_temper as jtemper

    info = _resolve_database(arguments.get("database"))
    _require_jmatpro(info, "temper")
    if info["family"] not in STEEL_FAMILIES:
        raise ToolError("отпуск — стальная модель; нужна база jm_fe/jm_ss/jm_gs/jm_ci")
    units = str(arguments.get("units", "wt"))
    composition = arguments.get("composition")
    if not isinstance(composition, Mapping) or not composition:
        raise ToolError("composition должен быть непустым объектом {элемент: доля}")
    comp_wt = _composition_wt(info["database"], composition, units, info["family"])
    carbon_wt = float(comp_wt.get("C", 0.0))
    if carbon_wt <= 0.0:
        raise ToolError("отпуск — стальная модель: нужен углерод C (мас.%) > 0")
    temperature_c = _finite(arguments.get("temperature_c", 500.0), "temperature_c")
    temperature_k = temperature_c + 273.15
    time_h = _finite(arguments.get("time_h", 1.0), "time_h")
    bulk_gpa = _finite(arguments.get("bulk_gpa", 170.0), "bulk_gpa")
    if time_h <= 0.0:
        raise ToolError("time_h должен быть > 0")

    common = _equilibrium_inputs(dict(arguments, temperature_c=temperature_c))
    inputs = common["inputs"]
    e_gpa = inputs.youngs_modulus_gpa
    nu = inputs.poissons_ratio
    g_gpa = e_gpa / (2.0 * (1.0 + nu))
    matrix = jtemper.MatrixProperties(g_gpa * 1e9, bulk_gpa * 1e9, e_gpa * 1e9, nu)
    block = mr.build_temper_report(
        carbon_wt_percent=carbon_wt, temperature_k=temperature_k,
        time_s=time_h * 3600.0, matrix=matrix,
    )
    values = block["values"]
    return {
        "tool": "temper",
        "database": info["key"],
        "carbon_wt_percent": values["carbon_wt_percent"],
        "temperature_k": values["temperature_k"],
        "time_h": values["time_s"] / 3600.0,
        "yield_strength_mpa": values["yield_strength_mpa"],
        "tensile_strength_mpa": values["tensile_strength_mpa"],
        "hardness_hv": values["hardness_hv"],
        "hardness_hrc": values["hardness_hrc"],
        "radius_nm": values["radius_nm"],
        "m3c_fraction": values["m3c_fraction"],
        "units": {"strength": "МПа", "hardness_hv": "HV", "hardness_hrc": "HRC",
                  "radius_nm": "нм", "m3c_fraction": "мольная доля"},
        "quality": block["quality"],
        "sources": block["sources"],
        "note": block["note"],
        "attribution": ATTRIBUTION,
    }


def tool_reaus(arguments: Mapping[str, Any]) -> dict[str, Any]:
    import thermogar_jmatpro_inputs as ji
    import thermogar_jmatpro_models_report as mr

    info = _resolve_database(arguments.get("database"))
    _require_jmatpro(info, "reaus")
    if info["family"] not in STEEL_FAMILIES:
        raise ToolError("реаустенитизация — стальная модель; нужна база jm_fe/jm_ss/jm_gs/jm_ci")
    units = str(arguments.get("units", "wt"))
    composition = arguments.get("composition")
    if not isinstance(composition, Mapping) or not composition:
        raise ToolError("composition должен быть непустым объектом {элемент: доля}")
    comp_wt = _composition_wt(info["database"], composition, units, info["family"])
    if not mr.is_steel_composition(comp_wt):
        raise ToolError("модель стальная: нужен состав с Fe и C (мас.%)")
    start_k = _finite(arguments.get("start_temp_c", 926.85), "start_temp_c") + 273.15
    stop_k = _finite(arguments.get("stop_temp_c", 426.85), "stop_temp_c") + 273.15
    step_k = _finite(arguments.get("step_c", 25.0), "step_c")
    phases = _model_phases(info["database"])
    eq = ji.reaustenitisation_equilibrium_inputs(
        comp_wt, database=info["database"], family=info["family"],
        tdb_path=info["tdb_path"], phases=phases,
        start_temp_k=start_k, stop_temp_k=stop_k, step_k=step_k,
    )
    if eq.ae1_k is None or eq.full_austenite_k is None:
        raise ToolError(
            "не удалось определить Ae1/полный аустенит в просканированном окне "
            "температур; расширьте окно (start_temp_c/stop_temp_c)")
    block = mr.build_reaus_report(
        ae1_K=eq.ae1_k, full_austenite_K=eq.full_austenite_k,
        pearlite_fraction=eq.pearlite_fraction or 0.0,
        ferrite_fraction=eq.ferrite_fraction or 0.0,
        a_eq_T=eq.a_eq_temperature_k, a_eq_F=eq.a_eq_fraction,
    )
    values = block["values"]
    return {
        "tool": "reaus",
        "database": info["key"],
        "ae1_k": values["ae1_k"],
        "full_austenite_k": values["full_austenite_k"],
        "ae1_c": values["ae1_k"] - 273.15,
        "full_austenite_c": values["full_austenite_k"] - 273.15,
        "pearlite_fraction": values["pearlite_fraction"],
        "ferrite_fraction": values["ferrite_fraction"],
        "a_eq": block["a_eq"],
        "kinetic_computed": block["kinetic_computed"],
        "units": {"temperature": "K", "fractions": "мольная доля"},
        "quality": block["quality"],
        "sources": block["sources"],
        "note": block["note"],
        "attribution": ATTRIBUTION,
    }


def tool_sfe_lsw_fatigue(arguments: Mapping[str, Any]) -> dict[str, Any]:
    import thermogar_jmatpro_models_report as mr

    common = _equilibrium_inputs(arguments)
    info = common["info"]
    inputs = common["inputs"]
    if inputs.sfe is None:
        raise ToolError(
            "SFE не посчитана: в базе нет пары FCC_A1/HCP_A3 для разности Гиббса")
    sfe = inputs.sfe
    output: dict[str, Any] = {
        "tool": "sfe_lsw_fatigue",
        "database": info["key"],
        "sfe": mr.sfe_summary(
            sfe_j_m2=sfe.sfe_j_m2, delta_g_j_mol=sfe.delta_g_j_mol,
            temperature_k=sfe.temperature_k, g_fcc_j_mol=sfe.g_fcc_j_mol,
            g_hcp_j_mol=sfe.g_hcp_j_mol,
        ),
        "attribution": ATTRIBUTION,
    }

    lsw = arguments.get("lsw")
    if isinstance(lsw, Mapping) and lsw:
        import thermogar_jmatpro_coarsen as jcoarsen

        alloy = str(lsw.get("alloy", mr.DEFAULT_ALLOY))
        sigma_j_m2 = _finite(lsw.get("sigma_j_m2"), "lsw.sigma_j_m2")
        r0_nm = _finite(lsw.get("r0_nm"), "lsw.r0_nm")
        time_h = _finite(lsw.get("time_h"), "lsw.time_h")
        n_alpha = _finite(lsw.get("n_alpha"), "lsw.n_alpha")
        n_beta = _finite(lsw.get("n_beta"), "lsw.n_beta")
        v_molar = _finite(lsw.get("v_molar_m3_mol"), "lsw.v_molar_m3_mol")
        if r0_nm <= 0.0 or time_h <= 0.0:
            raise ToolError("lsw.r0_nm и lsw.time_h должны быть > 0")
        d_eff = jcoarsen.coarse_effective_diffusivity(
            mr.coarsen_alloy_name(alloy), common["composition_wt"],
            common["temperature_k"])
        output["lsw"] = mr.build_coarsen_report(
            sigma_j_m2=sigma_j_m2, d_eff_m2_s=d_eff, v_molar_m3_mol=v_molar,
            n_alpha=n_alpha, n_beta=n_beta, temperature_k=common["temperature_k"],
            r0_m=r0_nm * 1e-9, time_s=time_h * 3600.0,
        )

    fatigue = arguments.get("fatigue")
    if isinstance(fatigue, Mapping) and fatigue:
        sigma_u = _finite(fatigue.get("sigma_u_mpa"), "fatigue.sigma_u_mpa")
        epsilon_f = _finite(fatigue.get("epsilon_f_prime"), "fatigue.epsilon_f_prime")
        e_gpa = _finite(fatigue.get("E_GPa"), "fatigue.E_GPa")
        b = _finite(fatigue.get("b"), "fatigue.b")
        c = _finite(fatigue.get("c"), "fatigue.c")
        total_strain = _finite(fatigue.get("total_strain_range"),
                               "fatigue.total_strain_range")
        output["fatigue"] = mr.build_fatigue_report(
            sigma_u_mpa=sigma_u, epsilon_f_prime=epsilon_f, E_GPa=e_gpa,
            b=b, c=c, total_strain_range=total_strain,
        )
    return output


_TOOL_HANDLERS = {
    "list_databases": tool_list_databases,
    "equilibrium": tool_equilibrium,
    "properties": tool_properties,
    "creep": tool_creep,
    "ttt_cct": tool_ttt_cct,
    "flow_stress": tool_flow_stress,
    "temper": tool_temper,
    "reaus": tool_reaus,
    "sfe_lsw_fatigue": tool_sfe_lsw_fatigue,
}


# ---------------------------------------------------------------------------
# диспетчер JSON-RPC (общий для stdio и HTTP)
# ---------------------------------------------------------------------------
def dispatch(message: Any) -> dict[str, Any] | None:
    """Обработать одно JSON-RPC сообщение и вернуть ответ (None — уведомление)."""
    if not isinstance(message, dict):
        return _error_dict(None, INVALID_REQUEST, "запрос должен быть объектом JSON")
    method = message.get("method")
    request_id = message.get("id")
    params = message.get("params")

    if method == "initialize":
        return _response_dict(request_id, {
            "protocolVersion": PROTOCOL_VERSION,
            "capabilities": {"tools": {"listChanged": False}},
            "serverInfo": {"name": SERVER_NAME, "version": SERVER_VERSION},
        })
    if method == "notifications/initialized":
        return None  # уведомление, без ответа
    if method == "ping":
        return _response_dict(request_id, {})
    if method == "tools/list":
        return _response_dict(request_id, {"tools": _tool_definitions()})
    if method == "tools/call":
        if not isinstance(params, dict):
            return _error_dict(request_id, INVALID_PARAMS, "params должен быть объектом")
        name = params.get("name")
        arguments = params.get("arguments") or {}
        if name not in _TOOL_HANDLERS:
            return _error_dict(request_id, INVALID_PARAMS,
                               f"неизвестный инструмент {name!r}")
        if not isinstance(arguments, Mapping):
            return _error_dict(request_id, INVALID_PARAMS, "arguments должен быть объектом")
        handler = _TOOL_HANDLERS[name]
        return _response_dict(request_id, _wrap_errors(handler, arguments))
    return _error_dict(request_id, METHOD_NOT_FOUND, f"неизвестный метод {method!r}")


def _run_stdio() -> None:
    while True:
        line = sys.stdin.buffer.readline(MAX_INPUT_BYTES + 1)
        if not line:
            break  # EOF — клиент закрыл stdin
        if len(line) > MAX_INPUT_BYTES:
            # Слишком длинная строка: дочитать её остаток и вернуть ошибку.
            while line and not line.endswith(b"\n"):
                line = sys.stdin.buffer.readline(MAX_INPUT_BYTES + 1)
            _send(_error_dict(None, PARSE_ERROR,
                              f"запрос превышает лимит {MAX_INPUT_BYTES} байт"))
            continue
        stripped = line.strip()
        if not stripped:
            continue
        try:
            message = json.loads(stripped.decode("utf-8"))
        except (UnicodeDecodeError, ValueError):
            _send(_error_dict(None, PARSE_ERROR, "некорректный JSON-RPC запрос"))
            continue
        try:
            response = dispatch(message)
        except BaseException as error:  # noqa: BLE001 — сервер не должен падать
            response = _error_dict(None, INTERNAL_ERROR, f"внутренняя ошибка: {error}")
        if response is not None:
            _send(response)


# ---------------------------------------------------------------------------
# Streamable HTTP (волна 30-З): 127.0.0.1, Bearer-токен, лимит и таймаут
# ---------------------------------------------------------------------------
HTTP_MCP_PATH = "/mcp"
HTTP_REQUEST_TIMEOUT_SECONDS = 30.0

#: Коды ошибок HTTP-слоя (поверх JSON-RPC; важны HTTP-статусы).
AUTH_ERROR = -32001
DISABLED_ERROR = -32002
ORIGIN_ERROR = -32003
BODY_TOO_LARGE_ERROR = -32004


class _McpHttpHandler(http.server.BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    server_version = "thermogar-mcp"

    def log_message(self, format: str, *args: Any) -> None:  # noqa: A002
        # Токены и содержимое запросов в журнал не пишем; запросы не логируем.
        del format, args

    def _settings(self) -> dict[str, Any]:
        from thermogar_mcp_access import load_settings

        return load_settings(self.server.mcp_paths)

    def _send_bytes(self, status: int, body: bytes, content_type: str,
                    extra: Mapping[str, str] | None = None) -> None:
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("MCP-Protocol-Version", PROTOCOL_VERSION)
        self.send_header("Connection", "close")
        for key, value in (extra or {}).items():
            self.send_header(key, value)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        if body:
            self.wfile.write(body)

    def _send_json(self, status: int, payload: Mapping[str, Any],
                   extra: Mapping[str, str] | None = None) -> None:
        body = json.dumps(payload, ensure_ascii=False,
                          separators=(",", ":")).encode("utf-8")
        self._send_bytes(status, body, "application/json", extra)

    def _send_unauthorized(self) -> None:
        self._send_json(401, _error_dict(None, AUTH_ERROR, "unauthorized"),
                        extra={"WWW-Authenticate": 'Bearer realm="thermogar-mcp"'})

    def _send_disabled(self) -> None:
        self._send_json(503, _error_dict(None, DISABLED_ERROR,
                                         "MCP HTTP access is disabled"))

    def _authorized(self, settings: Mapping[str, Any]) -> bool:
        token = settings.get("token", "")
        if not isinstance(token, str) or not token:
            return False
        expected = "Bearer " + token
        provided = self.headers.get("Authorization", "")
        return secrets.compare_digest(provided, expected)

    def _origin_allowed(self) -> bool:
        origin = self.headers.get("Origin")
        if not origin or origin == "null":
            return True
        # Только loopback-источники; внешний сайт (DNS rebinding) отклоняется.
        return origin.startswith(("http://127.0.0.1", "http://localhost",
                                  "http://[::1]"))

    def _guard(self, settings: Mapping[str, Any]) -> bool:
        if not settings.get("enabled", False):
            self._send_disabled()
            return False
        if not self._origin_allowed():
            self._send_json(403, _error_dict(None, ORIGIN_ERROR,
                                             "origin not allowed"))
            return False
        if not self._authorized(settings):
            self._send_unauthorized()
            return False
        return True

    def _read_body(self) -> bytes | None:
        raw = self.headers.get("Content-Length")
        try:
            length = int(raw) if raw is not None else 0
        except ValueError:
            self._send_json(400, _error_dict(None, PARSE_ERROR, "bad Content-Length"))
            return None
        if length < 0:
            self._send_json(400, _error_dict(None, PARSE_ERROR, "bad Content-Length"))
            return None
        if length > MAX_INPUT_BYTES:
            # Прочитать и отбросить тело (с ограничением), чтобы клиент успел
            # дописать запрос и прочитал 413 без обрыва соединения (RST).
            remaining = min(length, MAX_INPUT_BYTES + 1024 * 1024)
            while remaining > 0:
                chunk = self.rfile.read(min(65536, remaining))
                if not chunk:
                    break
                remaining -= len(chunk)
            self._send_json(413, _error_dict(
                None, BODY_TOO_LARGE_ERROR,
                f"request exceeds {MAX_INPUT_BYTES} bytes"))
            return None
        if length == 0:
            return b""
        body = self.rfile.read(length)
        return body

    def do_POST(self) -> None:
        try:
            self.connection.settimeout(HTTP_REQUEST_TIMEOUT_SECONDS)
        except OSError:
            pass
        settings = self._settings()
        if not self._guard(settings):
            return
        body = self._read_body()
        if body is None:
            return
        if not body.strip():
            self._send_json(400, _error_dict(None, PARSE_ERROR, "empty body"))
            return
        try:
            message = json.loads(body.decode("utf-8"))
        except (UnicodeDecodeError, ValueError):
            self._send_json(200, _error_dict(None, PARSE_ERROR,
                                             "некорректный JSON-RPC запрос"))
            return
        try:
            response = dispatch(message)
        except BaseException as error:  # noqa: BLE001 — сервер не должен падать
            response = _error_dict(None, INTERNAL_ERROR, f"внутренняя ошибка: {error}")
        if response is None:
            self._send_bytes(202, b"", "application/json")
            return
        self._send_json(200, response)

    def do_GET(self) -> None:
        # Сервер без серверных сообщений: авторизованный GET открывает SSE-поток
        # и сразу закрывает его (клиенту нечего слушать). Метод поддерживается,
        # как требует Streamable HTTP.
        try:
            self.connection.settimeout(HTTP_REQUEST_TIMEOUT_SECONDS)
        except OSError:
            pass
        settings = self._settings()
        if not self._guard(settings):
            return
        self.send_response(200)
        self.send_header("Content-Type", "text/event-stream")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Connection", "close")
        self.send_header("MCP-Protocol-Version", PROTOCOL_VERSION)
        self.end_headers()
        self.wfile.write(b": thermogar-mcp: no server-initiated messages\n\n")
        self.wfile.flush()


def run_http_server() -> int:
    """Поднять Streamable HTTP-сервер на 127.0.0.1; 0 если выключен (без bind)."""
    from thermogar_mcp_access import (DEFAULT_HOST, ensure_token, load_settings,
                                      save_settings)
    from thermogar_paths import ThermoGarPaths

    paths = ThermoGarPaths()
    settings = load_settings(paths)
    if not settings.get("enabled", False):
        print("thermogar-mcp: HTTP access is disabled "
              "(enable it in Настройки → MCP-доступ)", file=sys.stderr)
        return 0
    if not settings.get("token") or len(settings["token"]) < 43:
        settings = ensure_token(settings)
        save_settings(paths, settings)
    host = DEFAULT_HOST
    port = int(settings["port"])
    server = socketserver.ThreadingTCPServer((host, port), _McpHttpHandler)
    server.daemon_threads = True
    server.allow_reuse_address = True
    server.mcp_paths = paths
    server.timeout = 1.0  # между запросами перечитываем флаг enabled
    print(f"thermogar-mcp: listening on http://{host}:{port}{HTTP_MCP_PATH}",
          file=sys.stderr)
    try:
        while True:
            if not load_settings(paths).get("enabled", False):
                break  # «выкл» в настройках → закрыть сокет, не слушать порт
            server.handle_request()
    finally:
        server.server_close()
    print("thermogar-mcp: disabled, stopped listening", file=sys.stderr)
    return 0


def main() -> None:
    if "--http" in sys.argv[1:]:
        run_http_server()
        return
    _run_stdio()


if __name__ == "__main__":
    main()

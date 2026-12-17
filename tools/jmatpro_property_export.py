#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""Экспорт расшифрованных баз свойств JMatPro 7 (``*.CDB``) в таблицы ThermoGar.

Зачем модуль существует
------------------------
Сырые ``dbs/property/*.CDB`` — текст, зашифрованный AES-256-CBC; владелец
разрешил использовать извлечённые данные с атрибуцией (см.
``JMatPro Reverse/extract/PERENOS_FUNKCIONALA.md`` §3).  Этот скрипт читает
*расшифрованные* копии ``JMatPro Reverse/extract/decrypted/property/*.CDB`` и
записывает компактные JSON-таблицы в ``configs/jmatpro_properties/``.

Он не требует pycalphad и не обращается к сети.  Запуск повторяемый: байты
результата детерминированы.

Что делается
------------
* логические записи ``FUN``/``XFN``/``PAR``/``XPR`` склеиваются из строк
  (комментарий ``$``/``#`` *внутри* записи её не обрывает — так исправлены две
  записи ``XPR ... FE|CR`` и ``FE|SI``, которые парсер разведки терял);
* выражения разбираются собственным рекурсивным парсером и свёртываются в
  полиномы по T (целые степени, включая ``T**(-1)``) с разрешением ссылок на
  ``FUN``/``XFN`` (включая ``0.6667*ECO6C+0.3333*ECR6C``);
* три явные опечатки источника нормализуются и перечисляются в манифесте
  (``T*82``/``T*3``/``T*2`` вместо ``T**2``/``T**3``; ``PRFCC V``/``TCFCC V``
  вместо ``PRFCCV``/``TCFCCV``).  Сырая строка сохраняется рядом.

Формат JSON (schema ``thermogar-jmatpro-property-1``)::

    {
      "schema": "thermogar-jmatpro-property-1",
      "name": "Youngs_Modulus",
      "cdb_property": "YOUNGS_MODULUS",
      "units": "GPa",
      "attribution": "...",
      "source": {"file": "Youngs_Modulus.CDB", "sha256": "...", "bytes": 411488},
      "header": ["$ VERSION ..."],
      "functions": [
        {"name": "EFCCAL", "kind": "FUN", "tlow": 273.15, "thigh": 6000.0,
         "expression": "...", "raw_expression": "...",
         "polynomial": [[0, 75.0], [1, -0.019], [2, -2.2e-5]]}
      ],
      "parameters": [
        {"kind": "PAR", "property": "YOUNGS_MODULUS", "phase": "FCC_A1",
         "constituents": [["AL"], ["VA"]], "degree": 0,
         "tlow": 273.15, "thigh": 6000.0, ...}
      ],
      "counts": {...},
      "normalizations": [...]
    }

Запуск::

    python -B -X utf8 tools/jmatpro_property_export.py \
        --src "D:/Pets/JMatPro Reverse/extract/decrypted/property" \
        --out configs/jmatpro_properties
"""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import re
from pathlib import Path
from typing import Any, Iterable

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_SRC = Path(r"D:\Pets\JMatPro Reverse\extract\decrypted\property")
DEFAULT_OUT = ROOT / "configs" / "jmatpro_properties"
SCHEMA = "thermogar-jmatpro-property-1"
EXPORTER_VERSION = "1.0"

ATTRIBUTION = (
    "JMatPro 7, Sente Software Ltd. (commercial physical-property databases "
    "dbs/property/*.CDB). The right holder allowed use of the data in "
    "ThermoGar with attribution in the user guide (JMatPro Reverse, "
    "PERENOS_FUNKCIONALA.md, section 3). Coefficients are copied unchanged "
    "from the decrypted CDB unless listed in 'normalizations'."
)

# (имя файла CDB без расширения, ключ свойства в CDB, единицы, русское имя)
PROPERTY_FILES: tuple[tuple[str, str, str, str], ...] = (
    ("Youngs_Modulus", "YOUNGS_MODULUS", "GPa", "модуль Юнга E"),
    ("Bulk_Modulus", "BULK_MODULUS", "GPa", "объёмный модуль K"),
    ("Poissons_Ratio", "POISSONS_RATIO", "1 (безразмерный)", "коэффициент Пуассона ν"),
    ("Molar_Volume", "M_V", "m^3/mol", "молярный объём Vm"),
    ("Thermal_Conductivity", "TH_COND", "W/(m*K)", "теплопроводность λ"),
    ("Viscosity", "A,Q", "A: mPa*s; Q: J/mol", "вязкость η = A*exp(Q/(R*T))"),
    ("Surface_Tension", "SURFACE_TENSION", "mN/m", "поверхностное натяжение σ"),
    ("Hall_Petch", "H_P_K", "MPa*m^(1/2)", "коэффициент Холла–Петча k"),
)

RECORD_KEYWORDS = ("FUN", "XFN", "PAR", "XPR", "PHASE", "CONST", "END")
RECORD_START_RE = re.compile(r"^(FUN|XFN|PAR|XPR|PHASE|CONST|END)\b")

# Опечатки, наблюдаемые в исходных CDB.  Нормализация — только для этих
# конкретных шаблонов; всё остальное должно разбираться как есть.
_NORMALIZATIONS: tuple[tuple[re.Pattern[str], str, str], ...] = (
    (re.compile(r"T\s*\*\s*82(?![0-9*])"), "T**2", "T*82 -> T**2 (вероятно, степень 2)"),
    (re.compile(r"T\s*\*\s*3(?![0-9*])"), "T**3", "T*3 -> T**3"),
    (re.compile(r"T\s*\*\s*2(?![0-9*])"), "T**2", "T*2 -> T**2"),
    (re.compile(r"PRFCC\s+V\b"), "PRFCCV", "PRFCC V -> PRFCCV"),
    (re.compile(r"TCFCC\s+V\b"), "TCFCCV", "TCFCC V -> TCFCCV"),
    # единственное вхождение (Molar_Volume.CDB:2270, MVCR6C): лишний фрагмент
    # экспоненты; по порядку величины других M6C-функций это -2.7199E-17*T**3
    (re.compile(r"2\.7199E-17E-12(?=\*T\*\*3)"), "2.7199E-17", "2.7199E-17E-12 -> 2.7199E-17"),
)


class ExportError(ValueError):
    """Ошибка разбора исходной CDB или выражения."""


# --------------------------------------------------------------------------
# 1. Логические записи
# --------------------------------------------------------------------------
def logical_records(text: str) -> tuple[list[str], list[str]]:
    """Вернуть (комментарии, записи).  Комментарий внутри записи её не рвёт."""
    comments: list[str] = []
    records: list[str] = []
    current: str | None = None
    for raw in text.splitlines():
        line = "".join(ch if ord(ch) >= 32 else " " for ch in raw).strip()
        if not line:
            continue
        if line.startswith("$") or line.startswith("#"):
            comments.append(line)
            continue  # НЕ закрываем current: комментарий может стоять внутри записи
        if RECORD_START_RE.match(line):
            if current is not None:
                records.append(current)
            current = line
        elif current is not None:
            current = current + " " + line
        # строка до первой записи (мусор) игнорируется
    if current is not None:
        records.append(current)
    return comments, records


def _clean_record(record: str) -> str:
    # '!' — разделитель полей, а не обязательно конец записи: у GRAPHITE и
    # SILICON (Thermal_Conductivity) Thigh стоит на следующей строке после '; !'.
    record = record.replace("!", " ")
    return re.sub(r"\s+", " ", record).strip()


# --------------------------------------------------------------------------
# 2. Парсер выражений
# --------------------------------------------------------------------------
_TOKEN_RE = re.compile(
    r"\s*(?:(?P<num>(?:\d+\.\d*|\.\d+|\d+)(?:[Ee][+-]?\d+)?)"
    r"|(?P<ident>[A-Za-z_][A-Za-z0-9_]*)"
    r"|(?P<op>\*\*|[+\-*/()]))"
)

Poly = dict[int, float]


def _poly_add(a: Poly, b: Poly, sign: float = 1.0) -> Poly:
    out = dict(a)
    for power, coeff in b.items():
        value = out.get(power, 0.0) + sign * coeff
        if value == 0.0:
            out.pop(power, None)
        else:
            out[power] = value
    return out


def _poly_scale(a: Poly, factor: float) -> Poly:
    if factor == 0.0:
        return {}
    return {power: coeff * factor for power, coeff in a.items() if coeff * factor != 0.0}


def _poly_mul(a: Poly, b: Poly) -> Poly:
    out: Poly = {}
    for p1, c1 in a.items():
        for p2, c2 in b.items():
            out[p1 + p2] = out.get(p1 + p2, 0.0) + c1 * c2
    return {p: c for p, c in out.items() if c != 0.0}


def _poly_pow(base: Poly, exponent: int) -> Poly:
    if exponent < -64 or exponent > 64:
        raise ExportError(f"Неразумная степень полинома: {exponent}")
    if exponent == 0:
        return {0: 1.0}
    if exponent < 0:
        if len(base) != 1:
            raise ExportError("Отрицательная степень допустима только для одночлена")
        (power, coeff), = base.items()
        if coeff == 0.0:
            raise ExportError("Деление на ноль")
        return {power * exponent: coeff ** exponent}
    result: Poly = {0: 1.0}
    factor = dict(base)
    n = exponent
    while n:
        if n & 1:
            result = _poly_mul(result, factor)
        n >>= 1
        if n:
            factor = _poly_mul(factor, factor)
    return result


class _ExpressionParser:
    """Рекурсивный парсер выражений CDB в полиномы по T."""

    def __init__(self, expression: str, resolver: Any) -> None:
        self.expression = expression
        self.resolver = resolver
        self.tokens: list[tuple[str, str]] = []
        pos = 0
        while pos < len(expression):
            match = _TOKEN_RE.match(expression, pos)
            if match is None:
                raise ExportError(f"Непонятный символ в выражении {expression!r} на позиции {pos}")
            pos = match.end()
            kind = match.lastgroup
            assert kind is not None
            text = match.group(kind)
            if kind == "ident" and text == "T":
                kind, text = "T", "T"
            self.tokens.append((kind, text))
        if pos != len(expression):
            raise ExportError(f"Выражение разобрано не полностью: {expression!r}")
        self.index = 0

    def peek(self) -> tuple[str, str] | None:
        return self.tokens[self.index] if self.index < len(self.tokens) else None

    def take(self) -> tuple[str, str]:
        token = self.peek()
        if token is None:
            raise ExportError(f"Неожиданный конец выражения {self.expression!r}")
        self.index += 1
        return token

    def parse(self) -> Poly:
        result = self.parse_sum()
        if self.peek() is not None:
            raise ExportError(f"Лишние токены в {self.expression!r}: {self.tokens[self.index:]}")
        return result

    def parse_sum(self) -> Poly:
        result = self.parse_product()
        while (token := self.peek()) is not None and token[0] == "op" and token[1] in "+-":
            self.take()
            right = self.parse_product()
            result = _poly_add(result, right, 1.0 if token[1] == "+" else -1.0)
        return result

    def parse_product(self) -> Poly:
        result = self.parse_unary()
        while (token := self.peek()) is not None and token[0] == "op" and token[1] in "*/":
            self.take()
            right = self.parse_unary()
            if token[1] == "*":
                result = _poly_mul(result, right)
            else:
                if len(right) == 1:
                    (power, coeff), = right.items()
                    if coeff == 0.0:
                        raise ExportError("Деление на ноль")
                    result = {p - power: c / coeff for p, c in result.items()}
                else:
                    raise ExportError(f"Деление на многочлен не поддерживается: {self.expression!r}")
        return result

    def parse_unary(self) -> Poly:
        token = self.peek()
        if token is not None and token[0] == "op" and token[1] in "+-":
            self.take()
            value = self.parse_unary()
            return value if token[1] == "+" else _poly_scale(value, -1.0)
        return self.parse_power()

    def parse_power(self) -> Poly:
        base = self.parse_atom()
        token = self.peek()
        if token is not None and token[0] == "op" and token[1] == "**":
            self.take()
            exponent = self.parse_unary()
            if len(exponent) != 1 or 0 not in exponent:
                raise ExportError(f"Показатель степени должен быть числом: {self.expression!r}")
            number = exponent[0]
            if abs(number - round(number)) > 1e-12:
                raise ExportError(f"Дробная степень не поддерживается: {self.expression!r}")
            return _poly_pow(base, int(round(number)))
        return base

    def parse_atom(self) -> Poly:
        kind, text = self.take()
        if kind == "num":
            return {0: float(text)}
        if kind == "T":
            return {1: 1.0}
        if kind == "ident":
            return self.resolver(text)
        if kind == "op" and text == "(":
            value = self.parse_sum()
            closing = self.take()
            if closing != ("op", ")"):
                raise ExportError(f"Ожидалась ')': {self.expression!r}")
            return value
        raise ExportError(f"Неожиданный токен {text!r} в {self.expression!r}")


def normalize_expression(expression: str) -> tuple[str, list[str]]:
    """Нормализовать известные опечатки; вернуть (выражение, список правок)."""
    text = expression.strip()
    applied: list[str] = []
    for pattern, replacement, note in _NORMALIZATIONS:
        if pattern.search(text):
            text = pattern.sub(replacement, text)
            applied.append(note)
    # пробелы внутри выражения допустимы, но для канонического вида уберём их
    text = re.sub(r"\s+", "", text)
    return text, applied


def _polynomial_to_json(poly: Poly) -> list[list[Any]]:
    return [[int(power), float(coeff)] for power, coeff in sorted(poly.items())]


def evaluate_polynomial(poly: Iterable[Iterable[Any]], temperature_k: float) -> float:
    """Оценить полином [[power, coeff], ...] при T (K)."""
    temperature_k = float(temperature_k)
    if not math.isfinite(temperature_k) or temperature_k <= 0.0:
        raise ValueError("Температура должна быть положительным конечным числом")
    total = 0.0
    for power, coeff in poly:
        total += float(coeff) * temperature_k ** int(power)
    return total


# --------------------------------------------------------------------------
# 3. Разбор файла
# --------------------------------------------------------------------------
def _parse_fun(record: str, kind: str) -> dict[str, Any]:
    body = _clean_record(record)
    left, sep, right = body.partition(";")
    if not sep:
        raise ExportError(f"У {kind}-записи нет ';': {record[:160]!r}")
    parts = left.split(None, 3)
    if len(parts) != 4:
        raise ExportError(f"Не разобрать {kind}-запись: {left[:160]!r}")
    kw, name, tlow, expression = parts
    if kw != kind:
        raise ExportError(f"Ожидался {kind}, получено {kw}: {left[:100]!r}")
    thigh_tokens = right.split()
    thigh = float(thigh_tokens[0]) if thigh_tokens else 6000.0
    return {
        "kind": kind,
        "name": name,
        "tlow": float(tlow),
        "thigh": thigh,
        "raw_expression": expression.strip(),
    }


def _parse_par(record: str) -> dict[str, Any]:
    body = _clean_record(record)
    # Первая ';' у PAR/XPR стоит ВНУТРИ ключа: (PHASE,CONST;degree).
    # Отделяем её от ';' перед Thigh регулярным выражением по всей записи.
    match = re.match(
        r"^(PAR|XPR)\s+([A-Za-z0-9_]+)\(([^)]*)\)\s+(\S+)\s+(.*?)\s*;\s*(\S+)(?:\s+.*)?$",
        body,
    )
    if not match:
        raise ExportError(f"Не разобрать PAR/XPR: {body[:200]!r}")
    kind, cdb_property, key, tlow, expression, thigh_text = match.groups()
    key_part, has_degree, degree_text = key.rpartition(";")
    if not has_degree:
        key_part, degree_text = key, "0"
    phase_part, _, rest = key_part.partition(",")
    if not rest:
        raise ExportError(f"Нет конституентов в ключе PAR: {key!r}")
    constituents: list[list[str]] = []
    for sublattice in rest.split(":"):
        sublattice = sublattice.strip()
        if not sublattice:
            raise ExportError(f"Пустая подрешётка в ключе: {key!r}")
        if "|" in sublattice:
            items = sublattice.split("|")
        else:
            items = sublattice.split(",")
        cleaned = [item.strip().upper() for item in items if item.strip()]
        if not cleaned:
            raise ExportError(f"Пустой список конституентов: {key!r}")
        constituents.append(cleaned)
    degree = int(float(degree_text))
    thigh = float(thigh_text)
    return {
        "kind": kind,
        "property": cdb_property,
        "phase": phase_part.strip().upper(),
        "constituents": constituents,
        "degree": degree,
        "tlow": float(tlow),
        "thigh": thigh,
        "raw_expression": expression.strip(),
    }


def parse_cdb_file(path: str | Path) -> dict[str, Any]:
    """Разобрать один расшифрованный CDB в словарь данных (без имён файлов)."""
    path = Path(path)
    data = path.read_bytes()
    text = data.decode("latin-1")
    comments, records = logical_records(text)
    functions: list[dict[str, Any]] = []
    parameters: list[dict[str, Any]] = []
    normalizations: list[dict[str, Any]] = []
    counts: dict[str, int] = {}
    for record in records:
        keyword = record.split(None, 1)[0]
        counts[keyword] = counts.get(keyword, 0) + 1
        if keyword in ("FUN", "XFN"):
            item = _parse_fun(record, keyword)
            normalized, applied = normalize_expression(item["raw_expression"])
            item["expression"] = normalized
            if applied:
                normalizations.append({
                    "where": f"{keyword} {item['name']}",
                    "raw": item["raw_expression"], "normalized": normalized,
                    "fixes": applied,
                })
            functions.append(item)
        elif keyword in ("PAR", "XPR"):
            item = _parse_par(record)
            normalized, applied = normalize_expression(item["raw_expression"])
            item["expression"] = normalized
            if applied:
                normalizations.append({
                    "where": f"{keyword} {item['property']}({item['phase']},"
                             + ",".join("/".join(part) for part in item["constituents"])
                             + f";{item['degree']})",
                    "raw": item["raw_expression"], "normalized": normalized,
                    "fixes": applied,
                })
            parameters.append(item)
        elif keyword in ("PHASE", "CONST", "END"):
            continue  # декларации фаз/составов не нужны: структура видна из ключей PAR
        else:
            raise ExportError(f"Неизвестная запись: {record[:100]!r}")

    # Проверка дублей имён функций
    by_name: dict[str, dict[str, Any]] = {}
    duplicates: list[str] = []
    for function in functions:
        name = function["name"]
        if name in by_name:
            if by_name[name]["expression"] != function["expression"]:
                raise ExportError(
                    f"Две разные функции с одним именем {name}: "
                    f"{by_name[name]['expression']!r} и {function['expression']!r}"
                )
            duplicates.append(name)
            continue
        by_name[name] = function

    memo: dict[str, Poly] = {}
    resolving: set[str] = set()

    def resolve_name(name: str) -> Poly:
        if name in memo:
            return memo[name]
        if name not in by_name:
            raise ExportError(f"Ссылка на неопределённую функцию {name!r} в {path.name}")
        if name in resolving:
            raise ExportError(f"Циклическая ссылка функций: {name}")
        resolving.add(name)
        try:
            parser = _ExpressionParser(by_name[name]["expression"], resolve_name)
            poly = parser.parse()
        except ExportError as error:
            raise ExportError(f"{path.name}: функция {name}: {error}") from error
        finally:
            resolving.discard(name)
        memo[name] = poly
        return poly

    for function in functions:
        poly = resolve_name(function["name"])
        function["polynomial"] = _polynomial_to_json(poly)
    for parameter in parameters:
        try:
            poly = _ExpressionParser(parameter["expression"], resolve_name).parse()
        except ExportError as error:
            raise ExportError(
                f"{path.name}: параметр {parameter['property']}({parameter['phase']}): {error}"
            ) from error
        parameter["polynomial"] = _polynomial_to_json(poly)

    # дубли функций (одинаковое выражение) оставляем один раз
    unique_functions: list[dict[str, Any]] = []
    seen: set[str] = set()
    for function in functions:
        if function["name"] in seen:
            continue
        seen.add(function["name"])
        unique_functions.append(function)

    return {
        "comments": comments,
        "functions": unique_functions,
        "parameters": parameters,
        "normalizations": normalizations,
        "counts": counts,
        "duplicates_merged": sorted(set(duplicates)),
        "source_sha256": hashlib.sha256(data).hexdigest(),
        "source_bytes": len(data),
    }


# --------------------------------------------------------------------------
# 4. Экспорт всех баз
# --------------------------------------------------------------------------
def export_all(source_dir: str | Path = DEFAULT_SRC, out_dir: str | Path = DEFAULT_OUT) -> dict[str, Any]:
    source_dir = Path(source_dir)
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    manifest: dict[str, Any] = {
        "schema": "thermogar-jmatpro-property-manifest-1",
        "exporter": "tools/jmatpro_property_export.py",
        "exporter_version": EXPORTER_VERSION,
        "attribution": ATTRIBUTION,
        "source_directory": str(source_dir),
        "properties": [],
    }
    for stem, cdb_property, units, title in PROPERTY_FILES:
        source_path = source_dir / f"{stem}.CDB"
        if not source_path.is_file():
            raise ExportError(f"Нет исходного CDB: {source_path}")
        parsed = parse_cdb_file(source_path)
        payload = {
            "schema": SCHEMA,
            "name": stem,
            "cdb_property": cdb_property,
            "title_ru": title,
            "units": units,
            "attribution": ATTRIBUTION,
            "source": {
                "file": f"dbs/property/{stem}.CDB",
                "decrypted_copy": str(source_path),
                "sha256": parsed["source_sha256"],
                "bytes": parsed["source_bytes"],
            },
            "header": parsed["comments"],
            "functions": parsed["functions"],
            "parameters": parsed["parameters"],
            "counts": parsed["counts"],
            "duplicates_merged": parsed["duplicates_merged"],
            "normalizations": parsed["normalizations"],
        }
        out_path = out_dir / f"{stem}.json"
        out_path.write_text(
            json.dumps(payload, ensure_ascii=False, indent=1, sort_keys=False) + "\n",
            encoding="utf-8",
            newline="\n",
        )
        manifest["properties"].append({
            "name": stem,
            "cdb_property": cdb_property,
            "units": units,
            "json": out_path.name,
            "json_sha256": hashlib.sha256(out_path.read_bytes()).hexdigest(),
            "source_sha256": parsed["source_sha256"],
            "counts": parsed["counts"],
            "functions": len(parsed["functions"]),
            "parameters": len(parsed["parameters"]),
            "normalizations": len(parsed["normalizations"]),
        })
        print(
            f"{stem:22s} functions={len(parsed['functions']):4d} "
            f"parameters={len(parsed['parameters']):5d} "
            f"normalized={len(parsed['normalizations'])} "
            f"-> {out_path.name} ({out_path.stat().st_size} bytes)"
        )
    manifest_path = out_dir / "_manifest.json"
    manifest_path.write_text(
        json.dumps(manifest, ensure_ascii=False, indent=1) + "\n", encoding="utf-8", newline="\n"
    )
    print(f"manifest -> {manifest_path}")
    return manifest


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--src", type=Path, default=DEFAULT_SRC)
    parser.add_argument("--out", type=Path, default=DEFAULT_OUT)
    args = parser.parse_args(argv)
    export_all(args.src, args.out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

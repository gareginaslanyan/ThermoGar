"""Проблемные фазы базы: структурный детектор (BL-6, 24-А, шаг 3).

Две вещи видны из самой базы, без списка имён:

* **пары «порядок/беспорядок».** ``model_hints`` упорядоченной фазы называют
  разупорядоченного партнёра. Для части наборов компонентов такая пара не
  строится (``thermogar_database_repair.broken_order_disorder_phases``), и это
  ломает расчёт целиком, а не одну фазу — поэтому пару надо знать заранее;
* **реципрокные параметры.** ``PARAMETER L(ФАЗА,A,B:C,D;n)`` — смешиваются обе
  подрешётки. Именно так выглядел дефект ``C15_LAVES`` стали (патч
  ``TG-FE-2062-C15-001``): в поставляемом файле параметр выключен, в
  непатченном двойнике он есть.

Детектор ничего не правит и базы не меняет: он называет то, что видит, а
решение (исключить, запатчить, оставить) остаётся в паспорте базы.
"""

from __future__ import annotations

import re
from pathlib import Path
from typing import Any, Iterable

import thermogar_database_guard as guard
from thermogar_database_catalog import DatabasePassport
from thermogar_database_repair import broken_order_disorder_phases

# Реципрокный параметр: смешиваются обе первые подрешётки.
_PARAMETER_ARGUMENTS = re.compile(r"(?is)^\s*PARAMETER\s+[A-Z]+\s*\(([^)]*)\)")


def order_disorder_pairs(database: Any) -> list[tuple[str, str]]:
    """Пары «упорядоченная — разупорядоченная» по ``model_hints`` базы."""

    pairs: list[tuple[str, str]] = []
    for name, phase in database.phases.items():
        hints = getattr(phase, "model_hints", {}) or {}
        if hints.get("ordered_phase") != name:
            continue
        disordered = hints.get("disordered_phase")
        if not disordered:
            continue
        pairs.append((str(name).upper(), str(disordered).upper()))
    return sorted(pairs)


def broken_pairs(database: Any, components: Iterable[str]) -> dict[str, Any]:
    """Пары, которые не построятся на этом наборе компонентов.

    Тонкая обёртка над структурной проверкой pycalphad-условия: доли
    миллисекунды на фазу, ничего не строит.
    """

    return broken_order_disorder_phases(database, components)


def reciprocal_parameters(text: str) -> dict[str, int]:
    """Сколько реципрокных параметров у каждой фазы в тексте TDB."""

    counts: dict[str, int] = {}
    for command in guard.iter_active_commands(text):
        parsed = guard.parameter_phase(command.text)
        if parsed is None:
            continue
        match = _PARAMETER_ARGUMENTS.match(command.text)
        if match is None:
            continue
        groups = match.group(1).split(":")
        if len(groups) < 2:
            continue
        sublattices = [group.split(",") for group in groups]
        if all(len(set(species)) >= 2 for species in sublattices[:2]):
            phase = parsed[1]
            counts[phase] = counts.get(phase, 0) + 1
    return counts


def database_issues(
    passport: DatabasePassport,
    project_root: str | Path,
) -> dict[str, Any]:
    """Структурные наблюдения по базе и сверка с её паспортом."""

    from pycalphad import Database

    path = Path(project_root) / passport.relative_path
    text = path.read_text(encoding="utf-8-sig", errors="replace")
    database = Database.from_file(path)
    pairs = order_disorder_pairs(database)
    reciprocal = reciprocal_parameters(text)
    excluded = sorted(str(name).upper() for name in passport.excluded_phases)
    patched = [str(item.get("patch_id", "")) for item in passport.patches]
    return {
        "id": passport.id,
        "pairs": pairs,
        "reciprocal_phases": sorted(reciprocal),
        "reciprocal_count": len(reciprocal),
        "excluded_phases": excluded,
        "excluded_present_in_base": [name for name in excluded if name in reciprocal or any(
            name == ordered or name == disordered for ordered, disordered in pairs
        )],
        "patches": [patch for patch in patched if patch],
    }

"""Автонабор фаз для базы без рукописного переопределения (BL-6, 24-А, шаг 2).

Рукописные быстрые наборы (``configs/phase_presets.json``) — инженерный выбор,
а не вывод из базы: они выбрасывают оксиды, сульфиды, бориды, интерметаллиды с
Hf, Y и La и элементарные фазы ради скорости. Замер 24-А (``results/wave24_a/
preset_zamer.txt``): структурного правила, которое воспроизвело бы этот выбор
из одной базы, нет ни по элементам — у растворных фаз объявлены все элементы
базы, — ни по классам: наборы оставляют ``MNS_Q`` и ``TIS``, но выбрасывают
``CU2S`` и ``ANILITE``.

Поэтому набор остаётся переопределением, а база без него получает автонабор:
**все свои фазы**, кроме исключённых паспортом. Правило намеренно не выбирает
«важные» фазы: новая база должна считать корректно сразу, а быстро — после
того, как для неё зададут набор. Числа на трёх отгружаемых базах не меняются:
у них переопределение есть, и оно по-прежнему главнее.
"""

from __future__ import annotations

from typing import Iterable, Mapping

from thermogar_database_catalog import DatabasePassport


def auto_preset(
    passport: DatabasePassport | None,
    phases: Iterable[str],
) -> list[str]:
    """Все фазы базы, кроме исключённых паспортом; порядок исходный.

    ``passport`` может быть ``None`` — тогда исключений нет (база, объявленная
    паспортом, всегда их приносит с собой).
    """

    excluded = (
        {str(name).upper() for name in passport.excluded_phases}
        if passport is not None
        else set()
    )
    return [
        phase
        for phase in dict.fromkeys(phases)
        if str(phase).upper() not in excluded
    ]


def preset_source(database_key: str, presets: Mapping[str, object]) -> str:
    """Откуда взят набор: ``override`` (рукописный) или ``auto`` (из базы)."""

    return "override" if database_key in presets else "auto"

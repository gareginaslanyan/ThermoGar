# -*- coding: utf-8 -*-
"""Выбор рабочего набора фаз для равновесий на ``databases/jmatpro/Fe.tdb``.

pycalphad 0.11.2 (``pycalphad.core.lower_convex_hull`` /
``pycalphad.core.hyperplane``) возвращает ``GM=NaN`` и пустой список фаз,
когда в рабочий набор равновесия на JMatPro Fe-базе входит фаза ``FE4N``
(нитридная линейная фаза) при ``pdens >= 100``.  На ``pdens = 60`` тот же
набор из 27 фаз считается корректно; без ``FE4N`` 19 канонических фаз
считаются на любом ``pdens``.

Сама модель ``FE4N`` дефекта не содержит: конвертер ``tools/hser_to_tdb.py``
воспроизводит исходный HSER-набор фазы побайтово верно (24 записи: 12
конечных членов + 12 взаимодействий, из них одно — нулевое ``CR,MN:N;0``,
которое корректно не пишется), стехиометрия ``4 1`` и конституенты
``(CR,FE,MN,NI):(C,N,VA)`` совпадают с исходником, а ``calculate()`` на
``FE4N`` при ``pdens=500`` даёт только конечные значения GM.  Причина —
численная особенность итерации симплексов в ``hyperplane`` на почти
вырожденной геометрии точек ``FE4N``, то есть ограничение минимизатора
pycalphad, а не дефект базы или конвертера.

Поэтому обход делается **в коде** явным исключением ``FE4N`` из рабочего
набора равновесия (с пометкой), а не молчаливым удалением фазы из TDB:
фаза остаётся в ``databases/jmatpro/Fe.tdb`` и по-прежнему загружается и
проверяется.  Подробности — ``tasks/WAVE28_ZH_REPORT.md``.
"""

from __future__ import annotations

from typing import Sequence

# Фазы JMatPro Fe-базы, которые исключаются из рабочего набора равновесия
# pycalphad по причине ниже.  Имена пишутся в верхнем регистре (как в TDB).
JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES = frozenset({"FE4N"})

# Пометка для каждой исключённой фазы: обязательное обоснование, которое
# вызывающий код может показать пользователю или зафиксировать в тесте.
JMATPRO_FE_PYCALPHAD_EXCLUDED_REASONS: dict[str, str] = {
    "FE4N": (
        "pycalphad 0.11.2 hyperplane/lower_convex_hull возвращает GM=NaN и "
        "пустой список фаз при pdens>=100, когда нитридная линейная фаза FE4N "
        "входит в рабочий набор (волна 28-Ж). Фаза остаётся в TDB; она лишь "
        "исключается из рабочего набора равновесия, а не удаляется из базы."
    ),
}


def jmatpro_fe_equilibrium_phases(
    database,
    components: Sequence[str],
    candidate_phases: Sequence[str] | None = None,
) -> tuple[list[str], list[str]]:
    """Рабочий набор фаз для равновесия на ``databases/jmatpro/Fe.tdb``.

    Возвращает ``(kept, excluded)``:
      * ``kept`` — фазы для передачи в ``pycalphad.equilibrium``;
      * ``excluded`` — фазы, исключённые явно (сейчас только ``FE4N``), с
        обоснованием в ``JMATPRO_FE_PYCALPHAD_EXCLUDED_REASONS``.

    Если ``candidate_phases`` не задан, набор строится ``filter_phases`` по
    составу ``components`` (полный активный набор).  Если задан явный список,
    из него так же убирается ``FE4N`` — защита для тех адаптеров, которые
    передают собственный набор фаз.  Исключение никогда не меняет байты TDB.
    """
    from pycalphad.core.utils import filter_phases, unpack_species  # lazy

    if candidate_phases is None:
        active: list[str] = list(
            filter_phases(database, unpack_species(database, list(components)))
        )
    else:
        active = [str(name) for name in candidate_phases]

    excluded = [name for name in active
                if name.upper() in JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES]
    kept = [name for name in active
            if name.upper() not in JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES]
    return kept, excluded


__all__ = [
    "JMATPRO_FE_PYCALPHAD_EXCLUDED_PHASES",
    "JMATPRO_FE_PYCALPHAD_EXCLUDED_REASONS",
    "jmatpro_fe_equilibrium_phases",
]

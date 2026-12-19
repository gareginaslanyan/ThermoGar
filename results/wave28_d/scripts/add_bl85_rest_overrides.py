#!/usr/bin/env python3
"""BL-85, волна 28-Д: остальные эндмемберы LAVES_PHASE -> M_V JMatPro 7.

Дописывает в файл поправок девять записей вида `density_parameter`:

  CR:MO, CR:NB, CR:TI, CR:W, FE:NB, FE:TI, FE:W — записи физической базы;
  NI:MO, SI:MO — конечные члены, дописанные в 25-В по формуле базы.

Для каждого эндмембера берётся ровно одна запись `PHASE LAVES` из
`configs/jmatpro_properties/Molar_Volume.json` с тем же порядком подрешёток
(2:1), `degree: 0`. Числитель выражения — масса одного моля формулы A2B
(2*M(A)+M(B)) в кг/моль, знаменатель — полином JMatPro для M_V(A:B;0).

Скрипт идемпотентен: уже добавленные записи не дублируются. Форматирование
существующих записей не меняется: правится только текст нужного поля.
Байты physical_data_v103.pdb не трогаются.
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from thermogar_physical import (  # noqa: E402
    PhysicalDensityDatabase,
    _ATOMIC_MASSES,
)

OVERRIDES = ROOT / "databases/physical/overrides/physical_data_v103.overrides.json"
PDB = ROOT / "databases/physical/original/physical_data_v103.pdb"
MOLAR_VOLUME = ROOT / "configs/jmatpro_properties/Molar_Volume.json"
BEFORE_SNAPSHOT = ROOT / "results/wave28_d/overrides_before_wave28d.json"

CDB_SHA = "50530571441fb37f5d07c280fe36be030eeb3b529bae07e951fe1d55c688fcdc"
JSON_SHA = "d1e89d4b10807c8c2901127d3c37c6399ff080c799ad9068f07a49b6df22fd4b"

DATE = "2026-12-19"
WAVE = "28-Д (BL-85)"

# Порядок — как в файле поправок: сначала семь записей базы (по строкам .pdb),
# затем две достройки 25-В.
ENDMEMBERS = [
    {
        "a": "CR", "b": "MO", "id": "laves-crmo-jmatpro-molar-volume",
        "base_line": 356, "in_base": True,
        "base_expr": "0.66*D0BCC_CR+0.34*D0BCC_MO+DTFEBCC",
    },
    {
        "a": "CR", "b": "NB", "id": "laves-crnb-jmatpro-molar-volume",
        "base_line": 357, "in_base": True,
        "base_expr": "0.66*D0BCC_CR+0.34*D0BCC_NB+DTFEBCC",
    },
    {
        "a": "CR", "b": "TI", "id": "laves-crti-jmatpro-molar-volume",
        "base_line": 358, "in_base": True,
        "base_expr": "0.66*D0BCC_CR+0.34*D0HCP_TI+DTFEBCC",
    },
    {
        "a": "CR", "b": "W", "id": "laves-crw-jmatpro-molar-volume",
        "base_line": 359, "in_base": True,
        "base_expr": "0.66*D0BCC_CR+0.34*D0BCC_W+DTFEBCC",
    },
    {
        "a": "FE", "b": "NB", "id": "laves-fenb-jmatpro-molar-volume",
        "base_line": 361, "in_base": True,
        "base_expr": "0.66*D0BCC_FE+0.34*D0BCC_NB+DTFEBCC",
    },
    {
        "a": "FE", "b": "TI", "id": "laves-feti-jmatpro-molar-volume",
        "base_line": 362, "in_base": True,
        "base_expr": "0.66*D0BCC_FE+0.34*D0HCP_TI+DTFEBCC",
    },
    {
        "a": "FE", "b": "W", "id": "laves-few-jmatpro-molar-volume",
        "base_line": 363, "in_base": True,
        "base_expr": "0.66*D0BCC_FE+0.34*D0BCC_W+DTFEBCC",
    },
    {
        "a": "NI", "b": "MO", "id": "laves-nimo-jmatpro-molar-volume",
        "base_line": None, "in_base": False,
        "base_expr": "0.66*D0FCC_NI+0.34*D0BCC_MO+DTFEBCC",
        "old_id": "laves-nimo-endmember",
    },
    {
        "a": "SI", "b": "MO", "id": "laves-simo-jmatpro-molar-volume",
        "base_line": None, "in_base": False,
        "base_expr": "0.66*D0DIAM_SI+0.34*D0BCC_MO+DTFEBCC",
        "old_id": "laves-simo-endmember",
    },
]
NEW_IDS = [item["id"] for item in ENDMEMBERS]
TEMPERATURES_K = [298.15, 673.15, 873.15]
TEST_TEMPERATURES_K = [298.15, 473.15, 673.15, 873.15]


def _num(value: float) -> str:
    return f"{float(value):.12g}"


def _poly_expression(mass_kg: float, polynomial: list[list[float]]) -> str:
    terms = []
    for degree, coefficient in sorted(
        ((int(k), float(c)) for k, c in polynomial), key=lambda pair: pair[0]
    ):
        if degree == 0:
            body = _num(abs(coefficient))
        elif degree == 1:
            body = f"{_num(abs(coefficient))}*T"
        else:
            body = f"{_num(abs(coefficient))}*T**{degree}"
        sign = "-" if coefficient < 0 else "+"
        terms.append((sign, body))
    denominator = terms[0][1]
    for sign, body in terms[1:]:
        denominator += sign + body
    return f"{_num(mass_kg)}/({denominator})"


def _vm(coefficients: dict[int, float], temperature_k: float) -> float:
    return sum(c * temperature_k ** k for k, c in coefficients.items())


def _rho(mass_kg: float, coefficients: dict[int, float], temperature_k: float) -> float:
    return mass_kg / _vm(coefficients, temperature_k)


def _ru(value: float, digits: int = 1) -> str:
    return f"{value:.{digits}f}".replace(".", ",")


def _find_entry_bounds(text: str, entry_id: str) -> tuple[int, int]:
    marker = '"id": ' + json.dumps(entry_id, ensure_ascii=False)
    start = text.find(marker)
    assert start >= 0, entry_id
    assert text.find(marker, start + 1) < 0, f"id не уникален: {entry_id}"
    # Запись — элемент массива "overrides": её начало — ближайшая "    {" до id.
    entry_start = text.rfind("\n    {", 0, start)
    assert entry_start >= 0, entry_id
    entry_end = text.find("\n    }", start)
    assert entry_end > start, entry_id
    return entry_start, entry_end + len("\n    }")


def _replace_field(text: str, entry_id: str | None, field: str, new_value) -> str:
    """Заменить значение поля, сохранив форматирование остального файла."""

    if entry_id is None:
        entry_start, entry_end = 0, len(text)
    else:
        entry_start, entry_end = _find_entry_bounds(text, entry_id)
    key = json.dumps(field, ensure_ascii=False) + ":"
    key_at = text.find(key, entry_start, entry_end)
    assert key_at >= 0, (entry_id, field)
    value_start = key_at + len(key)
    while text[value_start] in " \t":
        value_start += 1
    old_value, value_end = json.JSONDecoder().raw_decode(text, value_start)
    old_raw = text[value_start:value_end]
    if "\n" in old_raw:
        new_raw = json.dumps(new_value, ensure_ascii=False, indent=2)
        new_raw = new_raw.replace("\n", "\n      ")
    else:
        new_raw = json.dumps(new_value, ensure_ascii=False)
    if old_raw == new_raw:
        return text
    return text[:value_start] + new_raw + text[value_end:]


def main() -> int:
    text = OVERRIDES.read_text(encoding="utf-8")
    document = json.loads(text)
    table = json.loads(MOLAR_VOLUME.read_text(encoding="utf-8"))
    functions = {item["name"]: item for item in table["functions"]}
    before = PhysicalDensityDatabase(PDB, overrides=BEFORE_SNAPSHOT)
    existing_ids = [item.get("id") for item in document["overrides"]]
    new_entries: list[dict] = []
    messages: dict[str, str] = {}

    for item in ENDMEMBERS:
        a, b = item["a"], item["b"]
        matches = [
            parameter for parameter in table["parameters"]
            if parameter.get("phase") == "LAVES"
            and [[str(x).upper() for x in group] for group in parameter["constituents"]]
            == [[a], [b]]
            and int(parameter["degree"]) == 0
        ]
        assert len(matches) == 1, (a, b, len(matches))
        parameter = matches[0]
        raw = parameter["raw_expression"]
        assert raw == f"+2*MVLAV{a}+MVLAV{b}", raw
        coefficients = {int(k): float(c) for k, c in parameter["polynomial"]}
        # Полином = 2*MVLAV<A> + MVLAV<B> (проверка по функциям table).
        rebuilt: dict[int, float] = {}
        for k, c in functions[f"MVLAV{a}"]["polynomial"]:
            rebuilt[int(k)] = rebuilt.get(int(k), 0.0) + 2.0 * float(c)
        for k, c in functions[f"MVLAV{b}"]["polynomial"]:
            rebuilt[int(k)] = rebuilt.get(int(k), 0.0) + float(c)
        for degree in set(rebuilt) | set(coefficients):
            expected = rebuilt.get(degree, 0.0)
            actual = coefficients.get(degree, 0.0)
            assert abs(actual - expected) <= 1e-12 * max(abs(actual), abs(expected), 1e-30), (
                a, b, degree, actual, expected
            )
        mass_g = 2.0 * _ATOMIC_MASSES[a] + _ATOMIC_MASSES[b]
        mass_kg = mass_g * 1e-3
        expression = _poly_expression(mass_kg, parameter["polynomial"])
        rho_at = {tk: _rho(mass_kg, coefficients, tk) for tk in TEST_TEMPERATURES_K}

        old_params = [
            p for p in before.parameters_by_phase["LAVES_PHASE"]
            if p.constituent_array == ((a,), (b,))
        ]
        assert len(old_params) == 1, (a, b, len(old_params))
        old_param = old_params[0]
        assert old_param.expression == item["base_expr"], (a, b, old_param.expression)
        old_at = {tk: before.parameter_value(old_param, tk) for tk in TEST_TEMPERATURES_K}
        delta25 = rho_at[298.15] - old_at[298.15]
        pct25 = 100.0 * (rho_at[298.15] / old_at[298.15] - 1.0)
        pct400 = 100.0 * (rho_at[673.15] / old_at[673.15] - 1.0)
        pct600 = 100.0 * (rho_at[873.15] / old_at[873.15] - 1.0)
        formula = f"{a}2{b}"
        old_kind = "запись базы" if item["in_base"] else "прежняя оценка 25-В по формуле базы"
        old_kind_gen = "записи базы" if item["in_base"] else "прежней оценки 25-В"
        old_formula_kind = (
            "физической базы" if item["in_base"] else "прежней оценки 25-В"
        )
        if item["in_base"]:
            original_note = (
                f"Строка {item['base_line']} physical_data_v103.pdb: PARAMETER "
                f"DP(LAVES_PHASE,{a}:{b}) 2.98150E+02 {item['base_expr']}; 6.00000E+03 N. "
                f"При 298,15 K {old_at[298.15]:.4f}, при 673,15 K {old_at[673.15]:.4f}, "
                f"при 873,15 K {old_at[873.15]:.4f} кг/м³."
            )
            quantity = (
                f"Плотность конечного члена {a}:{b} модели LAVES_PHASE (LAVES 2:1, "
                f"формульная единица {formula}). В базе запись есть: {item['base_expr']} "
                f"= {old_at[298.15]:.2f} кг/м³ при 25 °C — линейная комбинация плотностей "
                f"элементов (0,66 и 0,34 — атомные доли {formula}), а не молярный объём "
                f"соединения. Запись проекта заменяет её плотностью по молярному объёму "
                f"JMatPro 7; расхождение при 25 °C {pct25:+.2f} %."
            )
            structure_extra = (
                " Это та же стехиометрия, что у LAVES_PHASE (PHASE LAVES_PHASE % 2 2 1) "
                f"и у DP(LAVES_PHASE,{a}:{b}) физической базы."
            )
            why_not_base = (
                f"DP(LAVES_PHASE,{a}:{b})={item['base_expr']} — арифметическая смесь "
                f"плотностей элементов (0,66 и 0,34 — атомные доли {formula}), а не "
                f"объёмная модель соединения. JMatPro даёт молярный объём именно этого "
                f"эндмембера LAVES {a}:{b} с теми же подрешётками 2:1."
            )
            affects_first = (
                f"DP(LAVES_PHASE,{a}:{b}) — существующая запись базы; дописанный член той "
                f"же специфичности идёт позже и побеждает при выборе "
                f"(density_from_site_fractions, «later duplicates win»)"
            )
            uncertainty_extra = ""
        else:
            old_id = item["old_id"]
            original_note = (
                f"Записи в .pdb нет. Конечный член {a}:{b} дописан в волне 25-В записью "
                f"{old_id} по формуле самой базы: {item['base_expr']}. При 298,15 K "
                f"{old_at[298.15]:.4f}, при 673,15 K {old_at[673.15]:.4f}, при 873,15 K "
                f"{old_at[873.15]:.4f} кг/м³. В волне 28-Д (BL-85) он заменён этой записью."
            )
            quantity = (
                f"Плотность конечного члена {a}:{b} модели LAVES_PHASE (LAVES 2:1, "
                f"формульная единица {formula}). В базе записи нет; в 25-В член был "
                f"дописан оценкой по формуле базы {item['base_expr']} = "
                f"{old_at[298.15]:.2f} кг/м³ при 25 °C. Запись проекта заменяет эту "
                f"оценку плотностью по молярному объёму JMatPro 7; расхождение при "
                f"25 °C {pct25:+.2f} %."
            )
            structure_extra = (
                " Член является гипотетическим эндмембером LAVES (реальное соединение "
                "той же стехиометрии имеет другую структуру), но JMatPro задаёт "
                f"M_V именно для LAVES {a}:{b} с подрешётками 2:1."
            )
            why_not_base = (
                f"Формула {item['base_expr']} — оценка 25-В по формуле самой базы "
                f"(арифметическая смесь плотностей элементов, 0,66 и 0,34 — атомные доли "
                f"{formula}), а не молярный объём соединения. В физической базе записи "
                f"DP(LAVES_PHASE,{a}:{b}) нет; JMatPro даёт молярный объём этого "
                f"эндмембера LAVES {a}:{b}."
            )
            affects_first = (
                f"DP(LAVES_PHASE,{a}:{b}) — конечный член, дописанный в 25-В по формуле "
                f"базы; новая запись той же специфичности идёт позже и побеждает при "
                f"выборе (density_from_site_fractions, «later duplicates win»)"
            )
            uncertainty_extra = (
                " Соединение в структуре Лавеса не существует как устойчивая фаза "
                "(реальное Ni2Mo — Pt2Mo, «Si2Mo» — MoSi2), поэтому речь идёт об оценке "
                "гипотетического конечного члена модели."
                if a in {"NI", "SI"} else ""
            )

        a_label = f"D0({a[0]}{a[1:].lower()})"
        b_label = f"D0({b[0]}{b[1:].lower()})"
        message = (
            f"Плотность конечного члена {a}:{b} фазы Лавеса посчитана по молярному "
            f"объёму JMatPro 7 Molar_Volume.CDB для того же эндмембера LAVES {a}:{b} "
            f"(Sente Software Ltd.; запись {raw}), а не по линейной формуле "
            f"{old_formula_kind} "
            f"0,66·{a_label}+0,34·{b_label}+DTFEBCC. Это ОЦЕНКА модели JMatPro 7, "
            f"не измерение: {_ru(rho_at[298.15], 1)} кг/м³ при 25 °C, "
            f"{_ru(rho_at[673.15], 1)} при 400 °C, {_ru(rho_at[873.15], 1)} при 600 °C "
            f"против {_ru(old_at[298.15], 1)} / {_ru(old_at[673.15], 1)} / "
            f"{_ru(old_at[873.15], 1)} кг/м³ у {old_kind_gen}. "
            f"Δ при 25 °C: {'+' if delta25 >= 0 else '-'}{_ru(abs(delta25), 1)} кг/м³ "
            f"({'%+.2f' % pct25} %); при 400 °C {'%+.2f' % pct400} %, при 600 °C "
            f"{'%+.2f' % pct600} %. "
            f"ρ(T) = {expression} кг/м³. Коэффициенты — "
            f"configs/jmatpro_properties/Molar_Volume.json; разбор — "
            f"tasks/WAVE28_D_OTCHET_RUKOVODITELU.md, docs/DATABASES.md §8.9.2. "
            f"Чтобы считать строго по данным базы, снимите галочку «Применять поправки "
            f"проекта ThermoGar к физической базе»."
        )
        messages[item["id"]] = message

        evidence = [
            f"results/wave28_d/endmembers_before_after.txt: {item['base_expr']} = "
            f"{old_at[298.15]:.2f} / {old_at[673.15]:.2f} / {old_at[873.15]:.2f} кг/м³ при "
            f"25 / 400 / 600 °C; JMatPro M_V = {rho_at[298.15]:.2f} / "
            f"{rho_at[673.15]:.2f} / {rho_at[873.15]:.2f}; Δ {delta25:+.2f} кг/м³ "
            f"({pct25:+.2f} %) при 25 °C.",
            f"configs/jmatpro_properties/Molar_Volume.json: parameters → phase LAVES, "
            f"constituents [[{a}],[{b}]], degree 0, raw_expression {raw}, polynomial "
            f"{parameter['polynomial']}; PHASE LAVES U 2 2 1 в property_cdb_full.json.",
            f"results/wave28_d/bl85_18ni300.txt: плотность 18Ni300 и LAVES_PHASE до/после "
            f"поправок волны 28-Д при 25/200/400/600 °C.",
        ]
        entry = {
            "id": item["id"],
            "status": "filled",
            "status_note": "Заполнено в волне 28-Д (BL-85).",
            "kind": "density_parameter",
            "phase": "LAVES_PHASE",
            "constituents": [[a], [b]],
            "order": 0,
            "name": f"DP(LAVES_PHASE,{a}:{b})",
            "quantity": quantity,
            "affects": [
                affects_first,
                f"Плотность фазы LAVES_PHASE у составов, где равновесие ставит {a} "
                f"в первую подрешётку и {b} во вторую"
                + (" (у 18Ni300 эта пара есть при 25–600 °C)" if a in {"NI", "SI"} else "")
                + "; вслед за ней — плотность сплава",
            ],
            "not_affected": [
                "Остальные конечные члены LAVES_PHASE не меняются этой записью",
                "Параметры HCP_A3, все прочие DP и функции physical_data_v103.pdb — не меняются",
                "Байты physical_data_v103.pdb (sha256 4cf81c99…) не меняются: запись живёт только в файле поправок",
            ],
            "original_expression": item["base_expr"],
            "original_note": original_note,
            "expression": expression,
            "expression_grammar": (
                f"Тот же язык, что в .pdb: T — температура в кельвинах, + - * / **. "
                f"Числитель — масса одного моля {formula}: 2·{_ATOMIC_MASSES[a]:g} + "
                f"{_ATOMIC_MASSES[b]:g} = {mass_g:g} г/моль = {_num(mass_kg)} кг/моль "
                f"(таблица _ATOMIC_MASSES проекта). Знаменатель — молярный объём JMatPro "
                f"M_V(LAVES,{a}:{b};0) в м³/моль на 1 моль формулы LAVES 2:1 "
                f"(2 {a} + 1 {b} = 3 атома). Результат — кг/м³."
            ),
            "expression_constraints": [
                "T, K; границы параметра — общие для DP-параметров проекта: 298,15…6000 K.",
                f"При 298,15 K {rho_at[298.15]:.2f} кг/м³; при 673,15 K {rho_at[673.15]:.2f}; "
                f"при 873,15 K {rho_at[873.15]:.2f} кг/м³.",
                f"Коэффициенты — polynomial записи M_V(LAVES,{a}:{b};0) из "
                f"configs/jmatpro_properties/Molar_Volume.json без изменений: "
                f"{parameter['polynomial']}. В CDB запись задана как {raw}; polynomial "
                f"совпадает с 2*MVLAV{a}+MVLAV{b} (проверено).",
                f"Нормализация — на 1 моль формулы LAVES 2:1 ({formula}): PHASE LAVES U 2 2 1 "
                f"в CDB; у mc_fe LAVES_PHASE % 2 2 1.",
            ],
            "estimate": True,
            "reason": (
                f"Волна 27 (BL-85) заменила по JMatPro эндмембер FE:MO; остальные конечные "
                f"члены LAVES_PHASE оставались на формуле базы. Волна 28-Д (BL-85) "
                f"продолжает то же решение: для эндмембера {a}:{b} в Molar_Volume.CDB "
                f"JMatPro 7 есть ровно одна запись PHASE LAVES U 2 2 1 с constituents "
                f"[[{a}],[{b}]] и degree 0 — {raw}. Полином даёт {rho_at[298.15]:.2f} кг/м³ "
                f"при 25 °C против {old_at[298.15]:.2f} кг/м³ у {old_kind_gen} "
                f"({pct25:+.2f} %). Это ОЦЕНКА модели JMatPro 7, а не измерение; "
                f"независимый литературный ориентир в этой волне не привлекался. "
                f"Формула базы — арифметическая смесь плотностей элементов, а не "
                f"молярный объём соединения, поэтому заменена молярным объёмом JMatPro."
            ),
            "evidence": evidence,
            "source": {
                "источник": {
                    "организация": "Sente Software Ltd., JMatPro 7",
                    "название": "Molar_Volume.CDB — база физических свойств JMatPro 7, "
                                "свойство M_V (молярный объём), $VERSION V5 (January 2007)",
                    "файл": "dbs/property/Molar_Volume.CDB, 445136 байт, sha256 " + CDB_SHA,
                    "в_репозитории": "configs/jmatpro_properties/Molar_Volume.json (schema "
                                     "thermogar-jmatpro-property-1, sha256 " + JSON_SHA + "), "
                                     f"запись parameters: phase LAVES, constituents [[{a}],[{b}]], "
                                     "degree 0; единицы M_V — m^3/mol",
                    "что_взято": (
                        f"M_V(LAVES,{a}:{b};0) = {raw} = {expression.split('/', 1)[1][1:-1]} "
                        f"м³/моль; polynomial {parameter['polynomial']}; из CDB: "
                        f"PHASE LAVES U 2 2 1; FUN MVLAV{a}="
                        f"{functions[f'MVLAV{a}']['raw_expression']}; FUN MVLAV{b}="
                        f"{functions[f'MVLAV{b}']['raw_expression']}"
                    ),
                    "атрибуция": "JMatPro 7, Sente Software Ltd. (commercial physical-property "
                                "databases dbs/property/*.CDB). The right holder allowed use "
                                "of the data in ThermoGar with attribution in the user guide "
                                "(JMatPro Reverse, PERENOS_FUNKCIONALA.md, section 3). "
                                "Коэффициенты скопированы без изменений; нормализаций для "
                                "этой записи нет.",
                    "доступ": "данные JMatPro 7 уже введены в репозиторий волной 27-Б "
                              "(configs/jmatpro_properties/, tasks/WAVE27_B_REPORT.md §1); "
                              "sha256 и счётчики сверены с "
                              "configs/jmatpro_properties/_manifest.json",
                },
                "структура": (
                    f"PHASE LAVES U 2 2 1 — две подрешётки (2:1): эндмембер {a}:{b} = "
                    f"{formula}; это та же стехиометрия, что у LAVES_PHASE "
                    f"(PHASE LAVES_PHASE % 2 2 1)." + structure_extra
                ),
                "пересчёт": (
                    f"M({formula}) = 2·{_ATOMIC_MASSES[a]:g} + {_ATOMIC_MASSES[b]:g} = "
                    f"{mass_g:g} г/моль = {_num(mass_kg)} кг/моль; ρ(T) = M/Vm(T). "
                    f"При 298,15 K: Vm = {_vm(coefficients, 298.15):.10e} м³/моль, "
                    f"ρ = {rho_at[298.15]:.2f} кг/м³. При 673,15 K: Vm = "
                    f"{_vm(coefficients, 673.15):.10e}, ρ = {rho_at[673.15]:.2f}. "
                    f"При 873,15 K: Vm = {_vm(coefficients, 873.15):.10e}, ρ = "
                    f"{rho_at[873.15]:.2f} кг/м³."
                ),
                "неопределённость": (
                    "Это ОЦЕНКА модели JMatPro 7 (свойство M_V), а не прямое измерение. "
                    "Независимый литературный или экспериментальный ориентир для этого "
                    f"эндмембера в этой волне не привлекался; отличие от формулы базы при "
                    f"25 °C: {pct25:+.2f} %. Формула базы — не измерение, а арифметическая "
                    "смесь плотностей элементов, поэтому их расхождение не является "
                    "проверкой точности JMatPro." + uncertainty_extra
                ),
                "почему не формула базы": why_not_base,
            },
            "date": DATE,
            "wave": WAVE,
            "user_message": message,
        }
        new_entries.append(entry)

    # 1) Дописать новые записи в конец массива overrides, не переформатируя чужие.
    missing = [entry for entry in new_entries if entry["id"] not in existing_ids]
    if missing:
        anchor = '\n  ],\n  "disable_how"'
        assert text.count(anchor) == 1, text.count(anchor)
        chunks = []
        for entry in missing:
            block = json.dumps(entry, ensure_ascii=False, indent=2)
            chunks.append("\n".join("    " + line for line in block.splitlines()))
        text = text.replace(anchor, ",\n" + ",\n".join(chunks) + anchor, 1)
        document = json.loads(text)
        existing_ids = [item.get("id") for item in document["overrides"]]
        assert len(existing_ids) == len(set(existing_ids)), existing_ids
        assert all(entry["id"] in existing_ids for entry in new_entries)

    # 2) enabled_note: одна запись о волне 28-Д.
    document = json.loads(text)
    note = document["enabled_note"]
    addition = (
        " В волне 28-Д (BL-85) на молярный объём JMatPro 7 Molar_Volume.CDB переведены "
        "и остальные конечные члены LAVES_PHASE — семь записей базы (CR:MO, CR:NB, "
        "CR:TI, CR:W, FE:NB, FE:TI, FE:W) и две достройки 25-В (NI:MO, SI:MO): "
        "ρ(T) = M(A2B)/Vm(T), оценка модели, не измерение. Байты physical_data_v103.pdb "
        "не менялись."
    )
    if "волне 28-Д (BL-85)" not in note or "остальные конечные члены LAVES_PHASE" not in note:
        text = _replace_field(text, None, "enabled_note", note + addition)
    document = json.loads(text)

    # 3) user_message прежних записей 25-В для NI:MO и SI:MO — тот же текст, что у
    #    новых записей (override_notes дедуплицирует одинаковые строки).
    for item in ENDMEMBERS:
        if item["in_base"]:
            continue
        old_id = item["old_id"]
        old_entry = next(e for e in document["overrides"] if e["id"] == old_id)
        if old_entry.get("user_message") != messages[item["id"]]:
            text = _replace_field(text, old_id, "user_message", messages[item["id"]])
        document = json.loads(text)
        old_entry = next(e for e in document["overrides"] if e["id"] == old_id)
        new_note = (
            "Заполнено в волне 25-В (BL-50) по решению владельца 11.12.2026. "
            "Недостающий конечный член достроен формулой самой физической базы "
            "(оценка, не измерение). В волне 28-Д (BL-85) заменён более поздней "
            f"записью {item['id']} по молярному объёму JMatPro 7 Molar_Volume.CDB."
        )
        if old_entry.get("status_note") != new_note:
            text = _replace_field(text, old_id, "status_note", new_note)
        document = json.loads(text)

    # 4) FE:MO: обновить устаревшие хвосты user_message и not_affected (волна 27).
    femo_id = "laves-femo-jmatpro-molar-volume"
    femo = next(e for e in document["overrides"] if e["id"] == femo_id)
    new_femo_message = femo["user_message"].replace(
        "Остальные конечные члены LAVES_PHASE (NI:MO, SI:MO) по-прежнему оценка по формуле базы.",
        "Волна 28-Д (BL-85) перевела на JMatPro 7 и остальные конечные члены LAVES_PHASE "
        "(CR:MO, CR:NB, CR:TI, CR:W, FE:NB, FE:TI, FE:W, NI:MO, SI:MO); см. "
        "docs/DATABASES.md §8.9.2 и tasks/WAVE28_D_OTCHET_RUKOVODITELU.md.",
    )
    if new_femo_message != femo["user_message"]:
        text = _replace_field(text, femo_id, "user_message", new_femo_message)
    document = json.loads(text)
    femo = next(e for e in document["overrides"] if e["id"] == femo_id)
    new_not_affected = [
        "Остальные конечные члены LAVES_PHASE в волне 28-Д (BL-85) переведены на JMatPro 7 "
        "Molar_Volume.CDB отдельными записями; эта запись их не меняет",
        "Параметры HCP_A3, все прочие DP и функции physical_data_v103.pdb — не меняются",
        "Байты physical_data_v103.pdb (sha256 4cf81c99…) не меняются: запись живёт только "
        "в файле поправок",
    ]
    if femo.get("not_affected") != new_not_affected:
        text = _replace_field(text, femo_id, "not_affected", new_not_affected)

    result = json.loads(text)
    ids = [entry.get("id") for entry in result["overrides"]]
    assert len(ids) == len(set(ids)), ids
    assert len(result["overrides"]) == 21, len(result["overrides"])
    for new_id in NEW_IDS:
        assert ids.count(new_id) == 1, new_id
    assert all(target in ids for target in ["laves-femo-jmatpro-molar-volume",
                                             "hcp-crn-jmatpro-molar-volume"])
    OVERRIDES.write_text(text, encoding="utf-8", newline="\n")
    print(f"overrides: {len(result['overrides'])}; добавлено сейчас: {len(missing)}")
    for entry in result["overrides"]:
        if entry["id"] in NEW_IDS:
            print(" ", entry["id"], entry["name"], entry["expression"])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

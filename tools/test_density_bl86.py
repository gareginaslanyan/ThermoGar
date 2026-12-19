#!/usr/bin/env python3
"""BL-86. DP(HCP_A3,CR:N): плотность Mo2C заменена эндмембером JMatPro 7.

Проверяется поведение и арифметика, а не факт запуска:

* в файле поправок запись `hcp-crn-jmatpro-molar-volume` вида
  `density_parameter` для HCP_A3 CR:N с `estimate: true`, исходным выражением
  базы `D0_MO2C+DTFEBCC`, атрибуцией JMatPro 7 и SHA-256 исходного CDB;
* число пересчитано заново из коэффициентов `Molar_Volume.json`:
  ρ(T) = (M(Cr)+0,5·M(N)) / Vm(T); при 298,15 / 673,15 / 873,15 K это
  6680,58 / 6623,69 / 6588,44 кг/м³;
* в самой физической базе по-прежнему стоит `D0_MO2C+DTFEBCC`: 9060,29 кг/м³
  при 400 °C — это и есть дефект (плотность Mo2C вместо Cr2N); байты `.pdb`
  не меняются;
* дописанная запись той же специфичности идёт позже и побеждает запись базы:
  чистая фаза Cr:N получает 6623,69 вместо 9060,29 кг/м³ при 400 °C;
* все прочие функции и параметры физической базы не меняются (сравнение
  разобранных до/после значений), `DP(HCP_A3,MO:C)` остаётся на D0_MO2C;
* пользователю показывается одна строка о поправках HCP_A3, в ней названы и
  шесть оценок 26-А, и замена CR:N по JMatPro.

Запуск:
    <root>/.venv-windows/Scripts/python.exe -B -X utf8 -m pytest \
        tools/test_density_bl86.py -v
"""

from __future__ import annotations

import hashlib
import json
import math
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from thermogar_physical import (  # noqa: E402
    PhysicalDensityDatabase,
    _ATOMIC_MASSES,
    default_overrides_path,
    load_physical_overrides,
)

PDB_PATH = ROOT / "databases/physical/original/physical_data_v103.pdb"
OVERRIDES_PATH = default_overrides_path()
MOLAR_VOLUME_PATH = ROOT / "configs/jmatpro_properties/Molar_Volume.json"
MANIFEST_PATH = ROOT / "configs/jmatpro_properties/_manifest.json"
NEW_ID = "hcp-crn-jmatpro-molar-volume"
EXPECTED = {298.15: 6680.5779, 673.15: 6623.6928, 873.15: 6588.4376}
OLD_BASE = {298.15: 9182.1554, 673.15: 9060.2942, 873.15: 8988.6564}


def _raw_document() -> dict:
    return json.loads(OVERRIDES_PATH.read_text(encoding="utf-8"))


def _raw_entry() -> dict:
    return next(
        item for item in _raw_document()["overrides"] if item["id"] == NEW_ID
    )


def _jmatpro_parameter() -> dict:
    table = json.loads(MOLAR_VOLUME_PATH.read_text(encoding="utf-8"))
    found = [
        p for p in table["parameters"]
        if p["phase"] == "HCP_A3"
        and [[c.upper() for c in group] for group in p["constituents"]]
        == [["CR"], ["N"]]
        and int(p["degree"]) == 0
    ]
    assert len(found) == 1, found
    return found[0]


def _crn_after(pdb: PhysicalDensityDatabase):
    params = [
        p for p in pdb.parameters_by_phase["HCP_A3"]
        if p.constituent_array == (("CR",), ("N",))
    ]
    assert len(params) == 2  # запись базы + наша, дописанная позже
    return params[-1]


# --------------------------------------------------------------------------- #
# 1. Запись и её источник
# --------------------------------------------------------------------------- #


def test_override_names_the_jmatpro_endmember_and_source() -> None:
    entry = _raw_entry()
    assert entry["kind"] == "density_parameter"
    assert entry["phase"] == "HCP_A3"
    assert entry["constituents"] == [["CR"], ["N"]]
    assert entry["name"] == "DP(HCP_A3,CR:N)"
    assert entry["original_expression"] == "D0_MO2C+DTFEBCC"
    assert entry["estimate"] is True
    assert entry["status"] == "filled"
    source = entry["source"]
    assert "Molar_Volume.CDB" in source["источник"]["файл"]
    assert "50530571441fb37f5d07c280fe36be030eeb3b529bae07e951fe1d55c688fcdc" in source["источник"]["файл"]
    assert "configs/jmatpro_properties/Molar_Volume.json" in source["источник"]["в_репозитории"]
    assert "JMatPro 7" in source["источник"]["атрибуция"]
    assert "right holder allowed use" in source["источник"]["атрибуция"]
    assert "M_V(HCP_A3,CR:N;0)" in source["источник"]["что взято"]
    assert "10.1107/S0108768106034173" in source["неопределённость"]
    assert "не прямое измерение" in source["пересчёт"] or "ОЦЕНКА" in source["неопределённость"]
    lit = entry["source"]["неопределённость"]
    assert "6,59" in lit and "6,51" in lit and "1,4–2,5" in lit

    overrides = load_physical_overrides(OVERRIDES_PATH)
    loaded = next(e for e in overrides.entries if e.identifier == NEW_ID)
    assert loaded.is_filled
    assert loaded.estimate is True
    assert loaded.kind == "density_parameter"
    assert loaded.phase == "HCP_A3"
    assert loaded.constituents == (("CR",), ("N",))
    assert loaded.name == "DP(HCP_A3,CR:N)"
    # 12-я запись — BL-85 (LAVES_PHASE FE:MO, волна 27); в волне 28-Д (BL-85)
    # добавлены ещё девять конечных членов LAVES_PHASE — всего 21 запись.
    assert len(overrides.entries) == 21


def test_config_coefficients_match_the_pinned_manifest_and_file_hash() -> None:
    data = MOLAR_VOLUME_PATH.read_bytes()
    manifest = json.loads(MANIFEST_PATH.read_text(encoding="utf-8"))
    item = next(p for p in manifest["properties"] if p["name"] == "Molar_Volume")
    assert hashlib.sha256(data).hexdigest() == item["json_sha256"]
    par = _jmatpro_parameter()
    assert par["raw_expression"] == "+8.7845E-6+137.0375E-12*T+0.07028E-12*T**2-4.0994E-18*T**3"
    assert par["polynomial"] == [
        [0, 8.7845e-06], [1, 1.370375e-10], [2, 7.028e-14], [3, -4.0994e-18]
    ]
    assert par["tlow"] == 273.15 and par["thigh"] == 6000.0
    assert "JMatPro 7" in json.loads(MOLAR_VOLUME_PATH.read_text(encoding="utf-8"))["attribution"]


# --------------------------------------------------------------------------- #
# 2. Число: арифметика из Vm и массы CrN0,5
# --------------------------------------------------------------------------- #


def test_density_is_molar_mass_over_jmatpro_molar_volume() -> None:
    coefficients = _jmatpro_parameter()["polynomial"]
    mass = _ATOMIC_MASSES["CR"] + 0.5 * _ATOMIC_MASSES["N"]
    assert mass == pytest.approx(58.9995, abs=1e-9)
    pdb = PhysicalDensityDatabase(PDB_PATH)
    parameter = _crn_after(pdb)
    for temperature_k, expected in EXPECTED.items():
        vm = sum(float(c) * temperature_k ** int(k) for k, c in coefficients)
        rho = mass * 1e-3 / vm
        assert rho == pytest.approx(expected, rel=2e-6), temperature_k
        assert pdb.parameter_value(parameter, temperature_k) == pytest.approx(
            rho, rel=1e-12
        ), temperature_k
        assert 6500.0 < rho < 6800.0
    # Запись в файле — именно эта формула (T в K, результат кг/м³).
    assert parameter.expression == (
        "0.0589995/(8.7845e-6+137.0375e-12*T+0.07028e-12*T**2"
        "-4.0994e-18*T**3)"
    )
    # Плотность убывает с температурой — тепловое расширение, а не константа.
    values = [pdb.parameter_value(parameter, t) for t in sorted(EXPECTED)]
    assert values[0] > values[1] > values[2]
    assert values[0] / values[2] == pytest.approx(1.01399, abs=2e-4)


# --------------------------------------------------------------------------- #
# 3. Дефект в базе и замена записи
# --------------------------------------------------------------------------- #


def test_base_pdb_value_is_mo2c_density_not_crn() -> None:
    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    assert "DP(HCP_A3,CR:N)" not in [e.name for e in plain.applied_overrides]
    parameters = [
        p for p in plain.parameters_by_phase["HCP_A3"]
        if p.constituent_array == (("CR",), ("N",))
    ]
    assert len(parameters) == 1
    assert parameters[0].expression == "D0_MO2C+DTFEBCC"
    for temperature_k, old in OLD_BASE.items():
        value = plain.parameter_value(parameters[0], temperature_k)
        assert value == pytest.approx(old, rel=1e-6), temperature_k
        # Это плотность Mo2C: D0_MO2C = 9180 + DTFEBCC.
        assert value == pytest.approx(
            9180.0 + plain.function_value("DTFEBCC", temperature_k), rel=1e-12
        )
    assert plain.function_value("D0_MO2C", 673.15) == 9180.0
    assert plain.function_value("D0_CR2N", 673.15) == 6510.0
    # Завышение относительно JMatPro-эндмембера — примерно 37 %.
    assert 9060.2942 / 6623.6928 - 1.0 == pytest.approx(0.36786, abs=1e-4)


def test_appended_record_wins_for_pure_crn_endmember() -> None:
    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    fixed = PhysicalDensityDatabase(PDB_PATH)
    fractions = [{"CR": 1.0}, {"N": 1.0}]
    old_density, old_coverage, old_warnings = plain.density_from_site_fractions(
        "HCP_A3", fractions, 673.15
    )
    new_density, new_coverage, new_warnings = fixed.density_from_site_fractions(
        "HCP_A3", fractions, 673.15
    )
    assert old_coverage == 1.0 and old_warnings == []
    assert new_coverage == 1.0 and new_warnings == []
    assert old_density == pytest.approx(9060.2942, rel=1e-6)
    assert new_density == pytest.approx(6623.6928, rel=1e-6)
    assert new_density < old_density
    # Запись базы не удалена и не переписана — она просто перекрыта более
    # поздней записью той же специфичности.
    base_params = [
        p for p in fixed.parameters_by_phase["HCP_A3"]
        if p.constituent_array == (("CR",), ("N",))
    ]
    assert base_params[0].expression == "D0_MO2C+DTFEBCC"
    assert base_params[1].expression.startswith("0.0589995/")


def test_source_attribution_is_visible_to_the_user() -> None:
    pdb = PhysicalDensityDatabase(PDB_PATH)
    notes = [
        note for note in pdb.override_notes
        if note.startswith("Плотность фазы HCP_A3 у 316L")
    ]
    assert len(notes) == 1, notes
    note = notes[0]
    for fragment in (
        "ОЦЕНКА", "JMatPro 7", "Molar_Volume.CDB", "не прямое измерение",
        "6680,6", "6623,7", "6588,4", "docs/DATABASES.md §8.10",
        "tasks/WAVE27_BL86_REPORT.md", "D0_MO2C+DTFEBCC",
    ):
        assert fragment in note, fragment
    # Все семь записей HCP_A3 (шесть оценок + замена CR:N) дают одну строку.
    hcp_entries = [
        e for e in pdb.applied_overrides
        if e.kind == "density_parameter" and e.phase == "HCP_A3"
    ]
    assert len(hcp_entries) == 7
    assert len({e.user_message for e in hcp_entries}) == 1
    assert all(e.estimate for e in hcp_entries)


# --------------------------------------------------------------------------- #
# 4. Остальные функции и параметры базы не сдвинулись
# --------------------------------------------------------------------------- #


def test_only_crn_effective_endmember_changes(tmp_path: Path) -> None:
    document = _raw_document()
    document["overrides"] = [
        item for item in document["overrides"] if item["id"] != NEW_ID
    ]
    before_path = tmp_path / "overrides_before_bl86.json"
    before_path.write_text(json.dumps(document, ensure_ascii=False), encoding="utf-8")
    before = PhysicalDensityDatabase(PDB_PATH, overrides=before_path)
    after = PhysicalDensityDatabase(PDB_PATH)
    # before — штатный файл волны 28-Д без записи BL-86 (20 записей),
    # after — 21 запись (добавлена ровно одна запись CR:N; остальные, включая
    # девять LAVES-записей волны 28-Д, присутствуют в обоих состояниях).
    assert len(before.applied_overrides) == 20
    assert len(after.applied_overrides) == 21

    # Все функции: те же выражения и те же значения.
    assert set(before.functions) == set(after.functions)
    for name in sorted(before.functions):
        assert before.functions[name].expression == after.functions[name].expression, name
        for tk in (298.15, 673.15):
            assert before.function_value(name, tk) == after.function_value(name, tk), (name, tk)

    # Все параметры, разобранные до добавления записи, совпадают по порядку,
    # выражению и значению; лишний параметр после — ровно один HCP_A3 CR:N.
    changed_or_added = []
    for phase in sorted(set(before.parameters_by_phase) | set(after.parameters_by_phase)):
        old_list = before.parameters_by_phase.get(phase, [])
        new_list = after.parameters_by_phase.get(phase, [])
        assert len(new_list) >= len(old_list), phase
        for index, old in enumerate(old_list):
            new = new_list[index]
            assert old.constituent_array == new.constituent_array, (phase, index)
            assert old.expression == new.expression, (phase, index)
            for tk in (298.15, 673.15):
                assert before.parameter_value(old, tk) == after.parameter_value(new, tk), (
                    phase, index, tk
                )
        for extra in new_list[len(old_list):]:
            changed_or_added.append((phase, extra.constituent_array))
    assert changed_or_added == [("HCP_A3", (("CR",), ("N",)))]
    # MO:C по-прежнему идёт по D0_MO2C — его заменять было нельзя.
    mo_c = [
        p for p in after.parameters_by_phase["HCP_A3"]
        if p.constituent_array == (("MO",), ("C",))
    ]
    assert len(mo_c) == 1
    assert mo_c[0].expression == "D0_MO2C+DTFEBCC"
    assert after.parameter_value(mo_c[0], 673.15) == pytest.approx(9060.2942, rel=1e-6)

    # Эффективно изменился только эндмембер CR:N.
    fractions = [{"CR": 1.0}, {"N": 1.0}]
    d_old, _, _ = before.density_from_site_fractions("HCP_A3", fractions, 673.15)
    d_new, _, _ = after.density_from_site_fractions("HCP_A3", fractions, 673.15)
    assert d_old == pytest.approx(9060.2942, rel=1e-6)
    assert d_new == pytest.approx(6623.6928, rel=1e-6)
    assert math.isclose(d_new / d_old, 0.73106, rel_tol=1e-4)

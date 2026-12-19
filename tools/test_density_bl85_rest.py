#!/usr/bin/env python3
"""BL-85, волна 28-Д: остальные эндмемберы LAVES_PHASE -> M_V JMatPro 7.

Проверяется поведение и арифметика (быстрые тесты, без равновесий):

* в `Molar_Volume.json` у каждого из десяти конечных членов эффективной
  `LAVES_PHASE` (8 записей базы + две достройки 25-В) есть ровно одна запись
  `PHASE LAVES` с тем же упорядоченным набором подрешёток 2:1 и degree 0;
  ни одного конечного члена без эквивалента JMatPro не осталось;
* девять новых записей файла поправок (семь записей базы CR:MO, CR:NB, CR:TI,
  CR:W, FE:NB, FE:TI, FE:W и две достройки 25-В NI:MO, SI:MO) имеют тот же вид,
  что FE:MO волны 27: `density_parameter`, `estimate: true`, атрибуция Sente
  Software Ltd./JMatPro 7, sha256 исходного CDB и JSON; всего записей 21;
* числа пересчитаны заново из коэффициентов: ρ(T) = M(A2B)/Vm(T), где
  M = 2·M(A) + M(B); полином равен 2·MVLAV<A> + MVLAV<B>; при 298,15 K,
  например, CR:TI 6147,03 (было 6283,82; −2,18 %), FE:W 13151,64 (было
  11748,55; +11,94 %), NI:MO 9799,45 (было 9361,49), SI:MO 6062,62 (было
  5015,42);
* дописанная запись той же специфичности идёт позже записи базы (или оценки
  25-В) и побеждает: чистый эндмембер получает число JMatPro; в разборе
  остаются обе записи, база не переписана;
* от состояния волны 27 к волне 28-Д меняются только девять эффективных
  конечных членов LAVES_PHASE; функции и параметры прочих фаз (включая
  HCP_A3) не меняются; FE:MO не меняется;
* тексты `user_message` новых записей видны пользователю: ОЦЕНКА модели
  JMatPro 7, не измерение, числа, коэффициент, атрибуция, ссылки на разбор.

Запуск:
    <root>/.venv-windows/Scripts/python.exe -B -X utf8 -m pytest \
        tools/test_density_bl85_rest.py -v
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
PDB_SHA256 = "4cf81c992b57263c50b370ea47eb0d5bb4f622cf23c18479bab54267762f20bd"
CDB_SHA256 = "50530571441fb37f5d07c280fe36be030eeb3b529bae07e951fe1d55c688fcdc"
JSON_SHA256 = "d1e89d4b10807c8c2901127d3c37c6399ff080c799ad9068f07a49b6df22fd4b"

# Девять конечных членов, переведённых волной 28-Д (в порядке файла поправок).
NEW = [
    ("CR", "MO", "laves-crmo-jmatpro-molar-volume", "0.66*D0BCC_CR+0.34*D0BCC_MO+DTFEBCC"),
    ("CR", "NB", "laves-crnb-jmatpro-molar-volume", "0.66*D0BCC_CR+0.34*D0BCC_NB+DTFEBCC"),
    ("CR", "TI", "laves-crti-jmatpro-molar-volume", "0.66*D0BCC_CR+0.34*D0HCP_TI+DTFEBCC"),
    ("CR", "W", "laves-crw-jmatpro-molar-volume", "0.66*D0BCC_CR+0.34*D0BCC_W+DTFEBCC"),
    ("FE", "NB", "laves-fenb-jmatpro-molar-volume", "0.66*D0BCC_FE+0.34*D0BCC_NB+DTFEBCC"),
    ("FE", "TI", "laves-feti-jmatpro-molar-volume", "0.66*D0BCC_FE+0.34*D0HCP_TI+DTFEBCC"),
    ("FE", "W", "laves-few-jmatpro-molar-volume", "0.66*D0BCC_FE+0.34*D0BCC_W+DTFEBCC"),
    ("NI", "MO", "laves-nimo-jmatpro-molar-volume", "0.66*D0FCC_NI+0.34*D0BCC_MO+DTFEBCC"),
    ("SI", "MO", "laves-simo-jmatpro-molar-volume", "0.66*D0DIAM_SI+0.34*D0BCC_MO+DTFEBCC"),
]
NEW_IDS = [item[2] for item in NEW]
OLD_NI = "laves-nimo-endmember"
OLD_SI = "laves-simo-endmember"
FEMO_ID = "laves-femo-jmatpro-molar-volume"
CRN_ID = "hcp-crn-jmatpro-molar-volume"
ALL_ENDS = [
    ("CR", "MO"), ("CR", "NB"), ("CR", "TI"), ("CR", "W"),
    ("FE", "MO"), ("FE", "NB"), ("FE", "TI"), ("FE", "W"),
    ("NI", "MO"), ("SI", "MO"),
]
# ρ = M/Vm из polynomial Molar_Volume.json (кг/м³): 25 / 400 / 600 °C.
JMATPRO = {
    ("CR", "MO"): (8510.48, 8442.43, 8399.35),
    ("CR", "NB"): (7907.37, 7835.70, 7791.41),
    ("CR", "TI"): (6147.03, 6085.52, 6047.38),
    ("CR", "W"): (12180.19, 12085.78, 12026.12),
    ("FE", "MO"): (9297.28, 9138.12, 9053.46),
    ("FE", "NB"): (8618.05, 8465.67, 8384.54),
    ("FE", "TI"): (6776.89, 6649.99, 6581.85),
    ("FE", "W"): (13151.64, 12930.55, 12813.29),
    ("NI", "MO"): (9799.45, 9683.26, 9614.41),
    ("SI", "MO"): (6062.62, 5937.87, 5859.03),
}
# «До» волны 28-Д: формула базы (7) или оценка 25-В (NI:MO, SI:MO) / для FE:MO
# уже состояние волны 27 (JMatPro) — не меняется этой волной.
BEFORE = {
    ("CR", "MO"): (8230.25, 8108.39, 8036.75),
    ("CR", "NB"): (7672.72, 7550.85, 7479.22),
    ("CR", "TI"): (6283.82, 6161.95, 6090.32),
    ("CR", "W"): (11303.71, 11181.85, 11110.21),
    ("FE", "MO"): (9297.28, 9138.12, 9053.46),
    ("FE", "NB"): (8117.56, 7995.69, 7924.06),
    ("FE", "TI"): (6728.66, 6606.79, 6535.16),
    ("FE", "W"): (11748.55, 11626.69, 11555.05),
    ("NI", "MO"): (9361.49, 9239.63, 9167.99),
    ("SI", "MO"): (5015.42, 4893.56, 4821.92),
}
TEMPERATURES_K = (298.15, 673.15, 873.15)


def _raw_document() -> dict:
    return json.loads(OVERRIDES_PATH.read_text(encoding="utf-8"))


def _raw_entry(identifier: str) -> dict:
    return next(item for item in _raw_document()["overrides"] if item["id"] == identifier)


def _table() -> dict:
    return json.loads(MOLAR_VOLUME_PATH.read_text(encoding="utf-8"))


def _jmatpro(a: str, b: str) -> dict:
    found = [
        p for p in _table()["parameters"]
        if p.get("phase") == "LAVES"
        and [[str(x).upper() for x in group] for group in p["constituents"]]
        == [[a], [b]]
        and int(p["degree"]) == 0
    ]
    assert len(found) == 1, (a, b, len(found))
    return found[0]


def _coefficients(a: str, b: str) -> dict[int, float]:
    return {int(k): float(c) for k, c in _jmatpro(a, b)["polynomial"]}


def _rho_from_vm(a: str, b: str, temperature_k: float) -> float:
    mass_kg = (2 * _ATOMIC_MASSES[a] + _ATOMIC_MASSES[b]) * 1e-3
    vm = sum(c * temperature_k ** k for k, c in _coefficients(a, b).items())
    return mass_kg / vm


def _params(db: PhysicalDensityDatabase, a: str, b: str):
    return [
        p for p in db.parameters_by_phase["LAVES_PHASE"]
        if p.constituent_array == ((a,), (b,))
    ]


def _before_db(tmp_path: Path) -> PhysicalDensityDatabase:
    document = _raw_document()
    document["overrides"] = [
        item for item in document["overrides"] if item["id"] not in set(NEW_IDS)
    ]
    path = tmp_path / "overrides_wave27_state.json"
    path.write_text(json.dumps(document, ensure_ascii=False), encoding="utf-8")
    assert len(document["overrides"]) == 12
    return PhysicalDensityDatabase(PDB_PATH, overrides=path)


# --------------------------------------------------------------------------- #
# 1. Сопоставление всех конечных членов с Molar_Volume.CDB
# --------------------------------------------------------------------------- #


def test_every_effective_laves_endmember_has_exactly_one_jmatpro_endmember() -> None:
    table = _table()
    laves = [p for p in table["parameters"] if p.get("phase") == "LAVES"]
    assert len(laves) == 196
    assert all(int(p["degree"]) == 0 for p in laves)
    functions = {f["name"]: f for f in table["functions"]}
    for a, b in ALL_ENDS:
        par = _jmatpro(a, b)
        assert par["raw_expression"] == f"+2*MVLAV{a}+MVLAV{b}"
        assert par["tlow"] == 273.15 and par["thigh"] == 6000.0
        # Полином — ровно 2*MVLAV<A> + MVLAV<B> (таблица функций того же JSON).
        rebuilt: dict[int, float] = {}
        for k, c in functions[f"MVLAV{a}"]["polynomial"]:
            rebuilt[int(k)] = rebuilt.get(int(k), 0.0) + 2.0 * float(c)
        for k, c in functions[f"MVLAV{b}"]["polynomial"]:
            rebuilt[int(k)] = rebuilt.get(int(k), 0.0) + float(c)
        for degree in set(rebuilt) | set(_coefficients(a, b)):
            assert _coefficients(a, b).get(degree, 0.0) == pytest.approx(
                rebuilt.get(degree, 0.0), rel=1e-12, abs=1e-30
            ), (a, b, degree)
    # Эффективная база: ровно десять различных конечных членов, все — из JMatPro.
    after = PhysicalDensityDatabase(PDB_PATH)
    seen = []
    for parameter in after.parameters_by_phase["LAVES_PHASE"]:
        if parameter.is_interaction:
            continue
        array = parameter.constituent_array
        if len(array) == 2 and all(len(group) == 1 for group in array):
            pair = (array[0][0], array[1][0])
            if pair not in seen:
                seen.append(pair)
    assert seen == ALL_ENDS
    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    plain_pairs = {
        (p.constituent_array[0][0], p.constituent_array[1][0])
        for p in plain.parameters_by_phase["LAVES_PHASE"]
    }
    assert plain_pairs == {
        ("CR", "MO"), ("CR", "NB"), ("CR", "TI"), ("CR", "W"),
        ("FE", "MO"), ("FE", "NB"), ("FE", "TI"), ("FE", "W"),
    }
    # Ни один конечный член не остался без JMatPro-записи.
    for a, b in seen:
        assert _jmatpro(a, b)["raw_expression"] == f"+2*MVLAV{a}+MVLAV{b}"
    audit = json.loads((ROOT / "results/wave28_d/matching_audit.json").read_text("utf-8"))
    assert audit["without_jmatpro_equivalent"] == []
    assert audit["without_jmatpro_override_after_wave28d"] == []
    assert audit["matched_exact_ordered_count"] == 10
    assert audit["effective_laves_endmember_count"] == 10


# --------------------------------------------------------------------------- #
# 2. Записи файла поправок: вид, источник, sha256, атрибуция
# --------------------------------------------------------------------------- #


def test_override_entries_have_fe_mo_shape_sources_and_hashes() -> None:
    data = MOLAR_VOLUME_PATH.read_bytes()
    manifest = json.loads(MANIFEST_PATH.read_text(encoding="utf-8"))
    item = next(p for p in manifest["properties"] if p["name"] == "Molar_Volume")
    assert hashlib.sha256(data).hexdigest() == item["json_sha256"] == JSON_SHA256
    table = _table()
    assert table["source"]["sha256"] == CDB_SHA256
    assert "JMatPro 7" in table["attribution"]
    assert hashlib.sha256(PDB_PATH.read_bytes()).hexdigest() == PDB_SHA256

    document = _raw_document()
    assert len(document["overrides"]) == 21
    ids = [entry["id"] for entry in document["overrides"]]
    assert ids[11] == FEMO_ID
    assert ids[12:] == NEW_IDS
    assert len(set(ids)) == 21
    overrides = load_physical_overrides(OVERRIDES_PATH)
    assert len(overrides.entries) == 21
    assert overrides.entries[11].identifier == FEMO_ID
    assert overrides.entries[12].identifier == "laves-crmo-jmatpro-molar-volume"

    for a, b, identifier, old_expression in NEW:
        raw = _raw_entry(identifier)
        assert raw["kind"] == "density_parameter"
        assert raw["phase"] == "LAVES_PHASE"
        assert raw["constituents"] == [[a], [b]]
        assert int(raw["order"]) == 0
        assert raw["name"] == f"DP(LAVES_PHASE,{a}:{b})"
        assert raw["estimate"] is True
        assert raw["status"] == "filled"
        assert raw["original_expression"] == old_expression
        assert raw["date"] == "2026-12-19"
        assert "28-Д" in raw["wave"] and "BL-85" in raw["wave"]
        # Атрибуция и sha256 — как у FE:MO (волна 27).
        source = raw["source"]["источник"]
        assert "Molar_Volume.CDB" in source["файл"]
        assert CDB_SHA256 in source["файл"]
        assert "configs/jmatpro_properties/Molar_Volume.json" in source["в_репозитории"]
        assert JSON_SHA256 in source["в_репозитории"]
        assert "JMatPro 7" in source["атрибуция"]
        assert "Sente Software Ltd." in source["атрибуция"]
        assert "right holder allowed use" in source["атрибуция"]
        assert f"M_V(LAVES,{a}:{b};0)" in source["что_взято"]
        assert f"+2*MVLAV{a}+MVLAV{b}" in source["что_взято"]
        assert "PHASE LAVES U 2 2 1" in source["что_взято"]
        assert "ОЦЕНКА" in raw["source"]["неопределённость"]
        assert "не измерение" in raw["source"]["неопределённость"]
        assert f"{a}2{b}" in raw["source"]["структура"]
        assert "ρ(T) = M/Vm(T)" in raw["source"]["пересчёт"]
        assert raw["source"]["почему не формула базы"]
        assert any("results/wave28_d/endmembers_before_after.txt" in e
                   for e in raw["evidence"])
        assert any("results/wave28_d/bl85_18ni300.txt" in e for e in raw["evidence"])

        loaded = next(e for e in overrides.entries if e.identifier == identifier)
        assert loaded.is_filled
        assert loaded.estimate is True
        assert loaded.kind == "density_parameter"
        assert loaded.phase == "LAVES_PHASE"
        assert loaded.constituents == ((a,), (b,))
        assert loaded.name == f"DP(LAVES_PHASE,{a}:{b})"
    # Прежняя запись FE:MO и BL-86 остались на месте и не переписаны в JMatPro-пустышку.
    assert _raw_entry(FEMO_ID)["estimate"] is True
    assert any(e.identifier == CRN_ID for e in overrides.entries)


# --------------------------------------------------------------------------- #
# 3. Числа: M(A2B)/Vm, формула выражения и значения после
# --------------------------------------------------------------------------- #


def test_jmatpro_densities_are_molar_mass_over_molar_volume() -> None:
    after = PhysicalDensityDatabase(PDB_PATH)
    for a, b, identifier, _ in NEW:
        params = _params(after, a, b)
        assert len(params) == 2  # прежняя запись + дописанная JMatPro (позже)
        assert params[-1].raw_command == f"OVERRIDE {identifier}"
        mass_kg = (2 * _ATOMIC_MASSES[a] + _ATOMIC_MASSES[b]) * 1e-3
        assert params[-1].expression.startswith(f"{mass_kg:.12g}")
        for tk, expected in zip(TEMPERATURES_K, JMATPRO[(a, b)]):
            rho = _rho_from_vm(a, b, tk)
            assert rho == pytest.approx(expected, rel=2e-6), (a, b, tk)
            assert after.parameter_value(params[-1], tk) == pytest.approx(rho, rel=1e-12)
        masses = [after.parameter_value(params[-1], tk) for tk in TEMPERATURES_K]
        assert masses[0] > masses[1] > masses[2]
    # Отклонения при 25 °C к формуле базы / оценке 25-В — из условия BL-85.
    for a, b, _, _ in NEW:
        pct = 100.0 * (_rho_from_vm(a, b, 298.15) / BEFORE[(a, b)][0] - 1.0)
        expected_pct = 100.0 * (JMATPRO[(a, b)][0] / BEFORE[(a, b)][0] - 1.0)
        assert pct == pytest.approx(expected_pct, abs=2e-3)
    assert 100.0 * (_rho_from_vm("CR", "TI", 298.15) / BEFORE[("CR", "TI")][0] - 1.0) == pytest.approx(-2.18, abs=0.02)
    assert 100.0 * (_rho_from_vm("FE", "W", 298.15) / BEFORE[("FE", "W")][0] - 1.0) == pytest.approx(+11.94, abs=0.02)
    assert _rho_from_vm("SI", "MO", 298.15) > BEFORE[("SI", "MO")][0] * 1.208


def test_base_and_25v_expressions_stay_retained_before_the_override() -> None:
    after = PhysicalDensityDatabase(PDB_PATH)
    for a, b, _, old_expression in NEW:
        params = _params(after, a, b)
        assert params[0].expression == old_expression
        assert params[-1].expression != old_expression
        assert not params[-1].expression.startswith("0.66*")
        mass_kg = (2 * _ATOMIC_MASSES[a] + _ATOMIC_MASSES[b]) * 1e-3
        assert params[-1].expression.startswith(f"{mass_kg:.12g}/")


def test_appended_records_win_for_every_pure_endmember(tmp_path: Path) -> None:
    before = _before_db(tmp_path)
    after = PhysicalDensityDatabase(PDB_PATH)
    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    for a, b, _, _ in NEW:
        fractions = [{a: 1.0}, {b: 1.0}]
        old_density, old_coverage, old_warnings = before.density_from_site_fractions(
            "LAVES_PHASE", fractions, 298.15)
        new_density, new_coverage, new_warnings = after.density_from_site_fractions(
            "LAVES_PHASE", fractions, 298.15)
        assert old_coverage == 1.0 and old_warnings == [], (a, b)
        assert new_coverage == 1.0 and new_warnings == [], (a, b)
        assert old_density == pytest.approx(BEFORE[(a, b)][0], rel=2e-6), (a, b)
        assert new_density == pytest.approx(JMATPRO[(a, b)][0], rel=2e-6), (a, b)
        assert new_density == pytest.approx(_rho_from_vm(a, b, 298.15), rel=1e-12)
        if a == "CR" and b == "TI":
            assert new_density < old_density
        else:
            assert new_density > old_density
    # FE:MO волной 28-Д не тронут.
    fractions = [{"FE": 1.0}, {"MO": 1.0}]
    old_density, _, _ = before.density_from_site_fractions("LAVES_PHASE", fractions, 298.15)
    new_density, _, _ = after.density_from_site_fractions("LAVES_PHASE", fractions, 298.15)
    assert old_density == pytest.approx(new_density, rel=1e-15)
    assert new_density == pytest.approx(JMATPRO[("FE", "MO")][0], rel=2e-6)
    # Запись базы FE:MO по-прежнему лежит первой в разборе и не переписана.
    assert _params(after, "FE", "MO")[0].expression == "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC"
    assert _params(plain, "FE", "MO")[0].expression == "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC"


# --------------------------------------------------------------------------- #
# 4. Меняются только девять конечных членов LAVES_PHASE
# --------------------------------------------------------------------------- #


def test_only_nine_laves_endmembers_change_from_wave27(tmp_path: Path) -> None:
    before = _before_db(tmp_path)
    after = PhysicalDensityDatabase(PDB_PATH)
    assert len(before.applied_overrides) == 12
    assert len(after.applied_overrides) == 21
    assert [e.identifier for e in before.applied_overrides] + NEW_IDS == [
        e.identifier for e in after.applied_overrides
    ]
    # Функции (включая DTCRBCC и D0BCC_N) не изменились.
    assert set(before.functions) == set(after.functions)
    for name in sorted(before.functions):
        assert before.functions[name].expression == after.functions[name].expression, name
        for tk in (298.15, 673.15):
            assert before.function_value(name, tk) == after.function_value(name, tk), (name, tk)
    # Параметры всех фаз: старый список — префикс нового; добавки только у LAVES_PHASE.
    added = []
    for phase in sorted(set(before.parameters_by_phase) | set(after.parameters_by_phase)):
        old_list = before.parameters_by_phase.get(phase, [])
        new_list = after.parameters_by_phase.get(phase, [])
        assert len(new_list) >= len(old_list), phase
        for index, old in enumerate(old_list):
            new = new_list[index]
            assert old.constituent_array == new.constituent_array, (phase, index)
            assert old.expression == new.expression, (phase, index)
            for tk in (298.15, 673.15):
                assert before.parameter_value(old, tk) == after.parameter_value(new, tk), (phase, index, tk)
        for extra in new_list[len(old_list):]:
            added.append((phase, extra.constituent_array, extra.raw_command))
    assert added == [
        ("LAVES_PHASE", ((a,), (b,)), f"OVERRIDE {identifier}")
        for a, b, identifier, _ in NEW
    ]
    # Эффективные плотности: меняются ровно девять, FE:MO — нет.
    for a, b in ALL_ENDS:
        fractions = [{a: 1.0}, {b: 1.0}]
        for tk, old_expected, new_expected in zip(
            TEMPERATURES_K, BEFORE[(a, b)], JMATPRO[(a, b)]
        ):
            old_density, _, _ = before.density_from_site_fractions("LAVES_PHASE", fractions, tk)
            new_density, _, _ = after.density_from_site_fractions("LAVES_PHASE", fractions, tk)
            assert old_density == pytest.approx(old_expected, rel=2e-6), (a, b, tk)
            assert new_density == pytest.approx(new_expected, rel=2e-6), (a, b, tk)
            if (a, b) == ("FE", "MO"):
                assert math.isclose(old_density, new_density, rel_tol=1e-15)
            elif (a, b) == ("CR", "TI"):
                assert new_density < old_density
            else:
                assert new_density > old_density


# --------------------------------------------------------------------------- #
# 5. Тексты для пользователя
# --------------------------------------------------------------------------- #


def test_source_attribution_is_visible_to_the_user(tmp_path: Path) -> None:
    pdb = PhysicalDensityDatabase(PDB_PATH)
    before = _before_db(tmp_path)
    notes = pdb.override_notes
    for a, b, identifier, old_expression in NEW:
        prefix = f"Плотность конечного члена {a}:{b} фазы Лавеса"
        matching = [note for note in notes if note.startswith(prefix)]
        assert len(matching) == 1, (a, b, matching)
        note = matching[0]
        new25 = f"{_rho_from_vm(a, b, 298.15):.1f}".replace(".", ",")
        old25 = f"{before.parameter_value(_params(before, a, b)[0], 298.15):.1f}".replace(".", ",")
        for fragment in (
            "ОЦЕНКА", "JMatPro 7", "Molar_Volume.CDB", "не измерение",
            new25, old25, f"+2*MVLAV{a}+MVLAV{b}",
            "docs/DATABASES.md §8.9.2", "tasks/WAVE28_D_OTCHET_RUKOVODITELU.md",
            f"0,66·D0({a[0]}{a[1:].lower()})+0,34·D0({b[0]}{b[1:].lower()})+DTFEBCC",
            "configs/jmatpro_properties/Molar_Volume.json",
        ):
            assert fragment in note, (a, b, fragment)
    laves_entries = [
        e for e in pdb.applied_overrides
        if e.kind == "density_parameter" and e.phase == "LAVES_PHASE"
    ]
    assert len(laves_entries) == 12  # 2 добавочных 25-В + FE:MO (27) + 9 новых (28-Д)
    assert all(e.estimate is True for e in laves_entries)
    assert "LAVES_PHASE" in pdb.estimated_phases
    # Прежние записи 25-В NI:MO/SI:MO не остались со старым текстом: он совпадает
    # с новой записью, поэтому override_notes показывает строку один раз.
    old_ni = next(e for e in pdb.applied_overrides if e.identifier == OLD_NI)
    new_ni = next(e for e in pdb.applied_overrides if e.identifier == NEW_IDS[7])
    old_si = next(e for e in pdb.applied_overrides if e.identifier == OLD_SI)
    new_si = next(e for e in pdb.applied_overrides if e.identifier == NEW_IDS[8])
    assert old_ni.user_message == new_ni.user_message
    assert old_si.user_message == new_si.user_message
    # Текст FE:MO обновлён: больше не утверждает, что NI:MO/SI:MO — на формуле базы.
    femo = next(e for e in pdb.applied_overrides if e.identifier == FEMO_ID)
    assert "по-прежнему оценка по формуле базы" not in femo.user_message
    assert "Волна 28-Д (BL-85)" in femo.user_message
    assert "§8.9.2" in femo.user_message

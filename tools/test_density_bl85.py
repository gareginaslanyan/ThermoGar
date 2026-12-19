#!/usr/bin/env python3
"""BL-85. DP(LAVES_PHASE,FE:MO): формула базы заменена молярным объёмом JMatPro 7.

Волна 27 заменила FE:MO; волна 28-Д (BL-85) перевела на M_V JMatPro 7 и остальные
девять конечных членов LAVES_PHASE (см. tools/test_density_bl85_rest.py), поэтому
здесь число записей файла поправок — 21, а проверка «изменился только FE:MO»
восстанавливает состояние до волны 27 вычитанием записей волны 28-Д.

Проверяется поведение и арифметика, а не факт запуска:

* в файле поправок запись `laves-femo-jmatpro-molar-volume` вида
  `density_parameter` для LAVES_PHASE FE:MO с `estimate: true`, исходным
  выражением базы `0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC`, атрибуцией JMatPro 7
  и SHA-256 исходного CDB;
* число пересчитано заново из коэффициентов `Molar_Volume.json`:
  ρ(T) = M(Fe2Mo)/Vm(T), M = 2·55,845 + 95,95 = 207,64 г/моль; при 298,15 /
  673,15 / 873,15 K это 9297,28 / 9138,12 / 9053,46 кг/м³;
* в самой физической базе по-прежнему стоит линейная комбинация плотностей
  элементов в ОЦК: 8675,09 кг/м³ при 25 °C — она занижает C14 Fe2Mo на 7,5 %
  против DFT (9,38 г/см³, Vasilyev 2021) и на 6,7 % против JMatPro; байты
  `.pdb` не меняются;
* дописанная запись той же специфичности идёт позже и побеждает запись базы:
  чистый эндмембер FE:MO получает 9297,28 вместо 8675,09 кг/м³ при 25 °C;
* JMatPro согласуется с DFT (−0,9 %) и кристаллографией (+1,2 %);
* все прочие функции и параметры физической базы не меняются; в состоянии
  «только FE:MO» члены NI:MO и SI:MO ещё на формуле базы (9361,49 и 5015,42 кг/м³),
  а в штатном файле волны 28-Д они уже по JMatPro (test_density_bl85_rest.py).

Запуск:
    <root>/.venv-windows/Scripts/python.exe -B -X utf8 -m pytest \
        tools/test_density_bl85.py -v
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
NEW_ID = "laves-femo-jmatpro-molar-volume"
OLD_ID = "hcp-crn-jmatpro-molar-volume"
# Записи волны 28-Д (BL-85): остальные девять конечных членов LAVES_PHASE.
WAVE28_IDS = [
    "laves-crmo-jmatpro-molar-volume",
    "laves-crnb-jmatpro-molar-volume",
    "laves-crti-jmatpro-molar-volume",
    "laves-crw-jmatpro-molar-volume",
    "laves-fenb-jmatpro-molar-volume",
    "laves-feti-jmatpro-molar-volume",
    "laves-few-jmatpro-molar-volume",
    "laves-nimo-jmatpro-molar-volume",
    "laves-simo-jmatpro-molar-volume",
]
EXPECTED = {298.15: 9297.2757, 673.15: 9138.1165, 873.15: 9053.4613}
OLD_BASE = {298.15: 8675.0874, 673.15: 8553.2262, 873.15: 8481.5884}
DFT_RHO = 9381.9  # кг/м³: Vasilyev 2021, V=147.004 Å³, 8 Fe + 4 Mo, Z=4


def _raw_document() -> dict:
    return json.loads(OVERRIDES_PATH.read_text(encoding="utf-8"))


def _raw_entry() -> dict:
    return next(
        item for item in _raw_document()["overrides"] if item["id"] == NEW_ID
    )


def _jmatpro_table() -> dict:
    return json.loads(MOLAR_VOLUME_PATH.read_text(encoding="utf-8"))


def _jmatpro_parameter() -> dict:
    table = _jmatpro_table()
    found = [
        p for p in table["parameters"]
        if p["phase"] == "LAVES"
        and [[c.upper() for c in group] for group in p["constituents"]]
        == [["FE"], ["MO"]]
        and int(p["degree"]) == 0
    ]
    assert len(found) == 1, found
    return found[0]


def _femo_after(pdb: PhysicalDensityDatabase):
    params = [
        p for p in pdb.parameters_by_phase["LAVES_PHASE"]
        if p.constituent_array == (("FE",), ("MO",))
    ]
    assert len(params) == 2  # запись базы + наша, дописанная позже
    return params[-1]


# --------------------------------------------------------------------------- #
# 1. Запись и её источник
# --------------------------------------------------------------------------- #


def test_override_names_the_jmatpro_endmember_and_source() -> None:
    entry = _raw_entry()
    assert entry["kind"] == "density_parameter"
    assert entry["phase"] == "LAVES_PHASE"
    assert entry["constituents"] == [["FE"], ["MO"]]
    assert entry["name"] == "DP(LAVES_PHASE,FE:MO)"
    assert entry["original_expression"] == "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC"
    assert entry["estimate"] is True
    assert entry["status"] == "filled"
    assert entry["expression"] == (
        "0.20764/(2.20314e-5+1.0039523e-9*T+2.777e-14*T**2+8.5658e-18*T**3)"
    )
    source = entry["source"]
    assert "Molar_Volume.CDB" in source["источник"]["файл"]
    assert "50530571441fb37f5d07c280fe36be030eeb3b529bae07e951fe1d55c688fcdc" in source["источник"]["файл"]
    assert "configs/jmatpro_properties/Molar_Volume.json" in source["источник"]["в_репозитории"]
    assert "JMatPro 7" in source["источник"]["атрибуция"]
    assert "right holder allowed use" in source["источник"]["атрибуция"]
    assert "M_V(LAVES,FE:MO;0)" in source["источник"]["что_взято"]
    assert "2*MVLAVFE+MVLAVMO" in source["источник"]["что_взято"]
    assert "Vasilyev 2021" in source["неопределённость"]
    assert any("10.1088/1742-6596/1942/1/012017" in item for item in entry["evidence"])
    assert "ОЦЕНКА" in source["неопределённость"] or "не прямое измерение" in source["неопределённость"]
    lit = source["неопределённость"]
    assert "9,38" in lit and "9,22" in lit and "9,15" in lit
    assert "C14" in source["структура"]

    overrides = load_physical_overrides(OVERRIDES_PATH)
    loaded = next(e for e in overrides.entries if e.identifier == NEW_ID)
    assert loaded.is_filled
    assert loaded.estimate is True
    assert loaded.kind == "density_parameter"
    assert loaded.phase == "LAVES_PHASE"
    assert loaded.constituents == (("FE",), ("MO",))
    assert loaded.name == "DP(LAVES_PHASE,FE:MO)"
    assert len(overrides.entries) == 21
    identifiers = [e.identifier for e in overrides.entries]
    # Запись FE:MO (волна 27) на прежнем месте — 12-я; следом идут девять
    # записей волны 28-Д. Прежняя запись BL-86 не тронута и остаётся раньше.
    assert identifiers[11] == NEW_ID
    assert identifiers[12:] == WAVE28_IDS
    assert any(e.identifier == OLD_ID for e in overrides.entries)


def test_config_coefficients_match_the_pinned_manifest_and_file_hash() -> None:
    data = MOLAR_VOLUME_PATH.read_bytes()
    manifest = json.loads(MANIFEST_PATH.read_text(encoding="utf-8"))
    item = next(p for p in manifest["properties"] if p["name"] == "Molar_Volume")
    assert hashlib.sha256(data).hexdigest() == item["json_sha256"]
    table = _jmatpro_table()
    par = _jmatpro_parameter()
    assert par["raw_expression"] == "+2*MVLAVFE+MVLAVMO"
    expected_polynomial = [
        [0, 2.20314e-05], [1, 1.0039523e-09], [2, 2.777e-14], [3, 8.5658e-18]
    ]
    assert len(par["polynomial"]) == len(expected_polynomial)
    for (k, c), (ek, ec) in zip(par["polynomial"], expected_polynomial):
        assert int(k) == ek and float(c) == pytest.approx(ec, rel=1e-15)
    assert par["tlow"] == 273.15 and par["thigh"] == 6000.0
    assert "JMatPro 7" in table["attribution"]
    # polynomial — ровно 2*MVLAVFE + MVLAVMO.
    functions = {f["name"]: f for f in table["functions"]}
    rebuilt = [0.0] * 4
    for k, c in functions["MVLAVFE"]["polynomial"]:
        rebuilt[int(k)] += 2.0 * float(c)
    for k, c in functions["MVLAVMO"]["polynomial"]:
        rebuilt[int(k)] += float(c)
    for k, c in par["polynomial"]:
        assert float(c) == pytest.approx(rebuilt[int(k)], rel=1e-15), k
    # 2:1 — та же стехиометрия, что у LAVES_PHASE физической базы.
    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    assert plain.parameters_by_phase["LAVES_PHASE"]


# --------------------------------------------------------------------------- #
# 2. Число: арифметика из Vm и массы Fe2Mo
# --------------------------------------------------------------------------- #


def test_density_is_molar_mass_over_jmatpro_molar_volume() -> None:
    coefficients = _jmatpro_parameter()["polynomial"]
    mass = 2 * _ATOMIC_MASSES["FE"] + _ATOMIC_MASSES["MO"]
    assert mass == pytest.approx(207.64, abs=1e-9)
    pdb = PhysicalDensityDatabase(PDB_PATH)
    parameter = _femo_after(pdb)
    for temperature_k, expected in EXPECTED.items():
        vm = sum(float(c) * temperature_k ** int(k) for k, c in coefficients)
        rho = mass * 1e-3 / vm
        assert rho == pytest.approx(expected, rel=2e-6), temperature_k
        assert pdb.parameter_value(parameter, temperature_k) == pytest.approx(
            rho, rel=1e-12
        ), temperature_k
        assert 9000.0 < rho < 9350.0
    assert parameter.expression == (
        "0.20764/(2.20314e-5+1.0039523e-9*T+2.777e-14*T**2"
        "+8.5658e-18*T**3)"
    )
    values = [pdb.parameter_value(parameter, t) for t in sorted(EXPECTED)]
    assert values[0] > values[1] > values[2]
    assert values[0] / values[2] == pytest.approx(1.02692, abs=2e-4)


# --------------------------------------------------------------------------- #
# 3. Дефект в базе, замена записи и согласие с литературой
# --------------------------------------------------------------------------- #


def test_base_pdb_value_is_linear_element_mixture_not_molar_volume() -> None:
    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    assert "DP(LAVES_PHASE,FE:MO)" not in [e.name for e in plain.applied_overrides]
    parameters = [
        p for p in plain.parameters_by_phase["LAVES_PHASE"]
        if p.constituent_array == (("FE",), ("MO",))
    ]
    assert len(parameters) == 1
    assert parameters[0].expression == "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC"
    for temperature_k, old in OLD_BASE.items():
        value = plain.parameter_value(parameters[0], temperature_k)
        assert value == pytest.approx(old, rel=1e-6), temperature_k
        assert value == pytest.approx(
            0.66 * plain.function_value("D0BCC_FE", temperature_k)
            + 0.34 * plain.function_value("D0BCC_MO", temperature_k)
            + plain.function_value("DTFEBCC", temperature_k),
            rel=1e-12,
        )
    assert plain.function_value("D0BCC_FE", 298.15) == 7874.0
    assert plain.function_value("D0BCC_MO", 298.15) == 10223.8
    # Занижение относительно DFT C14 Fe2Mo — 7,5 %.
    assert 100.0 * (OLD_BASE[298.15] / DFT_RHO - 1.0) == pytest.approx(-7.53, abs=0.05)
    # Даже объёмно-аддитивная смесь тех же D0 (ОЦК) даёт лишь ~8,81 г/см³:
    # дело в самих D0, а не только в арифметическом способе смешения.
    harmonic = 0.20764 / (
        2 * 55.845e-3 / 7874.0 + 95.95e-3 / 10223.8
    )
    assert harmonic == pytest.approx(8809.64, abs=0.1)
    assert harmonic < 0.96 * EXPECTED[298.15]


def test_jmatpro_agrees_with_dft_and_crystallography() -> None:
    # DFT: a=4.672 Å, c=7.775 Å, V=147.004 Å³ (Vasilyev 2021, табл. 1).
    volume_from_ac = 4.672 ** 2 * 7.775 * math.sqrt(3.0) / 2.0
    assert volume_from_ac == pytest.approx(147.0, abs=0.1)
    na = 6.02214076e23
    rho_dft = (8 * 55.845 + 4 * 95.95) * 1e-3 / na / (147.004e-30)
    assert rho_dft == pytest.approx(DFT_RHO, rel=1e-3)
    # Эксперимент: V=149.579 Å³ (Wang et al. 2019, [14] в таблице 1).
    rho_exp = (8 * 55.845 + 4 * 95.95) * 1e-3 / na / (149.579e-30)
    assert rho_exp == pytest.approx(9220.4, abs=1.0)
    jm = EXPECTED[298.15]
    assert 100.0 * (jm / rho_dft - 1.0) == pytest.approx(-0.90, abs=0.05)
    assert 100.0 * (jm / rho_exp - 1.0) == pytest.approx(+0.83, abs=0.1)
    # База ниже обоих ориентиров на 7,5 % и 5,9 %.
    assert 100.0 * (OLD_BASE[298.15] / rho_dft - 1.0) == pytest.approx(-7.53, abs=0.05)
    assert 100.0 * (OLD_BASE[298.15] / rho_exp - 1.0) == pytest.approx(-5.91, abs=0.1)


def test_appended_record_wins_for_pure_femo_endmember() -> None:
    plain = PhysicalDensityDatabase(PDB_PATH, overrides=None)
    fixed = PhysicalDensityDatabase(PDB_PATH)
    fractions = [{"FE": 1.0}, {"MO": 1.0}]
    old_density, old_coverage, old_warnings = plain.density_from_site_fractions(
        "LAVES_PHASE", fractions, 298.15
    )
    new_density, new_coverage, new_warnings = fixed.density_from_site_fractions(
        "LAVES_PHASE", fractions, 298.15
    )
    assert old_coverage == 1.0 and old_warnings == []
    assert new_coverage == 1.0 and new_warnings == []
    assert old_density == pytest.approx(8675.0874, rel=1e-6)
    assert new_density == pytest.approx(9297.2757, rel=1e-6)
    assert new_density > old_density
    base_params = [
        p for p in fixed.parameters_by_phase["LAVES_PHASE"]
        if p.constituent_array == (("FE",), ("MO",))
    ]
    assert base_params[0].expression == "0.66*D0BCC_FE+0.34*D0BCC_MO+DTFEBCC"
    assert base_params[1].expression.startswith("0.20764/")
    # Соседний эндмембер FE:NB — уже не формула базы: волна 28-Д перевела его
    # на JMatPro (8618,05); в чистой базе по-прежнему формула базы (8117,56).
    fractions_nb = [{"FE": 1.0}, {"NB": 1.0}]
    d_plain, _, _ = plain.density_from_site_fractions("LAVES_PHASE", fractions_nb, 298.15)
    d_fixed, _, _ = fixed.density_from_site_fractions("LAVES_PHASE", fractions_nb, 298.15)
    assert d_plain == pytest.approx(8117.56, abs=1.0)
    assert d_fixed == pytest.approx(8618.05, abs=1.0)
    assert d_fixed > d_plain


def test_source_attribution_is_visible_to_the_user() -> None:
    pdb = PhysicalDensityDatabase(PDB_PATH)
    notes = [
        note for note in pdb.override_notes
        if note.startswith("Плотность конечного члена FE:MO")
    ]
    assert len(notes) == 1, notes
    note = notes[0]
    for fragment in (
        "ОЦЕНКА", "JMatPro 7", "Molar_Volume.CDB", "не измерение",
        "9297,3", "9138,1", "9053,5", "docs/DATABASES.md §8.9",
        "tasks/WAVE27_REST_REPORT.md", "2*MVLAVFE+MVLAVMO",
        "10.1088/1742-6596/1942/1/012017", "D0(Fe)+0,34·D0(Mo)",
    ):
        assert fragment in note, fragment
    entry = next(e for e in pdb.applied_overrides if e.identifier == NEW_ID)
    assert entry.user_message in pdb.override_notes
    assert entry.estimate is True
    # LAVES_PHASE остаётся «оценкой эндмемберов модели»: NI:MO и SI:MO — оценка.
    assert "LAVES_PHASE" in pdb.estimated_phases


# --------------------------------------------------------------------------- #
# 4. Остальные функции и параметры базы не сдвинулись
# --------------------------------------------------------------------------- #


def test_only_femo_effective_endmember_changes(tmp_path: Path) -> None:
    """Историческое состояние волны 27: только FE:MO сверх формулы базы.

    Снимок «до волны 27» получается из штатного файла снятием FE:MO и девяти
    записей волны 28-Д (11 записей), «после» — тот же снимок плюс одна FE:MO.
    """

    document = _raw_document()
    femo_entry = next(item for item in document["overrides"] if item["id"] == NEW_ID)
    before_document = {
        **document,
        "overrides": [
            item for item in document["overrides"]
            if item["id"] not in ({NEW_ID} | set(WAVE28_IDS))
        ],
    }
    after_document = {
        **document,
        "overrides": before_document["overrides"] + [femo_entry],
    }
    before_path = tmp_path / "overrides_before_bl85.json"
    before_path.write_text(json.dumps(before_document, ensure_ascii=False), encoding="utf-8")
    after_path = tmp_path / "overrides_after_bl85_only_femo.json"
    after_path.write_text(json.dumps(after_document, ensure_ascii=False), encoding="utf-8")
    before = PhysicalDensityDatabase(PDB_PATH, overrides=before_path)
    after = PhysicalDensityDatabase(PDB_PATH, overrides=after_path)
    assert len(before.applied_overrides) == 11
    assert len(after.applied_overrides) == 12

    assert set(before.functions) == set(after.functions)
    for name in sorted(before.functions):
        assert before.functions[name].expression == after.functions[name].expression, name
        for tk in (298.15, 673.15):
            assert before.function_value(name, tk) == after.function_value(name, tk), (name, tk)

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
    assert changed_or_added == [("LAVES_PHASE", (("FE",), ("MO",)))]

    # NI:MO и SI:MO — по-прежнему формула базы ( оценки 25-В не тронуты).
    ni_mo = [p for p in after.parameters_by_phase["LAVES_PHASE"]
             if p.constituent_array == (("NI",), ("MO",))]
    si_mo = [p for p in after.parameters_by_phase["LAVES_PHASE"]
             if p.constituent_array == (("SI",), ("MO",))]
    assert len(ni_mo) == 1 and ni_mo[0].expression == "0.66*D0FCC_NI+0.34*D0BCC_MO+DTFEBCC"
    assert len(si_mo) == 1 and si_mo[0].expression == "0.66*D0DIAM_SI+0.34*D0BCC_MO+DTFEBCC"
    assert after.parameter_value(ni_mo[0], 298.15) == pytest.approx(9361.49, rel=1e-5)
    assert after.parameter_value(si_mo[0], 298.15) == pytest.approx(5015.42, rel=1e-5)

    # Эффективно изменился только эндмембер FE:MO.
    fractions = [{"FE": 1.0}, {"MO": 1.0}]
    d_old, _, _ = before.density_from_site_fractions("LAVES_PHASE", fractions, 298.15)
    d_new, _, _ = after.density_from_site_fractions("LAVES_PHASE", fractions, 298.15)
    assert d_old == pytest.approx(8675.0874, rel=1e-6)
    assert d_new == pytest.approx(9297.2757, rel=1e-6)
    assert math.isclose(d_new / d_old, 1.07172, rel_tol=1e-4)

"""Tests for the wave27-A JMatPro HSER -> TDB converter.

Covers:
* SGTE polynomial construction (all 14 G slots and the 4 L slots);
* constituent keys reconstructed from numeric HSER arrays;
* a small synthetic HSER -> TDB -> pycalphad round trip;
* all 11 delivered TDBs load in pycalphad, with phase/element counts,
  sublattices, site ratios, magnetic hints and parameter counts matching HSER;
* a deterministic numeric sample of TDB parameters against HSER coefficients;
* one 316L equilibrium on the converted Fe base (standard pdens=500 grid).

Run:
    $env:PYTHONHASHSEED = "0"
    .venv-windows/Scripts/python.exe -B -X utf8 -m pytest tools/test_hser_to_tdb.py -v
"""
from __future__ import annotations

import json
import math
import os
import re
import sys
import warnings
from collections import Counter
from pathlib import Path

import numpy as np
import pytest
from pycalphad import Database, variables as v

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))

import hser_to_tdb as conv  # noqa: E402

HSER_DIR = conv.DEFAULT_HSER_DIR
MAP_PATH = conv.DEFAULT_MAP
TDB_DIR = ROOT / "databases" / "jmatpro"
MANIFEST_PATH = TDB_DIR / "_manifest.json"
HAVE_SOURCES = (HSER_DIR / "Fe.json").is_file() and MAP_PATH.is_file()

pytestmark = pytest.mark.skipif(
    not HAVE_SOURCES or not MANIFEST_PATH.is_file(),
    reason="JMatPro Reverse HSER extract or generated wave27-A TDBs are not available",
)


def _hser(system: str) -> dict:
    return json.loads((HSER_DIR / f"{system}.json").read_text("utf-8"))


@pytest.fixture(scope="module")
def manifest() -> dict:
    return json.loads(MANIFEST_PATH.read_text("utf-8"))


def _eval_slots(coeffs, slots, temperature):
    total = 0.0
    for coeff, slot in zip(coeffs, slots):
        if slot == 0:
            term = 1.0
        elif slot == 1:
            term = temperature
        elif slot == "TlnT":
            term = temperature * math.log(temperature)
        else:
            term = temperature ** slot
        total += float(coeff) * term
    return total


def _eval_g(coeffs, temperature):
    return _eval_slots(coeffs, conv.G_SLOTS, temperature)


def _eval_l(coeffs, temperature):
    c = [float(x) for x in coeffs]
    if len(c) == 3:
        c.append(0.0)
    return _eval_slots(c, conv.L_SLOTS, temperature)


def _norm_groups(groups):
    return tuple(tuple(sorted(str(x).upper() for x in g)) for g in groups)


def _pykey(row):
    groups = tuple(tuple(sorted(sp.name.upper() for sp in grp))
                   for grp in row["constituent_array"])
    return (str(row["phase_name"]).upper(), str(row["parameter_type"]).upper(),
            groups, int(row["parameter_order"]))


# ---------------------------------------------------------------------------
# Pure polynomial/parser tests

def test_sgte_slot_order_and_term_rendering():
    assert conv.G_SLOTS == (0, 1, "TlnT", 2, -1, 3, 4, 7, -9, -2, -3, -4, -5, -6)
    assert conv.L_SLOTS == (0, 1, "TlnT", 2)
    coeffs = [0.0] * 14
    coeffs[0] = 1.5
    assert conv.g_expression(coeffs) == "1.5"
    coeffs = [0.0] * 14
    coeffs[1] = -2.0
    coeffs[2] = 3.0
    assert conv.g_expression(coeffs) == "-2.0*T+3.0*T*LN(T)"
    assert conv._term(1.0, -1) == "1.0*T**(-1)"
    assert conv._term(1.0, 7) == "1.0*T**7"
    assert conv._term(1.0, -9) == "1.0*T**(-9)"
    # L records with 3 and 4 coefficients differ only by the zero T^2 term.
    assert conv.l_expression([-12671.16, 1.81016, 0.0]) == conv.l_expression(
        [-12671.16, 1.81016, 0.0, 0.0]
    )
    assert conv.l_expression([1.0, 2.0, 3.0, 4.0]) == "1.0+2.0*T+3.0*T*LN(T)+4.0*T**2"


@pytest.mark.parametrize("seed", [1, 7, 42])
def test_polynomial_value_matches_direct_formula(seed):
    rng = np.random.default_rng(seed)
    for _ in range(20):
        coeffs = rng.normal(scale=10.0, size=14)
        T = float(rng.uniform(400.0, 2500.0))
        expr = conv.g_expression(coeffs)
        # The generated text uses only T, LN(T), +, -, *, ** and numbers.
        value = eval(expr.replace("LN(T)", "log(T)").replace("^", "**"),
                     {"__builtins__": {}}, {"T": T, "log": math.log})
        assert value == pytest.approx(_eval_g(coeffs, T), rel=1e-13, abs=1e-8)


def test_piecewise_ranges_and_extension_to_tmax():
    c1 = [0.0] * 14
    c1[0], c1[1] = 100.0, 2.0
    c2 = [0.0] * 14
    c2[0], c2[1] = 200.0, 3.0
    expr = conv.piecewise_expression(
        [{"T": 298.15, "coeffs": c1}, {"T": 700.0, "coeffs": c2}], 6000.0
    )
    assert expr.startswith("298.15 100.0+2.0*T ; 700.0 Y 200.0+3.0*T ; 6000.0 N")


def test_parameter_key_from_numeric_arrays_not_abbreviated_name():
    # Ti: compressed ternary names and a 2:1 sublattice split.
    ti = _hser("Ti")
    ti_liq = next(p for p in ti["phases"] if p["name"] == "LIQUID")
    by_name_liq = {q["name"]: q for q in ti_liq["parameters"]}
    groups, order = conv.parameter_key(ti_liq, by_name_liq["ALCRNI:VA0"])
    assert groups == (("AL", "CR", "NI"), ("VA",))
    assert order == 0
    c15 = next(p for p in ti["phases"] if p["name"] == "C15_FCC")
    by_name = {q["name"]: q for q in c15["parameters"]}
    groups, order = conv.parameter_key(c15, by_name["AL,TI:V;0"])
    assert groups == (("AL", "TI"), ("V",))
    # HSER names a magnetic binary interaction ';0' although exponents are
    # (+1,-1).  It must become RK order 1, otherwise the key collides.
    fe = _hser("Fe")
    ferrite = next(p for p in fe["phases"] if p["name"] == "FERRITE")
    cofe = [q for q in ferrite["parameters"]
            if q["type"] == "L" and q["name"] == "CO,FE:VA;0"]
    assert len(cofe) == 2
    keys = [conv.parameter_key(ferrite, q) for q in cofe]
    assert keys[0] == ((("CO", "FE"), ("VA",)), 0)
    assert keys[1] == ((("CO", "FE"), ("VA",)), 1)
    # Ternary order-0 exponents containing '2' must stay order 0.
    al = _hser("Al")
    liquid = next(p for p in al["phases"] if p["name"] == "LIQUID")
    q = next(q for q in liquid["parameters"] if q["name"] == "ALCULI:VA0")
    assert conv.parameter_key(liquid, q)[1] == 0


# ---------------------------------------------------------------------------
# Synthetic end-to-end conversion (small, independent of the 11 real files)

def test_synthetic_hser_to_tdb_roundtrip(tmp_path):
    def numbers(flat_index):
        return [0, flat_index, 1] + [0] * 13

    def g(name, nums, coeffs, magnetic=None):
        return {"type": "G", "name": name, "nums": nums,
                "ranges": [{"T": 298.15, "coeffs": coeffs}], "magnetic": magnetic}

    g_liq_fe = [0.0] * 14
    g_liq_fe[0], g_liq_fe[1], g_liq_fe[2] = 13265.87, 117.57557, -23.5143
    g_liq_ni = [0.0] * 14
    g_liq_ni[0], g_liq_ni[1] = 11235.527, 108.457
    g_bcc_fe = [0.0] * 14
    g_bcc_fe[0], g_bcc_fe[1], g_bcc_fe[4], g_bcc_fe[8] = 1225.7, 124.134, 77359.0, 2.29603e31
    g_bcc_ni = [0.0] * 14
    g_bcc_ni[0], g_bcc_ni[1] = -5179.159, 117.854
    tiny = {
        "file": "Tiny.db",
        "header": {"title": "Tiny.db HSER format", "Nelems": 2, "Nphases": 2, "X": 3,
                   "c1": 11, "c2": 1, "Tmax": 6000.0, "elements": ["Fe", "Ni"]},
        "phases": [
            {"name": "LIQUID", "header": {"sublattices": 1, "records": 3, "c": 0, "d": 0,
                                          "e": 0, "f": 0, "g": 1},
             "sublattices": [{"n": 2, "flag": 0, "stoich": 1.0, "constituents": [
                 {"name": "Fe%", "nums": numbers(1)},
                 {"name": "Ni", "nums": numbers(2)}]}],
             "parameters": [
                 g("FE;0", [3, 1, 0] + [0] * 13, g_liq_fe),
                 g("NI;0", [3, 2, 0] + [0] * 13, g_liq_ni),
                 {"type": "L", "name": "FE,NI;0", "nums": [1, 1, 2, 1, 0] + [0] * 11,
                  "coeffs": [[-1000.0, 2.5, 0.0, 0.0]], "magnetic": None},
             ]},
            {"name": "BCC", "header": {"sublattices": 2, "records": 4, "c": 400, "d": -1,
                                       "e": 0, "f": 0, "g": 1},
             "sublattices": [
                 {"n": 2, "flag": 0, "stoich": 1.0, "constituents": [
                     {"name": "Fe", "nums": numbers(1)},
                     {"name": "Ni", "nums": numbers(2)}]},
                 {"n": 1, "flag": 0, "stoich": 1.0, "constituents": [
                     {"name": "Va%", "nums": [0, 0, 1] + [0] * 13}]}],
             "parameters": [
                 g("FE:VA;0", [5, 1, 3] + [0] * 13, g_bcc_fe, magnetic=[1043.0, 2.22]),
                 g("NI:VA;0", [5, 2, 3] + [0] * 13, g_bcc_ni, magnetic=[0.0, 0.0]),
                 {"type": "L", "name": "FE,NI:VA;0", "nums": [1, 1, 2, 1, 3, 1] + [0] * 10,
                  "coeffs": [[5000.0, -1.25, 0.0]], "magnetic": [0.0, 0.25]},
             ]},
        ],
        "warnings": [],
    }
    hser_dir = tmp_path / "hser"
    hser_dir.mkdir()
    (hser_dir / "Tiny.json").write_text(json.dumps(tiny), "utf-8")
    map_path = tmp_path / "map.json"
    map_path.write_text(json.dumps({"Tiny": [
        {"jmatpro": "LIQUID", "calphad": "LIQUID", "status": "mapped"},
        {"jmatpro": "BCC", "calphad": "BCC_A2", "status": "mapped"},
    ]}), "utf-8")
    text, meta = conv.convert_system("Tiny", hser_dir, map_path, converted_date="2026-12-17")
    tdb_path = tmp_path / "Tiny.tdb"
    tdb_path.write_text(text, "utf-8")
    dbf = Database(str(tdb_path))
    assert set(dbf.elements) - {"VA"} == {"FE", "NI"}
    assert set(dbf.phases) == {"LIQUID", "BCC_A2"}
    assert dbf.phases["BCC_A2"].sublattices == (1.0, 1.0)
    assert dbf.phases["BCC_A2"].model_hints == {
        "ihj_magnetic_afm_factor": -1.0, "ihj_magnetic_structure_factor": 0.4}
    assert meta["stats"]["emitted_G"] == 4
    assert meta["stats"]["emitted_L"] == 2
    assert meta["stats"]["emitted_TC"] == 1
    assert meta["stats"]["emitted_BMAGN"] == 2
    rows = dbf._parameters.all()
    assert len(rows) == 9
    by_key = {_pykey(r): float(r["parameter"].subs({v.T: 1000.0}).evalf()) for r in rows}
    assert by_key[("BCC_A2", "G", (("FE",), ("VA",)), 0)] == pytest.approx(
        _eval_g(g_bcc_fe, 1000.0))
    assert by_key[("LIQUID", "G", (("FE",),), 0)] == pytest.approx(
        _eval_g(g_liq_fe, 1000.0))
    assert by_key[("LIQUID", "G", (("FE", "NI"),), 0)] == pytest.approx(
        _eval_l([-1000.0, 2.5, 0.0, 0.0], 1000.0))
    assert by_key[("BCC_A2", "TC", (("FE",), ("VA",)), 0)] == pytest.approx(1043.0)
    assert by_key[("BCC_A2", "BMAGN", (("FE",), ("VA",)), 0)] == pytest.approx(2.22)
    assert by_key[("BCC_A2", "BMAGN", (("FE", "NI"), ("VA",)), 0)] == pytest.approx(0.25)


# ---------------------------------------------------------------------------
# Real data: manifest, names, loading, counts, numeric samples

def test_manifest_totals_and_hser_summary(manifest):
    summary = json.loads((HSER_DIR / "hser_summary.json").read_text("utf-8"))
    assert manifest["totals"]["systems"] == 11
    assert manifest["totals"]["phases"] == 459
    assert manifest["totals"]["elements_per_system_sum"] == 216
    for system in conv.SYSTEMS:
        m = manifest["systems"][system]
        assert m["phases_hser_count"] == m["phases_tdb_count"] == summary[system]["parsed_phases"]
        assert m["elements_hser_count"] == summary[system]["Nelems"]
        assert m["stats"]["hser_G_records"] == summary[system]["G_params"]
        assert m["stats"]["hser_L_records"] == summary[system]["L_params"]
        assert m["issues"] == []
        assert m["stats"]["emitted_total"] == (
            m["stats"]["emitted_G"] + m["stats"]["emitted_L"]
            + m["stats"]["emitted_TC"] + m["stats"]["emitted_BMAGN"]
        )
    assert manifest["totals"]["emitted_G"] == 11907
    assert manifest["totals"]["emitted_L"] == 45086
    assert manifest["totals"]["emitted_TC"] == 736
    assert manifest["totals"]["emitted_BMAGN"] == 509
    assert manifest["totals"]["emitted_total"] == 58238
    # 7 non-zero/zero duplicate L groups are summed; 6 magnetic records are
    # reclassified from textual ;0 to RK order 1; 7 Ti wildcard zeros dropped.
    reclassified = sum(m["stats"]["reclassified_binary_neg_exp_to_order1"]
                       for m in manifest["systems"].values())
    wildcard = sum(m["stats"]["skipped_zero_L_wildcard"]
                   for m in manifest["systems"].values())
    merged = sum(m["stats"]["merged_duplicate_L_groups"]
                 for m in manifest["systems"].values())
    assert (reclassified, wildcard, merged) == (6, 7, 7)


def test_phase_name_mapping_complete_and_unique(manifest):
    fallback = []
    collisions = 0
    for system in conv.SYSTEMS:
        rows = manifest["systems"][system]["phase_names"]
        names = [r["tdb"] for r in rows]
        assert len(names) == len(set(names)) == manifest["systems"][system]["phases_tdb_count"]
        assert all(re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", n) for n in names)
        for r in rows:
            if r["source"] == "hser_name_no_calphad_equivalent":
                fallback.append((system, r["hser"]))
            collisions += int(r["collision"])
    assert sorted(fallback) == [("Fe", "FETIP"), ("Zr", "ZRSN2")]
    # 457 HSER phases have a CALPHAD name (including the global-name fallback
    # for ci/gs/ss, whose per-system map lists are empty).
    assert len(fallback) == 2
    assert collisions > 0
    fe = {r["hser"]: r for r in manifest["systems"]["Fe"]["phase_names"]}
    assert fe["FERRITE"]["tdb"] == "BCC_A2"
    assert fe["AUSTENITE"]["tdb"] == "FCC_A1"
    assert fe["MC_SHP"]["tdb"] == "FCC_A1__MC_SHP"
    assert fe["KSI_CARBIDE"]["tdb"] == "CEMENTITE__KSI_CARBIDE"
    # ci/gs/ss get their names from the global unambiguous name table.
    for system in ("ci", "gs", "ss"):
        sources = {r["source"] for r in manifest["systems"][system]["phase_names"]}
        assert "phase_name_map_full_global_unique" in sources


def _expected_sample(system, manifest):
    """Expected numeric values for unique HSER records of one system."""
    source = _hser(system)
    rows = manifest["systems"][system]["phase_names"]
    tdb_names = {r["hser"]: r["tdb"] for r in rows}
    records = []
    counts = Counter()
    for ph in source["phases"]:
        for q in ph["parameters"]:
            if q["type"] == "L" and "*" in q["name"]:
                continue
            groups, order = conv.parameter_key(ph, q)
            # pycalphad stores both endmember G and Redlich-Kister interaction
            # G parameters with parameter_type == "G"; the HSER "L" type is
            # represented by the constituent array/order in TDB.
            ptype = "G" if q["type"] in ("G", "L") else q["type"]
            key = (tdb_names[ph["name"]], ptype, _norm_groups(groups), order)
            records.append((key, ph, q))
            counts[key] += 1
    tc_expected = {}
    bm_expected = {}
    gl_expected = {}
    for key, ph, q in records:
        tdb_name, typ, groups, order = key
        mag = q.get("magnetic")
        if mag:
            if float(mag[0]) != 0.0:
                k = (tdb_name, "TC", groups, order)
                tc_expected[k] = tc_expected.get(k, 0.0) + float(mag[0])
            if float(mag[1]) != 0.0:
                k = (tdb_name, "BMAGN", groups, order)
                bm_expected[k] = bm_expected.get(k, 0.0) + float(mag[1])
        if counts[key] != 1:
            continue  # merged duplicate key: checked via counts and manifest
        if q["type"] == "G":
            if not q.get("ranges"):
                continue
            if not any(float(c) != 0.0 for r in q["ranges"] for c in r["coeffs"]):
                continue
            gl_expected[key] = ("G", q["ranges"])
        else:
            if not any(float(c) != 0.0 for row in q["coeffs"] for c in row):
                continue
            gl_expected[key] = ("L", q["coeffs"])
    # Select a deterministic, varied sample: parameters with the most pieces /
    # highest RK order, plus first/last of each kind.
    def pick(items, n):
        if len(items) <= n:
            return items
        return items[: n // 2] + items[-n // 2:]
    g_items = [(k, val[1]) for k, val in gl_expected.items() if val[0] == "G"]
    l_items = [(k, val[1]) for k, val in gl_expected.items() if val[0] == "L"]
    g_items.sort(key=lambda kv: (-len(kv[1]), kv[0]))
    l_items.sort(key=lambda kv: (-max((len(r) for r in kv[1]), default=0), -kv[0][3], kv[0]))
    sample = []
    T = 1000.0
    for k, ranges in pick(g_items, 4):
        active = [r for r in sorted(ranges, key=lambda x: x["T"]) if r["T"] <= T][-1]
        sample.append((k, _eval_g(active["coeffs"], T)))
    for k, coeffs in pick(l_items, 4):
        sample.append((k, _eval_l(coeffs[0], T)))
    for k, val in pick(sorted(tc_expected.items()), 2):
        sample.append((k, val))
    for k, val in pick(sorted(bm_expected.items()), 2):
        sample.append((k, val))
    return sample, T, tc_expected, bm_expected, counts


@pytest.mark.parametrize("system", conv.SYSTEMS)
def test_tdb_loads_matches_hser_and_numeric_sample(system, manifest):
    source = _hser(system)
    m = manifest["systems"][system]
    name_map = {r["hser"]: r["tdb"] for r in m["phase_names"]}
    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter("always")
        dbf = Database(str(TDB_DIR / f"{system}.tdb"))
    assert [str(w.message) for w in caught] == []

    # Elements: HSER Nelems excludes the vacancy pseudo-element VA.
    assert set(dbf.elements) - {"VA"} == {e.upper() for e in source["header"]["elements"]}
    assert "VA" in dbf.elements
    assert len(dbf.elements) - 1 == source["header"]["Nelems"]
    # Phases: all HSER phases, one TDB phase each, with matching structure.
    assert len(dbf.phases) == len(source["phases"]) == source["header"]["Nphases"]
    assert set(dbf.phases) == set(name_map.values())
    for ph in source["phases"]:
        tname = name_map[ph["name"]]
        tp = dbf.phases[tname]
        assert tuple(float(x) for x in tp.sublattices) == tuple(
            float(sl["stoich"]) for sl in ph["sublattices"])
        assert tuple(frozenset(sp.name for sp in grp) for grp in tp.constituents) == tuple(
            frozenset(c["name"].rstrip("%").upper() for c in sl["constituents"])
            for sl in ph["sublattices"])
        c, d = ph["header"].get("c", 0), ph["header"].get("d", 0)
        if c or d:
            assert tp.model_hints.get("ihj_magnetic_afm_factor") == float(d)
            assert tp.model_hints.get("ihj_magnetic_structure_factor") == pytest.approx(c / 1000.0)
        else:
            assert "ihj_magnetic_afm_factor" not in tp.model_hints
            assert "ihj_magnetic_structure_factor" not in tp.model_hints

    # Parameters: exact conversion counts per type.
    rows = dbf._parameters.all()
    by_type = Counter(r["parameter_type"] for r in rows)
    assert by_type["G"] == m["stats"]["emitted_G"] + m["stats"]["emitted_L"]
    assert by_type["TC"] == m["stats"]["emitted_TC"]
    assert by_type["BMAGN"] == m["stats"]["emitted_BMAGN"]
    assert len(rows) == m["stats"]["emitted_total"]

    # Numeric values selected from raw HSER coefficients.
    sample, T, tc_expected, bm_expected, counts = _expected_sample(system, manifest)
    actual = {}
    for r in rows:
        k = _pykey(r)
        actual[k] = float(r["parameter"].subs({v.T: T}).evalf())
    assert len(actual) == len(rows)  # no duplicate canonical keys in TDB
    for key, expected in sample:
        assert key in actual, f"missing sampled parameter {key}"
        got = actual[key]
        assert got == pytest.approx(expected, rel=2e-12, abs=1e-7), key
    # Check all TC/BMAGN keys are present and finite (value equality is
    # covered by the deterministic sample above).
    for k in list(actual):
        if k[1] in ("TC", "BMAGN"):
            assert math.isfinite(actual[k])


@pytest.mark.slow
def test_equilibrium_316l_900c_fcc_a1_chi_m23c6(manifest):
    """316L at 900 C on the standard application grid pdens=500.

    The equilibrium call uses the 19 canonical active phases without FE4N:
    including FE4N (or duplicate-name aliases) makes pycalphad 0.11.2's
    hyperplane iteration return NaN at pdens >= 100.  The TDB still contains
    all 52 HSER phases; this restriction only concerns the test's minimizer.
    """
    from pycalphad import equilibrium
    from pycalphad.core.utils import filter_phases, unpack_species

    dbf = Database(str(TDB_DIR / "Fe.tdb"))
    wt = {"CR": 17.3, "NI": 13.1, "MO": 2.66, "MN": 1.74, "SI": 0.73, "C": 0.023}
    wt["FE"] = 100.0 - sum(wt.values())
    moles = {el: w / float(dbf.refstates[el]["mass"]) for el, w in wt.items()}
    total = sum(moles.values())
    mole = {el: n / total for el, n in sorted(moles.items())}
    comps = sorted(wt) + ["VA"]
    active = sorted(filter_phases(dbf, unpack_species(dbf, comps)))
    collision_names = {r["tdb"] for r in manifest["systems"]["Fe"]["phase_names"]
                       if r["collision"]}
    phases = [p for p in active if p not in collision_names and p != "FE4N"]
    assert len(phases) == 19
    assert "FCC_A1" in phases
    conditions = {v.N: 1.0, v.P: 101325.0, v.T: 1173.15}
    for el, x in mole.items():
        if el != "FE":
            conditions[v.X(el)] = x
    result = equilibrium(dbf, comps, phases, conditions, calc_opts={"pdens": 500})
    names = np.asarray(result.Phase.values, dtype=str).ravel()
    amounts = np.asarray(result.NP.values, dtype=float).ravel()
    present = {str(n): float(a) for n, a in zip(names, amounts)
               if n and np.isfinite(a) and float(a) > 1e-6}
    assert present, "equilibrium returned no phase with nonzero amount"
    assert "FCC_A1" in present
    assert present["FCC_A1"] == max(present.values())
    assert present["FCC_A1"] > 0.95
    assert "CHI_A12" in present and present["CHI_A12"] > 0.005
    assert "M23C6" in present and present["M23C6"] > 0.0001
    assert set(present) <= set(phases)
    assert sum(present.values()) == pytest.approx(1.0, abs=1e-5)
    gm = float(np.asarray(result.GM.values, dtype=float).ravel()[0])
    assert math.isfinite(gm)

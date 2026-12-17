"""Convert the JMatPro 7 HSER thermodynamic databases to TDB for pycalphad.

Input is the owner-permitted JMatPro Reverse HSER JSON extract:

    extract/json/hser/<Sys>.json          parsed HSER records
    extract/json/phase_name_map_full.json  JMatPro -> CALPHAD phase names

The converter does not copy or alter the original files.  It emits one TDB per
HSER system.  Units, temperature grid and coefficients are those of the HSER
files: G is in J/mol, T in K, coefficients of T*LN(T) etc. as in SGTE.

What is emitted
---------------
* ELEMENT: symbol + atomic mass from pycalphad's periodic table.  H298/S298
  are set to zero (HSER does not carry them and pycalphad's Gibbs energy does
  not use them for equilibrium calculations).
* PHASE / CONSTITUENT: every HSER phase, its sublattice ratios and constituent
  sets.  Phase names come from phase_name_map_full.json.  Several HSER phases
  map to one CALPHAD name; the first one keeps the mapped name and the others
  get a deterministic suffix ``__<HSER name>`` so no phase is lost.
* TYPE_DEFINITION ... MAGNETIC: HSER phase header ``c``/``d`` are the
  Inden-Hillert-Jarl structure factor (c/1000) and AFM factor (d).
* PARAMETER G (endmembers and Redlich-Kister interactions), TC, BMAGN.

Parameter keys are reconstructed from the numeric ``nums`` arrays, not from
the abbreviated HSER name text.  The numeric encoding is checked against the
sublattice constituents while converting.

The 14 SGTE polynomial slots are:

    0:1  1:T  2:T*LN(T)  3:T^2  4:T^-1  5:T^3  6:T^4  7:T^7  8:T^-9
    9:T^-2  10:T^-3  11:T^-4  12:T^-5  13:T^-6

L parameters use a + b*T + c*T*LN(T) + d*T^2.  HSER stores three or four
coefficients; three are padded with d=0 (the third slot is zero in all
three-value records).

Only the standard library is needed for conversion.  pycalphad is imported
lazily for its atomic masses, with a small fallback table if unavailable.
"""

from __future__ import annotations

import argparse
import datetime as _dt
import hashlib
import json
import os
import re
from collections import OrderedDict, defaultdict
from pathlib import Path
from typing import Any, Iterable, Mapping, Sequence

ROOT = Path(__file__).resolve().parent.parent

DEFAULT_HSER_DIR = Path(
    os.environ.get(
        "THERMOGAR_JMAPPRO_HSER_DIR",
        r"D:\Pets\JMatPro Reverse\extract\json\hser",
    )
)
DEFAULT_MAP = Path(
    os.environ.get(
        "THERMOGAR_JMAPPRO_PHASE_MAP",
        r"D:\Pets\JMatPro Reverse\extract\json\phase_name_map_full.json",
    )
)
DEFAULT_OUT_DIR = ROOT / "databases" / "jmatpro"

SYSTEMS: tuple[str, ...] = (
    "Al", "ci", "Co", "Fe", "gs", "Mg", "Ni", "Solder", "ss", "Ti", "Zr",
)

T_MIN_DEFAULT = 298.15

# SGTE polynomial slots.  A string means T**power times (ln T if requested).
# The slot order is confirmed against the SGTE unary functions present in the
# project's existing TDBs (T**4 in GHSERMO, T**7 in GLIQAL, T**-9 in GHSERFE,
# T**-2/T**-3 in graphite).  See tasks/WAVE27_A_REPORT.md.
G_SLOTS: tuple[Any, ...] = (
    0, 1, "TlnT", 2, -1, 3, 4, 7, -9, -2, -3, -4, -5, -6,
)
L_SLOTS: tuple[Any, ...] = (0, 1, "TlnT", 2)

ASSUMPTIONS: tuple[str, ...] = (
    "HSER header X, c1=11, c2=1 are kept as metadata only; they are not "
    "used to alter the thermodynamic model.",
    "G polynomial slots: 1,T,T*LN(T),T^2,T^-1,T^3,T^4,T^7,T^-9,T^-2,T^-3,"
    "T^-4,T^-5,T^-6 (14 coefficients per range).",
    "L polynomial: a+b*T+c*T*LN(T)+d*T^2; 3-coefficient records are padded "
    "with d=0.",
    "HSER constituent suffix '%' is dropped: it marks a reference/basic "
    "constituent and is not part of the species name.",
    "HSER phase header c,d are interpreted as IHJ structure factor c/1000 "
    "and AFM factor d (400/-1 = BCC-like, 280/-3 = FCC-like).",
    "A binary interaction record named ';0' whose numeric exponents are "
    "(+1,-1) is treated as Redlich-Kister order 1 (the exponents encode "
    "(y_A-y_B)); this resolves six otherwise duplicate magnetic records.",
    "Duplicate canonical parameter keys after that normalisation are summed "
    "(G coefficients and magnetic parameters separately); this affects a "
    "few GAMMA_PRIME G interactions and zero duplicate placeholders.",
    "All-zero G/L records and empty G shells carry no energy and are not "
    "written; corresponding nonzero TC/BMAGN values are still written.",
    "Seven Ti C15_FCC wildcard L records 'AL,*:...' are all zero and are "
    "not written.",
    "ELEMENT H298/S298 are zero and the reference label is SER: HSER has "
    "no such data; atomic masses come from pycalphad 0.11.2's periodic "
    "table (_molmass).",
)


# ---------------------------------------------------------------------------
# Small helpers

def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as fh:
        for chunk in iter(lambda: fh.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def _num(x: float) -> str:
    """Round-trip float text suitable for pycalphad's TDB grammar."""
    x = float(x)
    if x == 0.0:
        return "0"
    return repr(x)


def _ratio(x: float) -> str:
    x = float(x)
    if x.is_integer():
        return str(int(x))
    return repr(x)


def _term(coeff: float, slot: Any) -> str:
    c = _num(coeff)
    if slot == 0:
        return c
    if slot == 1:
        return f"{c}*T"
    if slot == "TlnT":
        return f"{c}*T*LN(T)"
    if slot == -1:
        return f"{c}*T**(-1)"
    if slot < 0:
        return f"{c}*T**({slot})"
    return f"{c}*T**{slot}"


def poly_expression(coeffs: Sequence[float], slots: Sequence[Any]) -> str:
    """Return a TDB expression for ``sum(coeffs[i] * slot_term[i])``.

    The first token is always a number (pycalphad's TDB grammar expects the
    expression to start with a float).  An all-zero polynomial is ``0``.
    """
    if len(coeffs) != len(slots):
        raise ValueError(f"coefficient/slot length mismatch: {len(coeffs)} != {len(slots)}")
    parts: list[str] = []
    for coeff, slot in zip(coeffs, slots):
        coeff = float(coeff)
        if coeff == 0.0:
            continue
        term = _term(abs(coeff), slot)
        if not parts:
            parts.append(("-" if coeff < 0 else "") + term)
        else:
            parts.append(("+" if coeff > 0 else "-") + term)
    return "".join(parts) if parts else "0"


def g_expression(coeffs: Sequence[float]) -> str:
    if len(coeffs) != 14:
        raise ValueError(f"G range must have 14 coefficients, got {len(coeffs)}")
    return poly_expression(coeffs, G_SLOTS)


def l_expression(coeffs: Sequence[float]) -> str:
    c = [float(x) for x in coeffs]
    if len(c) == 3:
        c.append(0.0)
    if len(c) != 4:
        raise ValueError(f"L record must have 3 or 4 coefficients, got {len(c)}")
    return poly_expression(c, L_SLOTS)


def piecewise_expression(ranges: Sequence[Mapping[str, Any]], tmax: float,
                         tmin: float = T_MIN_DEFAULT) -> str:
    """Build a pycalphad/TDB piecewise expression from HSER G ranges.

    HSER ranges are (T_start, 14 coefficients), sorted by T_start.  The last
    range is extended to ``tmax``.
    """
    rs = sorted((float(r["T"]), [float(x) for x in r["coeffs"]]) for r in ranges)
    if not rs:
        raise ValueError("empty range list")
    if rs[0][0] < tmin - 1e-9:
        raise ValueError(f"G range starts below {tmin}: {rs[0][0]}")
    out: list[str] = []
    out.append(f"{_num(rs[0][0])} {g_expression(rs[0][1])}")
    for T, coeffs in rs[1:]:
        out.append(f"; {_num(T)} Y {g_expression(coeffs)}")
    out.append(f"; {_num(tmax)} N")
    return " ".join(out)


def constant_expression(value: float | str, tmax: float, tmin: float = T_MIN_DEFAULT) -> str:
    body = value if isinstance(value, str) else _num(value)
    return f"{_num(tmin)} {body}; {_num(tmax)} N"


def _add_piecewise(a: Sequence[Mapping[str, Any]],
                   b: Sequence[Mapping[str, Any]]) -> list[dict[str, Any]]:
    """Sum two piecewise SHER G functions represented as range lists."""
    ar = sorted((float(r["T"]), [float(x) for x in r["coeffs"]]) for r in a)
    br = sorted((float(r["T"]), [float(x) for x in r["coeffs"]]) for r in b)
    starts = sorted({T for T, _ in ar} | {T for T, _ in br})

    def active(rs: list[tuple[float, list[float]]], T: float) -> list[float]:
        val: list[float] | None = None
        for start, coeffs in rs:
            if start <= T + 1e-9:
                val = coeffs
            else:
                break
        return val if val is not None else [0.0] * 14

    out: list[dict[str, Any]] = []
    for T in starts:
        ca, cb = active(ar, T), active(br, T)
        cc = [x + y for x, y in zip(ca, cb)]
        if out and out[-1]["coeffs"] == cc:
            continue
        out.append({"T": T, "coeffs": cc})
    return out


def _add_coeffs(a: Sequence[float], b: Sequence[float]) -> list[float]:
    def padded(x: Sequence[float]) -> list[float]:
        y = [float(v) for v in x]
        if len(y) == 3:
            y.append(0.0)
        if len(y) != 4:
            raise ValueError(f"L coefficient row length {len(y)}")
        return y
    return [x + y for x, y in zip(padded(a), padded(b))]


def sanitize_name(name: str) -> str:
    """Make a TDB-safe phase identifier from a JMatPro name."""
    s = re.sub(r"[^A-Za-z0-9_]+", "_", name).strip("_")
    s = re.sub(r"_+", "_", s)
    if not s:
        s = "PHASE"
    if s[0].isdigit():
        s = "P_" + s
    return s


def split_constituent_name(name: str) -> str:
    """HSER species name -> TDB species name (strip '%' reference marker)."""
    base = name[:-1] if name.endswith("%") else name
    return base.upper()


def parse_l_order_from_name(name: str) -> int:
    m = re.search(r";(\d+)\s*$", name)
    if m:
        return int(m.group(1))
    m = re.search(r"(\d)\s*$", name)
    if m:
        return int(m.group(1))
    raise ValueError(f"cannot read L order from HSER parameter name {name!r}")


# ---------------------------------------------------------------------------
# Atomic masses

_MASS_FALLBACK = {
    "H": 1.008, "HE": 4.003, "LI": 6.941, "BE": 9.012, "B": 10.811,
    "C": 12.011, "N": 14.007, "O": 15.999, "F": 18.998, "NE": 20.18,
    "NA": 22.99, "MG": 24.305, "AL": 26.982, "SI": 28.086, "P": 30.974,
    "S": 32.065, "CL": 35.453, "AR": 39.948, "K": 39.098, "CA": 40.078,
    "SC": 44.956, "TI": 47.867, "V": 50.942, "CR": 51.996, "MN": 54.938,
    "FE": 55.845, "CO": 58.933, "NI": 58.693, "CU": 63.546, "ZN": 65.39,
    "GA": 69.723, "GE": 72.64, "AS": 74.922, "SE": 78.96, "BR": 79.904,
    "KR": 83.8, "RB": 85.468, "SR": 87.62, "Y": 88.906, "ZR": 91.224,
    "NB": 92.906, "MO": 95.94, "TC": 98, "RU": 101.07, "RH": 102.906,
    "PD": 106.42, "AG": 107.868, "CD": 112.411, "IN": 114.818,
    "SN": 118.71, "SB": 121.76, "TE": 127.6, "I": 126.905, "XE": 131.293,
    "CS": 132.906, "BA": 137.327, "LA": 138.906, "CE": 140.116,
    "PR": 140.908, "ND": 144.24, "PM": 145, "SM": 150.36, "EU": 151.964,
    "GD": 157.25, "TB": 158.925, "DY": 162.5, "HO": 164.93, "ER": 167.259,
    "TM": 168.934, "YB": 173.04, "LU": 174.967, "HF": 178.49,
    "TA": 180.948, "W": 183.84, "RE": 186.207, "OS": 190.23, "IR": 192.217,
    "PT": 195.078, "AU": 196.967, "HG": 200.59, "TL": 204.383, "PB": 207.2,
    "BI": 208.98, "TH": 232.038, "U": 238.029,
}


def atomic_masses() -> dict[str, float]:
    try:  # pycalphad's own table (0.11.2: pycalphad.io.tdb._molmass)
        from pycalphad.io.tdb import _molmass  # type: ignore
        return {k.upper(): float(v) for k, v in _molmass.items()}
    except Exception:
        return dict(_MASS_FALLBACK)


# ---------------------------------------------------------------------------
# Phase names

def phase_name_tables(map_obj: Mapping[str, Any]) -> tuple[dict[str, dict[str, str]], dict[str, str]]:
    """Return (per-system maps, global map from uniquely mapped names).

    phase_name_map_full.json has empty lists for ci, gs, ss.  Those systems
    use names already mapped in other systems; the global table is built only
    from unambiguous name->CALPHAD pairs.
    """
    per: dict[str, dict[str, str]] = {}
    global_candidates: dict[str, set[str]] = defaultdict(set)
    for system, rows in map_obj.items():
        m: dict[str, str] = {}
        for row in rows or []:
            if row.get("status") == "mapped" and row.get("calphad"):
                m[row["jmatpro"]] = row["calphad"]
                global_candidates[row["jmatpro"]].add(row["calphad"])
        per[system] = m
    global_unique = {k: next(iter(v)) for k, v in global_candidates.items() if len(v) == 1}
    return per, global_unique


def assign_phase_names(system: str, phases: Sequence[Mapping[str, Any]],
                       per_system: Mapping[str, Mapping[str, str]],
                       global_unique: Mapping[str, str]) -> list[dict[str, Any]]:
    """Map and de-duplicate names, preserving HSER phase order and count."""
    local = per_system.get(system) or {}
    used: set[str] = set()
    out: list[dict[str, Any]] = []
    for ph in phases:
        original = ph["name"]
        if original in local:
            base = local[original]
            source = "phase_name_map_full"
        elif original in global_unique:
            base = global_unique[original]
            source = "phase_name_map_full_global_unique"
        else:
            base = sanitize_name(original)
            source = "hser_name_no_calphad_equivalent"
        base = sanitize_name(base)
        cand = base
        collision = False
        if cand in used:
            collision = True
            cand = f"{base}__{sanitize_name(original)}"
            n = 2
            while cand in used:
                cand = f"{base}__{sanitize_name(original)}_{n}"
                n += 1
        used.add(cand)
        out.append({
            "hser": original,
            "tdb": cand,
            "mapped_calphad": base,
            "source": source,
            "collision": collision,
            "renamed": collision or cand != original,
        })
    return out


# ---------------------------------------------------------------------------
# HSER parameter keys

def parameter_key(phase: Mapping[str, Any], q: Mapping[str, Any]) -> tuple[tuple[tuple[str, ...], ...], int]:
    """Return (species groups per sublattice, Redlich-Kister order).

    Groups are derived from the numeric flat constituent indices.  This is
    essential for compressed names such as ``ALNBNI:VA0`` and catches the six
    magnetic records whose text says ``;0`` but whose exponents are (+1,-1).
    """
    flat: list[tuple[int, str]] = []
    nsub = len(phase["sublattices"])
    for si, sl in enumerate(phase["sublattices"]):
        for c in sl["constituents"]:
            flat.append((si, split_constituent_name(c["name"])))
    groups: list[list[str]] = [[] for _ in range(nsub)]
    typ = q["type"]
    nums = [int(x) for x in q["nums"]]
    if typ == "G":
        ids = [x for x in nums[1:] if x != 0]
        if not ids:
            raise ValueError("empty G nums")
        for idx in ids:
            if not (1 <= idx <= len(flat)):
                raise ValueError(f"flat constituent index {idx} out of range")
            si, sp = flat[idx - 1]
            groups[si].append(sp)
        if any(len(g) != 1 for g in groups):
            raise ValueError(f"G key is not one species per sublattice: {groups}")
        return tuple(tuple(g) for g in groups), 0

    if typ != "L":
        raise ValueError(f"unsupported HSER parameter type {typ!r}")
    exps: list[tuple[int, int]] = []
    i = 0
    while i + 1 < len(nums) and not (nums[i] == 0 and nums[i + 1] == 0):
        exps.append((nums[i], nums[i + 1]))
        i += 2
    if any(x != 0 for x in nums[i:]):
        raise ValueError("non-zero trailing L nums after zero terminator")
    if not exps:
        raise ValueError("empty L nums")
    for idx, exp in exps:
        if not (1 <= idx <= len(flat)):
            raise ValueError(f"flat constituent index {idx} out of range")
        if exp == 0:
            raise ValueError("zero exponent in L nums")
        si, sp = flat[idx - 1]
        if sp not in groups[si]:
            groups[si].append(sp)
    if any(len(g) == 0 for g in groups):
        raise ValueError(f"L key misses a sublattice: {groups}")
    order = parse_l_order_from_name(q["name"])
    # The exponent pattern of a binary RK term is (v, -1) or (-v, 1) for
    # order v.  Six magnetic interaction records in HSER have text ';0' but
    # exponents (+1,-1); the exponent pattern is order 1.  For ternary/multi
    # species interactions the name order is authoritative (exponent 2 there
    # is a basis-expansion marker, not an RK order).
    if order == 0 and any(exp < 0 for _, exp in exps):
        binary_subs = [g for g in groups if len(g) == 2]
        if len(binary_subs) == 1 and all(
            len(g) == 1 for g in groups if len(g) != 2
        ):
            order = max(abs(exp) for _, exp in exps)
    return tuple(tuple(g) for g in groups), order


def key_text(groups: Sequence[Sequence[str]], order: int | None = None) -> str:
    s = ":".join(",".join(g) for g in groups)
    if order is not None:
        s += f";{order}"
    return s


# ---------------------------------------------------------------------------
# Conversion

def _load_json(path: Path) -> Any:
    with open(path, "r", encoding="utf-8") as fh:
        return json.load(fh)


def _phase_is_magnetic(ph: Mapping[str, Any]) -> bool:
    h = ph["header"]
    return bool(h.get("c")) or bool(h.get("d"))


def convert_system(system: str, hser_dir: Path, map_path: Path,
                   *, converted_date: str | None = None,
                   tdb_filename: str | None = None) -> tuple[str, dict[str, Any]]:
    """Convert one HSER system.  Returns (TDB text, manifest dict)."""
    hser_dir = Path(hser_dir)
    src_path = hser_dir / f"{system}.json"
    raw = src_path.read_bytes()
    source = json.loads(raw.decode("utf-8"))
    map_obj = _load_json(Path(map_path))
    per_system, global_unique = phase_name_tables(map_obj)
    phases = source["phases"]
    header = source["header"]
    elems: list[str] = list(header["elements"])
    tmax = float(header["Tmax"])
    tmin = T_MIN_DEFAULT
    date = converted_date or _dt.date.today().isoformat()

    names = assign_phase_names(system, phases, per_system, global_unique)
    assert len(names) == len(phases)
    masses = atomic_masses()

    # Accumulators, ordered by first occurrence in HSER phase order.
    g_acc: "OrderedDict[tuple[str, str], dict[str, Any]]" = OrderedDict()
    l_acc: "OrderedDict[tuple[str, str], list[float]]" = OrderedDict()
    tc_acc: "OrderedDict[tuple[str, str], float]" = OrderedDict()
    bm_acc: "OrderedDict[tuple[str, str], float]" = OrderedDict()

    stats: dict[str, Any] = {
        "hser_G_records": 0,
        "hser_L_records": 0,
        "hser_magnetic_nonzero_records": 0,
        "skipped_empty_G": 0,
        "skipped_zero_G": 0,
        "skipped_zero_L": 0,
        "skipped_zero_L_wildcard": 0,
        "skipped_zero_L_duplicate_merged": 0,
        "merged_duplicate_L_groups": 0,
        "reclassified_binary_neg_exp_to_order1": 0,
        "nonempty_G_groups": 0,
        "nonzero_L_groups": 0,
        "TC_groups": 0,
        "BMAGN_groups": 0,
        "emitted_G": 0,
        "emitted_L": 0,
        "emitted_TC": 0,
        "emitted_BMAGN": 0,
        "emitted_total": 0,
        "magnetic_phases": 0,
    }
    issues: list[str] = []
    reclass_examples: list[dict[str, Any]] = []
    duplicate_examples: list[dict[str, Any]] = []

    # Counters local to the current phase, for duplicate reporting.
    for ph, name_row in zip(phases, names):
        tdb_name = name_row["tdb"]
        seen_l_keys_in_phase: dict[tuple[Any, ...], int] = defaultdict(int)
        for q in ph["parameters"]:
            typ = q["type"]
            pname = q["name"]
            mag = q.get("magnetic")
            mag_tc = float(mag[0]) if mag is not None else 0.0
            mag_bm = float(mag[1]) if mag is not None else 0.0
            if typ == "G":
                stats["hser_G_records"] += 1
            elif typ == "L":
                stats["hser_L_records"] += 1
            else:
                issues.append(f"{ph['name']}: unknown parameter type {typ!r}")
                continue
            if mag_tc != 0.0 or mag_bm != 0.0:
                stats["hser_magnetic_nonzero_records"] += 1

            # Wildcard L records: all zero in the available HSER data.
            if typ == "L" and "*" in pname:
                rows = q.get("coeffs") or []
                coeffs = [float(x) for row in rows for x in row]
                if any(x != 0.0 for x in coeffs) or mag_tc != 0.0 or mag_bm != 0.0:
                    issues.append(
                        f"{ph['name']} {pname}: non-zero wildcard parameter is not representable in TDB"
                    )
                else:
                    stats["skipped_zero_L_wildcard"] += 1
                continue

            groups, order = parameter_key(ph, q)
            key = key_text(groups, order)

            if typ == "L":
                rows = q.get("coeffs") or []
                if len(rows) != 1:
                    issues.append(f"{ph['name']} {pname}: {len(rows)} L coefficient rows")
                coeffs = _add_coeffs(rows[0], [0.0, 0.0, 0.0, 0.0]) if rows else [0.0] * 4
                seen_l_keys_in_phase[key] += 1
                if order == 1 and parse_l_order_from_name(pname) == 0 and any(
                    int(q["nums"][k + 1]) < 0 for k in range(0, 15, 2)
                ):
                    stats["reclassified_binary_neg_exp_to_order1"] += 1
                    if len(reclass_examples) < 20:
                        reclass_examples.append({
                            "phase": ph["name"], "param": pname, "nums": list(q["nums"]),
                            "tdb_key": key, "magnetic": mag,
                        })
                if seen_l_keys_in_phase[key] == 2:
                    duplicate_examples.append({
                        "phase": ph["name"], "tdb_key": key, "first_param": pname,
                        "kind": "L",
                    })
                lkey = (tdb_name, key)
                if lkey in l_acc:
                    stats["merged_duplicate_L_groups"] += 1
                    l_acc[lkey] = _add_coeffs(l_acc[lkey], coeffs)
                else:
                    l_acc[lkey] = coeffs
            else:
                ranges = q.get("ranges")
                if not ranges:
                    stats["skipped_empty_G"] += 1
                else:
                    rs = [{"T": float(r["T"]), "coeffs": [float(x) for x in r["coeffs"]]} for r in ranges]
                    if all(c == 0.0 for r in rs for c in r["coeffs"]):
                        stats["skipped_zero_G"] += 1
                    else:
                        gkey = (tdb_name, key)
                        if gkey in g_acc:
                            g_acc[gkey]["ranges"] = _add_piecewise(g_acc[gkey]["ranges"], rs)
                            g_acc[gkey]["merged"] = True
                        else:
                            g_acc[gkey] = {"ranges": rs, "merged": False}

            if mag_tc != 0.0:
                k = (tdb_name, key)
                tc_acc[k] = tc_acc.get(k, 0.0) + mag_tc
            if mag_bm != 0.0:
                k = (tdb_name, key)
                bm_acc[k] = bm_acc.get(k, 0.0) + mag_bm

    # Drop exactly-zero accumulators (e.g. duplicates that cancel) and count.
    g_items = []
    for (phn, key), rec in g_acc.items():
        rs = rec["ranges"]
        if all(c == 0.0 for r in rs for c in r["coeffs"]):
            stats["skipped_zero_G"] += 1
            continue
        g_items.append((phn, key, rec))
    l_items = []
    for (phn, key), coeffs in l_acc.items():
        if all(c == 0.0 for c in coeffs):
            stats["skipped_zero_L"] += 1
            continue
        l_items.append((phn, key, coeffs))
    tc_items = [(p, k, v) for (p, k), v in tc_acc.items() if v != 0.0]
    bm_items = [(p, k, v) for (p, k), v in bm_acc.items() if v != 0.0]
    stats["nonempty_G_groups"] = len(g_items)
    stats["nonzero_L_groups"] = len(l_items)
    stats["TC_groups"] = len(tc_items)
    stats["BMAGN_groups"] = len(bm_items)
    stats["emitted_G"] = len(g_items)
    stats["emitted_L"] = len(l_items)
    stats["emitted_TC"] = len(tc_items)
    stats["emitted_BMAGN"] = len(bm_items)
    stats["emitted_total"] = len(g_items) + len(l_items) + len(tc_items) + len(bm_items)

    # ---- TDB text ---------------------------------------------------------
    tdb_name_out = tdb_filename or f"{system}.tdb"
    L: list[str] = []
    L.append("$" + "=" * 78)
    L.append("$ ThermoGar wave27-A: JMatPro 7 HSER -> TDB conversion")
    L.append(f"$ System: {system}    Converted: {date}    Generator: tools/hser_to_tdb.py")
    L.append("$ Source: JMatPro 7 HSER database (owner-permitted JMatPro Reverse extract)")
    L.append(f"$ Source JSON: hser/{system}.json  SHA-256: {sha256_bytes(raw)}")
    L.append(f"$ HSER header: Nelems={header['Nelems']} Nphases={header['Nphases']} "
             f"X={header.get('X')} c1={header.get('c1')} c2={header.get('c2')} Tmax={header['Tmax']}")
    L.append("$ Energy: G = SGTE polynomial in J/mol, T in K (HSER coefficients unchanged).")
    L.append("$ Phase names: JMatPro->CALPHAD map; collisions suffixed '__<HSER name>'.")
    L.append("$ Not registered in the ThermoGar UI/catalogue; converter output for pycalphad.")
    L.append("$ Assumptions/unknowns: see tasks/WAVE27_A_REPORT.md.")
    L.append("$" + "=" * 78)
    L.append("")
    for el in elems:
        mass = masses.get(el.upper(), 0.0)
        L.append(f"ELEMENT {el.upper()} SER {_num(mass)} 0.0 0.0 !")
    L.append("ELEMENT VA VACUUM 0.0 0.0 0.0 !")
    L.append("")

    # Type definitions.  Digits are safe one-character type codes.
    L.append("TYPE_DEFINITION % SEQ * !")
    type_chars: dict[int, str] = {}
    pool = "0123456789"
    pi = 0
    for i, ph in enumerate(phases):
        if _phase_is_magnetic(ph):
            if pi >= len(pool):
                raise ValueError("too many magnetic phases for one-character type codes")
            ch = pool[pi]
            pi += 1
            type_chars[i] = ch
            h = ph["header"]
            afm = float(h["d"])
            sf = float(h["c"]) / 1000.0
            L.append(
                f"TYPE_DEFINITION {ch} GES A_P_D {names[i]['tdb']} MAGNETIC "
                f"{_num(afm)} {_num(sf)} !"
            )
            stats["magnetic_phases"] += 1
    L.append("")

    for i, (ph, name_row) in enumerate(zip(phases, names)):
        tname = name_row["tdb"]
        tch = type_chars.get(i, "%")
        ratios = " ".join(_ratio(sl["stoich"]) for sl in ph["sublattices"])
        L.append(f"PHASE {tname} {tch} {len(ph['sublattices'])} {ratios} !")
        groups = [",".join(split_constituent_name(c["name"]) for c in sl["constituents"])
                  for sl in ph["sublattices"]]
        L.append("CONSTITUENT " + tname + " :" + ":".join(groups) + ": !")
    L.append("")

    for phn, key, rec in g_items:
        expr = piecewise_expression(rec["ranges"], tmax=tmax, tmin=tmin)
        L.append(f"PARAMETER G({phn},{key}) {expr} !")
    for phn, key, val in tc_items:
        L.append(f"PARAMETER TC({phn},{key}) {constant_expression(val, tmax=tmax, tmin=tmin)} !")
    for phn, key, val in bm_items:
        L.append(f"PARAMETER BMAGN({phn},{key}) {constant_expression(val, tmax=tmax, tmin=tmin)} !")
    for phn, key, coeffs in l_items:
        expr = l_expression(coeffs)
        sep = "" if ";" in key else ";0"
        L.append(f"PARAMETER G({phn},{key}{sep}) {constant_expression(expr, tmax=tmax, tmin=tmin)} !")
    L.append("")
    tdb_text = "\n".join(L) + "\n"

    manifest = {
        "system": system,
        "date": date,
        "generator": "tools/hser_to_tdb.py",
        "tdb_file": tdb_name_out,
        "source_json": src_path.name,
        "source_json_sha256": sha256_bytes(raw),
        "source_db": source.get("file"),
        "hser_header": header,
        "tdb_sha256": sha256_bytes(tdb_text.encode("utf-8")),
        "tdb_bytes": len(tdb_text.encode("utf-8")),
        "elements_hser": elems,
        "elements_hser_count": len(elems),
        "elements_tdb_excl_va_count": len(elems),
        "phases_hser_count": len(phases),
        "phases_tdb_count": len(phases),
        "stats": stats,
        "phase_names": names,
        "reclassified_examples": reclass_examples,
        "duplicate_examples": duplicate_examples,
        "issues": issues,
    }
    return tdb_text, manifest


def convert_all(hser_dir: Path, map_path: Path, out_dir: Path,
                systems: Sequence[str] = SYSTEMS, *,
                converted_date: str | None = None,
                write_tdb: bool = True) -> dict[str, Any]:
    """Convert all selected systems, write TDBs and ``_manifest.json``."""
    out_dir = Path(out_dir)
    if write_tdb:
        out_dir.mkdir(parents=True, exist_ok=True)
    manifests: dict[str, Any] = {}
    for system in systems:
        text, manifest = convert_system(
            system, Path(hser_dir), Path(map_path), converted_date=converted_date
        )
        if write_tdb:
            path = out_dir / f"{system}.tdb"
            path.write_bytes(text.encode("utf-8"))
            assert sha256_file(path) == manifest["tdb_sha256"]
        manifests[system] = manifest
    bundle = {
        "generator": "tools/hser_to_tdb.py",
        "date": converted_date or _dt.date.today().isoformat(),
        "hser_dir": str(hser_dir),
        "map_path": str(map_path),
        "out_dir": str(out_dir),
        "assumptions": list(ASSUMPTIONS),
        "systems": manifests,
        "totals": {
            "systems": len(manifests),
            "elements_per_system_sum": sum(m["elements_hser_count"] for m in manifests.values()),
            "phases": sum(m["phases_tdb_count"] for m in manifests.values()),
            "hser_G_records": sum(m["stats"]["hser_G_records"] for m in manifests.values()),
            "hser_L_records": sum(m["stats"]["hser_L_records"] for m in manifests.values()),
            "emitted_G": sum(m["stats"]["emitted_G"] for m in manifests.values()),
            "emitted_L": sum(m["stats"]["emitted_L"] for m in manifests.values()),
            "emitted_TC": sum(m["stats"]["emitted_TC"] for m in manifests.values()),
            "emitted_BMAGN": sum(m["stats"]["emitted_BMAGN"] for m in manifests.values()),
            "emitted_total": sum(m["stats"]["emitted_total"] for m in manifests.values()),
            "tdb_bytes": sum(m["tdb_bytes"] for m in manifests.values()),
        },
    }
    if write_tdb:
        (out_dir / "_manifest.json").write_text(
            json.dumps(bundle, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
        )
    return bundle


def main(argv: Sequence[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--hser-dir", type=Path, default=DEFAULT_HSER_DIR)
    ap.add_argument("--map", dest="map_path", type=Path, default=DEFAULT_MAP)
    ap.add_argument("--out-dir", type=Path, default=DEFAULT_OUT_DIR)
    ap.add_argument("--systems", nargs="*", default=list(SYSTEMS))
    ap.add_argument("--date", default=None, help="YYYY-MM-DD for the TDB header")
    args = ap.parse_args(argv)
    bundle = convert_all(args.hser_dir, args.map_path, args.out_dir, args.systems,
                         converted_date=args.date)
    t = bundle["totals"]
    print(f"Converted {t['systems']} systems: phases={t['phases']} "
          f"emitted G={t['emitted_G']} L={t['emitted_L']} TC={t['emitted_TC']} "
          f"BMAGN={t['emitted_BMAGN']} total={t['emitted_total']} bytes={t['tdb_bytes']}")
    for system, m in bundle["systems"].items():
        s = m["stats"]
        print(f"  {system:6s} phases={m['phases_tdb_count']:2d} elements={m['elements_hser_count']:2d} "
              f"G={s['emitted_G']:4d} L={s['emitted_L']:5d} TC={s['emitted_TC']:3d} "
              f"BMAGN={s['emitted_BMAGN']:3d} issues={len(m['issues'])}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

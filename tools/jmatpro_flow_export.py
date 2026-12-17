# -*- coding: utf-8 -*-
"""Экспорт параметров flow stress JMatPro 7 в ``configs/jmatpro_flow`` (волна 27-Д).

Источники (только чтение):

* ``configs/srs.def``  — карта сплав→структура и StrainRateSensitivity (m);
* ``configs/str_comp.def`` — Alpha/Beta/AE по структуре и элементу (dHTSol);
* ``configs/sh.cfg`` — CoefA/B/D/E (коэффициент деформационного упрочнения n)
  и FStrA/FStrB (деформация разрушения); прочие группы sh.cfg тоже сохраняются;
* ``dbs/property/Flow_Stress.CDB`` — таблица F_S (прочность твёрдого раствора).
  Извлечённый JSON ``property_cdb_full.json`` (раздел ``Flow_Stress``) —
  это тот же CDB; экспортёр переносит его без изменения значений.

Числовые константы из exe (адреса, immediate-значения) записаны в
``model_constants.json``.  Значения не подгоняются и не нормализуются.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import os
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
ATTR = (
    "JMatPro 7, Sente Software Ltd. (configs/srs.def, configs/str_comp.def, "
    "configs/sh.cfg, dbs/property/Flow_Stress.CDB; constants transcribed from "
    "ttpcn.exe, heist.exe and fcreep.exe). The right holder allowed use of the "
    "data in ThermoGar with attribution in the user guide (JMatPro Reverse, "
    "PERENOS_FUNKCIONALA.md, section 3). Values are copied unchanged from the "
    "JMatPro 7 files; the exe constants are transcribed from static analysis "
    "(REA 6.9.0 + Ghidra 12.2, 17.12.2026)."
)
LINE_RE = re.compile(r"^\s*\[(?P<key>.+?)\]\s*=\s*(?P<value>.*?)\s*$")
SH_PREFIXES = (
    "maxValue-Yield Stress", "maxValue-Hardness", "maxValue-Tensile Stress",
    "CoefA", "CoefB", "CoefC", "CoefD", "CoefE", "FStrA", "FStrB",
)

DEFAULT_CDB_JSON = Path(r"D:\Pets\JMatPro Reverse\extract\json\property_cdb_full.json")
DEFAULT_CDB_FILE = Path(r"D:\JMatPro7\dbs\property\Flow_Stress.CDB")
DEFAULT_EXE_DIR = Path(r"D:\JMatPro7")
DEFAULT_SRC = Path(r"D:\JMatPro7\configs")

SCHEMA_SRS = "thermogar-jmatpro-flow-srs-1"
SCHEMA_STRCOMP = "thermogar-jmatpro-flow-strcomp-1"
SCHEMA_SHCFG = "thermogar-jmatpro-flow-shcfg-1"
SCHEMA_CDB = "thermogar-jmatpro-flow-stress-cdb-1"
SCHEMA_CONSTANTS = "thermogar-jmatpro-flow-constants-1"
SCHEMA_MANIFEST = "thermogar-jmatpro-flow-manifest-1"


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _dump(path: Path, document: dict[str, Any]) -> None:
    path.write_text(json.dumps(document, ensure_ascii=False, indent=1) + "\n",
                    encoding="utf-8", newline="\n")


def read_def(path: Path) -> tuple[dict[str, Any], bytes]:
    data = path.read_bytes()
    text = data.decode("utf-8-sig")
    out: dict[str, Any] = {
        "sha256": sha256_bytes(data),
        "bytes": len(data),
        "line_count": len(text.splitlines()),
        "entries": [],
        "comments": [],
    }
    for number, line in enumerate(text.splitlines(), 1):
        stripped = line.strip()
        if not stripped:
            continue
        if stripped.startswith("#"):
            out["comments"].append({"line": number, "text": stripped})
            continue
        match = LINE_RE.match(line)
        if not match:
            raise ValueError(f"{path.name}:{number}: не разобрана строка {line!r}")
        out["entries"].append({
            "line": number,
            "key": match.group("key").strip(),
            "raw": match.group("value").strip(),
        })
    return out, data


def export_srs(path: Path) -> dict[str, Any]:
    parsed, _ = read_def(path)
    alloy_map: dict[str, str] = {}
    structures: dict[str, Any] = {}
    for entry in parsed["entries"]:
        key = entry["key"]
        if "," in key:
            structure, param = (part.strip() for part in key.split(",", 1))
            if param != "StrainRateSensitivity":
                raise ValueError(f"srs.def:{entry['line']}: неизвестный параметр {param!r}")
            if structure in structures:
                raise ValueError(f"srs.def: дубль {structure!r}")
            structures[structure] = {
                "StrainRateSensitivity": float(entry["raw"]),
                "raw": entry["raw"],
                "line": entry["line"],
            }
        else:
            if key in alloy_map:
                raise ValueError(f"srs.def: дубль alloy-карты {key!r}")
            alloy_map[key] = entry["raw"]
    return {
        "schema": SCHEMA_SRS,
        "attribution": ATTR,
        "source": {"file": "configs/srs.def", "sha256": parsed["sha256"],
                   "bytes": parsed["bytes"], "line_count": parsed["line_count"]},
        "alloy_to_structure": alloy_map,
        "structures": structures,
        "entries": parsed["entries"],
        "comments": parsed["comments"],
    }


def export_str_comp(path: Path) -> dict[str, Any]:
    parsed, _ = read_def(path)
    alloy_map: dict[str, str] = {}
    areas: dict[str, dict[str, dict[str, float]]] = {}
    raw_values: dict[str, dict[str, str]] = {}
    lines: dict[str, dict[str, int]] = {}
    seen: dict[str, int] = {}
    duplicates: list[dict[str, Any]] = []
    row_count = 0
    for entry in parsed["entries"]:
        key, raw, line = entry["key"], entry["raw"], entry["line"]
        if "," not in key:
            if key in alloy_map:
                raise ValueError(f"str_comp.def: дубль alloy-карты {key!r}")
            alloy_map[key] = raw
            continue
        area, param = (part.strip() for part in key.split(",", 1))
        if "-" not in param:
            raise ValueError(f"str_comp.def:{line}: не разобран параметр {param!r}")
        element, kind = param.rsplit("-", 1)
        if kind not in ("Alpha", "Beta", "AE"):
            raise ValueError(f"str_comp.def:{line}: неизвестный вид {kind!r}")
        value = float(raw.replace(" ", ""))
        row_count += 1
        if key in seen:
            duplicates.append({"key": key, "lines": [seen[key], line],
                               "first_raw": raw_values[area][param], "last_raw": raw,
                               "same_value": raw_values[area][param] == raw})
        seen[key] = line
        areas.setdefault(area, {}).setdefault(element, {})[kind] = value
        raw_values.setdefault(area, {})[param] = raw
        lines.setdefault(area, {})[param] = line
    # параметры обязаны идти полными тройками Alpha/Beta/AE
    for area, elements in areas.items():
        for element, triple in elements.items():
            if set(triple) != {"Alpha", "Beta", "AE"}:
                raise ValueError(f"str_comp.def: {area},{element} — неполная тройка {triple}")
    return {
        "schema": SCHEMA_STRCOMP,
        "attribution": ATTR,
        "source": {"file": "configs/str_comp.def", "sha256": parsed["sha256"],
                   "bytes": parsed["bytes"], "line_count": parsed["line_count"]},
        "alloy_to_structure": alloy_map,
        "areas": areas,
        "raw_values": raw_values,
        "lines": lines,
        "duplicates": duplicates,
        "entries": parsed["entries"],
        "comments": parsed["comments"],
        "counts": {
            "alloy_map": len(alloy_map),
            "areas": len(areas),
            "parameter_entries": row_count,
            "unique_parameters": len(seen),
            "elements": sum(len(v) for v in areas.values()),
        },
    }


def export_sh_cfg(path: Path) -> dict[str, Any]:
    parsed, _ = read_def(path)
    alloys: dict[str, dict[str, float]] = {}
    raw_values: dict[str, dict[str, str]] = {}
    lines: dict[str, dict[str, int]] = {}
    for entry in parsed["entries"]:
        key, raw, line = entry["key"], entry["raw"], entry["line"]
        matched = None
        for prefix in SH_PREFIXES:
            if key.startswith(prefix + "-"):
                matched = prefix
                break
        if matched is None:
            raise ValueError(f"sh.cfg:{line}: неизвестный префикс ключа {key!r}")
        alloy = key[len(matched) + 1:]
        alloys.setdefault(alloy, {})[matched] = float(raw.replace(" ", ""))
        raw_values.setdefault(alloy, {})[matched] = raw
        lines.setdefault(alloy, {})[matched] = line
    return {
        "schema": SCHEMA_SHCFG,
        "attribution": ATTR,
        "source": {"file": "configs/sh.cfg", "sha256": parsed["sha256"],
                   "bytes": parsed["bytes"], "line_count": parsed["line_count"]},
        "alloys": alloys,
        "raw_values": raw_values,
        "lines": lines,
        "entries": parsed["entries"],
        "counts": {"alloys": len(alloys), "entries": len(parsed["entries"]),
                   "prefixes": len(SH_PREFIXES)},
    }


def export_flow_stress_cdb(cdb_json: Path, cdb_file: Path) -> dict[str, Any]:
    full = json.loads(cdb_json.read_text("utf-8"))
    cdb = full["Flow_Stress"]
    raw_bytes = cdb_file.read_bytes() if cdb_file.is_file() else b""
    functions = {item["name"]: item["parsed"].get("a0") for item in cdb.get("FUN", [])}
    parameters: list[dict[str, Any]] = []
    numeric = 0
    refs: dict[str, int] = {}
    for item in cdb["PAR"]:
        raw = item["raw"]
        expr = raw["expression"].strip()
        ref = None
        if "FS_UN_ASS" in expr:
            value = functions.get("FS_UN_ASS")
            ref = "FS_UN_ASS"
            refs[ref] = refs.get(ref, 0) + 1
        else:
            try:
                value = float(expr)
                numeric += 1
            except ValueError:
                # другая ссылка на FUN — сохраняем имя и значение, если оно есть в FUN
                name = expr.lstrip("+")
                value = functions.get(name)
                ref = name
                refs[ref] = refs.get(ref, 0) + 1
        parameters.append({
            "property": item["property"],
            "phase": item["phase"],
            "constituent": item["constituent"],
            "degree": int(item["degree"]),
            "tlow": float(raw["tlow"]),
            "thigh": float(raw["thigh"]),
            "expression": raw["expression"],
            "note": raw.get("note"),
            "value": value,
            "reference": ref,
        })
    return {
        "schema": SCHEMA_CDB,
        "attribution": ATTR,
        "source": {
            "file": "dbs/property/Flow_Stress.CDB",
            "sha256": sha256_bytes(raw_bytes) if raw_bytes else None,
            "bytes": len(raw_bytes) if raw_bytes else None,
            "json_extract": str(cdb_json),
            "json_extract_sha256": sha256_bytes(cdb_json.read_bytes()),
            "header": cdb.get("header", []),
        },
        "counts": {"FUN": len(cdb.get("FUN", [])), "PAR": len(parameters),
                   "numeric": numeric, "references": sum(refs.values()), "refs": refs,
                   "degree0": sum(1 for p in parameters if p["degree"] == 0),
                   "degree1": sum(1 for p in parameters if p["degree"] == 1)},
        "functions": functions,
        "FUN": cdb.get("FUN", []),
        "XFN": cdb.get("XFN", []),
        "PHASE": cdb.get("PHASE", []),
        "CONST": cdb.get("CONST", []),
        "parameters": parameters,
    }


def model_constants() -> dict[str, Any]:
    return {
        "schema": SCHEMA_CONSTANTS,
        "attribution": ATTR,
        "units": {"stress": "MPa на границе API; внутри dHTSol — Па (beta*1e6)",
                  "temperature": "K", "strain": "1", "strain_rate": "1/s"},
        "reference_state": {
            "proof_strain_epsilon0": 0.002, "proof_strain_address": "0x50a340",
            "reference_strain_rate_per_s": 3.33e-5,
            "reference_strain_rate_address": "0x50a350",
            "minus_one": -1.0, "minus_one_address": "0x50a338",
            "gas_constant_dHTSol": 8.314, "gas_constant_literal": -8.314,
            "gas_constant_address": "0x50d160",
            "inverse_reference_temperature": 0.0033540164346805303,
            "inverse_reference_temperature_address": "0x50d168",
            "inverse_reference_temperature_note": "1/298.15",
        },
        "ttpcn": {
            "file": "ttpcn.exe", "bytes": 2554659,
            "sha256": "10c427c82b085f6a76cfcf3802065e7bf3c377fc3dced94bc3e44e9cb96ae6a7",
            "addresses": {
                "dStressStrain_6_wrapper": "0x40559e",
                "dStressStrain_7_impl": "0x405718",
                "getWHCoeff_2": "0x4021be",
                "getWHCoeff_3": "0x402346",
                "GetU_Str": "0x4bec10",
                "getSHValue": "0x4015ce",
                "getDisDensity": "0x42cfb2",
                "exit": "0x4be780",
            },
            "constants": {
                "proof_strain": 0.002, "reference_strain_rate_per_s": 3.33e-5,
                "work_hardening_clamp_min": 0.0001,
                "T_reference_for_D_E_K": 298.15,
                "dHTSol_defaults": {"Alpha": 0.65, "Beta": 100.0, "AE": 3500.0},
                "dHTSol_defaults_addresses": ["0x50d128", "0x50d130", "0x50d138"],
                "pure_Fe_threshold": 0.99, "pure_Fe_threshold_address": "0x50d140",
                "pure_Fe_overrides": {"Alpha": 0.75, "Beta": 0.0, "AE": 5000.0},
                "pure_Fe_override_addresses": ["0x50d148", "0x50d150"],
                "beta_to_Pa_factor": 1.0e6, "beta_to_Pa_address": "0x50d158",
            },
            "notes": [
                "dStressStrain 7-arg: if sigma_y>0 and E_GPa>0; σ0.2 either input "
                "('Yield Stress') or getSHValue converts YS/TS/H to YS; "
                "n0=getWHCoeff(material,σ0.2); εf=FStrA*n0/(1-n0)+FStrB; "
                "n=getWHCoeff(material,σ0.2,T); K=σ0.2/0.002^n; εel=σ0.2/(1000E); "
                "σ=E*1000*ε if ε<=εel else K*(ε-εel+0.002)^n; "
                "then σ*= (εdot/3.33e-5)^m. m from srs.def by structure.",
                "getWHCoeff 2 args = CoefA*exp(CoefB*σ0.2); 3 args multiplies it "
                "by (1+CoefD*(T-298.15)+CoefE*(T-298.15)^2), for T<298.15 factor=1, "
                "result clamped to >=0.0001.",
            ],
        },
        "heist": {
            "file": "heist.exe", "bytes": 1814086,
            "sha256": "7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209",
            "addresses": {
                "runHighTemp": "0x40d3ae", "dHTSol": "0x42ae0e",
                "dHTSol_extra": "0x42bb94", "dCreepStrCalc": "0x40afc4",
                "dCreepRate_to_dStress": "0x40c65a", "dTiStrength": "0x41f0fa",
            },
            "constants": {
                "defaults": {"Alpha": 0.65, "Beta": 100.0, "AE": 3500.0},
                "defaults_addresses": ["0x50d128", "0x50d130", "0x50d138"],
                "pure_Fe_threshold": 0.99, "pure_Fe_threshold_address": "0x50d140",
                "pure_Fe_overrides": {"Alpha": 0.75, "Beta": 0.0, "AE": 5000.0},
                "pure_Fe_override_addresses": ["0x50d148", "0x50d150"],
                "beta_to_Pa_factor": 1.0e6, "beta_to_Pa_address": "0x50d158",
                "gas_constant_literal": -8.314, "gas_constant_address": "0x50d160",
                "inverse_reference_temperature": 0.0033540164346805303,
                "inverse_reference_temperature_address": "0x50d168",
            },
            "notes": [
                "dHTSol(T_K, sigma_ref_Pa, phase, elements, fractions) returns Pa: "
                "X=sigma_ref; alpha,beta,AE = weighted means over elements, "
                "normalized by the sum of fractions whose AE != 0; defaults are "
                "taken from 0x50d128/0x50d130/0x50d138; phase is normalized "
                "FCC-NI/FCC-FE/FCC-CO -> FCC, BCC-FE and BCC-TI are kept; "
                "for BCC-FE a pure-Fe element (Fe or FE) with fraction>=0.99 "
                "forces alpha=0.75, beta=0.0, AE=5000.0; beta*=1e6; "
                "arg=(AE/-8.314)*(1/298.15-1/T); "
                "sigma = sigma_ref - (1-exp(arg))*(alpha*sigma_ref + beta*1e6).",
                "runHighTemp prints columns Creep (MPa) and Deform (MPa); "
                "the rate factor (rate/3.33e-5)^m is applied to the Deform "
                "branch, then the lower of the two branches is used; "
                "output also contains YS, TS, VPN, Gamma Prime and Gamma'' "
                "columns for nickel/cobalt alloy types.",
                "dHTSol beta=100 MPa default means beta*1e6 Pa in the exe "
                "formula; in MPa units beta is used directly.",
            ],
        },
        "fcreep": {
            "file": "fcreep.exe", "bytes": 1396817,
            "sha256": "0392a5214fec6427c52fc766ef58a8e79d9db2c1917239dfdaca0be03717e824",
            "addresses": {
                "dStressStrain_6": "0x404d0a", "dDStressStrain": "0x4052e4",
                "strain_calc": "0x404b06",
            },
            "notes": [
                "fcreep.exe has a DIFFERENT 6-arg dStressStrain(material, mode, YS, "
                "E_GPa, T, strain): after DDG plastic/elastic stress it divides "
                "by (1+strain) (true stress) and branches to elastic only when "
                "strain<=0.002; it has NO srs.def/m strain-rate factor and "
                "uses U_Str=n/(1-n) only for the fracture-strain flag. "
                "fcreep dDStressStrain sums phase-weighted 6-arg stresses.",
                "This variant is documented, not used by the main "
                "thermogar_jmatpro_flow.flow_stress_ddg which follows ttpcn.exe.",
            ],
        },
    }


def export_all(src: Path = DEFAULT_SRC, out_dir: Path = ROOT / "configs" / "jmatpro_flow",
               *, cdb_json: Path = DEFAULT_CDB_JSON, cdb_file: Path = DEFAULT_CDB_FILE,
               exe_dir: Path = DEFAULT_EXE_DIR) -> None:
    out = Path(out_dir)
    out.mkdir(parents=True, exist_ok=True)
    src = Path(src)
    docs: dict[str, dict[str, Any]] = {}
    docs["srs.json"] = export_srs(src / "srs.def")
    docs["str_comp.json"] = export_str_comp(src / "str_comp.def")
    docs["sh_cfg.json"] = export_sh_cfg(src / "sh.cfg")
    docs["flow_stress_cdb.json"] = export_flow_stress_cdb(Path(cdb_json), Path(cdb_file))
    docs["model_constants.json"] = model_constants()
    for name, document in docs.items():
        _dump(out / name, document)
    raw_sources: dict[str, Any] = {}
    for fname in ("srs.def", "str_comp.def", "sh.cfg"):
        data = (src / fname).read_bytes()
        raw_sources[fname] = {"sha256": sha256_bytes(data), "bytes": len(data)}
    for fname in ("ttpcn.exe", "heist.exe", "fcreep.exe"):
        pth = Path(exe_dir) / fname
        data = pth.read_bytes()
        raw_sources[fname] = {"sha256": sha256_bytes(data), "bytes": len(data)}
    if Path(cdb_file).is_file():
        data = Path(cdb_file).read_bytes()
        raw_sources["Flow_Stress.CDB"] = {"sha256": sha256_bytes(data), "bytes": len(data)}
    manifest = {
        "schema": SCHEMA_MANIFEST,
        "attribution": ATTR,
        "exporter": "tools/jmatpro_flow_export.py",
        "exporter_version": "1.0",
        "source_directory": str(src),
        "files": [{"name": name, "bytes": (out / name).stat().st_size,
                   "sha256": sha256_bytes((out / name).read_bytes())}
                  for name in docs],
        "counts": {
            "srs_alloy_maps": len(docs["srs.json"]["alloy_to_structure"]),
            "srs_structures": len(docs["srs.json"]["structures"]),
            "str_comp_alloys": len(docs["str_comp.json"]["alloy_to_structure"]),
            "str_comp_areas": len(docs["str_comp.json"]["areas"]),
            "str_comp_parameters": docs["str_comp.json"]["counts"]["parameter_entries"],
            "sh_cfg_alloys": len(docs["sh_cfg.json"]["alloys"]),
            "sh_cfg_entries": docs["sh_cfg.json"]["counts"]["entries"],
            "flow_stress_par": docs["flow_stress_cdb.json"]["counts"]["PAR"],
            "flow_stress_numeric": docs["flow_stress_cdb.json"]["counts"]["numeric"],
            "flow_stress_refs": docs["flow_stress_cdb.json"]["counts"]["references"],
        },
        "raw_sources": raw_sources,
    }
    _dump(out / "_manifest.json", manifest)


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--src", default=str(DEFAULT_SRC))
    parser.add_argument("--out", default=str(ROOT / "configs" / "jmatpro_flow"))
    parser.add_argument("--cdb-json", default=str(DEFAULT_CDB_JSON))
    parser.add_argument("--cdb-file", default=str(DEFAULT_CDB_FILE))
    parser.add_argument("--exe-dir", default=str(DEFAULT_EXE_DIR))
    args = parser.parse_args()
    export_all(Path(args.src), Path(args.out), cdb_json=Path(args.cdb_json),
               cdb_file=Path(args.cdb_file), exe_dir=Path(args.exe_dir))
    print("written:", args.out)


if __name__ == "__main__":
    main()

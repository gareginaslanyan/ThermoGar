# -*- coding: utf-8 -*-
"""Демо/доказательства волны 30-А: 5140, ΔG_PA/ΔG_FAA и CHT/TTA/ISO.

Запуск из корня дерева (долго — ~4 мин из-за pycalphad equilibrium):
    python -B -X utf8 results/wave30_a/scripts/demo_reaus_driving.py

Пишет results/wave30_a/examples.json (без Streamlit).
"""
from __future__ import annotations

import dataclasses
import json
import math
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

import thermogar_jmatpro_inputs as ji  # noqa: E402
import thermogar_jmatpro_models_report as mr  # noqa: E402
from thermogar_jmatpro_reaus import calculate_reaustenitisation  # noqa: E402

# 5140: Fe-0.42C-0.68Mn-0.16Si-0.93Cr (масс.%), Grain 8.
COMP = {"FE": 97.81, "C": 0.42, "MN": 0.68, "SI": 0.16, "CR": 0.93}
GRAIN_ASTM = 8
GRAIN_DIAMETER_UM = 25.4 / math.sqrt(2 ** (GRAIN_ASTM - 1) * 10000.0) * 1000.0
# ^ ASTM E112: n=2^(G-1) зёрен/дюйм² при 100×, d=25.4мм/sqrt(n·10000) → 22.45 мкм
RATES = (1.0, 10.0, 100.0)
FINAL_T_K = 1173.15  # 900 °C


def _finite_all(values) -> bool:
    return all(v is not None and math.isfinite(float(v)) for v in values)


def _monotonic_increase(values, tol: float = 1e-12) -> bool:
    return all(float(values[i + 1]) + tol >= float(values[i])
               for i in range(len(values) - 1))


def _sample_curve(curve, temperatures=None, limit=None):
    rows = curve.as_dicts()
    if temperatures is not None:
        out = []
        for t in temperatures:
            i = curve.index_at_temperature(t)
            out.append(rows[i])
        return out
    if limit is not None and len(rows) > limit:
        step = max(1, int(math.ceil(len(rows) / float(limit))))
        return rows[::step] + ([rows[-1]] if (len(rows) - 1) % step else [])
    return rows


def main() -> None:
    started = time.perf_counter()
    print("5140: состав", COMP, "Grain", GRAIN_ASTM, f"({GRAIN_DIAMETER_UM:.2f} мкм)", flush=True)
    kin = ji.reaustenitisation_kinetic_inputs(
        COMP, heating_rates_K_per_s=RATES, final_temperature_K=FINAL_T_K,
        isothermal_stop_time_s=0,
    )
    elapsed_inputs = time.perf_counter() - started
    print(f"входы (Ae1/TMs/Aeq + f_P/f_F + ΔG(T) 21 точка): {elapsed_inputs:.1f} c", flush=True)
    print("Ae1", kin.inputs.ae1_K, "TMs", kin.inputs.full_austenite_K,
          "f_P", kin.inputs.pearlite_fraction, "f_F", kin.inputs.ferrite_fraction,
          flush=True)
    d = kin.driving_forces
    print("ΔG T_K:", d.temperature_k, flush=True)
    print("ΔG_PA:", d.dG_pearlite_to_austenite_J_per_mol, flush=True)
    print("ΔG_FAA:", d.dG_ferrite_plus_austenite_to_austenite_J_per_mol, flush=True)

    report = mr.build_reaus_report(
        ae1_K=kin.inputs.ae1_K, full_austenite_K=kin.inputs.full_austenite_K,
        pearlite_fraction=kin.inputs.pearlite_fraction,
        ferrite_fraction=kin.inputs.ferrite_fraction,
        a_eq_T=kin.equilibrium.a_eq_temperature_k,
        a_eq_F=kin.equilibrium.a_eq_fraction,
        driving_T=d.temperature_k,
        dG_PTOA=d.dG_pearlite_to_austenite_J_per_mol,
        dG_FATOA=d.dG_ferrite_plus_austenite_to_austenite_J_per_mol,
        heating_rates_K_per_s=RATES, final_temperature_K=FINAL_T_K,
        isothermal_stop_time_s=0, driving_meta=d.as_dict(),
    )
    assert report["kinetic_computed"] is True, report.get("kinetic_error")
    kinetic = report["kinetic"]
    print("TTA_curves", json.dumps(kinetic["tta_curves"], ensure_ascii=False), flush=True)

    sampled_temperatures = [
        kin.inputs.ae1_K + 0.15, 1001.15, 1005.15, 1010.15, 1015.15, 1020.15,
        1025.15, 1030.15, 1035.15, 1040.15, 1045.15, 1050.15, 1073.15,
        1100.15, 1149.15,
    ]
    cht_summary = {}
    for curve_item in kinetic["curves"]:
        rate = float(curve_item["rate_K_s"])
        rows = curve_item["curve"]
        f_values = [row["austenite"] for row in rows]
        finite = _finite_all(f_values) and _finite_all(row["pearlite"] for row in rows) \
            and _finite_all(row["ferrite"] for row in rows)
        mono_a = _monotonic_increase(f_values)
        # монотонность f_A только в межкритическом окне Ae1..TMs (выше TMs exe
        # принудительно ставит 1, это не кинетика)
        inter = [row for row in rows
                 if kin.inputs.ae1_K <= row["T_K"] < kin.inputs.full_austenite_K]
        mono_inter = _monotonic_increase([row["austenite"] for row in inter])
        cht_summary[str(rate)] = {
            "rate_K_s": rate,
            "finite": finite,
            "monotonic_all": mono_a,
            "monotonic_intercritical": mono_inter,
            "max_austenite": max(f_values),
            "min_austenite": min(f_values),
            "n_points": len(rows),
            "samples": _sample_curve(
                _curve_from_rows(rows), temperatures=[
                    t for t in sampled_temperatures if t <= FINAL_T_K - 0.15]),
        }
        print(f"CHT {rate:g} K/s: finite={finite} mono_all={mono_a} mono_inter={mono_inter} "
              f"max={max(f_values):.6g}", flush=True)
        for t in (1000.15, 1010.15, 1025.15, 1040.15, 1050.15):
            if t <= FINAL_T_K:
                j = min(range(len(rows)), key=lambda i: abs(rows[i]["T_K"] - t))
                print(f"   T={rows[j]['T_K']:.2f} t={rows[j]['t_s']:.4g} f_A={rows[j]['austenite']:.6g} "
                      f"P={rows[j]['pearlite']:.6g} F={rows[j]['ferrite']:.6g}", flush=True)

    # Изотермическая выдержка при 1025.15 K (752 °C) после нагрева 10 K/s.
    iso_t_k = 1025.15
    iso_inputs = dataclasses.replace(
        kin.inputs, final_temperature_K=iso_t_k, heating_rates_K_per_s=(10.0,),
        isothermal_stop_time_s=600,
    )
    iso_result = calculate_reaustenitisation(iso_inputs)
    iso_curve = iso_result.isothermal
    assert iso_curve is not None
    iso_rows = iso_curve.as_dicts()
    print("ISO 1025.15 K: t0", iso_rows[0], "t=600", iso_rows[-1], flush=True)
    iso_samples = []
    for target in (0, 1, 5, 10, 30, 60, 120, 300, 600):
        j = min(range(len(iso_rows)), key=lambda i: abs(iso_rows[i]["t_s"] - (iso_rows[0]["t_s"] + target)))
        iso_samples.append(iso_rows[j])
    iso_mono = _monotonic_increase([row["austenite"] for row in iso_rows])
    print("ISO finite", _finite_all(row["austenite"] for row in iso_rows),
          "monotonic", iso_mono, flush=True)

    examples = {
        "schema": "thermogar.wave30_a.reaus_driving.v1",
        "composition_wt_percent": COMP,
        "grain_astm": GRAIN_ASTM,
        "grain_diameter_um": GRAIN_DIAMETER_UM,
        "note": (
            "Числа — расчёт ThermoGar (pycalphad equilibrium на databases/jmatpro/Fe.tdb, "
            "pdens=150) по восстановленному из createIN 0x426f9e определению ΔG; "
            "это оценка (замена закрытой термобиблиотеки), не выгрузка JMatPro."
        ),
        "elapsed_inputs_s": elapsed_inputs,
        "equilibrium": kin.equilibrium.as_dict(),
        "fractions_at_ae1": {
            "pearlite_fraction": kin.inputs.pearlite_fraction,
            "ferrite_fraction": kin.inputs.ferrite_fraction,
            "source": kin.sources.get("pearlite_fraction", ""),
        },
        "driving_forces": d.as_dict(),
        "quality": kin.quality,
        "sources": kin.sources,
        "cht": cht_summary,
        "isothermal_1025K": {
            "final_temperature_K": iso_t_k,
            "heating_rate_K_per_s": 10.0,
            "stop_time_s": 600,
            "monotonic": iso_mono,
            "finite": _finite_all(row["austenite"] for row in iso_rows),
            "final": iso_rows[-1],
            "samples": iso_samples,
        },
    }
    out = ROOT / "results" / "wave30_a" / "examples.json"
    out.write_text(json.dumps(examples, ensure_ascii=False, indent=1), encoding="utf-8")
    print(f"записано {out} ({out.stat().st_size} байт), всего {time.perf_counter() - started:.1f} c",
          flush=True)


def _curve_from_rows(rows):
    """Обёртка только для index_at_temperature (без импорта dataclass)."""
    class _Curve:
        temperature_K = tuple(row["T_K"] for row in rows)

        @staticmethod
        def index_at_temperature(t):
            return min(range(len(_Curve.temperature_K)),
                       key=lambda i: abs(_Curve.temperature_K[i] - float(t)))

        @staticmethod
        def as_dicts():
            return rows
    return _Curve


if __name__ == "__main__":
    main()

# -*- coding: utf-8 -*-
"""Тесты Coffin–Manson JMatPro 7 (волна 27-Е).

Запуск из корня рабочего дерева::

    $env:PYTHONHASHSEED = '0'
    & 'D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe' -B -X utf8 -m pytest tools/test_jmatpro_fatigue.py -v

Все числа — формула и таблицы 1–3 из Strain_life_relationship.pdf; кода
этой модели в нативных exe нет (см. docstring модуля).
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
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))

import thermogar_jmatpro_fatigue as fa  # noqa: E402
import jmatpro_wave27e_export as export  # noqa: E402

CONFIG_DIR = ROOT / "configs" / "jmatpro_fatigue"


def test_config_manifest_and_attribution():
    cfg = fa.load_config()
    assert cfg["schema"] == fa.SCHEMA_FATIGUE
    assert "JMatPro 7" in cfg["attribution"]
    assert "Sente Software" in cfg["attribution"]
    manifest = json.loads((CONFIG_DIR / "_manifest.json").read_text("utf-8"))
    assert manifest["schema"] == fa.SCHEMA_MANIFEST
    assert set(manifest["files"]) == {"fatigue.json"}
    for name, row in manifest["files"].items():
        data = (CONFIG_DIR / name).read_bytes()
        assert row["bytes"] == len(data)
        assert row["sha256"] == hashlib.sha256(data).hexdigest()
    assert cfg["source"]["pdf"]["sha256"] == export.PDF["Strain_life_relationship.pdf"][1]
    assert "user-defined" in cfg["source"]["help"]["fatigueplot.html"]
    assert "2N" in cfg["formula"]["strain_life"]


def test_pdf_tables_are_complete_and_verbatim():
    cfg = fa.load_config()
    presets = cfg["presets"]
    assert len(presets["Hastelloy X"]["rows"]) == 4
    assert len(presets["Haynes 230"]["rows"]) == 4
    assert len(presets["Stainless Steel 304"]["rows"]) == 12
    # Table 1 (Hastelloy X)
    hx = {(r["temperature_c"], r["sigma_f_prime_mpa"], r["youngs_modulus_gpa"],
           r["epsilon_f_prime"], r["b"], r["c"]) for r in presets["Hastelloy X"]["rows"]}
    assert (816.0, 578.7, 151.4, 0.49, -0.07, -0.75) in hx
    assert (982.0, 256.7, 137.8, 0.81, -0.07, -0.75) in hx
    # Table 2 (Haynes 230)
    hn = {(r["temperature_c"], r["sigma_f_prime_mpa"], r["youngs_modulus_gpa"],
           r["epsilon_f_prime"], r["b"], r["c"]) for r in presets["Haynes 230"]["rows"]}
    assert (816.0, 608.5, 173.9, 0.48, -0.07, -0.9) in hn
    assert (982.0, 254.7, 158.9, 0.77, -0.07, -0.9) in hn
    # Table 3 (304): первая и последняя строки, значения частот
    rows = presets["Stainless Steel 304"]["rows"]
    assert rows[0]["temperature_c"] == 430.0
    assert rows[0]["frequency_cpm"] == 10.0
    assert rows[0]["sigma_f_prime_mpa"] == 621.4
    assert rows[0]["youngs_modulus_gpa"] == 166.4
    assert rows[0]["epsilon_f_prime"] == 0.34
    assert rows[-1]["temperature_c"] == 816.0
    assert rows[-1]["frequency_cpm"] == 0.001
    assert rows[-1]["sigma_f_prime_mpa"] == 31.7
    assert rows[-1]["epsilon_f_prime"] == 0.09
    assert {r["frequency_cpm"] for r in rows} == {10.0, 0.001}
    assert {r["b"] for r in rows} == {-0.087}
    assert {r["c"] for r in rows} == {-0.45}
    assert cfg["fit_exponents"] == {
        "Hastelloy X": {"b": -0.07, "c": -0.75},
        "Haynes 230": {"b": -0.07, "c": -0.9},
        "Stainless Steel 304": {"b": -0.087, "c": -0.45},
    }


def test_preset_lookup_and_row_order():
    p = fa.preset("Hastelloy X", 927.0)
    assert p.sigma_f_prime_mpa == 369.8 and p.youngs_modulus_gpa == 141.8
    assert p.epsilon_f_prime == 0.81 and p.b == -0.07 and p.c == -0.75
    p2 = fa.preset("Stainless Steel 304", 430.0, row=0)
    p3 = fa.preset("Stainless Steel 304", 430.0, row=1)
    assert p2.sigma_f_prime_mpa == 621.4
    assert p3.sigma_f_prime_mpa == 579.6
    # при 430°C есть ещё две строки (частота 0.001 cpm) — row 2,3
    p4 = fa.preset("Stainless Steel 304", 430.0, row=2)
    assert p4.sigma_f_prime_mpa == 505.9
    p5 = fa.preset("Stainless Steel 304", 430.0, row=3)
    assert p5.sigma_f_prime_mpa == 464.6
    with pytest.raises(fa.FatigueModelError):
        fa.preset("Stainless Steel 304", 430.0, row=4)
    with pytest.raises(fa.FatigueModelError):
        fa.preset("No Such", 430.0)
    with pytest.raises(fa.FatigueModelError):
        fa.preset("Hastelloy X", 123.0)


def test_formula_control_number_hastelloy_x_816c_n100():
    p = fa.preset("Hastelloy X", 816.0)
    got = fa.strain_amplitude(p, 200.0)             # 2N = 200 -> N=100
    assert got == pytest.approx(0.011851360447191494, rel=1e-12)
    d = fa.strain_life(p, 200.0)
    assert d.elastic_amplitude + d.plastic_amplitude == pytest.approx(d.total_amplitude)
    assert d.total_range == pytest.approx(2.0 * d.total_amplitude, rel=1e-15)
    assert d.elastic_amplitude == pytest.approx(
        578.7 / 151400.0 * 200.0 ** -0.07, rel=1e-14)
    assert d.plastic_amplitude == pytest.approx(0.49 * 200.0 ** -0.75, rel=1e-14)


def test_formula_control_number_304_430c_n100():
    p = fa.preset("Stainless Steel 304", 430.0, row=0)
    got = fa.strain_amplitude(p, 200.0)
    assert got == pytest.approx(0.03368917253578392, rel=1e-12)
    assert fa.strain_range(p, 200.0) == pytest.approx(2.0 * got, rel=1e-15)


def test_strain_amplitude_equals_sum_of_parts():
    p = fa.CoffinMansonParameters(600.0, 150.0, 0.4, -0.08, -0.6)
    for rev in (2.0, 10.0, 200.0, 1e4, 1e8):
        d = fa.strain_life(p, rev)
        elastic = 600.0 / 150000.0 * rev ** -0.08
        plastic = 0.4 * rev ** -0.6
        assert d.elastic_amplitude == pytest.approx(elastic, rel=1e-14)
        assert d.plastic_amplitude == pytest.approx(plastic, rel=1e-14)
        assert d.total_amplitude == pytest.approx(elastic + plastic, rel=1e-14)


def test_amplitude_decreases_with_cycles():
    p = fa.CoffinMansonParameters(621.4, 166.4, 0.34, -0.087, -0.45)
    vals = [fa.strain_amplitude(p, r) for r in (2.0, 20.0, 200.0, 2000.0, 2e4, 2e6)]
    assert all(b < a for a, b in zip(vals, vals[1:]))
    assert all(v > 0.0 for v in vals)


@pytest.mark.parametrize("amplitude", [0.015, 0.01, 0.006, 0.003, 0.002])
def test_inverse_roundtrip(amplitude):
    p = fa.CoffinMansonParameters(621.4, 166.4, 0.34, -0.087, -0.45)
    n = fa.cycles_to_failure(p, amplitude)
    assert n > 1.0
    assert fa.strain_amplitude(p, 2.0 * n) == pytest.approx(amplitude, rel=1e-9)
    assert fa.life_from_strain_range(p, 2.0 * amplitude) == pytest.approx(n, rel=1e-9)


def test_inverse_is_monotone():
    p = fa.CoffinMansonParameters(621.4, 166.4, 0.34, -0.087, -0.45)
    hi = fa.cycles_to_failure(p, 0.008)
    lo = fa.cycles_to_failure(p, 0.012)
    assert lo < hi


def test_life_errors():
    p = fa.CoffinMansonParameters(621.4, 166.4, 0.34, -0.087, -0.45)
    with pytest.raises(fa.FatigueModelError):
        fa.strain_amplitude(p, 0.0)
    with pytest.raises(fa.FatigueModelError):
        fa.strain_amplitude(p, -2.0)
    with pytest.raises(fa.FatigueModelError):
        fa.cycles_to_failure(p, 0.0)
    with pytest.raises(fa.FatigueModelError):
        fa.cycles_to_failure(p, -0.1)
    with pytest.raises(fa.FatigueModelError):
        fa.cycles_to_failure(p, fa.strain_amplitude(p, 2.0))     # N < 1
    with pytest.raises(fa.FatigueModelError):
        fa.cycles_to_failure(p, fa.strain_amplitude(p, 2.0) * 1.01)


def test_parameters_validation_and_positive_exponents_rejected():
    with pytest.raises(fa.FatigueModelError):
        fa.CoffinMansonParameters(-1.0, 150.0, 0.3, -0.08, -0.6)
    with pytest.raises(fa.FatigueModelError):
        fa.CoffinMansonParameters(500.0, 0.0, 0.3, -0.08, -0.6)
    with pytest.raises(fa.FatigueModelError):
        fa.CoffinMansonParameters(500.0, 150.0, -0.1, -0.08, -0.6)
    with pytest.raises(fa.FatigueModelError):
        fa.CoffinMansonParameters(float("nan"), 150.0, 0.3, -0.08, -0.6)
    p = fa.CoffinMansonParameters(500.0, 150.0, 0.3, 0.01, -0.6)
    with pytest.raises(fa.FatigueModelError):
        fa.cycles_to_failure(p, 0.002)       # b>=0 -> однозначного 2N нет


def test_from_tensile_maps_fields():
    p = fa.from_tensile(621.4, 0.34, 166.4, -0.087, -0.45)
    assert p.sigma_f_prime_mpa == 621.4
    assert p.epsilon_f_prime == 0.34
    assert p.youngs_modulus_gpa == 166.4
    assert p.b == -0.087 and p.c == -0.45
    # σf'=σu, εf'=εf — ровно подход статьи; результат совпадает с пресетом 304
    assert fa.strain_amplitude(p, 200.0) == pytest.approx(
        fa.strain_amplitude(fa.preset("Stainless Steel 304", 430.0, row=0), 200.0))


def test_source_notes_mark_no_code_and_user_defined_bc():
    cfg = fa.load_config()
    text = json.dumps(cfg, ensure_ascii=False)
    assert "FatiguePlot" in text or "FatigueTweaker" in text
    assert "user-defined" in text
    assert "не декомпилировался" in text.lower() or "не декомпилировался" in cfg["source"]["code_search"]
    assert "remain user-defined" in cfg["source"]["help"]["fatigueplot.html"]
    assert "σf'=σu" in json.dumps(cfg["parameter_rules_from_pdf"], ensure_ascii=False) or \
           "σf' = σu" in cfg["parameter_rules_from_pdf"]["sigma_f_prime"]

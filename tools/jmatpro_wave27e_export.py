# -*- coding: utf-8 -*-
"""Экспорт параметров волны 27-Е (SFE/APB, LSW-укрупнение, усталость).

Читает (только чтение): ``configs/tttconfig.def`` JMatPro 7.
Пишет детерминированно:

* ``configs/jmatpro_sfe/{apb,sfe}.json`` + ``_manifest.json``;
* ``configs/jmatpro_coarsening/coarsening.json`` + ``_manifest.json``;
* ``configs/jmatpro_fatigue/fatigue.json`` + ``_manifest.json``.

Числа из exe (``heist.exe::dCalcAPBE``, ``coarse.exe::dCoarsenRateCal``)
внесены как расшифрованные константы с адресами; они сверены с дампами
пула double в бинарях (см. ``raw_double_pool``).  Таблицы усталости —
из ``Strain_life_relationship.pdf`` (Tables 1–3).

Запуск из корня рабочего дерева::

    python -B -X utf8 tools/jmatpro_wave27e_export.py
    python -B -X utf8 tools/jmatpro_wave27e_export.py --out <configs> --jmatpro <JMatPro7>
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_JMATPRO = Path(r"D:\JMatPro7")

ATTR = (
    "JMatPro 7, Sente Software Ltd. (heist.exe dCalcAPBE; coarse.exe "
    "dCoarsenRateCal; configs/tttconfig.def, diffusion.def, creep.def; "
    "docs/pdf/CALPHAD-Ni-super.pdf, Coarsening.pdf, Strain_life_relationship.pdf, "
    "Creep.pdf). The right holder allowed use of the data in ThermoGar with "
    "attribution in the user guide (JMatPro Reverse, PERENOS_FUNKCIONALA.md, "
    "section 3). Values are transcribed unchanged; exe constants are from "
    "static analysis (REA 6.9.0 + Ghidra 12.2, 17.12.2026)."
)

SCHEMA_APB = "thermogar-jmatpro-sfe-apb-1"
SCHEMA_SFE = "thermogar-jmatpro-sfe-model-1"
SCHEMA_COARSEN = "thermogar-jmatpro-coarsening-1"
SCHEMA_FATIGUE = "thermogar-jmatpro-fatigue-1"
SCHEMA_MANIFEST = {
    "sfe": "thermogar-jmatpro-sfe-manifest-1",
    "coarsening": "thermogar-jmatpro-coarsening-manifest-1",
    "fatigue": "thermogar-jmatpro-fatigue-manifest-1",
}

HEIST_SHA = "7e23196bc8ed228c5f897d1cc4a2bdea8f621f860e2f3165e350ce60f4ee9209"
HEIST_BYTES = 1814086
COARSE_SHA = "ce6b52efcaeed2df3be927b9fe1ec81a0117c7e4d7e7bc375973b018a7db660e"
COARSE_BYTES = 1512757
TTT_SHA = "990ee89be9b21757c1965a7ee2cc67031fd2484db0241bd6020ac7efd9e0ab94"
TTT_BYTES = 34426
DIFF_SHA = "007f0573f93d236d8e7711f53dbb2350c19ed364096b01d5b7f4ec6ccad54025"
DIFF_BYTES = 6611
CREEP_SHA = "3a0ca43bb33b975d8279b67b1b5c306e026169bfa19367d4a46385fcbd5e082a"
CREEP_BYTES = 5108
PDF = {
    "CALPHAD-Ni-super.pdf": (362914, "adee9f7c9dcd4a29fe3a8bbabddc7b6327c1d546ce76de87d73e44e38b8700b0"),
    "Coarsening.pdf": (993139, "43047093f3c06dc3030ce24a19e12c2ad1a08d4ea5f3cb4fbdd2fbbc5051a341"),
    "Strain_life_relationship.pdf": (259509, "04f44fdd3d5b899f7f0aa22a7afb7eb09fc8cc308c31e1178cd741e75f845c25"),
    "Creep.pdf": (250208, "e56c4f78ec0930bfeca0d2c5f92b3b57b5e1fc81d1d45d9087c9f9e2bb0be3a8"),
    "Ni-overview.pdf": (365714, "4ea9b4d09ba310478740b46efca6862afbff1ab6f4cfb3a9a02009acd2c4c0ae"),
}


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _dump(path: Path, document: dict[str, Any]) -> None:
    path.write_text(json.dumps(document, ensure_ascii=False, indent=1) + "\n",
                    encoding="utf-8", newline="\n")


def _manifest(directory: Path, schema: str, files: list[str],
              raw_sources: dict[str, Any]) -> None:
    rows: dict[str, Any] = {}
    for name in sorted(files):
        data = (directory / name).read_bytes()
        rows[name] = {"bytes": len(data), "sha256": sha256_bytes(data)}
    total = sum(row["bytes"] for row in rows.values())
    _dump(directory / "_manifest.json", {
        "schema": schema,
        "attribution": ATTR,
        "generated_by": "tools/jmatpro_wave27e_export.py",
        "file_count": len(rows),
        "files": rows,
        "total_bytes": total,
        "raw_sources": raw_sources,
    })


# ---------------------------------------------------------------------------
# tttconfig.def
# ---------------------------------------------------------------------------
_LINE = re.compile(r"^\s*\[(?P<key>.+?)\]\s*=\s*(?P<value>.*?)\s*$")


def read_tttconfig(path: Path) -> tuple[dict[str, dict[str, str]], int, int, str]:
    data = path.read_bytes()
    digest = sha256_bytes(data)
    if digest != TTT_SHA:
        raise SystemExit(f"tttconfig.def sha256 {digest} != {TTT_SHA}; сырьё изменилось")
    entries: dict[str, dict[str, str]] = {}
    theta = 0
    ife = 0
    for line in data.decode("utf-8-sig").splitlines():
        match = _LINE.match(line)
        if not match:
            continue
        key = match.group("key")
        if "," not in key:
            continue
        alloy, param = key.split(",", 1)
        entries.setdefault(alloy, {})[param] = match.group("value").strip()
        if param.endswith("-theta"):
            theta += 1
        if param.endswith("-IFE"):
            ife += 1
    return entries, theta, ife, digest


def tttconfig_ife_table(entries: dict[str, dict[str, str]]) -> dict[str, dict[str, float]]:
    out: dict[str, dict[str, float]] = {}
    for alloy, params in entries.items():
        for param, raw in params.items():
            if not param.endswith("-IFE"):
                continue
            phase = param[: -len("-IFE")]
            out.setdefault(alloy, {})[phase] = float(raw)
    return out


# ---------------------------------------------------------------------------
# APB (heist.exe::dCalcAPBE)
# ---------------------------------------------------------------------------
APB_CONSTANTS = {
    "p3_divisor": 1.075,
    "term3": 3.0,
    "w1_denominator": -199.54559999999998,
    "w1_factor": 0.75,
    "w2_denominator": 99.77279999999999,
    "w3_factor": 0.125,
    "w3_energy_factor": 4.0,
    "w2_energy_factor": 3.0,
    "numerator": 0.013806,
    "geometry": 0.22446719999999998,
    "scale": 1000.0,
}


def build_apb() -> dict[str, Any]:
    return {
        "schema": SCHEMA_APB,
        "title_ru": "APB[111] L1₂: dCalcAPBE из heist.exe (JMatPro 7) — литеральный порт",
        "attribution": ATTR,
        "source": {
            "exe": {"file": "heist.exe", "bytes": HEIST_BYTES, "sha256": HEIST_SHA},
            "function": {
                "name": "dCalcAPBE",
                "mangled": "__Z9dCalcAPBESt6vectorISsSaISsEES_IdSaIdEEdd",
                "ghidra_va": "0x4250fe",
                "signature": "float10 dCalcAPBE(vector<string>, vector<double>, double, double)",
                "caller": "runHighTemp (0x40d3ae), call sites 0x40f340 and 0x417f52",
            },
            "paper": {
                "file": "docs/pdf/CALPHAD-Ni-super.pdf",
                "title": "The application of CALPHAD calculations to Ni-based superalloys",
                "authors": "N. Saunders, M. Fahrmann, C. J. Small",
                "venue": "Superalloys 2000 (TMS), p. 803; eqs 1-4 on p. 5 of the PDF",
                "sha256": PDF["CALPHAD-Ni-super.pdf"][1],
            },
            "evidence": "results/wave27_e/evidence/heist_dCalcAPBE.c",
        },
        "constants": APB_CONSTANTS,
        "raw_double_pool_in_rdata": {
            "0x47bd70": 8.3144,
            "0x47bd78": 0.36,
            "0x47bd80": 1.075,
            "0x47bd88": 3.0,
            "0x47bd90": -24.0,
            "0x47bd98": 0.75,
            "0x47bda0": 12.0,
            "0x47bda8": 0.125,
            "0x47bdb0": 4.0,
            "0x47bdb8": 0.013806,
            "0x47bdc0": 1.732,
            "0x47bdc8": 1000.0,
        },
        "derived_identities": {
            "w1_denominator": "-24.0 * 8.3144 = -199.5456",
            "w2_denominator": "12.0 * 8.3144 = 99.7728",
            "geometry": "1.732 * 0.36^2 = 0.2244672",
            "note": "0.2244672 = (приближённая sqrt3) * a^2 при a = 0.36 нм; "
                    "0.36 и 8.3144 в пуле есть, но отдельно в формуле не используются.",
        },
        "inputs_semantics": {
            "elements": "имена элементов как в вызове; NI/CO/FE (без учёта регистра) исключаются из x",
            "energy_gamma_j_mol": "первый double p3 (в runHighTemp читается из temp/strength.in)",
            "energy_gamma_prime_j_mol": "второй double p4 (тот же поток)",
            "warning": "смысл p3/p4 в коде не подписан; по статье это energy of formation "
                       "of the gamma phase и subsequent ordering energy to gamma' — "
                       "назначение [В], не [Н]",
        },
        "paper_equations": {
            "1": "W1 = W_AB - (W_AA - W_BB)/2",
            "2": "APB[hkl] = W1*a^-2*h/sqrt(h^2+k^2+l^2)",
            "3": "APB[111] = a^-2*(1/3)^(-1/2)*[W1 - 3W2 + 4W3 - ...]",
            "4": "APB[001] = a^-2*[-W2 + 4W3 - ...]",
            "read_from": "rendered PDF page 5 (6000x7765 px); text layer OCR garbles the fonts",
        },
        "example_1000K_from_TDB": {
            "description": "Ni3Al (Ni-25 at.% Al), T=1000 K; G из databases/jmatpro/Ni.tdb "
                           "через pycalphad 0.11.2 (calculate, points=site fractions); "
                           "p3 = G_form(FCC) = G_FCC(0.25) - 0.75*G_Ni^FCC - 0.25*G_Al^FCC; "
                           "p4 = G_form(GAMMA_PRIME) тем же способом; назначение [В]",
            "g_fcc_ni_pure_j_mol": -44814.72877641624,
            "g_fcc_al_pure_j_mol": -41915.275886138406,
            "g_fcc_x_al_0p25_j_mol": -78213.13825881104,
            "g_gamma_prime_ordered_j_mol": -80763.53400482658,
            "energy_gamma_j_mol": -34123.27270496426,
            "energy_gamma_prime_j_mol": -36673.6684509798,
            "ordering_energy_gamma_prime_minus_gamma_j_mol": -2550.395746015536,
            "w1_j_mol": 2205.4308459407657,
            "w2_j_mol": 906.0217715336229,
            "w3_j_mol": 367.57180765679425,
            "apb_111_j_m2": 0.05890105116345474,
        },
        "notes_ru": [
            "dCalcAPBE возвращает ТОЛЬКО APB[111]-комбинацию; APB[001] и [hkl] в exe не считаются.",
            "W3/W1 в коде = 0.125/0.75 = 1/6 — жёсткая замыкающая связь, в статье её нет.",
            "Множитель 0.013806/0.2244672/1000 не разлагается в a^-2(1/3)^(-1/2) статьи; "
            "функции apb_l12_* реализуют ур. 3-4 отдельно в Дж/м² через N_A.",
            "Пример 1000K — расчёт ThermoGar, НЕ выгрузка JMatPro GUI.",
        ],
    }


def build_sfe() -> dict[str, Any]:
    return {
        "schema": SCHEMA_SFE,
        "title_ru": "SFE из ΔG(fcc−hcp): [В]-реконструкция (в PDF только качественное утверждение)",
        "attribution": ATTR,
        "source": {
            "Creep.pdf": {
                "sha256": PDF["Creep.pdf"][1],
                "quote": "the gamma_SFE at the creep temperature is calculated from the "
                         "Gibbs free energy difference between fcc and hcp structures,11 "
                         "which is readily available by using a CALPHAD calculation.",
                "page": 3,
                "reference_11": "A.P. Miodownik, CALPHAD, 2 (1978), 207 (в PDF не приложен)",
            },
            "Ni-overview.pdf": {
                "sha256": PDF["Ni-overview.pdf"][1],
                "quote": "gamma_SFE at the creep temperature is calculated from the Gibbs "
                         "energy difference between fcc and hcp structures",
            },
            "CALPHAD-Ni-super.pdf": {
                "sha256": PDF["CALPHAD-Ni-super.pdf"][1],
                "note": "упоминает SFE только в введении и списке литературы; формулы SFE нет",
            },
        },
        "model": {
            "status": "[В]: в доступных PDF нет численного уравнения SFE; коэффициент "
                      "взят из открытой литературы (Olson–Cohen 1976, Miodownik 1978, "
                      "Allain 2004): γ = 2ρΔG + 2σ",
            "formula": "gamma_SFE = coefficient * (G_HCP_A3 - G_FCC_A1) / A_111 + 2 * sigma_interface",
            "a_from_vm": "a = (4*Vm/N_A)^(1/3)",
            "A_111": "sqrt(3)*a^2*N_A/4  (площадь плоскости (111) FCC на моль атомов)",
            "rho_111": "1/A_111 = 4/(sqrt(3)*a^2*N_A)  (моль/м^2)",
            "coefficient_default": 2.0,
            "coefficient_meaning": "2 — множитель классической формы γ=2ρΔG+2σ "
                                   "(две границы внутреннего дефекта упаковки)",
            "sigma_interface_j_m2": {
                "default": 0.0,
                "literature_range_mJ_m2": "5–15, чаще 8 (Allain 2004; Saeed-Akbari 2009; Curtze 2011)",
                "note": "энергия ОДНОЙ границы γ/ε; в формуле вклад 2·σ",
            },
            "assumptions": [
                "форма γ=2ρΔG+2σ по Olson–Cohen (Metall.Trans.A 7 (1976) 1897, DOI 10.1007/BF02659822)",
                "Miodownik CALPHAD 2 (1978) 207, DOI 10.1016/0364-5916(78)90010-X — тот же двухслойный смысл",
                "G_FCC и G_HCP — на моль атомов, при одном и том же составе и T",
                "Vm — молярный объём FCC-фазы из 27-Б, м^3/моль",
                "4 атома на элементарную ячейку FCC; плоскость (111)",
            ],
            "calibration_28z": [
                "coefficient=2.0: чистый Ag 300 K 17.9 мДж/м² против 16.3±1.7 (Cockayne et al. 1971)",
                "coefficient=2.0: чистый Cu 300 K 38.8 мДж/м² против 41±9 (Cockayne et al. 1971)",
                "чистый Ni 300 K 220.6 мДж/м² против 120–130 (Carter & Holmes 1977) — завышение из-за "
                "ненадёжной решёточной стабильности HCP в Ni.tdb, а не из-за коэффициента",
                "чистый Al — в Al.tdb нет HCP_A3 (чистая Al HCP не моделируется), SFE не считается",
            ],
            "not_verified": "сверки с JMatPro FaultBox/выгрузками JMatPro нет",
        },
        "constants": {
            "avogadro_per_mol": 6.02214076e23,
            "fcc_atoms_per_cell": 4.0,
            "coefficient_default": 2.0,
        },
        "example_pure_ni_1000K": {
            "description": "чистый Ni, 1000 K: GM(FCC_A1) и GM(HCP_A3) из databases/jmatpro/Ni.tdb "
                           "(pycalphad 0.11.2, calculate, components NI+VA); Vm FCC_A1 — 27-Б "
                           "molar_volume (phase_property, site fractions {NI:1},{VA:1})",
            "g_fcc_j_mol": -44814.72877641624,
            "g_hcp_j_mol": -40363.52877641624,
            "delta_g_hcp_minus_fcc_j_mol": 4451.200000000012,
            "molar_volume_fcc_m3_mol": 6.806965e-06,
            "lattice_parameter_m": 3.5624944970529857e-10,
            "molar_area_111_m2_per_mol": 33094.813858930065,
            "sfe_j_m2_coefficient_2": 0.2689968294714501,
        },
        "notes_ru": [
            "В исходных PDF нет численного уравнения SFE — только фраза о разности G(fcc) и G(hcp).",
            "Коэффициент 2.0 — из открытой литературы (Olson–Cohen 1976; Miodownik 1978; Allain 2004), "
            "не из JMatPro; это физический множитель двух границ дефекта, а не подгонка.",
            "Поэтому число 269.0 мДж/м² для чистого Ni@1000K (coefficient=2) — наш расчёт [В], а не JMatPro.",
            "Межфазный член 2·σ (σ≈5–15 мДж/м²) передаётся явно через sigma_interface_j_m2; по умолчанию 0.",
            "Модель HCP_A3 в TDB JMatPro — экстраполяция; для Ni/Fe завышает ΔG (см. calibration_28z).",
        ],
    }


# ---------------------------------------------------------------------------
# Coarsening (coarse.exe)
# ---------------------------------------------------------------------------
def build_coarsening(entries: dict[str, dict[str, str]], theta_count: int,
                     ife_count: int) -> dict[str, Any]:
    ife = tttconfig_ife_table(entries)
    return {
        "schema": SCHEMA_COARSEN,
        "title_ru": "LSW-укрупнение: dCoarsenRateCal и окружение из coarse.exe (JMatPro 7)",
        "attribution": ATTR,
        "source": {
            "exe": {"file": "coarse.exe", "bytes": COARSE_BYTES, "sha256": COARSE_SHA},
            "functions": {
                "dCoarsenRateCal": "0x40656c (x87 float10; 7 double args)",
                "_main": "0x404f1e",
                "ReadCoarIn": "0x4013de",
                "diffCalc/structure": "0x4087a0 -> diffCalc0 0x40890e",
            },
            "configs": {
                "tttconfig.def": {"bytes": TTT_BYTES, "sha256": TTT_SHA},
                "diffusion.def": {"bytes": DIFF_BYTES, "sha256": DIFF_SHA},
                "creep.def": {"bytes": CREEP_BYTES, "sha256": CREEP_SHA},
            },
            "paper": {
                "file": "docs/pdf/Coarsening.pdf",
                "title": "The coarsening kinetics of gamma' particles in nickel-based alloys",
                "authors": "X. Li, N. Saunders, A. P. Miodownik",
                "venue": "Metall. Mater. Trans. A 33A (2002) 3367",
                "sha256": PDF["Coarsening.pdf"][1],
                "eqs": "1 r^3-r0^3=k t; 5 k with phi; 6 sigma=alpha*DeltaHm",
            },
            "evidence": "results/wave27_e/evidence/coarse_dCoarsenRateCal.c, coarse_main.c, coarse_diffCalc0.c",
        },
        "constants": {
            "eight": 8.0,
            "nine": 9.0,
            "gas_constant": 8.3144,
            "exponent": 0.3333,
            "time_factor_s": 3600.0,
            "nanometres_per_metre": 1000000000.0,
            "return_factor": 2.0,
            "phi_main": 2.0,
            "hm_to_sigma": 7e-06,
            "missing_ife_fallback": 0.3,
        },
        "raw_double_pool_in_rdata": {
            "0x451310": 8.0, "0x451318": 9.0, "0x451320": 8.3144,
            "0x451328": 0.3333, "0x451330": 3600.0, "0x451338": 1000000000.0,
        },
        "formula_text": {
            "lsw_k": "k = 8*sigma*D_eff*N_alpha*(1-N_alpha)*Vm / (9*phi*(N_beta-N_alpha)^2*R*T)",
            "dCoarsenRateCal": "K_code = 2 * pow(k, 0.3333) * 1e9 * pow(3600.0, 0.3333)",
            "units": "k, м^3/с; K_code, нм*ч^(-1/3); sigma, Дж/м²; D_eff, м²/с; Vm, м³/моль; T, K",
            "note": "exe НЕ интегрирует r(t): он печатает коэффициент; 2 — из двух fadd st(0)",
        },
        "interfacial_energy": {
            "ni_based": "sigma = Hm * 7e-6 (литерал local_5c в _main); Hm — вход coarsening.in",
            "steel_based": "sigma = tttconfig[alloy,phase-IFE]; нет ключа -> 0 -> 0.3 Дж/м² "
                           "с предупреждением 'This type of carbide is not included yet!!!'",
            "tttconfig_theta_count": theta_count,
            "tttconfig_ife_count": ife_count,
            "alloys_with_ife": sorted(ife),
            "theta_note": "theta (угол смачивания KWN) coarse.exe НЕ читает; строки theta в "
                          "бинаре нет. Это параметр осаждения 27-Г, не укрупнения.",
            "handled_alloy_branches_in_main": [
                "Nickel Based Superalloy", "NiFe Based Superalloy", "Single Crystal",
                "Ferritic Stainless Steel", "Austenitic Stainless Steel",
                "Duplex Stainless Steel",
            ],
            "not_handled_by_main": [
                "Martensitic Stainless Steel (у него единственного есть IFE в tttconfig!)",
                "Cobalt Alloy", "Titanium Alloy", "Zirconium Alloy", "Aluminium Alloy",
            ],
            "tttconfig_ife": ife,
        },
        "nickel_based_solute_keys": {
            "matrix": ["Al_M", "Nb_M", "Ti_M"],
            "precipitate": ["Al", "Nb", "Ti"],
            "addresses": {
                "matrix": ["0x45107a", "0x45107f", "0x451084"],
                "precipitate": ["0x451089", "0x45108c", "0x45108f"],
            },
            "note": "ReadCoarIn суммирует xCom по этим ключам; списки различаются для других фаз/семейств",
        },
        "diffusion_diffcalc0": {
            "keys": "Diff-<structure>,<element>-D0 / -Q; <structure>,DRatio-A (creep.def); "
                    "alloy->structure: alloy_map in configs/jmatpro_creep/diffusion.json",
            "averaging": "D0_avg=sum(x_i*D0_i)/sum(x_i) over ALL elements with x_i>0; "
                         "missing element contributes 0 to numerator and is counted in denominator",
            "D": "D = D0_avg*exp(-Q_avg/(R*T)) + (D0_avg/DRatio)*exp(-(Q_avg/2)/(R*T)), R=8.3144",
            "difference_from_27V": "27-В effective_diffusivity normalizes ONLY over covered elements",
        },
        "notes_ru": [
            "Показатель 0.3333 — литерал, не 1/3 (подтверждено пулом double 0x451328).",
            "phi=2.0 передаётся из _main как param_5; статья называет эту величину phi.",
            "Martensitic Stainless Steel не входит в ветви _main: его 7 IFE-записей не используются.",
            "For Ni-based: sigma=7e-6*Hm; Hm — DeltaHm из статьи; код его не считает.",
        ],
    }


# ---------------------------------------------------------------------------
# Fatigue (Strain_life_relationship.pdf, Tables 1-3)
# ---------------------------------------------------------------------------
def _rows_hastelloy() -> list[dict[str, float]]:
    temps = [816.0, 871.0, 927.0, 982.0]
    sig = [578.7, 515.1, 369.8, 256.7]
    e = [151.4, 145.9, 141.8, 137.8]
    eps = [0.49, 0.81, 0.81, 0.81]
    return [{"temperature_c": t, "sigma_f_prime_mpa": s, "youngs_modulus_gpa": gg,
             "epsilon_f_prime": ep, "b": -0.07, "c": -0.75}
            for t, s, gg, ep in zip(temps, sig, e, eps)]


def _rows_haynes() -> list[dict[str, float]]:
    temps = [816.0, 871.0, 927.0, 982.0]
    sig = [608.5, 512.9, 362.0, 254.7]
    e = [173.9, 166.1, 162.5, 158.9]
    eps = [0.48, 0.77, 0.77, 0.77]
    return [{"temperature_c": t, "sigma_f_prime_mpa": s, "youngs_modulus_gpa": gg,
             "epsilon_f_prime": ep, "b": -0.07, "c": -0.9}
            for t, s, gg, ep in zip(temps, sig, e, eps)]


def _rows_304() -> list[dict[str, Any]]:
    """Table 3, в порядке печати PDF (12 строк)."""
    raw = [
        # cpm, T, total strain %, cycles, strain rate, E, sigma_f', eps_f', b, c
        (10.0, 430.0, 0.06, 100.0, 0.02, 166.4, 621.4, 0.34, -0.087, -0.45),
        (10.0, 430.0, 0.0025, 1000000.0, 0.0008, 166.4, 579.6, 0.35, -0.087, -0.45),
        (10.0, 650.0, 0.06, 100.0, 0.02, 150.0, 482.8, 0.36, -0.087, -0.45),
        (10.0, 650.0, 0.0011, 1000000.0, 0.0004, 150.0, 438.4, 0.37, -0.087, -0.45),
        (10.0, 816.0, 0.06, 100.0, 0.02, 137.5, 370.9, 0.36, -0.087, -0.45),
        (10.0, 816.0, 0.0011, 1000000.0, 0.0004, 137.5, 217.8, 0.51, -0.087, -0.45),
        (0.001, 430.0, 0.05, 100.0, 2e-06, 166.4, 505.9, 0.37, -0.087, -0.45),
        (0.001, 430.0, 0.0025, 1000000.0, 8e-08, 166.4, 464.6, 0.37, -0.087, -0.45),
        (0.001, 650.0, 0.02, 100.0, 7e-07, 150.0, 210.3, 0.22, -0.087, -0.45),
        (0.001, 650.0, 0.0005, 1000000.0, 2e-08, 150.0, 120.1, 0.09, -0.087, -0.45),
        (0.001, 816.0, 0.01, 100.0, 3e-07, 137.5, 50.1, 0.18, -0.087, -0.45),
        (0.001, 816.0, 0.0005, 1000000.0, 2e-08, 137.5, 31.7, 0.09, -0.087, -0.45),
    ]
    return [{
        "frequency_cpm": cpm, "temperature_c": t,
        "total_strain_percent": strain, "cycles_at_total_strain": cycles,
        "strain_rate_per_s": rate, "youngs_modulus_gpa": e,
        "sigma_f_prime_mpa": s, "epsilon_f_prime": ep, "b": b, "c": c,
    } for cpm, t, strain, cycles, rate, e, s, ep, b, c in raw]


def build_fatigue() -> dict[str, Any]:
    return {
        "schema": SCHEMA_FATIGUE,
        "title_ru": "Малоцикловая усталость Coffin–Manson: формула и таблицы из PDF (без кода exe)",
        "attribution": ATTR,
        "source": {
            "pdf": {
                "file": "docs/pdf/Strain_life_relationship.pdf",
                "title": "Modelling the strain-life relationship of commercial alloys",
                "authors": "Z. Guo, N. Saunders, P. Miodownik, J.-P. Schille",
                "venue": "CREEP8 / PVP2007-26074, San Antonio, 2007",
                "bytes": PDF["Strain_life_relationship.pdf"][0],
                "sha256": PDF["Strain_life_relationship.pdf"][1],
            },
            "help": {
                "fatiguebox.html": "First a calculation is made on the same basis as for the "
                                   "High Temperature Strength calculations ... Then inputs: "
                                   "Strain amplitude (%), Loading frequency (Hz), Temperature",
                "fatigueplot.html": "The plot simulation tab ... taking into account the "
                                    "remaining b and c parameters which remain user-defined. "
                                    "The values of these parameters can be set in the bottom toolbar.",
            },
            "code_search": "строки fatigue/Coffin/Manson есть только в JMatPro.exe "
                           "(Excelsior JET native image; классы FatiguePlot/FatigueTweaker/"
                           "fatigueCalc); нативные модули её не содержат. Не декомпилировался.",
        },
        "formula": {
            "strain_life": "Δε/2 = (σf'/E)*(2N)^b + εf'*(2N)^c",
            "cyclic": "Δε/2 = Δσ/(2E) + (Δσ/(2K'))^(1/n')",
            "units": "σf', σu, E в МПа (в коде E ГПа→МПа×1000); Δε, εf' безразмерные; N циклы; 2N обращения",
        },
        "parameter_rules_from_pdf": {
            "sigma_f_prime": "в расчётах статьи σf' = σu (предел прочности) — текст стр. 3-4; "
                             "в таблицах 1-2 сноска '* calculated from high temperature yield "
                             "stress' противоречит тексту",
            "epsilon_f_prime": "εf' = εf (пластичность разрушения, fracture ductility)",
            "b_c": "константы-фиты для сплава, независимы от T и скорости в рамках статьи",
            "b_c_are_user_defined_in_GUI": "да — fatigueplot.html: b and c remain user-defined, "
                                           "set in bottom toolbar; JMatPro их не подбирает",
            "equivalent_strain_rate": "в статье '2∆ε/ν', ν — частота; из примеров (Δε=0.01, "
                                      "1 Гц -> 0.02 с^-1) следует 2·Δε·ν; в модуль не входит",
        },
        "fit_exponents": {
            "Hastelloy X": {"b": -0.07, "c": -0.75},
            "Haynes 230": {"b": -0.07, "c": -0.9},
            "Stainless Steel 304": {"b": -0.087, "c": -0.45},
        },
        "presets": {
            "Hastelloy X": {
                "source": "Table 1 (p. 4); sigma_f' in MPa, E GPa, eps_f' -, b,c -",
                "rows": _rows_hastelloy(),
            },
            "Haynes 230": {
                "source": "Table 2 (p. 4)",
                "rows": _rows_haynes(),
            },
            "Stainless Steel 304": {
                "source": "Table 3 (p. 4-5), 12 rows in printed order",
                "rows": _rows_304(),
            },
        },
        "notes_ru": [
            "Никакого кода Coffin–Manson в нативных exe нет: модель — только формула/таблицы PDF.",
            "b,c — фиты пользователя; пресеты — только иллюстрации из PDF, не свойства конкретной марки.",
            "σf'=σu, εf'=εf — подход статьи; самостоятельного расчёта σu/εf здесь нет.",
            "Таблица 3 содержит строки разных частот (10 и 0.001 cpm) при одних T; row 0-based.",
        ],
    }


def export_all(configs_root: Path, jmatpro_dir: Path) -> None:
    entries, theta, ife, _ = read_tttconfig(jmatpro_dir / "configs" / "tttconfig.def")
    sfe_dir = configs_root / "jmatpro_sfe"
    coarsen_dir = configs_root / "jmatpro_coarsening"
    fatigue_dir = configs_root / "jmatpro_fatigue"
    for directory in (sfe_dir, coarsen_dir, fatigue_dir):
        directory.mkdir(parents=True, exist_ok=True)

    _dump(sfe_dir / "apb.json", build_apb())
    _dump(sfe_dir / "sfe.json", build_sfe())
    _manifest(sfe_dir, SCHEMA_MANIFEST["sfe"], ["apb.json", "sfe.json"], {
        "heist.exe": {"sha256": HEIST_SHA, "bytes": HEIST_BYTES},
        "CALPHAD-Ni-super.pdf": {"sha256": PDF["CALPHAD-Ni-super.pdf"][1]},
        "Creep.pdf": {"sha256": PDF["Creep.pdf"][1]},
        "Ni-overview.pdf": {"sha256": PDF["Ni-overview.pdf"][1]},
    })

    _dump(coarsen_dir / "coarsening.json", build_coarsening(entries, theta, ife))
    _manifest(coarsen_dir, SCHEMA_MANIFEST["coarsening"], ["coarsening.json"], {
        "coarse.exe": {"sha256": COARSE_SHA, "bytes": COARSE_BYTES},
        "tttconfig.def": {"sha256": TTT_SHA, "bytes": TTT_BYTES},
        "diffusion.def": {"sha256": DIFF_SHA, "bytes": DIFF_BYTES},
        "creep.def": {"sha256": CREEP_SHA, "bytes": CREEP_BYTES},
        "Coarsening.pdf": {"sha256": PDF["Coarsening.pdf"][1]},
    })

    _dump(fatigue_dir / "fatigue.json", build_fatigue())
    _manifest(fatigue_dir, SCHEMA_MANIFEST["fatigue"], ["fatigue.json"], {
        "Strain_life_relationship.pdf": {
            "sha256": PDF["Strain_life_relationship.pdf"][1],
            "bytes": PDF["Strain_life_relationship.pdf"][0],
        },
    })


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", default=str(ROOT / "configs"))
    parser.add_argument("--jmatpro", default=str(DEFAULT_JMATPRO))
    args = parser.parse_args()
    export_all(Path(args.out), Path(args.jmatpro))
    print("wave27_e configs written under", args.out)


if __name__ == "__main__":
    main()

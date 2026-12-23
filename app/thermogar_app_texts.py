"""Тексты и умолчания головного сценария ThermoGar.

BL-57, разрез app/ThermoGar_app.py, шаг «тексты и умолчания» (20-Д). Константы
перенесены из головного сценария без изменений: строки — байт в байт,
комментарии — вместе со своими константами. Модуль только задаёт значения:
ни Streamlit, ни расчёта.
"""

from thermogar_physical import PHYSICAL_OVERRIDES_ENV


DATABASE_DEFINITIONS = {
    "ni": {
        "label": "Никелевые сплавы — mc_ni 2.036",
        "relative_path": (
            "databases/converted/"
            "mc_ni_v2036_with_mobility.garcalc.tdb"
        ),
        "default_balance": "NI",
        "default_composition": "Al=15",
        "default_units": "at",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 1200.0,
        "default_t_step": 25.0,
    },
    "fe": {
        "label": "Стали и Fe-сплавы — mc_fe 2.062",
        "relative_path": (
            "databases/converted/fe/"
            "mc_fe_v2062_with_mobility.thermogar.tdb"
        ),
        "default_balance": "FE",
        "default_composition": (
            "C=0.20, Cr=11.5, Ni=0.7"
        ),
        "default_units": "wt",
        "default_temperature": 700.0,
        # Решение владельца 25.09.2026, п. 10 (5): 500–900 °C шагом 100.
        "default_t_min": 500.0,
        "default_t_max": 900.0,
        "default_t_step": 100.0,
    },
    "al": {
        "label": "Алюминиевые сплавы — mc_al 2.037",
        "relative_path": (
            "databases/converted/al/"
            "mc_al_v2037_with_mobility.thermogar.tdb"
        ),
        "default_balance": "AL",
        "default_composition": "Cu=4",
        "default_units": "at",
        "default_temperature": 500.0,
        "default_t_min": 200.0,
        "default_t_max": 700.0,
        "default_t_step": 25.0,
    },
    # 28-А: 11 термобаз JMatPro. Подписи — черновики без слова «JMatPro»
    # (интерфейс чистый); источник и атрибуция — в руководстве пользователя.
    # Умолчания — минимальные (чистый элемент-основа), чтобы база считалась
    # сразу; быстрые наборы фаз для них не заданы (автонабор, 24-А).
    "jm_fe": {
        "label": "Железо и сплавы — база Fe",
        "relative_path": "databases/jmatpro/Fe.tdb",
        "default_balance": "FE",
        "default_composition": "",
        "default_units": "wt",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 900.0,
        "default_t_step": 100.0,
    },
    "jm_ss": {
        "label": "Нержавеющие стали — база ss",
        "relative_path": "databases/jmatpro/ss.tdb",
        "default_balance": "FE",
        "default_composition": "",
        "default_units": "wt",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 900.0,
        "default_t_step": 100.0,
    },
    "jm_gs": {
        "label": "Углеродистые стали — база gs",
        "relative_path": "databases/jmatpro/gs.tdb",
        "default_balance": "FE",
        "default_composition": "",
        "default_units": "wt",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 900.0,
        "default_t_step": 100.0,
    },
    "jm_ci": {
        "label": "Чугуны — база ci",
        "relative_path": "databases/jmatpro/ci.tdb",
        "default_balance": "FE",
        "default_composition": "",
        "default_units": "wt",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 900.0,
        "default_t_step": 100.0,
    },
    "jm_ni": {
        "label": "Никелевые сплавы — база Ni",
        "relative_path": "databases/jmatpro/Ni.tdb",
        "default_balance": "NI",
        "default_composition": "",
        "default_units": "at",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 1200.0,
        "default_t_step": 25.0,
    },
    "jm_al": {
        "label": "Алюминиевые сплавы — база Al",
        "relative_path": "databases/jmatpro/Al.tdb",
        "default_balance": "AL",
        "default_composition": "",
        "default_units": "at",
        "default_temperature": 500.0,
        "default_t_min": 200.0,
        "default_t_max": 700.0,
        "default_t_step": 25.0,
    },
    "jm_mg": {
        "label": "Магниевые сплавы — база Mg",
        "relative_path": "databases/jmatpro/Mg.tdb",
        "default_balance": "MG",
        "default_composition": "",
        "default_units": "at",
        "default_temperature": 400.0,
        "default_t_min": 200.0,
        "default_t_max": 650.0,
        "default_t_step": 25.0,
    },
    "jm_ti": {
        "label": "Титановые сплавы — база Ti",
        "relative_path": "databases/jmatpro/Ti.tdb",
        "default_balance": "TI",
        "default_composition": "",
        "default_units": "wt",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 1200.0,
        "default_t_step": 25.0,
    },
    "jm_zr": {
        "label": "Циркониевые сплавы — база Zr",
        "relative_path": "databases/jmatpro/Zr.tdb",
        "default_balance": "ZR",
        "default_composition": "",
        "default_units": "wt",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 1200.0,
        "default_t_step": 25.0,
    },
    "jm_co": {
        "label": "Кобальтовые сплавы — база Co",
        "relative_path": "databases/jmatpro/Co.tdb",
        "default_balance": "CO",
        "default_composition": "",
        "default_units": "at",
        "default_temperature": 700.0,
        "default_t_min": 500.0,
        "default_t_max": 1200.0,
        "default_t_step": 25.0,
    },
    "jm_solder": {
        "label": "Припои — база Solder",
        "relative_path": "databases/jmatpro/Solder.tdb",
        "default_balance": "SN",
        "default_composition": "",
        "default_units": "wt",
        "default_temperature": 250.0,
        "default_t_min": 100.0,
        "default_t_max": 350.0,
        "default_t_step": 25.0,
    },
}

# 30-Е: база по умолчанию для нового сеанса (без сохранённого выбора) —
# никелевая JMatPro. Решение владельца 19.12.2026; выбор пользователя в
# сеансе и загрузка проекта/марки/истории этот ключ не переписывают.
DEFAULT_DATABASE_KEY = "jm_ni"


# thermogar_database_guard.FE_PROFILE_LABELS всё ещё называет канонический
# профиль «диагностическим». В 0.3.0 сталь — обычная рабочая база, поэтому в
# таблицах приложения показывается нейтральная формулировка.
FE_PROFILE_UI_LABEL = "mc_fe 2.062, профиль thermogar_patch (C15_LAVES исключена)"


SOLIDIFICATION_DEFAULTS = {
    "ni": {
        "start_temperature_c": 1800.0,
        "step_temperature_c": 10.0,
    },
    "fe": {
        "start_temperature_c": 1500.0,
        "step_temperature_c": 10.0,
    },
    "al": {
        "start_temperature_c": 850.0,
        "step_temperature_c": 5.0,
    },
    # 29-Б: 11 баз jm_* (паспорта 28-А). Старт — выше liquidus базы/сплава,
    # чтобы первый расчёт начинался практически с однофазного расплава;
    # автостарт в интерфейсе всё равно может поднять температуру.
    "jm_fe": {
        "start_temperature_c": 1500.0,
        "step_temperature_c": 10.0,
    },
    "jm_ss": {
        "start_temperature_c": 1500.0,
        "step_temperature_c": 10.0,
    },
    "jm_gs": {
        "start_temperature_c": 1500.0,
        "step_temperature_c": 10.0,
    },
    "jm_ci": {
        "start_temperature_c": 1400.0,
        "step_temperature_c": 10.0,
    },
    "jm_ni": {
        "start_temperature_c": 1600.0,
        "step_temperature_c": 10.0,
    },
    "jm_al": {
        "start_temperature_c": 850.0,
        "step_temperature_c": 5.0,
    },
    "jm_mg": {
        "start_temperature_c": 700.0,
        "step_temperature_c": 5.0,
    },
    "jm_ti": {
        "start_temperature_c": 1750.0,
        "step_temperature_c": 10.0,
    },
    "jm_zr": {
        "start_temperature_c": 1950.0,
        "step_temperature_c": 10.0,
    },
    "jm_co": {
        "start_temperature_c": 1600.0,
        "step_temperature_c": 10.0,
    },
    "jm_solder": {
        "start_temperature_c": 300.0,
        "step_temperature_c": 5.0,
    },
}


SOLIDIFICATION_METHOD_LABELS = {
    "equilibrium": "Равновесное",
    "scheil": "Scheil–Gulliver",
}


ENERGY_DEFAULTS = {
    "ni": {
        "phases": ["FCC_A1", "GAMMA_PRIME", "LIQUID"],
        "driving_phase": "GAMMA_PRIME",
        "tzero_phases": ["FCC_A1", "GAMMA_PRIME"],
        "variable_element": "AL",
        "c_min": 0.0,
        "c_max": 25.0,
        "c_step": 1.0,
        "units": "at",
        "t_min": 300.0,
        "t_max": 1700.0,
        "t_step": 25.0,
        "tzero_t_min": 300.0,
        "tzero_t_max": 1700.0,
    },
    "fe": {
        "phases": ["BCC_B2", "FCC_A1", "LIQUID"],
        "driving_phase": "FCC_A1",
        "tzero_phases": ["BCC_B2", "FCC_A1"],
        "variable_element": "C",
        "c_min": 0.0,
        "c_max": 2.0,
        "c_step": 0.1,
        "units": "wt",
        "t_min": 300.0,
        "t_max": 1700.0,
        "t_step": 25.0,
        # 2В (26.09.2026): окно T₀ на одной ветке α/γ.
        "tzero_t_min": 200.0,
        "tzero_t_max": 950.0,
    },
    "al": {
        "phases": ["GP_MAT", "LIQUID"],
        "driving_phase": "LIQUID",
        "tzero_phases": ["GP_MAT", "LIQUID"],
        "variable_element": "CU",
        "c_min": 0.0,
        "c_max": 15.0,
        "c_step": 0.5,
        "units": "at",
        "t_min": 100.0,
        "t_max": 1000.0,
        "t_step": 10.0,
        "tzero_t_min": 100.0,
        "tzero_t_max": 1000.0,
    },
    # 29-Б: имена фаз — из pycalphad Database для соответствующего TDB
    # (не из баз ni/fe/al: например, в jm_fe нет BCC_B2, а есть BCC_A2).
    # Диапазоны — рабочие окна интерфейса, а не аттестованные границы базы.
    "jm_fe": {
        "phases": ["BCC_A2", "FCC_A1", "LIQUID"],
        "driving_phase": "FCC_A1",
        "tzero_phases": ["BCC_A2", "FCC_A1"],
        "variable_element": "C",
        "c_min": 0.0,
        "c_max": 2.0,
        "c_step": 0.1,
        "units": "wt",
        "t_min": 300.0,
        "t_max": 1700.0,
        "t_step": 25.0,
        "tzero_t_min": 200.0,
        "tzero_t_max": 950.0,
    },
    "jm_ss": {
        "phases": ["BCC_A2", "FCC_A1", "LIQUID", "SIGMA"],
        "driving_phase": "FCC_A1",
        "tzero_phases": ["BCC_A2", "FCC_A1"],
        "variable_element": "CR",
        "c_min": 10.0,
        "c_max": 30.0,
        "c_step": 1.0,
        "units": "wt",
        "t_min": 300.0,
        "t_max": 1600.0,
        "t_step": 25.0,
        "tzero_t_min": 600.0,
        "tzero_t_max": 1200.0,
    },
    "jm_gs": {
        "phases": ["BCC_A2", "FCC_A1", "LIQUID", "CEMENTITE"],
        "driving_phase": "FCC_A1",
        "tzero_phases": ["BCC_A2", "FCC_A1"],
        "variable_element": "C",
        "c_min": 0.0,
        "c_max": 2.0,
        "c_step": 0.1,
        "units": "wt",
        "t_min": 300.0,
        "t_max": 1700.0,
        "t_step": 25.0,
        "tzero_t_min": 200.0,
        "tzero_t_max": 950.0,
    },
    "jm_ci": {
        "phases": ["BCC_A2", "FCC_A1", "LIQUID", "GRAPHITE"],
        "driving_phase": "FCC_A1",
        "tzero_phases": ["BCC_A2", "FCC_A1"],
        "variable_element": "C",
        "c_min": 2.0,
        "c_max": 4.5,
        "c_step": 0.1,
        "units": "wt",
        "t_min": 300.0,
        "t_max": 1500.0,
        "t_step": 25.0,
        "tzero_t_min": 600.0,
        "tzero_t_max": 1100.0,
    },
    "jm_ni": {
        "phases": ["FCC_A1", "GAMMA_PRIME", "LIQUID"],
        "driving_phase": "GAMMA_PRIME",
        "tzero_phases": ["FCC_A1", "GAMMA_PRIME"],
        "variable_element": "AL",
        "c_min": 0.0,
        "c_max": 25.0,
        "c_step": 1.0,
        "units": "at",
        "t_min": 300.0,
        "t_max": 1700.0,
        "t_step": 25.0,
        "tzero_t_min": 300.0,
        "tzero_t_max": 1700.0,
    },
    "jm_al": {
        "phases": ["FCC_A1", "LIQUID", "AL2CU"],
        "driving_phase": "LIQUID",
        "tzero_phases": ["FCC_A1", "LIQUID"],
        "variable_element": "CU",
        "c_min": 0.0,
        "c_max": 15.0,
        "c_step": 0.5,
        "units": "at",
        "t_min": 100.0,
        "t_max": 1000.0,
        "t_step": 10.0,
        "tzero_t_min": 100.0,
        "tzero_t_max": 1000.0,
    },
    "jm_mg": {
        "phases": ["HCP_A3", "LIQUID", "MG17AL12"],
        "driving_phase": "LIQUID",
        "tzero_phases": ["HCP_A3", "LIQUID"],
        "variable_element": "AL",
        "c_min": 0.0,
        "c_max": 12.0,
        "c_step": 0.5,
        "units": "wt",
        "t_min": 100.0,
        "t_max": 700.0,
        "t_step": 10.0,
        "tzero_t_min": 100.0,
        "tzero_t_max": 700.0,
    },
    "jm_ti": {
        "phases": ["HCP_A3", "BCC_A2", "LIQUID"],
        "driving_phase": "BCC_A2",
        "tzero_phases": ["HCP_A3", "BCC_A2"],
        "variable_element": "AL",
        "c_min": 0.0,
        "c_max": 10.0,
        "c_step": 0.5,
        "units": "wt",
        "t_min": 300.0,
        "t_max": 1700.0,
        "t_step": 25.0,
        "tzero_t_min": 400.0,
        "tzero_t_max": 1200.0,
    },
    "jm_zr": {
        "phases": ["HCP_A3", "BCC_A2", "LIQUID"],
        "driving_phase": "BCC_A2",
        "tzero_phases": ["HCP_A3", "BCC_A2"],
        "variable_element": "SN",
        "c_min": 0.0,
        "c_max": 3.0,
        "c_step": 0.1,
        "units": "wt",
        "t_min": 300.0,
        "t_max": 1800.0,
        "t_step": 25.0,
        "tzero_t_min": 400.0,
        "tzero_t_max": 1200.0,
    },
    "jm_co": {
        "phases": ["HCP_A3", "FCC_A1", "LIQUID", "GAMMA_PRIME"],
        "driving_phase": "FCC_A1",
        "tzero_phases": ["HCP_A3", "FCC_A1"],
        "variable_element": "CR",
        "c_min": 0.0,
        "c_max": 30.0,
        "c_step": 1.0,
        "units": "wt",
        "t_min": 300.0,
        "t_max": 1600.0,
        "t_step": 25.0,
        "tzero_t_min": 300.0,
        "tzero_t_max": 1200.0,
    },
    "jm_solder": {
        "phases": ["BCT_A5", "LIQUID", "CU41SN11"],
        "driving_phase": "LIQUID",
        "tzero_phases": ["BCT_A5", "LIQUID"],
        "variable_element": "CU",
        "c_min": 0.0,
        "c_max": 5.0,
        "c_step": 0.1,
        "units": "wt",
        "t_min": 100.0,
        "t_max": 350.0,
        "t_step": 10.0,
        "tzero_t_min": 100.0,
        "tzero_t_max": 350.0,
    },
}


PHASE_EXPLANATIONS = {
    "ni": {
        "FCC_A1": "γ-матрица, ГЦК",
        "GAMMA_PRIME": "γ′-упрочняющая фаза",
        "LIQUID": "расплав",
        "BCC_B2": "B2 / связанная ОЦК-модель",
        "NIAL": "интерметаллид NiAl",
        "DELTA": "δ-фаза",
        "ETA": "η-фаза",
        "SIGMA": "σ-фаза",
        "LAVES": "фаза Лавеса",
        "LAV_C14": "фаза Лавеса C14",
        "CEMENTITE": "цементит",
        "GRAPHITE": "графит",
    },
    "fe": {
        "BCC_B2": "феррит / связанная ОЦК-модель A2–B2",
        "BCC_A2": "феррит / ОЦК",
        "FCC_A1": "аустенит / ГЦК",
        "CEMENTITE": "цементит Fe₃C",
        "GRAPHITE": "графит",
        "LIQUID": "расплав",
        "HCP_A3": "ГПУ-фаза",
        "SIGMA": "σ-фаза",
        "M23C6": "карбид M₂₃C₆",
        "M6C": "карбид M₆C",
        "MC": "карбид MC",
    },
    "al": {
        "FCCAL": "алюминиевая матрица, ГЦК",
        "FCC_A1": "ГЦК-твёрдый раствор",
        "GP_MAT": (
            "связанная модель Al-матрицы / GP-зон; "
            "название само по себе не означает 100 % GP-зон"
        ),
        "THETA_AL2CU": "равновесная θ-фаза Al₂Cu",
        "THETA_PRIME": "метастабильная θ′-фаза",
        "LIQUID": "расплав",
        "MG2SI_B": "равновесная фаза Mg₂Si",
        "MG5SI6_B_DP": "метастабильная β″-фаза Mg₅Si₆",
        "AL3SC": "упрочняющая фаза Al₃Sc",
        "AL3ZR": "фаза Al₃Zr",
        "L12AL3ZR": "когерентная L1₂-фаза Al₃Zr",
        "AL3TI": "интерметаллид Al₃Ti",
        "SI_DIAMOND_A4": "кремний",
        "DIAMOND_A4": "кремний, алмазная решётка",
    },
}


BINARY_DIAGRAM_DEFAULTS = {
    "ni": {
        "left": "NI",
        "right": "AL",
        "units": "at",
        "c_min": 0.0,
        "c_max": 35.0,
        "c_step": 1.0,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "fe": {
        "left": "FE",
        "right": "C",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 6.7,
        "c_step": 0.1,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "al": {
        "left": "AL",
        "right": "CU",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 55.0,
        "c_step": 1.0,
        "t_min": 200.0,
        "t_max": 800.0,
        "t_step": 10.0,
    },
    # 29-Б: бинарные системы jm_* — элементы обеих вершин из паспорта базы.
    "jm_fe": {
        "left": "FE",
        "right": "C",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 6.7,
        "c_step": 0.1,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "jm_ss": {
        "left": "FE",
        "right": "CR",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 30.0,
        "c_step": 1.0,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "jm_gs": {
        "left": "FE",
        "right": "C",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 6.7,
        "c_step": 0.1,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "jm_ci": {
        "left": "FE",
        "right": "C",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 6.7,
        "c_step": 0.1,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "jm_ni": {
        "left": "NI",
        "right": "AL",
        "units": "at",
        "c_min": 0.0,
        "c_max": 35.0,
        "c_step": 1.0,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "jm_al": {
        "left": "AL",
        "right": "CU",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 55.0,
        "c_step": 1.0,
        "t_min": 200.0,
        "t_max": 800.0,
        "t_step": 10.0,
    },
    "jm_mg": {
        "left": "MG",
        "right": "AL",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 35.0,
        "c_step": 1.0,
        "t_min": 200.0,
        "t_max": 700.0,
        "t_step": 10.0,
    },
    "jm_ti": {
        "left": "TI",
        "right": "AL",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 50.0,
        "c_step": 1.0,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "jm_zr": {
        "left": "ZR",
        "right": "SN",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 10.0,
        "c_step": 0.25,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "jm_co": {
        "left": "CO",
        "right": "CR",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 40.0,
        "c_step": 1.0,
        "t_min": 400.0,
        "t_max": 1600.0,
        "t_step": 10.0,
    },
    "jm_solder": {
        "left": "SN",
        "right": "AG",
        "units": "wt",
        "c_min": 0.0,
        "c_max": 10.0,
        "c_step": 0.5,
        "t_min": 100.0,
        "t_max": 400.0,
        "t_step": 10.0,
    },
}


# «Изменение состава»: изменяемый элемент по умолчанию и его «от / до / шаг»
# в единицах базы (решение владельца 25.09.2026, п. 10: 6 — сталь, 7 — Al).
# Для других элементов и для ni — прежние 0 / 20 / шаг 1 (сталь — 10).
CONCENTRATION_SCAN_DEFAULTS = {
    "fe": {"variable": "C", "c_min": 0.1, "c_max": 0.5, "c_step": 0.1},
    "al": {"variable": "CU", "c_min": 1.0, "c_max": 5.0, "c_step": 1.0},
}


# Шаги по умолчанию подобраны так, чтобы «нажал и получил» укладывалось в
# одну-две минуты на этой машине. Более подробную сетку пользователь
# задаёт вручную теми же полями.
ISOPLETH_DEFAULTS = {
    # Решение владельца 25.09.2026, п. 10 (8Б): Al 0–30 ат.% шагом 2, Cr=8,
    # 625–1625 °C шагом 50.
    "ni": {
        "variable": "AL",
        "fixed": "CR=8",
        "c_min": 0.0,
        "c_max": 30.0,
        "c_step": 2.0,
        "t_min": 625.0,
        "t_max": 1625.0,
        "t_step": 50.0,
    },
    "fe": {
        "variable": "C",
        "fixed": "CR=18, NI=8",
        "c_min": 0.0,
        "c_max": 1.5,
        "c_step": 0.25,
        "t_min": 600.0,
        "t_max": 1200.0,
        "t_step": 25.0,
    },
    "al": {
        "variable": "CU",
        "fixed": "MG=1, SI=1",
        "c_min": 0.0,
        "c_max": 6.0,
        "c_step": 0.5,
        "t_min": 300.0,
        "t_max": 700.0,
        "t_step": 25.0,
    },
    # 29-Б: многокомпонентные сечения jm_* — переменный и постоянные
    # элементы из паспорта базы (единицы сечения — ат.%).
    "jm_fe": {
        "variable": "C",
        "fixed": "CR=18, NI=8",
        "c_min": 0.0,
        "c_max": 1.5,
        "c_step": 0.25,
        "t_min": 600.0,
        "t_max": 1200.0,
        "t_step": 25.0,
    },
    "jm_ss": {
        "variable": "C",
        "fixed": "CR=18, NI=8",
        "c_min": 0.0,
        "c_max": 1.5,
        "c_step": 0.25,
        "t_min": 600.0,
        "t_max": 1200.0,
        "t_step": 25.0,
    },
    "jm_gs": {
        "variable": "C",
        "fixed": "MN=1, SI=0.3",
        "c_min": 0.0,
        "c_max": 1.5,
        "c_step": 0.25,
        "t_min": 600.0,
        "t_max": 1200.0,
        "t_step": 25.0,
    },
    "jm_ci": {
        "variable": "C",
        "fixed": "SI=2.5, MN=0.7",
        "c_min": 2.0,
        "c_max": 4.5,
        "c_step": 0.25,
        "t_min": 600.0,
        "t_max": 1300.0,
        "t_step": 25.0,
    },
    "jm_ni": {
        "variable": "AL",
        "fixed": "CR=8",
        "c_min": 0.0,
        "c_max": 30.0,
        "c_step": 2.0,
        "t_min": 625.0,
        "t_max": 1625.0,
        "t_step": 50.0,
    },
    "jm_al": {
        "variable": "CU",
        "fixed": "MG=1, SI=1",
        "c_min": 0.0,
        "c_max": 6.0,
        "c_step": 0.5,
        "t_min": 300.0,
        "t_max": 700.0,
        "t_step": 25.0,
    },
    "jm_mg": {
        "variable": "AL",
        "fixed": "ZN=1, MN=0.3",
        "c_min": 0.0,
        "c_max": 10.0,
        "c_step": 0.5,
        "t_min": 250.0,
        "t_max": 650.0,
        "t_step": 25.0,
    },
    "jm_ti": {
        "variable": "AL",
        "fixed": "V=4",
        "c_min": 0.0,
        "c_max": 10.0,
        "c_step": 0.5,
        "t_min": 400.0,
        "t_max": 1200.0,
        "t_step": 25.0,
    },
    "jm_zr": {
        "variable": "SN",
        "fixed": "FE=0.2, CR=0.1",
        "c_min": 0.0,
        "c_max": 3.0,
        "c_step": 0.1,
        "t_min": 400.0,
        "t_max": 1100.0,
        "t_step": 25.0,
    },
    "jm_co": {
        "variable": "CR",
        "fixed": "NI=10",
        "c_min": 0.0,
        "c_max": 30.0,
        "c_step": 1.0,
        "t_min": 600.0,
        "t_max": 1500.0,
        "t_step": 25.0,
    },
    "jm_solder": {
        "variable": "CU",
        "fixed": "AG=3",
        "c_min": 0.0,
        "c_max": 2.0,
        "c_step": 0.1,
        "t_min": 150.0,
        "t_max": 350.0,
        "t_step": 10.0,
    },
}


TERNARY_DIAGRAM_DEFAULTS = {
    "ni": {
        "x": "AL",
        "y": "CR",
        "dependent": "NI",
        "temperature": 1000.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "fe": {
        "x": "CR",
        "y": "NI",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "al": {
        "x": "CU",
        "y": "MG",
        "dependent": "AL",
        "temperature": 500.0,
        "step": 10.0,
        "tieline_every": 5,
    },
    # 29-Б: тройные изотермические диаграммы jm_* — три разных элемента
    # из паспорта базы, температура — рабочее окно интерфейса.
    "jm_fe": {
        "x": "CR",
        "y": "NI",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_ss": {
        "x": "CR",
        "y": "NI",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_gs": {
        "x": "MN",
        "y": "SI",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_ci": {
        "x": "C",
        "y": "SI",
        "dependent": "FE",
        "temperature": 1000.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_ni": {
        "x": "AL",
        "y": "CR",
        "dependent": "NI",
        "temperature": 1000.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_al": {
        "x": "CU",
        "y": "MG",
        "dependent": "AL",
        "temperature": 500.0,
        "step": 10.0,
        "tieline_every": 5,
    },
    "jm_mg": {
        "x": "AL",
        "y": "ZN",
        "dependent": "MG",
        "temperature": 350.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_ti": {
        "x": "AL",
        "y": "V",
        "dependent": "TI",
        "temperature": 800.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_zr": {
        "x": "SN",
        "y": "FE",
        "dependent": "ZR",
        "temperature": 800.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_co": {
        "x": "CR",
        "y": "NI",
        "dependent": "CO",
        "temperature": 1000.0,
        "step": 5.0,
        "tieline_every": 5,
    },
    "jm_solder": {
        "x": "AG",
        "y": "CU",
        "dependent": "SN",
        "temperature": 220.0,
        "step": 5.0,
        "tieline_every": 5,
    },
}


TERNARY_PHASE_MAP_DEFAULTS = {
    "ni": {
        "x": "AL",
        "y": "CR",
        "dependent": "NI",
        "temperature": 1000.0,
        "step": 20.0,
        "phase": "GAMMA_PRIME",
        "units": "at",
        "appearance_threshold": 0.1,
    },
    "fe": {
        "x": "C",
        "y": "CR",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 20.0,
        "phase": "CEMENTITE",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "al": {
        "x": "CU",
        "y": "MG",
        "dependent": "AL",
        "temperature": 500.0,
        "step": 20.0,
        "phase": "THETA_AL2CU",
        "units": "at",
        "appearance_threshold": 0.1,
    },
    # 29-Б: карты доли фазы jm_* — фазовое имя проверяется тестом по
    # фактическому списку фаз pycalphad Database для этой базы.
    "jm_fe": {
        "x": "C",
        "y": "CR",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 20.0,
        "phase": "CEMENTITE",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "jm_ss": {
        "x": "C",
        "y": "CR",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 20.0,
        "phase": "M23C6",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "jm_gs": {
        "x": "C",
        "y": "CR",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 20.0,
        "phase": "CEMENTITE",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "jm_ci": {
        "x": "C",
        "y": "SI",
        "dependent": "FE",
        "temperature": 800.0,
        "step": 20.0,
        "phase": "GRAPHITE",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "jm_ni": {
        "x": "AL",
        "y": "CR",
        "dependent": "NI",
        "temperature": 1000.0,
        "step": 20.0,
        "phase": "GAMMA_PRIME",
        "units": "at",
        "appearance_threshold": 0.1,
    },
    "jm_al": {
        "x": "CU",
        "y": "MG",
        "dependent": "AL",
        "temperature": 500.0,
        "step": 20.0,
        "phase": "AL2CU",
        "units": "at",
        "appearance_threshold": 0.1,
    },
    "jm_mg": {
        "x": "AL",
        "y": "ZN",
        "dependent": "MG",
        "temperature": 350.0,
        "step": 20.0,
        "phase": "MG17AL12",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "jm_ti": {
        "x": "AL",
        "y": "V",
        "dependent": "TI",
        "temperature": 800.0,
        "step": 20.0,
        "phase": "HCP_A3",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "jm_zr": {
        "x": "SN",
        "y": "FE",
        "dependent": "ZR",
        "temperature": 800.0,
        "step": 20.0,
        "phase": "ZR3FE",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "jm_co": {
        "x": "CR",
        "y": "NI",
        "dependent": "CO",
        "temperature": 1000.0,
        "step": 20.0,
        "phase": "FCC_A1",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
    "jm_solder": {
        "x": "AG",
        "y": "CU",
        "dependent": "SN",
        "temperature": 220.0,
        "step": 20.0,
        "phase": "BCT_A5",
        "units": "wt",
        "appearance_threshold": 0.1,
    },
}


# Строка 34 части 1 списка 21-Г: код ошибки — один, у сообщения над вкладками.
PHYSICAL_BINDING_ERROR_TITLE = (
    "Физическая база не подключена: файлы не прошли проверку."
)
PHYSICAL_OVERRIDES_TOGGLE_KEY = "physical_overrides_enabled"
PHYSICAL_OVERRIDES_TOGGLE_LABEL = (
    "Применять поправки проекта ThermoGar к физической базе"
)
PHYSICAL_OVERRIDES_TOGGLE_HELP = (
    "Поправка проекта заменяет в физической базе тепловое расширение хрома "
    "коэффициентами из статьи, на которую ссылается сама база: перенос этих "
    "чисел в базу сломан. Снимите галочку, чтобы считать плотность строго по "
    "данным базы, — у сплавов с хромом она выйдет ниже, до 1 % при 700 °C и "
    "до 2 % при 1300 °C. Действует на вкладки «Плотность», «Плотность по T» "
    "и «Упругие свойства» (через объёмные доли фаз)."
)
PHYSICAL_OVERRIDES_ENV_LOCKED_NOTE = (
    "Поправки выключены при запуске ThermoGar, поэтому галочка сейчас не "
    "действует."
)
PHYSICAL_OVERRIDES_ENV_LOCKED_DETAILS = (
    f"Переменная окружения {PHYSICAL_OVERRIDES_ENV}=off. Чтобы включить "
    "поправки, запустите ThermoGar без неё."
)


# Подписи столбцов долей фаз во вкладке «Упругие свойства» (BL-38).
# Веса VRH — объёмные доли; мольные (NP равновесия) показаны рядом.
ELASTIC_MOLE_FRACTION_LABEL = "Мольная доля фаз"
ELASTIC_VOLUME_FRACTION_LABEL = "Объёмная доля фаз"
ELASTIC_FRACTION_LABELS = {
    "mole_fraction": ELASTIC_MOLE_FRACTION_LABEL,
    "volume_fraction": ELASTIC_VOLUME_FRACTION_LABEL,
}
# Заголовки редактора упругих свойств (утверждены владельцем 24.09.2026,
# 21-Ж): только показ, ключи данных те же.
ELASTIC_EDITOR_COLUMN_LABELS = {
    "phase": "Фаза",
    "young_gpa": "E, ГПа",
    "poisson": "ν",
    "origin": "Происхождение",
    "source": "Источник",
    "reference_temperature_c": "Температура источника, °C",
    "note": "Примечание",
}


EXACT_DESCRIPTION_TRANSLATIONS = {
    "New phase description based on calorimetric data.": (
        "Новое описание фазы, основанное на калориметрических данных."
    ),
    "Body-centered cubic Manganese modification, stable below around 1000 K.": (
        "Объёмно-центрированная кубическая модификация марганца, "
        "устойчивая примерно ниже 1000 K."
    ),
    "Hexagonal close-packed Cu2S, A-chalcosite.": (
        "Гексагональная плотноупакованная модификация Cu₂S — A-халькозин."
    ),
    "Body-centered cubic Ferrite phase.": (
        "Объёмно-центрированная кубическая фаза феррита."
    ),
    "Ordered bcc_A2-based B2-Phase, 2-substitutional sublattices split model used.": (
        "Упорядоченная B2-фаза на основе ОЦК_A2; "
        "используется модель с двумя замещающими подрешётками."
    ),
}


USER_GUIDE_MD = r"""
# ThermoGar — краткое руководство пользователя

Краткая инструкция по выбору базы, вводу состава и работе с расчётными
разделами ThermoGar.

## Первый расчёт

1. В боковой панели выберите **базу материалов**: «Никелевые сплавы — mc_ni 2.036»,
   «Стали и Fe-сплавы — mc_fe 2.062» или «Алюминиевые сплавы — mc_al 2.037».
   У стальной базы в боковой панели — подпись «Стальная база: фаза C15_LAVES исключена из расчёта.»
2. Выберите **элемент-основу**. Он автоматически заполняет остаток до 100 %.
3. Выберите **атомные** или **массовые проценты**.
4. В поле **Добавки** введите состав, например `Al=15, Cr=10`.
5. Стальная база работает как никелевая и алюминиевая: те же разделы,
   те же поля сетки, тот же набор выгрузок. Отдельных ограничений на число
   точек у неё нет.
6. Результат каждого раздела выгружается кнопками под таблицей и графиком:
   Excel везде, PNG — у графиков, CSV — у сканов по температуре и составу и у карты доли фазы.
   В «Затвердевании» кнопки — на варианте «Выгрузка» переключателя, в «Выделениях» — на варианте
   «Экспорт и ограничения».

## Что делает каждый раздел

| Раздел | Когда использовать | Что получите |
|---|---|---|
| **Расчёты → Одна температура** | Нужно узнать состояние сплава при одной температуре | Устойчивые фазы, их доли и составы |
| **Расчёты → Температурный диапазон** | Нужно увидеть превращения при нагреве или охлаждении | График долей фаз от температуры |
| **Расчёты → Изменение состава** | Нужно проверить влияние одного элемента | График долей фаз от концентрации |
| **Диаграммы → Бинарная T–X** | Система состоит только из двух элементов | Бинарная диаграмма температура–состав |
| **Диаграммы → Многокомпонентное T–X** | Остальные добавки фиксированы, меняется один элемент | Псевдобинарное сечение многокомпонентного сплава |
| **Диаграммы → Тройная при T = const** | Нужно увидеть области фаз в системе из трёх элементов | Тройная изотермическая диаграмма и линии связи |
| **Диаграммы → Карта доли фазы** | Нужно увидеть, где и сколько выбранной фазы в тройной системе | Цветная карта мольной доли фазы |
| **Затвердевание** | Нужно сравнить равновесный и Scheil–Gulliver пути | Ликвидус, солидус, фазы при кристаллизации и состав остаточного расплава |
| **Энергии** | Нужно сравнить метастабильность фаз или оценить стимул превращения | GM фаз, движущая сила и T₀ в заданном температурном окне |
| **Свойства** | Нужны плотность, упругие свойства или вклады упрочнения | Плотность, объёмные доли, покрытие физической базы, VRH и механизм-ориентированные вклады |
| **Кинетика** | Нужны диффузионные профили, гомогенизация или изменение выделений во времени | Диффузия, локальные фазовые доли, зарождение, рост, растворение и укрупнение |
| **Проекты и данные** | Нужно сохранить марку, рассчитать таблицу составов, проверить установку или продолжить работу позже | Марки, пакетный расчёт, проекты, история, справочник, помощь и диагностика |

## Как вводить состав

- `Al=15` при основе `Ni` означает **15 % Al + 85 % Ni**.
- `Cu=4, Mg=1` при основе `Al` означает **4 % Cu + 1 % Mg + остаток Al**.
- Допускаются запятая или точка в десятичной части: `C=0,15` и `C=0.15`.
- Элемент-основу повторно в строке добавок указывать не нужно.
- Сумма добавок должна быть меньше 100 %.

## Управление фазами и метастабильный расчёт

Во многих расчётных разделах есть свёрнутый блок **«Управление фазами / метастабильный расчёт»**:
раскройте его. В «Расчётах», «Диаграммах» и «Затвердевании» в нём — переключатель
«Какие фазы учитывать»:

- **«Автоматически — все совместимые фазы»** — учитываются все совместимые фазы базы.
- **«Вручную — поставить или снять галочки»** — можно снять галку с фазы.

В «Плотности», «Плотности по T» и «Упругих свойствах» вместо переключателя — галочка
«Выбрать фазы вручную», в «Движущей силе» — список «Фазы исходного равновесия». В «Кинетике»
блока нет.

Если убрать устойчивую фазу, ThermoGar найдёт **метастабильное равновесие** среди оставшихся фаз. Это исследовательский режим; результат нужно явно помечать как метастабильный.

## Примеры для проверки

| База | Основа | Единицы | Добавки | Температура |
|---|---|---|---|---:|
| Никелевые сплавы | Ni | атомные % | `Al=15` | 700 °C |
| Алюминиевые сплавы | Al | атомные % | `Cu=4` | 500 °C |
| Стали и Fe-сплавы | Fe | массовые % | `C=0.20, Cr=11.5, Ni=0.7` | 700 °C |

Для первой бинарной диаграммы удобно использовать **Ni–Al**, 0–35 ат.% Al и 400–1600 °C.

## Тройная диаграмма за 6 шагов

1. Откройте **Диаграммы → Тройная при T = const**.
2. Выберите три разных элемента. Элемент C будет остатком до 100 %.
3. Задайте одну температуру.
4. Для первого запуска оставьте шаг 2,5–5 ат.%. «Шаг поиска границ, ат.% (0.5–10)» — в свёрнутом
   блоке «Точность и критерии»: раскройте его.
5. Оставьте автоматический выбор фаз и нажмите **Построить тройную диаграмму**.
   Строка с кнопкой расчёта держится у нижнего края окна, пока форма не прокручена до её места.
   Над кнопкой — подпись «Не по умолчанию: …»: она перечисляет поля свёрнутых блоков, которые
   вы изменили.
6. При необходимости включите линии связи, точки трёхфазного равновесия или исключите отдельные фазы.
   «Показывать линии связи в двухфазных областях» и «Показывать точки трёхфазного равновесия» —
   в свёрнутом блоке «Точность и критерии»: раскройте его.

Готовые примеры: **Ni–Al–Cr при 1000 °C** и **Al–Cu–Mg при 500 °C**.

## Марки, пакетный расчёт и проекты

### Сохранить и загрузить состав

1. Откройте **Проекты и данные → Марки и составы**.
2. Введите понятное название и при необходимости заметку.
3. Нажмите **Сохранить текущий состав**.
4. Позже выберите запись и нажмите **Загрузить состав в программу**.

Учебные примеры служат только для проверки функций и не являются промышленными марками.

### Пакетный расчёт

Загрузите CSV или XLSX со списком составов, выполните расчёт для всей
таблицы и выгрузите результат. Шаблон входного файла доступен на той же
вкладке.

### Сохранить проект и повторить работу

- Проект хранит текущий материал и доступные настройки интерфейса.
- В файл проекта записывается SHA-256 базы; если база изменилась, ThermoGar предупреждает и предлагает пересчитать результат.
- История автоматически записывает успешные расчёты текущей версии ThermoGar и строит цепочку контрольных сумм.
- При удалении проекта или очистке истории исходный файл сохраняется как резервная копия.

## Как читать результат

- **Мольная доля фазы, %** — сколько данной фазы находится в равновесной системе по количеству вещества.
- **Состав фазы** — сколько каждого элемента содержится именно внутри этой фазы, а не во всём сплаве.
- `LIQUID` — расплав.
- `FCC_A1`, `BCC_B2`, `GP_MAT` могут быть частями связанных моделей упорядочения. Название фазы не всегда означает полное упорядочение; смотрите примечание в справочнике.
- `filter_phases` оставляет упорядоченную половину пары порядок/беспорядок, поэтому матрицей в таблицах называется `GP_MAT` для алюминиевой базы и `BCC_B2` для стальной. Это не ошибка расчёта.
- Текущие расчёты являются **равновесными**: они показывают конечное состояние после достаточно долгой выдержки.

## Как рассчитать затвердевание

1. Откройте вкладку **Затвердевание**.
2. Для первого запуска выберите сравнение двух методов.
3. Оставьте автоматический поиск начальной температуры и LIQUID в списке фаз.
4. Для Al-сплавов начните с шага 5–10 °C, для Ni-сплавов — с 10–20 °C. «Шаг охлаждения, °C» —
   в свёрнутом блоке «Точность и критерии»: раскройте его.
5. Нажмите **Рассчитать затвердевание**.
6. На варианте «Сводка» переключателя сравните ликвидус и температуру окончания; на варианте
   «Твёрдые фазы» — последовательность выделения; на варианте «Остаточный расплав» — микросегрегацию.

**Равновесный метод** допускает полное перераспределение элементов между всеми фазами. **Scheil–Gulliver** предполагает перемешивание расплава, локальное равновесие на границе и отсутствие обратной диффузии в уже образовавшемся твёрдом. Это модель неравновесной кристаллизации, но не расчёт времени.

## Свойства: упругость и вклады упрочнения

### Упругие свойства

1. Откройте **Свойства → Упругие свойства**.
2. Нажмите **Получить фазовые доли**.
3. Для каждой фазы задайте `E`, `ν`, происхождение, источник и температуру источника.
4. Нажмите **Рассчитать Voigt–Reuss–Hill**. Пока таблица неполна, кнопка «Рассчитать Voigt–Reuss–Hill»
   неактивна, под ней сказано, что заполнить.

ThermoGar не выводит E и ν из одного химического состава. Для гомогенизации
нужны объёмные доли и свойства всех фаз. Reuss и Voigt являются нижней и
верхней границами, Hill — их средним.

### Вклады упрочнения

1. Откройте **Свойства → Вклады упрочнения**.
2. Включите только механизмы, для которых есть исходные данные.
3. Задайте размер зерна, плотность дислокаций или параметры частиц.
4. Правило суммирования выбирайте явно; по умолчанию вклады не суммируются.
5. Заполните «Источник и область применимости входов» и поставьте галочку «Подтверждаю область
   применимости введённых коэффициентов». Пока этого нет, кнопка «Рассчитать вклады» неактивна,
   под ней сказано, что заполнить.

Этот экран не является автоматическим прогнозом предела текучести, UTS,
твёрдости или удлинения. Он показывает физические вклады при введённых
коэффициентах и микроструктуре.

## Кинетика: диффузия, гомогенизация и выделения

1. Откройте **Кинетика → Диффузия и гомогенизация**.
2. Выберите вариант **«Однофазная пара»** либо **«Многофазная гомогенизация»** переключателя.
3. Задайте составы левой и правой сторон, температуру, время и длину области.
4. Для первого теста оставьте 50–100 ячеек и не более трёх компонентов. «Длина области, мкм»
   и «Ячеек (12–160)» — в свёрнутом блоке «Параметры модели»: раскройте его.
5. Выберите фазу или набор фаз, для которых база содержит полный набор параметров подвижности.
6. После расчёта проверьте профиль, сохранение среднего состава и показатели выравнивания.

Однофазная модель принудительно использует одну фазу во всей области. Многофазная модель предполагает локальное равновесие в каждом объёмном элементе и требует выбора геометрического правила усреднения подвижностей. «Модель эффективной подвижности» —
в свёрнутом блоке «Параметры модели»: раскройте его.

### Выделения

1. Откройте **Кинетика → Выделения**.
2. Для первого теста выберите учебный Ni–Al–Cr / γ′ и загрузите его состав.
3. Укажите матричную фазу, фазу-выделение, температуру и время либо температурный цикл.
4. Проверьте межфазную энергию, молярные объёмы и параметры центров зарождения.
5. Нажмите **Рассчитать кинетику выделений**.
6. Анализируйте объёмную долю, средний радиус, плотность частиц, скорость зарождения, состав матрицы
   и итоговое распределение размеров — варианты «Итоги», «Кинетика и состав» и «Распределение
   размеров» переключателя видов.

Учебные значения проверяют работоспособность программы, но не квалифицируют
конкретный материал. Пользовательские значения требуют источника и области применимости.

## Важные ограничения текущей версии

- диффузия рассчитывается только в одном измерении;
- температура диффузионной модели постоянна во времени и по координате;
- начальный диффузионный профиль ступенчатый;
- внешние границы диффузионной области имеют нулевой поток;
- диффузионный расчёт зависит от качества базы подвижностей и выбранной модели усреднения;
- Scheil–Gulliver не использует DDB: отсутствие обратной диффузии в твёрдом входит в допущения метода;
- Стальная база использует каноническую исправленную mc_fe 2.062 с патчем TG-FE-2062-C15-001; `C15_LAVES` исключена из расчётов и не может быть выбрана вручную;
- экспериментальная квалификация материалов не выполнялась; это информационная характеристика, а не блокировка функций;
- модель KWN рассматривает одну однородную матрицу и одну сферическую фазу-выделение;
- окно поиска T₀ должно накрывать ожидаемый переход и быть узким: на широком окне разность энергий двух фаз немонотонна и корень не находится; для пар «матрица / выделение» (γ/γ′, α/карбид) T₀ этим способом не строится;
- покрытие физической базы неполное для некоторых составов: например, для Al–4Cu–1Mg нет модели плотности `THETA_AL2CU`, покрытие около 98,9 %, и общая плотность сплава не выводится, а плотности отдельных фаз считаются и выгружаются;
- межфазная энергия, молярные объёмы и центры зарождения задаются пользователем с обязательным источником и областью применимости;
- упругая энергия и изменение формы частиц пока не рассчитываются; механические свойства не прогнозируются автоматически, а отдельные вклады упрочнения считаются только по явно введённым микроструктурным параметрам.


## Как построить карту доли фазы

1. Откройте **Диаграммы → Карта доли фазы**.
2. Выберите три элемента и единицы треугольника.
3. Задайте температуру и шаг: начните с 5 %, затем уменьшайте до 2–2,5 %. «Единицы состава
   на треугольнике» и «Желаемый шаг сетки, % (2–20)» — в свёрнутом блоке «Точность и критерии»:
   раскройте его.
4. Выберите фазу, которую нужно показать цветом.
5. В автоматическом режиме учитываются все совместимые фазы; для быстрого метастабильного анализа можно оставить галочками только физически нужные фазы.
6. Нажмите **Построить карту доли фазы**.
7. Цветовая шкала показывает мольную долю фазы, а пунктир — заданную границу её появления.
   «Шкала цвета» и «Провести границу появления фазы при доле, мол.% (0–100)» — в свёрнутом блоке
   «Точность и критерии»: раскройте его.

Карта строится по дискретной сетке и интерполируется между узлами. Положение границы следует считать приближённым с неопределённостью порядка половины шага сетки.

## Проверка установки и доверия к результату

- В разделе **Проекты и данные → Проверка установки** проверяются версии пакетов и доступные базы.
- После обычного равновесного расчёта ThermoGar проверяет сумму фазовых долей, составы фаз и материальный баланс.
- После сканирования по температуре или составу проверяется сумма фазовых долей в каждой точке.
- Основной текст ошибки говорит, что исправить. Под ним обычно — «Код ошибки: …» и свёрнутый
  блок «Технические сведения» с кнопкой «Скачать технический отчёт».

## Частые ошибки

- **«Сумма добавок должна быть меньше 100 %»** — уменьшите одну или несколько добавок.
- **«В выбранной базе нет одного из введённых элементов.»** — уберите этот элемент либо выберите
  другую базу материалов.
- **«Нужно оставить хотя бы одну фазу»** — верните одну или несколько галочек.
- Диаграмма не строится — сначала увеличьте шаг состава или температуры и сузьте диапазон. Шаги —
  в свёрнутом блоке «Точность и критерии»: раскройте его.
- В тройной диаграмме пропала ожидаемая замкнутая область — уменьшите шаг и попробуйте оставить только физически значимые фазы.
"""

"""Версия в файлах поставки и в документах пользователя равна ``APP_VERSION`` (18-Г2).

Повтор 15-Р/15-С и 18-Г: при подъёме версии перечень файлов, где она записана,
вёлся по памяти, и часть заголовков оставалась прежней. Здесь перечень
собирается из дерева:

* файлы нагрузки установщика — те же источники, что в
  ``packaging/stage_payload.ps1`` (75 файлов, их сверял 18-Г с установленной
  копией);
* документы пользователя вне нагрузки: ``docs/FEATURES.md``, ``docs/guide/*.md``
  и HTML руководства текущей версии;
* ``packaging/product-version.json`` и подпись боковой панели приложения.

В каждом файле берётся **первое** упоминание вида «ThermoGar 0.4.x»
(``ThermoGar-0.4.x-…``, ``ThermoGar_Guide_0.4.x``), в JSON — ``display_version``
и ``vi_product_version``. Оно должно равняться ``APP_VERSION``. Файлы без
упоминания проходят; у документов из ``MUST_MENTION`` упоминание обязательно.
Исторические упоминания ниже первого («С версии 0.4.2 …») не проверяются.
HTML руководства прежних версий (``ThermoGar_Guide_0.4.1.html``…) — история
и в перечень не входят.

Запуск:

    python -m pytest tools/test_version_consistency.py
"""

from __future__ import annotations

import json
import re
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "app") not in sys.path:
    sys.path.insert(0, str(ROOT / "app"))

from thermogar_release_policy import APP_VERSION  # noqa: E402

# Источники нагрузки — packaging/stage_payload.ps1.
PAYLOAD_TREES = ("app", "configs", "databases/converted", "databases/jmatpro", "databases/physical", "licenses", ".streamlit")
PAYLOAD_FILES = (
    "packaging/launcher.pyw",
    "packaging/stop.pyw",
    "packaging/healthcheck.py",
    "packaging/assets/ThermoGar.ico",
    "README.md",
    "USER_GUIDE_THERMOGAR.md",
    "QUICK_START_THERMOGAR.md",
    "THIRD_PARTY_NOTICES.txt",
    "SOURCES.txt",
    "PHYSICAL_DATA_README.md",
    "USER_DATA_README.txt",
)
GUIDE_HTML = f"docs/guide/ThermoGar_Guide_{APP_VERSION}.html"
MUST_MENTION = (
    "README.md",
    "USER_GUIDE_THERMOGAR.md",
    "QUICK_START_THERMOGAR.md",
    "docs/FEATURES.md",
    "docs/guide/README.md",
    GUIDE_HTML,
    "packaging/product-version.json",
    "app/ThermoGar_app.py",
)
MENTION = re.compile(r"ThermoGar[ _-](?:Guide_)?(\d+\.\d+\.\d+)")
SIDEBAR = re.compile(r'st\.sidebar\.caption\(\s*"ThermoGar (\d+\.\d+\.\d+) ')


def tracked(*paths: str) -> list[str]:
    output = subprocess.run(
        ["git", "ls-files", "--", *paths], cwd=ROOT, capture_output=True, text=True, check=True
    ).stdout
    return [line for line in output.splitlines() if line]


def checked_files() -> list[str]:
    files = tracked(*PAYLOAD_TREES) + list(PAYLOAD_FILES)
    files += ["docs/FEATURES.md", GUIDE_HTML, "packaging/product-version.json"]
    files += tracked("docs/guide/*.md")
    return sorted(set(files))


def first_mention(relative: str) -> str | None:
    text = (ROOT / relative).read_bytes().decode("utf-8", errors="ignore")
    match = MENTION.search(text)
    return match.group(1) if match else None


def test_payload_list_is_complete() -> None:
    payload = tracked(*PAYLOAD_TREES) + list(PAYLOAD_FILES)
    # 24-А (BL-6): +app/thermogar_database_catalog.py, +app/thermogar_phase_preset.py,
    # +app/thermogar_database_issues.py, +app/thermogar_tab_databases.py и три
    # паспорта configs/databases/*.json — 82 -> 89.
    # 27-Б: +app/thermogar_jmatpro_properties.py и девять таблиц свойств
    # JMatPro в configs/jmatpro_properties/ (8 JSON + _manifest.json) — 89 -> 99.
    # 27-В: +app/thermogar_jmatpro_creep.py и четыре JSON ползучести
    # JMatPro в configs/jmatpro_creep/ (creep, diffusion, model_constants,
    # _manifest) — 99 -> 104.
    # 27-Г: +app/thermogar_jmatpro_ttt.py и пять JSON TTT/CCT JMatPro в
    # configs/jmatpro_ttt/ (tttconfig, ttpconfig, tcconfig, steel_model,
    # _manifest) — 104 -> 110.
    # 27-Д: +app/thermogar_jmatpro_flow.py и шесть JSON flow stress JMatPro в
    # configs/jmatpro_flow/ (srs, str_comp, sh_cfg, flow_stress_cdb,
    # model_constants, _manifest) — 110 -> 117.
    # 27-Е: +app/thermogar_jmatpro_sfe.py, +app/thermogar_jmatpro_coarsen.py,
    # +app/thermogar_jmatpro_fatigue.py и семь JSON в configs/jmatpro_sfe/
    # (apb, sfe, _manifest), configs/jmatpro_coarsening/ (coarsening,
    # _manifest), configs/jmatpro_fatigue/ (fatigue, _manifest) — 117 -> 127.
    # 27-Ж: +app/thermogar_jmatpro_temper.py и три JSON отпуска
    # JMatPro в configs/jmatpro_temper/ (sh_cfg, temper_model, _manifest)
    # — 127 -> 131.
    # 27-З: +app/thermogar_jmatpro_reaus.py и три JSON реаустенитизации
    # JMatPro в configs/jmatpro_reaus/ (reaconfig, reaus_model, _manifest)
    # — 131 -> 135.
    # 28-А: +12 файлов databases/jmatpro/ (11 TDB + _manifest.json, дерево
    # добавлено в нагрузку установщика), +11 паспортов
    # configs/databases/jm_*.json и +licenses/jmatpro-attribution.txt
    # — 135 -> 159.
    # 28-Б: +app/thermogar_jmatpro_report.py (отчёт свойств JMatPro для
    # блока «Термофизические свойства» вкладки «Свойства») — 159 -> 160.
    # 28-Ж: +app/thermogar_jmatpro_fe_equilibrium.py (обход pycalphad 0.11.2
    # для фазы FE4N на JMatPro Fe-базе) — 159 -> 160.
    # Слияние 28-Б и 28-Ж: обе ветки дали +1 файл от 159 (report и fe_equilibrium) -> 161.
    # 28-Г: +app/thermogar_jmatpro_inputs.py — 161 -> 162.
    # 28-В: +app/thermogar_jmatpro_models_report.py (слой честных чисел шести
    # блоков вкладки «Модели») и +app/thermogar_tab_models.py (вкладка
    # Streamlit) — 162 -> 164.
    # 30-А: +configs/jmatpro_reaus/createin_driving.json — 164 -> 165.
    # 30-Д: +app/thermogar_mcp_server.py — 164 -> 165.
    # 30-А + 30-Д: 164 -> 166 (createin_driving.json + thermogar_mcp_server.py).
    # 30-Б: +app/thermogar_jmatpro_ttp.py и два JSON configs/jmatpro_ttp/ — 164 -> 167.
    # Слияние 30-А + 30-Д + 30-Б: 166 + 3 = 169.
    # 30-З: +app/thermogar_mcp_access.py — 169 -> 170.
    assert len(payload) == 170, len(payload)
    missing = [name for name in checked_files() if not (ROOT / name).is_file()]
    assert not missing, missing


@pytest.mark.parametrize("relative", checked_files())
def test_first_version_mention_is_app_version(relative: str) -> None:
    found = first_mention(relative) if (ROOT / relative).is_file() else None
    if relative in MUST_MENTION and relative != "packaging/product-version.json":
        assert found is not None, f"{relative}: нет упоминания «ThermoGar {APP_VERSION}»"
    if found is not None:
        assert found == APP_VERSION, f"{relative}: первое упоминание {found}, APP_VERSION {APP_VERSION}"


def test_product_version_json() -> None:
    product = json.loads((ROOT / "packaging/product-version.json").read_text("utf-8"))
    assert product["display_version"] == APP_VERSION
    assert product["vi_product_version"] == f"{APP_VERSION}.0"


def test_sidebar_caption() -> None:
    source = (ROOT / "app/ThermoGar_app.py").read_text("utf-8")
    match = SIDEBAR.search(source)
    assert match is not None, "подпись боковой панели с версией не найдена"
    assert match.group(1) == APP_VERSION


def test_default_database_is_jm_ni_in_payload() -> None:
    """30-Е: база по умолчанию — jm_ni, её TDB входит в нагрузку поставки."""
    from thermogar_app_texts import DATABASE_DEFINITIONS, DEFAULT_DATABASE_KEY

    assert DEFAULT_DATABASE_KEY == "jm_ni"
    definition = DATABASE_DEFINITIONS[DEFAULT_DATABASE_KEY]
    assert definition["label"] == "Никелевые сплавы — база Ni"
    relative = definition["relative_path"]
    assert relative == "databases/jmatpro/Ni.tdb"
    assert (ROOT / relative).is_file()
    assert relative in tracked(*PAYLOAD_TREES), relative


def test_guide_builder_names_current_version() -> None:
    source = (ROOT / "tools/make_guide_screens.py").read_text("utf-8")
    assert f'HTML_NAME = "ThermoGar_Guide_{APP_VERSION}.html"' in source
    assert f'HTML_TITLE = "ThermoGar {APP_VERSION} — ' in source


INSTALLER_EXAMPLE = re.compile(r"-Version (\d+\.\d+\.\d+)")


def test_build_installer_example_version() -> None:
    """Пример запуска в справке build_installer.ps1 — с текущей версией (BL-61, 21-Э)."""
    source = (ROOT / "packaging/build_installer.ps1").read_bytes().decode("utf-8")
    match = INSTALLER_EXAMPLE.search(source)
    assert match is not None, "в build_installer.ps1 нет примера «-Version X.Y.Z»"
    assert match.group(1) == APP_VERSION, f"build_installer.ps1: -Version {match.group(1)}, APP_VERSION {APP_VERSION}"

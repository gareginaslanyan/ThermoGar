"""35-П: замер обрезания подписей 14 баз в сайдбаре + снимки (светлая/тёмная).

Поднимает приложение из этого worktree на отдельном порту (как
``tools/make_guide_screens.py``), для каждой из 14 подписей баз выбирает её в
selectbox «База материалов» (проверенным ``make_guide_screens.set_database``) и
меряет у поля-комбобокса ``scrollWidth`` и ``clientWidth``: обрезание =
``scrollWidth > clientWidth``. Замер повторяется в светлой и тёмной темах
(тёмная — через ``?embed_options=dark_theme``). Затем снимает кадры сайдбара:
раскрытый список баз и выбранные длинные подписи.

Запуск (основной venv проекта):

    D:\\Pets\\ThermoGar\\.venv-windows\\Scripts\\python.exe -B -X utf8 \
        results\\wave35_p\\scripts\\zamer_podpisey.py --port 8611
"""

from __future__ import annotations

import argparse
import json
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
TOOLS = ROOT / "tools"
APP = ROOT / "app"
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(APP))

import make_guide_screens as mgs  # noqa: E402
from thermogar_app_texts import DATABASE_DEFINITIONS  # noqa: E402
from playwright.sync_api import sync_playwright  # noqa: E402

OUT = ROOT / "results" / "wave35_p"
SNIMKI = OUT / "snimki"

KEYS = list(DATABASE_DEFINITIONS)

# Уникальный фильтр для каждого ключа: selectbox react-aria фильтрует список по
# вводу, иначе последние варианты (jm_solder) в виртуализованном списке не
# рендерятся и их нельзя кликнуть.
FILTER = {
    "ni": "mc_ni", "fe": "mc_fe", "al": "mc_al",
    "jm_fe": "база Fe", "jm_ss": "база ss", "jm_gs": "база gs",
    "jm_ci": "база ci", "jm_ni": "база Ni", "jm_al": "база Al",
    "jm_mg": "база Mg", "jm_ti": "база Ti", "jm_zr": "база Zr",
    "jm_co": "база Co", "jm_solder": "Solder",
}


def db_input(page):
    """Поле-комбобокс selectbox «База материалов» в сайдбаре."""
    control = mgs.widget(mgs.sidebar(page), "stSelectbox", "База материалов")
    return control.locator('input[role="combobox"]').first


def select_db(page, key: str) -> None:
    """Выбрать базу по ключу, фильтруя список уникальной подстрокой."""
    label = DATABASE_DEFINITIONS[key]["label"]
    field = db_input(page)
    field.scroll_into_view_if_needed(timeout=mgs.UI_TIMEOUT_MS)
    field.click()
    field.fill(FILTER[key])
    page.wait_for_timeout(300)
    page.get_by_role("option", name=label, exact=False).first.click()
    mgs.wait_idle(page)


def measure_input(page) -> dict[str, int]:
    return db_input(page).evaluate(
        "el => ({scrollWidth: el.scrollWidth, clientWidth: el.clientWidth})"
    )


def screenshot_sidebar(page, name: str) -> Path:
    side = mgs.sidebar(page)
    side.scroll_into_view_if_needed(timeout=mgs.UI_TIMEOUT_MS)
    page.wait_for_timeout(400)
    path = SNIMKI / name
    side.screenshot(path=str(path))
    print(f"  кадр: {path.name}")
    return path


def run_theme(browser, port: int, theme: str, results: dict) -> None:
    slug = "svet" if theme == "light" else "tyomn"
    query = "" if theme == "light" else "?embed_options=dark_theme"
    context = browser.new_context(
        viewport=dict(mgs.VIEWPORT),
        device_scale_factor=1,
        color_scheme=theme,
        locale="ru-RU",
        timezone_id="Europe/Moscow",
    )
    context.set_default_timeout(mgs.UI_TIMEOUT_MS)
    page = context.new_page()
    page.goto(f"http://127.0.0.1:{port}/{query}", wait_until="domcontentloaded")
    page.get_by_role("tab", name="Расчёты", exact=True).wait_for(
        timeout=mgs.CALC_TIMEOUT_MS
    )
    mgs.wait_idle(page)
    expand = page.locator('[data-testid="stExpandSidebarButton"]')
    if expand.count():
        expand.first.click()
        mgs.wait_idle(page)
    page.wait_for_timeout(500)

    rows = []
    for key in KEYS:
        label = DATABASE_DEFINITIONS[key]["label"]
        select_db(page, key)
        page.wait_for_timeout(250)
        widths = measure_input(page)
        overflow = widths["scrollWidth"] > widths["clientWidth"]
        rows.append({
            "key": key,
            "label": label,
            "scrollWidth": widths["scrollWidth"],
            "clientWidth": widths["clientWidth"],
            "overflow": overflow,
        })
        print(
            f"  {theme} {key:10s} scroll={widths['scrollWidth']:4d} "
            f"client={widths['clientWidth']:4d} overflow={overflow}  {label}"
        )
    results[theme] = rows

    # Снимки: выбранные длинные подписи и раскрытый список.
    for key in ("fe", "ni"):
        select_db(page, key)
        page.wait_for_timeout(300)
        screenshot_sidebar(page, f"{slug}_vybrano_{key}.png")

    field = db_input(page)
    field.click()
    page.get_by_role("option").first.wait_for(timeout=mgs.UI_TIMEOUT_MS)
    page.wait_for_timeout(300)
    screenshot_sidebar(page, f"{slug}_spisok_raskryt.png")
    page.keyboard.press("Escape")

    context.close()


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8611)
    parser.add_argument("--themes", default="light,dark")
    arguments = parser.parse_args()

    themes = [item.strip() for item in arguments.themes.split(",") if item.strip()]
    results: dict = {}
    process = None
    try:
        if mgs.port_is_open(arguments.port):
            print(f"Порт {arguments.port} занят.", file=sys.stderr)
            return 2
        mgs.prepare_state_root()
        print(f"Запуск приложения на порту {arguments.port}…")
        process = mgs.start_app(arguments.port)
        with sync_playwright() as driver:
            browser = driver.chromium.launch(headless=True)
            for theme in themes:
                print(f"[{theme}]")
                run_theme(browser, arguments.port, theme, results)
            browser.close()
    finally:
        if process is not None:
            process.terminate()
            try:
                process.wait(timeout=30)
            except Exception:
                process.kill()

    payload = {
        "generated_utc": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "themes": themes,
        "criteria": "scrollWidth <= clientWidth для всех 14 баз (обе темы)",
        "results": results,
    }
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "zamer_podpisey.json").write_text(
        json.dumps(payload, ensure_ascii=False, indent=2), encoding="utf-8"
    )
    failed = [
        f"{theme}/{row['key']}"
        for theme, rows in results.items()
        for row in rows
        if row["overflow"]
    ]
    print("ИТОГ: обрезание = scrollWidth > clientWidth")
    print("Переполнение:", failed if failed else "нет (все 14 влезают)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

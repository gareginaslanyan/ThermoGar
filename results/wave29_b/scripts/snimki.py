# -*- coding: utf-8 -*-
"""Волна 29-Б: пересъёмка снимков 29-Д на исправленных умолчаниях jm_*.

Приложение должно быть уже запущено (см. run_app.cmd рядом, порт 8644).
Вкладка «Модели» и блок «Термофизические свойства» не рисуют matplotlib —
только виджеты Streamlit, поэтому смена темы через меню перекрашивает страницу
целиком и повторного прогона на тему не требуется (в отличие от 21-Б).

Сценарий (одна сессия, обе темы):
  * выбрать базу jm_fe (label «Железо и сплавы — база Fe»);
  * задать состав стали 5140 в «Добавках» (Fe — основа);
  * «Модели» → шесть подвкладок: кадр формы каждой;
  * «Модели» → SFE: нажать «Рассчитать ЭДУ» (подпись после применённых
    текстов 29-Д; в исходном скрипте 29-Д было старое «Рассчитать SFE»),
    раскрыть «Источники и ограничения»;
  * «Свойства» → «Термофизические свойства»: кадр формы и кадр результата.

Кадры — в ``results/wave29_b/snimki/``. Имя: ``<счётчик>_<slug>_<svet|tyomn>.png``.
"""

from __future__ import annotations

import argparse
import sys
import time
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(REPO_ROOT / "tools"))

import make_guide_screens as mgs  # noqa: E402

RESULTS = REPO_ROOT / "results" / "wave29_b" / "snimki"
PORT = 8644
VIEWPORT = {"width": 1440, "height": 900}
MAX_PART = 3000
THEME_SLUG = {"Light": "svet", "Dark": "tyomn"}

APP_BG_JS = (
    "() => getComputedStyle(document.querySelector('[data-testid=\"stApp\"]')).backgroundColor"
)
# Холодные нейтрали волны 21: светлая #F8F8F9, тёмная #17181B.
THEME_BG = {"Light": "rgb(248, 248, 249)", "Dark": "rgb(23, 24, 27)"}

STEEL_5140 = "C=0.42, Mn=0.68, Si=0.16, Cr=0.93"


def current_theme(page) -> str:
    background = page.evaluate(APP_BG_JS)
    for theme, expected in THEME_BG.items():
        if background == expected:
            return theme
    return background


def set_theme(page, theme: str) -> None:
    if current_theme(page) == theme:
        return
    page.locator('[data-testid="stMainMenuButton"]').first.click()
    page.locator(f'[data-testid="stMainMenuItem-theme-{theme}"]').first.click()
    page.wait_for_timeout(400)
    if page.locator('[data-testid="stMainMenuPopover"]:visible').count():
        page.keyboard.press("Escape")
    deadline = time.monotonic() + 15
    while current_theme(page) != theme:
        if time.monotonic() > deadline:
            raise RuntimeError(f"Тема {theme} не применилась: {page.evaluate(APP_BG_JS)}")
        page.wait_for_timeout(100)
    page.wait_for_timeout(400)


HEIGHTS_JS = """
() => {
  const main = document.querySelector('[data-testid="stMain"]');
  return {main: main ? main.scrollHeight : 0};
}
"""


def capture(page, counter, slug: str, theme: str) -> Path:
    heights = page.evaluate(HEIGHTS_JS)
    need = max(heights["main"], VIEWPORT["height"])
    page.set_viewport_size({"width": VIEWPORT["width"], "height": need})
    page.wait_for_timeout(800)
    need = max(page.evaluate(HEIGHTS_JS)["main"], VIEWPORT["height"])
    parts = (need + MAX_PART - 1) // MAX_PART
    stem = f"{counter:02d}_{slug}_{THEME_SLUG[theme]}"
    paths = []
    for index in range(parts):
        top = index * MAX_PART
        height = min(MAX_PART, need - top)
        suffix = "" if parts == 1 else f"_ch{index + 1}"
        path = RESULTS / f"{stem}{suffix}.png"
        page.screenshot(
            path=str(path),
            clip={"x": 0, "y": top, "width": VIEWPORT["width"], "height": height},
        )
        paths.append(path)
    page.set_viewport_size(dict(VIEWPORT))
    page.wait_for_timeout(300)
    return paths[0]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=PORT)
    parser.add_argument("--themes", default="Light,Dark")
    args = parser.parse_args()

    if not mgs.app_is_ready(args.port):
        print(f"STOP: нет приложения на порту {args.port}", file=sys.stderr)
        return 2
    RESULTS.mkdir(parents=True, exist_ok=True)

    from playwright.sync_api import sync_playwright

    themes = [item.strip() for item in args.themes.split(",") if item.strip()]
    counter = 0

    with sync_playwright() as driver:
        browser = driver.chromium.launch(headless=True)
        context = browser.new_context(
            viewport=dict(VIEWPORT),
            device_scale_factor=1,
            color_scheme="light",
            locale="ru-RU",
            timezone_id="Europe/Moscow",
        )
        context.set_default_timeout(mgs.UI_TIMEOUT_MS)
        page = context.new_page()
        page.goto(f"http://127.0.0.1:{args.port}/", wait_until="domcontentloaded")
        page.get_by_role("tab", name="Расчёты", exact=True).wait_for(timeout=mgs.CALC_TIMEOUT_MS)
        mgs.wait_idle(page)

        # Боковая панель свёрнута при старте — раскрыть.
        expand = page.locator('[data-testid="stExpandSidebarButton"]')
        if expand.count() and expand.first.is_visible():
            expand.first.click()
            mgs.wait_idle(page)

        # База jm_fe и состав стали 5140.
        side = mgs.sidebar(page)
        mgs.set_selectbox(page, side, "База материалов", "Железо и сплавы — база Fe")
        mgs.set_text_area(side, "Добавки", STEEL_5140)

        def shoot(slug: str) -> None:
            nonlocal counter
            mgs.wait_idle(page)
            counter += 1
            for theme in themes:
                set_theme(page, theme)
                path = capture(page, counter, slug, theme)
                print(f"  {path.name}", flush=True)

        # «Модели» — формы шести подвкладок.
        mgs.open_tab(page, "Модели")
        for sub in ("TTT/CCT", "Ползучесть", "Кривая течения", "Отпуск",
                    "Реаустенитизация", "SFE, укрупнение и усталость"):
            try:
                mgs.open_tab(page, sub)
                shoot(f"modeli_{sub_slug(sub)}")
            except Exception as error:  # noqa: BLE001
                print(f"  СБОЙ {sub}: {type(error).__name__}: {str(error).splitlines()[0]}", flush=True)

        # SFE — результат расчёта и раскрытые источники.
        try:
            mgs.open_tab(page, "SFE, укрупнение и усталость")
            root = mgs.main_area(page)
            mgs.click_button(page, root, "Рассчитать ЭДУ")
            mgs.wait_idle(page)
            # Раскрыть «Источники и ограничения» блока SFE.
            try:
                root.locator('[data-testid="stExpander"] summary').first.click()
                mgs.wait_idle(page)
            except Exception:  # noqa: BLE001
                pass
            shoot("modeli_sfe_rezultat")
        except Exception as error:  # noqa: BLE001
            print(f"  СБОЙ SFE: {type(error).__name__}: {str(error).splitlines()[0]}", flush=True)

        # «Свойства» → «Термофизические свойства».
        try:
            mgs.open_tab(page, "Свойства")
            mgs.open_tab(page, "Термофизические свойства")
            shoot("svoystva_termofiz_forma")
            root = mgs.main_area(page)
            mgs.click_button(page, root, "Рассчитать свойства")
            mgs.wait_idle(page)
            shoot("svoystva_termofiz_rezultat")
        except Exception as error:  # noqa: BLE001
            print(f"  СБОЙ термофизические: {type(error).__name__}: {str(error).splitlines()[0]}", flush=True)

        browser.close()
    print(f"done: кадров {counter}", flush=True)
    return 0


def sub_slug(name: str) -> str:
    return {
        "TTT/CCT": "ttt",
        "Ползучесть": "polzuchest",
        "Кривая течения": "krivaya_techeniya",
        "Отпуск": "otpusk",
        "Реаустенитизация": "reaust",
        "SFE, укрупнение и усталость": "sfe",
    }[name]


if __name__ == "__main__":
    raise SystemExit(main())

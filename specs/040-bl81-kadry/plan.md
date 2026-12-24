# Implementation Plan: BL-81 — полная пересъёмка кадров руководства 0.7.0 и пересборка установщика

**Branch**: `wave34-bl81` | **Date**: 2026-12-24 | **Spec**: [spec.md](./spec.md)

## Summary

Снять все 70 кадров руководства `tools/make_guide_screens.py` (12 сценариев) по коду 0.7.0 из
нейтрального пути (основной `D:\Pets\ThermoGar`, чтобы в конфиге mcp-* не было имени worktree);
перенести кадры в ветку и вернуть main чистым; пересобрать HTML из md; пересобрать установщик
тем же номером 0.7.0; прогнать тесты, healthcheck HEALTHY на распакованном stage и (при UAC)
smoke; оформить Spec Kit, результаты, отчёты и строку REGISTER; закоммитить в `wave34-bl81` и
запушить.

## Technical Context

**Language/Version**: Python 3.11 (`D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe`, `-B -X utf8`,
`PYTHONHASHSEED=0`), PowerShell (сборка/смоук), git.

**Primary Dependencies**: Streamlit + Playwright + Pillow + markdown (съёмка/HTML);
NSIS (`makensis.exe`) + bundled runtime (`ThermoGar-Installer-Assets\runtime-clean-3119`);
`tools/test_version_consistency.py`, `tools/test_wave21_x.py`, `tools/test_ui_databases_jm.py`,
`results/wave32_b/clean_install_check.py` (образец healthcheck).

**Storage**: worktree `D:\Pets\ThermoGar-w34b` (ветка `wave34-bl81`); кадры снимаются в основной
`D:\Pets\ThermoGar\docs\guide\img` (нейтральный путь), затем переносятся в worktree, `main`
возвращается чистым (`git checkout -- docs/guide/img`).

**Testing**: `python -m pytest tools/test_version_consistency.py`,
`python -m pytest tools/test_wave21_x.py`, `python -m pytest tools/test_ui_databases_jm.py`;
healthcheck — `results/wave32_b/clean_install_check.py` (распакованный `dist/stage`).

**Target Platform**: Windows.

**Constraints**: версию не менять (0.7.0); тег `v0.7.0` не двигать; `CHANGELOG.md` не менять; байты
`databases/` не менять; ничего не удалять (лишнее — `_to_delete/wave34_bl81/` с sha256); в `main`
не сливать.

## Constitution Check

- **I (данные)**: байты баз не трогаются; меняются только `docs/guide/img/*.png`, HTML руководства
  и новые `specs/tasks/results`.
- **II (ничего не удаляем)**: файлы не удаляются; неотслеживаемое лишнее — в `_to_delete/wave34_bl81/`.
- **III (число с доказательством)**: размер/sha256 установщика — из `build_installer.ps1` и
  `Get-FileHash`; «до» — `979F9200…F07411` из `WAVE32_B_OTCHET_RUKOVODITELU.md`.
- **IV (ворота)**: выпуск 0.7.0 уже закрыт; BL-81 — пересъёмка после выпуска, тег не трогается.
- **V (слова экрана)**: тексты экрана не меняем — кадры снимаются с текущего UI.
- **VI (одно дерево)**: работа в worktree `wave34-bl81`; кадры снимаются из основного дерева как из
  нейтральной копии кода (код одинаков), после переноса `main` возвращается чистым.

## Project Structure

```text
specs/040-bl81-kadry/{spec,plan,tasks}.md
docs/guide/img/*.png                       # 70 кадров пересняты под 0.7.0
docs/guide/ThermoGar_Guide_0.7.0.html      # пересобран из md
results/wave34_bl81/                       # лог съёмки, sha256, healthcheck
tasks/WAVE34_BL81_REPORT.md
tasks/WAVE34_BL81_OTCHET_RUKOVODITELU.md
tasks/REGISTER.md                          # строка BL-81 закрыта
D:\Pets\ThermoGar\dist\ThermoGar-0.7.0-win64.exe  # пересобран, перезаписан
```

## Риски

1. Съёмка долгая (12 сценариев, расчёты равновесий/моделей) — в фоне с журналом; машина засыпает.
2. `smoke_installed.ps1` требует UAC — сессия не elevated; если UAC недоступен, фиксируется честно.
3. HTML/кадра могут содержать историческое «0.6.0» (CHANGELOG-вставки) — критерий «только
   исторические разделы».
4. Пересборка установщика меняет sha256 из-за метки времени `payload-manifest.json` даже при
   идентичном коде — это ожидаемо («меняется только sha256»).

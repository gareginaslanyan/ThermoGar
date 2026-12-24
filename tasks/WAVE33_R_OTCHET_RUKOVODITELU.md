# Отчёт руководителю — волна 33-Р: выпуск 0.7.0 — CHANGELOG и релизный коммит

**Вердикт:** В `CHANGELOG.md` первой секцией записан `## 0.7.0 — 2026-12-24` в стиле 0.6.0 —
всё пользовательское, что вошло с 0.6.0, сверено с отчётами волн 27–32 и дорожной картой.
Код, версия и базы не менялись (`git diff` и `git grep` чисты). `test_version_consistency`
190 passed (нагрузка не изменилась). Ветка `wave33-release` запушена; тег НЕ ставился.

## Ветка и хеш

- Ветка: `wave33-release` (от `main` `21b0ee60`), в `main` не слито.
- Коммиты: `924a8d46` (CHANGELOG + Spec Kit 039), финальный docs-коммит (отчёты/реестр/результаты).

## Что в CHANGELOG (список блоков)

Секция `## 0.7.0 — 2026-12-24` — абзац-суть и 11 блоков с жирным началом:

1. Одиннадцать термобаз JMatPro — четырнадцать баз в списке, `jm_ni` по умолчанию;
2. Вкладка «Модели» (7 подвкладок: TTT/CCT, TTP M(C,N), ползучесть с полной кривой ε(t),
   кривая течения + вложенные «Прочность Ti (dTiStrength)» и «Прочность γ′/γ″ (dHTSol-overload)»,
   отпуск, реаустенитизация CHT/TTA/изотерма, SFE/укрупнение/усталость);
3. Термофизические свойства (λ, Vm, E/K/ν, Hall–Petch, η, σ);
4. Плотность и упругость на базах JMatPro (jm-плотность, jm-упругость VRH);
5. Поправки плотности HCP_A3 (пара Cr:N) и фазы Лавеса;
6. MCP-сервер по stdio (9 read-only инструментов);
7. Сетевой MCP-доступ (Streamable HTTP 127.0.0.1:8301, Bearer) и «Настройки → MCP-доступ»;
8. Дизайн (4-px шкала отступов, ограничение ширины окна 1150 px);
9. Руководство 0.7.0 (главы «Модели» и «MCP», обновлённые свойства/ограничения);
10. Исправления (verified-слой на `jm_*`, пустой старт `jm_ni`, рантайм с байткодом → HEALTHY);
11. Версия 0.7.0, установщик 151,1 МБ (158 395 589 Б).

## Чем доказано (критерии specs/039-release-0-7-0)

| Критерий | Да/нет | Доказательство |
|---|---|---|
| SC-001 CHANGELOG 0.7.0 первой секцией | да | `CHANGELOG.md` +45 строк; секция перед `## 0.6.0` |
| SC-002 diff только CHANGELOG+spec/tasks/results | да | `git diff main...HEAD --stat` (см. `results/wave33_r/diff_main_head.txt`) |
| SC-003 0.6.0 только историческое/стороннее | да | `git grep -n "0\.6\.0"` вне истории — только `Cargo.lock` (ico/ndk-sys/urlpattern) |
| SC-004 тест | да | `test_version_consistency` 190 passed |
| SC-005 оформление/коммит/пуш без тега | да | отчёты, REGISTER, `wave33-release` запушена, тег не ставился |

## Строки тестов

- `tools/test_version_consistency.py` — **190 passed in 4.43s** (нагрузка не изменилась — правки
  только в CHANGELOG/specs/tasks/results, вне нагрузки установщика).

## Файлы

- `CHANGELOG.md` (+ секция 0.7.0), `specs/039-release-0-7-0/{spec,plan,tasks}.md`
- `tasks/WAVE33_R_REPORT.md`, `tasks/WAVE33_R_OTCHET_RUKOVODITELU.md` (этот), `tasks/REGISTER.md`
- `results/wave33_r/`

## git log --oneline (ветка, на момент отчёта)

```
924a8d46 feat(33): CHANGELOG 0.7.0 + Spec Kit 039
21b0ee60 docs(25): смоук 0.7.0 OVERALL PASS (8/8), ворота до выпуска закрыты
```

## git status --short (на момент отчёта, до коммита отчёта)

```
 M tasks/REGISTER.md
?? results/wave33_r/
?? tasks/WAVE33_R_OTCHET_RUKOVODITELU.md
?? tasks/WAVE33_R_REPORT.md
```

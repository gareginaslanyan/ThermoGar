# Волна 30-К — вложить Ti/γ′/γ″ в «Кривую течению» (7 подвкладок) + снимки

Структурная правка вкладки «Модели» по решению владельца + снимки. Ветка `wave30-ti-nest`
(worktree `D:\Pets\ThermoGar-w30k`), база `main` = `71237443`. В `main` не сливалось.

## Итог одной строкой

Восьмая подвкладка «Прочность Ti и γ′/γ″» убрана; оба блока вложены в «Кривую течению» двумя
`st.expander` («Прочность Ti (dTiStrength)», «Прочность γ′/γ″ (dHTSol-overload)»); тесты зелёные
(286); снимки обеих тем сняты.

## Правки

### `app/thermogar_tab_models.py`

- `render_models_tab`: `st.tabs` вернулся к 7 именам; `ti_tab` удалён.
- `with flow_tab:` теперь:
  ```python
  _render_flow_block(...)
  st.divider()
  with st.expander("Прочность Ti (dTiStrength)", expanded=False):
      _render_ti_strength_block(services=services)
  with st.expander("Прочность γ′/γ″ (dHTSol-overload)", expanded=False):
      _render_precipitate_strength_block(services=services)
  ```
- Из `_render_ti_strength_block` и `_render_precipitate_strength_block` убран внутренний
  `st.markdown("**…**")` (заголовок блока теперь — заголовок `st.expander`). Логика, подписи,
  `quality`, `key` виджетов не менялись.

### `tools/test_tab_models.py`

`test_ti_and_precip_blocks_wired_in_models_tab` переписан: проверяет, что список `st.tabs` из 7
имён и без «Прочность Ti и γ′/γ″», что оба раскрытия и оба вызова блоков присутствуют в
`render_models_tab`.

## Тесты

`PYTHONHASHSEED=0`, `python -B -X utf8 -m pytest`:
`test_tab_models` + `test_jmatpro_flow` + `test_jmatpro_creep` + `test_version_consistency` —
**286 passed in 24.28s**. Нагрузка поставки 170 не менялась.

## Снимки

`results/wave30_k/snimki/` (сценарий `snimki.py`, запуск `run_app.cmd`, порт 8642, журнал
`snimki.log`): «Модели → Кривая течения» с двумя раскрытыми блоками (01) и результат
«Прочность Ti» (02), светлая/тёмная тема — 4 PNG. **Не проверены глазами.**

## Соответствие правилам

- `databases/` не менялись; версия/установщик/расчётные числа не тронуты.
- Ничего не удалялось (перенос внутри одного файла).
- В `main` не сливалось; коммит и пуш — в `wave30-ti-nest`.

## Git

`git log --oneline 71237443..wave30-ti-nest` (до финального docs-коммита раздела Git):

```
51c48954 docs(30-K): Spec Kit 035, отчёты, снимки обеих тем, строка реестра 30-К
67c1ea59 feat(30-K): вложить Ti/γ′/γ″ в «Кривую течению» двумя раскрытиями — «Модели» снова 7 подвкладок
```

`git status --short` на конец работы — пусто. В `main` не сливалось.

# Ресёрч дизайнера: layout и spacing (перед Дизайн-30)

Ветка `wave30-design-research`, worktree `D:\Pets\ThermoGar-wdres`. Волна-ресёрч: **правок кода нет** — только документ с выводами, применимыми к Streamlit-приложению ThermoGar. Спецификация волны — `specs/032-design-research/spec.md`, план — `specs/032-design-research/plan.md`, задачи — `specs/032-design-research/tasks.md`.

## Итог одной строкой

Пять из шести источников удалось достать хотя бы частично (Apple, Fluent, Material — полностью; Atlassian — шкала токенов из CSS сайта; Carbon — страница отдаётся, но контент рендерится клиентом и не извлечён; X-пост — недоступен). Общая закономерность систем — **явная шкала отступов на одном базовом шаге (4 px у Fluent/Atlassian, 8 pt у Apple/Material) + «близко = связано, далеко = отдельно» + группировка пространством вместо разделителей + адаптивность через классы/брейкпоинты**. ThermoGar уже частично идёт по этому пути (label 4 px к полю, межгрупповой шаг 16 px, текст ≤ 60ch), но шкала отступов не зафиксирована как явная система — это главный кандидат на P1.

---

## 1. Статус источников

| # | Источник | Статус | Что получено |
|---|---|---|---|
| 1 | X-пост Isaac (https://x.com/isaacdsign/status/2130374365435060500) | **недоступен** | нет: TCP-подключение к `x.com` не устанавливается (timeout, в т.ч. по IPv4). X требует вход и режет датацентровый трафик. |
| 2 | Apple HIG — Layout | **получен** | официальная markdown-версия страницы (`…/layout.md`, ссылка `rel="alternate"` в самой странице). |
| 3 | Atlassian — Spacing | **частично** | страница отдаётся (HTTP 200), но проза — SPA (Gatsby), в HTML её нет; из CSS сайта извлечена **шкала токенов `--ds-space-*`** (см. §2.2). |
| 4 | Carbon — Spacing overview | **страница есть, контент не извлечён** | HTTP 200, но контент грузится клиентом (Next.js + Payload CMS); в исходном HTML текста статьи нет. Числа не подставлены. |
| 5 | Fluent 2 — Layout | **получен** | server-rendered HTML (Astro), полный текст включая таблицу шкалы и брейкпоинты. |
| 6 | Material 3 — Canonical examples overview | **получен** | headless-рендер (Playwright), полный текст страницы-обзора. |

Правило «Источники» из `tasks/RULES.md`: для Carbon и X-поста конкретные величины **не подставлены**; что именно оттуда нужно — список в §6.

---

## 2. Тезисы по источникам

### 2.1 Apple HIG — Layout
Ссылка: https://developer.apple.com/design/human-interface-guidelines/layout (разделы указаны).

1. **Структура и согласованность.** «A consistent layout that adapts across display sizes, orientations, and multitasking configurations…» — раскладка задаёт структуру, знакомые отношения «контрол ↔ контент» дают узнаваемость на любой платформе (раздел «Discussion»).
2. **Порядок по важности (иерархия).** «Order content by relative importance»: самое важное — ближе к верху и к ведущей (leading) стороне; чтение идёт сверху вниз и от leading к trailing («Visual hierarchy»).
3. **Выравнивание и отступы = иерархия.** «Align elements to make them easier to scan, and use indentation to convey hierarchy»: выровненное читается как связанное, элемент с отступом — как подчинённый («Visual hierarchy»).
4. **Группировка связанного.** «Group related items… use negative space, container shapes, or separator lines» («Visual hierarchy»).
5. **Progressive disclosure.** «Use progressive disclosure to make layouts cleaner»: disclosure-треугольники, меню, вложенные представления, скроллируемые секции — меньше контента на экране сразу («Visual hierarchy»).
6. **Контролы отдельно от контента.** «Differentiate controls from content» (Liquid Glass, эффект края прокрутки), фон под контентом на всю ширину под сайдбарами/тулбарами («Visual hierarchy»).
7. **Адаптивность через size classes.** «Determine layout based on size classes, not device type or orientation»: горизонтальный/вертикальный класс `compact`/`regular` описывает реально доступное место, а не модель устройства («Adaptability → Size classes»).
8. **Не менять функциональность при смене класса.** «Keep functionality the same as size classes change»: меняется только объём видимого; при росте места tab bar → sidebar или раскрытие из overflow-меню («Adaptability → Size classes»).
9. **Guides и safe areas.** Layout guide задаёт прямоугольную область для полей и ширины текста; safe area — область без перекрытия системным UI («Guides and safe areas»).
10. **Числа для конкретных платформ.** tvOS: безопасные поля **60 pt** сверху/снизу и **80 pt** с боков; сетки — горизонтальный шаг **40 pt**, минимум вертикального **100 pt**; visionOS — центры кнопок не ближе **60 pt**; watchOS — не более 2–3 контролов в ряд («Platform considerations»).

Замечание: страница Layout в Apple — **про принципы + safe area/size classes**, явной «шкалы 4/8 pt» тут нет (числовые сетки — в соседних страницах HIG). Это важно для переноса: Apple даёт правила, а не токенную шкалу.

### 2.2 Atlassian — Spacing (частично)
Ссылка: https://atlassian.design/foundations/spacing .

1. Мета-описание страницы: «A spacing system simplifies the creation of page layouts and UI» — тезис «система отступов упрощает раскладку» заявлен на уровне страницы.
2. **Шкала токенов** из CSS сайта (`--ds-space-*`, значения — фактические px из официального CSS): `025→2px`, `050→4px`, `100→8px`, `150→12px`, `200→16px`, `250→20px`, `300→24px`, `500→40px`. Это **базовый шаг 4 px с полушагом 2 px** (2, 4, 6, 8, 12, 16, 20, 24, 32, 40…; из перечисленных 6 и 32 на этой странице не встретились и не утверждаются).
3. Токены применяются как CSS-переменные к заголовкам (`h1/h2` margin-top 40px, `h4` 24px, `h5` 16px, `h6` 20px), спискам (шаг между `li` 4px), ячейкам таблиц (padding 4px/8px) — то есть **одна шкала для текста, списков и таблиц**.
4. **Прозу (иерархия, плотность, группировка) извлечь не удалось** — она рендерится клиентом (Gatsby). Честная пометка: тезисы 2–3 опираются только на наблюдаемые CSS-токены, остальные разделы источника недоступны.

### 2.3 Carbon — Spacing overview (контент не извлечён)
Ссылка: https://www.carbondesignsystem.com/building-blocks/foundations/spacing/overview .

Страница отвечает HTTP 200, но её содержимое грузится клиентом (Next.js + Payload CMS, CDN `cdn.carbondesignsystem.com/cxp-prod-payload-cms`); в исходном HTML текста статьи нет, headless-рендер в этом окружении не довёл до DOM. **Конкретные величины (шкала токенов, спецификация 2x-сетки, поля) не подставлены** — по правилу «Источники». Что именно нужно — см. §6.

### 2.4 Fluent 2 — Layout
Ссылка: https://fluent2.microsoft.design/layout (разделы указаны).

1. **Назначение.** «Fluent’s layout system defines how our apps use space to create relationships between components, highlight what’s most important, and help people make decisions comfortably on any screen» («Layout», вводный абзац).
2. **Близость = связь.** «Elements… in close proximity are seen as being meaningfully related. As more space is added… their perceived relationship weakens»; один и тот же шаг = «related pieces that have equal weight» («Spacing and proximity»).
3. **Группировка пространством вместо линий.** «Space is used to denote groups… spacing creates logical sections… without having to use lines or other graphical elements as a divider» («Spacing and proximity»).
4. **Иерархия пустым пространством.** Больше воздуха вокруг = выше важность; плотная информация — дезориентирует; «White space lets the eye rest» («Creating hierarchy with empty space»).
5. **Глобальная шкала отступов, базовый шаг 4 px.** «The base unit is four pixels»; в шкале есть значения вне сетки — **2, 6, 10** для выравнивания иконок по 4-px сетке («Global spacing ramp»).
6. **Значения шкалы** (таблица «Token | Value»): `sizeNone 0, size20 2, size40 4, size60 6, size80 8, size100 10, size120 12, size160 16, size200 20, size240 24, size280 28, size320 32, size360 36, size400 40, size480 48, size520 52, size560 56`.
7. **Мультиплатформенность.** «In iOS… points (PT), Android… density-independent pixels (DP), Web React… pixels (PX)»; «Space is measured from an element’s bounding box» («Global spacing ramp»).
8. **Минимальные touch-цели.** «iOS & Web [44 × 44], Android [48 × 48]» («Applying Fluent spacing»).
9. **Сетка: столбцы, канавки, поля.** «All grids are made up of three elements: columns, gutters, and margins»; «A 12 column framework is common»; канавки — кратно базовому шагу; поля — снаружи столбцов, могут меняться на брейкпоинтах («Grid», «Grid anatomy»).
10. **Брейкпоинты.** Таблица: `small 320–479`, `medium 480–639`, `large 640–1023`, `x-large 1024–1365`, `xx-large 1366–1919`, `xxx-large 1920+` («Responsive design → Breakpoints»).
11. **Responsive vs adaptive + приёмы.** Responsive — одна fluid-раскладка; adaptive — несколько фиксированных; приёмы: reposition, resize, reflow, show/hide, re-architect (аналог progressive disclosure для размеров окна) («Composing layouts», «Responsive techniques»).

### 2.5 Material 3 — Canonical examples (overview)
Ссылка: https://m3.material.io/foundations/layout/canonical-examples/overview .

1. **Канонические примеры = готовые раскладки.** «Canonical layout examples are designs for common screen layouts across all breakpoints»; они «demonstrate how to implement the layout scaffold» и даны в коде («Overview»).
2. **Layout scaffold.** «A layout scaffold can include bar, rail, and pane regions» («Overview»).
3. **Три канонические раскладки.** «There are three canonical layout examples: feed, list-detail, and supporting pane. Each… has configurations for compact, medium, and expanded breakpoints» («Examples»).
4. **Feed.** «arrange elements like cards in a configurable grid for a quick, convenient view of a large amount of content» («Examples → Feed»).
5. **List-detail.** «display explorable lists of items alongside each item’s details… divides the window into two side-by-side panes» («Examples → List-detail»).
6. **Supporting pane.** «organize content into primary and secondary sections»: primary — «the majority of the window (typically about two-thirds)», secondary — «the remainder of the space» («Examples → Supporting pane»).
7. **Кастомные раскладки поверх канонических.** «build on top of canonical layouts or layer scaffold elements» («Advanced custom layouts»).
8. **Layering.** «Use the levitate adaptive strategy to create a layered layout» для сфокусированных задач (корзина, комментарии, событие календаря); «Layering panes helps people focus on a specific task» («Advanced custom layouts → Layering»).
9. **Брейкпоинты — «compact / medium / expanded»** (ранее «window size classes»): терминология изменилась, суть (класс доступного места) та же, что у Apple size classes («Overview»).

### 2.6 X-пост Isaac — получен 23.12.2026 (см. дополнение в конце)
Ссылка: https://x.com/isaacdsign/status/2130374365435060500 . Подключение к `x.com` не устанавливается (TCP timeout, в т.ч. с форсированным IPv4); контент требует входа в X. **Недоступен** — тезисы не формируются, содержимое не выдумывается.

---

## 3. Сравнение систем

### 3.1 Что общего (закономерность)

1. **Один базовый шаг сетки.** Fluent и Atlassian — **4 px** (с полушагом 2 px); Apple (на практике) и Material — **8 pt/dp**. Шаг 4 или 8 — деталь, но **единая арифметика** (все отступы кратны базовому шагу) — закономерность.
2. **Явная шкала отступов (токены).** Fluent: 0…56 (17 ступеней); Atlassian: `--ds-space-*` 2…40+; у обеих — токен вместо «подбор пикселя на глаз».
3. **Близость = связь, пустота = граница.** Apple («group related items… negative space»), Fluent («spacing creates logical sections without… divider»), Material (панели/районы) — одно и то же: **группировка пространством, а не линиями**.
4. **Иерархия через отступы/выравнивание.** Apple («align… indentation to convey hierarchy», «order content by relative importance»), Fluent («more spacing = higher importance»), Material («primary area ~2/3») — важное крупнее и отделено.
5. **Progressive disclosure.** Apple («progressive disclosure»), Fluent («re-architect… progressive disclosure»), ThermoGar уже использует (свёрнутые блоки) — закономерность для плотных рабочих экранов.
6. **Адаптивность по классам места, а не по устройству.** Apple size classes (compact/regular), Fluent breakpoints (small…xxx-large), Material (compact/medium/expanded) — решение от доступной ширины, не от модели.
7. **Канонические экраны.** Material (feed / list-detail / supporting pane) и Fluent (12-колоночная сетка + брейкпоинты) дают готовые паттерны раскладки.

### 3.2 Где расходятся

| Ось | Расхождение |
|---|---|
| Базовый шаг | 4 px (Fluent, Atlassian) vs 8 pt (Apple, Material) |
| Форма подачи | Apple — принципы + safe area (без токенной шкалы); Fluent/Atlassian — таблица токенов; Material — канонические раскладки + scaffold |
| Плотность/компактность | Apple и Material подчёркивают компактный режим через size classes; Fluent — через брейкпоинты; у Atlassian — отдельная тема «spacing» (плотность) в data-атрибутах |
| Адаптивность | Apple — size classes + safe areas; Fluent — 6 брейкпоинтов; Material — 3 класса (compact/medium/expanded) |

### 3.3 Закономерность vs вкус

- **Закономерность**: единая арифметика отступов; группировка пространством; иерархия расстоянием; progressive disclosure; решение раскладки от доступного места.
- **Вкус конкретной системы**: точное значение базового шага (4 vs 8); число и границы брейкпоинтов (6 у Fluent, 3 у Material, 2 класса у Apple); наличие/форма токенной шкалы (есть у Fluent/Atlassian, нет на layout-странице Apple).

**Вывод для ThermoGar**: переносить закономерности, а не «4 или 8». Но раз приложение уже использует **4 px (label) и 16 px (группа)** — естественно закрепить **4-px шкалу** (совпадает с Fluent и Atlassian, двумя системами «web/product», ближе к Streamlit, чем Apple/Material мобильные).

---

## 4. Перенос на ThermoGar

### 4.1 Что уже соответствует (с доказательством)

- **Группировка пространством, а не линиями.** `app/style.css` задаёт `stVerticalBlock row-gap: 16px` («явный межгрупповой ритм») и `stWidgetLabel margin-bottom: 4px` — то есть «подпись ближе к своему полю, чем к следующей группе» (норма L-2). Это ровно закономерность «близко = связано».
- **Шаг 4 px.** label-gap 4 px совпадает с базовым шагом Fluent/Atlassian.
- **Progressive disclosure.** Свёрнутые блоки «Точность и критерии»/«Параметры модели» (волна 21-М) — тот же приём, что у Apple/Fluent.
- **Ограничение ширины текста.** `max-width: 60ch` для сплошного текста (T-6/D-27) — аналог «restrict the width of text for optimal readability» у Apple и «manuscript grid» у Fluent.
- **Прилипающая строка действия.** `sticky` строка `tg_action_<экран>` — аналог «bar region»/fixed-областей scaffold.

### 4.2 Предложения (без правок кода — только предложения)

**P1 — зафиксировать явную шкалу отступов 4 px.**
Сейчас отступы заданы точечно (4, 16, 12, 60ch). Предложение: завести в `app/style.css` (или в отдельном слое) явную шкалу `--tg-space-1=4px … -2=8px, -3=12px, -4=16px, -6=24px, -8=32px, -10=40px, -12=48px` (как `--ds-space-*` у Atlassian / `sizeN` у Fluent) и выражать межгрупповые/межблочные отступы только через неё. Дизайн-30 проверяет: ни одного «голого» px вне шкалы.

**P1 — вернуть ограничение ширины окна (находка 38 аудита 21-А).**
Селектор `.main .block-container` в `style.css:4` не срабатывает в Streamlit 1.62 (класса `main` нет), поэтому ширина 1150 px (норма L-6) не задаётся. Это напрямую ломает адаптивность/читаемость: раскладка растягивается на всю ширину. Предложение: заменить селектор на актуальный (`[data-testid="stMainBlockContainer"]`) и связать с масштабом окна — по Fluent это зона «large/x-large» (640–1023 / 1024–1365), по Material — «expanded». Проверяется снимком.

**P2 — иерархия заголовков расстоянием.**
Apple/Fluent: важное отделяется большим отступом. Сейчас h2 и h3 оба 22 px (T-4, аудит 21-А) — заголовки неотличимы. Предложение: дать заголовкам разный «воздух» сверху (например, h3 < h2 по верхнему отступу) и/или вернуть различие кеглей, чтобы иерархия читалась и по spacing, и по типографике.

**P2 — группировка форм: один межгрупповой шаг, один внутригрупповой.**
Fluent: «within components, smaller spacers…; pattern/layout spacing — larger». Предложение: формализовать две роли — `gap-in-group` (4–8 px) и `gap-between-groups` (16–24 px) — и проверить, что внутри блока полей поля собраны тесно, а между блоками (состав / точность / параметры) — явный разрыв.

**P2 — карта канонических раскладок.**
Material даёт три паттерна. Предложение: в Дизайн-30 зафиксировать, какой экран ThermoGar к какому паттерну относится: боковая панель + основная область = **supporting pane** (primary ~2/3, secondary — сайдбар); «Модели» с блоками-карточками = **feed/список**; «Свойства» с таблицей + формой = **list-detail**. Это даёт общий язык для проверки раскладки.

**P3 — плотность как явная опция.**
Fluent/Atlassian: плотность — отдельное измерение (breakpoints/тема spacing). Предложение: проверить, не нужен ли компактный режим таблиц (много `st.dataframe`) и форм на маленьком окне; как минимум зафиксировать единый шаг строк таблиц и не допускать «теснее в одном месте, свободнее в другом».

**P3 — минимальные интерактивные цели.**
Fluent: 44×44 (web/iOS), 48×48 (Android). Для десктопного Streamlit это не обязательно, но кнопки/переключатели не должны сжиматься ниже разумного кликабельного размера при компактной раскладке — занести в чек-лист.

---

## 5. Чек-лист для Дизайн-30 (13 проверяемых правил)

Каждое правило проверяется «да/нет» по коду или снимку; ссылки на источник — в скобках.

1. **Единая шкала отступов.** Все отступы в `style.css`/раскладке — из одной 4-px шкалы (4/8/12/16/24/32/40/48); «голых» px вне шкалы нет (Fluent «base unit is four pixels», Atlassian `--ds-space-*`).
2. **Подпись ближе к полю, чем к следующей группе.** `label→field` = 4 px, `field→следующая группа` ≥ 16 px (норма L-2; Fluent «spacing and proximity»).
3. **Группировка пространством.** Границы блоков выражены отступом, а не дополнительными линиями/рамками, где это возможно (Fluent «without… divider», Apple «group related items… negative space»).
4. **Иерархия заголовков.** h2 ≠ h3 по кеглю и/или по верхнему отступу; вложенность не более 2 уровней (Apple «indentation to convey hierarchy»; норма T-4/N-4).
5. **Не более 7 верхних вкладок** и не более 2 уровней вложенности (нормы N-2/N-4; сейчас 8 — находка 2 волны 29).
6. **Ширина текста ≤ 60–75 ch.** Сплошной текст не растягивается на всю ширину (Apple «restrict the width of text», Fluent «manuscript grid», норма T-6/D-27).
7. **Ширина окна ограничена и адаптивна.** Действует ограничение ширины (норма L-6; находка 38 аудита 21-А) и раскладка не «разъезжается» при изменении ширины окна (Apple size classes, Fluent breakpoints).
8. **Progressive disclosure.** Редкие/расширенные параметры — в свёрнутых блоках; основной путь не требует раскрытия (Apple «progressive disclosure», Fluent «re-architect»).
9. **Контролы отделены от контента** визуально (рамка/фон), не теряясь в тексте (Apple «differentiate controls from content»; норма C-2c — границы полей).
10. **Плотность единообразна.** Шаг строк таблиц и форм одинаков на всех экранах; нет «тесно/свободно» в одном окне (Fluent «roomy visual rhythm», Atlassian «spacing» theme).
11. **Минимальный интерактивный размер.** Кнопки/переключатели ≥ ~32 px по высоте (десктоп), не сжимаются при компактной раскладке (Fluent touch-цели).
12. **Каждый экран отнесён к каноническому паттерну.** Сайдбар+контент = supporting pane, блоки = feed/список, таблица+форма = list-detail (Material canonical examples).
13. **Поля/края единообразны.** Внешние поля страницы и внутренние поля блоков согласованы (Apple safe area/guides, Fluent margins).

---

## 6. Что нужно достать владельцу (недоступный материал)

Правило «Источники»: числа из этих источников **не подставлены**. Список для мастера — что именно нужно и зачем.

| # | Источник | Что именно нужно |
|---|---|---|
| 1 | X-пост https://x.com/isaacdsign/status/2130374365435060500 | полный текст поста (и, если есть, изображения отдельно). Нужно: какие тезисы о layout/spacing автор приводит. Без входа в X недоступен. |
| 2 | Atlassian https://atlassian.design/foundations/spacing | текст страницы (проза): рекомендованная шкала отступов целиком, правила иерархии/плотности, применение `--ds-space-*` к группам. Извлечена только часть CSS-токенов (§2.2). |
| 3 | Carbon https://www.carbondesignsystem.com/building-blocks/foundations/spacing/overview | текст страницы: полная шкала токенов (spacing scale), спецификация сетки (колонки/канавки/поля), правила плотности и группировки. Страница отдаётся, но контент грузится клиентом. |

Для ThermoGar достаточно: **шкала отступов Carbon и полная шкала Atlassian** (сверить с 4-px шкалой из §4.2) и **правила группировки/плотности** — остальное уже покрыто Apple/Fluent/Material.

---

## Файлы волны

- `tasks/DESIGN_RESEARCH_LAYOUT.md` — этот документ.
- `results/wave30_design_research/sources.md` — сводка статусов + ссылки.
- `results/wave30_design_research/excerpts_apple.md`, `excerpts_fluent.md`, `excerpts_material.md`, `excerpts_atlassian_tokens.md`, `excerpts_carbon.md`, `excerpts_x_post.md` — выдержки/цитаты.
- `tasks/WAVE30_DESIGN_RESEARCH_OTCHET_RUKOVODITELU.md` — отчёт руководителю.
- `specs/032-design-research/{spec,plan,tasks}.md` — Spec Kit-артефакты.

## Дополнение 23.12.2026 — X-пост получен (через api.fxtwitter.com)

Пост https://x.com/isaacdsign/status/2130374365435060500 — анонс статьи Isaac «Color for Designers»
(8 дек 2026), https://x.com/i/article/2130352207610388480. Текст получен полностью
(`results/wave30_design_research/excerpts_x_post.md`); изображения не анализировались.
Тема — **цвет, а не layout/spacing**: в раздел сравнения layout тезисы не добавляются.

Тезисы статьи (для цветовой части дизайна): приглушённая палитра, яркое — только для внимания
(главная кнопка); greyscale-тест; один бренд-цвет + нейтрали; 60-30-10; шкала 10 ступеней
вместо придумывания оттенков; имена цветов по роли (text-secondary, error), не по виду;
один цвет для кликабельного; состояния default/hover/pressed/focused/disabled; тёмная тема
не «инверсия» (тёмно-серый вместо чёрного, светлее поверхности, приглушённые цвета);
контраст текста ≥ 4.5:1; не полагаться на цвет (иконка/текст, подписи на графиках);
жёлтый/синий по-разному светлы; тонировать серые и тени; судить цвет в контексте.

Предложение к чек-листу Дизайн-30: (14) контраст текста ≥4.5:1; (15) статус/ошибка не только
цветом; (16) имена ролей цветов из палитры; (17) тёмная тема не инверсия; (18) проверка в
оттенках серого.
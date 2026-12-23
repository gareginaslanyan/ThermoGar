# Fluent 2 — Layout (выдержки)

Источник: https://fluent2.microsoft.design/layout (server-rendered HTML).

## Цитаты (дословно, англ.)

- «Fluent’s layout system defines how our apps use space to create relationships between components, highlight what’s most important, and help people make decisions comfortably on any screen.» — вводный абзац.
- «Elements in a design that are in close proximity are seen as being meaningfully related. As more space is added between elements, their perceived relationship weakens. Elements arranged in the same spacing pattern are seen as related pieces that have equal weight and implied connection.» — Spacing and proximity.
- «Used correctly, spacing creates logical sections of content on a page without having to use lines or other graphical elements as a divider.» — Spacing and proximity.
- «UI elements that have more spacing around them draw more focus and tend to be perceived as higher in importance than elements that have less space around them. …Too much dense information can also be disorienting and overwhelming. White space lets the eye rest…» — Creating hierarchy with empty space.
- «The base unit is four pixels which allows a scale of supported sizes. A 4x system reduces confusion while being easy to implement.» — Global spacing ramp.
- «To create consistency, the ramp includes values that fall outside of the four pixel units. The values 2, 6, and 10 account for extra padding in the Fluent icons and help to align the icons to the four pixel grid. Space is measured from an element’s bounding box.» — Global spacing ramp.
- «In iOS, values are measured in points (PT), in Android, density-independent pixels (DP), and in Web React, pixels (PX).» — Global spacing ramp.
- «All grids are made up of three elements: columns, gutters, and margins. …A 12 column framework is common for its flexibility and easy division.» — Grid anatomy.

## Шкала отступов (таблица «Token | Value»)

| Token | Value (px) |
|---|---|
| sizeNone | 0 |
| size20 | 2 |
| size40 | 4 |
| size60 | 6 |
| size80 | 8 |
| size100 | 10 |
| size120 | 12 |
| size160 | 16 |
| size200 | 20 |
| size240 | 24 |
| size280 | 28 |
| size320 | 32 |
| size360 | 36 |
| size400 | 40 |
| size480 | 48 |
| size520 | 52 |
| size560 | 56 |

## Брейкпоинты (таблица)

| Size class | Breakpoint range |
|---|---|
| small | 320–479 |
| medium | 480–639 |
| large | 640–1023 |
| x-large | 1024–1365 |
| xx-large | 1366–1919 |
| xxx-large | 1920 and up |

## Touch-цели

«minimum touch targets on mobile devices, iOS & Web [44 x 44], Android [48 x 48]». — Applying Fluent spacing.

## Responsive-приёмы (список раздела)

Reposition · Resize · Reflow · Show/hide · Re-architect (аналог progressive disclosure для размеров окна).

# Apple HIG — Layout (выдержки)

Источник: https://developer.apple.com/design/human-interface-guidelines/layout
(официальная markdown-версия той же страницы: https://developer.apple.com/design/human-interface-guidelines/layout.md).

## Цитаты (дословно, англ.)

- «A consistent layout that adapts across display sizes, orientations, and multitasking configurations helps people understand and enjoy your app or game on all their devices.» — вводный абзац.
- «**Order content by relative importance.** People often start by viewing content in reading order — that is, from top to bottom and from the leading to trailing side — so place the most important items near the top and leading side of the window or display.» — Visual hierarchy.
- «**Align elements to make them easier to scan, and use indentation to convey hierarchy.** …People assume that aligned items are related to each other, and conversely, they perceive indented items as subordinate to the item they follow.» — Visual hierarchy.
- «**Group related items to clearly express related information or functions.** For example, you might use negative space, container shapes, or separator lines to show which elements are related and which are unrelated.» — Visual hierarchy.
- «**Use progressive disclosure to make layouts cleaner and easier to interact with.** …Use disclosure triangles, menus, or nested views to reduce how much content to initially display.» — Visual hierarchy.
- «**Determine layout based on size classes, not device type or orientation.** Size classes describe the actual space available…» — Adaptability → Size classes.
- «**Keep functionality the same as size classes change, and keep layout changes recognizable and familiar to the platform.** …Consider taking advantage of larger spaces to switch from a tab bar to a sidebar…» — Adaptability → Size classes.
- «A *layout guide* defines a rectangular region that helps you position, align, and space your content on the screen. The system includes predefined layout guides that make it easy to apply standard margins around content and restrict the width of text for optimal readability.» — Guides and safe areas.

## Числа (из текста, с разделами)

- tvOS safe area: «Inset primary content **60 points** from the top and bottom of the screen, and **80 points** from the sides.» — Platform considerations → tvOS.
- tvOS grid (2–9 колонок): горизонтальный шаг «**40 pt**», «Minimum vertical spacing **100 pt**» (одинаково для 2–9 колонок). — Platform considerations → tvOS → Grids.
- visionOS: «place buttons so their centers are at least **60 points** apart». — visionOS.
- watchOS: «display no more than three buttons that contain glyphs — or two buttons that contain text — in a row». — watchOS.
- macOS: «Avoid placing controls or critical information at the bottom of a window.» — macOS.

## Замечание о сетке

На странице Layout **нет** явной «шкалы 4/8 pt» в виде токенов: Apple даёт принципы + safe-area/size-class числа. Числовые сетки (8 pt) лежат в соседних страницах HIG, которые в задание не входили.

# Ресёрч layout/spacing — сводка источников

Волна `wave30-design-research`. Все выдержки — текст источников; картинки/видео не анализировались (модель их не видит).

## Статус

| # | Источник | URL | Статус | Файл выдержек |
|---|---|---|---|---|
| 1 | X-пост Isaac | https://x.com/isaacdsign/status/2130374365435060500 | недоступен (TCP timeout) | `excerpts_x_post.md` |
| 2 | Apple HIG — Layout | https://developer.apple.com/design/human-interface-guidelines/layout | получен (`.md`) | `excerpts_apple.md` |
| 3 | Atlassian — Spacing | https://atlassian.design/foundations/spacing | частично (токены из CSS) | `excerpts_atlassian_tokens.md` |
| 4 | Carbon — Spacing overview | https://www.carbondesignsystem.com/building-blocks/foundations/spacing/overview | страница есть, контент не извлечён | `excerpts_carbon.md` |
| 5 | Fluent 2 — Layout | https://fluent2.microsoft.design/layout | получен (SSR HTML) | `excerpts_fluent.md` |
| 6 | Material 3 — Canonical examples overview | https://m3.material.io/foundations/layout/canonical-examples/overview | получен (headless-рендер) | `excerpts_material.md` |

## Способ получения

- Окружение без надёжного IPv6: доступ по IPv4 (`curl -4`); веб-фетч по умолчанию висел на IPv6.
- Apple: страница публикует `rel="alternate" type="text/markdown"` → скачана официальная `…/layout.md`.
- Fluent: страница отдаёт полный текст в HTML (Astro SSR).
- Material/Atlassian/Carbon — SPA; Material удалось отрендерить headless (Playwright 1.62 из `.venv-windows`); Atlassian/Carbon до DOM не доведены (бот-защита/клиентский контент).

## Ссылки (полные, для воспроизведения)

1. https://x.com/isaacdsign/status/2130374365435060500?s=20
2. https://developer.apple.com/design/human-interface-guidelines/layout (markdown: https://developer.apple.com/design/human-interface-guidelines/layout.md )
3. https://atlassian.design/foundations/spacing
4. https://www.carbondesignsystem.com/building-blocks/foundations/spacing/overview
5. https://fluent2.microsoft.design/layout
6. https://m3.material.io/foundations/layout/canonical-examples/overview

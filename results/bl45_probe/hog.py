"""Пожиратель памяти для пробы BL-45.

Ест примерно 1,2 ГиБ в секунду блоками по 64 МиБ — темп отказов 16-А
(«съедал больше гигабайта в секунду»), при котором сторож с опросом раз в
секунду не успевал.
"""

from __future__ import annotations

import time

BLOCK = 64 * 1024 * 1024
PAUSE_S = 0.05

blocks: list[bytearray] = []
while True:
    blocks.append(bytearray(BLOCK))
    time.sleep(PAUSE_S)

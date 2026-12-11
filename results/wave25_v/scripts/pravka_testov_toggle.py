"""Правка четырёх проверок `test_physical_overrides_toggle.py` под две поправки.

Волна 25-В добавила вторую заполненную правку (плотность азота), поэтому в
`warnings` перед прочими строками стоит два текста поправок. Проверки,
сравнивавшие позиции, переведены на сравнение без строк поправок — смысл тот же:
«остальные предупреждения от галочки не зависят».
"""

from pathlib import Path

P = Path(__file__).resolve().parents[3] / "tools" / "test_physical_overrides_toggle.py"
text = P.read_text(encoding="utf-8")

pairs = [
    (
        '    assert off["warnings"][0].startswith(USER_OFF_PREFIX)\n'
        '    assert not any(CR_OVERRIDE_PREFIX in text for text in off["warnings"])\n'
        '    assert off["warnings"][1:] == on["warnings"][1:]\n',
        '    assert off["warnings"][0].startswith(USER_OFF_PREFIX)\n'
        '    assert not any(CR_OVERRIDE_PREFIX in text for text in off["warnings"])\n'
        '    assert _without_override_notes(off["warnings"]) == _without_override_notes(\n'
        '        on["warnings"])\n',
    ),
    (
        '    assert off["warnings"][0].startswith(USER_OFF_PREFIX)\n'
        '    assert not any(CR_OVERRIDE_PREFIX in text for text in off["warnings"])\n'
        '    assert off["warnings"][1:] == on["warnings"][1:]\n'
        '    off_row = off["phase_rows"][0]\n',
        '    assert off["warnings"][0].startswith(USER_OFF_PREFIX)\n'
        '    assert not any(CR_OVERRIDE_PREFIX in text for text in off["warnings"])\n'
        '    assert _without_override_notes(off["warnings"]) == _without_override_notes(\n'
        '        on["warnings"])\n'
        '    off_row = off["phase_rows"][0]\n',
    ),
    (
        '    assert off["warnings"][0].startswith(USER_OFF_PREFIX)\n'
        '    assert off["warnings"][1:] == on["warnings"][1:]\n',
        '    assert off["warnings"][0].startswith(USER_OFF_PREFIX)\n'
        '    assert _without_override_notes(off["warnings"]) == _without_override_notes(\n'
        '        on["warnings"])\n',
    ),
    (
        '    warnings = projection["warnings"]\n'
        '    assert warnings[0].startswith(CR_OVERRIDE_PREFIX)\n'
        '    assert warnings[1].startswith(EXCLUDED_PREFIX)\n'
        '    assert "BCC_B2 (связана с BCC_A2" in warnings[1]\n'
        '    assert sum(text.startswith(EXCLUDED_PREFIX) for text in warnings) == 1\n'
        '    assert warnings[1] in [element.value for element in at.warning]\n',
        '    warnings = projection["warnings"]\n'
        '    assert warnings[0].startswith(CR_OVERRIDE_PREFIX)\n'
        '    excluded = next(\n'
        '        text for text in warnings if text.startswith(EXCLUDED_PREFIX))\n'
        '    assert "BCC_B2 (связана с BCC_A2" in excluded\n'
        '    assert sum(text.startswith(EXCLUDED_PREFIX) for text in warnings) == 1\n'
        '    assert excluded in [element.value for element in at.warning]\n',
    ),
    (
        '    # Без поправок отметка «выключены пользователем» первая, снятая фаза — вторая.\n'
        '    _toggle(at).uncheck().run()\n'
        '    off = _prepare(at)["projection"]\n'
        '    assert off["warnings"][0].startswith(USER_OFF_PREFIX)\n'
        '    assert off["warnings"][1] == warnings[1]\n',
        '    # Без поправок отметка «выключены пользователем» первая, снятая фаза —\n'
        '    # следующая за ней.\n'
        '    _toggle(at).uncheck().run()\n'
        '    off = _prepare(at)["projection"]\n'
        '    assert off["warnings"][0].startswith(USER_OFF_PREFIX)\n'
        '    assert off["warnings"][1] == excluded\n',
    ),
]
for old, new in pairs:
    assert old in text, old[:80]
    text = text.replace(old, new, 1)
P.write_bytes(text.encode("utf-8"))
print("patched", len(pairs))

"""Поправить цифры Лавеса в §8.9 на посчитанные (`results/wave25_v/laves_ocenka.txt`)."""

from pathlib import Path

P = Path(__file__).resolve().parents[3] / "docs" / "DATABASES.md"
text = P.read_text(encoding="utf-8")
old = (
    "Цифры\nдля решения — `results/wave25_v/laves_ocenka.txt`: достройка по формуле самой\n"
    "базы даёт ρ(`LAVES_PHASE`) ≈ 9,01 г/см³ и ρ(сплава) ≈ 8,33 г/см³ (+2,8 % к\n"
    "датащиту 8,1); подстановка реальных соединений — 8,77 и 8,25 г/см³. Обе цифры\n"
    "не внесены."
)
new = (
    "Цифры\nдля решения — `results/wave25_v/laves_ocenka.txt`: достройка по формуле самой\n"
    "базы даёт ρ(`LAVES_PHASE`) = 8665,4 кг/м³ и ρ(сплава) = 8213,6 кг/м³ (+1,40 % к\n"
    "датащиту 8,1); подстановка плотностей реальных соединений — 8786,7 и\n"
    "8219,1 кг/м³ (+1,47 %). Ни одна из цифр не внесена."
)
assert old in text
P.write_bytes(text.replace(old, new, 1).encode("utf-8"))
print("ok")

"""Volna 25-B, shag 1: inventar' chisel, kotorye konwerter izmenil v bazah.

Srawniwaem postawlqemye fajly s ishodnikami po BAJTAM. Nichego ne menqem:
skript tol'ko chitaet databases/ i pishet otchet w results/wave25_b/.

Metod. Fajl razbiraetsq na AKTIWNYE TDB-komandy (komanda — posledowatel'nost'
strok do '!'; stroki, nachinaüschie s '$', propuskaütsq). Komandy sopostawlqütsq
po klüchu (imq komandy + imq parametra/funkcii), ne po nomeru stroki, potomu
chto konwerter wstawlqet i perenosit kommentarii. Zatem srawniwaütsq spiski
chisel wnutri sopostawlennyh komand.

Dlä komand PHASE otsekaetsq hwost ot perwogo '>' — äto opisanie fazy MatCalc
i priorytet '>> N', kotorye konwerter perenosit w kommentarii; äto ne
termodinamicheskoe chislo.
"""

from __future__ import annotations

import hashlib
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT_DIR = ROOT / "results" / "wave25_b"

# Chislovoj blob celikom, wmester s defektnymi formami wrode '6000.00.00':
# tak widno, chto konwerter snal lishnüü drobnüü chast'.
NUMBER_RE = re.compile(
    r"(?<![A-Za-z0-9_.])[-+]?(?:\d[\d.]*(?:[eE][-+]?\d+)?|\.\d[\d.]*)"
)

# Prawila konwertera, kotorye mogut tronut' chisla.
# (imq w pasporte, regex, chto delaet, menqet li ZnACHENIE)
RULES = [
    (
        "duplicated_temperature_tokens_repaired",
        re.compile(r"\b273\.00\s+273\b"),
        "snqt token '273' posle nizhnej granicy temperatury",
        "DA, esli token byl chlenaü wyrazheniq (sm. shag 2)",
    ),
    (
        "duplicated_decimal_temperatures_repaired",
        re.compile(r"\b(\d+\.\d+)\.\d+([ \t]+[NYny]\b)"),
        "snqt lishnüü drobnüü chast' '6000.00.00' -> '6000.00'",
        "net: granica ostaetsq 6000.00",
    ),
    (
        "duplicated_function_tails_repaired",
        re.compile(r";\s*6000\.00\s+N\s*;\s*6000\.00\s+N\b"),
        "snqt powtor hwosta '; 6000.00 N'",
        "net: powtor toj zhe granicy",
    ),
    (
        "mnb4_constituent_relics_repaired",
        re.compile(r"(?i)^\s*CONSTITUENT\s+MNB4\b"),
        "snqt ostatok opisanija fazy '> >> 1'",
        "net: äto ne parametr",
    ),
    (
        "g_phase_parameter_separator_repaired",
        re.compile(r"(?i)PARAMETER\s+G\(G_PHASE\s*;"),
        "zamenil ';' na ',' posle imeni fazy",
        "net: chisel ne tronut",
    ),
    (
        "missing_terminal_bangs_repaired",
        re.compile(r"(?i)^\s*PARAMETER\s+L\(LAVES_PHASE,MN,TI:NI;0\)"),
        "dopisal ' !' w konce komandy",
        "net: chisel ne tronut",
    ),
]

BASES = [
    {
        "key": "mc_fe",
        "title": "mc_fe 2.062 (Fe)",
        "original": "databases/original/fe/mc_fe_v2062.tdb",
        "clean": "databases/converted/fe/mc_fe_v2062.thermogar.tdb",
        "merged": "databases/converted/fe/mc_fe_v2062_with_mobility.thermogar.tdb",
        "report": "databases/converted/fe/mc_fe_v2062.thermogar.tdb.json",
    },
    {
        "key": "mc_ni",
        "title": "mc_ni 2.036 (Ni)",
        "original": "databases/original/ni/mc_ni_v2036.tdb",
        "clean": "databases/converted/mc_ni_v2036.garcalc.tdb",
        "merged": "databases/converted/mc_ni_v2036_with_mobility.garcalc.tdb",
        "report": "databases/converted/mc_ni_v2036.garcalc.tdb.json",
    },
    {
        "key": "mc_al",
        "title": "mc_al 2.037 (Al)",
        "original": "databases/original/al/mc_al_v2037.tdb",
        "clean": "databases/converted/al/mc_al_v2037.thermogar.tdb",
        "merged": "databases/converted/al/mc_al_v2037_with_mobility.thermogar.tdb",
        "report": "databases/converted/al/mc_al_v2037.thermogar.tdb.json",
    },
]


def read_text(path: Path) -> str:
    raw = path.read_bytes()
    for enc in ("utf-8-sig", "utf-8", "cp1252", "latin-1"):
        try:
            return raw.decode(enc)
        except UnicodeDecodeError:
            continue
    return raw.decode("latin-1", errors="replace")


def sha256_of(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def numbers(text: str) -> list[str]:
    return NUMBER_RE.findall(text)


def parse_commands(text: str) -> list[dict]:
    """Aktiwnye komandy: stroki do '!', '$'-stroki propuskaütsq."""
    commands: list[dict] = []
    buf: list[str] = []
    start: int | None = None
    for idx, raw_line in enumerate(text.splitlines(), 1):
        stripped = raw_line.lstrip()
        if stripped.startswith("$"):
            continue
        if not buf and not stripped.strip():
            continue
        if start is None:
            start = idx
        buf.append(raw_line)
        if "!" in raw_line:
            commands.append(
                {
                    "start_line": start,
                    "end_line": idx,
                    "text": re.sub(r"\s+", " ", " ".join(buf)).strip(),
                }
            )
            buf = []
            start = None
    if buf:  # komanda bez '!' w konce fajla
        commands.append(
            {
                "start_line": start,
                "end_line": len(text.splitlines()),
                "text": re.sub(r"\s+", " ", " ".join(buf)).strip(),
            }
        )
    return commands


def command_key(cmd: str) -> str:
    """Klüch komandy: imq komandy + imq parametra/funkcii/fazy."""
    m = re.match(r"(?i)(PARAMETER|FUNCTION|PHASE|CONSTITUENT|TYPE_DEFINITION|"
                 r"DEFAULT_COMMAND|DATABASE_INFO|REFERENCE_FILE|LIST_OF_REFERENCES|"
                 r"ADD_COMPOSITION_SET|CREATE_NEW_PHASE|ASSESSED_SYSTEMS|"
                 r"TEMPERATURE_LIMITS|VERSION_DATE|ELEMENT|SPECIES)\s*", cmd)
    if not m:
        return cmd.split(" ")[0].upper()
    head = m.group(1).upper()
    rest = cmd[m.end():]
    if head in ("PARAMETER", "FUNCTION"):
        # imq parametra/funkcii — do perwogo probela ili ';'
        name = re.split(r"[\s(]", rest, maxsplit=1)[0].strip()
        # klüch parametra — polnoe imq s podreshetkami: G(PDMN_B2,MN:PD;0)
        pm = re.match(r"[^(]*\([^)]*\)", rest)
        if pm:
            return f"{head} {pm.group(0).strip().upper()}"
        return f"{head} {name.upper()}"
    if head == "PHASE":
        return f"PHASE {rest.split(' ')[0].strip().upper()}"
    if head == "CONSTITUENT":
        return f"CONSTITUENT {rest.split(' ')[0].strip().upper()}"
    if head == "TYPE_DEFINITION":
        return f"TYPE_DEFINITION {' '.join(rest.split(' ')[:2]).strip().upper()}"
    return f"{head} {rest.split(' ')[0].strip().upper()}"


def strip_phase_description(cmd: str) -> str:
    """Ubrat' hwost opisanija fazy MatCalc (ot perwogo '>')."""
    if not cmd.upper().startswith("PHASE "):
        return cmd
    idx = cmd.find(">")
    return cmd[:idx].strip() if idx >= 0 else cmd


def rule_hits(text: str) -> dict[str, list[dict]]:
    hits: dict[str, list[dict]] = {name: [] for name, _rx, _d, _v in RULES}
    for idx, raw_line in enumerate(text.splitlines(), 1):
        if raw_line.lstrip().startswith("$"):
            continue
        for name, rx, _desc, _val in RULES:
            if rx.search(raw_line):
                hits[name].append({"line": idx, "text": raw_line.strip()})
    return hits


def apply_rule(name: str, line: str) -> str:
    """Primenit' odno prawilo k stroke — tak zhe, kak konwerter."""
    if name == "duplicated_temperature_tokens_repaired":
        return re.subn(r"\b273\.00\s+273\b", "273.00", line)[0]
    if name == "duplicated_decimal_temperatures_repaired":
        return re.subn(r"\b(\d+\.\d+)\.\d+([ \t]+[NYny]\b)", r"\1\2", line)[0]
    if name == "duplicated_function_tails_repaired":
        return re.subn(r";\s*6000\.00\s+N\s*;\s*6000\.00\s+N\b", "; 6000.00 N", line)[0]
    if name == "mnb4_constituent_relics_repaired":
        return re.subn(r"\s*>\s*>>\s*1\s*!", " !", line)[0]
    return line


def pre_normalize(text: str) -> str:
    """Primenit' dwe prawki, kotorye chisel NE tronut, — k OBEIM storonam.

    Bez ätogo komandy ne sopostawlqütsq: 1) w mc_fe u
    PARAMETER L(LAVES_PHASE,MN,TI:NI;0) poterqn '!', i komanda shitaet
    sleduüschuü; 2) u PARAMETER G(G_PHASE;...) ';' wmesto ',' posle imeni
    fazy, i klüch komandy otlichaetsq. Vliqnie obeih prawil na chisla
    prowereno otdel'no: ono nulewoe.
    """
    out: list[str] = []
    for raw_line in text.splitlines():
        line = raw_line
        if re.search(r"(?i)^\s*PARAMETER\s+L\(LAVES_PHASE,MN,TI:NI;0\)"
                     r"\s+273\.00\s+\+70000;\s*6000\.00\s+N\s*$", line):
            line = line.rstrip() + " !"
        line = re.sub(r"(?i)PARAMETER\s+G\(G_PHASE\s*;",
                      "PARAMETER G(G_PHASE,", line)
        out.append(line)
    return "\n".join(out)


def multiset_diff(left: list[str], right: list[str]) -> tuple[list[str], list[str]]:
    removed = list((Counter(left) - Counter(right)).elements())
    added = list((Counter(right) - Counter(left)).elements())
    return removed, added


def compare_commands(orig_text: str, conv_text: str) -> dict:
    o_cmds = parse_commands(pre_normalize(orig_text))
    c_cmds = parse_commands(pre_normalize(conv_text))

    def bucket(cmds: list[dict]) -> dict[str, list[dict]]:
        b: dict[str, list[dict]] = {}
        for c in cmds:
            b.setdefault(command_key(c["text"]), []).append(c)
        return b

    ob, cb = bucket(o_cmds), bucket(c_cmds)
    diffs: list[dict] = []
    only_original: list[dict] = []
    only_converted: list[dict] = []

    for key in sorted(set(ob) | set(cb)):
        left = ob.get(key, [])
        right = cb.get(key, [])
        for i in range(min(len(left), len(right))):
            lt = left[i]["text"]
            rt = right[i]["text"]
            ln_o = numbers(strip_phase_description(lt))
            ln_c = numbers(strip_phase_description(rt))
            if ln_o != ln_c:
                removed, added = multiset_diff(ln_o, ln_c)
                diffs.append(
                    {
                        "key": key,
                        "original_line": left[i]["start_line"],
                        "original_line_end": left[i]["end_line"],
                        "converted_line": right[i]["start_line"],
                        "converted_line_end": right[i]["end_line"],
                        "original_text": lt,
                        "converted_text": rt,
                        "numbers_original": ln_o,
                        "numbers_converted": ln_c,
                        "numbers_removed": removed,
                        "numbers_added": added,
                        "rules_matched": [
                            name for name, rx, _d, _v in RULES if rx.search(lt)
                        ],
                    }
                )
        for extra in left[min(len(left), len(right)):]:
            only_original.append({"key": key, "line": extra["start_line"],
                                  "text": extra["text"][:160]})
        for extra in right[min(len(left), len(right)):]:
            only_converted.append({"key": key, "line": extra["start_line"],
                                   "text": extra["text"][:160]})

    return {
        "commands_original": len(o_cmds),
        "commands_converted": len(c_cmds),
        "numeric_diffs": diffs,
        "only_in_original": only_original,
        "only_in_converted": only_converted,
    }


def param_block(path: Path, param: str) -> str:
    text = read_text(path)
    key = f"PARAMETER {param}"
    for cmd in parse_commands(text):
        if cmd["text"].upper().startswith(key.upper()):
            return cmd["text"]
    return ""


def main() -> int:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    result: dict = {"schema": "wave25_b_inventar/2", "bases": {}, "rules": {}}
    txt: list[str] = []
    add = txt.append

    add("=" * 78)
    add("VOLNA 25-B, ShAG 1. INVENTAR': chto konwerter izmenil w bazah")
    add("=" * 78)
    add("Metod: postroenie spiska aktivnyh TDB-komand (do '!', '$'-stroki")
    add("propuskaütsq), sopostawlenie po klüchu komandy, srawnenie chisel.")
    add("Dlä PHASE otsekaetsq hwost opisanija fazy ot pervogo '>'.")
    add("")

    pdmn_blocks: dict[str, dict[str, str]] = {}

    for base in BASES:
        orig = ROOT / base["original"]
        clean = ROOT / base["clean"]
        merged = ROOT / base["merged"]
        rep = ROOT / base["report"]

        o_text, c_text, m_text = read_text(orig), read_text(clean), read_text(merged)

        entry: dict = {"title": base["title"], "files": {}, "rule_hits": {}}
        for label, p in (("original", orig), ("clean", clean), ("merged", merged)):
            entry["files"][label] = {
                "path": p.relative_to(ROOT).as_posix(),
                "size": p.stat().st_size,
                "sha256": sha256_of(p),
            }
        entry["rule_hits"]["original"] = rule_hits(o_text)
        entry["rule_hits"]["clean"] = rule_hits(c_text)
        entry["rule_hits"]["merged"] = rule_hits(m_text)

        if rep.is_file():
            report = json.loads(rep.read_text(encoding="utf-8"))
            changes = report.get("changes", {})
            entry["passport_changes"] = (
                {k: v for k, v in changes.items() if v}
                if isinstance(changes, dict) else {}
            )
            entry["passport_profile"] = report.get("compatibility_profile")
            entry["passport_source_sha256"] = report.get("source_sha256")

        entry["original_vs_clean"] = compare_commands(o_text, c_text)
        entry["clean_vs_merged"] = compare_commands(c_text, m_text)
        result["bases"][base["key"]] = entry

        # --- tekst ---
        add("-" * 78)
        add(f"BAZA: {base['title']}")
        add("-" * 78)
        for label in ("original", "clean", "merged"):
            f = entry["files"][label]
            add(f"  {label:8s} {f['path']}")
            add(f"           {f['size']:>8d} B  sha256 {f['sha256']}")
        add("")

        hits_o = entry["rule_hits"]["original"]
        add("  Prawila s chislami: skol'ko strok ishodnika oni zahwatywaüt")
        any_hit = False
        for name, _rx, desc, val in RULES:
            n = len(hits_o[name])
            if n:
                any_hit = True
                add(f"    {name}: {n}   ({desc}; znachenie: {val})")
                for h in hits_o[name]:
                    add(f"        stroka {h['line']}: {h['text']}")
        if not any_hit:
            add("    ni odnogo")
        add("")

        add("  Pasport konwersii (nesowpadaüschie s nulöm klüchi 'changes'):")
        for k, v in sorted(entry.get("passport_changes", {}).items()):
            add(f"    {k} = {v}")
        add("")

        dc = entry["original_vs_clean"]
        add(f"  Komand: ishodnik {dc['commands_original']}, "
            f"chistyj {dc['commands_converted']}")
        add("  IZMENENIYA CHISEL: ishodnik -> chistyj")
        if not dc["numeric_diffs"]:
            add("    NET NI ODNOGO.")
        for d in dc["numeric_diffs"]:
            add(f"    [{d['key']}]  stroki {d['original_line']}-{d['original_line_end']}"
                f" -> {d['converted_line']}-{d['converted_line_end']}")
            add(f"      bylo : {d['original_text']}")
            add(f"      stalo: {d['converted_text']}")
            add(f"      ubrano {d['numbers_removed']}, dobawleno {d['numbers_added']}")
            add(f"      prawila: {d['rules_matched'] or 'NE OPOZNANO'}")
        add(f"    Komand, est' tol'ko w ishodnike: {len(dc['only_in_original'])}")
        for x in dc["only_in_original"][:12]:
            add(f"      stroka {x['line']}: {x['text'][:110]}")
        if len(dc["only_in_original"]) > 12:
            add(f"      ... i esche {len(dc['only_in_original']) - 12}")
        add(f"    Komand, est' tol'ko w chistom: {len(dc['only_in_converted'])}")
        for x in dc["only_in_converted"][:8]:
            add(f"      stroka {x['line']}: {x['text'][:110]}")
        add("")

        dm = entry["clean_vs_merged"]
        add("  IZMENENIYA CHISEL: chistyj -> slityj")
        if not dm["numeric_diffs"]:
            add("    NET NI ODNOGO (slijanie chisel ne tronulo).")
        for d in dm["numeric_diffs"]:
            add(f"    [{d['key']}] ubrano {d['numbers_removed']}, "
                f"dobawleno {d['numbers_added']}")
        add(f"    Komand, est' tol'ko w slitom: {len(dm['only_in_converted'])}")
        add("")

        for label, path in (("original", orig), ("clean", clean), ("merged", merged)):
            for param in ("G(PDMN_B2,MN:PD;0)", "G(PDMN_B2,PD:MN;0)"):
                blk = param_block(path, param)
                if blk:
                    pdmn_blocks.setdefault(f"{base['key']}:{param}", {})[label] = blk

    result["pdm_b2_blocks"] = pdmn_blocks

    add("=" * 78)
    add("BLOK PDMN_B2: aktiwnaq komanda celikom, po wsem fajlam")
    add("=" * 78)
    for key, val in pdmn_blocks.items():
        add(f"  {key}")
        for label in ("original", "clean", "merged"):
            if label in val:
                add(f"    {label:8s}: {val[label]}")
    add("")

    add("=" * 78)
    add("PRAWILO '273.00 273': gde wstrechaetsq wo WSEH ishodnikah")
    add("=" * 78)
    for base in BASES:
        n = len(result["bases"][base["key"]]["rule_hits"]["original"]
                ["duplicated_temperature_tokens_repaired"])
        add(f"  {base['key']:6s}: {n}")
    add("")

    add("=" * 78)
    add("SWODKA: skol'ko strok s IZMENENIEM CHISEL po bazam")
    add("=" * 78)
    for base in BASES:
        b = result["bases"][base["key"]]
        add(f"  {base['key']:6s}: ishodnik->chistyj {len(b['original_vs_clean']['numeric_diffs'])}"
            f", chistyj->slityj {len(b['clean_vs_merged']['numeric_diffs'])}")

    (OUT_DIR / "inventar.txt").write_text("\n".join(txt) + "\n", encoding="utf-8", newline="\n")
    (OUT_DIR / "inventar.json").write_text(
        json.dumps(result, indent=2, ensure_ascii=False), encoding="utf-8"
    , newline="\n")
    print("\n".join(txt))
    print()
    print(f"zapisano: {OUT_DIR / 'inventar.txt'}")
    print(f"zapisano: {OUT_DIR / 'inventar.json'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

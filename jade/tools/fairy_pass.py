#!/usr/bin/env python3
"""Fairy pass (roadmap goal 6, decision Q1, 2026-12-07).

With Emerald (GEN_3) learnsets, the Fairy-type Pokémon in our pool have almost no Fairy attacks.
For every Fairy-type species in the pool, add each *damaging* Fairy move it learns by level-up
in any Gen 6-9 learnset to its entry in level_up_learnsets/gen_3.h, at the level of the most
recent generation that has it. Existing moves are left alone. Running it again changes nothing.

    py jade/tools/fairy_pass.py            # show the plan
    py jade/tools/fairy_pass.py --apply    # edit gen_3.h

Needs jade/data/gamedata.json (from `jade.py dump`) to know the pool and the move data.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LEARNSETS = ROOT / "src" / "data" / "pokemon" / "level_up_learnsets"
TARGET = LEARNSETS / "gen_3.h"
DATA = ROOT / "jade" / "data" / "gamedata.json"
SOURCE_GENS = (9, 8, 7, 6)  # first match wins for the level

ARRAY_RE = re.compile(r"(static const struct LevelUpMove (s\w+)LevelUpLearnset\[\] = \{\n)(.*?)(    LEVEL_UP_END\n\};)", re.S)
ENTRY_RE = re.compile(r"LEVEL_UP_MOVE\(\s*(\d+),\s*(MOVE_\w+)\)")


def learnset_key(name: str) -> str:
    return "s" + re.sub(r"[^A-Za-z0-9]", "", name.replace("♀", "F").replace("♂", "M"))


def parse_file(path: Path) -> dict[str, list[tuple[int, str]]]:
    out = {}
    for m in ARRAY_RE.finditer(path.read_text(encoding="utf-8")):
        out[m.group(2)] = [(int(lv), mv) for lv, mv in ENTRY_RE.findall(m.group(3))]
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")

    gd = json.loads(DATA.read_text(encoding="utf-8"))
    moves = {m["const"]: m for m in gd["moves"]}
    fairy_attacks = {c for c, m in moves.items()
                     if m["type"] == "TYPE_FAIRY" and m["power"] and not m["category"].endswith("STATUS")}
    fairies = [s for s in gd["species"] if "TYPE_FAIRY" in s["types"] and not s["flags"]]

    later = {g: parse_file(LEARNSETS / f"gen_{g}.h") for g in SOURCE_GENS}
    current = parse_file(TARGET)

    plan: dict[str, list[tuple[int, str]]] = {}
    for s in fairies:
        key = learnset_key(s["name"])
        if key not in current:
            print(f"!! no gen_3.h learnset named {key}LevelUpLearnset for {s['name']}")
            continue
        have = {mv for _, mv in current[key]}
        adds: dict[str, int] = {}
        for g in SOURCE_GENS:
            for lv, mv in later[g].get(key, []):
                if mv in fairy_attacks and mv not in have and mv not in adds:
                    adds[mv] = lv
        if adds:
            plan[key] = sorted(((lv, mv) for mv, lv in adds.items()))
        label = ", ".join(f"{moves[mv]['name']} @{lv if lv else 'evo'}" for lv, mv in plan.get(key, [])) or "(nothing to add)"
        print(f"{s['name']:<11} {label}")

    if not a.apply:
        print("\n(dry run: pass --apply to edit gen_3.h)")
        return

    text = TARGET.read_text(encoding="utf-8")

    def rewrite(m: re.Match) -> str:
        key = m.group(2)
        if key not in plan:
            return m.group(0)
        entries = [(int(lv), mv) for lv, mv in ENTRY_RE.findall(m.group(3))]
        for lv, mv in plan[key]:
            # insert after the last existing entry with level <= lv (keeps learn order stable)
            idx = max((i + 1 for i, (l, _) in enumerate(entries) if l <= lv), default=0)
            entries.insert(idx, (lv, mv))
        body = "".join(f"    LEVEL_UP_MOVE({lv:>2}, {mv}),\n" for lv, mv in entries)
        return m.group(1) + body + m.group(4)

    new = ARRAY_RE.sub(rewrite, text)
    TARGET.write_text(new, encoding="utf-8", newline="\n")
    print(f"\napplied {sum(len(v) for v in plan.values())} additions to {len(plan)} learnsets in {TARGET.relative_to(ROOT)}")


if __name__ == "__main__":
    main()

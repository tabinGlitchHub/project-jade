"""Goal 15: write the game's TM list from jade/input/tutor.json (the page `jade.py tutor` edits it).

`py jade/tools/jade.py tms apply` writes
  * include/constants/tms_hms.h      FOREACH_TM, the 150 TMs in slot order (slot n is TMnnn); FOREACH_HM is empty,
  * src/data/jade_tm_items.h         one item per TM: name "TMnnn", price and the 3-line description from jade/tools/tm_data.json.
`py jade/tools/jade.py tms check` says what would change. The build then makes teachable_learnsets.h from the TM list
and all_learnables.json, so a Pokémon can learn exactly the moves the TMs teach.
Empty slots are allowed only after the last TM (TM numbers are positions in FOREACH_TM, so a hole would shift the rest).
"""

from __future__ import annotations

import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TUTOR = ROOT / "jade" / "input" / "tutor.json"
DATA = Path(__file__).resolve().parent / "tm_data.json"
TMS_HMS = ROOT / "include" / "constants" / "tms_hms.h"
ITEMS_OUT = ROOT / "src" / "data" / "jade_tm_items.h"
NUM_TMS = 150

TMS_HMS_HEAD = """#ifndef GUARD_CONSTANTS_TMS_HMS_H
#define GUARD_CONSTANTS_TMS_HMS_H

// Project Jade (goal 15): written by `py jade/tools/jade.py tms apply` from jade/input/tutor.json. Do not edit by hand.
// The HMs are gone: a party Pokémon that can learn their moves uses them by itself (src/jade_hm.c), and the damaging
// ones are TMs now.

#define FOREACH_TM(F) \\
"""


def load_list(path: Path | None = None) -> list[str]:
    d = json.loads((path or TUTOR).read_text(encoding="utf-8"))
    tms = d["tms"]
    last = max((i for i, m in enumerate(tms) if m), default=-1)
    holes = [i + 1 for i, m in enumerate(tms[:last + 1]) if not m]
    if holes:
        raise SystemExit(f"tms: slot(s) {holes} are empty but later slots are filled; TM numbers would shift. "
                         "Fill them or move the later TMs up on the tutor page.")
    out = tms[:last + 1]
    if len(set(out)) != len(out):
        raise SystemExit("tms: a move is in two slots")
    if len(out) > NUM_TMS:
        raise SystemExit(f"tms: more than {NUM_TMS} TMs")
    return out


def render(moves: list[str]) -> tuple[str, str]:
    data = json.loads(DATA.read_text(encoding="utf-8"))
    missing = [m for m in moves if m not in data]
    if missing:
        raise SystemExit(f"tms: no description in jade/tools/tm_data.json for {missing}")
    head = TMS_HMS_HEAD
    body = " \\\n".join(f"    F({m.removeprefix('MOVE_')})" for m in moves)
    tail = """

#define FOREACH_HM(F)

#define FOREACH_TMHM(F) \\
    FOREACH_TM(F) \\
    FOREACH_HM(F)

#endif
"""
    consts = head + body + tail
    items = ["// Project Jade (goal 15): written by `py jade/tools/jade.py tms apply` from jade/input/tutor.json. Do not edit by hand.",
             "// One item per TM, in slot order. They don't have a set flingPower, as that's handled by GetFlingPowerFromItemId.", ""]
    for n, m in enumerate(moves, 1):
        e = data[m]
        lines = e["lines"]
        desc = "\n".join(f'            "{l}\\n"' for l in lines[:-1]) + (f'\n            "{lines[-1]}"' if lines else '            ""')
        items.append(f"""    [ITEM_TM_{m.removeprefix('MOVE_')}] =
    {{
        .name = ITEM_NAME("TM{n:03}"),
        .price = {e['price']},
        .description = COMPOUND_STRING(
{desc}),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    }},
""")
    return consts, "\n".join(items)


def run(apply: bool) -> list[str]:
    moves = load_list()
    consts, items = render(moves)
    changed = []
    for path, text in ((TMS_HMS, consts), (ITEMS_OUT, items)):
        old = path.read_text(encoding="utf-8") if path.exists() else ""
        if old != text:
            changed.append(str(path.relative_to(ROOT)))
            if apply:
                path.write_text(text, encoding="utf-8", newline="\n")
    return changed


if __name__ == "__main__":
    import sys
    done = run("--check" not in sys.argv)
    print("changed:" if "--check" not in sys.argv else "would change:", ", ".join(done) or "nothing")

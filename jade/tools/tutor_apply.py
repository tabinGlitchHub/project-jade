"""Goal 15: write the move tutors into the game from jade/input/tutor.json (the page `jade.py tutor` edits it).

`py jade/tools/jade.py tutors apply` writes
  * data/scripts/jade_tutors.inc   one script set per tutor: a talk script, a scrolling menu of their moves with prices,
                                   one script per move (money check, `move_tutor`, payment),
  * data/maps/<house>/map.json     one object event per tutor (OBJ_EVENT_GFX_*, a free reachable tile), added once,
and removes a tutor's object when its house is cleared on the page.
`tutors check` says what would change. Tutor moves are also what tools/learnset_helpers/make_tutors.py reads
(`move_tutor MOVE_X`), so the build lets exactly those species learn them.
The new object is marked by its script label (JadeTutor<n>_EventScript_Talk); a house keeps its own NPCs.
"""

from __future__ import annotations

import json
from collections import deque
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TUTOR = ROOT / "jade" / "input" / "tutor.json"
GAMEDATA = ROOT / "jade" / "data" / "gamedata.json"
OUT = ROOT / "data" / "scripts" / "jade_tutors.inc"

# who the tutor is, by number: graphics, the way they greet, the way they part
PERSONAS = [
    {"gfx": "OBJ_EVENT_GFX_HIKER", "say": "Hey, kid! I've picked up a few moves out on the trail.\\p"
     "I'll show them to your POKéMON for a small fee.\\n"
     "Interested?", "bye": "Take care out there."},
    {"gfx": "OBJ_EVENT_GFX_BLACK_BELT", "say": "Hmph. I teach strikes, the kind that\\n"
     "get remembered.\\p"
     "A fee, of course. Discipline costs.\\n"
     "Shall we?", "bye": "Train hard."},
    {"gfx": "OBJ_EVENT_GFX_EXPERT_M", "say": "Ah, a TRAINER. I know a few forceful\\n"
     "techniques that are rarely taught.\\p"
     "For a fee, I can pass them on.\\n"
     "Are you interested?", "bye": "Use them wisely."},
]


def load():
    d = json.loads(TUTOR.read_text(encoding="utf-8"))
    gd = json.loads(GAMEDATA.read_text(encoding="utf-8"))
    names = {m["const"]: m["name"] for m in gd["moves"]}
    return d["tutors"], names


def move_text(name: str) -> str:
    return name.upper().replace("'", "'")


def render(tutors, names) -> str:
    out = ["@ Project Jade (goal 15): the move tutors. Written by `py jade/tools/jade.py tutors apply` from jade/input/tutor.json.",
           "@ Do not edit by hand. Each tutor has a talk script, a scrolling menu of their moves with prices, and a script per",
           "@ move: a money check, the `move_tutor` macro (it picks the Pokémon and teaches the move) and the payment.",
           "@ make_tutors.py scans the move_tutor lines below, so the build lets exactly the species that can learn a move be taught it.",
           "",
           "JadeTutor_Text_WhichMon:",
           '\t.string "Which POKéMON should learn it?$"',
           "",
           "JadeTutor_Text_Taught:",
           "\t.string \"There. It's all yours.$\"",
           "",
           "JadeTutor_Text_NotEnoughMoney:",
           "\t.string \"You don't have enough money for that.$\"",
           "",
           "JadeTutor_Text_Cancel:",
           '\t.string "CANCEL$"',
           ""]
    for i, t in enumerate(tutors, 1):
        moves = t.get("moves", [])
        if not moves or not t.get("where"):
            continue
        p = PERSONAS[(i - 1) % len(PERSONAS)]
        pre = f"JadeTutor{i}"
        out += [f"@ ---- {t.get('name') or 'Tutor ' + str(i)} ({t['where']}), {len(moves)} moves", "",
                f"{pre}_Text_Intro:", f'\t.string "{p["say"]}$"', "",
                f"{pre}_Text_Bye:", f'\t.string "{p["bye"]}$"', ""]
        for n, e in enumerate(moves):
            nm = move_text(names[e["move"]])
            out += [f"{pre}_Text_Entry{n}:", f'\t.string "{nm}  ¥{e["price"]:,}$"', "",
                    f"{pre}_Text_Offer{n}:", f'\t.string "I can teach {nm} for ¥{e["price"]:,}.\\n'
                    f'Shall I?$"', ""]
        out += [f"{pre}_EventScript_Talk::", "\tlock", "\tfaceplayer",
                f"\tmsgbox {pre}_Text_Intro, MSGBOX_YESNO",
                f"\tgoto_if_eq VAR_RESULT, NO, {pre}_EventScript_Done",
                f"\tshowmoneybox 0, 0", f"\tgoto {pre}_EventScript_Menu", "", f"{pre}_EventScript_Menu::"]
        for n in range(len(moves)):
            out.append(f"\tdynmultipush {pre}_Text_Entry{n}, {n}")
        out += [f"\tdynmultipush JadeTutor_Text_Cancel, {len(moves)}",
                "\tdynmultistack 12, 0, FALSE, 7, 0, 0, DYN_MULTICHOICE_CB_NONE", "\tswitch VAR_RESULT"]
        for n in range(len(moves)):
            out.append(f"\tcase {n}, {pre}_EventScript_Move{n}")
        out += [f"\tgoto {pre}_EventScript_Done", "", f"{pre}_EventScript_Done::", "\thidemoneybox",
                f"\tmsgbox {pre}_Text_Bye, MSGBOX_DEFAULT", "\trelease", "\tend", "",
                f"{pre}_EventScript_NoMoney::", "\tmsgbox JadeTutor_Text_NotEnoughMoney, MSGBOX_DEFAULT",
                f"\tgoto {pre}_EventScript_Menu", ""]
        for n, e in enumerate(moves):
            out += [f"{pre}_EventScript_Move{n}::", f"\tcheckmoney {e['price']}",
                    f"\tgoto_if_eq VAR_RESULT, FALSE, {pre}_EventScript_NoMoney",
                    f"\tmove_tutor {e['move']}, {pre}_Text_Offer{n}, JadeTutor_Text_WhichMon, {pre}_EventScript_Menu, {pre}_EventScript_Taught{n}",
                    "", f"{pre}_EventScript_Taught{n}::", f"\tremovemoney {e['price']}", "\tupdatemoneybox",
                    "\tmsgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT", f"\tgoto {pre}_EventScript_Menu", ""]
    return "\n".join(out) + "\n"


def free_tile(map_dir: Path, mapjson: dict):
    """A reachable, walkable tile inside the room: not on an object, a warp or a sign, not next to the door, and with a
    walkable neighbour the player can stand on. Returns (x, y, elevation) or None."""
    layouts = json.loads((ROOT / "data" / "layouts" / "layouts.json").read_text(encoding="utf-8"))["layouts"]
    lay = next(x for x in layouts if x["id"] == mapjson["layout"])
    w, h = lay["width"], lay["height"]
    raw = (ROOT / lay["blockdata_filepath"]).read_bytes()
    cells = [int.from_bytes(raw[i:i + 2], "little") for i in range(0, w * h * 2, 2)]
    blocked = {(o["x"], o["y"]) for o in mapjson["object_events"] if "JadeTutor" not in o.get("script", "")}
    blocked |= {(x["x"], x["y"]) for x in mapjson.get("warp_events", [])}
    blocked |= {(x["x"], x["y"]) for x in mapjson.get("bg_events", []) if "x" in x}
    walk = lambda x, y: 0 <= x < w and 0 <= y < h and ((cells[y * w + x] >> 10) & 3) == 0 and (x, y) not in blocked
    start = next(iter((x["x"], x["y"]) for x in mapjson.get("warp_events", [])), None)
    if start is None:
        return None
    seen, queue = {start}, deque([start])
    while queue:
        x, y = queue.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if n not in seen and walk(*n):
                seen.add(n)
                queue.append(n)
    warp_rows = {x["y"] for x in mapjson.get("warp_events", [])}
    best = None
    for (x, y) in sorted(seen):
        if y in warp_rows or y >= h - 2 or x in (0, w - 1) or y == 0:
            continue
        if not any((x + dx, y + dy) in seen for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
            continue
        # keep the walkway open: the tile must leave 2 of its 4 neighbours walkable
        if sum((x + dx, y + dy) in seen for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))) < 2:
            continue
        score = abs(x - w // 2) + abs(y - h // 3)
        if best is None or score < best[0]:
            best = (score, x, y, (cells[y * w + x] >> 12) & 15)
    return None if best is None else best[1:]


def apply_maps(tutors, write: bool) -> list[str]:
    log = []
    wanted = {}
    for i, t in enumerate(tutors, 1):
        if t.get("moves") and t.get("where"):
            wanted[t["where"]] = i
    for mp in sorted((ROOT / "data" / "maps").glob("*/map.json")):
        name = mp.parent.name
        text = mp.read_text(encoding="utf-8")
        if name not in wanted and "JadeTutor" not in text:
            continue
        d = json.loads(text)
        objs = d.get("object_events", [])
        mine = [o for o in objs if o.get("script", "").startswith("JadeTutor")]
        want = wanted.get(name)
        if not mine and want is None:
            continue
        if want is not None and len(mine) == 1 and mine[0]["script"] == f"JadeTutor{want}_EventScript_Talk":
            continue
        if want is None:
            d["object_events"] = [o for o in objs if o not in mine]
            log.append(f"{name}: tutor removed")
        else:
            d["object_events"] = [o for o in objs if o not in mine]
            spot = free_tile(mp.parent, d)
            if spot is None:
                log.append(f"{name}: NO FREE TILE for tutor {want}")
                continue
            x, y, elev = spot
            d["object_events"].append({
                "graphics_id": PERSONAS[(want - 1) % len(PERSONAS)]["gfx"], "x": x, "y": y, "elevation": elev,
                "movement_type": "MOVEMENT_TYPE_FACE_DOWN", "movement_range_x": 0, "movement_range_y": 0,
                "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
                "script": f"JadeTutor{want}_EventScript_Talk", "flag": "0"})
            log.append(f"{name}: tutor {want} at {x},{y}")
        if write:
            mp.write_text(json.dumps(d, indent=2, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
    return log


def run(apply: bool) -> list[str]:
    tutors, names = load()
    text = render(tutors, names)
    changed = []
    old = OUT.read_text(encoding="utf-8") if OUT.exists() else ""
    if old != text:
        changed.append(str(OUT.relative_to(ROOT)))
        if apply:
            OUT.write_text(text, encoding="utf-8", newline="\n")
    return changed + apply_maps(tutors, apply)


if __name__ == "__main__":
    import sys
    for line in run("--check" not in sys.argv) or ["nothing to change"]:
        print(line)

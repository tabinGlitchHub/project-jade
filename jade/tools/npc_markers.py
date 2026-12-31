#!/usr/bin/env python3
"""Project Jade (user 2026-12-31): the speech bubbles over people who give quests or gifts.

Scans every map's people (data/maps/*/map.json) and the scripts they run, and writes src/data/jade_npc_markers.h:

- a person whose script reaches `quest_start QUEST_X` gets the yellow quest bubble while that quest is not taken;
- a person whose script gives an item, Pokémon, egg or decoration (giveitem, givemon, giveegg, givedecoration,
  giveitem_msg, Jade's jade_gift) and sets a flag just before or after it that the script also checks
  (`goto_if_set FLAG_X`) gets the Poké Ball bubble while any such flag is clear.

Quests the engine gives itself (an NPC giver in jade/input/quests.json) are not listed: src/jade_npc_markers.c asks
the quest engine about those at run time. People who battle (trainerbattle), objects that are not people (stones,
balls) and the Mystery Gift man are left out. The bubble only shows on a person who is on the map, so people hidden
by a flag never show one.

    python jade/tools/npc_markers.py          # writes the header and prints what it found
    python jade/tools/npc_markers.py --check  # exits 1 when the header is out of date
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "src" / "data" / "jade_npc_markers.h"

LABEL_RE = re.compile(r"^([A-Za-z_][A-Za-z0-9_]*)::?\s*(?:@.*)?$")
JUMP_RE = re.compile(r"^\s*(?:goto|call)(?:_if_\w+)?\s+(?:[^@]*,\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*(?:@.*)?$")
CASE_RE = re.compile(r"^\s*case\s+[^,]+,\s*([A-Za-z_]\w*)")
GIVE_RE = re.compile(r"^\s*give(?:item|item_msg|mon|egg|decoration)\b")
QUEST_RE = re.compile(r"^\s*quest_start\s+(QUEST_\w+)")
CHECK_RE = re.compile(r"^\s*goto_if_set\s+(FLAG_\w+)\s*,")
SET_RE = re.compile(r"^\s*setflag\s+(FLAG_\w+)")
JADE_GIFT_RE = re.compile(r"^\s*jade_gift\s+(\w+)\s*,\s*(FLAG_\w+)")
SKIP_FLAGS = ("FLAG_TEMP_", "FLAG_HIDE_", "FLAG_SAFE_FOLLOWER", "FLAG_DONT_TRANSITION", "FLAG_SYS_")
SKIP_FLAG_WORDS = ("TICKET", "OLD_SEA_MAP")  # event items: given only with a Mystery Gift, so the bubble would never go
FOLLOW_DEPTH = 6
GIFT_FLAG_WINDOW = 6  # lines; 16 picked up event tickets and story flags
SKIP_GFX = ("BALL", "ROCK", "BOULDER", "STONE", "ITEM", "BERRY", "CUTTABLE", "BREAKABLE", "FOSSIL")
SKIP_SCRIPTS = ("CableClub_EventScript_MysteryGiftMan",)


def load_scripts():
    """label -> (file, lines of its body up to the next label); also the order of the labels in each file"""
    labels, order = {}, {}
    files = sorted((ROOT / "data" / "maps").glob("*/scripts.inc")) + sorted((ROOT / "data" / "scripts").glob("*.inc"))
    for f in files:
        if f.name == "debug.inc":
            continue
        names = order.setdefault(f, [])
        cur, body = None, []
        for line in f.read_text(encoding="utf-8", errors="replace").splitlines() + ["__end__::"]:
            g = JADE_GIFT_RE.match(line)
            if g:  # jade_gift label, flag, item, text (data/scripts/jade_gifts.inc): a label of its own
                if g.group(1) not in labels:
                    labels[g.group(1)] = (f, [f"\tgoto_if_set {g.group(2)}, x", "\tgiveitem x",
                                              f"\tsetflag {g.group(2)}", "\treturn"])
                continue
            m = LABEL_RE.match(line)
            if m:
                if cur and cur not in labels:
                    labels[cur] = (f, body)
                    names.append(cur)
                cur, body = m.group(1), []
            elif cur:
                body.append(line)
    return labels, order


def reach(labels, order, start):
    """The lines a script can run: its own, and those of the labels it jumps to in its own file or in Jade's script
    files, a few jumps deep. Shared scripts elsewhere (Common_*, std) are not followed: a gift there would mark
    everyone who uses them."""
    if start not in labels:
        return []
    home = labels[start][0]
    seen, out, todo = set(), [], [(start, 0)]
    while todo:
        name, depth = todo.pop(0)
        if name in seen or name not in labels:
            continue
        f, body = labels[name]
        if f != home and depth > 0 and not f.name.startswith("jade_"):
            continue
        seen.add(name)
        out.extend(body)
        if depth >= FOLLOW_DEPTH:
            continue
        for line in body:
            m = JUMP_RE.match(line) or CASE_RE.match(line)
            if m:
                todo.append((m.group(1), depth + 1))
        # a body that doesn't end falls through into the next label
        ends = bool(body) and any(re.match(r"^\s*(end|return|goto\s)", l) for l in body[-2:])
        if not ends and name in order.get(f, []):
            names = order[f]
            i = names.index(name)
            if i + 1 < len(names):
                todo.append((names[i + 1], depth + 1))
    return out


def usable(flag):
    return not flag.startswith(SKIP_FLAGS) and not any(w in flag for w in SKIP_FLAG_WORDS)


def classify(lines):
    """[(kind, quest or flag)]: the quests it starts, else every gift it guards with a flag."""
    if any(re.match(r"^\s*trainerbattle", l) for l in lines):
        return []
    quests = list(dict.fromkeys(m.group(1) for l in lines if (m := QUEST_RE.match(l))))
    if quests:
        return [("JADE_MARKER_QUEST", q) for q in quests]
    # for each gift, the flag set just after it (or just before), which the script also checks
    checked = {m.group(1) for l in lines if (m := CHECK_RE.match(l))}
    setflags = [m.group(1) for l in lines if (m := SET_RE.match(l))]
    # a gift whose flag is set in another label (Rydel's bike, Castform): a RECEIVED/GOT flag it checks and sets
    fallback = next((f for f in setflags if f in checked and usable(f) and ("RECEIVED" in f or "_GOT_" in f)), None)
    flags = []
    for i, l in enumerate(lines):
        if not GIVE_RE.match(l):
            continue
        found = fallback
        for near in lines[i + 1:i + 1 + GIFT_FLAG_WINDOW] + lines[max(0, i - GIFT_FLAG_WINDOW):i][::-1]:
            m = SET_RE.match(near)
            if m and m.group(1) in checked and usable(m.group(1)):
                found = m.group(1)
                break
        if found and found not in flags:
            flags.append(found)
    return [("JADE_MARKER_GIFT", f) for f in flags]


def build():
    labels, order = load_scripts()
    rows = []
    for mj in sorted((ROOT / "data" / "maps").glob("*/map.json")):
        m = json.loads(mj.read_text(encoding="utf-8"))
        for i, obj in enumerate(m.get("object_events", [])):
            if obj.get("type", "object") != "object":
                continue
            if obj.get("trainer_type", "TRAINER_TYPE_NONE") not in ("TRAINER_TYPE_NONE", "0"):
                continue
            script = obj.get("script", "0")
            if script in ("0", "NULL", "") or script.startswith("Common_EventScript_FindItem") or script in SKIP_SCRIPTS:
                continue
            if any(k in obj.get("graphics_id", "") for k in SKIP_GFX):
                continue
            for kind, what in classify(reach(labels, order, script)):
                rows.append((m["id"], i + 1, kind, what, script))
    return rows


def render(rows):
    out = ["// Generated by jade/tools/npc_markers.py from data/maps/*/map.json and their scripts. Do not edit.",
           "// map, local id, bubble, and the quest (not taken) or flag (clear) that shows it; a person with several rows",
           "// shows the bubble while any of them holds, the quest bubble first.",
           "static const struct JadeNpcMarker sJadeNpcMarkers[] =", "{"]
    for map_id, lid, kind, what, script in rows:
        out.append(f"    {{{map_id}, {lid}, {kind}, {what}}}, // {script}")
    out += ["};", ""]
    return "\n".join(out)


def main():
    rows = build()
    text = render(rows)
    if "--check" in sys.argv:
        ok = OUT.exists() and OUT.read_text(encoding="utf-8") == text
        print("up to date" if ok else f"{OUT} is out of date: run jade/tools/npc_markers.py")
        sys.exit(0 if ok else 1)
    OUT.write_text(text, encoding="utf-8", newline="\n")
    q = sum(1 for r in rows if r[2] == "JADE_MARKER_QUEST")
    print(f"{OUT.relative_to(ROOT)}: {q} quest rows, {len(rows) - q} gift rows")
    for r in rows:
        print(f"  {r[2][12:]:5} {r[0]:45} {r[1]:3} {r[3]:40} {r[4]}")


if __name__ == "__main__":
    main()

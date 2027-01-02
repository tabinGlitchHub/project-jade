#!/usr/bin/env python3
"""Project Jade (user 2026-12-31): the speech bubbles over people who give quests or gifts.

Scans every map's people (data/maps/*/map.json) and the scripts they run, and writes src/data/jade_npc_markers.h:

- a person whose script reaches `quest_start QUEST_X` gets the yellow quest bubble while that quest is not taken;
- a person whose script gives an item, Pokémon, egg or decoration (giveitem, givemon, giveegg, givedecoration,
  giveitem_msg, Jade's jade_gift) and sets a flag just before or after it that the script also checks
  (`goto_if_set FLAG_X`) gets the Poké Ball bubble while any such flag is clear.

Each row also carries what must hold to reach that quest_start or gift (user 2027-01-01: Mr. Stone showed the
Exp. Share's bubble from the first meeting, though he gives it only after Steven's letter): the script is walked
path by path, and the flags a path needs set or clear before it reaches the gift (goto_if_set / goto_if_unset,
minus those the path sets itself, the gift's own flag and FLAG_TEMP_*) go into the row, up to two of each. Of
several paths the one that needs fewest flags is kept. Conditions on vars are not read (the bubble may show).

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
        code = [l for l in body if l.split("@")[0].strip()]  # blank and comment lines after the last command don't count
        ends = bool(code) and any(re.match(r"^\s*(end|return|goto\s)", l) for l in code[-2:])
        if not ends and name in order.get(f, []):
            names = order[f]
            i = names.index(name)
            if i + 1 < len(names):
                todo.append((names[i + 1], depth + 1))
    return out


COND_RE = re.compile(r"^\s*(goto|call)_if_(set|unset)\s+(FLAG_\w+)\s*,\s*(\w+)")
OTHER_BRANCH_RE = re.compile(r"^\s*(?:goto|call)_if_\w+\s+.*,\s*([A-Za-z_]\w*)\s*$")
GOTO_RE = re.compile(r"^\s*goto\s+([A-Za-z_]\w*)\s*$")
CALL_RE = re.compile(r"^\s*call\s+([A-Za-z_]\w*)\s*$")
FLAGSET_RE = re.compile(r"^\s*(setflag|clearflag)\s+(FLAG_\w+)")
STOP_RE = re.compile(r"^\s*(end|return)\b")
NEED_SKIP = ("FLAG_TEMP_", "FLAG_SAFE_FOLLOWER", "FLAG_DONT_TRANSITION")
MAX_STATES = 20000


def walk(labels, order, start):
    """{(label, line index): needs} for each give/quest_start line the script can reach, where needs is the
    shortest tuple of (flag, must_be_set) the player's flags must match at the talk for a path to get there."""
    if start not in labels:
        return {}
    home = labels[start][0]
    best, seen = {}, set()
    todo = [(start, 0, (), (), 0)]  # label, line, needs at entry, flags the path itself changed, jumps
    while todo and len(seen) < MAX_STATES:
        label, idx, needs, changed, depth = todo.pop()
        key = (label, idx, needs, changed)
        if key in seen or label not in labels:
            continue
        seen.add(key)
        f, body = labels[label]
        if f != home and depth > 0 and not f.name.startswith("jade_"):
            continue

        def jump(target, n=needs, c=changed):
            if depth < FOLLOW_DEPTH:
                todo.append((target, 0, n, c, depth + 1))

        if idx >= len(body):  # falls through into the next label
            names = order.get(f, [])
            if label in names and names.index(label) + 1 < len(names):
                jump(names[names.index(label) + 1])
            continue
        line = body[idx].split("@")[0].rstrip()
        nxt = (label, idx + 1, needs, changed, depth)
        if GIVE_RE.match(line) or QUEST_RE.match(line):
            if (label, idx) not in best or len(needs) < len(best[(label, idx)]):
                best[(label, idx)] = needs
        if m := COND_RE.match(line):
            kind, sense, flag, target = m.groups()
            want = sense == "set"
            known = dict(changed).get(flag, dict(needs).get(flag))
            if kind == "call":
                if known is None or known == want:
                    extra = () if known is not None or flag.startswith(NEED_SKIP) else ((flag, want),)
                    jump(target, needs + extra)
                todo.append(nxt)
                continue
            if known is None and not flag.startswith(NEED_SKIP):
                jump(target, needs + ((flag, want),))
                todo.append((label, idx + 1, needs + ((flag, not want),), changed, depth))
            elif known is None:
                jump(target)
                todo.append(nxt)
            elif known == want:
                jump(target)
            else:
                todo.append(nxt)
            continue
        if m := FLAGSET_RE.match(line):
            changed = tuple(x for x in changed if x[0] != m.group(2)) + ((m.group(2), m.group(1) == "setflag"),)
            todo.append((label, idx + 1, needs, changed, depth))
            continue
        if m := GOTO_RE.match(line):
            jump(m.group(1))
            continue
        if m := (CALL_RE.match(line) or OTHER_BRANCH_RE.match(line) or CASE_RE.match(line)):
            jump(m.group(1))
            todo.append(nxt)
            continue
        if STOP_RE.match(line):
            continue
        todo.append(nxt)
    return best


def needs_of(needs, own_flag=None):
    """(two flags that must be set, two that must be clear), the ones nearest the gift; 0 = none"""
    need_set = [f for f, v in needs if v and f != own_flag]
    need_clear = [f for f, v in needs if not v and f != own_flag]
    pad = lambda l: (l[-2:] + ["0", "0"])[:2]
    return pad(need_set), pad(need_clear)


def usable(flag):
    return not flag.startswith(SKIP_FLAGS) and not any(w in flag for w in SKIP_FLAG_WORDS)


def classify(lines, labels=None, paths=None):
    """[(kind, quest or flag, (need set, need clear))]: the quests it starts, and every gift it guards with a flag."""
    if any(re.match(r"^\s*trainerbattle", l) for l in lines):
        return []
    paths = paths or {}
    quests = list(dict.fromkeys(m.group(1) for l in lines if (m := QUEST_RE.match(l))))
    quest_rows = []
    for q in quests:
        found = [n for (lab, i), n in paths.items() if (m := QUEST_RE.match(labels[lab][1][i])) and m.group(1) == q]
        quest_rows.append(("JADE_MARKER_QUEST", q, needs_of(min(found, key=len)) if found else needs_of(())))
    # A person can give a quest and gifts (Rydel: the bike, then his rush): the game shows the quest while it's
    # offered, else a gift still left (JadeNpcMarkers_GetKind), so both kinds of rows are kept (G19-w).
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
    # what each gift's flag needs: of the give lines the walk reached whose own label sets that flag nearby
    out = []
    for flag in flags:
        cands = []
        for (lab, i), n in paths.items():
            body = labels[lab][1]
            if not GIVE_RE.match(body[i]):
                continue
            near = body[i + 1:i + 1 + GIFT_FLAG_WINDOW] + body[max(0, i - GIFT_FLAG_WINDOW):i]
            if any((m := SET_RE.match(x)) and m.group(1) == flag for x in near):
                cands.append(n)
        if not cands and flag == fallback:  # its flag set elsewhere (Rydel, Castform): any give it reaches
            cands = [n for (lab, i), n in paths.items() if GIVE_RE.match(labels[lab][1][i])]
        out.append(("JADE_MARKER_GIFT", flag, needs_of(min(cands, key=len), flag) if cands else needs_of(())))
    return quest_rows + out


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
            for kind, what, needs in classify(reach(labels, order, script), labels, walk(labels, order, script)):
                rows.append((m["id"], i + 1, kind, what, needs, script))
    return rows


def render(rows):
    out = ["// Generated by jade/tools/npc_markers.py from data/maps/*/map.json and their scripts. Do not edit.",
           "// map, local id, bubble, and the quest (not taken) or flag (clear) that shows it; a person with several rows",
           "// shows the bubble while any of them holds, the quest bubble first; then the flags its path needs set and",
           "// clear to reach it (0 = none).",
           "static const struct JadeNpcMarker sJadeNpcMarkers[] =", "{"]
    for map_id, lid, kind, what, (need_set, need_clear), script in rows:
        out.append(f"    {{{map_id}, {lid}, {kind}, {what}, {{{need_set[0]}, {need_set[1]}}}, {{{need_clear[0]}, "
                   f"{need_clear[1]}}}}}, // {script}")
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
        need = " ".join(["+" + f for f in r[4][0] if f != "0"] + ["-" + f for f in r[4][1] if f != "0"])
        print(f"  {r[2][12:]:5} {r[0]:45} {r[1]:3} {r[3]:40} {need}")


if __name__ == "__main__":
    main()

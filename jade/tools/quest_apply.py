"""G19-a: the quest engine's data. Turns jade/input/quests.json (written on the page `jade.py quests`) into C.

`py jade/tools/jade.py quests check` lists what the game can't check by itself; `quests apply` also writes

  include/constants/jade_quests.h   QUEST_* ids (their order in quests.json), counts
  src/data/jade_quests.h            sJadeQuests: titles, texts, stages, conditions, rewards (read by src/jade_quests.c)

A quest's number is its position in quests.json, and its progress is saved under that number (SaveBlock1
jadeQuests.state[]). So quests are only ever appended: a removed quest leaves its id as a dead slot
(RETIRED below), and the page's order must not be shuffled once a save exists. `check` warns when the order
changed since the last apply (jade/data/quest_ids.json keeps the order).

Conditions the page offers that the engine can't test become "never" (the stage then waits for a script's
`quest_advance`), and `check` lists them. "Other" conditions (custom) are matched by their text in CUSTOM below.
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
QUESTS = ROOT / "jade" / "input" / "quests.json"
IDS = ROOT / "jade" / "data" / "quest_ids.json"
OUT_CONST = ROOT / "include" / "constants" / "jade_quests.h"
OUT_DATA = ROOT / "src" / "data" / "jade_quests.h"
CAPACITY = 192        # JADE_QUEST_CAPACITY: the save's room (include/jade_quests.h)
MAPS = ROOT / "data" / "maps"
# Region map sections with no square of their own on the region map: a stage there gets no marker.
NO_SQUARE = {"MAPSEC_NONE", "MAPSEC_DYNAMIC", "MAPSEC_SECRET_BASE"}
MAX_STAGES = 31       # 5 bits of the state byte; stage == count means every stage is done

CATEGORY = {"main": "JADE_QUEST_MAIN", "side": "JADE_QUEST_SIDE", "request": "JADE_QUEST_REQUEST"}
GIVER = {"none": "JADE_GIVER_NONE", "existing": "JADE_GIVER_NPC", "new": "JADE_GIVER_NPC", "item": "JADE_GIVER_NONE",
         "object": "JADE_GIVER_NONE"}
REPEAT = {"none": "JADE_REPEAT_NONE", "after_done": "JADE_REPEAT_AFTER_DONE", "daily": "JADE_REPEAT_DAILY",
          "weekly": "JADE_REPEAT_WEEKLY"}
ON_FAIL = {"restart_stage": "JADE_ONFAIL_RESTART_STAGE", "restart_quest": "JADE_ONFAIL_RESTART_QUEST",
           "end": "JADE_ONFAIL_END", "end_failed": "JADE_ONFAIL_END"}
OPS = {"=": 0, "≥": 1, ">=": 1, "≤": 2, "<=": 2, "≠": 3, "!=": 3}
STATES = {"not started": 0, "active": 1, "done": 2, "failed": 3, "paused": 4}
WHERE = {"in party": 0, "party or PC": 1, "as the lead": 2}
TIMES = {"morning": "TIME_MORNING", "day": "TIME_DAY", "evening": "TIME_EVENING", "night": "TIME_NIGHT"}
TIERS = {"Easy": "DIFFICULTY_EASY", "Normal": "DIFFICULTY_NORMAL", "Hard": "DIFFICULTY_HARD", "Radical": "DIFFICULTY_RADICAL"}
CHAMPION = {"ever": 0, "now": 1, "never": 2}

# "Other" conditions, matched by the start of their text. Each gives a condition the engine can test.
CUSTOM = [
    ("he makes a Shell Bell", ("JQC_HAS_ITEM", 0, "ITEM_SHELL_BELL", 1)),
    ("Hoenn Pokédex complete", ("JQC_CHECK", 0, "JQCHECK_HOENN_DEX", 0)),
    ("the Diploma is shown", ("JQC_NEVER", 0, 0, 0)),             # src/diploma.c advances it
    ("Kyogre caught", ("JQC_DEX_CAUGHT", 0, "SPECIES_KYOGRE", 0)),
    ("Groudon caught", ("JQC_DEX_CAUGHT", 0, "SPECIES_GROUDON", 0)),
    ("met Scott at his house", ("JQC_ON_MAP", 0, "MAP_BATTLE_FRONTIER_SCOTTS_HOUSE", 0)),
    ("traded (the in-game trade INGAME_TRADE_SEEDOT", ("JQC_FLAG", 0, "FLAG_RUSTBORO_NPC_TRADE_COMPLETED", 1)),
    ("traded (the in-game trade INGAME_TRADE_PLUSLE", ("JQC_FLAG", 0, "FLAG_FORTREE_NPC_TRADE_COMPLETED", 1)),
    ("traded (the in-game trade INGAME_TRADE_HORSEA", ("JQC_FLAG", 0, "FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED", 1)),
    ("traded (the in-game trade INGAME_TRADE_MEOWTH", ("JQC_FLAG", 0, "FLAG_BATTLE_FRONTIER_TRADE_DONE", 1)),
    ("an item made", ("JQC_VAR", 1, "VAR_GLASS_WORKSHOP_STATE", 10)),
    ("new Lotad record", ("JQC_CHECK", 0, "JQCHECK_LOTAD_RECORD", 0)),
    ("new Seedot record", ("JQC_CHECK", 0, "JQCHECK_SEEDOT_RECORD", 0)),
    ("her favour is done", ("JQC_CHECK", 0, "JQCHECK_FAVOR_LADY", 0)),
    ("Pokédex caught REGIROCK, REGICE and REGISTEEL", ("JQC_CHECK", 0, "JQCHECK_THREE_REGIS", 0)),
    ("REGIELEKI and REGIDRAGO both done", ("JQC_CHECK", 0, "JQCHECK_FORGOTTEN_REGIS", 0)),
    ("ARTICUNO, ZAPDOS and MOLTRES of the skies done", ("JQC_CHECK", 0, "JQCHECK_THREE_BIRDS", 0)),
    ("Pokédex caught ENTEI, RAIKOU and SUICUNE", ("JQC_CHECK", 0, "JQCHECK_THREE_BEASTS", 0)),
    ("HO-OH of the skies done", ("JQC_CHECK", 0, "JQCHECK_HO_OH", 0)),
    ("seen 6 of the Field notes I species", ("JQC_CHECK", 0, "JQCHECK_FIELD_NOTES_1", 0)),   # G19-w, src/jade_plan2.c
    ("seen 4 of the Field notes II species", ("JQC_CHECK", 0, "JQCHECK_FIELD_NOTES_2", 0)),
    ("seen 5 of the Field notes III species", ("JQC_CHECK", 0, "JQCHECK_FIELD_NOTES_3", 0)),
]

# "the static CELEBI caught or beaten": a placed static's HIDE flag. `placements apply` numbers the statics, so the flag
# is looked up by its comment in flags.h ("Celebi on Cave Of Origin B 1F, hidden"); after `placements apply` changes the
# statics, run `quests apply` again. HIDE is set from a new game, cleared at every Hall of Fame for the ones not caught, and
# set again when one is caught or beaten (data/scripts/jade_statics.inc): so for a quest that starts after the Hall of
# Fame, "set" means caught or beaten.
STATIC_DONE = re.compile(r"the static ([A-Z][A-Z0-9_ .'-]*?) caught or beaten")


def static_hide_flag(species: str) -> str | None:
    want = species.strip().lower()
    for line in (ROOT / "include" / "constants" / "flags.h").read_text(encoding="utf-8").splitlines():
        m = re.match(r"#define (FLAG_JADE_STATIC_\d+_HIDE) .*placements apply\): (.+?) on .*, hidden$", line)
        if m and m.group(2).strip().lower() == want:
            return m.group(1)
    return None


# Reward notes meant for us, not the player.
DEV_NOTE = re.compile(r"Jade gift|\bG\d+-|^if |Claude|TODO", re.I)


class Problems:
    def __init__(self):
        self.errors: list[str] = []
        self.notes: list[str] = []


def c_string(text: str) -> str:
    text = (text or "").replace("“", '"').replace("”", '"').replace("’", "'").replace("‘", "'")
    text = text.replace("…", "...").replace("–", "-").replace("—", "-").replace("×", "x")
    text = re.sub(r"\s+", " ", text).strip()
    return text.replace("\\", "\\\\").replace('"', '\\"')


def compile_cond(it: dict, quest_ids: dict, where: str, p: Problems):
    """One condition as (type, op, a, b), or None when it has no meaning here (talkTo in an unlock)."""
    t = it.get("type")
    if t == "flag":
        return ("JQC_FLAG", 0, it["flag"], 1 if it.get("set", "set") == "set" else 0)
    if t == "varCmp":
        return ("JQC_VAR", OPS.get(it.get("op", "="), 0), it["var"], int(it.get("value") or 0))
    if t == "badge":
        return ("JQC_BADGES", 1, 0, int(it.get("count") or 0))
    if t == "gameClear":
        return ("JQC_FLAG", 0, "FLAG_SYS_GAME_CLEAR", 1)
    if t == "champion":
        return ("JQC_CHAMPION", 0, 0, CHAMPION.get(it.get("when", "now"), 1))
    if t == "quest":
        q = it.get("quest", "")
        if q not in quest_ids:
            p.errors.append(f"{where}: unknown quest {q!r}")
            return ("JQC_NEVER", 0, 0, 0)
        return ("JQC_QUEST", STATES.get(it.get("state", "done"), 2), q, int(it.get("stage") or 0))
    if t == "hasItem":
        return ("JQC_HAS_ITEM", 1 if it.get("where") == "anywhere" else 0, it["item"], int(it.get("qty") or 1))
    if t == "hasMon":
        return ("JQC_HAS_MON", WHERE.get(it.get("where", "in party"), 0), it["species"], 0)
    if t == "partySize":
        return ("JQC_PARTY_SIZE", 1, 0, int(it.get("count") or 1))
    if t == "money":
        return ("JQC_MONEY", 1, 0, int(it.get("amount") or 0))
    if t == "onMap":
        return ("JQC_ON_MAP", 0, it["map"], 0)
    if t == "timeOfDay":
        return ("JQC_TIME_OF_DAY", 0, TIMES.get(it.get("time"), "TIME_DAY"), 0)
    if t == "steps":
        return ("JQC_STEPS", OPS.get(it.get("op", "≥"), 1), 0, int(it.get("steps") or 0))
    if t == "difficulty":
        return ("JQC_DIFFICULTY", 0, TIERS.get(it.get("tier"), "DIFFICULTY_NORMAL"), 0)
    if t == "nuzlocke":
        return ("JQC_NUZLOCKE", 0, 0, 1 if it.get("on", "on") == "on" else 0)
    if t == "defeatTrainer":
        return ("JQC_TRAINER", 0, it["trainer"], 0)
    if t == "talkTo":
        ptr = it.get("ptr") or {}
        if where.endswith("unlock") and not ptr.get("map"):
            return None  # "talk to the giver": how NPC quests are taken anyway
        p.notes.append(f"{where}: 'talk to NPC' can't be tested by the engine; a script must call quest_advance")
        return ("JQC_NEVER", 0, 0, 0)
    if t == "custom":
        text = it.get("text", "")
        for prefix, cond in CUSTOM:
            if text.startswith(prefix):
                return cond
        m = STATIC_DONE.match(text)
        if m:
            flag = static_hide_flag(m.group(1))
            if flag:
                return ("JQC_FLAG", 0, flag, 1)
            p.errors.append(f"{where}: no placed static {m.group(1)} in include/constants/flags.h (placements apply)")
            return ("JQC_NEVER", 0, 0, 0)
        p.notes.append(f"{where}: 'other' condition {text!r} isn't known; it waits for a script's quest_advance")
        return ("JQC_NEVER", 0, 0, 0)
    p.notes.append(f"{where}: condition {t!r} isn't tested by the engine yet; it waits for a script")
    return ("JQC_NEVER", 0, 0, 0)


def compile_block(block: dict | None, quest_ids: dict, where: str, p: Problems):
    block = block or {}
    conds = [c for c in (compile_cond(it, quest_ids, where, p) for it in block.get("items", [])) if c]
    return conds, block.get("mode", "all") == "any"


def reward_note(note: str) -> str:
    note = re.sub(r"\s*\((goal|G)\s*[\d-]+\w*\)", "", note or "").strip()
    return "" if not note or DEV_NOTE.search(note) else note


def load() -> dict:
    return json.loads(QUESTS.read_text(encoding="utf-8"))


def map_sections() -> dict:
    """MAP_X -> its region map section (data/maps/*/map.json), for the tracked quest's marker (G19-p)."""
    out = {}
    for f in MAPS.glob("*/map.json"):
        m = json.loads(f.read_text(encoding="utf-8"))
        if m.get("id"):
            out[m["id"]] = m.get("region_map_section") or "MAPSEC_NONE"
    return out


def build(d: dict, p: Problems):
    quests = d["quests"]
    ids = [q["id"] for q in quests]
    quest_ids = {q: i for i, q in enumerate(ids)}
    if len(set(ids)) != len(ids):
        p.errors.append("two quests share an id")
    if len(ids) > CAPACITY:
        p.errors.append(f"{len(ids)} quests, the save has room for {CAPACITY}")
    if IDS.exists():
        old = json.loads(IDS.read_text(encoding="utf-8"))
        for i, q in enumerate(old):
            if i >= len(ids) or ids[i] != q:
                p.errors.append(f"quest order changed at #{i} ({q} was there): saves keep progress by number; "
                                "put quests back in order, or delete jade/data/quest_ids.json if no save matters")
                break

    data = []
    sections = map_sections()
    for i, q in enumerate(quests):
        qid = q["id"]
        stages = q.get("stages") or []
        if not stages:
            stages = [{"objective": q.get("summary") or q.get("title") or qid, "success": {}, "fail": {}}]
            p.notes.append(f"{qid}: no stages; one stage that a script finishes (quest_advance)")
        if len(stages) > MAX_STAGES:
            p.errors.append(f"{qid}: {len(stages)} stages, at most {MAX_STAGES}")
        st = []
        for n, s in enumerate(stages):
            ptr = (s.get("pointers") or [{}])[0].get("map")
            sec = sections.get(ptr, "MAPSEC_NONE") if ptr else "MAPSEC_NONE"
            if ptr and ptr not in sections:
                p.notes.append(f"{qid} stage {n + 1}: map {ptr} not found; no marker on the region map")
            if sec in NO_SQUARE:
                sec = "MAPSEC_NONE"
            succ = compile_block(s.get("success"), quest_ids, f"{qid} stage {n + 1} success", p)
            fail = compile_block(s.get("fail"), quest_ids, f"{qid} stage {n + 1} fail", p)
            if not succ[0]:
                p.notes.append(f"{qid} stage {n + 1}: no success condition; a script finishes it (quest_advance)")
            st.append((s.get("objective") or f"Stage {n + 1}", succ, fail, sec))
        giver = q.get("giver") or {"kind": "none"}
        npc = giver.get("npc") or {}
        local_id = npc.get("obj") if giver.get("kind") in ("existing", "new") else None
        if giver.get("kind") in ("existing", "new") and not local_id:
            p.notes.append(f"{qid}: its giver has no map object; its script takes the quest (quest_start)")
        rewards = q.get("rewards") or {}
        data.append({
            "id": qid,
            "title": q.get("title") or qid,
            "summary": q.get("summary") or "",
            "description": q.get("description") or q.get("summary") or "",
            "category": CATEGORY.get(q.get("category"), "JADE_QUEST_SIDE"),
            "giver": GIVER.get(giver.get("kind"), "JADE_GIVER_NONE") if local_id or giver.get("kind") not in ("existing", "new") else "JADE_GIVER_SCRIPT",
            "map": npc.get("map") if local_id else None,
            "local": local_id or 0,
            "unlock": compile_block(q.get("unlock"), quest_ids, f"{qid} unlock", p),
            "pause": compile_block(q.get("pause"), quest_ids, f"{qid} pause", p) if q.get("pausable") else ([], False),
            "failable": bool(q.get("failable")),
            "onFail": ON_FAIL.get(q.get("onFail"), "JADE_ONFAIL_RESTART_STAGE"),
            "redo": bool(q.get("redoAfterFail", True)),
            "repeat": REPEAT.get((q.get("repeat") or {}).get("mode"), "JADE_REPEAT_NONE"),
            "cooldown": int((q.get("repeat") or {}).get("cooldownDays") or 0),
            "stages": st,
            "items": [(r["item"], int(r.get("qty") or 1)) for r in rewards.get("items", []) if r.get("item")],
            "mons": [m["species"] for m in rewards.get("mons", []) if isinstance(m, dict) and m.get("species")],
            "money": int(rewards.get("money") or 0),
            "note": reward_note(rewards.get("note", "")),
        })
    return ids, data


def render_const(ids: list[str]) -> str:
    out = ["// Project Jade (G19-a): quest ids. Written by `jade.py quests apply` from jade/input/quests.json. Do not",
           "// edit by hand. A quest's number is where its progress is saved: quests are only appended.",
           "#ifndef GUARD_CONSTANTS_JADE_QUESTS_H", "#define GUARD_CONSTANTS_JADE_QUESTS_H", ""]
    width = max(len(q) for q in ids) + 1
    out += [f"#define {q.ljust(width)} {i}" for i, q in enumerate(ids)]
    out += ["", f"#define JADE_QUEST_COUNT {len(ids)}", "",
            "// quest_getstate's answers in VAR_RESULT",
            "#define QUEST_STATE_NONE   0 // not taken",
            "#define QUEST_STATE_ACTIVE 1",
            "#define QUEST_STATE_DONE   2",
            "#define QUEST_STATE_FAILED 3",
            "#define QUEST_STATE_PAUSED 4", "",
            "#endif // GUARD_CONSTANTS_JADE_QUESTS_H", ""]
    return "\n".join(out)


def render_cond(c) -> str:
    t, op, a, b = c
    return f"{{{t}, {op}, {a}, {b}}}"


def render_block(name: str, block) -> list[str]:
    conds, _ = block
    if not conds:
        return []
    return [f"static const struct JadeQuestCond {name}[] = {{{', '.join(render_cond(c) for c in conds)}}};"]


def block_init(name: str, block) -> str:
    conds, any_ = block
    if not conds:
        return "{NULL, 0, FALSE}"
    return f"{{{name}, {len(conds)}, {'TRUE' if any_ else 'FALSE'}}}"


def render_data(data: list[dict]) -> str:
    out = ["// Project Jade (G19-a): the quests. Written by `jade.py quests apply` from jade/input/quests.json (the page",
           "// `jade.py quests`) and jade/tools/quest_apply.py. Do not edit by hand. Included by src/jade_quests.c.", ""]
    for i, q in enumerate(data):
        n = f"Q{i}"
        out += render_block(f"s{n}_Unlock", q["unlock"])
        out += render_block(f"s{n}_Pause", q["pause"])
        for k, (obj, succ, fail, sec) in enumerate(q["stages"]):
            out += render_block(f"s{n}_S{k}_Ok", succ)
            out += render_block(f"s{n}_S{k}_Fail", fail)
        out.append(f"static const struct JadeQuestStage s{n}_Stages[] =")
        out.append("{")
        for k, (obj, succ, fail, sec) in enumerate(q["stages"]):
            out.append(f'    {{COMPOUND_STRING("{c_string(obj)}"), {block_init(f"s{n}_S{k}_Ok", succ)}, '
                       f'{block_init(f"s{n}_S{k}_Fail", fail)}, {sec}}},')
        out.append("};")
        if q["items"]:
            out.append(f"static const struct JadeQuestReward s{n}_Items[] = {{"
                       + ", ".join(f"{{{it}, {qty}}}" for it, qty in q["items"]) + "};")
        if q["mons"]:
            out.append(f"static const u16 s{n}_Mons[] = {{{', '.join(q['mons'])}}};")
        out.append("")

    out += ["static const struct JadeQuestInfo sJadeQuests[JADE_QUEST_COUNT] =", "{"]
    for i, q in enumerate(data):
        n = f"Q{i}"
        out += [f"    [{q['id']}] =", "    {",
                f'        .title = COMPOUND_STRING("{c_string(q["title"])}"),',
                f'        .summary = COMPOUND_STRING("{c_string(q["summary"])}"),',
                f'        .description = COMPOUND_STRING("{c_string(q["description"])}"),']
        if q["note"]:
            out.append(f'        .rewardNote = COMPOUND_STRING("{c_string(q["note"])}"),')
        out += [f"        .stages = s{n}_Stages,",
                f"        .unlock = {block_init(f's{n}_Unlock', q['unlock'])},",
                f"        .pause = {block_init(f's{n}_Pause', q['pause'])},"]
        if q["items"]:
            out += [f"        .rewardItems = s{n}_Items,", f"        .numRewardItems = {len(q['items'])},"]
        if q["mons"]:
            out += [f"        .rewardMons = s{n}_Mons,", f"        .numRewardMons = {len(q['mons'])},"]
        if q["money"]:
            out.append(f"        .rewardMoney = {q['money']},")
        if q["map"]:
            out += [f"        .giverMap = {q['map']},", f"        .giverLocalId = {q['local']},"]
        out += [f"        .numStages = {len(q['stages'])},",
                f"        .category = {q['category']},",
                f"        .giver = {q['giver']},",
                f"        .repeat = {q['repeat']},",
                f"        .onFail = {q['onFail']},",
                f"        .failable = {'TRUE' if q['failable'] else 'FALSE'},",
                f"        .redo = {'TRUE' if q['redo'] else 'FALSE'},",
                f"        .cooldownDays = {min(q['cooldown'], 255)},",
                "    },"]
    out += ["};", ""]
    return "\n".join(out)


def write(path: Path, text: str) -> bool:
    if path.exists() and path.read_text(encoding="utf-8") == text:
        return False
    path.write_text(text, encoding="utf-8", newline="\n")
    return True


def run(apply: bool) -> int:
    p = Problems()
    ids, data = build(load(), p)
    for e in p.errors:
        print(f"error: {e}")
    if p.errors:
        return 1
    counts = {c: sum(1 for q in data if q["category"] == c) for c in CATEGORY.values()}
    print(f"{len(ids)} quests ({counts['JADE_QUEST_MAIN']} main, {counts['JADE_QUEST_SIDE']} side, "
          f"{counts['JADE_QUEST_REQUEST']} requests), room for {CAPACITY}")
    for n in p.notes:
        print(f"note: {n}")
    if apply:
        changed = [path for path, text in ((OUT_CONST, render_const(ids)), (OUT_DATA, render_data(data))) if write(path, text)]
        IDS.write_text(json.dumps(ids, indent=1) + "\n", encoding="utf-8", newline="\n")
        for path in changed:
            print(f"wrote {path.relative_to(ROOT)}")
        print("next: py jade/tools/jade.py build" if changed else "nothing to change")
    return 0


if __name__ == "__main__":
    sys.exit(run(len(sys.argv) > 1 and sys.argv[1] == "apply"))

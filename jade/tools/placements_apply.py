"""Goal 3 apply step: jade/input/placements.json -> the game (decisions G3-a to G3-h).

Run with `py jade/tools/jade.py placements apply` (or `placements check` to only report). It writes:

* src/data/wild_encounters.json: the expansion's vanilla file (git tag expansion/1.18.0) with every wild
  and time-of-day change of placements.json on top. The file is generated from then on: change encounters in
  the placer, never by hand or in Porymap, or the next apply undoes it.
* the placed statics and gifts (G3-h):
  - an object for each in its map's map.json (local_id LOCALID_JADE_STATIC_<n>, the species' own overworld
    sprite), replaced on every apply;
  - their scripts in data/scripts/jade_statics.inc, plus JadeStatics_EventScript_OnNewGame (hides the
    after-the-Elite-Four ones) and JadeStatics_EventScript_OnHallOfFame (shows every one not caught);
  - two flags each (hide, caught), renamed from FLAG_UNUSED_0x... in include/constants/flags.h. Each static
    keeps its flags for good (jade/data/static_registry.json), so saves stay right when the list changes;
  - src/data/jade_special_abilities.h: abilities a species line can't normally have (ability slot 3).
  - test/jade_statics_generated.c: checks the new-game and Hall of Fame scripts and slot 3 against this list.
* the seasons' wild Pokemon (goal 27 stage 5, G27-g; placements.json "wild_seasons"):
  {"spring" | "autumn" | "winter": {MAP: {"land_mons" | "water_mons": {SPECIES_FROM: SPECIES_TO}}}}: on that map,
  in that season, every slot of SPECIES_FROM is SPECIES_TO at every time of day (same chance, same levels).
  Summer is Emerald's. Written to src/data/jade_season_wild.h, read by JadeSeason_GetWildSpeciesAt.
* the DexNav search-level slots (goal 14, jade/tools/dexnav_registry.py): src/data/jade_dexnav_slots.h
  (append-only), for every land, water and hidden species of the tables.

Static entry fields (placements.json "static" list; the placer keeps fields it doesn't know):
  map, species, level, kind (static | gift), x, y, elevation, note   from the placer
  specialMove: MOVE_X   replaces the 4th move: it keeps its 3 newest level-up moves (G3-h)
  specialMoves: [MOVE_X, MOVE_Y]   the same for several: they replace the last moves and keep the newest level-up moves
  moves: [MOVE_X, ...]  the full move list instead (up to 4)
  anyMoves: true        skip the rule that gives every static at least two attacking moves (user, 2026-12-17; an explicit
                        "moves" list skips it too)
  heldItem: ITEM_X      the item it holds
  ivs: {"spAtk": 31, "speed": 31, "spDef": 31}   IVs to set (hp, atk, def, speed, spAtk, spDef); the others stay random
  ability: ABILITY_X    one of its own abilities, or any other one (then the line gets it in slot 3)
  facing: down | up | left | right   the sprite's direction (default down)
  text: "..."           gifts: what the player reads before "Will you take ... with you?"
  aura: ["STAT_ATK", ...]   battles: the totem aura, +1 to each stat named (ATK, DEF, SPEED, SPATK, SPDEF) at the start
                        (JadeStatics_QueueAura, as the rogues' boosts; unused: user 2027-01-02, only rogues, Riki's Ditto and Theta-Deoxys, G3-r)
A non-empty note is free text for Claude to turn into these fields; the apply step lists the entries whose
note has no fields yet.

* the placed items (G3-i, placements.json "items" list: map, item, kind (ball | hidden), quantity, x, y,
  elevation, note): an item ball is an object in map.json (local_id LOCALID_JADE_ITEM_<n>, the generic
  Common_EventScript_FindItem, the amount in movement_range_x); a hidden item is a bg_event. Each has one flag
  (FLAG_JADE_ITEM_<n>, kept in the registry like the statics'); a hidden item's flag must be 0x1F4 or more,
  since the game stores it as an offset from FLAG_HIDDEN_ITEMS_START. The generated test checks that too.
"""
from __future__ import annotations

import json
import re
import subprocess
from functools import lru_cache
from pathlib import Path

import availability as av
import dexnav_registry

ROOT = av.ROOT
PLACEMENTS = ROOT / "jade" / "input" / "placements.json"
WILD_JSON = ROOT / "src" / "data" / "wild_encounters.json"
REGISTRY = ROOT / "jade" / "data" / "static_registry.json"
STATIC_INC = ROOT / "data" / "scripts" / "jade_statics.inc"
SPECIAL_ABILITIES_H = ROOT / "src" / "data" / "jade_special_abilities.h"
FLAGS_H = ROOT / "include" / "constants" / "flags.h"
TEST_C = ROOT / "test" / "jade_statics_generated.c"
GAMEDATA = ROOT / "jade" / "data" / "gamedata.json"
SEASON_WILD_H = ROOT / "src" / "data" / "jade_season_wild.h"
SEASONS = {"spring": "JADE_SPRING", "autumn": "JADE_AUTUMN", "winter": "JADE_WINTER"}
SEASON_METHODS = {"land_mons": "FALSE", "water_mons": "TRUE"}
TRAINER_FLAGS_START = 0x500  # static flags come from the free general flags below the trainer flags
HIDDEN_ITEMS_START = 0x1F4  # FLAG_HIDDEN_ITEMS_START: a hidden item's flag is stored as an offset from it
ITEM_KINDS = ("ball", "hidden")
JADE_SPECIAL_ABILITY_NUM = 3  # include/jade_statics.h
KANTO_BIRDS = {"SPECIES_ARTICUNO", "SPECIES_ZAPDOS", "SPECIES_MOLTRES"}  # there from the start (G3-h)
LEGENDARY_FLAGS = {"isLegendary", "isRestrictedLegendary", "isSubLegendary", "isMythical"}
FACING = {"down": "MOVEMENT_TYPE_FACE_DOWN", "up": "MOVEMENT_TYPE_FACE_UP",
          "left": "MOVEMENT_TYPE_FACE_LEFT", "right": "MOVEMENT_TYPE_FACE_RIGHT"}
SPEC_FIELDS = ("specialMove", "specialMoves", "moves", "ability", "facing", "text", "heldItem", "ivs", "aura")
AURA_STATS = {"STAT_ATK": 1, "STAT_DEF": 2, "STAT_SPEED": 3, "STAT_SPATK": 4, "STAT_SPDEF": 5}
GENERATED = "Generated by `py jade/tools/jade.py placements apply` from jade/input/placements.json: don't edit."


class ApplyError(Exception):
    pass


def load_placements(path: Path = PLACEMENTS) -> dict:
    return json.loads(path.read_text(encoding="utf-8")) if path.exists() else {"wild": {}, "wild_times": {}, "static": []}


def write(path: Path, text: str) -> bool:
    """Writes text (LF) if it differs; True when the file changed."""
    if path.exists() and path.read_text(encoding="utf-8") == text:
        return False
    path.write_text(text, encoding="utf-8", newline="\n")
    return True


# ------------------------------------------------------------------ wild tables
def vanilla_wild_text() -> str:
    return av.vanilla_wild_json()


def wild_text(placements: dict) -> str:
    """wild_encounters.json as vanilla plus the placements: new tables follow their map's plain table."""
    data = json.loads(vanilla_wild_text())
    group = next(g for g in data["wild_encounter_groups"] if g["label"] == "gWildMonHeaders")
    entries = av.apply_placements(group, placements)
    empty = [f"{e['map']} {e['base_label']} {field}" for e in entries for field, t in e.items()
             if isinstance(t, dict) and "mons" in t and any(not m.get("species") for m in t["mons"])]
    if empty:
        raise ApplyError("tables with empty slots (fill them in the placer):\n  " + "\n  ".join(empty))
    for e in entries:
        e.pop("new", None)
        for t in e.values():
            if isinstance(t, dict):
                t.pop("new", None)
    old = [e for e in entries if e["base_label"] in {x["base_label"] for x in group["encounters"]}]
    added = [e for e in entries if e not in old]
    order: list = []
    for e in old:
        order.append(e)
        order.extend(sorted((n for n in added if n.get("map") == e.get("map") and n not in order),
                            key=lambda n: av.TABLE_TIMES.index(av.table_time(n["base_label"]) or "day")))
    order.extend(n for n in added if n not in order)
    group["encounters"] = order
    return json.dumps(data, indent=2, ensure_ascii=False) + "\n"


# ------------------------------------------------------------------ statics
def species_data() -> dict:
    return {s["const"]: s for s in json.loads(GAMEDATA.read_text(encoding="utf-8"))["species"]}


def move_consts() -> dict[int, str]:
    return {m["id"]: m["const"] for m in json.loads(GAMEDATA.read_text(encoding="utf-8"))["moves"]}


def after_elite_four(sp: dict) -> bool:
    return sp["const"] not in KANTO_BIRDS and bool(LEGENDARY_FLAGS & set(sp["flags"]))


def default_moves(sp: dict, level: int, moves: dict[int, str]) -> list[str]:
    """The moves a Pokémon of this level knows by default: its last four level-up moves, in learning order."""
    out: list[str] = []
    for lv, mid in sp["levelUp"]:
        if lv <= level:
            m = moves[mid]
            if m in out:
                out.remove(m)
            out.append(m)
    return out[-4:]


# Moves the attacking-moves rule never adds: they need a setup, a recharge, a faint or luck.
NOT_FILLERS = {"MOVE_EXPLOSION", "MOVE_SELF_DESTRUCT", "MOVE_MISTY_EXPLOSION", "MOVE_FINAL_GAMBIT", "MOVE_HYPER_BEAM",
               "MOVE_GIGA_IMPACT", "MOVE_BLAST_BURN", "MOVE_FRENZY_PLANT", "MOVE_HYDRO_CANNON", "MOVE_ROCK_WRECKER",
               "MOVE_ROAR_OF_TIME", "MOVE_PRISMATIC_LASER", "MOVE_ETERNABEAM", "MOVE_METEOR_ASSAULT", "MOVE_LAST_RESORT",
               "MOVE_DREAM_EATER", "MOVE_FAKE_OUT", "MOVE_FIRST_IMPRESSION", "MOVE_SPIT_UP", "MOVE_BELCH", "MOVE_SNORE",
               "MOVE_SYNCHRONOISE", "MOVE_UPROAR", "MOVE_FOCUS_PUNCH", "MOVE_SKY_ATTACK", "MOVE_SOLAR_BEAM", "MOVE_SKULL_BASH",
               "MOVE_RAZOR_WIND", "MOVE_FLY", "MOVE_DIG", "MOVE_DIVE", "MOVE_BOUNCE", "MOVE_PHANTOM_FORCE", "MOVE_SHADOW_FORCE"}


@lru_cache(maxsize=1)
def move_table() -> dict[str, dict]:
    return {m["const"]: m for m in json.loads(GAMEDATA.read_text(encoding="utf-8"))["moves"]}


def attacks(move: str) -> bool:
    return move_table().get(move, {}).get("category") not in (None, "DAMAGE_CATEGORY_STATUS")   # Counter and Reversal count too


def ensure_attackers(mv: list[str], sp: dict, level: int, moves: dict[int, str], keep: list[str], minimum: int = 2) -> list[str]:
    """User rule (2026-12-17): every static encounter has at least two attacking moves unless its entry says otherwise
    (explicit "moves", or "anyMoves": true). Status moves (not the ones the entry asked for) are replaced by the best attacks the
    species knows at that level or gets by TM/tutor: STAB first, then power, 70+ accuracy."""
    mv = list(mv)
    need = minimum - sum(1 for m in mv if attacks(m))
    if need <= 0:
        return mv
    table = move_table()
    ids = {mid for lv, mid in sp["levelUp"] if 0 < lv <= level} | set(sp["teachable"])
    cands = {moves[i] for i in ids if i in moves}
    def score(c):
        m = table[c]
        return (m["type"] in sp["types"], m["power"])
    pool = sorted((c for c in cands if c not in mv and c not in NOT_FILLERS and table[c]["power"] > 1
                   and table[c]["accuracy"] >= 70 and table[c]["effect"] not in ("EFFECT_OHKO", "EFFECT_FOCUS_PUNCH")),
                  key=score, reverse=True)
    for _ in range(need):
        slot = next((i for i, m in enumerate(mv) if not attacks(m) and m not in keep), None)
        if slot is None or not pool:
            break
        mv[slot] = pool.pop(0)
    return mv


def evolution_line(species: dict, root: str) -> list[str]:
    line, todo = [], [root]
    while todo:
        c = todo.pop()
        if c not in line:
            line.append(c)
            todo.extend(e["target"] for e in species[c]["evolutions"] if e["method"] != "EVO_NONE")
    return line


EXTRA_BEGIN = "// placements apply: extra flags begin (generated, don't edit)\n"
EXTRA_END = "// placements apply: extra flags end\n"


def extra_flag_range() -> range:
    """G3-l: the extra flags kept in SaveBlock3 (constants/flags.h JADE_EXTRA_FLAGS_START/COUNT)."""
    text = FLAGS_H.read_text(encoding="utf-8")
    start = int(re.search(r"^#define JADE_EXTRA_FLAGS_START\s+0x(\w+)", text, re.M).group(1), 16)
    count = int(re.search(r"^#define JADE_EXTRA_FLAGS_COUNT\s+(\d+)", text, re.M).group(1))
    return range(start, start + count)


def free_flags() -> list[int]:
    """The vanilla unused flags below the trainer flags first, then the extra flags (G3-l, user 2026-12-26: those ran out)."""
    low = [int(n, 16) for n in re.findall(r"^#define FLAG_UNUSED_0x(\w+)\s+0x\w+", FLAGS_H.read_text(encoding="utf-8"), re.M)
           if int(n, 16) < TRAINER_FLAGS_START]
    text = FLAGS_H.read_text(encoding="utf-8")
    i, j = text.index(EXTRA_BEGIN) + len(EXTRA_BEGIN), text.index(EXTRA_END)
    # Extra flags defined by hand (outside the generated block, e.g. G19-i's quest flags) are never given out.
    hand = {int(n, 16) for n in re.findall(r"^#define FLAG_\w+\s+0x(\w+)\b", text[:i] + text[j:], re.M)}
    return low + [f for f in extra_flag_range() if f not in hand]


def used_flags(registry: dict) -> set[int]:
    """Every flag the registry gives to a static or an item (they share the free pool)."""
    return ({f for r in registry.get("statics", {}).values() for f in (r["hide"], r["caught"])}
            | {r["flag"] for r in registry.get("items", {}).values()})


def static_keys(statics: list[dict], what: str = "species") -> list[str]:
    seen: dict[str, int] = {}
    keys = []
    for st in statics:
        k = f"{st['map']}|{st[what]}"
        seen[k] = seen.get(k, 0) + 1
        keys.append(k if seen[k] == 1 else f"{k}#{seen[k]}")
    return keys


def wrap(text: str, width: int = 36) -> list[str]:
    """Message-box lines for a .string: 2 lines per box, \\n between them, \\p between boxes."""
    lines: list[str] = []
    for para in text.split("\n\n"):
        words, cur = para.split(), ""
        for w in words:
            if cur and len(cur) + 1 + len(w) > width:
                lines.append(cur)
                cur = w
            else:
                cur = f"{cur} {w}".strip()
        if cur:
            lines.append(cur)
        lines.append("")  # paragraph break
    lines = lines[:-1]
    out, box = [], 0
    for i, ln in enumerate(lines):
        last = i == len(lines) - 1
        if ln == "":
            box = 0
            continue
        nxt_break = not last and lines[i + 1] == ""
        box += 1
        end = "$" if last else ("\\p" if nxt_break or box == 2 else "\\n")
        if end == "\\p":
            box = 0
        out.append(f'\t.string "{ln}{end}"')
    return out


def upper_name(sp: dict) -> str:
    return sp["name"].upper().replace("É", "é")  # Emerald writes POKéMON style names in capitals


def build_statics(placements: dict, species: dict, moves: dict[int, str], registry: dict) -> dict:
    """Plans every placed static: flags, object, script. Updates registry (new statics get the next free flags)."""
    statics = placements.get("static", [])
    reg = registry.setdefault("statics", {})
    used = used_flags(registry)
    free = [f for f in free_flags() if f not in used]
    next_id = max([r["id"] for r in reg.values()] + [0]) + 1
    plans, problems, special_abilities = [], [], {}
    for key, st in zip(static_keys(statics), statics):
        sp = species.get(st["species"])
        if sp is None:
            problems.append(f"{st['species']}: unknown species")
            continue
        if st.get("kind") == "egg":
            problems.append(f"{st['species']} on {st['map']}: egg gifts are not supported yet")
            continue
        if "x" not in st:
            problems.append(f"{st['species']} on {st['map']}: no tile picked yet (Pick spot in the placer)")
            continue
        if st.get("note") and not any(f in st for f in SPEC_FIELDS) and not st.get("noteDone"):
            problems.append(f"{st['species']} on {st['map']}: its note isn't turned into fields yet: {st['note']!r}")
        if key not in reg:
            if len(free) < 2:
                raise ApplyError("no free flags left")
            reg[key] = {"id": next_id, "hide": free.pop(0), "caught": free.pop(0)}
            next_id += 1
        r = reg[key]
        level = int(st["level"])
        if "moves" in st:
            mv = list(st["moves"])[:4]
        else:
            mv = default_moves(sp, level, moves)
            special = list(st.get("specialMoves") or ([st["specialMove"]] if st.get("specialMove") else []))
            if special:
                mv = [m for m in mv if m not in special][-(4 - len(special)):] + special
            if not st.get("anyMoves"):
                mv = ensure_attackers(mv, sp, level, moves, special)
        ability_num = None
        if st.get("ability"):
            if st["ability"] in sp["abilities"]:
                ability_num = sp["abilities"].index(st["ability"])
            else:
                ability_num = JADE_SPECIAL_ABILITY_NUM
                for c in evolution_line(species, st["species"]):
                    if special_abilities.get(c, st["ability"]) != st["ability"]:
                        raise ApplyError(f"{c}: two different special abilities")
                    special_abilities[c] = st["ability"]
        plans.append({**st, "key": key, **r, "sp": sp, "level": level, "moves_out": mv, "abilityNum": ability_num,
                      "afterE4": after_elite_four(sp), "kind": st.get("kind") or "static"})
    return {"plans": plans, "problems": problems, "special_abilities": special_abilities}


def build_items(placements: dict, item_names: dict[str, str], registry: dict) -> dict:
    """Plans every placed item ball and hidden item. Updates registry: a new item gets the lowest free flag (a hidden
    one the highest, which is 0x1F4 or more), and an item whose flag no longer suits its kind gets a new one."""
    items = placements.get("items", [])
    reg = registry.setdefault("items", {})
    used = used_flags(registry)
    free = [f for f in free_flags() if f not in used]
    next_id = max([r["id"] for r in reg.values()] + [0]) + 1
    plans, problems = [], []
    for key, it in zip(static_keys(items, "item"), items):
        what = f"{it.get('item')} on {it.get('map')}"
        if it.get("item") not in item_names:
            problems.append(f"{what}: unknown item")
            continue
        kind = it.get("kind", "ball")
        if kind not in ITEM_KINDS:
            problems.append(f"{what}: kind must be one of {', '.join(ITEM_KINDS)}")
            continue
        if "x" not in it:
            problems.append(f"{what}: no tile picked yet (Pick spot in the placer)")
            continue
        r = reg.get(key)
        if r is None or (kind == "hidden" and r["flag"] < HIDDEN_ITEMS_START):
            pool = [f for f in free if f >= HIDDEN_ITEMS_START][-1:] if kind == "hidden" else free[:1]
            if not pool:
                raise ApplyError(f"{what}: no free flags left" + (" at 0x1F4 or above" if kind == "hidden" else ""))
            free.remove(pool[0])
            if r is None:
                rid, next_id = next_id, next_id + 1
            else:
                rid = r["id"]
            reg[key] = r = {"id": rid, "flag": pool[0]}
        quantity = max(1, min(99, int(it.get("quantity") or 1)))
        plans.append({**it, "key": key, "id": r["id"], "flag": r["flag"], "kind": kind, "quantity": quantity,
                      "name": item_names[it["item"]], "mega": it["item"] in av.mega_stone_species()})
    return {"plans": plans, "problems": problems}


def flag_names(p: dict) -> tuple[str, str]:
    return f"FLAG_JADE_STATIC_{p['id']}_HIDE", f"FLAG_JADE_STATIC_{p['id']}_CAUGHT"


def item_flag_name(p: dict) -> str:
    return f"FLAG_JADE_ITEM_{p['id']}"


@lru_cache(maxsize=1)
def vanilla_flag_lines() -> dict[int, str]:
    """Vanilla FLAG_UNUSED_0x... lines by flag number, to put back a flag the registry no longer gives out."""
    text = subprocess.run(["git", "show", f"{av.VANILLA_TAG}:include/constants/flags.h"], cwd=ROOT,
                          capture_output=True, text=True, encoding="utf-8", check=True).stdout
    return {int(n, 16): line for line, n in re.findall(r"^(#define FLAG_UNUSED_0x(\w+)\s.*)$", text, re.M)}


def flags_text(registry: dict, species: dict, labels: dict, item_names: dict[str, str]) -> str:
    text = FLAGS_H.read_text(encoding="utf-8")
    extra = extra_flag_range()
    i, j = text.index(EXTRA_BEGIN) + len(EXTRA_BEGIN), text.index(EXTRA_END)
    text = text[:i] + text[j:]  # the extra flags' names are written again below
    want: list[tuple[int, str, str]] = []  # (flag, name, comment)
    for key, r in registry.get("statics", {}).items():
        map_id, sp = key.split("#")[0].split("|")
        what = f"{species[sp]['name'] if sp in species else sp} on {labels.get(map_id, map_id)}"
        want += [(r["hide"], f"FLAG_JADE_STATIC_{r['id']}_HIDE", f"G3-h, placements apply): {what}, hidden"),
                 (r["caught"], f"FLAG_JADE_STATIC_{r['id']}_CAUGHT", f"G3-h, placements apply): {what}, caught")]
    for key, r in registry.get("items", {}).items():
        map_id, item = key.split("#")[0].split("|")
        want.append((r["flag"], item_flag_name(r),
                     f"G3-i, placements apply): {item_names.get(item, item)} on {labels.get(map_id, map_id)}, found"))
    # A Jade flag line the registry no longer has at that number (an item that changed kind) goes back to vanilla.
    keep = {(name, num) for num, name, _ in want}
    for m in list(re.finditer(r"^#define (FLAG_JADE_(?:STATIC|ITEM)_\w+) 0x(\w+) //.*$", text, re.M)):
        num = int(m.group(2), 16)
        if (m.group(1), num) not in keep:
            if num not in vanilla_flag_lines():
                raise ApplyError(f"{m.group(1)}: 0x{num:X} wasn't a free flag in vanilla")
            text = text.replace(m.group(0), vanilla_flag_lines()[num], 1)
    extra_lines = []
    for num, name, comment in want:
        line = f"#define {name} 0x{num:X} // Project Jade ({comment}"
        if num in extra:
            extra_lines.append((num, line))
            continue
        pat = re.compile(rf"^#define (FLAG_UNUSED_0x{num:03X}|{name})\s+0x{num:X}\b.*$", re.M | re.I)
        if not pat.search(text):
            raise ApplyError(f"flag 0x{num:X} for {name} is no longer free in flags.h")
        text = pat.sub(line, text, count=1)
    i = text.index(EXTRA_BEGIN) + len(EXTRA_BEGIN)
    return text[:i] + "".join(line + "\n" for _, line in sorted(extra_lines)) + text[i:]


def args(**kw) -> str:
    return "".join(f", {k}={v}" for k, v in kw.items() if v is not None)


def script_text(built: dict, labels: dict) -> str:
    plans = built["plans"]
    out = [f"@ Project Jade (G3-h): the placed static encounters and gifts. {GENERATED}", ""]
    out += ["@ Called by EventScript_ResetAllMapFlags (new game): the after-the-Elite-Four ones start hidden.",
            "JadeStatics_EventScript_OnNewGame::"]
    out += [f"\tsetflag {flag_names(p)[0]}" for p in plans if p["afterE4"]]
    mega = [p for p in built.get("items", []) if p["mega"]]
    if mega:
        out += ["\t@ Mega Stones wait for the Mega Ring (its flag set = the twinkle is gone)."]
        out += [f"\tsetflag {item_flag_name(p)}" for p in mega]
    out += ["\treturn", "",
            "@ Called when Zinnia gives the Mega Ring (data/scripts/jade_theta.inc): the meteor's shards have fallen over",
            "@ Hoenn, so every placed Mega Stone appears, with the Mega Stone quests (G19-j, user 2026-12-27).",
            "JadeStatics_EventScript_OnMegaRing::"]
    out += [f"\tclearflag {item_flag_name(p)}" for p in mega]
    out += ["\treturn", "",
            "@ Called at every Hall of Fame entry: each one not caught (or given) is back, like Emerald's legendaries.",
            "JadeStatics_EventScript_OnHallOfFame::"]
    out += [f"\tcall_if_unset {flag_names(p)[1]}, JadeStatic_EventScript_{p['id']}_Show" for p in plans]
    out += ["\treturn", ""]
    for p in plans:
        hide, caught = flag_names(p)
        sp, name, n = p["species"], upper_name(p["sp"]), p["id"]
        lab = f"JadeStatic_EventScript_{n}"
        when = "after the Elite Four" if p["afterE4"] else "from the start"
        mv = {f"move{i + 1}": m for i, m in enumerate((p["moves_out"] + ["MOVE_NONE"] * 4)[:4])}
        extra = {"item": p.get("heldItem")}
        extra.update({f"{stat}Iv": int(val) for stat, val in (p.get("ivs") or {}).items()})
        out += [f"@ {p['sp']['name']} Lv{p['level']}, {labels.get(p['map'], p['map'])} tile {p['x']},{p['y']}: "
                f"{'gift' if p['kind'] == 'gift' else 'battle'}, {when}.", f"{lab}_Show::", f"\tclearflag {hide}", "\treturn", ""]
        if p["kind"] == "gift":
            out += [f"{lab}::", "\tlock", "\tfaceplayer", f"\tplaymoncry {sp}, CRY_MODE_NORMAL",
                    f"\tmsgbox {lab}_Text_Intro, MSGBOX_DEFAULT", "\twaitmoncry",
                    f"\tmsgbox {lab}_Text_Ask, MSGBOX_YESNO", f"\tgoto_if_eq VAR_RESULT, NO, {lab}_No",
                    f"\tsetvar VAR_TEMP_TRANSFERRED_SPECIES, {sp}",
                    f"\tgivemon {sp}, {p['level']}{args(abilityNum=p['abilityNum'], **extra, **mv)}",
                    f"\tgoto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, {lab}_Party",
                    f"\tgoto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, {lab}_PC",
                    "\tgoto Common_EventScript_NoMoreRoomForPokemon", "\tend", "",
                    f"{lab}_No::", f"\tmsgbox {lab}_Text_No, MSGBOX_DEFAULT", "\trelease", "\tend", "",
                    f"{lab}_Party::", f"\tcall {lab}_Fanfare", "\tmsgbox gText_NicknameThisPokemon, MSGBOX_YESNO",
                    f"\tgoto_if_eq VAR_RESULT, NO, {lab}_Done", "\tcall Common_EventScript_GetGiftMonPartySlot",
                    "\tcall Common_EventScript_NameReceivedPartyMon", f"\tgoto {lab}_Done", "\tend", "",
                    f"{lab}_PC::", f"\tcall {lab}_Fanfare", "\tmsgbox gText_NicknameThisPokemon, MSGBOX_YESNO",
                    f"\tgoto_if_eq VAR_RESULT, NO, {lab}_ToPC", "\tcall Common_EventScript_NameReceivedBoxMon",
                    f"{lab}_ToPC::", "\tcall Common_EventScript_TransferredToPC", f"\tgoto {lab}_Done", "\tend", "",
                    f"{lab}_Fanfare::", f"\tbufferspeciesname STR_VAR_2, {sp}", f"\tsetflag {caught}", f"\tsetflag {hide}",
                    "\tremoveobject VAR_LAST_TALKED", "\tplayfanfare MUS_OBTAIN_ITEM", f"\tmessage {lab}_Text_Joined",
                    "\twaitmessage", "\twaitfanfare", f"\tbufferspeciesname STR_VAR_1, {sp}", "\treturn", "",
                    f"{lab}_Done::", "\trelease", "\tend", "",
                    f"{lab}_Text_Intro:"] + wrap(p.get("text") or f"The {name} is looking at you.") + [""]
            out += [f"{lab}_Text_Ask:"] + wrap(f"Will you take the {name} with you?") + [""]
            out += [f"{lab}_Text_No:"] + wrap(f"The {name} looked away…") + [""]
            out += [f"{lab}_Text_Joined:"] + wrap(f"The {name} joined {{PLAYER}}!") + [""]
        else:
            out += [f"{lab}::", "\tlock", "\tfaceplayer", "\twaitse", f"\tplaymoncry {sp}, CRY_MODE_ENCOUNTER",
                    "\tdelay 40", "\twaitmoncry", f"\tsetwildbattle {sp}, {p['level']}",
                    f"\tcreatemon 1, 0, {sp}, {p['level']}{args(abilityNum=p['abilityNum'], **extra, **mv)}"]
            if p.get("aura"):
                bits = sum(1 << AURA_STATS[a] for a in p["aura"])
                out += [f"\tsetvar VAR_0x8004, {bits}  @ the totem aura: {', '.join(p['aura'])} +1",
                        "\tspecial JadeStatics_QueueAura"]
            out += ["\tdowildbattle", "\tspecialvar VAR_RESULT, GetBattleOutcome",
                    f"\tgoto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, {lab}_Caught",
                    f"\tgoto_if_eq VAR_RESULT, B_OUTCOME_WON, {lab}_Gone", "\trelease", "\tend", "",
                    f"{lab}_Caught::", f"\tsetflag {caught}",
                    f"{lab}_Gone::", f"\tsetflag {hide}", "\tgoto Common_EventScript_RemoveStaticPokemon", "\tend", ""]
    return "\n".join(out) + "\n"


def test_text(built: dict) -> str:
    """test/jade_statics_generated.c: the new-game and Hall of Fame scripts against this list of statics."""
    plans = built["plans"]
    head = ('#include "global.h"\n#include "event_data.h"\n#include "jade_statics.h"\n#include "pokemon.h"\n'
            '#include "constants/abilities.h"\n#include "test/overworld_script.h"\n#include "test/test.h"\n\n'
            f"// Project Jade (G3-h). {GENERATED}\n\n")
    body = ('TEST("Placed statics: ability slot 3 gives a species line its special ability (G3-h)")\n{\n'
            '    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];\n    ZeroPlayerPartyMons();\n')
    for sp, ab in sorted(built["special_abilities"].items()):
        body += (f"    RUN_OVERWORLD_SCRIPT(givemon {sp}, 5, abilityNum={JADE_SPECIAL_ABILITY_NUM};);\n"
                 f"    EXPECT_EQ(GetMonAbility(mon), {ab});\n    ZeroPlayerPartyMons();\n")
    body += "    EXPECT_EQ(JadeGetSpecialAbility(SPECIES_NONE), ABILITY_NONE);\n}\n"
    items = built.get("items", [])
    if items:
        every = [f for p in plans for f in flag_names(p)] + [item_flag_name(p) for p in items]
        hidden = ", ".join(item_flag_name(p) for p in items if p["kind"] == "hidden") or "0"
        body += f"""
static const u16 sEveryJadeFlag[] = {{{", ".join(every)}}};
static const u16 sHiddenItemFlags[] = {{{hidden}}};

TEST("Placed items: every static and item has its own flag, and hidden items' flags fit (G3-i)")
{{
    for (u32 i = 0; i < ARRAY_COUNT(sEveryJadeFlag); i++)
        for (u32 j = i + 1; j < ARRAY_COUNT(sEveryJadeFlag); j++)
            EXPECT_NE(sEveryJadeFlag[i], sEveryJadeFlag[j]);
    for (u32 i = 0; i < ARRAY_COUNT(sHiddenItemFlags); i++)
    {{
        if (sHiddenItemFlags[i] == 0)
            continue;
        EXPECT_GE(sHiddenItemFlags[i], FLAG_HIDDEN_ITEMS_START);
        EXPECT_LT(sHiddenItemFlags[i] - FLAG_HIDDEN_ITEMS_START, 1 << 13);  // BgEvent hiddenItemId:13
    }}
}}
"""
    mega = [p for p in built.get("items", []) if p["mega"]]
    if mega:
        body += f"""
static const u16 sMegaStoneFlags[] = {{{", ".join(item_flag_name(p) for p in mega)}}};

TEST("Placed Mega Stones: hidden at a new game, there once Zinnia gives the Mega Ring (G19-j)")
{{
    for (u32 i = 0; i < ARRAY_COUNT(sMegaStoneFlags); i++)
        FlagClear(sMegaStoneFlags[i]);
    RUN_OVERWORLD_SCRIPT(call JadeStatics_EventScript_OnNewGame;);
    for (u32 i = 0; i < ARRAY_COUNT(sMegaStoneFlags); i++)
        EXPECT(FlagGet(sMegaStoneFlags[i]));
    RUN_OVERWORLD_SCRIPT(call JadeStatics_EventScript_OnMegaRing;);
    for (u32 i = 0; i < ARRAY_COUNT(sMegaStoneFlags); i++)
        EXPECT(!FlagGet(sMegaStoneFlags[i]));
}}
"""
    if not plans:
        return head + body
    hide = ", ".join(flag_names(p)[0] for p in plans)
    caught = ", ".join(flag_names(p)[1] for p in plans)
    late = ", ".join("TRUE" if p["afterE4"] else "FALSE" for p in plans)
    body += f"""
static const u16 sHide[] = {{{hide}}};
static const u16 sCaught[] = {{{caught}}};
static const bool8 sAfterEliteFour[] = {{{late}}};

TEST("Placed statics: a new game hides only the after-the-Elite-Four ones (G3-h)")
{{
    for (u32 i = 0; i < ARRAY_COUNT(sHide); i++)
    {{
        FlagClear(sHide[i]);
        FlagClear(sCaught[i]);
    }}
    RUN_OVERWORLD_SCRIPT(call JadeStatics_EventScript_OnNewGame;);
    for (u32 i = 0; i < ARRAY_COUNT(sHide); i++)
        EXPECT_EQ(FlagGet(sHide[i]), sAfterEliteFour[i]);
}}

TEST("Placed statics: the Hall of Fame brings back every one not caught (G3-h)")
{{
    for (u32 i = 0; i < ARRAY_COUNT(sHide); i++)
    {{
        FlagSet(sHide[i]);
        if (i % 2)
            FlagSet(sCaught[i]);
        else
            FlagClear(sCaught[i]);
    }}
    RUN_OVERWORLD_SCRIPT(call JadeStatics_EventScript_OnHallOfFame;);
    for (u32 i = 0; i < ARRAY_COUNT(sHide); i++)
        EXPECT_EQ(FlagGet(sHide[i]), (i % 2) != 0);
}}
"""
    return head + body


def special_abilities_text(special: dict) -> str:
    rows = "".join(f"    {{{sp}, {ab}}},\n" for sp, ab in sorted(special.items()))
    return (f"// Project Jade (G3-h): abilities these species lines have in ability slot 3 "
            f"(JADE_SPECIAL_ABILITY_NUM).\n// {GENERATED}\n"
            "static const struct JadeSpecialAbility sJadeSpecialAbilities[] =\n{\n" + rows +
            "    {SPECIES_NONE, ABILITY_NONE},\n};\n")


def map_folder(map_id: str) -> Path:
    for f in av.MAPS.iterdir():
        j = f / "map.json"
        if j.exists() and f'"id": "{map_id}"' in j.read_text(encoding="utf-8"):
            return f
    raise ApplyError(f"no map folder for {map_id}")


def array_elements(text: str, open_at: int) -> tuple[int, list[tuple[int, int]]]:
    """For the JSON array whose '[' is at open_at: the index of its ']' and the (start, end) of each element."""
    depth, i, in_str, elems, start = 0, open_at, False, [], None
    while True:
        c = text[i]
        if in_str:
            if c == "\\":
                i += 1
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True
        elif c in "[{":
            depth += 1
            if depth == 2:
                start = i
        elif c in "]}":
            depth -= 1
            if depth == 1 and start is not None:
                elems.append((start, i + 1))
                start = None
            if depth == 0:
                return i, elems
        i += 1


MAX_BALL_QUANTITY = 15  # an item ball's amount is movement_range_x, 4 bits


def map_objects(statics: list[dict], items: list[dict]) -> tuple[dict[str, list], dict[str, list]]:
    """The Jade object_events and bg_events each map should have, by map id."""
    objs: dict[str, list] = {}
    bgs: dict[str, list] = {}
    for p in statics:
        objs.setdefault(p["map"], []).append({
            "local_id": f"LOCALID_JADE_STATIC_{p['id']}",
            "graphics_id": f"OBJ_EVENT_GFX_SPECIES({p['species'].removeprefix('SPECIES_')})",
            "x": p["x"], "y": p["y"], "elevation": p.get("elevation", 3),
            "movement_type": FACING[p.get("facing", "down")], "movement_range_x": 0, "movement_range_y": 0,
            "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
            "script": f"JadeStatic_EventScript_{p['id']}", "flag": flag_names(p)[0]})
    for p in items:
        if p["mega"]:
            # G19-j (user, 2026-12-27): every Mega Stone in the field is a twinkle, never a ball or a hidden item.
            objs.setdefault(p["map"], []).append({
                "local_id": f"LOCALID_JADE_ITEM_{p['id']}", "graphics_id": "OBJ_EVENT_GFX_JADE_MEGA_TWINKLE",
                "x": p["x"], "y": p["y"], "elevation": p.get("elevation", 3),
                "movement_type": "MOVEMENT_TYPE_NONE", "movement_range_x": 1, "movement_range_y": 0,
                "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": p["item"],
                "script": "Common_EventScript_FindItem", "flag": item_flag_name(p)})
        elif p["kind"] == "ball":
            objs.setdefault(p["map"], []).append({
                "local_id": f"LOCALID_JADE_ITEM_{p['id']}", "graphics_id": "OBJ_EVENT_GFX_ITEM_BALL",
                "x": p["x"], "y": p["y"], "elevation": p.get("elevation", 3),
                "movement_type": "MOVEMENT_TYPE_FACE_DOWN",
                "movement_range_x": min(p["quantity"], MAX_BALL_QUANTITY), "movement_range_y": 0,
                "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": p["item"],
                "script": "Common_EventScript_FindItem", "flag": item_flag_name(p)})
        else:
            bg = {"type": "hidden_item", "x": p["x"], "y": p["y"], "elevation": p.get("elevation", 3),
                  "item": p["item"], "flag": item_flag_name(p)}
            if p["quantity"] > 1:
                bg["quantity"] = p["quantity"]
            bgs.setdefault(p["map"], []).append(bg)
    return objs, bgs


def is_jade(o: dict) -> bool:
    return (str(o.get("local_id", "")).startswith(("LOCALID_JADE_STATIC_", "LOCALID_JADE_ITEM_"))
            or str(o.get("flag", "")).startswith("FLAG_JADE_ITEM_"))


def rewrite_array(raw: str, field: str, new: list[dict]) -> str:
    """raw with the JSON array `field` keeping its non-Jade elements as text and the Jade ones replaced by new."""
    key = raw.index(f'"{field}":')
    open_at = raw.index("[", key)
    close_at, elems = array_elements(raw, open_at)
    kept = [raw[a:b] for a, b in elems if not is_jade(json.loads(raw[a:b]))]
    added = ["\n".join("    " + ln for ln in json.dumps(o, indent=2, ensure_ascii=False).split("\n")).lstrip()
             for o in new]
    elems_out = kept + added
    body = "[\n    " + ",\n    ".join(elems_out) + "\n  ]" if elems_out else "[]"
    return raw[:open_at] + body + raw[close_at + 1:]


def map_texts(statics: list[dict], items: list[dict]) -> dict[Path, str]:
    """Each map.json that holds or held a Jade static or item, with its Jade objects and hidden items replaced by the
    current ones. Only those two arrays are rewritten, and their other elements keep their text, so upstream files
    change no more."""
    objs, bgs = map_objects(statics, items)
    out = {}
    for f in sorted(av.MAPS.iterdir()):
        j = f / "map.json"
        if not j.exists():
            continue
        raw = j.read_text(encoding="utf-8")
        data = json.loads(raw)
        mid = data["id"]
        if mid not in objs and mid not in bgs and "_JADE_STATIC_" not in raw and "_JADE_ITEM_" not in raw:
            continue
        text = raw
        want = dict(data)
        for field, new in (("object_events", objs.get(mid, [])), ("bg_events", bgs.get(mid, []))):
            old = data.get(field, [])
            if not new and not any(is_jade(o) for o in old):
                continue
            if field not in data:
                raise ApplyError(f"{j}: has no {field} array")
            text = rewrite_array(text, field, new)
            want[field] = [o for o in old if not is_jade(o)] + new
        if json.loads(text) != want:
            raise ApplyError(f"{j}: rewriting object_events/bg_events went wrong")
        if text != raw:
            out[j] = text
    return out


# ------------------------------------------------------------------ seasons (G27-g)
def season_swaps(placements: dict, species: dict, wild_json: str) -> tuple[list[tuple], list[str]]:
    """[(season, map, method, from, to)] in a stable order, and problems (which block the apply)."""
    tables = {}  # (map, method) -> species in any of its tables
    for g in json.loads(wild_json)["wild_encounter_groups"]:
        if g.get("label") != "gWildMonHeaders":
            continue
        for e in g["encounters"]:
            for method in SEASON_METHODS:
                for mon in (e.get(method) or {}).get("mons", []):
                    tables.setdefault((e.get("map"), method), set()).add(mon["species"])
    out, problems = [], []
    for season, maps in sorted((placements.get("wild_seasons") or {}).items()):
        if season not in SEASONS:
            problems.append(f"wild_seasons: unknown season {season!r} (spring, autumn or winter; summer is Emerald's)")
            continue
        for map_id, methods in sorted(maps.items()):
            for method, swaps in sorted(methods.items()):
                if method not in SEASON_METHODS:
                    problems.append(f"wild_seasons {season} {map_id}: {method} doesn't change with the seasons")
                    continue
                for a, b in sorted(swaps.items()):
                    if a not in species or b not in species:
                        problems.append(f"wild_seasons {season} {map_id} {method}: unknown species {a if a not in species else b}")
                    elif a not in tables.get((map_id, method), set()):
                        problems.append(f"wild_seasons {season} {map_id} {method}: {a} isn't in that table")
                    elif a != b:
                        out.append((season, map_id, method, a, b))
    return out, problems


def season_wild_text(swaps: list[tuple]) -> str:
    lines = ["// Generated by `jade.py placements apply` from jade/input/placements.json (\"wild_seasons\", the placer's",
             "// season tabs). Do not edit. Project Jade, goal 27 stage 5 (G27-g): on a map, in a season, every slot of",
             "// .from in its land or Surf table is .to, at every time of day.",
             "static const struct JadeSeasonWild sJadeSeasonWild[] =", "{"]
    for season, map_id, method, a, b in swaps:
        lines.append(f"    {{{SEASONS[season]}, MAP_GROUP({map_id}), MAP_NUM({map_id}), {SEASON_METHODS[method]}, {a}, {b}}},")
    lines.append("    {JADE_SEASON_COUNT, 0, 0, FALSE, SPECIES_NONE, SPECIES_NONE}, // never matches: keeps the list from being empty")
    return "\n".join(lines + ["};", ""])


# ------------------------------------------------------------------ entry point
def run(apply: bool, placements_path: Path = PLACEMENTS) -> list[str]:
    """Plans (and with apply=True writes) everything; returns report lines. Raises ApplyError on blockers."""
    placements = load_placements(placements_path)
    species, moves = species_data(), move_consts()
    w = av.World(GAMEDATA, open_islands=True)
    labels = {m: w.map_label(m) for m in w.map_by_id}
    registry = json.loads(REGISTRY.read_text(encoding="utf-8")) if REGISTRY.exists() else {"statics": {}}
    item_names = {i["const"]: i["name"] for i in json.loads(GAMEDATA.read_text(encoding="utf-8"))["items"]
                  if i["const"] != "ITEM_NONE"}
    # goal 15: the TM items go by ITEM_TM_<MOVE> in the game (gamedata only has the numbered ITEM_TM01...)
    import tm_list
    for n, mv in enumerate(tm_list.load_list(), 1):
        if mv:
            item_names["ITEM_TM_" + mv.removeprefix("MOVE_")] = f"TM{n:03d} {mv.removeprefix('MOVE_').replace('_', ' ').title()}"
    built = build_statics(placements, species, moves, registry)
    built_items = build_items(placements, item_names, registry)
    built["items"] = built_items["plans"]
    wild = wild_text(placements)
    swaps, season_problems = season_swaps(placements, species, wild)
    if season_problems:
        raise ApplyError("seasons' wild Pokemon:\n  " + "\n  ".join(season_problems))
    try:
        dexnav_files, dexnav_new = dexnav_registry.files(wild, {s[4] for s in swaps})  # goal 14: DexNav search-level slots
    except dexnav_registry.RegistryError as e:
        raise ApplyError(str(e))
    files = {WILD_JSON: wild, SEASON_WILD_H: season_wild_text(swaps), **dexnav_files, STATIC_INC: script_text(built, labels),
             SPECIAL_ABILITIES_H: special_abilities_text(built["special_abilities"]),
             TEST_C: test_text(built),
             FLAGS_H: flags_text(registry, species, labels, item_names),
             REGISTRY: json.dumps(registry, indent=2) + "\n", **map_texts(built["plans"], built["items"])}
    report = [f"{len(built['plans'])} statics/gifts ({sum(p['afterE4'] for p in built['plans'])} after the Elite Four), "
              f"{len(placements.get('wild', {}))} maps with wild changes, "
              f"{sum(len(v) for v in placements.get('wild_times', {}).values())} time-of-day table changes, "
              f"{len(swaps)} seasonal swaps ({', '.join(f'{s} {sum(x[0] == s for x in swaps)}' for s in SEASONS)})"]
    for p in built["plans"]:
        report.append(f"  #{p['id']} {p['sp']['name']} Lv{p['level']} {p['kind']} on {labels.get(p['map'], p['map'])}"
                      f" ({'after E4' if p['afterE4'] else 'from start'}): {', '.join(m.removeprefix('MOVE_') for m in p['moves_out'])}"
                      + (f"; ability slot {p['abilityNum']}" if p["abilityNum"] is not None else ""))
    if built["items"]:
        report.append(f"{len(built['items'])} placed items "
                      f"({sum(p['kind'] == 'hidden' for p in built['items'])} hidden, "
                      f"{sum(p['mega'] for p in built['items'])} Mega Stones with the Mega Ring)")
    for p in built["items"]:
        report.append(f"  item #{p['id']} {p['name']}" + (f" x{p['quantity']}" if p["quantity"] > 1 else "")
                      + f" ({'hidden item' if p['kind'] == 'hidden' else 'item ball'}) on {labels.get(p['map'], p['map'])}"
                      + f" at {p['x']},{p['y']}, flag 0x{p['flag']:X}"
                      + ("; with the Mega Ring, a twinkle" if p["mega"] else "")
                      + (f"; item balls hold at most {MAX_BALL_QUANTITY}" if p["kind"] == "ball" and p["quantity"] > MAX_BALL_QUANTITY else ""))
    if dexnav_new:
        report.append(f"{len(dexnav_new)} new DexNav search-level slot(s): {', '.join(dexnav_new)}")
    report += [f"  ! {x}" for x in built["problems"] + built_items["problems"]]
    changed = [path for path, text in files.items() if not path.exists() or path.read_text(encoding="utf-8") != text]
    if apply:
        for path in changed:
            write(path, files[path])
    report.append(("wrote" if apply else "would change") + f" {len(changed)} file(s)"
                  + "".join(f"\n    {p.relative_to(ROOT)}" for p in changed))
    return report


def is_applied(placements_path: Path = PLACEMENTS) -> bool:
    """True when wild_encounters.json already equals vanilla + the placements' wild changes."""
    try:
        return WILD_JSON.read_text(encoding="utf-8") == wild_text(load_placements(placements_path))
    except ApplyError:
        return False

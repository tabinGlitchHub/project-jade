"""Goal 6 movepool tool: a local web page to edit what each Pokémon learns, and the step that writes it into the game.

`py jade/tools/jade.py movepool` serves jade/tools/movepool/index.html on 127.0.0.1. For each Pokémon in the pool
the page shows what it learns in this game (level-up, TM/tutor, egg), the moves it could legally learn
(any generation's level-up, other games' TMs and tutors, egg moves, a pre-evolution's moves) and every move.
Moves are dragged (or clicked) into the game's lists. Choices are kept in jade/input/movepools.json:

    {"version": 1,
     "levelUp":   {"sBulbasaurLevelUpLearnset": [[1, "MOVE_TACKLE"], ...]},   # whole list, level 0 = on evolution
     "egg":       {"sBulbasaurEggMoveLearnset": ["MOVE_CHARM", ...]},          # whole list
     "teachable": {"BULBASAUR": {"add": ["MOVE_X"], "remove": ["MOVE_Y"]}},   # all_learnables.json key
     "abilities": {"SPECIES_MASQUERAIN": ["ABILITY_WATER_BUBBLE", "ABILITY_WATER_BUBBLE", "ABILITY_UNNERVE"]},
     "stats": {"SPECIES_LEDIAN": [80, 85, 80, 35, 110, 110]}}    # HP, Atk, Def, SpA, SpD, Spe

Lists are keyed by the learnset array, because forms can share one (Mega Venusaur uses Venusaur's).
`jade.py movepools apply` writes them into src/data/pokemon/level_up_learnsets/gen_6.h, egg_moves.h and
all_learnables.json (the build makes teachable_learnsets.h from that, keeping only this game's TMs and tutors),
and the abilities (slot 1, slot 2, hidden; G6-c) and base stats into the species' entries in
species_info/gen_N_families.h. An entry whose abilities or stats were set here and are no longer in the file
goes back to the vanilla lines.
Applying is idempotent: an edited array is replaced by its list, everything else is left alone.
"""

from __future__ import annotations

import hashlib
import json
import re
import subprocess
import threading
import webbrowser
from functools import lru_cache
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

import availability as av

ROOT = av.ROOT
PAGE = Path(__file__).resolve().parent / "movepool" / "index.html"
MOVEPOOLS = ROOT / "jade" / "input" / "movepools.json"
GAMEDATA = ROOT / "jade" / "data" / "gamedata.json"
POKEMON = ROOT / "src" / "data" / "pokemon"
LEVELUP_DIR = POKEMON / "level_up_learnsets"
MOVES_H = ROOT / "include" / "constants" / "moves.h"
# Moves that fail for anyone else (src/battle_move_resolution.c: EFFECT_DARK_VOID, EFFECT_AURA_WHEEL,
# EFFECT_HYPERSPACE_FURY, EFFECT_FAIL_IF_NOT_ARG_TYPE). Every other move up to Gen 9 is implemented and animated
# in expansion 1.18.0; Z-moves and Max moves are left out of the page.
# "species": species (or, for Morpeko, all its forms by prefix) that can use it; "type": the type the user must have.
LOCKED = {
    "MOVE_DARK_VOID": {"text": "only Darkrai can use it", "species": ["SPECIES_DARKRAI"]},
    "MOVE_AURA_WHEEL": {"text": "only Morpeko can use it", "species": ["SPECIES_MORPEKO"]},
    "MOVE_HYPERSPACE_FURY": {"text": "only Hoopa Unbound can use it", "species": ["SPECIES_HOOPA_UNBOUND"]},
    "MOVE_BURN_UP": {"text": "only Fire types can use it", "type": "Fire"},
    "MOVE_DOUBLE_SHOCK": {"text": "only Electric types can use it", "type": "Electric"},
}
# Abilities that change one Pokémon's form or are built around it: on anyone else they do little or nothing.
_FORM = "it changes {}'s form: little or no effect on others"
ABILITY_LOCKED = {a: {"text": _FORM.format(n), "species": [f"SPECIES_{n.upper()}"]} for a, n in (
    ("ABILITY_DISGUISE", "Mimikyu"), ("ABILITY_ICE_FACE", "Eiscue"), ("ABILITY_SCHOOLING", "Wishiwashi"),
    ("ABILITY_ZEN_MODE", "Darmanitan"), ("ABILITY_STANCE_CHANGE", "Aegislash"), ("ABILITY_SHIELDS_DOWN", "Minior"),
    ("ABILITY_POWER_CONSTRUCT", "Zygarde"), ("ABILITY_GULP_MISSILE", "Cramorant"), ("ABILITY_HUNGER_SWITCH", "Morpeko"),
    ("ABILITY_ZERO_TO_HERO", "Palafin"), ("ABILITY_FORECAST", "Castform"), ("ABILITY_FLOWER_GIFT", "Cherrim"),
    ("ABILITY_BATTLE_BOND", "Greninja"), ("ABILITY_MULTITYPE", "Arceus"), ("ABILITY_RKS_SYSTEM", "Silvally"),
    ("ABILITY_COMMANDER", "Tatsugiri"), ("ABILITY_TERA_SHIFT", "Terapagos"))}
SPECIES_INFO = POKEMON / "species_info"
ABILITIES_DATA = ROOT / "src" / "data" / "abilities.h"
ABILITIES_H = ROOT / "include" / "constants" / "abilities.h"
# A species entry in species_info/gen_N_families.h, and its abilities: one line, or a P_UPDATED_ABILITIES #if/#else
# pair (GEN_LATEST takes the first branch).
SPECIES_BLOCK = re.compile(r"^    \[(SPECIES_\w+)\] =\n    \{\n.*?\n    \},\n", re.S | re.M)
ABILITY_FIELD = re.compile(r"^[ \t]*#if P_UPDATED_ABILITIES[^\n]*\n[ \t]*\.abilities = \{([^}]*)\},[^\n]*\n"
                           r"[ \t]*#else\n[ \t]*\.abilities = [^\n]*\n[ \t]*#endif[^\n]*\n"
                           r"|^[ \t]*\.abilities = \{([^}]*)\},[^\n]*\n"
                           r"|^[ \t]*\.abilities = (\w+),[^\n]*\n", re.M)    # a family's #define (Meowth, Eevee...)
ABILITY_DEFINE = re.compile(r"^[ \t]*#define (\w+) \{([^}]*)\}", re.M)
# Base stats, in the order movepools.json and gamedata.json list them, and their species_info fields.
STATS = (("hp", "baseHP"), ("atk", "baseAttack"), ("def", "baseDefense"),
         ("spa", "baseSpAttack"), ("spd", "baseSpDefense"), ("spe", "baseSpeed"))
STAT_LINE = {f: re.compile(rf"^[ \t]*\.{f}\s*=\s*([^,\n]+),[^\n]*\n", re.M) for _k, f in STATS}
STAT_DEFINE = re.compile(r"^[ \t]*#define (\w+)[ \t]+([^\n]+?)\s*$", re.M)


def stat_value(expr: str, defines: dict[str, str]) -> int | None:
    """A base stat as species_info writes it, with P_UPDATED_STATS at its GEN_LATEST setting: 85,
    `P_UPDATED_STATS >= GEN_2 ? 109 : 85`, `P_UPDATED_STATS >= GEN_6 || P_UPDATED_STATS == GEN_1 ? 50 : 40`, or a
    name #defined as one of those. None when it is anything else."""
    expr = expr.strip()
    for _ in range(3):
        if expr in defines:
            expr = defines[expr].strip()
    expr = expr.removeprefix("(").removesuffix(")") if expr.startswith("(") and expr.endswith(")") else expr
    if expr.isdigit():
        return int(expr)
    m = re.fullmatch(r"(.+?)\?\s*(\d+)\s*:\s*(\d+)", expr)
    if not m:
        return None
    cond = re.sub(r"GEN_(\d+)", r"\1", m.group(1).replace("P_UPDATED_STATS", "99"))
    cond = cond.replace("||", " or ").replace("&&", " and ")
    if not re.fullmatch(r"[\d\s<>=!()]*(?:\b(?:or|and)\b[\d\s<>=!()]*)*", cond):
        return None
    return int(m.group(2)) if eval(cond, {"__builtins__": {}}) else int(m.group(3))
GEN6 = LEVELUP_DIR / "gen_6.h"
EGG = POKEMON / "egg_moves.h"
LEARNABLES = POKEMON / "all_learnables.json"
SPECIAL = POKEMON / "special_movesets.json"
TMS_HMS = ROOT / "include" / "constants" / "tms_hms.h"
VANILLA_TAG = av.VANILLA_TAG
SERVER_VERSION = 1
MARK = "// Project Jade (G6): jade/input/movepools.json"

LEVELUP_ARRAY = re.compile(r"(static const struct LevelUpMove (s\w+LevelUpLearnset)\[\] = \{)([^\n]*)(?:\n(.*?))??(\n\s*LEVEL_UP_END\s*\n\};)", re.S)
EGG_ARRAY = re.compile(r"(static const u16 (s\w+EggMoveLearnset)\[\] = \{)([^\n]*)(?:\n(.*?))??(\n\s*MOVE_UNAVAILABLE,\s*\n\};)", re.S)
LEVELUP_MOVE = re.compile(r"LEVEL_UP_MOVE\(\s*(\d+)\s*,\s*(MOVE_\w+)\s*\)")
SNAKIFY = re.compile(r"(?!^)([A-Z]+)")  # tools/learnset_helpers/make_teachables.py


class ApplyError(Exception):
    pass


# ------------------------------------------------------------------ reading the source
def parse_levelups(text: str) -> dict[str, list[list]]:
    return {m.group(2): [[int(lv), mv] for lv, mv in LEVELUP_MOVE.findall(m.group(4) or "")]
            for m in LEVELUP_ARRAY.finditer(text)}


def parse_eggs(text: str) -> dict[str, list[str]]:
    return {m.group(2): [mv for mv in re.findall(r"(MOVE_\w+)", m.group(4) or "") if mv != "MOVE_UNAVAILABLE"]
            for m in EGG_ARRAY.finditer(text)}


def git_show(path: Path) -> str:
    rel = path.relative_to(ROOT).as_posix()
    return subprocess.run(["git", "show", f"{VANILLA_TAG}:{rel}"], cwd=ROOT, capture_output=True, text=True,
                          encoding="utf-8", check=True).stdout


def gen_span(gs: list[int]) -> str:
    """[1, 2, 3, 6] -> "1-3, 6"."""
    gs = sorted(set(gs))
    out, start = [], gs[0]
    for a, b in zip(gs, gs[1:] + [None]):
        if b != a + 1:
            out.append(str(start) if start == a else f"{start}-{a}")
            start = b
    return ", ".join(out)


def teach_key(sym: str) -> str:
    """sVulpixAlolaTeachableLearnset -> VULPIX_ALOLA, the all_learnables.json key make_teachables.py uses."""
    return SNAKIFY.sub(r"_\1", sym.removeprefix("s").removesuffix("TeachableLearnset")).upper()


@lru_cache(maxsize=1)
def species_symbols() -> dict[str, dict[str, str]]:
    """SPECIES_X -> {"levelUp": sym, "teachable": sym, "egg": sym} from species_info/*.h.

    Some families (Unown, Arceus, Vivillon...) set the learnsets inside a #define'd macro, and
    their entries read `[SPECIES_X] = SOME_MACRO(...)`: those take the macro's fields."""
    fields = ("levelUp", "teachable", "eggMove")
    field_re = {f: re.compile(rf"\.{f}Learnset\s*=\s*(s\w+)") for f in fields}
    key = lambda f: "egg" if f == "eggMove" else f
    out: dict[str, dict[str, str]] = {}
    for h in sorted((POKEMON / "species_info").glob("*.h")):
        text = av._read(h)
        macros: dict[str, dict[str, str]] = {}
        spans = []
        for m in re.finditer(r"^#define\s+(\w+)\(", text, re.M):
            end = m.start()
            while True:
                nl = text.find("\n", end)
                if nl < 0 or not text[end:nl].rstrip().endswith("\\"):
                    end = len(text) if nl < 0 else nl
                    break
                end = nl + 1
            body = text[m.start():end]
            got = {key(f): r.search(body).group(1) for f, r in field_re.items() if r.search(body)}
            if got:
                macros[m.group(1)] = got
            spans.append((m.start(), end))
        inside = lambda pos: any(a <= pos < b for a, b in spans)
        marks = [(m.start(), "sp", m.group(1), m.group(2)) for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*(\w+)?", text)
                 if not inside(m.start())]
        for f, r in field_re.items():
            marks += [(m.start(), f, m.group(1), None) for m in r.finditer(text) if not inside(m.start())]
        current = None
        for _pos, kind, name, macro in sorted(marks):
            if kind == "sp":
                current = name
                for k, v in macros.get(macro, {}).items():
                    out.setdefault(current, {}).setdefault(k, v)
            elif current:
                out.setdefault(current, {})[key(kind)] = name   # an explicit field beats the macro's
    return out


def species_files() -> list[Path]:
    return sorted(SPECIES_INFO.glob("gen_*_families.h"))


def parse_species_abilities(text: str) -> dict[str, tuple[str, list[str]]]:
    """SPECIES_X -> (the abilities text in its entry, [slot 1, slot 2, hidden]) for entries written out in full
    (not the ones made by a macro, like Unown's). `.abilities = MEOWTH_ABILITIES` takes the first #define of it,
    the P_UPDATED_ABILITIES branch."""
    out, defines = {}, {}
    for d in ABILITY_DEFINE.finditer(text):
        defines.setdefault(d.group(1), d.group(2))
    for b in SPECIES_BLOCK.finditer(text):
        m = ABILITY_FIELD.search(b.group(0))
        body = m and (m.group(1) or m.group(2) or defines.get(m.group(3)))
        if body:
            out[b.group(1)] = (m.group(0), [a.strip() for a in body.split(",") if a.strip()])
    return out


def parse_species_stats(text: str) -> dict[str, dict[str, tuple[str, int]]]:
    """SPECIES_X -> {"hp": (its line, value), ...} for entries with all six lines. A value may be a number,
    `P_UPDATED_STATS >= GEN_n ? new : old` (GEN_LATEST: new) or a name #defined above (the first #define of it)."""
    defines = {}
    for d in STAT_DEFINE.finditer(text):
        defines.setdefault(d.group(1), d.group(2))

    def value(expr):
        return stat_value(expr, defines)

    out = {}
    for b in SPECIES_BLOCK.finditer(text):
        got = {}
        for k, f in STATS:
            lines = list(STAT_LINE[f].finditer(b.group(0)))
            v = value(lines[0].group(1)) if len(lines) == 1 else None
            if v is None:
                break
            got[k] = (lines[0].group(0), v)
        else:
            out[b.group(1)] = got
    return out


@lru_cache(maxsize=1)
def vanilla_species_texts() -> tuple[str, ...]:
    return tuple(git_show(f) for f in species_files())


@lru_cache(maxsize=1)
def vanilla_abilities() -> dict[str, tuple[str, list[str]]]:
    out = {}
    for t in vanilla_species_texts():
        out.update(parse_species_abilities(t))
    return out


@lru_cache(maxsize=1)
def vanilla_stats() -> dict[str, dict[str, tuple[str, int]]]:
    out = {}
    for t in vanilla_species_texts():
        out.update(parse_species_stats(t))
    return out


def ability_list(gd: dict) -> list[dict]:
    """Every real ability: constant, name, the game's short description, the generation it came in, and a lock
    note for the form-changing ones."""
    text = av._read(ABILITIES_DATA)
    desc = {}
    for m in re.finditer(r"^    \[(ABILITY_\w+)\] =\n    \{\n(.*?)\n    \},", text, re.S | re.M):
        # The first COMPOUND_STRING: some are inside an #if on a config (Plus, Illuminate), where the first is the newer.
        d = re.search(r"\.description\s*=.*?COMPOUND_STRING\(((?:\s*\"(?:[^\"\\]|\\.)*\")+)\s*\)", m.group(2), re.S)
        if d:
            desc[m.group(1)] = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', d.group(1))).replace("\\n", " ")
        elif ".description" in m.group(2):   # one string per config branch inside the parentheses (Ice Body)
            alts = re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(2).split(".description", 1)[1])
            desc[m.group(1)] = " / ".join(dict.fromkeys(alts)).replace("\\n", " ")
    ids = {a["const"]: a["id"] for a in gd["abilities"]}
    firsts = sorted(ids[c] for c in re.findall(r"^\s*(ABILITY_\w+)\s*=\s*ABILITIES_COUNT_GEN\d", av._read(ABILITIES_H), re.M)
                    if c in ids)
    return sorted(({"c": a["const"], "n": a["name"], "d": desc.get(a["const"], ""),
                    "g": 3 + sum(1 for f in firsts if a["id"] >= f),
                    **({"lock": ABILITY_LOCKED[a["const"]]} if a["const"] in ABILITY_LOCKED else {})}
                   for a in gd["abilities"] if a["id"] and a["name"] not in ("-------", "")), key=lambda a: a["n"])


def tm_moves() -> list[str]:
    return [f"MOVE_{m}" for m in re.findall(r"\bF\((\w+)\)", av._read(TMS_HMS))]


def dump_edits(edits: dict) -> str:
    """movepools.json with one move per line, so a diff shows what changed."""
    text = json.dumps(edits, indent=2, ensure_ascii=False)
    # [\n  31,\n  "MOVE_X"\n] -> [31, "MOVE_X"]
    text = re.sub(r'\[\s*(\d+),\s*("MOVE_\w+")\s*\]', r"[\1, \2]", text)
    text = re.sub(r'\[\s*("ABILITY_\w+"),\s*("ABILITY_\w+"),\s*("ABILITY_\w+")\s*\]', r"[\1, \2, \3]", text)
    text = re.sub(r'\[\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+)\s*\]', r"[\1, \2, \3, \4, \5, \6]", text)
    return text + "\n"


def load_edits(path: Path | None = None) -> dict:
    p = path or MOVEPOOLS
    if p.exists():
        d = json.loads(p.read_text(encoding="utf-8"))
    else:
        d = {}
    d.setdefault("version", 1)
    for k in ("levelUp", "egg", "teachable", "abilities", "stats"):
        d.setdefault(k, {})
    return d


def file_hash() -> str:
    return hashlib.sha1(MOVEPOOLS.read_bytes()).hexdigest() if MOVEPOOLS.exists() else ""


# ------------------------------------------------------------------ page data
def page_data() -> dict:
    gd = json.loads(GAMEDATA.read_text(encoding="utf-8"))
    moves = {m["id"]: m for m in gd["moves"]}
    mconst = {m["id"]: m["const"] for m in gd["moves"]}
    w = av.World(GAMEDATA)
    base, regional = av.pool(w)
    pool = base + regional
    syms = species_symbols()
    learnables = json.loads(LEARNABLES.read_text(encoding="utf-8"))
    oras_lv = parse_levelups(git_show(GEN6))
    oras_egg = parse_eggs(git_show(EGG))
    gens = {g: parse_levelups(av._read(LEVELUP_DIR / f"gen_{g}.h")) for g in range(1, 10)}
    tms = tm_moves()
    teach_all = {mconst[i] for s in gd["species"] for i in s.get("teachable", [])}
    special = json.loads(SPECIAL.read_text(encoding="utf-8"))
    prevo: dict[str, str] = {}
    for s in gd["species"]:
        for e in s.get("evolutions") or []:
            prevo.setdefault(e["target"], s["const"])
    by_const = {s["const"]: s for s in gd["species"]}
    vab = vanilla_abilities()
    vst = vanilla_stats()

    def cur_levelup(s):
        return [[lv, mconst[mv]] for lv, mv in s["levelUp"]]

    in_pool = {s["const"] for s in pool}
    evos_of: dict[str, list[str]] = {}
    for t, p in prevo.items():
        if t in in_pool and p in in_pool and t not in evos_of.setdefault(p, []):
            evos_of[p].append(t)
    species = []
    for s in pool:
        sy = syms.get(s["const"], {})
        lsym, tsym, esym = sy.get("levelUp"), sy.get("teachable"), sy.get("egg")
        tkey = teach_key(tsym) if tsym else None
        # move -> {"how": short text, "lv": level to suggest when it is dropped into the level-up list}
        how: dict[str, dict] = {}
        gen_lv: dict[str, dict[int, list[int]]] = {}
        for g, arrs in gens.items():
            for lv, mv in arrs.get(lsym, []):
                gens_at = gen_lv.setdefault(mv, {}).setdefault(lv, [])
                if g not in gens_at:
                    gens_at.append(g)
        for mv, by_lv in gen_lv.items():
            parts = [f"{'evo' if lv == 0 else 'Lv' + str(lv)} (Gen {gen_span(gs)})" for lv, gs in sorted(by_lv.items())]
            # Suggest the level of the newest generation at or after ORAS, else the latest older one.
            newest = sorted(((min((g for g in gs if g >= 6), default=g_old), lv)
                             for lv, gs in by_lv.items() for g_old in [max(gs)]), key=lambda t: (t[0] < 6, t[0]))
            how[mv] = {"how": ", ".join(parts), "lv": newest[0][1]}

        def note(mv, text, lv=None):
            e = how.setdefault(mv, {"how": text, "lv": lv})
            if text not in e["how"]:
                e["how"] += ", " + text
            if e.get("lv") is None:
                e["lv"] = lv

        for mv in oras_egg.get(esym, []):
            note(mv, "egg")
        p = prevo.get(s["const"])
        while p and p in by_const:
            ps = by_const[p]
            for lv, mv in ps["levelUp"]:
                note(mconst[mv], f"{ps['name']} {'evo' if lv == 0 else 'Lv' + str(lv)}", lv or None)
            for mv in ps.get("eggMoves", []):
                note(mconst[mv], f"{ps['name']} egg")
            p = prevo.get(p)
        for mv in learnables.get(tkey, []) if tkey else []:
            if mv not in how:
                note(mv, "TM/tutor in this game" if mv in tms or mv in teach_all else "other games (TM, tutor, event)")
        sharing = sorted(by_const[o]["name"] for o, x in syms.items()
                         if o != s["const"] and x.get("levelUp") == lsym and o in by_const)
        species.append({
            "const": s["const"], "name": s["name"], "dex": s["natDex"], "types": s["types"],
            "base": s["base"],
            # The three ability slots before any change here; None when they can't be changed here (set by a macro).
            "vanillaAbilities": vab[s["const"]][1] if s["const"] in vab else None,
            # Its vanilla base stats; None when they can't be changed here.
            "vanillaBase": {k: v[1] for k, v in vst[s["const"]].items()} if s["const"] in vst else None,
            "gameAbilities": s["abilities"],
            "form": next((f for f in ("isAlolanForm", "isGalarianForm", "isHisuianForm", "isPaldeanForm")
                          if f in s["flags"]), None),
            "levelSym": lsym, "eggSym": esym if esym and esym != "sNoneEggMoveLearnset" else None,
            "teachKey": tkey, "sharedWith": sharing[:8],
            "levelUp": cur_levelup(s),
            "teachable": [mconst[i] for i in s.get("teachable", [])],
            "egg": [mconst[i] for i in s.get("eggMoves", [])],
            "orasLevelUp": oras_lv.get(lsym, []), "orasEgg": oras_egg.get(esym, []),
            "learnable": how,
            "prevo": prevo.get(s["const"]) if prevo.get(s["const"]) in in_pool else None,
            "evos": evos_of.get(s["const"], []),
            "evoMoves": [dict(t) for t in dict.fromkeys(tuple({"move": mv, "into": by_const[t]["name"] if t in by_const else t}.items())
                         for mv, t in evo_moves(s, mconst))],
            # Newer generations' level-up lists, for "start from Gen N" (only those that differ from ORAS).
            "newer": {str(g): gens[g][lsym] for g in (7, 8, 9)
                      if lsym and gens[g].get(lsym) and gens[g][lsym] != oras_lv.get(lsym)},
            # The levels it is normally used at: from its pre-evolution's evolution level to its own.
            "evoLevel": evo_level(s),
            "fromLevel": next((e["param"] for e in (by_const.get(prevo.get(s["const"]), {}).get("evolutions") or [])
                               if e["target"] == s["const"] and e["method"] == "EVO_LEVEL" and e["param"]), None),
        })
    # Z-moves and Max moves come after the last real move; no Pokémon learns them.
    z_start = next((m["id"] for m in moves.values() if m["const"] == "MOVE_BREAKNECK_BLITZ"), 10 ** 6)
    # The generation a move came in: include/constants/moves.h starts each generation with
    # `MOVE_X = MOVES_COUNT_GEN<n-1>`.
    by_name = {m["const"]: m["id"] for m in moves.values()}
    firsts = sorted(by_name[c] for c in re.findall(r"^\s*(MOVE_\w+)\s*=\s*MOVES_COUNT_GEN\d", av._read(MOVES_H), re.M)
                    if c in by_name)
    gen_of = lambda i: 1 + sum(1 for f in firsts if i >= f)
    move_list = [{"c": m["const"], "n": m["name"], "t": m["type"].removeprefix("TYPE_").title(),
                  "k": m["category"].removeprefix("DAMAGE_CATEGORY_").title(), "p": m["power"],
                  "a": m["accuracy"], "pp": m["pp"], "g": gen_of(m["id"]),
                  **({"lock": LOCKED[m["const"]]} if m["const"] in LOCKED else {})}
                 for m in sorted(moves.values(), key=lambda m: m["name"])
                 if m["id"] and m["id"] < z_start and m["const"] not in ("MOVE_NONE", "MOVE_UNAVAILABLE", "MOVE_STRUGGLE")
                 and m["name"] not in ("-", "")]
    universal = [m for m in special.get("universalMoves", []) if m in teach_all]
    return {"serverVersion": SERVER_VERSION, "species": species, "moves": move_list,
            "teachMoves": sorted(teach_all | set(tms)), "tms": tms, "universal": universal,
            "milestones": milestones(), "abilities": ability_list(gd)}


def evo_level(s: dict) -> int | None:
    return min((e["param"] for e in s.get("evolutions") or [] if e["method"] == "EVO_LEVEL" and e["param"]), default=None)


# Gym leaders, Elite Four and Champion on Normal (the first block of each in trainers.party): their ace's level.
MILESTONES = [("Roxanne", "TRAINER_ROXANNE_1"), ("Brawly", "TRAINER_BRAWLY_1"), ("Wattson", "TRAINER_WATTSON_1"),
              ("Flannery", "TRAINER_FLANNERY_1"), ("Norman", "TRAINER_NORMAN_1"), ("Winona", "TRAINER_WINONA_1"),
              ("Tate & Liza", "TRAINER_TATE_AND_LIZA_1"), ("Juan", "TRAINER_JUAN_1"), ("Sidney", "TRAINER_SIDNEY"),
              ("Phoebe", "TRAINER_PHOEBE"), ("Glacia", "TRAINER_GLACIA"), ("Drake", "TRAINER_DRAKE"),
              ("Wallace", "TRAINER_WALLACE")]


def milestones() -> list[dict]:
    text = av._read(ROOT / "src" / "data" / "trainers.party")
    out = []
    for name, const in MILESTONES:
        m = re.search(rf"^=== {const} ===\n(.*?)(?=^=== )", text, re.S | re.M)
        levels = [int(x) for x in re.findall(r"^Level:\s*(\d+)", m.group(1), re.M)] if m else []
        if levels:
            out.append({"name": name, "lv": max(levels)})
    return out


def evo_moves(s: dict, mconst: dict) -> list[tuple[str, str]]:
    """(move, target) for each evolution of s that needs it to know a move (Girafarig: Twin Beam)."""
    out = []
    for e in s.get("evolutions") or []:
        for c in e.get("conditions") or []:
            if c and c[0] == "IF_KNOWS_MOVE" and c[1] in mconst:
                out.append((mconst[c[1]], e["target"]))
        if e.get("method") == "EVO_MOVE" and e.get("param") in mconst:
            out.append((mconst[e["param"]], e["target"]))
    return list(dict.fromkeys(out))


def evo_warnings(path: Path | None = None) -> list[str]:
    """Species whose edited level-up list drops the move they need to evolve."""
    edits = load_edits(path)
    gd = json.loads(GAMEDATA.read_text(encoding="utf-8"))
    mconst = {m["id"]: m["const"] for m in gd["moves"]}
    names = {x["const"]: x["name"] for x in gd["species"]}
    syms = species_symbols()
    out = []
    for s in gd["species"]:
        lst = edits["levelUp"].get(syms.get(s["const"], {}).get("levelUp"))
        if lst is None:
            continue
        for mv, t in evo_moves(s, mconst):
            if mv not in {m for _, m in lst}:
                out.append(f"{s['name']} evolves into {names.get(t, t)} only if it knows {mv}, "
                           f"and its level-up list no longer has it")
    return out


# ------------------------------------------------------------------ apply
def levelup_body(lst: list) -> str:
    rows = sorted(((int(lv), mv) for lv, mv in lst), key=lambda t: t[0])
    return "\n".join(f"    LEVEL_UP_MOVE({lv:2}, {mv})," for lv, mv in rows)


def egg_body(lst: list) -> str:
    return "\n".join(f"    {mv}," for mv in dict.fromkeys(lst))


def replace_arrays(text: str, pat: re.Pattern, edits: dict, body) -> tuple[str, list[str]]:
    missing = [sym for sym in edits if not re.search(rf"\b{sym}\[\]", text)]

    def sub(m):
        sym = m.group(2)
        if sym not in edits:
            return m.group(0)
        b = body(edits[sym])
        return f"{m.group(1)} {MARK}\n{b}{m.group(5)}" if b else f"{m.group(1)} {MARK}{m.group(5)}"

    return pat.sub(sub, text), missing


def check(edits: dict, known: set[str], abilities: set[str] = frozenset()) -> list[str]:
    problems = []
    for sp, slots in edits["abilities"].items():
        if len(slots) != 3 or slots[0] == "ABILITY_NONE":
            problems.append(f"{sp}: abilities must be [slot 1, slot 2, hidden] with slot 1 set, not {slots}")
        problems += [f"{sp}: unknown ability {a}" for a in slots if a not in abilities]
    for sp, st in edits["stats"].items():
        if len(st) != 6 or not all(isinstance(v, int) and 1 <= v <= 255 for v in st):
            problems.append(f"{sp}: stats must be six whole numbers from 1 to 255 (HP, Atk, Def, SpA, SpD, Spe), not {st}")
    for sym, lst in edits["levelUp"].items():
        for lv, mv in lst:
            if mv not in known:
                problems.append(f"{sym}: unknown move {mv}")
            if not 0 <= int(lv) <= 100:
                problems.append(f"{sym}: {mv} at level {lv}")
    for sym, lst in edits["egg"].items():
        problems += [f"{sym}: unknown move {mv}" for mv in lst if mv not in known]
    for key, ch in edits["teachable"].items():
        problems += [f"{key}: unknown move {mv}" for mv in ch.get("add", []) + ch.get("remove", []) if mv not in known]
    return problems


def run(apply: bool, path: Path | None = None) -> list[str]:
    """Writes (or with apply=False only reports) the files the edits change. Returns their paths."""
    edits = load_edits(path)
    gd = json.loads(GAMEDATA.read_text(encoding="utf-8"))
    problems = check(edits, {m["const"] for m in gd["moves"]}, {a["const"] for a in gd["abilities"]})
    gen6 = av._read(GEN6)
    new_gen6, miss1 = replace_arrays(gen6, LEVELUP_ARRAY, edits["levelUp"], levelup_body)
    egg = av._read(EGG)
    new_egg, miss2 = replace_arrays(egg, EGG_ARRAY, edits["egg"], egg_body)
    problems += [f"no array {s} in gen_6.h" for s in miss1] + [f"no array {s} in egg_moves.h" for s in miss2]
    raw = LEARNABLES.read_text(encoding="utf-8")
    learn = json.loads(raw)
    for key, ch in edits["teachable"].items():
        if key not in learn:
            problems.append(f"no {key} in all_learnables.json")
            continue
        have = set(learn[key]) | set(ch.get("add", []))
        have -= set(ch.get("remove", []))
        learn[key] = sorted(have)
    species_out, miss3, miss4 = apply_species(edits["abilities"], edits["stats"])
    problems += [f"{sp}: no species entry with its own abilities line in species_info" for sp in miss3]
    problems += [f"{sp}: no species entry with its own six base stat lines in species_info" for sp in miss4]
    if problems:
        raise ApplyError("\n  ".join(["movepools.json has problems:"] + problems))
    new_raw = json.dumps(learn, indent=2)
    changed = []
    for p, old, new in ((GEN6, gen6, new_gen6), (EGG, egg, new_egg), (LEARNABLES, raw, new_raw), *species_out):
        if old != new:
            changed.append(str(p.relative_to(ROOT)) if p.is_relative_to(ROOT) else str(p))
            if apply:
                p.write_text(new, encoding="utf-8", newline="\n")
    return changed


def _abilities_in(block: str, sp: str, edits: dict, found: set) -> str:
    m = ABILITY_FIELD.search(block)
    if not m or (sp not in edits and MARK not in m.group(0)):
        return block
    if sp in edits:
        found.add(sp)
        new = f"        .abilities = {{ {', '.join(edits[sp])} }}, {MARK}\n"
    elif sp in vanilla_abilities():
        new = vanilla_abilities()[sp][0]          # no longer changed: back to the vanilla text
    else:
        return block
    return block[:m.start()] + new + block[m.end():]


def _stats_in(block: str, sp: str, edits: dict, found: set) -> str:
    vanilla = vanilla_stats().get(sp)
    lines = {f: list(STAT_LINE[f].finditer(block)) for _k, f in STATS}
    if not vanilla or any(len(v) != 1 for v in lines.values()):
        return block
    if sp not in edits and not any(MARK in v[0].group(0) for v in lines.values()):
        return block
    if sp in edits:
        found.add(sp)
    want = dict(zip((k for k, _f in STATS), edits[sp])) if sp in edits else {k: v[1] for k, v in vanilla.items()}
    for k, f in STATS:
        m = STAT_LINE[f].search(block)
        old_line, old_v = vanilla[k]
        new = old_line if want[k] == old_v else f"        .{f:<13} = {want[k]}, {MARK} (was {old_v})\n"
        block = block[:m.start()] + new + block[m.end():]
    return block


def apply_species(abilities: dict, stats: dict) -> tuple[list[tuple[Path, str, str]], list[str], list[str]]:
    """[(file, old text, new text)] for every species_info file, and the species whose abilities or stats
    were not found."""
    found_ab, found_st, out = set(), set(), []
    for f in species_files():
        old = av._read(f)

        def block(b):
            text = _abilities_in(b.group(0), b.group(1), abilities, found_ab)
            return _stats_in(text, b.group(1), stats, found_st)

        out.append((f, old, SPECIES_BLOCK.sub(block, old)))
    return out, sorted(set(abilities) - found_ab), sorted(set(stats) - found_st)


# ------------------------------------------------------------------ server
class State:
    def __init__(self):
        self.lock = threading.Lock()
        self.data = page_data()
        import placer
        self.icons = placer.icon_paths()
        self.render_icon = placer.render_icon
        self.icon_cache: dict[str, bytes] = {}


def make_handler(state: State):
    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *_):
            pass

        def send(self, code: int, body: bytes, ctype: str):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "max-age=3600" if code == 200 and ctype == "image/png" else "no-store")
            self.end_headers()
            self.wfile.write(body)

        def send_json(self, obj):
            self.send(200, json.dumps(obj).encode("utf-8"), "application/json")

        def do_GET(self):
            path = self.path.split("?")[0]
            if path in ("/", "/index.html"):
                self.send(200, PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path.startswith("/icon/"):
                sp = path.removeprefix("/icon/").removesuffix(".png")
                if sp not in state.icons:
                    self.send(404, b"", "text/plain")
                    return
                if sp not in state.icon_cache:
                    state.icon_cache[sp] = state.render_icon(state.icons[sp])
                self.send(200, state.icon_cache[sp], "image/png")
            elif path == "/api/data":
                with state.lock:
                    self.send_json({**state.data, "edits": load_edits(), "fileHash": file_hash()})
            else:
                self.send(404, b"not found", "text/plain")

        def do_POST(self):
            if self.path != "/api/save":
                self.send(404, b"not found", "text/plain")
                return
            if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                self.send(415, b"json only", "text/plain")
                return
            length = int(self.headers.get("Content-Length", "0"))
            edits = json.loads(self.rfile.read(length) or b"{}")
            if not isinstance(edits, dict):
                self.send(400, b"bad body", "text/plain")
                return
            edits["version"] = 1
            with state.lock:
                # A page loaded before someone else changed the file (by hand, by Claude, another tab) can't save.
                if self.headers.get("X-Movepools-Base") != file_hash():
                    self.send(409, json.dumps({"conflict": True}).encode(), "application/json")
                    return
                MOVEPOOLS.parent.mkdir(parents=True, exist_ok=True)
                MOVEPOOLS.write_text(dump_edits(edits), encoding="utf-8", newline="\n")
                self.send_json({"fileHash": file_hash()})

    return Handler


def serve(port: int = 8766, open_browser: bool = True, file: str | None = None):
    global MOVEPOOLS
    if file:
        MOVEPOOLS = Path(file).resolve()
    print("Loading game data...")
    state = State()
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(state))
    url = f"http://127.0.0.1:{port}/"
    print(f"Movepool tool at {url}  (saves to {MOVEPOOLS}; Ctrl+C to stop)", flush=True)
    if open_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()

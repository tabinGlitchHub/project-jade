"""Goal 5 team editor: a local web page to build trainer teams per difficulty tier, and the step that writes them.

`py jade/tools/jade.py trainers` serves jade/tools/teams/index.html on 127.0.0.1. The page lists the trainers by
group (Elite Four, gym leaders, rivals, Team Aqua and Magma, strong trainers, the rest), shows each one's team for
Easy, Normal, Hard and Radical, and edits it down to each Pokémon's species, level, moves, ability, item, nature,
IVs and EVs. Choices are kept in jade/input/trainers.json:

    {"version": 1,
     "teams": {"TRAINER_ROXANNE_1": {"Hard": {"items": ["ITEM_SUPER_POTION"], "double": false,
                                              "mons": [{"species": "SPECIES_GEODUDE", "level": 14, ...}]}}}}

A team in the file replaces the trainer's block for that tier. `jade.py trainers apply` writes it into
src/data/trainers.party, with a comment holding the block it replaced ("automatic" when the tier had none,
so the trainer played its Normal team with the tier's boost). A team taken out of the file goes back to
that block, or is removed again. Applying is idempotent.
"""

from __future__ import annotations

import hashlib
import io
import json
import re
import sys
import threading
import time
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

import availability as av
import jade as J

ROOT = J.ROOT
PAGE = Path(__file__).resolve().parent / "teams" / "index.html"
TEAMS = ROOT / "jade" / "input" / "trainers.json"
PARTY = J.PARTY_FILE
GAMEDATA = J.DATA_JSON
TIERS = ("Easy", "Normal", "Hard", "Radical")
STAT_KEYS = ("hp", "atk", "def", "spa", "spd", "spe")       # Showdown order, as in the .party file
STAT_LABELS = ("HP", "Atk", "Def", "SpA", "SpD", "Spe")
MARK = "/* Project Jade (G5): written from jade/input/trainers.json by `jade.py trainers apply`."
AUTO = "Before: automatic (the Normal team with the tier's boost)"
HEAD = re.compile(r"^=== (\S+) ===[ \t]*$", re.M)
NATURES = [  # name, raised, lowered (None: neutral)
    ("Hardy", None, None), ("Lonely", "atk", "def"), ("Brave", "atk", "spe"), ("Adamant", "atk", "spa"),
    ("Naughty", "atk", "spd"), ("Bold", "def", "atk"), ("Docile", None, None), ("Relaxed", "def", "spe"),
    ("Impish", "def", "spa"), ("Lax", "def", "spd"), ("Timid", "spe", "atk"), ("Hasty", "spe", "def"),
    ("Serious", None, None), ("Jolly", "spe", "spa"), ("Naive", "spe", "spd"), ("Modest", "spa", "atk"),
    ("Mild", "spa", "def"), ("Quiet", "spa", "spe"), ("Bashful", None, None), ("Rash", "spa", "spd"),
    ("Calm", "spd", "atk"), ("Gentle", "spd", "def"), ("Sassy", "spd", "spe"), ("Careful", "spd", "spa"),
    ("Quirky", None, None)]
KNOWN_ATTRS = {"Level", "IVs", "EVs", "Ability", "Nature", "Shiny"}
SERVER_VERSION = 1


class ApplyError(Exception):
    pass


# ------------------------------------------------------------------ the .party file
class Block:
    """One `=== TRAINER_X ===` block of trainers.party: where it is, its tier, and what the page wrote."""

    def __init__(self, tid: str, start: int, end: int, text: str):
        self.tid, self.start, self.end, self.text = tid, start, end, text
        dm = re.search(r"^Difficulty:\s*(\S+)", J.strip_comments(text), re.M)
        self.tier = dm.group(1).capitalize() if dm else "Normal"
        self.marked = MARK in text
        self.orig: str | None = text            # the block before the page's team; None = automatic
        if self.marked:
            body = text.split(MARK, 1)[1].split("\n*/", 1)[0]
            if AUTO in body:
                self.orig = None
            else:
                lines = body.split("Before:\n", 1)[1].split("\n")
                self.orig = "\n".join(l[4:] if l.startswith("    ") else l.lstrip() for l in lines).strip("\n") + "\n"


def party_blocks(text: str) -> list[Block]:
    marks = list(HEAD.finditer(text))
    return [Block(m.group(1), m.start(), (marks[i + 1].start() if i + 1 < len(marks) else len(text)),
                  text[m.start():(marks[i + 1].start() if i + 1 < len(marks) else len(text))])
            for i, m in enumerate(marks)]


def team_from_block(gd: J.GameData, text: str) -> dict:
    """A block's header items/double battle and its Pokémon as the page's dicts."""
    t = J.parse_party(text)[0]
    items = [i for i in (gd.item(x.strip()) for x in t.header.get("Items", "").split("/") if x.strip()) if i]
    kind = t.header.get("Battle Type", "").strip().lower()
    double = t.header.get("Double Battle", "No").strip().lower() == "yes" or kind in ("double", "doubles")
    team = {"items": [i["const"] for i in items], "double": double, "mons": [mon_dict(gd, m) for m in t.mons]}
    if kind in ("triple", "triples"): # goal 28 (G28-d)
        team["triple"] = True
    return team


def mon_dict(gd: J.GameData, m: J.Mon) -> dict:
    sp = gd.spec(m.species)
    ivs = J.parse_stat_spread(m.attrs.get("IVs", ""))
    evs = J.parse_stat_spread(m.attrs.get("EVs", ""))
    ab = m.attrs.get("Ability")
    abc = gd.resolve(J.to_const("ABILITY", ab)) if ab else ""
    item = gd.item(m.item) if m.item else None
    nat = (m.attrs.get("Nature") or "").replace("NATURE_", "").capitalize()
    moves = []
    for x in m.moves:
        mv = gd.move(x)
        moves.append(mv["const"] if mv else J.to_const("MOVE", x))
    out = {"species": sp["const"] if sp else J.species_const(m.species),
           "level": m.level or 100,
           "item": item["const"] if item else "",
           "ability": abc if abc in gd.abilities else "",
           "nature": nat if any(n[0] == nat for n in NATURES) else "",
           "ivs": [ivs.get(k, 31) for k in STAT_KEYS],
           "evs": [evs.get(k, 0) for k in STAT_KEYS] if evs else None,
           "moves": moves,
           "gender": m.gender or "", "nickname": m.nickname or "",
           "shiny": (m.attrs.get("Shiny", "No").strip().lower() == "yes")}
    extra = {k: v for k, v in m.attrs.items() if k not in KNOWN_ATTRS}
    if extra:
        out["extra"] = extra
    return out


def _name(table: dict, by_name, const: str) -> str:
    """The display name when it reads back as the same constant, else the constant."""
    e = table.get(const)
    if e and e["name"]:
        hit = by_name(e["name"])
        if hit and hit["const"] == const:
            return e["name"]
    return const


def mon_text(gd: J.GameData, m: dict) -> str:
    sp = _name(gd.species_by_const, gd.spec, m["species"])
    first = f"{m['nickname']} ({sp})" if m.get("nickname") else sp
    if m.get("gender") in ("M", "F"):
        first += f" ({m['gender']})"
    if m.get("item"):
        first += f" @ {_name(gd.items, gd.item, m['item'])}"
    lines = [first, f"Level: {int(m['level'])}"]
    if m.get("ability"):
        a = gd.abilities.get(m["ability"])
        lines.append(f"Ability: {a['name'] if a and gd.resolve(J.to_const('ABILITY', a['name'])) == m['ability'] else m['ability']}")
    lines.append("IVs: " + " / ".join(f"{v} {l}" for v, l in zip(m["ivs"], STAT_LABELS)))
    if m.get("evs") and any(m["evs"]):
        lines.append("EVs: " + " / ".join(f"{v} {l}" for v, l in zip(m["evs"], STAT_LABELS) if v))
    if m.get("shiny"):
        lines.append("Shiny: Yes")
    for k, v in (m.get("extra") or {}).items():
        lines.append(f"{k}: {v}")
    if m.get("nature"):
        lines.append(f"{m['nature']} Nature")
    lines += [f"- {_name(gd.move_by_const, gd.move, mv)}" for mv in m["moves"]]
    return "\n".join(lines)


def render_block(gd: J.GameData, tid: str, tier: str, team: dict, normal_header: dict[str, str],
                 orig: str | None) -> str:
    header = dict(normal_header)
    header.pop("Difficulty", None)
    if team.get("items"):
        header["Items"] = " / ".join(_name(gd.items, gd.item, i) for i in team["items"])
    else:
        header.pop("Items", None)
    header.pop("Battle Type", None)
    header.pop("Double Battle", None)
    if team.get("triple"): # goal 28 (G28-d): a triple battle
        header["Battle Type"] = "Triples"
    else:
        header["Double Battle"] = "Yes" if team.get("double") else "No"
    if tier != "Normal":
        header["Difficulty"] = tier
    head = J.render_trainer(tid, header, "x").rsplit("\n\nx", 1)[0]
    if orig is None:
        before = "   " + AUTO
    else:
        safe = orig.replace("*/", "* /").rstrip("\n").split("\n")
        before = "   Before:\n" + "\n".join(("    " + l) if l.strip() else "" for l in safe)
    mons = "\n\n".join(mon_text(gd, m) for m in team["mons"])
    return f"{head}\n\n{MARK}\n{before}\n*/\n\n{mons}\n"


# ------------------------------------------------------------------ edits file
def load_edits(path: Path | None = None) -> dict:
    p = path or TEAMS
    d = json.loads(p.read_text(encoding="utf-8")) if p.exists() else {}
    d.setdefault("version", 1)
    d.setdefault("teams", {})
    return d


def dump_edits(edits: dict) -> str:
    """trainers.json with one Pokémon per line, so a diff shows what changed."""
    out = {"version": 1, "teams": {}}
    for tid in sorted(edits.get("teams", {})):
        tiers = {t: edits["teams"][tid][t] for t in TIERS if t in edits["teams"][tid]}
        if tiers:
            out["teams"][tid] = tiers
    text = json.dumps(out, indent=2, ensure_ascii=False)
    # A Pokémon dict on one line.
    def one_line(m: re.Match) -> str:
        return json.dumps(json.loads(m.group(0)), ensure_ascii=False)
    text = re.sub(r'\{\s*"species":.*?\n\s*\}(?=,?\n)', one_line, text, flags=re.S)
    return text + "\n"


def file_hash() -> str:
    return hashlib.sha1(TEAMS.read_bytes()).hexdigest() if TEAMS.exists() else ""


def check(gd: J.GameData, edits: dict, normal_tids: set[str]) -> list[str]:
    problems = []
    for tid, tiers in edits.get("teams", {}).items():
        if tid not in normal_tids:
            problems.append(f"{tid}: not a trainer in trainers.party")
            continue
        for tier, team in tiers.items():
            where = f"{tid} [{tier}]"
            if tier not in TIERS:
                problems.append(f"{where}: unknown tier")
                continue
            mons = team.get("mons", [])
            if not 1 <= len(mons) <= 6:
                problems.append(f"{where}: {len(mons)} Pokémon (1 to 6)")
            if team.get("double") and len(mons) < 2:
                problems.append(f"{where}: a double battle needs 2 Pokémon")
            if team.get("triple") and len(mons) < 3:
                problems.append(f"{where}: a triple battle needs 3 Pokémon")
            if team.get("triple") and team.get("double"):
                problems.append(f"{where}: both double and triple")
            for i in team.get("items", []):
                if i not in gd.items:
                    problems.append(f"{where}: unknown item {i}")
            for n, m in enumerate(mons, 1):
                w = f"{where} #{n}"
                sp = gd.species_by_const.get(m.get("species", ""))
                if not sp:
                    problems.append(f"{w}: unknown species {m.get('species')}")
                    continue
                if not 1 <= int(m.get("level", 0)) <= 100:
                    problems.append(f"{w}: level {m.get('level')} (1 to 100)")
                if m.get("ability") and m["ability"] not in sp["abilities"]:
                    problems.append(f"{w}: {sp['name']} can't have {m['ability']} (the game would refuse it)")
                if m.get("item") and m["item"] not in gd.items:
                    problems.append(f"{w}: unknown item {m['item']}")
                if len(m.get("moves", [])) > 4:
                    problems.append(f"{w}: more than 4 moves")
                for mv in m.get("moves", []):
                    if mv not in gd.move_by_const:
                        problems.append(f"{w}: unknown move {mv}")
                if len(m.get("ivs", [])) != 6 or not all(0 <= int(v) <= 31 for v in m["ivs"]):
                    problems.append(f"{w}: IVs must be six numbers 0 to 31")
                if m.get("evs") is not None and (len(m["evs"]) != 6 or not all(0 <= int(v) <= 252 for v in m["evs"])):
                    problems.append(f"{w}: EVs must be six numbers 0 to 252")
                if m.get("nature") and not any(x[0] == m["nature"] for x in NATURES):
                    problems.append(f"{w}: unknown nature {m['nature']}")
    return problems


def run(apply: bool, path: Path | None = None) -> list[str]:
    """Writes (or with apply=False only reports) trainers.party. Returns the trainer/tier blocks it changes."""
    gd = J.GameData()
    edits = load_edits(path)
    text = PARTY.read_text(encoding="utf-8")
    blocks = party_blocks(text)
    normals = {b.tid: b for b in blocks if b.tier == "Normal"}
    import ability_fix   # an ability the species lost: the best legal one instead (user, 2026-12-24)
    ability_fix.fix_edits(gd, edits)
    problems = check(gd, edits, set(normals))
    if problems:
        raise ApplyError("\n  ".join(["trainers.json has problems:"] + problems))
    want = {(tid, tier): team for tid, tiers in edits["teams"].items() for tier, team in tiers.items()}

    def header(tid: str) -> dict[str, str]:
        n = normals[tid]
        return J.parse_party(n.orig if n.marked and n.orig else n.text)[0].header

    last = {b.tid: b for b in blocks}
    have = {(b.tid, b.tier) for b in blocks}
    out = [text[:blocks[0].start]] if blocks else [text]
    changed: list[str] = []
    for b in blocks:
        key = (b.tid, b.tier)
        if key in want:   # the page's team
            new = render_block(gd, b.tid, b.tier, want[key], header(b.tid), b.orig) + "\n"
        elif b.marked:    # taken out of trainers.json: back to the block it replaced, or none
            new = (b.orig + "\n") if b.orig is not None else ""
        else:
            new = b.text
        if new != b.text:
            changed.append(f"{b.tid} [{b.tier}]")
        out.append(new)
        if last[b.tid] is b:  # tiers with no block yet go after the trainer's last block
            for tier in TIERS:
                if (b.tid, tier) in want and (b.tid, tier) not in have:
                    if not "".join(out[-2:]).endswith("\n\n"):
                        out.append("\n")
                    out.append(render_block(gd, b.tid, tier, want[(b.tid, tier)], header(b.tid), None) + "\n")
                    changed.append(f"{b.tid} [{tier}] (new)")
    new_text = "".join(out)
    if apply and new_text != text:
        PARTY.write_text(new_text, encoding="utf-8", newline="\n")
    return changed


# ------------------------------------------------------------------ page data
def _blocks_of(path: Path, prefix: str) -> dict[str, str]:
    text = av._read(path)
    return {m.group(1): m.group(2) for m in re.finditer(
        rf"^    \[({prefix}_\w+)\] =\n    \{{\n(.*?)\n    \}},", text, re.S | re.M)}


def _desc(body: str, strings: dict[str, str]) -> str:
    d = re.search(r"\.description\s*=\s*COMPOUND_STRING\(((?:\s*\"(?:[^\"\\]|\\.)*\")+)\s*\)", body, re.S)
    if d:
        s = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', d.group(1)))
    else:
        r = re.search(r"\.description\s*=\s*(s\w+)", body)
        s = strings.get(r.group(1), "") if r else ""
    return re.sub(r"\s+", " ", s.replace("-\\n", "-").replace("\\n", " ")).strip()


def item_info() -> dict[str, dict]:
    path = ROOT / "src" / "data" / "items.h"
    strings = {m.group(1): "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(2)))
               for m in re.finditer(r"static const u8 (s\w+)\[\]\s*=\s*_\(((?:\s*\"(?:[^\"\\]|\\.)*\")+)\s*\);", av._read(path))}
    out = {}
    for c, body in _blocks_of(path, "ITEM").items():
        he = re.search(r"\.holdEffect\s*=\s*(HOLD_EFFECT_\w+)", body)
        pk = re.search(r"\.pocket\s*=\s*(POCKET_\w+)", body)
        out[c] = {"hold": bool(he and he.group(1) != "HOLD_EFFECT_NONE"),
                  "pocket": pk.group(1) if pk else "",
                  "battle": bool(re.search(r"\.battleUsage\s*=\s*EFFECT_ITEM_\w+", body)),
                  "d": _desc(body, strings)}
    return out


def move_descs() -> dict[str, str]:
    return {c: _desc(body, {}) for c, body in _blocks_of(ROOT / "src" / "data" / "moves_info.h", "MOVE").items()}


def pic_paths() -> dict[str, Path]:
    """TRAINER_PIC_X -> its front pic PNG (src/data/graphics/trainers.h)."""
    text = av._read(ROOT / "src" / "data" / "graphics" / "trainers.h")
    files = dict(re.findall(r"(gTrainerFrontPic_\w+)\[\]\s*=\s*INCGFX_U32\(\"([^\"]+)\"", text))
    out = {}
    for m in re.finditer(r"\[(TRAINER_PIC_\w+)\]\s*=\s*\{\s*\.frontPic\s*=\s*TRAINER_FRONT_PIC\((gTrainerFrontPic_\w+)", text):
        if m.group(2) in files:
            out[m.group(1)] = ROOT / files[m.group(2)]
    return out


def render_pic(path: Path) -> bytes:
    from PIL import Image
    img = Image.open(path)
    if img.mode == "P":
        img.info["transparency"] = 0
    buf = io.BytesIO()
    img.convert("RGBA").save(buf, "PNG")
    return buf.getvalue()


def pretty_map(name: str) -> str:
    parts = [re.sub(r"(?<=[a-z])(?=[A-Z0-9])|(?<=[0-9])(?=[A-Z][a-z])", " ", p) for p in name.split("_")]
    return " · ".join(parts)


def trainer_maps() -> dict[str, list[str]]:
    out: dict[str, list[str]] = {}
    for f in sorted((ROOT / "data" / "maps").glob("*/scripts.inc")):
        for tid in dict.fromkeys(re.findall(r"\b(TRAINER_\w+)\b", av._read(f))):
            out.setdefault(tid, []).append(pretty_map(f.parent.name))
    return out


def rematch_families() -> list[tuple[list[str], str]]:
    text = av._read(ROOT / "src" / "battle_setup.c")
    return [([t.strip() for t in m.group(1).split(",") if t.strip().startswith("TRAINER_")], m.group(2))
            for m in re.finditer(r"REMATCH\(((?:\s*TRAINER_\w+\s*,)+)\s*(MAP_\w+)\)", text)]


GROUPS = [
    ("e4", "Elite Four & Champion"), ("gym", "Gym leaders"), ("rival", "Rivals"),
    ("evil", "Team Aqua & Magma"), ("strong", "Strong trainers"), ("special", "Special"),
    ("other", "Everyone else")]
STARTERS = ("MUDKIP", "TREECKO", "TORCHIC")


def group_of(tid: str, cls: str) -> str:
    if cls in ("Elite Four", "Champion"):
        return "e4"
    if cls == "Leader":
        return "gym"
    if cls == "Rival" or re.match(r"TRAINER_(WALLY|BRENDAN|MAY)_", tid):
        return "rival"
    if cls in ("Aqua Leader", "Magma Leader", "Aqua Admin", "Magma Admin", "Team Aqua", "Team Magma"):
        return "evil"
    if cls in ("Cooltrainer", "Cooltrainer 2", "Expert", "Dragon Tamer", "Winstrate"):
        return "strong"
    if tid == "TRAINER_STEVEN" or cls in ("Interviewer", "Salon Maiden", "Pyramid King", "Pike Queen", "Palace Maven",
                                          "Factory Head", "Dome Ace", "Arena Tycoon", "Lorekeeper"):
        return "special"
    return "other"


def page_data() -> dict:
    gd = J.GameData()
    raw = json.loads(GAMEDATA.read_text(encoding="utf-8"))
    mconst = {m["id"]: m["const"] for m in raw["moves"]}
    known = {s["const"] for s in raw["species"]}
    tname = {t["const"]: t["name"] for t in raw["types"]}
    pre: dict[str, list[str]] = {}
    for s in raw["species"]:
        for e in s.get("evolutions", []):
            tgt = e["target"]                # a SPECIES_ constant in gamedata.json
            if tgt in known and s["const"] not in pre.setdefault(tgt, []):
                pre[tgt].append(s["const"])
    species = [{"c": s["const"], "n": s["name"], "t": s["types"],
                "b": [s["base"][k] for k in STAT_KEYS], "a": s["abilities"],
                "lu": [[lv, mconst[m]] for lv, m in s["levelUp"] if m in mconst],
                "tm": [mconst[m] for m in s["teachable"] if m in mconst],
                "egg": [mconst[m] for m in s["eggMoves"] if m in mconst],
                "pre": pre.get(s["const"], []), "gr": s["genderRatio"], "dex": s["natDex"]}
               for s in raw["species"] if s["id"]]
    md = move_descs()
    cat = {"DAMAGE_CATEGORY_PHYSICAL": "P", "DAMAGE_CATEGORY_SPECIAL": "S"}
    moves = [{"c": m["const"], "n": m["name"], "t": m["type"], "k": cat.get(m["category"], "O"),
              "p": m["power"], "a": m["accuracy"], "pp": m["pp"], "pr": m["priority"], "d": md.get(m["const"], "")}
             for m in raw["moves"] if m["id"] and m["name"] not in ("-", "")]
    ii = item_info()
    items = [{"c": i["const"], "n": i["name"], **ii.get(i["const"], {})}
             for i in raw["items"] if i["id"] and i["name"] not in ("????????", "")]
    import movepools as mp
    abilities = [{"c": a["c"], "n": a["n"], "d": a["d"]} for a in mp.ability_list(raw)]

    text = PARTY.read_text(encoding="utf-8")
    blocks = party_blocks(text)
    maps = trainer_maps()
    trainers: dict[str, dict] = {}
    for b in blocks:
        if b.tid == "TRAINER_NONE":
            continue
        t = trainers.get(b.tid)
        if t is None:
            if b.tier != "Normal":
                continue
            src = b.orig if b.marked and b.orig else b.text
            hdr = J.parse_party(src)[0].header
            t = trainers[b.tid] = {"name": hdr.get("Name", "").strip().title() or "—", "cls": hdr.get("Class", ""),
                                   "pic": J.to_const("TRAINER_PIC", hdr.get("Pic", "")), "maps": maps.get(b.tid, []),
                                   "orig": {}}
        t["orig"][b.tier] = team_from_block(gd, b.orig) if b.orig is not None else None
    for tid in list(trainers):
        if not trainers[tid]["orig"].get("Normal", {}) or not trainers[tid]["orig"]["Normal"]["mons"] \
                or "PLACEHOLDER" in tid:
            del trainers[tid]

    # Families: rematches (1st fight, rematch 1..4), the rival's three starter versions, everyone else alone.
    fams: dict[str, dict] = {}
    famof: dict[str, str] = {}
    for tids, mp_ in rematch_families():
        tids = [x for x in dict.fromkeys(tids) if x in trainers]
        if len(tids) > 1:
            fid = tids[0]
            # rm: how the rematches unlock (src/battle_setup.c, src/gym_leader_rematch.c); the page explains each.
            rm = "wally" if fid.startswith("TRAINER_WALLY_VR") else \
                 "gym" if trainers[fid]["cls"] == "Leader" else "route"
            fams[fid] = {"v": tids, "vl": ["1st"] + [f"Rematch {i}" for i in range(1, len(tids))],
                         "loc": pretty_map(mp_.removeprefix("MAP_").title().replace("_", "")), "rm": rm}
            for x in tids:
                famof[x] = fid
    for tid in trainers:
        m = re.match(r"(TRAINER_(?:BRENDAN|MAY)_\w+?)_(" + "|".join(STARTERS) + ")$", tid)
        if m and tid not in famof:
            fid = m.group(1)
            f = fams.setdefault(fid, {"v": [], "vl": []})
            f["v"].append(tid)
            f["vl"].append("You chose " + m.group(2).title())
            famof[tid] = fid
    for tid in trainers:
        if tid not in famof:
            fams[tid] = {"v": [tid], "vl": [""]}
            famof[tid] = tid
    for fid, f in fams.items():
        if f["v"][0].startswith(("TRAINER_BRENDAN", "TRAINER_MAY")) and f["vl"][0].startswith("You chose"):
            order = sorted(range(len(f["v"])), key=lambda i: STARTERS.index(f["vl"][i].split()[-1].upper()))
            f["v"], f["vl"] = [f["v"][i] for i in order], [f["vl"][i] for i in order]
        t0 = trainers[f["v"][0]]
        f["name"], f["cls"], f["pic"] = t0["name"], t0["cls"], t0["pic"]
        f["maps"] = list(dict.fromkeys(m for v in f["v"] for m in trainers[v]["maps"]))
        if "loc" not in f:
            f["loc"] = f["maps"][0] if f["maps"] else ""
        if fid.startswith(("TRAINER_BRENDAN", "TRAINER_MAY")) and not f["loc"]:
            f["loc"] = pretty_map(re.sub(r"TRAINER_(BRENDAN|MAY)_", "", fid).title().replace("_", ""))
        f["g"] = group_of(f["v"][0], f["cls"])
        f["ace"] = max(m["level"] for m in trainers[f["v"][0]]["orig"]["Normal"]["mons"])
        for v in f["v"]:
            trainers[v]["fam"] = fid
    # Gym leaders' first fights set the Hard level cap (src/jade_difficulty.c sLevelCaps).
    caps = re.findall(r"\{FLAG_BADGE0(\d)_GET,\s*(TRAINER_\w+),\s*(\d+)\}", av._read(ROOT / "src" / "jade_difficulty.c"))
    rb = re.search(r"#define\s+OW_REMATCH_BADGE_COUNT\s+(\d+)", av._read(ROOT / "include" / "config" / "overworld.h"))
    return {"species": species, "moves": moves, "items": items, "abilities": abilities,
            "natures": NATURES, "types": tname, "groups": GROUPS, "trainers": trainers, "families": fams,
            "caps": [{"badge": int(b), "tid": t, "radical": int(c)} for b, t, c in caps],
            "rematchBadges": int(rb.group(1)) if rb else 5,
            "serverVersion": SERVER_VERSION}


def parse_paste(gd: J.GameData, text: str) -> dict:
    """A Showdown paste as the page's team (for the page's Import box)."""
    ts = J.parse_party(text, default_tid="TRAINER_PASTE")
    mons, issues = [], []
    for t in ts:
        for i, m in enumerate(t.mons, 1):
            if not gd.spec(m.species):
                issues.append(f"#{i}: unknown species '{m.species}'")
                continue
            if m.level is None:
                m.attrs["Level"] = "50"
                issues.append(f"#{i} {m.species}: no Level line, set to 50")
            d = mon_dict(gd, m)
            for x in d["moves"]:
                if x not in gd.move_by_const:
                    issues.append(f"#{i} {m.species}: unknown move {x}, dropped")
            d["moves"] = [x for x in d["moves"] if x in gd.move_by_const][:4]
            if "IVs" not in m.attrs:
                d["ivs"] = [31] * 6
            mons.append(d)
    return {"mons": mons[:6], "issues": issues + ([f"{len(mons)} Pokémon: only the first 6 kept"] if len(mons) > 6 else [])}


# ------------------------------------------------------------------ server
class State:
    def __init__(self):
        self.lock = threading.Lock()
        self.gd = J.GameData()
        self.data = page_data()
        import placer
        self.icons = placer.icon_paths()
        self.render_icon = placer.render_icon
        self.pics = pic_paths()
        self.cache: dict[str, bytes] = {}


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

        def png(self, key: str, path: Path | None, render):
            if path is None:
                self.send(404, b"", "text/plain")
                return
            if key not in state.cache:
                state.cache[key] = render(path)
            self.send(200, state.cache[key], "image/png")

        def do_GET(self):
            path = self.path.split("?")[0]
            if path in ("/", "/index.html"):
                self.send(200, PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path.startswith("/icon/"):
                sp = path.removeprefix("/icon/").removesuffix(".png")
                self.png("i" + sp, state.icons.get(sp), state.render_icon)
            elif path.startswith("/pic/"):
                pic = path.removeprefix("/pic/").removesuffix(".png")
                self.png("p" + pic, state.pics.get(pic), render_pic)
            elif path == "/api/data":
                with state.lock:
                    self.send_json({**state.data, "edits": load_edits(), "fileHash": file_hash()})
            else:
                self.send(404, b"not found", "text/plain")

        def read_json(self):
            if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                self.send(415, b"json only", "text/plain")
                return None
            length = int(self.headers.get("Content-Length", "0"))
            return json.loads(self.rfile.read(length) or b"{}")

        def do_POST(self):
            if self.path == "/api/parse":
                body = self.read_json()
                if body is not None:
                    self.send_json(parse_paste(state.gd, str(body.get("text", ""))))
                return
            if self.path == "/api/export":
                body = self.read_json()
                if body is not None:
                    self.send_json({"text": "\n\n".join(mon_text(state.gd, m) for m in body.get("mons", []))})
                return
            if self.path == "/api/clipboard":
                body = self.read_json()
                if body is not None:
                    self.send_json({"ok": set_clipboard(str(body.get("text", "")))})
                return
            if self.path != "/api/save":
                self.send(404, b"not found", "text/plain")
                return
            edits = self.read_json()
            if edits is None:
                return
            if not isinstance(edits, dict) or not isinstance(edits.get("teams"), dict):
                self.send(400, b"bad body", "text/plain")
                return
            with state.lock:
                # A page loaded before someone else changed the file (by hand, by Claude, another tab) can't save.
                if self.headers.get("X-Teams-Base") != file_hash():
                    self.send(409, json.dumps({"conflict": True}).encode(), "application/json")
                    return
                TEAMS.parent.mkdir(parents=True, exist_ok=True)
                TEAMS.write_text(dump_edits(edits), encoding="utf-8", newline="\n")
                self.send_json({"fileHash": file_hash()})

    return Handler


def set_clipboard(text: str) -> bool:
    """Puts text on the Windows clipboard from the server side. Some browsers (seen in Vivaldi 8.2) never let
    the page write it, not even with a selection and Ctrl+C, so the page's Copy button asks the server first."""
    if sys.platform != "win32":
        return False
    import ctypes
    from ctypes import wintypes
    u32, k32 = ctypes.WinDLL("user32", use_last_error=True), ctypes.WinDLL("kernel32", use_last_error=True)
    u32.OpenClipboard.argtypes = [wintypes.HWND]
    u32.SetClipboardData.argtypes = [wintypes.UINT, wintypes.HANDLE]
    u32.SetClipboardData.restype = wintypes.HANDLE
    k32.GlobalAlloc.argtypes = [wintypes.UINT, ctypes.c_size_t]
    k32.GlobalAlloc.restype = wintypes.HGLOBAL
    k32.GlobalLock.argtypes = [wintypes.HGLOBAL]
    k32.GlobalLock.restype = wintypes.LPVOID
    k32.GlobalUnlock.argtypes = [wintypes.HGLOBAL]
    k32.GlobalFree.argtypes = [wintypes.HGLOBAL]
    CF_UNICODETEXT, GMEM_MOVEABLE = 13, 0x0002
    data = (text.replace("\r\n", "\n").replace("\n", "\r\n") + "\0").encode("utf-16-le")
    for _ in range(10):                      # another program may hold the clipboard for a moment
        if u32.OpenClipboard(None):
            break
        time.sleep(0.05)
    else:
        return False
    try:
        u32.EmptyClipboard()
        h = k32.GlobalAlloc(GMEM_MOVEABLE, len(data))
        if not h:
            return False
        p = k32.GlobalLock(h)
        ctypes.memmove(p, data, len(data))
        k32.GlobalUnlock(h)
        if not u32.SetClipboardData(CF_UNICODETEXT, h):
            k32.GlobalFree(h)                # the clipboard owns it only on success
            return False
        return True
    finally:
        u32.CloseClipboard()


def serve(port: int = 8767, open_browser: bool = True, file: str | None = None):
    global TEAMS
    if file:
        TEAMS = Path(file).resolve()
    print("Loading game data...")
    state = State()
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(state))
    url = f"http://127.0.0.1:{port}/"
    print(f"Team editor at {url}  (saves to {TEAMS}; Ctrl+C to stop)", flush=True)
    if open_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()

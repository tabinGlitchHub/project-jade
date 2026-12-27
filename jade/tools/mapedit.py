"""Goal 25: the map editor, a local web page to redraw, lengthen and add overworld maps.

`py jade/tools/jade.py mapedit` serves jade/tools/mapedit/index.html on 127.0.0.1:8774. Each edited map is a draft in
jade/input/maps/<MAP_ID>.json; nothing in the game changes until "Put into the game", which first lists what it will
do (plan) and keeps a copy of every file it writes in out/map_backups/ (undo).

Lengthening a map inserts rows or columns anywhere in it (draft "ops"). Everything past the new part has to follow, so
plan() also moves: the map's objects, warps, triggers and signs; the coordinates in its scripts and in warps to it from
any script; the neighbours' connection offsets, on both sides; heal locations; the placer's and quests page's
coordinates. The soaring map never shows an added part (G25-b): what was added goes into jade/input/map_stretch.json,
which soarmap.py and the take-off code read. What plan() can't move safely (C code, scripts several maps share, walks across the new part) it lists.

Draft: {version, map, base, w, h, blocks, ops: [{axis, at, n}], events: {object|warp|coord|bg: [[x, y], ...]},
newWarps: [{x, y, dest_map, dest_warp_id}], new?: {name, like, joins: [{map, side, offset}]}}. Event lists follow
map.json's order. n > 0 inserts n rows/columns before `at`; n < 0 removes -n starting at `at`.
"""

from __future__ import annotations

import base64
import hashlib
import io
import json
import re
import subprocess
import sys
import threading
import time
import webbrowser
from collections import Counter, defaultdict, deque
from functools import lru_cache
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

import numpy as np
from PIL import Image

import mapview as mv
import paint_to_map as pm
import soarmap as sm

ROOT = mv.ROOT
PAGE = Path(__file__).resolve().parent / "mapedit" / "index.html"
DRAFTS = ROOT / "jade" / "input" / "maps"
BACKUPS = ROOT / "out" / "map_backups"
LAYOUTS, GROUPS = "data/layouts/layouts.json", "data/maps/map_groups.json"
HEAL, EVENT_SCRIPTS = "src/data/heal_locations.json", "data/event_scripts.s"
STRETCH, SPOTS_H = "jade/input/map_stretch.json", "src/data/jade_soar_spots.h"
PER_ROW = 16
MAX_CELLS = 10240            # include/fieldmap.h MAX_MAP_DATA_SIZE, over (width + 15) * (height + 14)
MIN_SIDE = 8
KINDS = {"object": "object_events", "warp": "warp_events", "coord": "coord_events", "bg": "bg_events"}
OPPOSITE = {"up": "down", "down": "up", "left": "right", "right": "left"}
# Tiles that send the player through a warp event (IsWarpMetatileBehavior and the arrow warps, src/field_control_avatar.c)
WARP_TILES = {"MB_ANIMATED_DOOR", "MB_PETALBURG_GYM_DOOR", "MB_NON_ANIMATED_DOOR", "MB_WATER_DOOR", "MB_DEEP_SOUTH_WARP",
              "MB_LADDER", "MB_UP_ESCALATOR", "MB_DOWN_ESCALATOR", "MB_LAVARIDGE_GYM_B1F_WARP", "MB_LAVARIDGE_GYM_1F_WARP",
              "MB_AQUA_HIDEOUT_WARP", "MB_MT_PYRE_HOLE", "MB_MOSSDEEP_GYM_WARP", "MB_NORTH_ARROW_WARP",
              "MB_SOUTH_ARROW_WARP", "MB_EAST_ARROW_WARP", "MB_WEST_ARROW_WARP", "MB_WATER_SOUTH_ARROW_WARP",
              "MB_STAIRS_OUTSIDE_ABANDONED_SHIP", "MB_SHOAL_CAVE_ENTRANCE"}
# script command -> which arguments are x, y pairs on the map the player is on
COORD_ARGS = {"setmetatile": ((0, 1),), "setmetatileinrange": ((0, 1), (2, 3)), "setobjectxy": ((1, 2),),
              "setobjectxyperm": ((1, 2),), "opendoor": ((0, 1),), "closedoor": ((0, 1),), "setdooropen": ((0, 1),),
              "setdoorclosed": ((0, 1),), "checkobjectat": ((0, 1),), "createvobject": ((2, 3),)}
CMD = re.compile(r"^(\s*)(\w+)(\s+)([^@]*?)(\s*(?:@.*)?)$")
WARP_CMD = re.compile(r"^(warp\w*|set\w*warp)$")
LABEL = re.compile(r"^(\w+):{1,2}\s*(?:@.*)?$")


class EditError(Exception):
    pass


# ------------------------------------------------------------------ files
class Store:
    """The project's files as they will be after the plan; nothing is written until commit()."""

    def __init__(self):
        self.new: dict[str, bytes] = {}

    def bytes(self, rel: str) -> bytes:
        return self.new[rel] if rel in self.new else (ROOT / rel).read_bytes()

    def text(self, rel: str) -> str:
        return self.bytes(rel).decode("utf-8")

    def json(self, rel: str):
        return json.loads(self.text(rel))

    def put(self, rel: str, data):
        data = data if isinstance(data, bytes) else data.encode("utf-8")
        path = ROOT / rel
        if path.exists() and path.read_bytes() == data:
            self.new.pop(rel, None)
        else:
            self.new[rel] = data

    def put_json(self, rel: str, obj, indent: int = 2):
        self.put(rel, json.dumps(obj, indent=indent, ensure_ascii=False) + "\n")


def _write(path: Path, data: bytes):
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + ".tmp")
    tmp.write_bytes(data)
    tmp.replace(path)


def _sha(data: bytes) -> str:
    return hashlib.sha1(data).hexdigest()


def map_rel(m: str) -> str:
    return f"data/maps/{mv.map_folders()[m]}/map.json"


def base_hash(m: str) -> str:
    """What the draft was drawn on: the map's tiles and its map.json."""
    lay = mv.layouts()[mv.map_json(m)["layout"]]
    return _sha((ROOT / lay["blockdata_filepath"]).read_bytes() + (ROOT / map_rel(m)).read_bytes())


def snake(name: str) -> str:
    return re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()


def clear_caches():
    mv.layouts.cache_clear()
    mv.map_folders.cache_clear()
    mv.movement_labels.cache_clear()
    layout_users.cache_clear()
    script_index.cache_clear()
    script_roots.cache_clear()
    pair_data.cache_clear()
    votes.cache_clear()
    sm.stretch.cache_clear()


@lru_cache(maxsize=None)
def layout_users() -> dict[str, list[str]]:
    out = defaultdict(list)
    for m in mv.map_folders():
        out[mv.map_json(m)["layout"]].append(m)
    return out


# ------------------------------------------------------------------ rows and columns
def shift(ops: list[dict], axis: str, v: int):
    """Where coordinate v ends up; None if its row/column is removed."""
    for op in ops:
        if op["axis"] != axis:
            continue
        at, n = op["at"], op["n"]
        if n > 0 and v >= at:
            v += n
        elif n < 0 and v >= at:
            if v < at - n:
                return None
            v += n
    return v


def moved(ops, x: int, y: int):
    nx, ny = shift(ops, "x", x), shift(ops, "y", y)
    return None if nx is None or ny is None else (nx, ny)


# ------------------------------------------------------------------ scripts
@lru_cache(maxsize=None)
def script_index() -> dict:
    """label -> (file, first line, last line, labels its lines name); and every script file's lines."""
    blocks, files = {}, {}
    for p in sorted([*(ROOT / "data").rglob("*.inc"), *(ROOT / "data").glob("*.s")]):
        rel = p.relative_to(ROOT).as_posix()
        if rel.startswith("data/text/") or rel.endswith(("events.inc", "header.inc", "connections.inc")):
            continue
        lines = p.read_text(encoding="utf-8", errors="replace").split("\n")
        files[rel] = lines
        cur, start = None, 0
        for i, line in enumerate(lines + ["__end:"]):
            m = LABEL.match(line)
            if m:
                if cur:
                    blocks[cur] = (rel, start, i, set(re.findall(r"\b[A-Za-z]\w+", "\n".join(lines[start:i]))))
                cur, start = m.group(1), i
    blocks = {l: (f, a, b, [w for w in words if w in blocks and w != l]) for l, (f, a, b, words) in blocks.items()}
    return {"blocks": blocks, "files": files}


@lru_cache(maxsize=None)
def script_roots() -> dict[str, set[str]]:
    """Map -> the labels it starts from: its own scripts.inc and its events' scripts."""
    ix = script_index()["blocks"]
    by_file = defaultdict(set)
    for l, b in ix.items():
        by_file[b[0]].add(l)
    out = {}
    for m, folder in mv.map_folders().items():
        j = mv.map_json(m)
        out[m] = set(by_file[f"data/maps/{folder}/scripts.inc"])
        out[m] |= {e["script"] for k in KINDS.values() for e in j.get(k) or [] if e.get("script") in ix}
    return out


def reached(maps) -> set[str]:
    """Script labels that any of these maps' events and scripts can run."""
    ix, roots = script_index()["blocks"], script_roots()
    seen = set().union(*(roots[m] for m in maps))
    todo = list(seen)
    while todo:
        for w in ix[todo.pop()][3]:
            if w not in seen:
                seen.add(w)
                todo.append(w)
    return seen


def move_line(line: str, ops, m: str, here: bool) -> tuple[str, str | None]:
    """The line with its coordinates on map m moved, and a problem if it has some that couldn't be."""
    c = CMD.match(line)
    if not c:
        return line, None
    ind, cmd, gap, args, tail = c.groups()
    a = [s.strip() for s in args.split(",")]
    if WARP_CMD.match(cmd) and a[0] == m and len(a) >= 3:
        pairs = ((len(a) - 2, len(a) - 1),)
    elif here and cmd in COORD_ARGS:
        pairs = COORD_ARGS[cmd]
    else:
        return line, None
    for ix, iy in pairs:
        if iy >= len(a):
            continue
        if not (a[ix].isdigit() and a[iy].isdigit()):
            if re.fullmatch(r"-1|255|0xFF|WARP_ID_NONE", a[ix]):
                continue
            for i, axis in ((ix, "x"), (iy, "y")):       # a variable matters only the way the map grew
                if any(o["axis"] == axis for o in ops):
                    if not a[i].isdigit():
                        return line, "uses a variable or a named position"
                    to = shift(ops, axis, int(a[i]))
                    if to is None:
                        return line, "points at a removed row or column"
                    a[i] = str(to)
            continue
        if cmd.startswith(("warp", "set")) and a[ix] == a[iy] == "255":
            continue
        to = moved(ops, int(a[ix]), int(a[iy]))
        if to is None:
            return line, "points at a removed row or column"
        a[ix], a[iy] = str(to[0]), str(to[1])
    new = f"{ind}{cmd}{gap}{', '.join(a)}{tail}"
    old = f"{ind}{cmd}{gap}{', '.join(s.strip() for s in args.split(','))}{tail}"
    return (line if new == old else new), None


def shift_scripts(st: Store, m: str, ops, note, check):
    ix = script_index()
    own_file = f"data/maps/{mv.map_folders()[m]}/scripts.inc"
    mine = reached([m])
    others = reached(o for o in mv.map_folders() if o != m)
    changed = Counter()
    folder = mv.map_folders()[m]
    vars_used = defaultdict(list)               # (file, the command's arguments) -> lines
    for rel, lines0 in ix["files"].items():
        labels = {l: b for l, b in ix["blocks"].items() if b[0] == rel} if rel != own_file else {}
        exclusive = set()                       # lines of shared files only this map runs
        for l, (_, a, b, _w) in labels.items():
            if l in mine:
                body = lines0[a:b]
                has = [x for x in body if (c := CMD.match(x)) and c.group(2) in COORD_ARGS]
                if not has:
                    continue
                named = {f for f in re.findall(r"Route\d+", l)}     # a shared script made for one route says which
                if named and folder not in named:
                    continue
                goes_away = not named and any((c := CMD.match(x)) and WARP_CMD.match(c.group(2)) for x in body)
                if (l in others and not named) or goes_away:
                    check(f"{rel}:{a + 1}", f"{l} places things by position and other maps use it too, or it changes "
                                            f"map; its positions were left alone")
                else:
                    exclusive.update(range(a, b))
        if rel != own_file and not exclusive and not any(m in x for x in lines0):
            continue
        lines = st.text(rel).split("\n")
        for i, line in enumerate(lines):
            new, bad = move_line(line, ops, m, rel == own_file or i in exclusive)
            if bad and "variable" in bad:
                vars_used[(rel, line.split(None, 1)[1].strip())].append(i + 1)
            elif bad:
                check(f"{rel}:{i + 1}", f"{line.strip()}: {bad}")
            if new != line:
                lines[i] = new
                changed[rel] += 1
            if rel == own_file and re.match(r"\s*getplayerxy\b", line):
                check(f"{rel}:{i + 1}", "reads the player's position; check the numbers it is compared with")
        st.put(rel, "\n".join(lines))
    for (rel, args), at in vars_used.items():
        check(f"{rel}:{', '.join(map(str, at))}", f"uses the position {args}; the numbers behind those names were left alone")
    for rel, n in changed.items():
        note(f"{n} script line{'s' * (n > 1)} moved in {rel}")
    walks(m, ops, mine, check)


def walks(m: str, ops, labels: set[str], check):
    """Scripted walks that cross the new or removed part: their step counts no longer fit."""
    ix = script_index()
    moves = mv.movement_labels()
    j = mv.map_json(m)
    ids = {}
    for n, o in enumerate(j.get("object_events") or [], start=1):
        ids[str(n)] = ids[o.get("local_id") or str(n)] = (o["x"], o["y"])
    starts = defaultdict(list)
    for c in j.get("coord_events") or []:
        starts[c.get("script")].append((c["x"], c["y"]))
    for l in sorted(labels):
        rel, a, b, _ = ix["blocks"][l]
        pos: dict = {}
        player = (starts.get(l) or [None])[0]
        for i in range(a, b):
            line = ix["files"][rel][i]
            s = re.match(r"\s*setobjectxy(?:perm)?\s+(\w+)\s*,\s*(\d+)\s*,\s*(\d+)", line)
            if s:
                pos[s.group(1)] = (int(s.group(2)), int(s.group(3)))
            s = re.match(r"\s*applymovement\s+(\w+)\s*,\s*(\w+)", line)
            if not s or s.group(2) not in moves:
                continue
            who = s.group(1)
            is_player = who in ("LOCALID_PLAYER", "OBJ_EVENT_ID_PLAYER", "255")
            at = player if is_player else pos.get(who, ids.get(who))
            if at is None:
                continue
            crossed = False
            for cmd in moves[s.group(2)]:
                for dx, dy in mv.steps(cmd):
                    to = (at[0] + dx, at[1] + dy)
                    p, q = moved(ops, *at), moved(ops, *to)
                    crossed |= p is None or q is None or (q[0] - p[0], q[1] - p[1]) != (dx, dy)
                    at = to
            if is_player:
                player = at
            else:
                pos[who] = at
            if crossed:
                check(f"{rel}:{i + 1}", f"{s.group(2)}: a scripted walk crosses the changed part; its steps need redoing")


GENERATED = ("wild_encounters", "jade_soar_spots", "map_groups.h", "heal_locations", "region_map", "battle_setup.c",
             "layouts.h", "map_event_ids")


def c_mentions(m: str) -> dict[str, list[int]]:
    pat = re.compile(rf"\b{m}\b")
    out = {}
    for d in ("src", "include"):
        for p in (ROOT / d).rglob("*.[ch]"):
            rel = p.relative_to(ROOT).as_posix()
            if any(g in rel for g in GENERATED):
                continue
            t = p.read_text(encoding="utf-8", errors="replace")
            if m in t:
                at = [i for i, line in enumerate(t.split("\n"), 1) if pat.search(line)]
                if at:
                    out[rel] = at
    return out


# ------------------------------------------------------------------ neighbours
def _layout_of(st: Store, m: str, lays: dict) -> tuple[dict, np.ndarray]:
    lay = lays[st.json(map_rel(m))["layout"]]
    a = np.frombuffer(st.bytes(lay["blockdata_filepath"]), "<u2")[:lay["width"] * lay["height"]]
    return lay, a.reshape(lay["height"], lay["width"])


def crossings(mine: np.ndarray, theirs: np.ndarray, side: str, off: int) -> list[int]:
    """Positions along my `side` edge where both maps can be walked (or surfed) on."""
    e = {"up": (mine[0], theirs[-1]), "down": (mine[-1], theirs[0]),
         "left": (mine[:, 0], theirs[:, -1]), "right": (mine[:, -1], theirs[:, 0])}[side]
    return [i for i in range(len(e[0])) if 0 <= i - off < len(e[1])
            and not (int(e[0][i]) >> 10) & 3 and not (int(e[1][i - off]) >> 10) & 3]


def new_offset(ops, side: str, off: int, cross: list[int]) -> tuple[int, bool]:
    """The neighbour's offset after ops, following the side of the cut with most crossings; True if they split."""
    axis, split = ("x" if side in ("up", "down") else "y"), False
    for op in ops:
        if op["axis"] != axis:
            continue
        at, n = op["at"], op["n"]
        edge = at if n > 0 else at - n
        before, after = sum(c < at for c in cross), sum(c >= edge for c in cross)
        split |= bool(before and after)
        if after > before or (after == before and off >= edge):
            off += n
        cross = [v for v in (shift([op], axis, c) for c in cross) if v is not None]
    return off, split


# ------------------------------------------------------------------ plan and apply
def shift_json_positions(st: Store, rel: str, m: str, final, indent: int, note, check):
    if not (ROOT / rel).exists():
        return
    d = st.json(rel)
    n = 0

    def walk(o):
        nonlocal n
        if isinstance(o, dict):
            if o.get("map") == m and isinstance(o.get("x"), int) and isinstance(o.get("y"), int):
                to = final(o["x"], o["y"])
                if to is None:
                    check(rel, f"{o.get('species') or o.get('item') or o.get('id')} stands in a removed row or column")
                elif to != (o["x"], o["y"]):
                    o["x"], o["y"] = to
                    n += 1
            for v in o.values():
                walk(v)
        elif isinstance(o, list):
            for v in o:
                walk(v)
    walk(d)
    if n:
        st.put_json(rel, d, indent)
        note(f"{n} position{'s' * (n > 1)} moved in {rel}; reload that tool's page if it is open")


def check_draft(d: dict):
    w, h, name = d["w"], d["h"], d["map"]
    if not (isinstance(w, int) and isinstance(h, int)) or len(d["blocks"]) != w * h:
        raise EditError(f"{name}: the draft's size and tiles don't match")
    if w < MIN_SIDE or h < MIN_SIDE:
        raise EditError(f"{name}: a map must be at least {MIN_SIDE}x{MIN_SIDE}")
    if (w + 15) * (h + 14) > MAX_CELLS:
        raise EditError(f"{name}: {w}x{h} is too big for the game: (width+15) x (height+14) may be at most {MAX_CELLS}")
    if any(not isinstance(b, int) or not 0 <= b <= 0xFFFF for b in d["blocks"]):
        raise EditError(f"{name}: a tile value is out of range")


def resize_block(m: str) -> str | None:
    """Why map m can't change size, or None."""
    if len(layout_users()[mv.map_json(m)["layout"]]) > 1:
        return "several maps share this layout"
    if any(c["direction"] in ("dive", "emerge") for c in mv.map_json(m).get("connections") or []):
        return "it has an underwater map that must keep the same size"
    p = ROOT / "data" / "maps" / mv.map_folders()[m] / "scripts.inc"
    if p.exists() and "setmaplayoutindex" in p.read_text(encoding="utf-8"):
        return "its script swaps in another version of the map with the same size"
    return None


def plan(drafts: list[dict]) -> tuple[Store, dict]:
    st = Store()
    notes, checks = [], []
    note = notes.append

    def check(where, why):
        if (where, why) not in checks:
            checks.append((where, why))

    new_maps = {d["map"]: d for d in drafts if d.get("new")}
    for d in drafts:
        check_draft(d)
    # the new maps' files first, so other drafts can point at them
    for m, d in new_maps.items():
        _plan_new(st, d, note)
    resized = False
    for d in drafts:
        if not d.get("new"):
            resized |= bool(d.get("ops"))
            _plan_edit(st, d, note, check)
    for d in new_maps.values():
        _plan_joins(st, d, note)

    def json_of(m):
        return st.json(f"data/maps/{new_maps[m]['new']['name']}/map.json" if m in new_maps else map_rel(m))
    # doors lead somewhere
    lays = {l["id"]: l for l in st.json(LAYOUTS)["layouts"] if "id" in l}
    for d in drafts:
        for wv in d.get("newWarps") or []:
            to = wv.get("dest_map")
            if not to or (to not in mv.map_folders() and to not in new_maps):
                raise EditError(f"{d['map']}: the door at {wv['x']},{wv['y']} doesn't lead to a map yet")
            n = len(json_of(to).get("warp_events") or [])
            if not 0 <= int(wv["dest_warp_id"]) < n:
                raise EditError(f"{d['map']}: the door at {wv['x']},{wv['y']} leads to door {wv['dest_warp_id']} of {to}, "
                                f"which has {n} door{'s' * (n != 1)}. Add the other door too")
            b = d["blocks"][wv["y"] * d["w"] + wv["x"]]
            lay = lays[json_of(d["map"])["layout"]]
            if behaviour(lay, b & 0x3FF) not in WARP_TILES:
                check(d["map"], f"the door at {wv['x']},{wv['y']} isn't on a door, cave mouth, stairs or ladder tile, so "
                                f"stepping there does nothing")
    if resized or new_maps:
        note("the soaring map leaves the added parts out; its landing spots are brought up to date")
    if resized:
        check("saves", "a save made on a lengthened map puts the player back at the old position; save in another map first")
    return st, {"notes": notes, "checks": [{"where": a, "why": b} for a, b in checks],
                "files": sorted(st.new)}


def behaviour(lay: dict, mid: int) -> str:
    ts = mv.tileset(lay["primary_tileset"] if mid < 512 else lay["secondary_tileset"])
    i = mid if mid < 512 else mid - 512
    names = mv.behaviors()
    if not ts or i >= len(ts.attrs) or (ts.attrs[i] & 0xFF) >= len(names):
        return ""
    return names[ts.attrs[i] & 0xFF]


def _warp_json(wv: dict, blocks, w: int) -> dict:
    return {"x": wv["x"], "y": wv["y"], "elevation": 0, "dest_map": wv["dest_map"],
            "dest_warp_id": str(wv["dest_warp_id"])}


def _pack(blocks) -> bytes:
    return np.array(blocks, "<u2").tobytes()


def _plan_edit(st: Store, d: dict, note, check):
    m, ops = d["map"], d.get("ops") or []
    if m not in mv.map_folders():
        raise EditError(f"{m} is not a map of the game")
    if d.get("base") != base_hash(m):
        raise EditError(f"{m} changed in the game since this draft was started. Start the draft again (Discard), or ask "
                        f"Claude to carry it over")
    if ops and (why := resize_block(m)):
        raise EditError(f"{m} can't change size: {why}")
    layouts = st.json(LAYOUTS)
    lays = {l["id"]: l for l in layouts["layouts"] if "id" in l}
    old_lay, old = _layout_of(st, m, lays)
    ow, oh = old_lay["width"], old_lay["height"]
    ex = ow + sum(o["n"] for o in ops if o["axis"] == "x")
    ey = oh + sum(o["n"] for o in ops if o["axis"] == "y")
    if (ex, ey) != (d["w"], d["h"]):
        raise EditError(f"{m}: the draft's size doesn't follow from its changes")
    j = st.json(map_rel(m))
    # events: where the page has them (moved with the ops, then by hand)
    by_hand, stands = {}, []                    # stands: where each object was and is now
    for kind, key in KINDS.items():
        want, have = (d.get("events") or {}).get(kind), j.get(key) or []
        if want is None:
            want = [moved(ops, e["x"], e["y"]) for e in have]
        if len(want) != len(have):
            raise EditError(f"{m}: the draft's {key} don't match the map's")
        for e, to in zip(have, want):
            if to is None or not (0 <= to[0] < d["w"] and 0 <= to[1] < d["h"]):
                if to is None or 0 <= e["x"] < ow and 0 <= e["y"] < oh:
                    raise EditError(f"{m}: {e.get('script') or e.get('graphics_id') or key} at {e['x']},{e['y']} would be "
                                    f"off the map or in a removed row or column. Move it first")
            to = tuple(to)
            if to != moved(ops, e["x"], e["y"]):
                by_hand[(e["x"], e["y"])] = to
            if kind == "object" and 0 <= e["x"] < ow and 0 <= e["y"] < oh:
                stands.append((e["x"], e["y"], *to))
            e["x"], e["y"] = to
    if by_hand:
        note(f"{m}: {len(by_hand)} thing{'s' * (len(by_hand) > 1)} moved by hand")
    if d.get("newWarps"):
        j["warp_events"] = (j.get("warp_events") or []) + [_warp_json(v, d["blocks"], d["w"]) for v in d["newWarps"]]
        note(f"{m}: {len(d['newWarps'])} new door{'s' * (len(d['newWarps']) > 1)}")
    air = stretch_of(st)
    rec = air["maps"].get(m)
    if ops:
        rec = rec or {"w": ow, "h": oh, "orig": base64.b64encode(old.tobytes()).decode(), "ops": []}
        seen = sm.unstretched(old, rec)
        rec = air["maps"][m] = {**rec, "ops": rec["ops"] + ops}
        note(f"{m}: {ow}x{oh} becomes {d['w']}x{d['h']}")
        for c in j.get("connections") or []:
            side, n = c["direction"], c["map"]
            _, theirs = _layout_of(st, n, lays)
            cross = crossings(old, theirs, side, c["offset"])
            off, split = new_offset(ops, side, c["offset"], cross)
            if split:
                check(m, f"the way to {n} was cut in two by the new part; check that edge")
            if off == c["offset"]:
                continue
            by = off - c["offset"]
            air["offsets"].setdefault(f"{m}|{side}|{n}", c["offset"])
            air["offsets"].setdefault(f"{n}|{OPPOSITE[side]}|{m}", -c["offset"])
            c["offset"] = off
            other = st.json(map_rel(n))
            for oc in other.get("connections") or []:
                if oc["map"] == m and oc["direction"] == OPPOSITE[side]:
                    oc["offset"] -= by
            st.put_json(map_rel(n), other)
            note(f"{n} moves {abs(by)} tiles along {m}'s edge, so the way through still lines up")
        st.put_json(STRETCH, air)
        old_lay["width"], old_lay["height"] = d["w"], d["h"]
        st.put_json(LAYOUTS, layouts)
        shift_scripts(st, m, ops, note, check)
        heal = st.json(HEAL)
        for e in heal["heal_locations"]:
            for km, kx, ky in (("map", "x", "y"), ("respawn_map", "respawn_x", "respawn_y")):
                if e.get(km) == m and kx in e:
                    to = moved(ops, e[kx], e[ky])
                    if to is None:
                        raise EditError(f"{m}: the healing spot is in a removed row or column")
                    e[kx], e[ky] = to
        st.put_json(HEAL, heal)
        for rel, at in c_mentions(m).items():
            check(f"{rel}:{', '.join(map(str, at))}", f"C code names {m}; it may hold positions on it")
    st.put_json(map_rel(m), j)
    tiles = np.array(d["blocks"], np.int64).reshape(d["h"], d["w"])
    if not ops:
        n = int((tiles != old).sum())
        if n:
            note(f"{m}: {n} tile{'s' * (n > 1)} redrawn")
        users = [u for u in layout_users()[j["layout"]] if u != m]
        if n and users:
            check(m, f"the same layout is used by {', '.join(users)}, which change too")
    if m in sm_maps():
        now = sm.unstretched(tiles.astype(np.uint16), rec) if rec else tiles
        was = (seen if ops else sm.unstretched(old, rec)) if rec else old
        diff = (now & 0x3FF) != (was & 0x3FF)
        if diff.any():
            check("soaring map", f"{int(diff.sum())} tiles of the old part of {m} were redrawn; from the air it looks the "
                                 f"old way until the picture is made again (soarmap.py --export)")
        if rec and near_seam(diff, rec):
            check(m, "you painted right beside the added part; look at From the air, a path or tree line may break there")
    st.put(old_lay["blockdata_filepath"], _pack(d["blocks"]))

    def final(x, y):
        return by_hand.get((x, y)) or moved(ops, x, y)
    for rel, ind in (("jade/input/placements.json", 2), ("jade/input/quests.json", 1)):
        shift_json_positions(st, rel, m, final, ind, note, check)
    for x0, y0, x, y in sorted(set(stands)):
        if d["blocks"][y * d["w"] + x] >> 10 & 3 and not int(old[y0, x0]) >> 10 & 3:
            check(m, f"somebody or something now stands on a solid tile at {x},{y}")


def stretch_of(st: Store) -> dict:
    d = st.json(STRETCH) if STRETCH in st.new or (ROOT / STRETCH).exists() else {}
    return {"maps": d.get("maps", {}), "offsets": d.get("offsets", {}), "hidden": d.get("hidden", [])}


@lru_cache(maxsize=None)
def sm_maps() -> set[str]:
    """The maps the soaring map draws, by its last export."""
    t = (ROOT / SPOTS_H).read_text(encoding="utf-8")
    return set(re.findall(r"\{(MAP_\w+), \d+, \d+\}", t[t.index("sJadeSoarMapPos[]"):].split("};")[0]))


def near_seam(diff: np.ndarray, rec: dict) -> bool:
    """Were tiles redrawn next to where rows or columns were added, as the soaring map puts them together?"""
    for axis, n, d in (("x", rec["w"], diff), ("y", rec["h"], diff.T)):
        now = {v: i for i, v in enumerate(sm.rows_now(n, rec["ops"], axis)) if v >= 0}
        for i in range(n - 1):
            if i in now and i + 1 in now and now[i + 1] != now[i] + 1 and d[:, i:i + 2].any():
                return True
    return False


def new_ids(name: str) -> tuple[str, str]:
    return "MAP_" + snake(name), "LAYOUT_" + snake(name)


def _plan_new(st: Store, d: dict, note):
    name, like = d["new"]["name"], d["new"]["like"]
    m, lid = new_ids(name)
    if not re.fullmatch(r"[A-Z][A-Za-z0-9]{2,39}", name) or m != d["map"]:
        raise EditError(f"{name}: a map name is letters and digits only, starting with a capital, like SecretCove")
    groups, layouts = st.json(GROUPS), st.json(LAYOUTS)
    if any(name in groups[g] for g in groups["group_order"]) or m in mv.map_folders() or (ROOT / "data/maps" / name).exists():
        raise EditError(f"there already is a map called {name}")
    if like not in mv.map_folders():
        raise EditError(f"{like} is not a map of the game")
    src = st.json(map_rel(like))
    lay = next(l for l in layouts["layouts"] if l.get("id") == src["layout"])
    folder = f"data/layouts/{name}"
    st.put(f"{folder}/map.bin", _pack(d["blocks"]))
    st.put(f"{folder}/border.bin", st.bytes(lay["border_filepath"]))
    layouts["layouts"].append({**lay, "id": lid, "name": f"{name}_Layout", "width": d["w"], "height": d["h"],
                               "border_filepath": f"{folder}/border.bin", "blockdata_filepath": f"{folder}/map.bin"})
    st.put_json(LAYOUTS, layouts)
    j = {k: v for k, v in src.items() if k not in (*KINDS.values(), "shared_events_map", "shared_scripts_map")}
    j.update(id=m, name=name, layout=lid, connections=None, object_events=[],
             warp_events=[_warp_json(v, d["blocks"], d["w"]) for v in d.get("newWarps") or []], coord_events=[], bg_events=[])
    st.put_json(f"data/maps/{name}/map.json", j)
    st.put(f"data/maps/{name}/scripts.inc", f"@ Project Jade: made in the map editor (jade.py mapedit), after {src['name']}.\n\n"
                                            f"{name}_MapScripts::\n\t.byte 0\n")
    air = stretch_of(st)
    air["hidden"].append(m)                                 # never on the soaring map
    st.put_json(STRETCH, air)
    groups["gMapGroup_TownsAndRoutes"].append(name)         # at the end: old saves keep their map numbers
    st.put_json(GROUPS, groups)
    s = st.text(EVENT_SCRIPTS)
    last = '\t.include "data/maps/LittlerootParkEntrance/scripts.inc"\n'
    if last not in s:
        raise EditError(f"{EVENT_SCRIPTS}: the line to add new maps after is gone")
    st.put(EVENT_SCRIPTS, s.replace(last, f'{last}\t.include "data/maps/{name}/scripts.inc"\n', 1))
    note(f"new map {m}, {d['w']}x{d['h']}, with {src['name']}'s tiles, music and weather")


def _plan_joins(st: Store, d: dict, note):
    m, rel = d["map"], f"data/maps/{d['new']['name']}/map.json"
    lays = {l["id"]: l for l in st.json(LAYOUTS)["layouts"] if "id" in l}
    for jn in d["new"].get("joins") or []:
        o, side, off = jn["map"], jn["side"], int(jn["offset"])
        if o not in mv.map_folders() or side not in OPPOSITE:
            raise EditError(f"{m}: can't be joined to {o} on side {side}")
        other = st.json(map_rel(o))
        along = "width" if side in ("up", "down") else "height"
        span = d["w"] if along == "width" else d["h"]
        olay = lays[other["layout"]]
        if off + span <= 0 or off >= olay[along]:
            raise EditError(f"{m}: at {off} it doesn't touch {o}'s edge")
        for c in other.get("connections") or []:
            if c["direction"] == side:
                n = lays[st.json(map_rel(c["map"]))["layout"]][along] if c["map"] in mv.map_folders() else 0
                if c["offset"] < off + span and off < c["offset"] + n:
                    raise EditError(f"{o}'s {side} side already leads to {c['map']} there")
        other["connections"] = (other.get("connections") or []) + [{"map": m, "offset": off, "direction": side}]
        st.put_json(map_rel(o), other)
        j = st.json(rel)
        j["connections"] = (j.get("connections") or []) + [{"map": o, "offset": -off, "direction": OPPOSITE[side]}]
        st.put_json(rel, j)
        note(f"{m} joins {o}'s {side} side")


def commit(st: Store, drafts: list[dict]) -> str:
    """Write the plan. Every file as it was goes to out/map_backups/<time>/, for undo()."""
    stamp = time.strftime("%Y%m%d-%H%M%S")
    box = BACKUPS / stamp
    box.mkdir(parents=True, exist_ok=False)
    # the drafts are done with: they go to the backup too
    gone = [f"jade/input/maps/{d['map']}.json" for d in drafts]
    rec = {"maps": [d["map"] for d in drafts], "files": {}}
    spots = STRETCH in st.new
    if spots:
        st.new[SPOTS_H] = (ROOT / SPOTS_H).read_bytes()     # rewritten below; kept for undo
    for rel in [*st.new, *gone]:
        p = ROOT / rel
        rec["files"][rel] = {"was": p.exists(), "now": _sha(st.new[rel]) if rel in st.new else None}
        if p.exists():
            _write(box / "files" / rel, p.read_bytes())
    _write(box / "record.json", json.dumps(rec, indent=1).encode())
    for rel, data in st.new.items():
        _write(ROOT / rel, data)
    for rel in gone:
        (ROOT / rel).unlink(missing_ok=True)
    clear_caches()
    if spots:
        r = subprocess.run([sys.executable, "-X", "utf8", str(Path(sm.__file__)), "--spots"], cwd=ROOT, capture_output=True,
                           text=True, encoding="utf-8", errors="replace")
        rec["files"][SPOTS_H]["now"] = _sha((ROOT / SPOTS_H).read_bytes())
        _write(box / "record.json", json.dumps(rec, indent=1).encode())
        if r.returncode:
            undo()
            raise EditError("the soaring map's landing spots couldn't be worked out, so nothing was changed: "
                            + (r.stdout + r.stderr).strip()[-400:])
    return stamp


def last_apply() -> dict | None:
    for box in sorted(BACKUPS.glob("*"), reverse=True) if BACKUPS.exists() else []:
        if (box / "record.json").exists() and not (box / "undone").exists():
            return {"id": box.name, "maps": json.loads((box / "record.json").read_text())["maps"]}
    return None


def undo() -> dict:
    last = last_apply()
    if not last:
        raise EditError("nothing to undo")
    box = BACKUPS / last["id"]
    files = json.loads((box / "record.json").read_text())["files"]
    for rel, r in files.items():
        p = ROOT / rel
        if (_sha(p.read_bytes()) if p.exists() else None) != r["now"]:
            raise EditError(f"{rel} was changed after that, so it can't be put back safely. Ask Claude")
    for rel, r in files.items():
        p = ROOT / rel
        if r["was"]:
            _write(p, (box / "files" / rel).read_bytes())
        else:
            p.unlink(missing_ok=True)
            if p.parent.exists() and not any(p.parent.iterdir()):
                p.parent.rmdir()
    (box / "undone").write_text("")
    clear_caches()
    return last


# ------------------------------------------------------------------ the page's data
@lru_cache(maxsize=1)
def votes():
    return pm.Collisions()


@lru_cache(maxsize=24)
def pair_data(prim: str, sec: str) -> tuple[bytes, dict]:
    """A tileset pair: its metatiles drawn (atlas), how they behave, and what the game's maps put next to them."""
    lays = [l for l in mv.layouts().values() if (l.get("primary_tileset"), l.get("secondary_tileset")) == (prim, sec)]
    m = next(u for l in lays for u in layout_users().get(l["id"], []))
    lay = mv.Layout(m)
    pair = sm.Pair(lay)
    np_, ns = (len(t.metatiles) if t else 0 for t in (lay.primary, lay.secondary))
    mids = [*range(min(np_, 512)), *range(512, 512 + ns)]
    img = np.zeros(((max(mids) // PER_ROW + 1) * 16, PER_ROW * 16, 3), np.uint8)
    beh = {}
    for i in mids:
        y, x = divmod(i, PER_ROW)
        img[y * 16:y * 16 + 16, x * 16:x * 16 + 16] = pair.metatile(i)
        beh[i] = behaviour({"primary_tileset": prim, "secondary_tileset": sec}, i)
    buf = io.BytesIO()
    Image.fromarray(img).save(buf, "PNG", compress_level=3)
    use, adj = Counter(), defaultdict(lambda: [Counter() for _ in range(4)])
    for l in lays:
        p = ROOT / l["blockdata_filepath"]
        if not p.exists():
            continue
        a = np.frombuffer(p.read_bytes(), "<u2")[:l["width"] * l["height"]].reshape(l["height"], l["width"]) & 0x3FF
        use.update(a.reshape(-1).tolist())
        for u, v in zip(a[1:].reshape(-1).tolist(), a[:-1].reshape(-1).tolist()):       # u below v
            adj[u][0][v] += 1
            adj[v][2][u] += 1
        for u, v in zip(a[:, :-1].reshape(-1).tolist(), a[:, 1:].reshape(-1).tolist()):  # u left of v
            adj[u][1][v] += 1
            adj[v][3][u] += 1
    lid = lays[0]["id"]
    ce = {}
    for i in mids:
        (c, e), _ = votes().of(lid, i)
        ce[i] = c | e << 2
    return buf.getvalue(), {"key": [prim, sec], "mids": mids, "beh": beh, "ce": ce, "use": dict(use), "perRow": PER_ROW,
                            "adj": {k: [dict(c.most_common(24)) for c in v] for k, v in adj.items()}}


def tiles_b64(m: str) -> list[int]:
    return mv.Layout(m).blocks


def pretty(m: str) -> str:
    return re.sub(r"\bRoute(\d)", r"Route \1", m.removeprefix("MAP_").replace("_", " ").title())


def draft_path(m: str) -> Path:
    if not re.fullmatch(r"MAP_[A-Z0-9_]+", m):
        raise EditError("bad map name")
    return DRAFTS / f"{m}.json"


def load_draft(m: str) -> dict | None:
    p = draft_path(m)
    return json.loads(p.read_text(encoding="utf-8")) if p.exists() else None


def all_drafts() -> dict[str, dict]:
    return {p.stem: json.loads(p.read_text(encoding="utf-8")) for p in sorted(DRAFTS.glob("MAP_*.json"))} if DRAFTS.exists() else {}


def map_list() -> dict:
    groups = json.loads((ROOT / GROUPS).read_text(encoding="utf-8"))
    drafts = all_drafts()
    out = []
    ids = {f: m for m, f in mv.map_folders().items()}
    for g in groups["group_order"]:
        for f in groups[g]:
            m = ids[f]
            out.append({"id": m, "name": pretty(m), "group": "outdoors" if g == "gMapGroup_TownsAndRoutes" else
                        "Kanto and Sevii" if f.endswith("_Frlg") or g.endswith("_Frlg") else
                        "caves and dungeons" if g == "gMapGroup_Dungeons" else "indoors and special", "draft": m in drafts})
    new = [{"id": m, "name": pretty(m), "group": "new (not in the game yet)", "draft": True} for m, d in drafts.items() if d.get("new")]
    return {"maps": new + out, "last": last_apply()}


def map_data(m: str) -> dict:
    d = load_draft(m)
    new = d and d.get("new")
    src = new["like"] if new else m
    if src not in mv.map_folders():
        raise EditError(f"no map called {src}")
    j = mv.map_json(src)
    lay = mv.layouts()[j["layout"]]
    out = {"id": m, "name": pretty(m), "pair": [lay["primary_tileset"], lay["secondary_tileset"]], "draft": d,
           "resizeBlock": None if new else resize_block(m), "stale": bool(d and not new and d["base"] != base_hash(m)),
           "near": [], "added": sm.stretch()["maps"].get(m, {}).get("ops", []), "maxCells": MAX_CELLS, "minSide": MIN_SIDE}
    if new:
        return out | {"w": d["w"], "h": d["h"], "blocks": d["blocks"], "events": {k: [] for k in KINDS}, "near": near(d, new["joins"])}
    out |= {"w": lay["width"], "h": lay["height"], "blocks": tiles_b64(m), "base": base_hash(m)}
    out["events"] = {k: [event_info(k, e) for e in j.get(key) or []] for k, key in KINDS.items()}
    out["near"] = near(d or {"map": m, "ops": []}, None)
    return out


def event_info(kind: str, e: dict) -> dict:
    if kind == "object":
        t = e.get("graphics_id", "").removeprefix("OBJ_EVENT_GFX_").replace("_", " ").lower()
        if e.get("trainer_type", "TRAINER_TYPE_NONE") != "TRAINER_TYPE_NONE":
            t += " (trainer)"
    elif kind == "warp":
        t = f"door to {pretty(e['dest_map'])}"
    elif kind == "coord":
        t = "trigger: " + str(e.get("script") or e.get("weather"))
    else:
        t = {"hidden_item": "hidden " + str(e.get("item", "")).removeprefix("ITEM_").replace("_", " ").lower(),
             "sign": "sign"}.get(e.get("type"), e.get("type", ""))
    return {"x": e["x"], "y": e["y"], "t": t}


def near(d: dict, joins) -> list[dict]:
    """The maps round the edge, where they will sit after the draft's changes."""
    out = []
    if joins is not None:
        cs = [(OPPOSITE[c["side"]], c["map"], -int(c["offset"])) for c in joins]
    else:
        cs = []
        old = mv.Layout(d["map"])
        a = np.array(old.blocks).reshape(old.height, old.width)
        for c in old.json.get("connections") or []:
            if c["direction"] in OPPOSITE:
                n = mv.Layout(c["map"])
                b = np.array(n.blocks).reshape(n.height, n.width)
                off, _ = new_offset(d.get("ops") or [], c["direction"], c["offset"], crossings(a, b, c["direction"], c["offset"]))
                cs.append((c["direction"], c["map"], off))
    for side, n, off in cs:
        if n not in mv.map_folders():
            continue
        l = mv.Layout(n)
        lay = mv.layouts()[l.json["layout"]]
        out.append({"map": n, "name": pretty(n), "side": side, "offset": off, "w": l.width, "h": l.height, "blocks": l.blocks,
                    "pair": [lay["primary_tileset"], lay["secondary_tileset"]]})
    return out


def warps_of(m: str) -> list[dict]:
    d = load_draft(m)
    out = [] if d and d.get("new") else [event_info("warp", e) for e in mv.map_json(m).get("warp_events") or []]
    if d:
        for e, at in zip(out, (d.get("events") or {}).get("warp") or []):
            e["x"], e["y"] = at
        out += [{"x": w["x"], "y": w["y"], "t": f"new door to {pretty(w['dest_map']) if w.get('dest_map') else '?'}"}
                for w in d.get("newWarps") or []]
    return out


def make_new(name: str, like: str, w: int, h: int, joins: list) -> dict:
    m, _ = new_ids(name)
    if not re.fullmatch(r"[A-Z][A-Za-z0-9]{2,39}", name):
        raise EditError("Use letters and digits only, starting with a capital, like SecretCove")
    if m in mv.map_folders() or load_draft(m):
        raise EditError(f"There already is a map called {name}")
    if like not in mv.map_folders():
        raise EditError("Pick a map to take the tiles from")
    lay = mv.Layout(like)
    # ground: the walkable, dry, plain metatile the copied map uses most
    names = mv.behaviors()
    c = Counter(b for b in lay.blocks if not (b >> 10) & 3 and names[lay.metatile(b & 0x3FF)[1] & 0xFF] == "MB_NORMAL")
    ground = c.most_common(1)[0][0] if c else lay.blocks[0]
    d = {"version": 1, "map": m, "w": w, "h": h, "blocks": [ground] * (w * h), "ops": [], "events": {}, "newWarps": [],
         "new": {"name": name, "like": like, "joins": joins}}
    check_draft(d)
    _plan_joins_check(d)
    save(d)
    return d


def _plan_joins_check(d: dict):
    st = Store()
    _plan_new(st, d, lambda _: None)
    _plan_joins(st, d, lambda _: None)


def save(d: dict):
    if d.get("version") != 1 or not isinstance(d.get("blocks"), list):
        raise EditError("bad draft")
    check_draft(d)
    _write(draft_path(d["map"]), (json.dumps(d, separators=(",", ":")) + "\n").encode("utf-8"))


# ------------------------------------------------------------------ server
def make_handler(port: int):
    lock = threading.RLock()
    hosts = {f"127.0.0.1:{port}", f"localhost:{port}"}

    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *_):
            pass

        def send(self, code: int, body: bytes, ctype: str):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)

        def run(self, fn):
            if self.headers.get("Host") not in hosts:
                self.send(403, b"local only", "text/plain")
                return
            try:
                with lock:
                    r = fn()
            except EditError as e:
                r, code = {"error": str(e)}, 400
            except Exception as e:  # noqa: BLE001 - shown on the page
                import traceback
                traceback.print_exc()
                r, code = {"error": f"{type(e).__name__}: {e}"}, 500
            else:
                code = 200
            if isinstance(r, tuple):
                self.send(code, *r)
            else:
                self.send(code, json.dumps(r).encode("utf-8"), "application/json")

        def do_GET(self):
            u = urlparse(self.path)
            q = {k: v[0] for k, v in parse_qs(u.query).items()}
            routes = {
                "/": lambda: (PAGE.read_bytes(), "text/html; charset=utf-8"),
                "/api/maps": map_list,
                "/api/map": lambda: map_data(q["id"]),
                "/api/warps": lambda: warps_of(q["id"]),
                "/api/pair": lambda: pair_data(q["p"], q["s"])[1],
                "/atlas.png": lambda: (pair_data(q["p"], q["s"])[0], "image/png"),
            }
            if u.path not in routes:
                self.send(404, b"not found", "text/plain")
                return
            self.run(routes[u.path])

        def do_POST(self):
            if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                self.send(415, b"json only", "text/plain")
                return
            b = json.loads(self.rfile.read(int(self.headers.get("Content-Length", "0"))) or b"{}")

            def do_save():
                save(b)
                return {"near": near(b, b["new"]["joins"] if b.get("new") else None)}

            def do_discard():
                p = draft_path(b["map"])
                if p.exists():                       # kept, in case it was a slip
                    _write(BACKUPS / "discarded" / f"{time.strftime('%Y%m%d-%H%M%S')}-{p.name}", p.read_bytes())
                    p.unlink()
                return {}

            def do_plan(write=False):
                ds = list(all_drafts().values())
                if not ds:
                    raise EditError("there are no drafts")
                st, rep = plan(ds)
                if write:
                    if rep["files"] != b.get("files"):
                        raise EditError("the drafts or the game changed since that list was made; look at it again")
                    rep["id"] = commit(st, ds)
                return rep
            routes = {"/api/save": do_save, "/api/discard": do_discard, "/api/plan": do_plan,
                      "/api/apply": lambda: do_plan(True), "/api/undo": undo,
                      "/api/new": lambda: make_new(b["name"], b["like"], int(b["w"]), int(b["h"]), b.get("joins") or [])}
            if self.path not in routes:
                self.send(404, b"not found", "text/plain")
                return
            self.run(routes[self.path])

    return Handler


def serve(port: int = 8774, open_browser: bool = True):
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(port))
    url = f"http://127.0.0.1:{port}/"
    print(f"Map editor at {url}  (drafts in {DRAFTS}; Ctrl+C to stop)", flush=True)
    if open_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == "__main__":
    serve()

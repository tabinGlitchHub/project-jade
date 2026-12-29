"""Soaring map prototype (goal 13): the Hoenn overworld stitched from its maps and shrunk into a GBA tilemap.

The outdoor maps are placed on one grid by following their connections from Littleroot Town (up, down,
left, right; dive/emerge are another layer). Each map is drawn from its real metatiles, and each 16x16
metatile is shrunk to `px` pixels (8, 4 or 2), so the world comes out at 1/2, 1/4 or 1/8 of its walking
size. A gap between maps gets the border pattern (data/layouts/*/border.bin) of the nearest map, which is
what the game draws past that map's edge: trees around forest routes, water around sea routes.

Two shrink methods:
- avg:  the mean colour of each block (smooth, more colours);
- mode: the most common colour of each block (crisp, keeps the tilesets' own colours).

Then the result is forced into what a GBA background can show: 8x8 tiles, 4 bits per pixel, every tile
using one of 15 palettes of 15 colours (RGB555); one palette is kept free for the interface. The number of
unique tiles left over says how the game has to load the map (see `report`).

    py jade/tools/soarmap.py                 # all zoom levels and methods -> out/soar/, then the preview page
    py jade/tools/soarmap.py --px 4 --method mode
    py jade/tools/soarmap.py --page          # only rebuild out/soar/index.html
"""

from __future__ import annotations

import argparse
import base64
import json
import time
from collections import Counter, deque
from functools import lru_cache
from pathlib import Path

import numpy as np
from PIL import Image

import mapview as mv

ROOT = mv.ROOT
OUT = ROOT / "out" / "soar"
START = "MAP_LITTLEROOT_TOWN"
NUM_BG_PALS = 15                  # one of the 16 BG palettes is left for the interface
COLOURS_PER_PAL = 15              # colour 0 of each palette is the shared backdrop


# ------------------------------------------------------------------ world layout
# Off-grid places pasted in as islands (user, 2026-12-14: "all of them"), at their region-map position, with
# sea all round. Places behind a gate or door are not drawn, only marked at it (user, 2026-12-14: the player has to
# go through the gate anyway): the Safari Zone (Route 121's gate), Mt. Pyre (Route 122), Sky Pillar (Route 131).
# Sootopolis is the Route 126 crater, already drawn.
ISLANDS = [
    ("MAP_BATTLE_FRONTIER_OUTSIDE_WEST", "MAPSEC_BATTLE_FRONTIER"),
    ("MAP_SOUTHERN_ISLAND_EXTERIOR", "MAPSEC_SOUTHERN_ISLAND"),
]
ISLAND_REACH = 12     # metatiles: how far a pasted island's land may run on past its map before the sea
BEACH_MAP = "MAP_ROUTE109"  # whose tileset draws that beach and sea
ODD_COLOUR = 95       # RGB distance from every class's usual colour beyond which a metatile isn't learned
ROCK_REACH = 10       # metatiles: gap rock only this close to a map's own rock
SHORE = 2             # metatiles of open shore between the sea and gap forest or rock
CORRIDOR = 7          # metatiles: half the width of the flight corridor joining an island's bounds to the mainland
ISLAND_GAP = 6        # metatiles of open ground/sea kept between a pasted island and any map
MARGIN = 48           # metatiles around everything, so the camera never runs off the picture
# soar_paint.json stores world cells, so the world must not slide under them: START is pinned here (where it was when
# the user began painting) and the margin grows instead. world() stops if a map would come within MARGIN of the top
# or left edge, which would mean moving the painting.
ANCHOR = (168, 330)
# Seams where a loop may not break: the user's painting round Route 106 was drawn against these maps where they were,
# so the 2-metatile slide goes to Route 103 -> 110 instead (user, 2026-12-14, after Dewford's sea exit was blocked).
KEEP_SEAMS = {frozenset(p) for p in (("MAP_PETALBURG_CITY", "MAP_ROUTE104"), ("MAP_OLDALE_TOWN", "MAP_ROUTE102"),
                                     ("MAP_ROUTE102", "MAP_PETALBURG_CITY"))}
BOUND = 12            # the rider may fly at most this many metatiles from a map
# The user's hand-drawn metatiles over the gap fill (user, 2026-12-14: "just give me a tile maker tool and I will
# redraw them by hand"), written by `jade.py soarpaint` (jade/tools/soarpaint.py).
PAINT = ROOT / "jade" / "input" / "soar_paint.json"
STRETCH = ROOT / "jade" / "input" / "map_stretch.json"   # written by the map editor (mapedit.py)
# A soaring design brought back with soar_kit.py apply: when it's there, the gaps are drawn from it, not from PAINT's cells.
PLACES = ROOT / "jade" / "input" / "hidden_places.json"   # hidden maps in the gaps, reached only by soaring (G25-g)
DESIGN = ROOT / "jade" / "input" / "soar_design" / "cells.npz"
# How the gaps between maps are drawn. "border" (user, 2026-12-14, after the learned fill drew pond water, sand
# specks and broken trees): every gap cell repeats the nearest map's border pattern, as the first prototype did
# and as the game draws past a map's edge; the user draws the coasts by hand in `jade.py soarpaint`.
# "auto": the learned fill (learn/grow/legalize/paint below), kept for comparison.
# "region" (user, 2026-12-14: Dewford "looks very strange, revert everything back to vanilla map"): the same
# border patterns, but land or sea is read off Emerald's own region map (Town Map), so an island town whose border
# is trees (Dewford) sits in open sea as on the Town Map.
FILL = "region"
# Fog over everything outside the flight bounds, to show the walls: off (user, 2026-12-14: "remove the fog"),
# `--fog` uses it instead of the white haze below. The texture is the fog weather's (graphics/weather/fog_horizontal.png with fog.pal).
FOG_TEXTURE = ROOT / "graphics" / "weather" / "fog_horizontal.png"
FOG_EDGE = 0.28       # fog opacity right outside the wall: the wall is a clear line, the sea still shows through
FOG_FULL = 0.6        # the most it gets
FOG_RAMP = 6          # metatiles from the wall to the most
# White haze outside the flight bounds, so that players see the wall: on by default, `--no-haze` turns it off. Lighter since
# 2026-12-27 (user), so the land behind it shows; before, 0.3 at the wall to solid white 8 metatiles out.
HAZE_EDGE = 0.16      # white right outside the wall: the wall reads as a line
HAZE_FULL = 0.45      # the most it gets
HAZE_RAMP = 14        # metatiles from the wall to the most


JUNGLE = [14, 15, 22, 23, 29, 37, 198, 199, 206]                                      # and its small, dense ones
FOREST = list(range(468, 472)) + list(range(476, 480)) + list(range(484, 488))    # General's big trees
WATER_BEHAVIOURS = {"MB_POND_WATER", "MB_INTERIOR_DEEP_WATER", "MB_DEEP_WATER", "MB_WATERFALL",
                    "MB_SOOTOPOLIS_DEEP_WATER", "MB_OCEAN_WATER", "MB_SHALLOW_WATER", "MB_NO_SURFACING",
                    "MB_SEAWEED_NO_SURFACING", "MB_FAST_WATER", "MB_EASTWARD_CURRENT", "MB_WESTWARD_CURRENT",
                    "MB_NORTHWARD_CURRENT", "MB_SOUTHWARD_CURRENT", "MB_SEAWEED", "MB_DEEP_SEAWEED"}


# ------------------------------------------------------------------ maps the map editor lengthened (goal 25, G25-b)
@lru_cache(maxsize=None)
def stretch() -> dict:
    """What the map editor added, so the soaring map can leave it out: per map its size before ("w", "h"), its tiles
    before ("orig") and the rows/columns put in or taken out since ("ops"), and "as_before" (by hand) to draw it with its
    tiles before; the neighbours' offsets before
    ("offsets", by "MAP_A|side|MAP_B"); and the maps made in the editor ("hidden")."""
    d = json.loads(STRETCH.read_text(encoding="utf-8")) if STRETCH.exists() else {}
    return {"maps": d.get("maps", {}), "offsets": d.get("offsets", {}), "hidden": d.get("hidden", [])}


def rows_now(n: int, ops: list[dict], axis: str) -> list[int]:
    """For each row (axis y) or column (x) of the map now, which one it was before; -1 for an added one."""
    out = list(range(n))
    for op in ops:
        if op["axis"] == axis:
            at, k = op["at"], op["n"]
            out[at:at + max(0, -k)] = [-1] * max(0, k)
    return out


def drawn(m: str, x: int, y: int) -> tuple[int, int]:
    """Map coordinates -> where the soaring map draws that tile; an added one counts as the last before it.
    src/jade_soar.c does the same sum for take-off."""
    for op in reversed(stretch()["maps"].get(m, {}).get("ops", [])):
        v, at, n = (x if op["axis"] == "x" else y), op["at"], op["n"]
        if n > 0:
            v = v - n if v >= at + n else max(at - 1, 0) if v >= at else v
        elif v >= at:
            v -= n
        x, y = (v, y) if op["axis"] == "x" else (x, v)
    return x, y


def unstretched(blocks: np.ndarray, rec: dict) -> np.ndarray:
    """A map's tiles without its added rows and columns; removed ones come back as they were."""
    was = np.frombuffer(base64.b64decode(rec["orig"]), "<u2").reshape(rec["h"], rec["w"])
    cols, rows = rows_now(rec["w"], rec["ops"], "x"), rows_now(rec["h"], rec["ops"], "y")
    if blocks.shape != (len(rows), len(cols)):
        raise SystemExit(f"soarmap: a map is {blocks.shape[1]}x{blocks.shape[0]}, but {STRETCH.name} expects "
                         f"{len(cols)}x{len(rows)}. Was it resized outside the map editor?")
    out = was.copy()
    ry, rx = np.array([i for i, r in enumerate(rows) if r >= 0]), np.array([i for i, c in enumerate(cols) if c >= 0])
    out[np.ix_([rows[i] for i in ry], [cols[i] for i in rx])] = blocks[np.ix_(ry, rx)]
    return out


@lru_cache(maxsize=None)
def hidden_places() -> list[dict]:
    """The maps in the gaps between the routes (G25-g): "map", "x"/"y" where its corner sits on this map (metatiles), "land"
    the landing tile on it (left out for a second map joined to one), "flag" set on the first visit, "needs" a flag without which its landing isn't there at all, "blend": the tiles in
    soar_design/blend_mask.png are drawn (soar_kit.py blend), "sky": it floats above the map and isn't drawn on it; the game shows a small picture of it at its
    landing once "needs" is set (export_sky_isle). Of the others, their middle is drawn like a real map; their plain woods at the
    edge stay the gap's own, so no rectangle shows."""
    d = json.loads(PLACES.read_text(encoding="utf-8")) if PLACES.exists() else {}
    return d.get("places", [])


def soar_layout(m: str) -> mv.Layout:
    """The map as the soaring map draws it."""
    lay = mv.Layout(m)
    rec = stretch()["maps"].get(m)
    if rec:
        a = unstretched(np.array(lay.blocks, np.uint16).reshape(lay.height, lay.width), rec)
        if rec.get("as_before"):                        # its new shape was drawn for the new size: cut out, it ends in a straight line
            a = np.frombuffer(base64.b64decode(rec["orig"]), "<u2").reshape(rec["h"], rec["w"])
        lay.height, lay.width = a.shape
        lay.blocks = a.reshape(-1).tolist()
    return lay


def soar_connections(m: str) -> list[dict]:
    """The map's connections at their offsets before any lengthening, without the editor's own maps."""
    s = stretch()
    return [{**c, "offset": s["offsets"].get(f"{m}|{c['direction']}|{c['map']}", c["offset"])}
            for c in mv.map_json(m).get("connections") or [] if c["map"] not in s["hidden"]]


def near_visible(w: dict) -> dict[str, tuple[int, int]]:
    """Each map made in the editor -> the spot on the soaring map to take off from: where it is entered."""
    out_of_gap = {p["map"] for p in hidden_places()}         # those are drawn: take-off is right above the player
    hidden = [m for m in stretch()["hidden"] if m in mv.map_folders() and m not in out_of_gap]
    out: dict[str, tuple[int, int]] = {}

    def spot(m, x, y):
        if m in out:
            return out[m]
        if m in w["maps"]:
            x, y = drawn(m, x, y)
            return w["maps"][m]["x"] + x, w["maps"][m]["y"] + y
        return None
    for _ in hidden:                                     # a hidden map behind a hidden map: once more round
        for m in hidden:
            if m in out:
                continue
            j = mv.map_json(m)
            for c in j.get("connections") or []:
                if c["map"] not in mv.map_folders() or c["direction"] not in mv.DIRS:
                    continue
                (mw, mh), (nw, nh), o = mv_dims(m), mv_dims(c["map"]), -c["offset"]
                mid = max(0, min(o + (mw if c["direction"] in ("up", "down") else mh) // 2,
                                 (nw if c["direction"] in ("up", "down") else nh) - 1))
                at = {"up": (mid, nh - 1), "down": (mid, 0), "left": (nw - 1, mid), "right": (0, mid)}[c["direction"]]
                if p := spot(c["map"], *at):
                    out[m] = p
                    break
            else:
                for wv in j.get("warp_events") or []:
                    back = mv.map_json(wv["dest_map"]).get("warp_events") if wv["dest_map"] in mv.map_folders() else None
                    i = int(wv["dest_warp_id"]) if str(wv["dest_warp_id"]).isdigit() else -1
                    if back and 0 <= i < len(back) and (p := spot(wv["dest_map"], back[i]["x"], back[i]["y"])):
                        out[m] = p
                        break
    return out


def mv_dims(m: str) -> tuple[int, int]:
    lay = mv.layouts()[mv.map_json(m)["layout"]]
    return lay["width"], lay["height"]


def _dims(m: str) -> tuple[int, int]:
    rec = stretch()["maps"].get(m)
    return (rec["w"], rec["h"]) if rec else mv_dims(m)


def _delta(m: str, d: str, n: str, o: int) -> tuple[int, int]:
    """Where map n's corner sits relative to map m's, by m's connection (direction d, offset o)."""
    (mw, mh), (nw, nh) = _dims(m), _dims(n)
    return {"up": (o, -nh), "down": (o, mh), "left": (-nw, o), "right": (mw, o)}[d]


def _seam_weight(m: str, d: str, n: str, o: int) -> int:
    """How much a player sees of a seam: 10 for each place along it that is walkable ground on both sides (a
    path, a town's edge), 1 for each that is water on both sides (a sea route). Trees and cliffs count 0."""
    beh = mv.behaviors()
    water = {i for i, b in enumerate(beh) if b in WATER_BEHAVIOURS}
    la, lb = soar_layout(m), soar_layout(n)
    A = np.array(la.blocks).reshape(la.height, la.width)
    B = np.array(lb.blocks).reshape(lb.height, lb.width)
    if d in ("left", "right"):
        ys = [y for y in range(la.height) if 0 <= y - o < lb.height]
        ea = A[ys, la.width - 1 if d == "right" else 0]
        eb = B[[y - o for y in ys], 0 if d == "right" else lb.width - 1]
    else:
        xs = [x for x in range(la.width) if 0 <= x - o < lb.width]
        ea = A[la.height - 1 if d == "down" else 0, xs]
        eb = B[lb.height - 1 if d == "up" else 0, [x - o for x in xs]]

    def kind(lay, blk):
        _, attr = lay.metatile(int(blk) & 0x3FF)
        if attr & 0xFF in water:
            return "water"
        return "walk" if not (int(blk) >> 10 & 3) else "wall"
    ka = [kind(la, b) for b in ea]
    kb = [kind(lb, b) for b in eb]
    return sum(10 if a == b == "walk" else 1 if a == b == "water" else 0 for a, b in zip(ka, kb))


def stitch(start: str) -> tuple[dict, list]:
    """Maps reachable from `start` by connections: {id: (x, y, w, h)} relative to start, plus mismatches.

    Vanilla's connections don't add up round every loop: going round Route 104-109 or Rustboro-Mauville, a map's
    place disagrees by 2 metatiles. Every loop has to break somewhere. Each axis is placed on its own: a break may
    slide two maps along their seam, or leave a gap across it, but never overlap them; the set of breaks the player
    sees least (_seam_weight, KEEP_SEAMS) wins. Hoenn's two y loops share Route 103 -> 110, which takes the slide.
    Before this (user, 2026-12-14) it broke wherever the search came last: Route 107 over Dewford's sea exit,
    Verdanturf under Route 116, Route 114's pathoff Fallarbor's."""
    seen, q, records = {start}, deque([start]), []
    found = [start]                                     # discovery order: the maps' order everywhere after
    while q:
        m = q.popleft()
        for c in soar_connections(m):
            d, n, o = c["direction"], c["map"], c["offset"]
            if d not in ("up", "down", "left", "right"):
                continue
            records.append((m, d, n, o))
            if n not in seen:
                seen.add(n)
                found.append(n)
                q.append(n)
    seam = {r: _seam_weight(*r) + 10 ** 4 * (frozenset((r[0], r[2])) in KEEP_SEAMS) for r in records}
    edges, pairs_seen = [], set()
    for r in records:                                   # one record per pair of maps
        if frozenset((r[0], r[2])) not in pairs_seen:
            pairs_seen.add(frozenset((r[0], r[2])))
            edges.append(r)
    # x and y are placed separately. Vanilla's loops don't close, so on each axis one connection per loop can't
    # hold. Breaking it across a seam (y for up/down) leaves a gap, or an overlap that hides part of a map (never
    # allowed); along a seam it slides one map past the other. Each break costs how much the player sees of that
    # seam (_seam_weight), plus a little for a gap; the cheapest set of breaks wins.
    pos: dict[str, list[int]] = {}
    for axis in (0, 1):
        across = ("left", "right") if axis == 0 else ("up", "down")
        delta = {e: _delta(*e)[axis] for e in edges}

        def place(tree_edges):
            adj: dict[str, list] = {m: [] for m in seen}
            for e in tree_edges:
                adj[e[0]].append((e[2], delta[e]))
                adj[e[2]].append((e[0], -delta[e]))
            at = {start: 0}
            q = deque([start])
            while q:
                m = q.popleft()
                for n, dv in adj[m]:
                    if n not in at:
                        at[n] = at[m] + dv
                        q.append(n)
            return at

        def cost(at):
            total = 0
            for e in edges:
                m, d, n, o = e
                disc = at[n] - at[m] - delta[e]          # how far n sits from where this connection puts it
                if not disc:
                    continue
                if d in across:
                    further = d in ("down", "right")     # n lies beyond m along the axis
                    overlap = disc < 0 if further else disc > 0
                    total += 10 ** 6 if overlap else seam[e] + 5
                else:
                    total += seam[e]
            return total
        # start: a spanning tree with the connections across seams first, then the most visible
        order = sorted(edges, key=lambda e: (-(10 ** 6 * (e[1] in across) + seam[e]), e))
        parent = {m: m for m in seen}

        def root(a):
            while parent[a] != a:
                parent[a] = parent[parent[a]]
                a = parent[a]
            return a
        tree = set()
        for e in order:
            ra, rb = root(e[0]), root(e[2])
            if ra != rb:
                parent[ra] = rb
                tree.add(e)
        best = cost(place(tree))
        improved = True
        while improved and best:
            improved = False
            for e in [e for e in edges if e not in tree]:
                # the loop e closes: the tree path between its ends
                adj: dict[str, list] = {m: [] for m in seen}
                for t in tree:
                    adj[t[0]].append((t[2], t))
                    adj[t[2]].append((t[0], t))
                prev = {e[0]: None}
                q = deque([e[0]])
                while q:
                    m = q.popleft()
                    for n, t in adj[m]:
                        if n not in prev:
                            prev[n] = (m, t)
                            q.append(n)
                path, m = [], e[2]
                while prev[m]:
                    path.append(prev[m][1])
                    m = prev[m][0]
                for f in path:
                    trial = (tree - {f}) | {e}
                    c = cost(place(trial))
                    if c < best:
                        best, tree, improved = c, trial, True
                        break
                if improved:
                    break
        for m, v in place(tree).items():
            pos.setdefault(m, [0, 0])[axis] = v
    pos = {m: tuple(v) for m, v in pos.items()}
    mismatches, done = [], set()
    for r in sorted(records, key=lambda r: -seam[r]):
        m, d, n, o = r
        dx, dy = _delta(m, d, n, o)
        want = (pos[m][0] + dx, pos[m][1] + dy)
        if want != pos[n] and frozenset((m, n)) not in done:
            done.add(frozenset((m, n)))
            mismatches.append((m, n, pos[n], want))
    return {m: (*pos[m], *_dims(m)) for m in found}, mismatches   # same order every run (sets aren't)


def region_land() -> np.ndarray:
    """The region map (graphics/pokenav/region_map) as land (True) or sea (False) per pixel, cropped like the
    placer's: one cell of margin, so grid cell (0, 0) starts at pixel (8, 8). Sea is the blue water and the blue
    sea-route bands; markers and land routes count as land."""
    gfx = ROOT / "graphics" / "pokenav" / "region_map"
    tiles = Image.open(gfx / "map.png")
    data = (gfx / "map.bin").read_bytes()               # affine background: one byte per tile, 64 tiles wide
    img = Image.new("P", (512, 512))
    img.putpalette(tiles.getpalette())
    per_row = tiles.width // 8
    for i, t in enumerate(data):
        x, y, tx, ty = i % 64, i // 64, t % per_row, t // per_row
        img.paste(tiles.crop((tx * 8, ty * 8, tx * 8 + 8, ty * 8 + 8)), (x * 8, y * 8))
    a = np.array(img.convert("RGB").crop((0, 8, 30 * 8, 18 * 8)), np.int32)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    return ~((b > r + 40) & (b >= g))


def region_sections() -> dict:
    d = json.loads((ROOT / "src" / "data" / "region_map" / "region_map_sections.json").read_text(encoding="utf-8"))
    return {s["id"]: s for s in d["map_sections"] if "x" in s}


def world() -> dict:
    """Every outdoor map on one grid (metatiles, MARGIN included), the pasted islands, and mismatches."""
    maps, mismatches = stitch(START)
    secs = region_sections()
    # Fit world = a * region + b per axis from the stitched maps' region-map sections (centres).
    pts = []
    for m, (x, y, w, h) in maps.items():
        s = secs.get(mv.map_json(m)["region_map_section"])
        if s:
            pts.append((s["x"] + s["width"] / 2, s["y"] + s["height"] / 2, x + w / 2, y + h / 2))
    a = np.array(pts)
    fx = np.polyfit(a[:, 0], a[:, 2], 1)
    fy = np.polyfit(a[:, 1], a[:, 3], 1)
    rects = list(maps.values())
    groups = {m: "hoenn" for m in maps}
    for start, sec in ISLANDS:
        comp, mm = stitch(start)
        mismatches += mm
        x0 = min(v[0] for v in comp.values()); y0 = min(v[1] for v in comp.values())
        cw = max(v[0] + v[2] for v in comp.values()) - x0
        ch = max(v[1] + v[3] for v in comp.values()) - y0
        s = secs[sec]
        tx = int(np.polyval(fx, s["x"] + s["width"] / 2) - cw / 2)
        ty = int(np.polyval(fy, s["y"] + s["height"] / 2) - ch / 2)

        def free(ox, oy):
            return all(ox + cw + ISLAND_GAP <= x or x + w + ISLAND_GAP <= ox or
                       oy + ch + ISLAND_GAP <= y or y + h + ISLAND_GAP <= oy for x, y, w, h in rects)
        best = None
        for r in range(0, 200, 2):          # nearest free spot, ring by ring
            for dx in range(-r, r + 1, 2):
                for dy in (-r, r) if abs(dx) != r else range(-r, r + 1, 2):
                    if free(tx + dx, ty + dy):
                        best = (tx + dx, ty + dy)
                        break
                if best:
                    break
            if best:
                break
        for m, (x, y, w, h) in comp.items():
            maps[m] = (x - x0 + best[0], y - y0 + best[1], w, h)
            rects.append(maps[m])
            groups[m] = sec
    x0 = maps[START][0] - ANCHOR[0]
    y0 = maps[START][1] - ANCHOR[1]
    if min(v[0] for v in maps.values()) - MARGIN < x0 or min(v[1] for v in maps.values()) - MARGIN < y0:
        raise SystemExit("soarmap: a map now sits within MARGIN of the world's top/left edge; raising ANCHOR would "
                         "move every cell in soar_paint.json, so shift those cells by the same amount too")
    out = {m: {"x": x - x0, "y": y - y0, "w": w, "h": h, "group": groups[m]} for m, (x, y, w, h) in maps.items()}
    return {"maps": out,
            "width": max(v["x"] + v["w"] for v in out.values()) + MARGIN,
            "height": max(v["y"] + v["h"] for v in out.values()) + MARGIN,
            "mismatches": [{"from": a_, "to": b, "kept": list(k), "other": list(o)} for a_, b, k, o in mismatches]}


# ------------------------------------------------------------------ metatile drawing
class Pair:
    """A primary + secondary tileset: every metatile drawn once as a 16x16 RGB array."""

    def __init__(self, lay: mv.Layout):
        self.lay = lay
        self.cache: dict[int, np.ndarray] = {}
        self.tiles = {}
        self.pals = np.array([lay.palette(i) + [(0, 0, 0)] * (16 - len(lay.palette(i))) for i in range(16)],
                             dtype=np.uint8)[:, :16]

    def tile(self, n: int) -> np.ndarray:
        if n not in self.tiles:
            self.tiles[n] = np.array(self.lay.tile(n), dtype=np.uint8).reshape(8, 8)
        return self.tiles[n]

    def metatile(self, mid: int) -> np.ndarray:
        if mid in self.cache:
            return self.cache[mid]
        img = np.empty((16, 16, 3), np.uint8)
        img[:] = self.pals[0][0]
        mt, _ = self.lay.metatile(mid)
        if mt is not None:
            for k, entry in enumerate(mt):
                n, hf, vf, pal = entry & 0x3FF, entry >> 10 & 1, entry >> 11 & 1, entry >> 12 & 15
                t = self.tile(n)
                if hf:
                    t = t[:, ::-1]
                if vf:
                    t = t[::-1, :]
                oy, ox = ((k // 2) % 2) * 8, (k % 2) * 8
                sub = img[oy:oy + 8, ox:ox + 8]
                mask = t != 0
                sub[mask] = self.pals[pal][t[mask]]
        self.cache[mid] = img
        return img


def shrink(block: np.ndarray, px: int, method: str) -> np.ndarray:
    """16x16x3 -> px x px x3."""
    f = 16 // px
    b = block.reshape(px, f, px, f, 3).transpose(0, 2, 1, 3, 4).reshape(px, px, f * f, 3)
    if method == "avg":
        return (b.astype(np.float32).mean(axis=2) + 0.5).astype(np.uint8)
    out = np.empty((px, px, 3), np.uint8)
    for y in range(px):
        for x in range(px):
            cols, counts = np.unique(b[y, x], axis=0, return_counts=True)
            out[y, x] = cols[counts.argmax()]
    return out


# ------------------------------------------------------------------ terrain grid
WATER, LAND, TREE, ROCK = 0, 1, 2, 3
CLASS_NAMES = ["water", "land", "tree", "rock"]
N8 = ((-1, -1), (0, -1), (1, -1), (-1, 0), (1, 0), (-1, 1), (0, 1), (1, 1))
N4 = ((0, -1), (-1, 0), (1, 0), (0, 1))


def _value_noise(h: int, w: int, cell: int, rng) -> np.ndarray:
    """Smooth noise in [0, 1]: random values on a coarse grid, bilinear in between."""
    gh, gw = h // cell + 2, w // cell + 2
    g = rng.random((gh, gw)).astype(np.float32)
    ys = np.arange(h) / cell
    xs = np.arange(w) / cell
    y0 = ys.astype(int); x0 = xs.astype(int)
    fy = (ys - y0)[:, None]; fx = (xs - x0)[None, :]
    fy = fy * fy * (3 - 2 * fy); fx = fx * fx * (3 - 2 * fx)
    a = g[y0][:, x0]; b = g[y0][:, x0 + 1]; c = g[y0 + 1][:, x0]; d = g[y0 + 1][:, x0 + 1]
    return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy


def _box(a: np.ndarray, r: int) -> np.ndarray:
    """Sum of a over a (2r+1)^2 window (zero outside)."""
    p = np.pad(a, r).cumsum(0).cumsum(1)
    p = np.pad(p, ((1, 0), (1, 0)))
    n = 2 * r + 1
    return p[n:, n:] - p[:-n, n:] - p[n:, :-n] + p[:-n, :-n]


def _label(a: np.ndarray) -> tuple[np.ndarray, int]:
    """4-connected components of a boolean array: (labels, count), 0 = background."""
    H, W = a.shape
    lab = np.zeros((H, W), np.int32)
    n = 0
    for y0, x0 in zip(*np.nonzero(a)):
        if lab[y0, x0]:
            continue
        n += 1
        lab[y0, x0] = n
        q = deque([(y0, x0)])
        while q:
            y, x = q.popleft()
            for dx, dy in N4:
                ny, nx = y + dy, x + dx
                if 0 <= ny < H and 0 <= nx < W and a[ny, nx] and not lab[ny, nx]:
                    lab[ny, nx] = n
                    q.append((ny, nx))
    return lab, n


def _edge(a: np.ndarray) -> np.ndarray:
    """Cells of a with a 4-neighbour outside it."""
    p = np.pad(a, 1)
    inner = p[:-2, 1:-1] & p[2:, 1:-1] & p[1:-1, :-2] & p[1:-1, 2:]
    return a & ~inner


class Grid:
    """The world as metatile cells. Map cells keep their own metatile; gap cells get a terrain class grown
    from the map edges and are drawn with metatiles learned from how the real maps draw that neighbourhood."""

    def __init__(self, w: dict, seed: int = 7):
        self.w = w
        W, H = self.W, self.H = w["width"], w["height"]
        self.cls = np.full((H, W), -1, np.int8)
        self.pair = np.full((H, W), -1, np.int16)
        self.mid = np.zeros((H, W), np.int16)
        self.is_map = np.zeros((H, W), bool)
        self.src = np.full((H, W), -1, np.int16)            # gap cells: the map their terrain grew from
        self.pairs: list[Pair] = []
        self.pair_of: dict[tuple, int] = {}
        self.names = list(w["maps"])
        self.placed = np.zeros((H, W), bool)            # gap cells a hidden place draws (place_hidden)
        self.design = False                             # draw the gaps from DESIGN (terrain() sets it)
        self.borders = {}
        self.rng = np.random.default_rng(seed)
        self._colour = {}
        water = {"MB_POND_WATER", "MB_INTERIOR_DEEP_WATER", "MB_DEEP_WATER", "MB_WATERFALL",
                 "MB_SOOTOPOLIS_DEEP_WATER", "MB_OCEAN_WATER", "MB_SHALLOW_WATER", "MB_NO_SURFACING",
                 "MB_SEAWEED_NO_SURFACING", "MB_FAST_WATER", "MB_EASTWARD_CURRENT", "MB_WESTWARD_CURRENT",
                 "MB_NORTHWARD_CURRENT", "MB_SOUTHWARD_CURRENT", "MB_SEAWEED", "MB_DEEP_SEAWEED"}
        beh = mv.behaviors()
        self.water_ids = {i for i, n in enumerate(beh) if n in water}
        self._place_maps()

    # -- map cells
    def _pair_index(self, lay: mv.Layout) -> int:
        meta = mv.layouts()[lay.json["layout"]]
        key = (meta["primary_tileset"], meta["secondary_tileset"])
        if key not in self.pair_of:
            self.pair_of[key] = len(self.pairs)
            self.pairs.append(Pair(lay))
        return self.pair_of[key]

    def colour(self, p: int, mid: int) -> np.ndarray:
        k = (p, mid)
        if k not in self._colour:
            self._colour[k] = self.pairs[p].metatile(mid).reshape(-1, 3).mean(0)
        return self._colour[k]

    def classify(self, p: int, mid: int, collision: int) -> int:
        _, attr = self.pairs[p].lay.metatile(mid)
        if attr & 0xFF in self.water_ids:
            return WATER
        if not collision:
            return LAND
        r, g, b = self.colour(p, mid)
        return TREE if g > r + 6 and g >= b - 10 else ROCK

    def _place_maps(self):
        for i, (m, v) in enumerate(self.w["maps"].items()):
            lay = soar_layout(m)
            p = self._pair_index(lay)
            meta = mv.layouts()[lay.json["layout"]]
            bb = (ROOT / meta["border_filepath"]).read_bytes()
            self.borders[i] = (p, [int.from_bytes(bb[k:k + 2], "little") for k in range(0, 8, 2)])
            blocks = np.array(lay.blocks, np.int32).reshape(lay.height, lay.width)
            ys, xs = slice(v["y"], v["y"] + v["h"]), slice(v["x"], v["x"] + v["w"])
            self.mid[ys, xs] = blocks & 0x3FF
            self.pair[ys, xs] = p
            self.is_map[ys, xs] = True
            self.src[ys, xs] = i
            cls = np.empty((lay.height, lay.width), np.int8)
            for y in range(lay.height):
                for x in range(lay.width):
                    b = int(blocks[y, x])
                    cls[y, x] = self.classify(p, b & 0x3FF, b >> 10 & 3)
            self.cls[ys, xs] = cls

    def place_hidden(self):
        """The hidden places (G25-g) into the gaps: every tile but the plain woods more than 2 from anything else."""
        for p in hidden_places():
            if p.get("sky"):
                continue
            lay = mv.Layout(p["map"])
            k = self._pair_index(lay)
            mid = np.array(lay.blocks, np.int32).reshape(lay.height, lay.width) & 0x3FF
            if p.get("blend"):
                mask = np.array(Image.open(DESIGN.parent / "blend_mask.png").convert("L")) > 0
                ys, xs = np.nonzero(mask[p["y"]:p["y"] + lay.height, p["x"]:p["x"] + lay.width])
                self.pair[ys + p["y"], xs + p["x"]] = k
                self.mid[ys + p["y"], xs + p["x"]] = mid[ys, xs]
                self.placed[ys + p["y"], xs + p["x"]] = True
                continue
            wood = np.isin(mid, FOREST + JUNGLE)
            near = np.pad(~wood, 2)
            near = np.any([near[2 + dy:2 + dy + lay.height, 2 + dx:2 + dx + lay.width]
                           for dy in range(-2, 3) for dx in range(-2, 3)], axis=0)
            for y, x in zip(*np.nonzero(near & np.isin(mid, FOREST))):      # whole 2x2 trees
                y0, x0 = y - (int(mid[y, x]) >> 3 & 1), x - (int(mid[y, x]) & 1)
                near[max(y0, 0):y0 + 2, max(x0, 0):x0 + 2] = True
            ys, xs = np.nonzero(near)
            if self.is_map[ys + p["y"], xs + p["x"]].any():
                raise SystemExit(f"{PLACES.name}: {p['map']} lies over a real map")
            self.pair[ys + p["y"], xs + p["x"]] = k
            self.mid[ys + p["y"], xs + p["x"]] = mid[ys, xs]
            self.placed[ys + p["y"], xs + p["x"]] = True

    # -- learning: which metatile the real maps put in each neighbourhood
    def learn(self):
        from collections import Counter, defaultdict
        tables = defaultdict(Counter)
        H, W = self.H, self.W
        cls, isn = self.cls, self.is_map
        # Each class's usual colour; a metatile far from all four (lava rock, signs, flowers, roofs) is never
        # used to draw a gap: copied into a shore or cliff edge it shows as a speck.
        sums = np.zeros((4, 3)); cnt = np.zeros(4)
        for y, x in zip(*np.nonzero(isn)):
            if (y * 7 + x) % 5:
                continue
            c = int(cls[y, x])
            sums[c] += self.colour(int(self.pair[y, x]), int(self.mid[y, x])); cnt[c] += 1
        usual = sums / np.maximum(cnt, 1)[:, None]
        odd = {}
        for y in range(1, H - 1):
            for x in range(1, W - 1):
                if not isn[y, x]:
                    continue
                nb = tuple(int(cls[y + dy, x + dx]) for dx, dy in N8)
                if -1 in nb:
                    continue
                c = int(cls[y, x])
                n4 = (nb[1], nb[3], nb[4], nb[6])
                par = (x & 1, y & 1)
                p = int(self.pair[y, x])
                v = (p, int(self.mid[y, x]))
                if v not in odd:
                    col = self.colour(*v)
                    # reddish ones too (Route 112's lava rock and red flowers): pink rock is r - g ~ 40
                    odd[v] = (float(np.min(np.linalg.norm(usual - col, axis=1))) > ODD_COLOUR
                              or col[0] - col[1] > 75)
                if odd[v]:
                    continue
                # Per tileset pair first: tilesets draw a shore on different sides (some on the water cell,
                # some on the land cell), so mixing them leaves slivers and specks. Global keys are the fallback.
                for key in ((p, c, nb, par), (p, c, nb), (p, c, n4, par), (p, c, n4),
                            (c, nb, par), (c, nb), (c, n4, par), (c, n4)):
                    tables[key][v] += 1
        self.tables = tables

    # -- terrain for the gaps
    def grow(self):
        """Terrain for the gaps by a vote: every map cell votes for its class, weighted by a blur that fades
        with distance. Near a map the small blur decides (local detail); far away a larger one does. Each
        class gets its own smooth noise, so the borders between classes meander like a drawn coastline. A
        stray boulder on a sea route loses to the water around it instead of growing a spike."""
        import heapq
        H, W = self.H, self.W
        isn = self.is_map
        vote_cls = self.cls.copy()
        vote_cls[isn & (vote_cls == LAND)] = TREE              # open ground at a map's edge becomes forest
        # Only the stitched mainland votes: a pasted island's edge (Southern Island's forest) would grow land
        # round it. Islands get sea and a beach afterwards.
        self.island_idx = np.array([self.w["maps"][m]["group"] != "hoenn" for m in self.names])
        island_cells = isn & self.island_idx[np.maximum(self.src, 0)]
        voters = isn & ~island_cells
        mask = voters.astype(np.float32)
        onehot = [((vote_cls == k) & voters).astype(np.float32) for k in range(4)]

        def blur(a, r):
            for _ in range(3):
                a = _box(a, r) / float((2 * r + 1) ** 2)
            return a
        prob = np.zeros((4, H, W), np.float32)
        decided = np.zeros((H, W), bool)
        for r in (3, 6, 12, 24, 48):
            m = blur(mask, r)
            ok = (m > 0.04) & ~decided
            for k in range(4):
                pk = blur(onehot[k], r) / np.maximum(m, 1e-6)
                prob[k][ok] = pk[ok]
            decided |= ok
        prob[WATER][~decided] = 1.0
        # Three octaves; the slow one makes coasts far from any map (where two maps' votes are even and the split
        # would be a straight bisector) wander like the rest.
        for k in range(4):
            prob[k] += (0.22 * (_value_noise(H, W, 9, self.rng) - 0.5) + 0.12 * (_value_noise(H, W, 4, self.rng) - 0.5)
                        + 0.5 * (_value_noise(H, W, 40, self.rng) - 0.5))
        best = prob.argmax(0).astype(np.int8)
        # Rock stays close to the maps' own rock: a wide pink plateau between routes looks flat and drew straight
        # diagonal edges. Further out the gap is forest, the usual filler between Gen 3 routes.
        # The reach wanders with noise (half to one and a half ROCK_REACH), so the rock's edge isn't a straight
        # copy of a map's side.
        map_rock = (voters & (self.cls == ROCK)).astype(np.int32)
        rock_dist = np.full((H, W), 10 ** 6, np.int32)
        for r in range(2 * ROCK_REACH, 0, -1):
            rock_dist[_box(map_rock, r) > 0] = r
        reach = ROCK_REACH * (0.5 + _value_noise(H, W, 11, self.rng))
        best[(best == ROCK) & (rock_dist > reach)] = TREE
        gap = ~isn
        self.cls[gap] = best[gap]
        # remember the nearest map for each gap cell (its border pattern draws the interior)
        dist = np.full((H, W), 10 ** 9, np.int32)
        q = deque()
        for y, x in zip(*np.nonzero(isn)):
            dist[y, x] = 0
            q.append((y, x))
        src = self.src
        while q:
            y, x = q.popleft()
            for dx, dy in N4:
                ny, nx = y + dy, x + dx
                if 0 <= nx < W and 0 <= ny < H and dist[ny, nx] > dist[y, x] + 1:
                    dist[ny, nx] = dist[y, x] + 1
                    src[ny, nx] = src[y, x]
                    q.append((ny, nx))
        # Pasted islands: their maps cut the island off (Southern Island's forest and cliffs run off the top and
        # sides), so the island's own cells vote over a short reach and the sea takes over within ISLAND_REACH.
        near_island = gap & self.island_idx[np.maximum(src, 0)]
        imask = island_cells.astype(np.float32)
        ihot = [((vote_cls == k) & island_cells).astype(np.float32) for k in range(4)]
        iprob = np.zeros((4, H, W), np.float32)
        idec = np.zeros((H, W), bool)
        for r in (3, 6, 12):
            m = blur(imask, r)
            ok = (m > 0.04) & ~idec
            for k in range(4):
                pk = blur(ihot[k], r) / np.maximum(m, 1e-6)
                iprob[k][ok] = pk[ok]
            idec |= ok
        iprob[WATER][~idec] = 1.0
        iprob[WATER] += np.clip((dist - 3) / float(ISLAND_REACH - 3), 0, 2)
        for k in range(4):
            iprob[k] += 0.22 * (_value_noise(H, W, 9, self.rng) - 0.5) + 0.12 * (_value_noise(H, W, 4, self.rng) - 0.5)
        ibest = iprob.argmax(0).astype(np.int8)
        self.cls[near_island] = ibest[near_island]
        self.cls[near_island & (dist > ISLAND_REACH)] = WATER
        self.smooth()

    def smooth(self, passes: int = 3, radius: int = 2):
        """Majority filter on gap cells: rounds off jagged bits and removes specks."""
        gap = ~self.is_map
        for _ in range(passes):
            counts = np.stack([_box((self.cls == k).astype(np.int32), radius) for k in range(4)])
            best = counts.argmax(0).astype(np.int8)
            self.cls[gap] = best[gap]
        # Coasts in straight runs: a 45-degree coast is a sawtooth of corner tiles, which Gen 3 artists avoid.
        # The sea/land split is straightened along rows, then columns: a cell follows its row (column) when at
        # least 5 of the 7 cells around it agree.
        for axis in (1, 0, 1, 0):
            wat = (self.cls == WATER).astype(np.int32)
            k = np.ones(7, np.int32)
            run = np.apply_along_axis(lambda v: np.convolve(v, k, mode="same"), axis, wat)
            to_water = gap & (run >= 5) & (self.cls != WATER)
            to_land = gap & (run <= 2) & (self.cls == WATER)
            self.cls[to_water] = WATER
            self.cls[to_land] = LAND
        # Forest and rock never meet the sea head on: within SHORE cells of water they become open ground (a
        # shore). Two cells wide, so no shore cell touches forest and sea at once: real maps hardly ever draw
        # that, and drawing it from the fallback tables left specks along the coast.
        water = self.cls == WATER
        near = _box(water.astype(np.int32), SHORE) > 0
        self.cls[gap & near & ((self.cls == TREE) | (self.cls == ROCK))] = LAND

    def legalize(self, max_iter: int = 12) -> int:
        """Gap edge cells whose four sides make a pattern their tileset never draws (a one-cell spur, sand
        squeezed between forest and sea, a lone speck) take a neighbour's class that it does draw. Returns how
        many edge cells are still unknown to their tileset."""
        H, W = self.H, self.W
        cls = self.cls
        gap = ~self.is_map
        cell_pair = np.array([self.borders[i][0] for i in range(len(self.names))])[np.maximum(self.src, 0)]
        left = 0
        for _ in range(max_iter):
            pad = np.pad(cls, 1, mode="edge")
            same = np.ones((H, W), bool)
            for dx, dy in N4:
                same &= pad[1 + dy:1 + dy + H, 1 + dx:1 + dx + W] == cls
            changed = left = 0
            for y, x in zip(*np.nonzero(gap & ~same)):
                n4 = tuple(int(pad[1 + y + dy, 1 + x + dx]) for dx, dy in N4)
                p = int(cell_pair[y, x])
                if (p, int(cls[y, x]), n4) in self.tables:
                    continue
                left += 1
                for k in sorted(set(n4), key=n4.count, reverse=True):
                    if (p, k, n4) in self.tables:
                        cls[y, x] = k
                        changed += 1
                        break
            if not changed:
                break
        return left

    def paint(self):
        """Choose a metatile for every gap cell, from its nearest map's tileset first. Cells by the sea round a
        pasted island use BEACH_MAP's tileset: an island's own (Southern Island's) has no beach to learn from."""
        H, W = self.H, self.W
        cls = self.cls
        cell_pair = np.array([self.borders[i][0] for i in range(len(self.names))])[np.maximum(self.src, 0)]
        beach_pair = self.borders[self.names.index(BEACH_MAP)][0]
        by_sea = _box((cls == WATER).astype(np.int32), 1) > 0
        cell_pair[~self.is_map & self.island_idx[np.maximum(self.src, 0)] & by_sea] = beach_pair
        self.fallbacks = Counter()
        interior_default = {}
        for c in range(4):
            for par in ((0, 0), (1, 0), (0, 1), (1, 1)):
                t = self.tables.get((c, (c,) * 8, par))
                if t:
                    interior_default[(c, par)] = t.most_common(1)[0][0]
        border_cls = {}
        for i, (p, bl) in self.borders.items():
            border_cls[i] = [self.classify(p, b & 0x3FF, b >> 10 & 3) for b in bl]
        # Mountains: a height map inside rocky areas. The two rows under a step up are cliff face (General
        # 115/117, how Gen 3 draws a south-facing cliff); the rest is plateau top.
        elev = np.floor(_value_noise(H, W, 18, self.rng) * 4).astype(np.int8)
        face = np.zeros((H, W), bool)
        face[1:] |= elev[:-1] > elev[1:]
        face[2:] |= elev[:-2] > elev[2:]
        misses = 0
        for y in range(H):
            for x in range(W):
                if self.is_map[y, x]:
                    continue
                c = int(cls[y, x])
                par = (x & 1, y & 1)
                nb = tuple(int(cls[min(max(y + dy, 0), H - 1), min(max(x + dx, 0), W - 1)]) for dx, dy in N8)
                choice = None
                if c == ROCK and nb == (c,) * 8 and face[y, x]:
                    choice = (self.borders[max(int(self.src[y, x]), 0)][0], 115 if x & 1 else 117)
                elif nb == (c,) * 8:
                    s = int(self.src[y, x])
                    k = (y & 1) * 2 + (x & 1)
                    if s >= 0 and border_cls[s][k] == c:          # the nearest map's own border pattern
                        p, bl = self.borders[s]
                        choice = (p, bl[k] & 0x3FF)
                    else:
                        choice = interior_default.get((c, par))
                if choice is None:
                    n4 = (nb[1], nb[3], nb[4], nb[6])
                    p = int(cell_pair[y, x])
                    for level, key in enumerate(((p, c, nb, par), (p, c, nb), (p, c, n4, par), (p, c, n4),
                                                 (c, nb, par), (c, nb), (c, n4, par), (c, n4))):
                        t = self.tables.get(key)
                        if t:
                            choice = t.most_common(1)[0][0]
                            self.fallbacks[level] += 1
                            break
                if choice is None:
                    misses += 1
                    choice = interior_default.get((c, par)) or interior_default.get((c, (0, 0)))
                self.pair[y, x], self.mid[y, x] = choice
        return misses

    # -- the plain fill: each map's own border pattern
    def border_fill(self):
        """Every gap cell takes the border pattern (data/layouts/*/border.bin, 2x2) of its nearest map, lined up
        from that map's corner as the game does past a map's edge (fieldmap.c GetBorderBlockAt), so trees are
        whole. Where two maps' areas meet the seam is straight: the user draws the coasts by hand."""
        H, W = self.H, self.W
        dist = np.full((H, W), 10 ** 9, np.int32)
        src = self.src
        q = deque()
        for y, x in zip(*np.nonzero(self.is_map)):
            dist[y, x] = 0
            q.append((y, x))
        while q:
            y, x = q.popleft()
            for dx, dy in N4:
                ny, nx = y + dy, x + dx
                if 0 <= nx < W and 0 <= ny < H and dist[ny, nx] > dist[y, x] + 1:
                    dist[ny, nx] = dist[y, x] + 1
                    src[ny, nx] = src[y, x]
                    q.append((ny, nx))
        n = len(self.names)
        pairs = np.array([self.borders[i][0] for i in range(n)])
        blocks = np.array([self.borders[i][1] for i in range(n)])
        ox = np.array([self.w["maps"][m]["x"] for m in self.names])
        oy = np.array([self.w["maps"][m]["y"] for m in self.names])
        cls = np.array([[self.classify(int(pairs[i]), int(b) & 0x3FF, int(b) >> 10 & 3) for b in blocks[i]]
                        for i in range(n)])
        yy, xx = np.mgrid[0:H, 0:W]
        s = np.maximum(src, 0)
        k = ((xx - ox[s]) & 1) + ((yy - oy[s]) & 1) * 2
        gap = ~self.is_map
        self.pair[gap] = pairs[s][gap]
        self.mid[gap] = (blocks[s, k] & 0x3FF)[gap]
        self.cls[gap] = cls[s, k][gap]
        self.fallbacks = Counter()

    # -- the vanilla fill: land and sea from the region map
    def region_fill(self):
        """Gap cells are sea or land as Emerald's region map draws that spot, read through the nearest map's
        region-map section (its rectangle on the Town Map, stretched over the map and on past its edges). Land
        only next to a map whose border is land (a sea route never grows forest), drawn with the nearest such
        map's border pattern; sea with the nearest sea map's. Lined up from each map's corner like the game."""
        H, W = self.H, self.W
        self.border_fill()                                  # src (nearest map) and the plain patterns
        n = len(self.names)
        pairs = np.array([self.borders[i][0] for i in range(n)])
        blocks = np.array([self.borders[i][1] for i in range(n)])
        bcls = np.array([[self.classify(int(pairs[i]), int(b) & 0x3FF, int(b) >> 10 & 3) for b in blocks[i]]
                         for i in range(n)])
        water_map = (bcls == WATER).all(1)
        ox = np.array([self.w["maps"][m]["x"] for m in self.names])
        oy = np.array([self.w["maps"][m]["y"] for m in self.names])
        mw = np.array([self.w["maps"][m]["w"] for m in self.names])
        mh = np.array([self.w["maps"][m]["h"] for m in self.names])
        secs = region_sections()
        sec = np.array([[secs[s]["x"], secs[s]["y"], secs[s]["width"], secs[s]["height"]] if s in secs else [-1, -1, 1, 1]
                        for s in (mv.map_json(m)["region_map_section"] for m in self.names)], np.float32)
        land_px = region_land()                             # region map pixels, grid cell (0, 0) at pixel (8, 8)
        rh, rw = land_px.shape
        yy, xx = np.mgrid[0:H, 0:W]
        s = np.maximum(self.src, 0)
        u = (xx + 0.5 - ox[s]) / mw[s]
        v = (yy + 0.5 - oy[s]) / mh[s]
        rx = np.clip(((sec[s, 0] + u * sec[s, 2] + 1) * 8).astype(np.int32), 0, rw - 1)
        ry = np.clip(((sec[s, 1] + v * sec[s, 3] + 1) * 8).astype(np.int32), 0, rh - 1)
        land = land_px[ry, rx] & ~water_map[s] & (sec[s, 0] >= 0)
        gap = ~self.is_map
        # round off the region map's pixel steps
        for _ in range(2):
            land = _box(land.astype(np.int32), 2) > 12
        land &= gap

        def nearest(seed_maps):
            src = np.full((H, W), -1, np.int32)
            q = deque()
            for y, x in zip(*np.nonzero(self.is_map & seed_maps[s])):
                src[y, x] = self.src[y, x]
                q.append((y, x))
            while q:
                y, x = q.popleft()
                for dx, dy in N4:
                    ny, nx = y + dy, x + dx
                    if 0 <= nx < W and 0 <= ny < H and src[ny, nx] < 0:
                        src[ny, nx] = src[y, x]
                        q.append((ny, nx))
            return src
        for want, seed in ((True, ~water_map), (False, water_map)):
            if not seed.any():
                continue
            ns = nearest(seed)
            sel = gap & (land == want) & (ns >= 0)
            k = ((xx - ox[np.maximum(ns, 0)]) & 1) + ((yy - oy[np.maximum(ns, 0)]) & 1) * 2
            b = blocks[np.maximum(ns, 0), k]
            self.pair[sel] = pairs[np.maximum(ns, 0)][sel]
            self.mid[sel] = (b & 0x3FF)[sel]
            self.cls[sel] = bcls[np.maximum(ns, 0), k][sel]

    # -- the user's hand-drawn cells
    def pair_keys(self) -> list[tuple[str, str]]:
        """(primary, secondary) tileset symbols of each pair index."""
        keys = [None] * len(self.pairs)
        for k, i in self.pair_of.items():
            keys[i] = k
        return keys

    def apply_paint(self, paint: dict) -> tuple[int, int]:
        """Lay the user's cells (soar_paint.json) over the fill. Returns (cells drawn, cells skipped because
        their tileset pair is no longer on the map or the cell is off the world)."""
        names = [tuple(t) for t in paint.get("tilesets", [])]
        done = skipped = 0
        for x, y, t, mid in paint.get("cells", []):
            p = self.pair_of.get(names[t]) if 0 <= t < len(names) else None
            if p is None or not (0 <= x < self.W and 0 <= y < self.H):
                skipped += 1
                continue
            self.pair[y, x], self.mid[y, x] = p, mid
            done += 1
        return done, skipped

    # -- bounds
    def bounds(self, extra: list[dict] = ()) -> np.ndarray:
        """Cells the rider may fly over: within BOUND metatiles (a round reach) of a map or a Mirage spot."""
        H, W = self.H, self.W
        seed = self.is_map.copy()
        yy, xx = np.mgrid[0:H, 0:W]
        for s in extra:
            if s.get("map") is None:
                seed |= (xx - s["x"]) ** 2 + (yy - s["y"]) ** 2 <= MIRAGE_RADIUS ** 2
        out = np.zeros_like(seed)
        p = np.pad(seed, BOUND)
        for dy in range(-BOUND, BOUND + 1):
            for dx in range(-BOUND, BOUND + 1):
                if dx * dx + dy * dy <= BOUND * BOUND:
                    out |= p[BOUND + dy:BOUND + dy + H, BOUND + dx:BOUND + dx + W]
        # Every pocket of the bounds (a pasted island far out at sea) joins the largest one by a straight
        # corridor from its nearest point, or the rider could land there and never fly away.
        while True:
            lab, n = _label(out)
            if n <= 1:
                break
            sizes = np.bincount(lab.ravel())[1:]
            main = int(sizes.argmax()) + 1
            other = 1 + next(i for i in range(n) if i + 1 != main)
            a = np.argwhere(_edge(lab == main))[::3]
            b = np.argwhere(_edge(lab == other))
            best = None
            for k in range(0, len(b), 256):
                d = ((b[k:k + 256, None, :] - a[None, :, :]) ** 2).sum(-1)
                i, j = np.unravel_index(d.argmin(), d.shape)
                if best is None or d[i, j] < best[0]:
                    best = (d[i, j], b[k + i], a[j])
            (y0, x0), (y1, x1) = best[1], best[2]
            steps = int(max(abs(y1 - y0), abs(x1 - x0))) + 1
            for s in range(steps + 1):
                cy = y0 + (y1 - y0) * s / steps
                cx = x0 + (x1 - x0) * s / steps
                out |= (yy - cy) ** 2 + (xx - cx) ** 2 <= CORRIDOR ** 2
        return out

    # -- drawing
    def render(self, px: int, method: str) -> np.ndarray:
        img = np.zeros((self.H * px, self.W * px, 3), np.uint8)
        small = {}
        for y in range(self.H):
            for x in range(self.W):
                k = (int(self.pair[y, x]), int(self.mid[y, x]))
                if k not in small:
                    small[k] = shrink(self.pairs[k[0]].metatile(k[1]), px, method)
                img[y * px:(y + 1) * px, x * px:(x + 1) * px] = small[k]
        if self.design:                                 # the gaps from Claude Design's terrain picture
            import soar_kit
            soar_kit.lay(self, px, img)
        return img


# ------------------------------------------------------------------ landing spots and Mirage spots
# Mirage spots, from Serebii's ORAS pages (cited in ROADMAP goal 13):
#   https://www.serebii.net/omegarubyalphasapphire/soar.shtml ("Mirage Spots": type and "where")
#   https://www.serebii.net/omegarubyalphasapphire/legendary.shtml ("Mirage Spot Pokemon")
# ORAS logic (soar.shtml): "Once a day, you will find a random island on the outskirts of the Hoenn Region",
# "As each day passes, one island disappears and the next island re-appears." So the "daily" spots show one
# at a time; the legendary ones are always there (their encounter has conditions).
# (anchor map, side): side is a compass direction from the anchor; "SE"/"NE" alone mean the region's corner.
MIRAGE = [
    ("cave", "South of Pacifidlog", "MAP_PACIFIDLOG_TOWN", "S"),
    ("cave", "North of Route 132", "MAP_ROUTE132", "N"),
    ("cave", "North of Fallarbor", "MAP_FALLARBOR_TOWN", "N"),
    ("cave", "North of Fortree", "MAP_FORTREE_CITY", "N"),
    ("cave", "South East", "MAP_EVER_GRANDE_CITY", "S"),
    ("cave", "South of Route 107", "MAP_ROUTE107", "S"),
    ("cave", "North of Route 124", "MAP_ROUTE124", "N"),
    ("cave", "West of Rustboro", "MAP_RUSTBORO_CITY", "W"),
    ("forest", "North of Lilycove", "MAP_LILYCOVE_CITY", "N"),
    ("forest", "South of Route 132", "MAP_ROUTE132", "S"),
    ("forest", "East of Mossdeep", "MAP_MOSSDEEP_CITY", "E"),
    ("forest", "South of Route 109", "MAP_ROUTE109", "S"),
    ("forest", "North of Route 124", "MAP_ROUTE124", "N"),
    ("forest", "West of Route 114", "MAP_ROUTE114", "W"),
    ("forest", "West of Route 105", "MAP_ROUTE105", "W"),
    ("forest", "North of Route 111", "MAP_ROUTE111", "N"),
    ("island", "West of Dewford Town", "MAP_DEWFORD_TOWN", "W"),
    ("island", "West of Route 104", "MAP_ROUTE104", "W"),
    ("island", "Route 114", "MAP_ROUTE114", "E"),
    ("island", "Route 124", "MAP_ROUTE124", "W"),
    ("island", "Route 132", "MAP_ROUTE132", "S"),
    ("island", "South of Route 134", "MAP_ROUTE134", "S"),
    ("island", "South of Pacifidlog", "MAP_PACIFIDLOG_TOWN", "S"),
    ("island", "East of Shoal Cave", "MAP_ROUTE125", "E"),
    ("mountain", "East of Mossdeep", "MAP_MOSSDEEP_CITY", "E"),
    ("mountain", "North of Mossdeep", "MAP_MOSSDEEP_CITY", "N"),
    ("mountain", "South East", "MAP_EVER_GRANDE_CITY", "SE"),
    ("mountain", "North of Lilycove", "MAP_LILYCOVE_CITY", "N"),
    ("mountain", "West of Route 104", "MAP_ROUTE104", "W"),
    ("mountain", "South of Route 129", "MAP_ROUTE129", "S"),
    ("mountain", "South of Route 131", "MAP_ROUTE131", "S"),
    ("mountain", "North East", "MAP_ROUTE125", "NE"),
    ("crescent", "Crescent Isle", "MAP_ROUTE130", "S"),
]
LEGEND_SPOTS = [
    ("legend", "Nameless Cavern (near Sootopolis)", "MAP_ROUTE126", "N"),
    ("legend", "Pathless Plain (near Pacifidlog)", "MAP_PACIFIDLOG_TOWN", "N"),
    ("legend", "Fabled Cave (south-east of Mauville)", "MAP_MAUVILLE_CITY", "SE"),
    ("legend", "Gnarled Den (behind Mt. Chimney, near Fallarbor)", "MAP_FALLARBOR_TOWN", "NE"),
    ("legend", "Trackless Forest (east of Rustboro)", "MAP_RUSTBORO_CITY", "E"),
    ("sky", "Sky over south of Dewford (no landing)", "MAP_DEWFORD_TOWN", "S"),
]
MIRAGE_RADIUS = 7         # metatiles: the island drawn over the map when it is there
SPECIAL_FLAGS = {"MAP_BATTLE_FRONTIER_OUTSIDE_EAST": "FLAG_LANDMARK_BATTLE_FRONTIER",
                 "MAP_SOUTHERN_ISLAND_EXTERIOR": "FLAG_LANDMARK_SOUTHERN_ISLAND"}


def pretty_map(m: str) -> str:
    words = m.removeprefix("MAP_").split("_")
    out = " ".join(w.capitalize() for w in words)
    return out.replace("Route1", "Route 1")


def _clear_tile(m: str, near: tuple[float, float] | None = None) -> tuple[int, int] | None:
    """The safe, reachable land tile closest to `near` (map coords; default: the map's middle), with its
    8 neighbours also open, so the landing animation has room. On a lengthened map only the tiles the soaring
    map draws count, measured as it draws them, so the marker stays where it was."""
    info = mv.tile_info(m)
    w, h = info["width"], info["height"]
    unsafe = set(info["blocked"]) | set(info["water"]) | {int(k) for k in info["reasons"]}
    blocked = set(info["blocked"]) | set(info["water"])
    rec = stretch()["maps"].get(m)
    cols, rows = ((rows_now(rec["w"], rec["ops"], "x"), rows_now(rec["h"], rec["ops"], "y")) if rec
                  else (range(w), range(h)))
    (sw, sh) = _dims(m)
    cx, cy = drawn(m, *near) if near else ((sw - 1) / 2, (sh - 1) / 2)
    # room all round, else the 4 sides, else just the tile; last, a tile the walk check can't reach (an
    # island reached by Surf, which the player has by the time they get the Eon Flute)
    for around, bad in ((N8, unsafe | set(info["unreachable"])), (N4, unsafe | set(info["unreachable"])),
                        ((), unsafe | set(info["unreachable"])), (N4, unsafe), ((), unsafe)):
        best = None
        for i in range(w * h):
            if i in bad:
                continue
            x, y = i % w, i // w
            if not (1 <= x < w - 1 and 1 <= y < h - 1) or cols[x] < 0 or rows[y] < 0:
                continue
            if any((y + dy) * w + x + dx in blocked for dx, dy in around):
                continue
            d = (cols[x] - cx) ** 2 + (rows[y] - cy) ** 2
            if best is None or d < best[0]:
                best = (d, x, y)
        if best:
            return best[1], best[2]
    return None


def spots(w: dict, g: Grid) -> list[dict]:
    """Every marked place: towns and cities (vanilla Fly points and FLAG_VISITED_*), routes (one clear tile
    each, a new visited flag), the off-grid places, then the Mirage spots."""
    maps = w["maps"]
    heal = {h["id"]: h for h in json.loads((ROOT / "src" / "data" / "heal_locations.json").read_text(encoding="utf-8"))["heal_locations"]}
    out = []

    def add(kind, name, m, x, y, land=None, flag=None):
        v = maps[m]
        x, y = drawn(m, x, y)                           # land keeps the tile on the map itself
        out.append({"kind": kind, "name": name, "map": m, "x": v["x"] + x + 0.5, "y": v["y"] + y + 0.5,
                    "land": land, "flag": flag})

    towns = [m for m in maps if m.endswith("_TOWN") or m.endswith("_CITY")]
    for m in towns:
        hid = "HEAL_LOCATION_" + m.removeprefix("MAP_") + ("_BRENDANS_HOUSE" if m == "MAP_LITTLEROOT_TOWN" else "")
        h = heal[hid]
        add("town", pretty_map(m), m, h["x"], h["y"], {"map": m, "x": h["x"], "y": h["y"]},
            "FLAG_VISITED_" + m.removeprefix("MAP_"))
    # Sootopolis is inside the Route 126 crater: its spot is the crater's middle, landing at its Fly point.
    r126 = maps["MAP_ROUTE126"]
    sub = g.cls[r126["y"]:r126["y"] + r126["h"], r126["x"]:r126["x"] + r126["w"]]
    land = np.argwhere(sub != WATER)
    # the crater is the biggest land mass: take the densest 15x15 window
    dens = _box((sub != WATER).astype(np.int32), 7)
    cy, cx = np.unravel_index(dens.argmax(), dens.shape)
    h = heal["HEAL_LOCATION_SOOTOPOLIS_CITY"]
    add("town", "Sootopolis City", "MAP_ROUTE126", int(cx), int(cy),
        {"map": "MAP_SOOTOPOLIS_CITY", "x": h["x"], "y": h["y"]}, "FLAG_VISITED_SOOTOPOLIS_CITY")
    del land

    for m in sorted(x for x in maps if x.startswith("MAP_ROUTE")):
        t = _clear_tile(m)
        if t:
            add("route", pretty_map(m), m, *t, {"map": m, "x": t[0], "y": t[1]},
                "FLAG_JADE_VISITED_" + m.removeprefix("MAP_"))
    # off-grid places
    h = heal["HEAL_LOCATION_BATTLE_FRONTIER_OUTSIDE_EAST"]
    add("special", "Battle Frontier", "MAP_BATTLE_FRONTIER_OUTSIDE_EAST", h["x"], h["y"],
        {"map": "MAP_BATTLE_FRONTIER_OUTSIDE_EAST", "x": h["x"], "y": h["y"]}, "FLAG_LANDMARK_BATTLE_FRONTIER")
    h = heal["HEAL_LOCATION_SOUTHERN_ISLAND_EXTERIOR"]
    add("special", "Southern Island", "MAP_SOUTHERN_ISLAND_EXTERIOR", h["x"], h["y"],
        {"map": "MAP_SOUTHERN_ISLAND_EXTERIOR", "x": h["x"], "y": h["y"]}, "FLAG_LANDMARK_SOUTHERN_ISLAND")
    for m, door_map, name, flag in (("MAP_ROUTE131", "MAP_SKY_PILLAR_ENTRANCE", "Sky Pillar", "FLAG_LANDMARK_SKY_PILLAR"),
                                    ("MAP_ROUTE122", "MAP_MT_PYRE_1F", "Mt. Pyre", "FLAG_JADE_VISITED_ROUTE122"),
                                    ("MAP_ROUTE121", "MAP_ROUTE121_SAFARI_ZONE_ENTRANCE", "Safari Zone", "FLAG_JADE_VISITED_ROUTE121")):
        door = next(e for e in mv.map_json(m)["warp_events"] if e["dest_map"] == door_map)
        t = _clear_tile(m, (door["x"], door["y"] + 1))
        add("special", name, m, t[0], t[1], {"map": m, "x": t[0], "y": t[1]}, flag)
    # A route whose only clear land is an off-grid place's (Route 122 is the sea round Mt. Pyre) would put two
    # markers on one tile and hide one: the place's marker stands for the route. 7 metatiles = two marker radii
    # (SPOT_RADIUS 14 px in src/jade_soar.c at 4 px per metatile).
    specials = [s for s in out if s["kind"] == "special"]
    out = [s for s in out if s["kind"] != "route" or
           all((s["x"] - p["x"]) ** 2 + (s["y"] - p["y"]) ** 2 >= 7 ** 2 for p in specials)]

    secs = {s["id"]: s.get("name", "") for s in json.loads((ROOT / "src" / "data" / "region_map" / "region_map_sections.json")
                                                    .read_text(encoding="utf-8"))["map_sections"]}
    for p in hidden_places():                               # G25-g
        if "land" not in p:
            continue
        (x, y), m = p["land"], p["map"]
        out.append({"kind": "hidden", "name": secs[mv.map_json(m)["region_map_section"]], "map": m, "x": p["x"] + x + 0.5,
                    "y": p["y"] + y + 0.5, "land": {"map": m, "x": x, "y": y}, "flag": p["flag"], "needs": p.get("needs")})

    # Mirage spots: just outside the anchor map on the named side, nudged clear of every map.
    rects = [(v["x"], v["y"], v["w"], v["h"]) for v in maps.values()]
    placed = []
    dirs = {"N": (0, -1), "S": (0, 1), "E": (1, 0), "W": (-1, 0), "NE": (1, -1), "SE": (1, 1)}

    def clear(x, y):
        r = MIRAGE_RADIUS + 3
        if any(x + r > rx and x - r < rx + rw and y + r > ry and y - r < ry + rh for rx, ry, rw, rh in rects):
            return False
        return all((x - px) ** 2 + (y - py) ** 2 >= (2 * MIRAGE_RADIUS + 2) ** 2 for px, py in placed)
    for kind, name, anchor, side in MIRAGE + LEGEND_SPOTS:
        v = maps[anchor]
        dx, dy = dirs[side]
        n = (dx * dx + dy * dy) ** 0.5
        ux, uy = dx / n, dy / n                    # outwards
        px_, py_ = -uy, ux                         # sideways
        bx = v["x"] + v["w"] / 2 + dx * v["w"] / 2
        by = v["y"] + v["h"] / 2 + dy * v["h"] / 2
        found = None
        for d in range(MIRAGE_RADIUS + 4, MIRAGE_RADIUS + 90, 2):
            for s_ in (0, 6, -6, 12, -12, 18, -18, 24, -24, 30, -30):
                x, y = bx + ux * d + px_ * s_, by + uy * d + py_ * s_
                if clear(x, y):
                    found = (x, y)
                    break
            if found:
                break
        x, y = found
        placed.append((x, y))
        out.append({"kind": kind, "name": name, "map": None, "x": round(x, 1), "y": round(y, 1),
                    "land": None, "flag": None, "anchor": anchor, "daily": kind not in ("legend", "sky")})
    return out


# ------------------------------------------------------------------ GBA constraints
RED = 15                         # and a red one this many times as much
MAJOR, MAJOR_SHARE = 8, .002     # a colour on this share of the picture weighs 1 + MAJOR times as much
SHADES, SHADE_NEAR = 100, 20     # how many of the commonest colours are kept exact, and from how near a palette colour
HUE = 2.2               # how much more a wrong hue counts than a wrong brightness


def _kmeans(points: np.ndarray, weights: np.ndarray, k: int, iters: int = 12, seed: int = 0) -> np.ndarray:
    points = points.astype(np.float32)
    uniq = np.unique(points, axis=0)
    if len(uniq) <= k:
        return uniq
    rng = np.random.default_rng(seed)
    centres = points[rng.choice(len(points), k, replace=False, p=weights / weights.sum())]
    for _ in range(iters):
        d = ((points[:, None, :] - centres[None, :, :]) ** 2).sum(-1)
        lab = d.argmin(1)
        for c in range(k):
            sel = lab == c
            if sel.any():
                centres[c] = (points[sel] * weights[sel, None]).sum(0) / weights[sel].sum()
            else:
                centres[c] = points[d.min(1).argmax()]
    return centres


def gba_quantize(img: np.ndarray, rounds: int = 16) -> tuple[np.ndarray, dict]:
    """Force img (H, W multiples of 8) into 4bpp tiles with NUM_BG_PALS palettes of COLOURS_PER_PAL colours.
    A tile counts by a power of how often it is there: a roof matters next to a thousand tiles of sea. A wrong hue counts
    more than a wrong brightness (HUE), or autumn's red and gold trees meet in one brown."""
    H, W = img.shape[:2]
    c5 = (img >> 3).astype(np.int32)                                    # RGB555 per channel 0-31
    code = c5[..., 0] << 10 | c5[..., 1] << 5 | c5[..., 2]
    tiles = code.reshape(H // 8, 8, W // 8, 8).transpose(0, 2, 1, 3).reshape(-1, 64)
    ut, inverse, freq = np.unique(tiles, axis=0, return_inverse=True, return_counts=True)
    inverse, n = inverse.reshape(-1), len(ut)
    weight = freq.astype(np.float32) ** 0.7
    every = np.arange(1 << 15)
    rgb = np.stack([every >> 10, every >> 5 & 31, every & 31], -1).astype(np.float32)
    space = (np.full((3, 3), 1 / 3) + HUE * (np.eye(3) - 1 / 3)).astype(np.float32)     # brightness kept, hue stretched
    back, lev = np.linalg.inv(space), rgb.astype(np.int32) // 8
    rgb = rgb @ space                                                   # distances from here on are measured in it
    k = min(NUM_BG_PALS, n)
    every5 = np.stack([every >> 10, every >> 5 & 31, every & 31], -1)
    # The colours that cover much of the picture (grass, sea, woods) count more: where two palettes draw the same grass in
    # two greens, the border between their tiles shows as a square.
    area = np.bincount(code.reshape(-1), minlength=1 << 15)
    major = 1 + MAJOR * np.minimum(1, area / (area.sum() * MAJOR_SHARE)).astype(np.float32)
    major[every5[:, 0] - every5[:, 1:].max(1) >= 12] *= RED             # red roofs (Poke Centers): few, but looked for

    def miss(pal):                                                      # squared error of all 32768 colours with this palette
        return ((rgb ** 2).sum(1)[:, None] - 2 * rgb @ pal.T + (pal ** 2).sum(1)).min(1)

    def fit(sel, start):
        """The best 15 colours for these tiles, from the last round's."""
        use = np.bincount(ut[sel].reshape(-1), np.repeat(weight[sel], 64), 1 << 15)
        ids = np.nonzero(use)[0]
        pts, w = rgb[ids], use[ids].astype(np.float32) * major[ids]
        c = start
        if c is None:                                                   # start: colours far from those already taken
            c = pts[[w.argmax()]]
            while len(c) < COLOURS_PER_PAL:
                c = np.vstack([c, pts[(miss(c)[ids] * w).argmax()]])
        for _ in range(6):
            lab = ((c ** 2).sum(1) - 2 * pts @ c.T).argmin(1)
            tot = np.bincount(lab, w, len(c))
            new = np.stack([np.bincount(lab, w * pts[:, q], len(c)) for q in range(3)], -1)
            c = np.where(tot[:, None] > 0, new / np.maximum(tot, 1e-9)[:, None], c)
            for j in np.nonzero(tot == 0)[0]:                           # an unused place goes to the worst-drawn colour
                c[j] = pts[(miss(c)[ids] * w).argmax()]
        return c.astype(np.float32)

    common = np.argsort(-area)[:SHADES]

    def same_shades(pal):
        """A palette colour that nearly is one of the picture's most common colours becomes exactly it, so that every palette
        draws it alike."""
        pal, free = pal.copy(), np.ones(len(pal), bool)
        for c in common:
            d = ((pal @ space - rgb[c]) ** 2).sum(1)
            j = int(d.argmin())
            if free[j] and d[j] <= SHADE_NEAR:
                pal[j], free[j] = (c >> 10, c >> 5 & 31, c & 31), False
        return pal

    # Start: group tiles by a coarse colour histogram (4 levels a channel).
    hist = np.zeros((n, 64), np.float32)
    np.add.at(hist, (np.repeat(np.arange(n), 64), (lev[:, 0] * 16 + lev[:, 1] * 4 + lev[:, 2])[ut].reshape(-1)), 1 / 64)
    groups = _kmeans(hist, weight, k, iters=10)
    assign = ((hist[:, None, :] - groups[None]) ** 2).sum(-1).argmin(1)

    pals, best = [None] * k, None
    for r in range(rounds):
        for p in range(k):
            sel = np.nonzero(assign == p)[0]
            if len(sel) == 0:                                           # an empty palette takes the worst-drawn tiles
                sel, pals[p] = np.argsort(-(err.min(1) * weight))[:60], None
            pals[p] = fit(sel, pals[p])
        whole = [same_shades(np.clip(np.round(p @ back), 0, 31).astype(np.float32)) for p in pals]
        err = np.stack([(miss(p @ space) * major)[ut].sum(1) for p in whole], 1)
        assign = err.argmin(1)                                          # each tile to the palette that draws it best
        total = float((err.min(1) * weight).sum())
        if best is None or total < best[0]:
            best = (total, assign.copy(), np.stack(whole))
        # now and then the palette whose loss costs the least makes room for the worst-drawn tiles
        if r % 3 == 2 and r < rounds - 4 and k > 1:
            two = np.sort(err, 1)
            cost = np.bincount(assign, (two[:, 1] - two[:, 0]) * weight, k)
            p = int(cost.argmin())
            assign[assign == p] = np.where(np.arange(k) == p, np.inf, err[assign == p]).argmin(1)
            bad = np.argsort(-(err.min(1) * weight))[:max(60, n // 100)]
            assign[bad], pals[p] = p, None
    _, assign, pals = best

    out = np.empty((n, 64, 3), np.float32)
    uidx = np.zeros((n, 64), np.uint8)                                   # colour 1-15 of each pixel
    for p in range(k):
        c = pals[p] @ space
        near = ((c ** 2).sum(1) - 2 * rgb @ c.T).argmin(1)
        sel = assign == p
        uidx[sel] = near[ut[sel]] + 1
        out[sel] = pals[p][near[ut[sel]]]
    q = out[inverse].reshape(H // 8, W // 8, 8, 8, 3).transpose(0, 2, 1, 3, 4).reshape(H, W, 3)
    q8 = (q * 8 + q // 4).astype(np.uint8)                              # RGB555 back to 8 bits

    # Unique 4bpp tiles after quantising, counting flips as the same tile (the GBA can flip tiles).
    qt = q.reshape(H // 8, 8, W // 8, 8, 3).transpose(0, 2, 1, 3, 4).reshape(-1, 8, 8, 3).astype(np.uint8)
    keys = set()
    for t in np.unique(qt.reshape(len(qt), -1), axis=0).reshape(-1, 8, 8, 3):
        keys.add(min(t.tobytes(), t[:, ::-1].tobytes(), t[::-1].tobytes(), t[::-1, ::-1].tobytes()))
    cells = len(qt)
    stats = {
        "cells": cells,
        "unique_tiles_before": int(n),
        "unique_tiles": len(keys),
        "rom_bytes_tiles": len(keys) * 32,
        "rom_bytes_map": cells * 2,
        "error_rms": float(np.sqrt(((q8.astype(np.float32) - img) ** 2).mean())),
    }
    # for the export: per 8x8 cell (row-major) its palette and its 64 colour indices
    stats["_cell_pal"] = assign[inverse].astype(np.uint8)
    stats["_cell_idx"] = uidx[inverse]
    stats["_pals"] = pals.astype(np.uint8)
    return q8, stats


# ------------------------------------------------------------------ outputs
def wall_alpha(inside: np.ndarray, px: int, edge: float, full: float, ramp_len: int, smooth: bool = False) -> np.ndarray:
    """Per pixel opacity outside the flight bounds: `edge` right at the wall, rising to `full` over `ramp_len`
    metatiles (smoothstep if `smooth`). Pixels inside are 0, so the wall stays a sharp line."""
    H, W = inside.shape
    R = ramp_len
    dist = np.full((H, W), np.inf, np.float32)
    pad = np.pad(inside, R)
    for dy in range(-R, R + 1):
        for dx in range(-R, R + 1):
            r = (dx * dx + dy * dy) ** 0.5
            if r <= R:
                np.minimum(dist, np.where(pad[R + dy:R + dy + H, R + dx:R + dx + W], r, np.inf), out=dist)
    ramp = np.clip((np.minimum(dist, R) - 1) / (R - 1), 0, 1)
    if smooth:
        ramp = ramp * ramp * (3 - 2 * ramp)
    alpha = np.where(inside, 0.0, edge + (full - edge) * ramp).astype(np.float32)
    a = np.repeat(np.repeat(alpha, px, 0), px, 1)
    for ax in (0, 1):                                       # soften the steps between metatiles
        c = np.cumsum(np.pad(a, [(px, px) if i == ax else (0, 0) for i in range(2)], mode="edge"), axis=ax)
        h = px // 2                                         # centred window of px pixels
        lo = c.take(range(px - h - 1, a.shape[ax] + px - h - 1), axis=ax)
        hi = c.take(range(px + h - 1, a.shape[ax] + px + h - 1), axis=ax)
        a = (hi - lo) / px
    out_px = ~np.repeat(np.repeat(inside, px, 0), px, 1)
    return np.where(out_px, np.maximum(a, edge), 0.0)


def haze(img: np.ndarray, inside: np.ndarray, px: int) -> np.ndarray:
    """White outside the flight bounds: HAZE_EDGE at the wall, HAZE_FULL from HAZE_RAMP metatiles out."""
    a = wall_alpha(inside, px, HAZE_EDGE, HAZE_FULL, HAZE_RAMP, smooth=True)[..., None]
    return (img.astype(np.float32) * (1 - a) + 255.0 * a + 0.5).astype(np.uint8)


def fog(img: np.ndarray, inside: np.ndarray, px: int) -> np.ndarray:
    """Lay the fog weather's texture over every cell outside the flight bounds: FOG_EDGE thick right at the
    wall, thickening to FOG_FULL over FOG_RAMP metatiles. Cells inside stay clear, so the wall is a sharp line."""
    a = wall_alpha(inside, px, FOG_EDGE, FOG_FULL, FOG_RAMP)
    src = Image.open(FOG_TEXTURE)
    tex = np.array(src.convert("RGB"), np.float32)
    lum = tex.mean(-1)
    lum = (lum - lum.min()) / max(float(lum.max() - lum.min()), 1.0)
    th, tw = tex.shape[:2]
    ys, xs = np.arange(img.shape[0]) % th, np.arange(img.shape[1]) % tw
    tex_full = tex[ys[:, None], xs[None, :]]
    a = np.clip(a * (0.8 + 0.4 * lum[ys[:, None], xs[None, :]]), 0, 0.95)[..., None]
    return (img.astype(np.float32) * (1 - a) + tex_full * a + 0.5).astype(np.uint8)


def build(px: int, method: str, g: Grid, inside: np.ndarray | None = None, overlay: str = "haze", season: str = "summer") -> dict:
    t = time.time()
    if season == "summer":
        img = g.render(px, method)
    else:
        import soar_seasons
        img = soar_seasons.render(g, season)
    if inside is not None and overlay == "fog":
        img = fog(img, inside, px)
    elif inside is not None and overlay == "haze":
        img = haze(img, inside, px)
    # pad to whole 8x8 tiles with sea from the right/bottom edge
    H, W = img.shape[:2]
    ph, pw = -H % 8, -W % 8
    if ph or pw:
        img = np.pad(img, ((0, ph), (0, pw), (0, 0)), mode="edge")
    name = f"zoom{16 // px}_{method}" + ("" if season == "summer" else f"_{season}")
    Image.fromarray(img).save(OUT / f"{name}_raw.png")
    q, stats = gba_quantize(img)
    Image.fromarray(q).save(OUT / f"{name}_gba.png")
    stats.update(name=name, px=px, method=method, width_px=int(img.shape[1]), height_px=int(img.shape[0]),
                 seconds=round(time.time() - t, 1))
    print(f"{name}: {img.shape[1]}x{img.shape[0]} px, {stats['cells']} cells, "
          f"{stats['unique_tiles_before']} -> {stats['unique_tiles']} unique tiles "
          f"({stats['rom_bytes_tiles'] // 1024} KiB tiles + {stats['rom_bytes_map'] // 1024} KiB map), "
          f"rms {stats['error_rms']:.1f}, {stats['seconds']}s", flush=True)
    return stats


GFX_DIR = ROOT / "graphics" / "jade_soar"
SPOTS_H = ROOT / "src" / "data" / "jade_soar_spots.h"
CONST_H = ROOT / "include" / "constants" / "jade_soar.h"
KIND_CONST = {"town": "JADE_SOAR_SPOT_TOWN", "route": "JADE_SOAR_SPOT_ROUTE", "special": "JADE_SOAR_SPOT_SPECIAL",
              "hidden": "JADE_SOAR_SPOT_HIDDEN"}
# Route visited flags (goal 13): FLAG_JADE_VISITED_ROUTE101..134 take unused flags 0x284-0x29F and 0x2B4-0x2B9.


def _write(path: Path, data) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + ".tmp")
    if isinstance(data, bytes):
        tmp.write_bytes(data)
    else:
        tmp.write_text(data, encoding="utf-8", newline="\n")
    for i in range(20):                                     # Windows: a build's sync may be reading the old file just now
        try:
            tmp.replace(path)
            return
        except PermissionError:
            if i == 19:
                raise
            time.sleep(.5)


def build_seasons(g: Grid, inside: np.ndarray, overlay: str) -> dict:
    """The map in all four seasons, one process each. Each has its own tiles: with shared ones and four sets of palettes,
    15 colours a tile were too few and autumn's red and gold trees came out as one orange."""
    from concurrent.futures import ProcessPoolExecutor
    from soar_seasons import SEASONS
    with ProcessPoolExecutor(len(SEASONS)) as pool:
        jobs = {s: pool.submit(build, 4, "avg", g, inside, overlay, s) for s in SEASONS}
        return {s: j.result() for s, j in jobs.items()}


def export_picture(stats: dict, season: str) -> int:
    """A season's tiles, map and palettes in graphics/jade_soar/."""
    W8, H8 = stats["width_px"] // 8, stats["height_px"] // 8
    cell_idx, cell_pal = stats["_cell_idx"], stats["_cell_pal"]
    tiles: dict[bytes, int] = {}
    tile_data = bytearray()
    cells = np.zeros(W8 * H8, np.uint32)
    for i in range(W8 * H8):
        a = cell_idx[i].reshape(8, 8)
        variants = ((a, 0, 0), (a[:, ::-1], 1, 0), (a[::-1], 0, 1), (a[::-1, ::-1], 1, 1))
        canon, hf, vf = min(variants, key=lambda v: v[0].tobytes())
        key = np.ascontiguousarray(canon).tobytes()
        if key not in tiles:
            tiles[key] = len(tiles)
            c = np.ascontiguousarray(canon)
            tile_data += bytes((c[:, 0::2] | (c[:, 1::2] << 4)).astype(np.uint8).reshape(-1))
        cells[i] = tiles[key] | hf << 16 | vf << 17 | int(cell_pal[i]) << 20
    pals = stats["_pals"]
    pal_data = bytearray()
    for p in range(NUM_BG_PALS):
        cols = [(0, 0, 0)] + [tuple(int(v) for v in pals[min(p, len(pals) - 1)][c]) for c in range(COLOURS_PER_PAL)]
        for r, gg, b in cols:
            pal_data += (r | gg << 5 | b << 10).to_bytes(2, "little")
    if len(tiles) > 0x10000:
        raise SystemExit("soarmap: too many tiles for map.bin's 16 bits")
    _write(GFX_DIR / f"tiles_{season}.bin", bytes(tile_data))
    _write(GFX_DIR / f"map_{season}.bin", cells.astype("<u4").tobytes())
    _write(GFX_DIR / f"palettes_{season}.bin", bytes(pal_data))
    print(f"exported {season}: {len(tiles)} tiles ({len(tile_data) // 1024} KiB), map {W8}x{H8} ({W8 * H8 * 4 // 1024} KiB)")
    return len(tiles)


def export_sky_isle() -> None:
    """The floating island's picture on the soaring screen (G25-k): four 64x64 sprites (top left, top right,
    bottom left, bottom right) and 16 colours, spring to winter."""
    from soar_seasons import SEASONS, sky_isle
    tiles, pals = bytearray(), bytearray()
    for s in SEASONS:
        a, pal = sky_isle(s)
        for part in range(4):
            for tile in range(64):
                y, x = (part >> 1) * 64 + (tile >> 3) * 8, (part & 1) * 64 + (tile & 7) * 8
                t = a[y:y + 8, x:x + 8]
                tiles += bytes((t[:, 0::2] | (t[:, 1::2] << 4)).reshape(-1))
        for r, g, b in pal:
            pals += (r >> 3 | (g >> 3) << 5 | (b >> 3) << 10).to_bytes(2, "little")
    _write(GFX_DIR / "sky_isle.bin", bytes(tiles))
    _write(GFX_DIR / "sky_isle_palettes.bin", bytes(pals))


def export(seasons: dict, w: dict, g: Grid, inside: np.ndarray, sp: list[dict]) -> None:
    """The game's copy of the soaring map (G13): graphics/jade_soar/*.bin, the spot table and the sizes."""
    W8, H8 = seasons["summer"]["width_px"] // 8, seasons["summer"]["height_px"] // 8
    for s, stats in seasons.items():
        export_picture(stats, s)
    export_sky_isle()
    bits = np.packbits(inside.reshape(-1).astype(np.uint8), bitorder="little")
    _write(GFX_DIR / "bounds.bin", bits.tobytes())

    _write(CONST_H, f"""// Generated by jade/tools/soarmap.py (goal 13, soaring). Do not edit; rerun the tool.
#ifndef GUARD_CONSTANTS_JADE_SOAR_H
#define GUARD_CONSTANTS_JADE_SOAR_H

#define JADE_SOAR_PX_PER_METATILE 4
#define JADE_SOAR_WORLD_WIDTH  {w["width"]}   // metatiles
#define JADE_SOAR_WORLD_HEIGHT {w["height"]}
#define JADE_SOAR_MAP_WIDTH  {W8}   // 8x8 tiles
#define JADE_SOAR_MAP_HEIGHT {H8}
#define JADE_SOAR_NUM_PALS   {NUM_BG_PALS}

#define JADE_SOAR_SPOT_TOWN    0
#define JADE_SOAR_SPOT_ROUTE   1
#define JADE_SOAR_SPOT_SPECIAL 2
#define JADE_SOAR_SPOT_HIDDEN  3   // no marker and "???" until the first visit

#endif // GUARD_CONSTANTS_JADE_SOAR_H
""")
    export_spots(w, sp)
    print(f"exported: bounds {len(bits) // 1024} KiB, "
          f"{sum(1 for s in sp if s['kind'] in KIND_CONST)} spots -> {GFX_DIR.relative_to(ROOT)}, {SPOTS_H.relative_to(ROOT)}")


def export_spots(w: dict, sp: list[dict]) -> None:
    """The landing spots and where every map sits, for src/jade_soar.c. `--spots` rewrites only this (a few seconds):
    enough after a map was lengthened, as the picture leaves the added part out."""
    secs = {s["id"]: s for s in json.loads((ROOT / "src" / "data" / "region_map" / "region_map_sections.json").read_text(encoding="utf-8"))["map_sections"]}
    special_names = {"Battle Frontier": "BATTLE FRONTIER", "Southern Island": "SOUTHERN ISLAND", "Sky Pillar": "SKY PILLAR",
                     "Mt. Pyre": "MT. PYRE", "Safari Zone": "SAFARI ZONE", "Sootopolis City": "SOOTOPOLIS CITY"}
    lines = ["// Generated by jade/tools/soarmap.py (goal 13, soaring). Do not edit; rerun the tool.",
             "// Landing spots: position on the soaring map (pixels), the flag that says the place was visited,",
             "// and where the player lands.", "",
             "static const struct JadeSoarSpot sJadeSoarSpots[] =", "{"]
    for s in sp:
        if s["kind"] not in KIND_CONST:
            continue                                   # Mirage spots come with their maps (later step)
        if s["name"] in special_names:
            name = special_names[s["name"]]
        else:
            name = secs[mv.map_json(s["map"])["region_map_section"]]["name"]
        l = s["land"]
        lines += ["    {",
                  f"        .x = {int(round(s['x'] * 4))}, .y = {int(round(s['y'] * 4))},",
                  f"        .kind = {KIND_CONST[s['kind']]},",
                  f"        .flag = {s['flag']},",
                  *([f"        .needs = {s['needs']},"] if s.get("needs") else []),
                  f"        .landMap = {l['map']}, .landX = {l['x']}, .landY = {l['y']},",
                  f"        .name = COMPOUND_STRING(\"{name}\"),",
                  "    },"]
    # G13-f: the Mirage spots, one of them out a day (src/jade_mirage.c); their islands are sprites (soar_mirage_gfx.py)
    types = {"cave": "JADE_MIRAGE_CAVE", "forest": "JADE_MIRAGE_FOREST", "island": "JADE_MIRAGE_ISLAND", "mountain": "JADE_MIRAGE_MOUNTAIN"}
    lines += ["};", "", "// The Mirage spots (G13-f): their middle on the soaring map (pixels) and type, in the order of MIRAGE in soarmap.py.",
              "static const struct JadeSoarMirage sJadeSoarMirages[] =", "{"]
    lines += [f"    {{{int(round(s['x'] * 4))}, {int(round(s['y'] * 4))}, {types[s['kind']]}}}, // {s['name']}"
              for s in sp if s["kind"] in types]
    lines += ["};", "", "// Where each stitched map sits on the soaring map (metatiles), to start soaring above the player.",
              "static const struct JadeSoarMapPos sJadeSoarMapPos[] =", "{"]
    for m, v in w["maps"].items():
        lines.append(f"    {{{m}, {v['x']}, {v['y']}}},")
    lines += [f"    {{{p['map']}, {p['x']}, {p['y']}}}, // hidden" for p in hidden_places()]
    lines += ["};", "", "// Rows and columns the map editor put in (n > 0) or took out of a map, last change first: this map leaves",
              "// them out, so take-off counts back to the tile it does draw (jade/input/map_stretch.json).",
              "static const struct JadeSoarStretch sJadeSoarStretches[] =", "{"]
    for m, rec in sorted(stretch()["maps"].items()):
        if m in w["maps"]:
            lines += [f"    {{{m}, {'TRUE' if op['axis'] == 'y' else 'FALSE'}, {op['at']}, {op['n']}}},"
                      for op in reversed(rec["ops"])]
    lines += ["    {MAP_UNDEFINED},", "};", "", "// Maps made in the map editor aren't drawn here: take-off starts where they are entered.",
              "static const struct JadeSoarMapPos sJadeSoarHiddenPos[] =", "{"]
    lines += [f"    {{{m}, {x}, {y}}}," for m, (x, y) in sorted(near_visible(w).items())]
    lines += ["    {MAP_UNDEFINED},"]
    lines += ["};", "", "// Routes and hidden places whose first visit sets a flag, for landing there later.",
              "static const struct JadeSoarRouteFlag sJadeSoarRouteFlags[] =", "{"]
    for m in sorted(x for x in w["maps"] if x.startswith("MAP_ROUTE")):
        lines.append(f"    {{{m}, FLAG_JADE_VISITED_{m.removeprefix('MAP_')}}},")
    lines += [f"    {{{p['map']}, {p['flag']}}}," for p in hidden_places()]
    lines += ["};", ""]
    _write(SPOTS_H, "\n".join(lines))


def stand_in_sprite() -> None:
    """out/soar/player.png: Brendan's surfing frames over the surf blob (down, up, left), a stand-in for
    the player on Latios until that sprite is drawn."""
    def load(p):
        src = Image.open(ROOT / p)
        im = src.convert("RGBA")
        a = np.array(im)
        a[np.array(src) == 0, 3] = 0
        return Image.fromarray(a)
    player = load("graphics/object_events/pics/people/brendan/surfing.png")
    blob = load("graphics/field_effects/pics/surf_blob.png")
    out = Image.new("RGBA", (96, 32), (0, 0, 0, 0))
    for i, (pf, bf) in enumerate(((0, 0), (2, 1), (4, 2))):
        out.alpha_composite(blob.crop((bf * 32, 0, bf * 32 + 32, 32)), (i * 32, 0))
        out.alpha_composite(player.crop((pf * 32, 0, pf * 32 + 32, 32)), (i * 32, -3))
    out.save(OUT / "player.png")


def page() -> Path:
    stats = json.loads((OUT / "stats.json").read_text(encoding="utf-8"))
    data = {"world": {"width": stats["world"]["width"], "height": stats["world"]["height"],
                      "maps": [{"id": m, **v} for m, v in stats["world"]["maps"].items()]},
            "builds": stats["builds"], "spots": stats["spots"], "bounds": stats["bounds"]}
    html = (Path(__file__).parent / "soarmap_page.html").read_text(encoding="utf-8")
    out = OUT / "index.html"
    out.write_text(html.replace("/*DATA*/null", json.dumps(data)), encoding="utf-8", newline="\n")
    return out


def apply_bounds(inside: np.ndarray, paint: dict, is_map: np.ndarray) -> np.ndarray:
    """The user's wall edits (soar_paint.json "bounds", from the painter's Walls tool) over the computed bounds.
    The maps' own cells always stay inside (every landing spot and take-off point is on one), and the picture's
    outermost ring always stays outside."""
    b = paint.get("bounds") or {}
    out = inside.copy()
    H, W = out.shape
    for x, y in b.get("add", []):
        if 0 <= x < W and 0 <= y < H:
            out[y, x] = True
    for x, y in b.get("remove", []):
        if 0 <= x < W and 0 <= y < H:
            out[y, x] = False
    out |= is_map
    out[0, :] = out[-1, :] = False
    out[:, 0] = out[:, -1] = False
    return out


def open_gaps(inside: np.ndarray) -> np.ndarray:
    """No walls inside the region (user, 2026-12-27: secret places that only soaring reaches): the flight area plus every gap
    it encloses, and the notch east of Route 111 with the gorge in it, up to the coast. The outer wall stays."""
    lab, _ = _label(~inside)
    outer = np.unique(np.r_[lab[0], lab[-1], lab[:, 0], lab[:, -1]])
    out = inside | ~np.isin(lab, outer)
    out[48:200, 286:330] = True
    return out


def check_one_piece(inside: np.ndarray) -> None:
    lab, n = _label(inside)
    if n > 1:
        sizes = np.bincount(lab.ravel())[1:]
        main = int(sizes.argmax()) + 1
        where = []
        for k in range(1, n + 1):
            if k != main:
                ys, xs = np.nonzero(lab == k)
                where.append(f"{len(ys)} cells around metatile {int(xs.mean())}, {int(ys.mean())}")
        raise SystemExit("the flight bounds are in pieces, cut off from the main one (a trap, or out of reach): " + "; ".join(where)
                         + ". Join them in the painter's Walls tool.")


def load_paint(path: Path | None = None) -> dict:
    path = path or PAINT
    if path.exists():
        return json.loads(path.read_text(encoding="utf-8"))
    return {"version": 1, "tilesets": [], "cells": [], "patches": []}


def terrain(w: dict, paint: bool = True) -> tuple[Grid, dict]:
    """The world's metatiles: the maps, the gap fill, then (paint) the user's hand-drawn cells on top."""
    g = Grid(w)
    if FILL == "region":
        g.region_fill()
        info = {"left": 0, "misses": 0}
    elif FILL == "border":
        g.border_fill()
        info = {"left": 0, "misses": 0}
    else:
        g.learn()
        g.grow()
        info = {"left": g.legalize(), "misses": g.paint()}
    if paint and DESIGN.exists():
        g.design = True                                 # replaces the painted cells; their file is left alone
    elif paint:
        info["painted"] = g.apply_paint(load_paint())
    g.place_hidden()
    return g, info


def main() -> None:
    global PAINT, FILL
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--px", type=int, nargs="*", default=[4], help="pixels per metatile (8, 4, 2); G13-a chose 4")
    ap.add_argument("--method", nargs="*", default=["avg"], choices=["mode", "avg"], help="G13-a chose avg")
    ap.add_argument("--raw", action="store_true", help="skip the GBA colour pass (quick look at the terrain)")
    ap.add_argument("--page", action="store_true", help="only rebuild the preview page from out/soar/stats.json")
    ap.add_argument("--export", action="store_true",
                    help="write the game's data, in all four seasons: graphics/jade_soar/*.bin, src/data/jade_soar_spots.h, "
                         "include/constants/jade_soar.h")
    ap.add_argument("--spots", action="store_true", help="only rewrite src/data/jade_soar_spots.h (the picture stays)")
    ap.add_argument("--no-paint", action="store_true", help=f"leave out the hand-drawn cells ({PAINT.name})")
    ap.add_argument("--paint", help=f"hand-drawn cells from this file instead of {PAINT.relative_to(ROOT)}")
    ap.add_argument("--fog", action="store_true", help="fog outside the flight bounds instead of the white haze")
    ap.add_argument("--no-haze", action="store_true", help="no white haze outside the flight bounds")
    ap.add_argument("--fill", choices=["region", "border", "auto"], default=FILL,
                    help="gaps: land/sea from the region map with map borders (default), map borders only, "
                         "or the learned fill")
    args = ap.parse_args()
    if args.paint:
        PAINT = Path(args.paint).resolve()
    FILL = args.fill
    OUT.mkdir(parents=True, exist_ok=True)
    if args.page:
        stand_in_sprite()
        print("preview page:", page())
        return
    w = world()
    print(f"{len(w['maps'])} maps, world {w['width']}x{w['height']} metatiles; "
          f"{len(w['mismatches'])} connection mismatches")
    for mm in w["mismatches"]:
        print(f"  {mm['from']} -> {mm['to']}: placed at {mm['kept']}, this connection says {mm['other']}")
    if args.spots:
        export_spots(w, spots(w, Grid(w)))
        print("wrote", SPOTS_H.relative_to(ROOT))
        return
    t = time.time()
    g, info = terrain(w, paint=not args.no_paint)
    left, misses = info["left"], info["misses"]
    print("edge cells by table level (own tileset 8/4 neighbours, then any tileset):", dict(sorted(g.fallbacks.items())))
    if "painted" in info:
        print(f"hand-drawn cells ({PAINT.name}): {info['painted'][0]} drawn, {info['painted'][1]} skipped")
    sp = spots(w, g)
    inside = g.bounds(sp)
    if not args.no_paint:
        inside = open_gaps(apply_bounds(inside, load_paint(), g.is_map))
    check_one_piece(inside)
    print(f"terrain ({FILL} fill): {len(getattr(g, 'tables', ()))} learned neighbourhoods, {left} edge cells still unknown to their tileset, "
          f"{misses} gap cells without a match, "
          f"{inside.mean() * 100:.0f}% of the picture inside the flight bounds, {time.time() - t:.1f}s", flush=True)
    if args.raw:
        Image.fromarray(g.render(args.px[0], args.method[0])).save(OUT / "terrain_raw.png")
        print("wrote", OUT / "terrain_raw.png")
        return
    overlay = "fog" if args.fog else ("none" if args.no_haze else "haze")
    if args.export:
        seasons = build_seasons(g, inside, overlay)
        export(seasons, w, g, inside, sp)
        results = [seasons["summer"]]
    else:
        results = [build(px, m, g, inside, overlay) for px in args.px for m in args.method]
    for r in results:
        for k in [k for k in r if k.startswith("_")]:
            del r[k]
    stats_path = OUT / "stats.json"
    old = {"builds": {r["name"]: r for r in results}, "world": w}
    # flight bounds, one run-length list per row: [inside?, length, length, ...] starting with outside
    rows = []
    for row in inside:
        runs, cur, n = [], False, 0
        for v in row:
            if bool(v) != cur:
                runs.append(n)
                cur, n = bool(v), 0
            n += 1
        runs.append(n)
        rows.append(runs)
    old["bounds"] = rows
    old["spots"] = sp
    tmp = stats_path.with_suffix(".tmp")
    tmp.write_text(json.dumps(old, indent=1), encoding="utf-8", newline="\n")
    tmp.replace(stats_path)
    stand_in_sprite()
    print("preview page:", page())


if __name__ == "__main__":
    main()

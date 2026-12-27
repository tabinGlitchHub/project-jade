"""Where the player can walk on the soaring map's real maps, and which tiles read as walkable ground.

Used by soar_design_pack.py (the bounds/ folder for Claude Design) and soar_design_import.py (rule M10).

map_classes(w) gives every world cell a class:
    GAP      not on a real map;
    BLOCKED  the map cell's collision bit is set (trees, rock, cliffs, buildings, fences);
    WALK     open ground the player can reach;
    SURF     water the player can reach (by Surf);
    LEDGE    a one-way jump ledge;
    SCENERY  open ground or water nothing reaches (behind a tree wall, say): looks open, but isn't player space.

open_edges() lists the real-map cells where player space (WALK, LEDGE or SURF) touches the gap. Where a map
this one connects to lies a few cells straight out (between_maps), the gap is a seam the player crosses in the
game (keep the ground going); everywhere else the gap is behind the playable area and must read as a barrier.

tile_roles(w) says, for every metatile, what vanilla's maps use it as: the share of its cells that are walkable
ground, water and blocked. A tile is "walk" when most of its cells are open, non-water ground.
"""
from __future__ import annotations

from collections import Counter
from functools import lru_cache

import numpy as np

import mapview as mv
import soarmap as sm

GAP, BLOCKED, WALK, SURF, LEDGE, SCENERY = -1, 0, 1, 2, 3, 4
NAMES = {GAP: "gap", BLOCKED: "blocked", WALK: "walk", SURF: "surf", LEDGE: "ledge", SCENERY: "scenery"}
SIDES = {"up": (0, -1, "N"), "down": (0, 1, "S"), "left": (-1, 0, "W"), "right": (1, 0, "E")}
REACH = 8          # a connected map this close straight out: the gap is a seam between maps, not behind them


def _water(name: str) -> bool:
    return "WATER" in name and "SHALLOW" not in name and name != "MB_PUDDLE"


def _map_cells(m: str):
    """(layout, blocked set without ledges, ledges, water, behaviour names per cell)."""
    lay = sm.soar_layout(m)
    beh = mv.behaviors()
    blocked, ledges, water = set(), set(), set()
    names = []
    for i, block in enumerate(lay.blocks):
        _, attr = lay.metatile(block & 0x3FF)
        name = beh[attr & 0xFF] if (attr & 0xFF) < len(beh) else ""
        names.append(name)
        if name.startswith("MB_JUMP_"):
            ledges.add(i)
        elif block & 0xC00:
            blocked.add(i)
        elif _water(name):
            water.add(i)
    return lay, blocked, ledges, water, names


def map_classes(w: dict) -> np.ndarray:
    H, W = w["height"], w["width"]
    out = np.full((H, W), GAP, np.int8)
    for m, v in w["maps"].items():
        lay, blocked, ledges, water, _ = _map_cells(m)
        elevation = [b >> 12 for b in lay.blocks]
        reach = mv.reach(lay, lay.json, blocked, water, elevation)
        for i in range(lay.width * lay.height):
            if i in blocked:
                c = BLOCKED
            elif i in ledges:
                c = LEDGE
            elif i not in reach:
                c = SCENERY
            else:
                c = SURF if i in water else WALK
            out[v["y"] + i // lay.width, v["x"] + i % lay.width] = c
    return out


def open_edges(w: dict, cls: np.ndarray) -> list[dict]:
    """Runs of player-space map cells that touch the gap: map, side, the cells, land or water, and whether the
    map has a connection that way (then the gap sits between two maps the player walks between)."""
    H, W = cls.shape
    owner = np.full((H, W), -1, np.int16)
    ids = list(w["maps"])
    for k, v in enumerate(w["maps"].values()):
        owner[v["y"]:v["y"] + v["h"], v["x"]:v["x"] + v["w"]] = k
    runs = []
    for m, v in w["maps"].items():
        conns = {}
        for c in sm.soar_connections(m):
            conns.setdefault(c.get("direction"), set()).add(c.get("map"))

        def between(x, y, dx, dy, d) -> bool:
            """Another map this one connects to that way lies within REACH cells straight out."""
            for s in range(1, REACH + 1):
                nx, ny = x + dx * s, y + dy * s
                if not (0 <= nx < W and 0 <= ny < H):
                    return False
                if owner[ny, nx] >= 0:
                    return ids[owner[ny, nx]] in conns.get(d, ())
            return False
        for d, (dx, dy, side) in SIDES.items():
            # the map's edge row/column on that side
            if dx:
                xs = [v["x"] + (v["w"] - 1 if dx > 0 else 0)] * v["h"]
                ys = list(range(v["y"], v["y"] + v["h"]))
            else:
                ys = [v["y"] + (v["h"] - 1 if dy > 0 else 0)] * v["w"]
                xs = list(range(v["x"], v["x"] + v["w"]))
            cur = None
            for x, y in zip(xs, ys):
                nx, ny = x + dx, y + dy
                c = int(cls[y, x])
                kind = None
                if 0 <= nx < W and 0 <= ny < H and cls[ny, nx] == GAP and c in (WALK, LEDGE, SURF):
                    kind = ("water" if c == SURF else "land", between(x, y, dx, dy, d))
                if kind and cur and (cur["kind"], cur["between_maps"]) == kind:
                    cur["cells"].append([x, y])
                    continue
                if cur:
                    runs.append(cur)
                cur = {"map": m, "name": _pretty(m), "side": side, "kind": kind[0], "between_maps": kind[1],
                       "cells": [[x, y]]} if kind else None
            if cur:
                runs.append(cur)
    return runs


def _pretty(m: str) -> str:
    import soarmap as sm
    return sm.pretty_map(m)


@lru_cache(maxsize=1)
def _role_counts(maps: tuple[str, ...]) -> dict:
    counts: dict[tuple, Counter] = {}
    for m in maps:
        lay, blocked, ledges, water, _ = _map_cells(m)
        lj = mv.layouts()[lay.json["layout"]]
        sec = lj["secondary_tileset"]
        for i, block in enumerate(lay.blocks):
            mid = block & 0x3FF
            key = ("General", mid) if mid < 512 else (sec, mid)
            r = "blocked" if i in blocked else "ledge" if i in ledges else "water" if i in water else "walk"
            counts.setdefault(key, Counter())[r] += 1
    return counts


def tile_roles(w: dict) -> dict[tuple[str, int], dict]:
    """{(secondary tileset or "General", metatile): {"role", "walk", "water", "blocked", "ledge", "cells"}}:
    shares of vanilla outdoor-map cells using that tile. role = the largest share."""
    out = {}
    for key, c in _role_counts(tuple(sorted(w["maps"]))).items():
        n = sum(c.values())
        shares = {k: round(c[k] / n, 2) for k in ("walk", "water", "blocked", "ledge")}
        out[key] = {"role": max(shares, key=shares.get), **shares, "cells": n}
    return out


def role_of(roles: dict, sec: str, mid: int) -> str | None:
    r = roles.get(("General", mid) if mid < 512 else (sec, mid))
    return r["role"] if r else None

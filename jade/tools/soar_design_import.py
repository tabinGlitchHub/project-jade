"""Check a Claude Design handover for the soaring map and merge it into the user's painting.

    py jade/tools/soar_design_import.py HANDOVER.zip|FOLDER            # check only: report + previews
    py jade/tools/soar_design_import.py HANDOVER.zip|FOLDER --apply    # check, then merge into soar_paint.json

The handover format is jade/docs/design/SOAR_MAP_HANDOVER.md (in the pack as HANDOVER_SPEC.md). Checks:
- **errors** (nothing is merged): wrong schema or pack_id, a missing or malformed file, a tileset the world
  doesn't use, a metatile id the tileset doesn't have, a cell off the world, a real-map cell not listed as an
  allowed exception, a seam cell that isn't a vanilla neighbour of the map cell it touches, a lone water or land
  cell, a cell touching the player's ground that isn't a barrier tile (M10), flight bounds that split;
- **warnings** (listed, merged anyway): other neighbours vanilla never uses and the manifest doesn't list (a
  forest out of 2x2 phase shows up here), walkable ground 2-3 cells from the player's ground (S9), tiles never
  used outdoors, cells outside their region, gap cells a "complete" region left out, missing previews.
- **notes**: map-edge cells whose tile vanilla never puts anything beside on that side; the seam test can't
  judge them, so it skips them and lists them to check by eye.

The report goes to jade/reports/soar_design_import_<time>.md, previews to out/soar_design_import/<name>/.
--apply backs up jade/input/soar_paint.json to soar_paint.before-design-<time>.json, then adds the delivered
cells (they replace the user's cells at the same places) and bounds edits. Tell the user to reload the painter.
"""
from __future__ import annotations

import argparse
import json
import shutil
import sys
import time
import zipfile
from collections import Counter
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mapview as mv  # noqa: E402
import soarmap as sm  # noqa: E402
import soar_bounds_pack as sbp  # noqa: E402
import soar_walk as sw  # noqa: E402
import soarpaint as spaint  # noqa: E402
from soar_design_pack import pack_id  # noqa: E402

ROOT = mv.ROOT
SCHEMA = "jade-soar-handover/1"
PHASES = ("zones", "recipes", "tiles", "final")
ZONE_KEY = {  # the brief's zone colours
    "deep sea": (20, 40, 120), "sea": (40, 80, 200), "shallows / reef": (90, 150, 230),
    "beach / sand": (230, 210, 140), "desert sand": (210, 170, 90), "grassland": (130, 200, 100),
    "meadow": (170, 220, 90), "forest": (40, 130, 60), "rain forest": (20, 90, 40), "hills / cliffs": (150, 110, 80),
    "mountain / high rock": (110, 80, 60), "volcanic ash": (160, 160, 150), "river / lake": (60, 160, 230),
    "marsh": (100, 150, 120), "real map": (0, 0, 0),
}
DIRS = ((0, -1), (1, 0), (0, 1), (-1, 0))
SIDE = "NESW"


class Report:
    def __init__(self):
        self.errors: list[str] = []
        self.warnings: list[str] = []
        self.notes: list[str] = []

    def err(self, s):
        self.errors.append(s)

    def warn(self, s):
        self.warnings.append(s)

    def note(self, s):
        self.notes.append(s)


def open_handover(src: Path, work: Path) -> Path:
    if work.exists():
        shutil.rmtree(work)
    work.mkdir(parents=True)
    if src.is_file():
        with zipfile.ZipFile(src) as z:
            z.extractall(work / "files")
        root = work / "files"
    else:
        root = src
    found = sorted(root.rglob("manifest.json"), key=lambda p: len(p.parts))
    if not found:
        sys.exit(f"no manifest.json in {src}")
    return found[0].parent


def crop(g, x0, y0, x1, y1, px) -> Image.Image:
    img = np.zeros(((y1 - y0) * px, (x1 - x0) * px, 3), np.uint8)
    cache = {}
    for y in range(y0, y1):
        for x in range(x0, x1):
            k = (int(g.pair[y, x]), int(g.mid[y, x]))
            if k not in cache:
                t = g.pairs[k[0]].metatile(k[1])
                cache[k] = t if px == 16 else sm.shrink(t, px, "avg")
            img[(y - y0) * px:(y - y0 + 1) * px, (x - x0) * px:(x - x0 + 1) * px] = cache[k]
    return Image.fromarray(img)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("handover", type=Path)
    ap.add_argument("--apply", action="store_true", help="merge into jade/input/soar_paint.json after the checks")
    ap.add_argument("--force", action="store_true", help="merge even with errors")
    args = ap.parse_args()
    stamp = time.strftime("%Y%m%d-%H%M%S")
    work = ROOT / "out" / "soar_design_import" / args.handover.stem
    base = open_handover(args.handover, work)
    rep = Report()

    st = spaint.State()                       # vanilla analysis: neighbours, use counts
    w = st.w
    g, _ = sm.terrain(w, paint=True)          # the world as it is now, with the user's painting
    W, H = g.W, g.H
    keys = g.pair_keys()
    names = list(w["maps"])
    beh = mv.behaviors()

    # -------------------------------------------------------------- manifest
    man = json.loads((base / "manifest.json").read_text(encoding="utf-8"))
    if man.get("schema") != SCHEMA:
        rep.err(f"manifest schema is {man.get('schema')!r}, expected {SCHEMA!r}")
    pid = pack_id(st.g)
    if man.get("pack_id") != pid:
        rep.err(f"pack_id {man.get('pack_id')!r} is not this world's ({pid}): the maps changed since the pack was "
                "made, or it is another pack. Rebuild the pack and have the work re-checked against it.")
    phase = man.get("phase")
    if phase not in PHASES:
        rep.err(f"phase {phase!r} is not one of {PHASES}")
    rep.note(f"phase: {phase}; summary: {man.get('summary', '')}")
    if not (base / "HANDOVER.md").exists():
        rep.warn("no HANDOVER.md notes")

    # -------------------------------------------------------------- zones
    z = man.get("zones")
    if z and z.get("image"):
        p = base / z["image"]
        if not p.exists():
            rep.err(f"zones image {z['image']} is missing")
        else:
            im = np.array(Image.open(p).convert("RGB"))
            if im.shape[:2] != (H, W):
                rep.err(f"zones image is {im.shape[1]}x{im.shape[0]}, the world is {W}x{H}")
            else:
                key = {tuple(v): k for k, v in ZONE_KEY.items()}
                flat = [tuple(c) for c in im.reshape(-1, 3)]
                cnt = Counter(flat)
                bad = {c: n for c, n in cnt.items() if c not in key}
                if bad:
                    rep.err(f"zones image has {sum(bad.values())} pixels in colours outside the key, e.g. "
                            f"{list(bad)[:5]} (no anti-aliasing, exact key colours)")
                black = (im == 0).all(-1)
                if (black != g.is_map).any():
                    rep.err(f"zones image: {int((black & ~g.is_map).sum())} gap cells are black and "
                            f"{int((~black & g.is_map).sum())} real-map cells aren't")
                rep.note("zones: " + ", ".join(f"{key.get(c, c)} {n}" for c, n in cnt.most_common()))
                small = np.array(crop(g, 0, 0, W, H, 4))
                big = np.repeat(np.repeat(im, 4, 0), 4, 1)
                Image.fromarray((small * 0.5 + big * 0.5).astype(np.uint8)).save(work / "zones_over_current.png")

    # -------------------------------------------------------------- recipes (checked for valid ids only)
    pair_len = {}
    for i, (prim, sec) in enumerate(keys):
        lay = g.pairs[i].lay
        pair_len[(prim, sec)] = (len(lay.primary.metatiles), len(lay.secondary.metatiles))

    def valid(pair: tuple, mid: int) -> bool:
        n_prim, n_sec = pair_len[pair]
        return 0 <= mid < min(n_prim, 512) or 512 <= mid < 512 + n_sec

    if man.get("recipes"):
        p = base / man["recipes"]
        if not p.exists():
            rep.err(f"recipes file {man['recipes']} is missing")
        else:
            rec = json.loads(p.read_text(encoding="utf-8"))
            bad = 0
            for r in rec if isinstance(rec, list) else rec.get("recipes", []):
                pair = tuple(r.get("pair", ()))
                if pair not in pair_len:
                    rep.err(f"recipe for {r.get('zone')!r} names an unknown pair {pair}")
                    continue

                def ids(o):
                    if isinstance(o, int):
                        yield o
                    elif isinstance(o, dict):
                        for v in o.values():
                            yield from ids(v)
                    elif isinstance(o, list):
                        for v in o:
                            yield from ids(v)
                for k in ("fill", "edges", "accents"):
                    for m in ids(r.get(k, [])):
                        bad += not valid(pair, m) and m > 1   # weights are small numbers; ids are checked
            if bad:
                rep.warn(f"recipes: {bad} numbers that aren't metatile ids of their pair (ids are decimal)")
            rep.note(f"recipes: {len(rec) if isinstance(rec, list) else len(rec.get('recipes', []))}")

    # -------------------------------------------------------------- tiles
    def excused(rule):
        return {tuple(c) for e in man.get("exceptions", []) if e.get("rule") == rule for c in e.get("cells", [])}
    allowed = excused("M1")                              # real-map cells that may change (the 103/110 touch-up)
    seam_ok = allowed | excused("M3")                    # cells the M3 seam test skips (M10 still applies)
    listed_new = {(tuple(n["a"]), tuple(n["b"])) for n in man.get("new_neighbours", [])}
    listed_new |= {(b, a) for a, b in listed_new}
    cells: dict[tuple[int, int], tuple[int, int]] = {}      # (x, y) -> (world pair index, metatile)
    bounds_add, bounds_remove = [], []
    region_of: dict[tuple[int, int], str] = {}
    for reg in man.get("regions", []):
        rn = reg.get("name", reg.get("file"))
        p = base / reg.get("file", "")
        if not reg.get("file") or not p.exists():
            rep.err(f"region {rn}: file {reg.get('file')} is missing")
            continue
        for pv in reg.get("previews", []):
            if not (base / pv).exists():
                rep.warn(f"region {rn}: preview {pv} is missing")
        try:
            d = json.loads(p.read_text(encoding="utf-8"))
        except json.JSONDecodeError as e:
            rep.err(f"region {rn}: {p.name} is not valid JSON ({e})")
            continue
        if d.get("version") != 1:
            rep.err(f"region {rn}: version {d.get('version')!r}, expected 1")
        tl = [tuple(t) for t in d.get("tilesets", [])]
        unknown = [t for t in tl if t not in keys]
        if unknown:
            rep.err(f"region {rn}: tilesets the world doesn't use: {unknown}")
        rx, ry, rw, rh = reg.get("x", 0), reg.get("y", 0), reg.get("w", W), reg.get("h", H)
        seen, outside, dup, bad_id, bad_xy, on_map = set(), 0, 0, [], [], []
        for c in d.get("cells", []):
            if not (isinstance(c, list) and len(c) == 4 and all(isinstance(v, int) for v in c)):
                rep.err(f"region {rn}: a cell isn't [x, y, tilesetIndex, metatileId] of integers: {c}")
                break
            x, y, t, m = c
            if not (0 <= x < W and 0 <= y < H):
                bad_xy.append((x, y))
                continue
            if not (0 <= t < len(tl)) or tl[t] not in keys:
                bad_id.append((x, y, t, m))
                continue
            if not valid(tl[t], m):
                bad_id.append((x, y, t, m))
                continue
            if (x, y) in seen:
                dup += 1
            seen.add((x, y))
            if not (rx <= x < rx + rw and ry <= y < ry + rh):
                outside += 1
            if g.is_map[y, x] and (x, y) not in allowed:
                on_map.append((x, y))
                continue
            if (x, y) in cells and region_of[(x, y)] != rn:
                rep.note(f"cell {(x, y)} is set by {region_of[(x, y)]} and {rn}; {rn} wins")
            cells[(x, y)] = (keys.index(tl[t]), m)
            region_of[(x, y)] = rn
        if bad_xy:
            rep.err(f"region {rn}: {len(bad_xy)} cells off the world, e.g. {bad_xy[:5]}")
        if bad_id:
            rep.err(f"region {rn}: {len(bad_id)} cells with a bad tileset index or a metatile id their tileset "
                    f"doesn't have, e.g. {bad_id[:5]} (ids are decimal; secondary ids start at 512)")
        if on_map:
            rep.err(f"region {rn}: {len(on_map)} cells on real maps (rule M1), e.g. {on_map[:5]}")
        if dup:
            rep.warn(f"region {rn}: {dup} cells set twice in one file (the last one counts)")
        if outside:
            rep.warn(f"region {rn}: {outside} cells outside its rectangle {rx},{ry} {rw}x{rh}")
        if reg.get("complete"):
            ys, xs = np.nonzero(~g.is_map[ry:ry + rh, rx:rx + rw])
            missing = sum((int(x) + rx, int(y) + ry) not in seen for y, x in zip(ys, xs))
            if missing:
                rep.warn(f"region {rn}: marked complete but leaves {missing} gap cells unset (they keep today's look)")
        b = d.get("bounds") or {}
        bounds_add += [tuple(v) for v in b.get("add", [])]
        bounds_remove += [tuple(v) for v in b.get("remove", [])]
        rep.note(f"region {rn}: {len(seen)} cells")
    mb = man.get("bounds") or {}
    bounds_add += [tuple(v) for v in mb.get("add", [])]
    bounds_remove += [tuple(v) for v in mb.get("remove", [])]

    # -------------------------------------------------------------- the merged result
    for (x, y), (p, m) in cells.items():
        g.pair[y, x], g.mid[y, x] = p, m
    water_ids = g.water_ids

    def is_water(x, y):
        _, attr = g.pairs[int(g.pair[y, x])].lay.metatile(int(g.mid[y, x]))
        return (attr & 0xFF) in water_ids

    adj = [p["adj"] for p in st.pairs]
    any_pair: dict[int, list[set]] = {}
    for p in range(len(keys)):
        for m, sides in adj[p].items():
            if m < 512:
                s = any_pair.setdefault(m, [set(), set(), set(), set()])
                for d in range(4):
                    s[d].update(k for k in sides[d] if k < 512)

    def vanilla(p, m, d, p2, m2) -> bool | None:
        if p == p2:
            sides = adj[p].get(m)
            if sides and m2 in sides[d]:
                return True
            if not (m < 512 and m2 < 512):
                return False
        if m < 512 and m2 < 512:                         # General next to General: any pair's maps count
            return m2 in any_pair.get(m, [set()] * 4)[d]
        return None                                    # a pair change with secondary tiles: can't tell

    def no_side(p, m, d) -> bool:
        """True when vanilla never puts anything on side d of tile m: a tile only ever seen at a map's edge."""
        if adj[p].get(m, [()] * 4)[d]:
            return False
        return not (m < 512 and any_pair.get(m, [set()] * 4)[d])

    seam_bad, new_bad, pair_change, lone, unused = [], [], 0, [], Counter()
    blind: set[tuple[int, int, str]] = set()             # map-edge cells whose outer side vanilla never fills
    use = {(p, m) for p, info in enumerate(st.pairs) for m in info.get("use", {})}
    prim_used = {m for p, m in use if m < 512}
    for (x, y), (p, m) in cells.items():
        if not ((p, m) in use or (m < 512 and m in prim_used)):
            unused[(keys[p][1], m)] += 1
        for d, (dx, dy) in enumerate(DIRS):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < W and 0 <= ny < H):
                continue
            p2, m2 = int(g.pair[ny, nx]), int(g.mid[ny, nx])
            if g.is_map[ny, nx] and no_side(p2, m2, (d + 2) % 4):
                blind.add((nx, ny, SIDE[(d + 2) % 4]))      # nothing could pass: check these by eye
                continue
            ok = vanilla(p, m, d, p2, m2)
            if ok is None:
                pair_change += 1
            elif not ok:
                if g.is_map[ny, nx] and (x, y) not in seam_ok:
                    seam_bad.append((x, y, SIDE[d], m, m2))
                elif ((x, y), (nx, ny)) not in listed_new and ((nx, ny) not in cells or (x, y) < (nx, ny)):
                    new_bad.append((x, y, SIDE[d], m, m2))          # each pair of delivered cells counted once
        wa = is_water(x, y)
        nb = [is_water(x + dx, y + dy) for dx, dy in DIRS if 0 <= x + dx < W and 0 <= y + dy < H]
        if len(nb) == 4 and all(v != wa for v in nb):
            lone.append((x, y, "water" if wa else "land"))
    if seam_bad:
        rep.err(f"{len(seam_bad)} seam cells aren't a vanilla neighbour of the map cell they touch (rule M3), e.g. "
                + ", ".join(f"({x},{y}) {s}: {m:#05x} next to {m2:#05x}" for x, y, s, m, m2 in seam_bad[:8]))
    if lone:
        rep.err(f"{len(lone)} lone cells (a 1-cell pond or island, rule M6), e.g. {lone[:8]}")
    if new_bad:
        rep.warn(f"{len(new_bad)} side-by-side pairs vanilla never uses and the manifest doesn't list (rule S2), e.g. "
                 + ", ".join(f"({x},{y}) {s}: {m:#05x}|{m2:#05x}" for x, y, s, m, m2 in new_bad[:8]))
    if unused:
        rep.warn(f"{sum(unused.values())} cells use tiles never used outdoors in vanilla: "
                 + ", ".join(f"{s.removeprefix('gTileset_')} {m:#05x} x{n}" for (s, m), n in unused.most_common(8)))
    if blind:
        rep.note(f"{len(blind)} map-edge cells use a tile vanilla never puts anything beside on that side, so the "
                 f"M3 test skips them (check by eye): "
                 + ", ".join(f"({x},{y}) {s}" for x, y, s in sorted(blind)[:12]))
    if pair_change:
        rep.note(f"{pair_change} edges where the tileset pair changes between secondary tiles (check by eye)")

    # behind the playable area: the barrier bands (SOAR_BOUNDS_GUIDE.md, rules M10 and S9)
    wcls = sw.map_classes(w)
    bands = sbp.walk_layers(wcls)
    roles = sw.tile_roles(w)
    m10, s9 = [], []
    for (x, y), (p, m) in cells.items():
        if not (bands["band1"][y, x] or bands["band23"][y, x]):
            continue
        r = sw.role_of(roles, keys[p][1], m)
        if r in ("blocked", "water"):
            continue
        (m10 if bands["band1"][y, x] else s9).append((x, y, f"{m:#05x}", r or "unused outdoors"))
    if m10:
        rep.err(f"{len(m10)} cells touching the player's ground aren't a barrier tile (rule M10), e.g. "
                + ", ".join(f"({x},{y}) {m} {r}" for x, y, m, r in m10[:8]))
    if s9:
        rep.warn(f"{len(s9)} cells 2-3 cells from the player's ground aren't a barrier tile (rule S9), e.g. "
                 + ", ".join(f"({x},{y}) {m} {r}" for x, y, m, r in s9[:8]))

    paint = sm.load_paint()
    merged_bounds = {"add": [list(v) for v in (paint.get("bounds") or {}).get("add", [])],
                     "remove": [list(v) for v in (paint.get("bounds") or {}).get("remove", [])]}
    for v in bounds_add:
        if list(v) in merged_bounds["remove"]:
            merged_bounds["remove"].remove(list(v))
        if list(v) not in merged_bounds["add"]:
            merged_bounds["add"].append(list(v))
    for v in bounds_remove:
        if list(v) in merged_bounds["add"]:
            merged_bounds["add"].remove(list(v))
        if list(v) not in merged_bounds["remove"]:
            merged_bounds["remove"].append(list(v))
    if bounds_add or bounds_remove:
        try:
            sm.check_one_piece(sm.apply_bounds(st.g.bounds(st.spots), {"bounds": merged_bounds}, g.is_map))
        except SystemExit as e:
            rep.err(f"flight bounds after the edits: {e}")

    # previews of what the merge looks like, per region
    for reg in man.get("regions", []):
        x0, y0 = max(0, reg.get("x", 0)), max(0, reg.get("y", 0))
        x1, y1 = min(W, x0 + reg.get("w", W)), min(H, y0 + reg.get("h", H))
        tag = f"{reg.get('name', 'region').replace(' ', '_').replace('/', '_')}_x{x0}_y{y0}"
        crop(g, x0, y0, x1, y1, 4).save(work / f"merged_{tag}_4px.png")
        if (x1 - x0) * (y1 - y0) <= 260 * 260:
            crop(g, x0, y0, x1, y1, 16).save(work / f"merged_{tag}_16px.png")

    # -------------------------------------------------------------- report
    lines = [f"# Soaring map handover check: {args.handover.name}", "",
             f"{time.strftime('%Y-%m-%d %H:%M')}. pack_id {pid}. {len(cells)} cells delivered.", "",
             f"**{len(rep.errors)} errors, {len(rep.warnings)} warnings.** "
             + ("Not merged." if rep.errors and not args.force else ("Merged." if args.apply else "Check only.")), ""]
    for title, items in (("Errors", rep.errors), ("Warnings", rep.warnings), ("Notes", rep.notes)):
        if items:
            lines += [f"## {title}", ""] + [f"- {s}" for s in items] + [""]
    lines += [f"Previews: `{work.relative_to(ROOT)}`", ""]
    out = ROOT / "jade" / "reports" / f"soar_design_import_{stamp}.md"
    out.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    print("\n".join(lines))
    print("report:", out)

    if not args.apply:
        return
    if rep.errors and not args.force:
        sys.exit("not merged: fix the errors (or --force)")
    backup = sm.PAINT.with_name(f"soar_paint.before-design-{stamp}.json")
    shutil.copy(sm.PAINT, backup)
    tl = [tuple(t) for t in paint.get("tilesets", [])]
    kept = [c for c in paint.get("cells", []) if (c[0], c[1]) not in cells]
    for (x, y), (p, m) in sorted(cells.items(), key=lambda t: (t[0][1], t[0][0])):
        if keys[p] not in tl:
            tl.append(keys[p])
        kept.append([x, y, tl.index(keys[p]), m])
    paint.update({"version": 1, "tilesets": [list(t) for t in tl], "cells": kept, "bounds": merged_bounds})
    sm.PAINT.write_text(json.dumps(paint, separators=(",", ":")) + "\n", encoding="utf-8", newline="\n")
    print(f"merged {len(cells)} cells into {sm.PAINT} (backup {backup.name}). Reload the painter page; then "
          "`py jade/tools/soarmap.py --export --paint jade/input/soar_paint.json`, `jade.py build`, `jade.py check`.")


if __name__ == "__main__":
    main()

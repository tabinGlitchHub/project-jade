"""Pack the soaring map and every tileset it uses for a redesign in Claude Design (user, 2026-12-14: "pack the
current soaring map along with the entire tile set, labeled and grouped accordingly and make a plan with
instructions and rule about seamless mapping for claude design").

    py jade/tools/soar_design_pack.py        # -> out/soar_design_pack/ and out/soar_design_pack.zip

The brief itself is jade/docs/design/SOAR_MAP_BRIEF.md; it is copied in as README.md. Everything else is generated:
the current map (full size in chunks, the game's 1/4 view, an annotated overview, masks, every cell as data), the
region map and how it lines up with the world, and per tileset pair: every metatile drawn and labelled, grouped by
what it is, with how vanilla Hoenn uses it (neighbours on each side, things used near it, repeated patches).
The pack holds Emerald's graphics, so it is for the user's own use: it stays in out/ (git-ignored).
"""
from __future__ import annotations

import base64
import json
import shutil
import sys
import zipfile
from collections import Counter
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mapview as mv  # noqa: E402
import soarmap as sm  # noqa: E402
import soar_bounds_pack as sbp  # noqa: E402
import soar_walk as sw  # noqa: E402
import soarpaint as spaint  # noqa: E402

ROOT = mv.ROOT
OUT = ROOT / "out" / "soar_design_pack"
BRIEF = ROOT / "jade" / "docs" / "design" / "SOAR_MAP_BRIEF.md"
HANDOVER = ROOT / "jade" / "docs" / "design" / "SOAR_MAP_HANDOVER.md"   # what Claude Design hands back
CHUNK = (224, 245)            # metatiles per full-size chunk (4 x 2 chunks cover the world)
DIRS = "NESW"
NEAR_TOP = 16

# Tile groups, in the order the sheets list them. "how" is what the README says about each.
TEMPLATE_MANIFEST = {
    "schema": "jade-soar-handover/1",
    "pack_id": "",
    "phase": "tiles",
    "created": "2026-12-15",
    "summary": "South-west mainland, first pass.",
    "zones": {"image": "zones/zones.png", "key": "zones/key.json"},
    "recipes": "recipes/recipes.json",
    "regions": [
        {"name": "south-west mainland", "x": 0, "y": 245, "w": 224, "h": 244,
         "file": "tiles/region_sw_mainland_x0_y245.json", "complete": True,
         "previews": ["previews/region_sw_mainland_x0_y245_16px.png", "previews/region_sw_mainland_x0_y245_4px.png"]}
    ],
    "exceptions": [
        {"rule": "M1", "cells": [[247, 255], [248, 257]], "why": "Route 103/110 seam: path and cliff lined up"},
        {"rule": "M3", "cells": [[188, 319]], "why": "edge of a walkable grass patch; no listed neighbour is a barrier"}
    ],
    "new_neighbours": [
        {"a": [100, 470], "b": [101, 470], "why": "both sides plain grass, picture continuous"}
    ],
    "user_cells_changed": [
        {"x": 120, "y": 300, "w": 10, "h": 6, "why": "beach corner redrawn with corner pieces; coast shape kept"}
    ],
    "bounds": {"add": [], "remove": []},
    "questions": ["Should Route 111's desert spill east of the route?"]
}
TEMPLATE_NOTES = """# Handover: <phase>, <regions>

pack_id: <from the pack's README>

## Done
- <what this delivery covers, region by region>

## Rules broken, and why
- <every SHOULD broken, with cells; MUST exceptions only from the brief's M1 list>

## Changed from the user's painting
- <areas, and what was kept>

## Checked
- <seams checked, one line per map edge: fine / fixed>

## Questions for the user
- <anything to decide>
"""

GROUPS = {
    "water_open": "Open water: every edge is water. Sea, lakes, deep water.",
    "water_special": "Water with a job: currents, waterfalls, seaweed, dive spots. Only where the story has them.",
    "shore": "Where water meets land: beach, bank and cliff-to-water edges and corners. Which sides hold water is "
             "in the catalog's 'edges'.",
    "sand": "Beach sand and desert sand, and its edges with grass.",
    "ground": "Walkable grass, dirt and paths, flowers, ground details.",
    "tall_grass": "Tall and long grass patches (wild Pokemon grass).",
    "trees": "Trees: forest interior, canopy edges, single trees. Trees are 2x2 metatiles; keep them whole.",
    "cliff_rock": "Mountains, cliffs, ledges, rock faces, boulders, volcanic and rocky ground.",
    "building": "Houses, roofs, walls, doors, fences, signs, bridges, docks, man-made things.",
    "unused_outdoors": "Never placed on any outdoor map of Hoenn. Avoid unless you know what it is.",
}
SPECIAL_WATER = ("CURRENT", "WATERFALL", "SEAWEED", "NO_SURFACING", "DIVE", "SOOTOPOLIS")
BUILDING_BEH = ("DOOR", "WARP", "LADDER", "COUNTER", "SIGN", "PC", "TELEVISION", "SHELF", "BRIDGE", "FENCE",
                "SECRET_BASE", "CABLE", "POKEBLOCK", "STAIRS", "CLOSED_SOOTOPOLIS")
CLIFF_BEH = ("JUMP", "MOUNTAIN", "ASH", "VOLCANIC", "CRACKED", "MUDDY", "ROCK")


def pixel_classes(img: np.ndarray) -> np.ndarray:
    """Per pixel: 0 water, 1 sand, 2 green, 3 rock/brown, 4 other (a rough look, for edge labels only)."""
    a = img.astype(np.int32)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    out = np.full(r.shape, 4, np.int8)
    out[(r > g + 8) & (g >= b) & (r < 215)] = 3
    out[(g > r + 6) & (g > b + 6)] = 2
    out[(r > 150) & (g > 130) & (r >= g - 10) & (r - b > 35)] = 1
    out[(b > r + 40) & (b >= g)] = 0
    return out


EDGE_NAMES = ["water", "sand", "green", "rock", "other"]


def edges(img: np.ndarray) -> dict:
    c = pixel_classes(img)
    strips = {"N": c[:3], "E": c[:, -3:], "S": c[-3:], "W": c[:, :3]}
    out = {}
    for d, s in strips.items():
        n = np.bincount(s.reshape(-1), minlength=5)
        out[d] = EDGE_NAMES[int(n.argmax())] + ("" if n.max() >= 0.7 * n.sum() else "+mixed")
    return out


def grey_share(img: np.ndarray) -> float:
    """How much of a metatile is light grey or white: fences, posts, roads, signs."""
    a = img.astype(np.int32)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    return float(((abs(r - g) < 18) & (abs(g - b) < 18) & (r > 120)).mean())


def group_of(beh: str, cls: int | None, used: int, e: dict, in_building: bool, grey: float = 0.0) -> str:
    if not used:
        return "unused_outdoors"
    water_edges = sum(v.startswith("water") for v in e.values())
    if beh in sm.WATER_BEHAVIOURS:
        if any(k in beh for k in SPECIAL_WATER):
            return "water_special"
        return "water_open" if water_edges == 4 and all(v == "water" for v in e.values()) else "shore"
    if "TALL_GRASS" in beh or "LONG_GRASS" in beh:
        return "tall_grass"
    if any(k in beh for k in BUILDING_BEH) or (in_building and cls == sm.ROCK):
        return "building"
    if cls == sm.TREE:
        return "building" if grey > 0.12 else "trees"
    if any(v == "water" for v in e.values()):
        return "shore"
    if "SAND" in beh or sum(v.startswith("sand") for v in e.values()) >= 3:
        return "sand"
    if any(k in beh for k in CLIFF_BEH) or cls == sm.ROCK:
        return "cliff_rock"
    return "ground"


def font(size: int):
    for name in ("arial.ttf", "DejaVuSans.ttf"):
        try:
            return ImageFont.truetype(name, size)
        except OSError:
            pass
    return ImageFont.load_default()


F10, F12, F14, F20 = font(10), font(12), font(14), font(20)


def sheet(items: list[tuple[int, np.ndarray, str]], title: str, cols: int = 16) -> Image.Image:
    """Metatiles at 2x with their id and a second label line under each."""
    cw, ch, head = 44, 58, 30
    rows = max(1, -(-len(items) // cols))
    im = Image.new("RGB", (cols * cw + 8, rows * ch + head + 4), (36, 36, 44))
    d = ImageDraw.Draw(im)
    d.text((6, 6), title, fill=(255, 255, 255), font=F14)
    for k, (mid, img, sub) in enumerate(items):
        y, x = divmod(k, cols)
        px, py = 4 + x * cw, head + y * ch
        im.paste(Image.fromarray(img).resize((32, 32), Image.NEAREST), (px + 6, py))
        d.text((px + 2, py + 33), f"{mid:#05x}", fill=(230, 230, 120), font=F10)
        d.text((px + 2, py + 44), sub, fill=(170, 200, 255), font=F10)
    return im


def pack_id(g) -> str:
    """Names the world a delivery was made for: its size, tileset pairs and every real-map cell. Painting the gaps
    doesn't change it; moving or editing a real map does (soar_design_import.py refuses a delivery for another)."""
    import hashlib
    keys = g.pair_keys()
    rank = np.array([sorted(keys).index(k) for k in keys] + [-1], np.int16)   # by name, not by numbering
    h = hashlib.sha1(f"{g.W}x{g.H}|{sorted(keys)}".encode())
    h.update(np.packbits(g.is_map).tobytes())
    h.update(np.where(g.is_map, rank[g.pair], -1).astype("<i2").tobytes())
    h.update(np.where(g.is_map, g.mid, -1).astype("<i2").tobytes())
    return h.hexdigest()[:12]


def b64(a: np.ndarray) -> str:
    return base64.b64encode(np.ascontiguousarray(a).tobytes()).decode()


def bits(a: np.ndarray) -> str:
    return base64.b64encode(np.packbits(a.reshape(-1).astype(np.uint8)).tobytes()).decode()


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    for c in OUT.iterdir():                     # empty it, not delete it: the user may have it open
        shutil.rmtree(c) if c.is_dir() else c.unlink()
    (OUT / "map" / "full_16px").mkdir(parents=True)
    (OUT / "region_map").mkdir()
    (OUT / "tiles").mkdir()

    st = spaint.State()                         # vanilla analysis (no painting): stats, groups, patches
    w, gv = st.w, st.g
    g, info = sm.terrain(w, paint=True)         # the current map, with the user's painting
    paint = sm.load_paint()
    inside = sm.apply_bounds(gv.bounds(st.spots), paint, g.is_map)
    W, H = g.W, g.H
    keys = g.pair_keys()
    assert keys == st.keys, "pair order differs between the painted and vanilla grids"

    # ---------------------------------------------------------------- tiles
    general_done = set()
    tiles_index = []
    meta_all: dict[int, dict] = {}
    building_mids: dict[int, set] = {p: set() for p in range(len(keys))}
    for p, info_p in enumerate(st.pairs):
        for pt in info_p["patches"]:
            if pt["kind"] == "building":
                building_mids[p].update(pt["cells"])
    # General (primary) metatiles look the same in every pair; group them by their use summed over pairs
    prim_use = Counter()
    prim_best_pair: dict[int, int] = {}
    for p, info_p in enumerate(st.pairs):
        for m, n in info_p.get("use", {}).items():
            if m < 512:
                prim_use[m] += n
                if n > st.pairs[prim_best_pair.get(m, p)].get("use", {}).get(m, 0) or m not in prim_best_pair:
                    prim_best_pair[m] = p
    roles = sw.tile_roles(w)
    for p, info_p in enumerate(st.pairs):
        prim, sec = keys[p]
        pair = g.pairs[p]
        cat = {"tileset_pair": [prim, sec], "pair_index": p, "metatiles": {}}
        for m in info_p["mids"]:
            img = pair.metatile(m)
            beh = info_p["beh"][m]
            used = prim_use[m] if m < 512 else info_p.get("use", {}).get(m, 0)
            cls_p = prim_best_pair.get(m, p) if m < 512 else p
            cls = st.mid_cls.get((cls_p, m))
            e = edges(img)
            grp = group_of(beh, cls, used, e, m in building_mids[cls_p], grey_share(img))
            adj = info_p["adj"].get(m)
            entry = {
                "id": m, "hex": f"{m:#05x}", "group": grp, "behavior": beh,
                "class_on_maps": sm.CLASS_NAMES[cls] if cls is not None else None,
                "edges": e, "colour_at_quarter_zoom": [int(v) for v in img.reshape(-1, 3).mean(0)],
                "uses_on_outdoor_maps": int(used),
                "player_role": roles.get(("General", m) if m < 512 else (sec, m)),
                "neighbours_in_vanilla": {DIRS[d]: [[int(b), int(n)] for b, n in
                                                    sorted(adj[d].items(), key=lambda t: -t[1])]
                                          for d in range(4)} if adj else None,
                "used_near": [[int(b), int(n)] for b, n in info_p["co"].get(m, [])[:NEAR_TOP]],
            }
            cat["metatiles"][str(m)] = entry
            if m < 512:
                meta_all.setdefault(m, entry | {"pair": p})
        # sheets: this pair's own (secondary) metatiles; the General ones once, under the first pair
        folder = OUT / "tiles" / f"{p + 1:02}_{sec.removeprefix('gTileset_')}"
        folder.mkdir()
        (folder / "catalog.json").write_text(json.dumps(cat, indent=1), encoding="utf-8")
        own = [m for m in info_p["mids"] if m >= 512]
        tiles_index.append({"pair_index": p, "tilesets": [prim, sec], "folder": folder.name,
                            "secondary_metatiles": len(own)})
        by_group: dict[str, list] = {k: [] for k in GROUPS}
        for m in own:
            e = cat["metatiles"][str(m)]
            by_group[e["group"]].append((m, pair.metatile(m), f"x{e['uses_on_outdoor_maps']}"))
        sheet([(m, pair.metatile(m), f"{cat['metatiles'][str(m)]['group'][:7]}") for m in own],
              f"{sec}: every secondary metatile (ids 0x200+), labelled with its group").save(folder / "all.png")
        for k, items in by_group.items():
            if items:
                items.sort(key=lambda t: -int(t[2][1:]))
                sheet(items, f"{sec.removeprefix('gTileset_')} / {k} ({len(items)})   x = uses on outdoor maps").save(
                    folder / f"group_{list(GROUPS).index(k):02}_{k}.png")
        # patches: blocks vanilla repeats, and buildings
        pts = info_p["patches"]
        if pts:
            tw = 16
            ims = []
            for i, pt in enumerate(pts):
                cells = np.array(pt["cells"]).reshape(pt["h"], pt["w"])
                im = np.zeros((pt["h"] * tw, pt["w"] * tw, 3), np.uint8)
                for yy in range(pt["h"]):
                    for xx in range(pt["w"]):
                        im[yy * tw:(yy + 1) * tw, xx * tw:(xx + 1) * tw] = pair.metatile(int(cells[yy, xx]))
                ims.append((i, pt, Image.fromarray(im)))
            cols_w = 900
            x = y = 0
            row_h = 0
            placed = []
            for i, pt, im in ims:
                bw, bh = max(im.width, 90), im.height + 28
                if x + bw > cols_w:
                    x, y, row_h = 0, y + row_h + 8, 0
                placed.append((x, y, i, pt, im))
                x += bw + 8
                row_h = max(row_h, bh)
            canvas = Image.new("RGB", (cols_w, y + row_h + 40), (36, 36, 44))
            d = ImageDraw.Draw(canvas)
            d.text((6, 6), f"{sec}: patches. Blocks vanilla repeats (theme x times), and whole structures: buildings, cliff and pond blocks", fill=(255, 255, 255), font=F14)
            for x, y, i, pt, im in placed:
                canvas.paste(im, (x + 4, y + 30))
                theme = "structure" if pt["kind"] == "building" else pt["theme"]
                d.text((x + 4, y + 30 + im.height + 1), f"#{i} {theme} x{pt['count']}", fill=(230, 230, 120),
                       font=F10)
            canvas.save(folder / "patches.png")
            (folder / "patches.json").write_text(json.dumps(
                [{"index": i, **pt, "theme": "structure" if pt["kind"] == "building" else pt["theme"],
                  "kind": "structure" if pt["kind"] == "building" else pt["kind"]} for i, pt in enumerate(pts)], indent=1), encoding="utf-8")
    # the General primary, once
    gen = OUT / "tiles" / "00_General_primary"
    gen.mkdir()
    pair0 = g.pairs[0]
    by_group = {k: [] for k in GROUPS}
    for m in sorted(meta_all):
        by_group[meta_all[m]["group"]].append((m, g.pairs[meta_all[m]["pair"]].metatile(m),
                                               f"x{meta_all[m]['uses_on_outdoor_maps']}"))
    sheet([(m, g.pairs[meta_all[m]["pair"]].metatile(m), meta_all[m]["group"][:7]) for m in sorted(meta_all)],
          "gTileset_General: every primary metatile (ids 0x000-0x1FF), usable with every pair").save(gen / "all.png")
    for k, items in by_group.items():
        if items:
            items.sort(key=lambda t: -int(t[2][1:]))
            sheet(items, f"General / {k} ({len(items)})   x = uses on outdoor maps, all pairs").save(
                gen / f"group_{list(GROUPS).index(k):02}_{k}.png")
    # General next to General: what any pair's maps do counts (the importer checks it that way too)
    for m, e in meta_all.items():
        sides = [Counter() for _ in range(4)]
        for info_p in st.pairs:
            for d, nb in enumerate((info_p["adj"].get(m) or [{}, {}, {}, {}])):
                for b2, n in nb.items():
                    if b2 < 512:
                        sides[d][b2] += n
        e["neighbours_in_vanilla"] = {DIRS[d]: [[int(b2), int(n)] for b2, n in sides[d].most_common()]
                                      for d in range(4)}
    (gen / "catalog.json").write_text(json.dumps(
        {"tileset": "gTileset_General", "note": "neighbours_in_vanilla: General neighbours summed over every pair's "
         "maps (a General tile next to a General tile is fine in any pair if any map does it). used_near and "
         "neighbours that are secondary tiles are in each pair's own catalog.json",
         "metatiles": {str(m): e for m, e in sorted(meta_all.items())}},
        indent=1), encoding="utf-8")
    (OUT / "tiles" / "index.json").write_text(json.dumps(
        {"groups": GROUPS, "pairs": tiles_index,
         "edge_labels": "edges.N/E/S/W: what colour runs along that side (water, sand, green, rock, other; "
                        "'+mixed' when under 70%). A rough look from pixels, for matching sides."}, indent=1),
        encoding="utf-8")

    # ---------------------------------------------------------------- the map
    def render(px: int, x0=0, y0=0, x1=W, y1=H) -> np.ndarray:
        img = np.zeros(((y1 - y0) * px, (x1 - x0) * px, 3), np.uint8)
        cache = {}
        for y in range(y0, y1):
            for x in range(x0, x1):
                k = (int(g.pair[y, x]), int(g.mid[y, x]))
                if k not in cache:
                    t = g.pairs[k[0]].metatile(k[1])
                    cache[k] = t if px == 16 else sm.shrink(t, px, "avg")
                img[(y - y0) * px:(y - y0 + 1) * px, (x - x0) * px:(x - x0 + 1) * px] = cache[k]
        return img

    chunks = []
    for cy in range(0, H, CHUNK[1]):
        for cx in range(0, W, CHUNK[0]):
            x1, y1 = min(W, cx + CHUNK[0]), min(H, cy + CHUNK[1])
            name = f"chunk_x{cx:03}_y{cy:03}.png"
            Image.fromarray(render(16, cx, cy, x1, y1)).save(OUT / "map" / "full_16px" / name, optimize=True)
            chunks.append({"file": name, "x": cx, "y": cy, "w": x1 - cx, "h": y1 - cy})
    small = render(4)
    Image.fromarray(small).save(OUT / "map" / "current_quarter_zoom.png")
    gba = sm.OUT / "zoom4_avg_gba.png"
    if gba.exists():
        shutil.copy(gba, OUT / "map" / "current_in_game_gba_colours.png")

    # annotated overview: map outlines and names, flight bounds, a 50-metatile grid
    ov = Image.fromarray(small).convert("RGB")
    d = ImageDraw.Draw(ov, "RGBA")
    for x in range(0, W, 50):
        d.line([(x * 4, 0), (x * 4, H * 4)], fill=(255, 255, 255, 40))
        d.text((x * 4 + 2, 2), str(x), fill=(255, 255, 255, 200), font=F12)
    for y in range(0, H, 50):
        d.line([(0, y * 4), (W * 4, y * 4)], fill=(255, 255, 255, 40))
        d.text((2, y * 4 + 2), str(y), fill=(255, 255, 255, 200), font=F12)
    edge = inside & ~np.pad(inside, 1)[2:, 1:-1] | inside & ~np.pad(inside, 1)[:-2, 1:-1] \
        | inside & ~np.pad(inside, 1)[1:-1, 2:] | inside & ~np.pad(inside, 1)[1:-1, :-2]
    ys, xs = np.nonzero(edge)
    for y, x in zip(ys.tolist(), xs.tolist()):
        d.rectangle([x * 4, y * 4, x * 4 + 3, y * 4 + 3], fill=(255, 60, 60, 150))
    for m, v in w["maps"].items():
        d.rectangle([v["x"] * 4, v["y"] * 4, (v["x"] + v["w"]) * 4 - 1, (v["y"] + v["h"]) * 4 - 1],
                    outline=(255, 255, 255, 220))
        d.text((v["x"] * 4 + 3, v["y"] * 4 + 3), sm.pretty_map(m), fill=(255, 255, 0, 255), font=F14,
               stroke_width=2, stroke_fill=(0, 0, 0, 255))
    ov.save(OUT / "map" / "overview_annotated.png")

    # masks, 1 px = 1 metatile
    painted = np.zeros((H, W), bool)
    for x, y, *_ in paint.get("cells", []):
        if 0 <= x < W and 0 <= y < H:
            painted[y, x] = True
    Image.fromarray((g.is_map * 255).astype(np.uint8)).save(OUT / "map" / "mask_real_maps.png")
    Image.fromarray((inside * 255).astype(np.uint8)).save(OUT / "map" / "mask_flight_bounds.png")
    Image.fromarray((painted * 255).astype(np.uint8)).save(OUT / "map" / "mask_user_painted.png")
    visible = sbp.visible_of(inside)              # what the camera can ever show
    Image.fromarray((visible * 255).astype(np.uint8)).save(OUT / "map" / "mask_visible.png")
    cls_cols = np.array([(40, 90, 200), (120, 200, 110), (20, 100, 40), (140, 100, 70)], np.uint8)
    Image.fromarray(cls_cols[np.clip(g.cls, 0, 3)]).save(OUT / "map" / "terrain_classes_now.png")

    # where the player walks and where the rider flies (SOAR_BOUNDS_GUIDE.md)
    sbp.build(OUT / "bounds", w, g, inside, st.spots, paint, pack_id(gv))

    # region map, and where it falls on the world
    gfx = ROOT / "graphics" / "pokenav" / "region_map"
    tiles = Image.open(gfx / "map.png")
    data = (gfx / "map.bin").read_bytes()
    rimg = Image.new("P", (512, 512))
    rimg.putpalette(tiles.getpalette())
    per_row = tiles.width // 8
    for i, t in enumerate(data):
        x, y, tx, ty = i % 64, i // 64, t % per_row, t // per_row
        rimg.paste(tiles.crop((tx * 8, ty * 8, tx * 8 + 8, ty * 8 + 8)), (x * 8, y * 8))
    region = rimg.convert("RGB").crop((0, 0, 256, 160))
    region.save(OUT / "region_map" / "town_map.png")
    region.resize((region.width * 4, region.height * 4), Image.NEAREST).save(OUT / "region_map" / "town_map_x4.png")
    secs = sm.region_sections()
    pts = []
    for m, v in w["maps"].items():
        s = secs.get(mv.map_json(m)["region_map_section"])
        if s and v["group"] == "hoenn":
            pts.append((s["x"] + s["width"] / 2, s["y"] + s["height"] / 2, v["x"] + v["w"] / 2, v["y"] + v["h"] / 2))
    a = np.array(pts)
    fx = np.polyfit(a[:, 0], a[:, 2], 1)
    fy = np.polyfit(a[:, 1], a[:, 3], 1)
    # region cell (cx, cy) is the 8x8 block at pixel ((cx + 1) * 8, (cy + 1) * 8) of town_map.png
    yy, xx = np.mgrid[0:H, 0:W]
    rx = ((xx + 0.5 - fx[1]) / fx[0] + 1) * 8
    ry = ((yy + 0.5 - fy[1]) / fy[0] + 1) * 8
    ra = np.array(region)
    ok = (rx >= 0) & (ry >= 0) & (rx < ra.shape[1]) & (ry < ra.shape[0])
    target = np.zeros((H, W, 3), np.uint8)
    target[ok] = ra[ry[ok].astype(int), rx[ok].astype(int)]
    Image.fromarray(target).save(OUT / "region_map" / "town_map_on_world_grid.png")
    blend = Image.blend(Image.fromarray(small), Image.fromarray(target).resize((W * 4, H * 4), Image.NEAREST), 0.45)
    blend.save(OUT / "region_map" / "town_map_over_current.png")
    (OUT / "region_map" / "sections.json").write_text(json.dumps({
        "fit": {"world_x": f"{fx[0]:.4f} * cell_x + {fx[1]:.2f}", "world_y": f"{fy[0]:.4f} * cell_y + {fy[1]:.2f}",
                "note": "cell (cx, cy) is the 8x8 block at pixel ((cx+1)*8, (cy+1)*8) of town_map.png; "
                        "world_x/world_y are metatiles of the world grid"},
        "sections": [{"id": k, "name": k.removeprefix("MAPSEC_").replace("_", " ").title(), **{
            q: s[q] for q in ("x", "y", "width", "height")}} for k, s in secs.items()],
    }, indent=1), encoding="utf-8")

    # every cell as data
    maps = []
    for m, v in w["maps"].items():
        lay = mv.layouts()[mv.map_json(m)["layout"]]
        maps.append({"id": m, "name": sm.pretty_map(m), **{k: v[k] for k in ("x", "y", "w", "h")},
                     "pair_index": keys.index((lay["primary_tileset"], lay["secondary_tileset"])),
                     "region_map_section": mv.map_json(m)["region_map_section"],
                     "border_2x2": [int.from_bytes((ROOT / lay["border_filepath"]).read_bytes()[k:k + 2], "little") & 0x3FF
                                    for k in range(0, 8, 2)]})
    (OUT / "map" / "world_cells.json").write_text(json.dumps({
        "pack_id": pack_id(gv), "width": W, "height": H, "tilesets": [list(k) for k in keys], "maps": maps,
        "chunks_16px": chunks,
        "encoding": "pair: uint8 per cell, row-major, base64; metatile: uint16 little-endian per cell, base64; "
                    "real_map / flight_bounds / user_painted / visible: 1 bit per cell, numpy.packbits order, base64",
        "pair": b64(g.pair.astype(np.uint8)), "metatile": b64(g.mid.astype("<u2")),
        "real_map": bits(g.is_map), "flight_bounds": bits(inside), "user_painted": bits(painted), "visible": bits(visible),
    }), encoding="utf-8")
    shutil.copy(sm.PAINT, OUT / "map" / "soar_paint_current.json")

    readme = BRIEF.read_text(encoding="utf-8")
    stats = (f"\n\n---\nPack generated from the current build. **pack_id: `{pack_id(gv)}`** (put it in your manifest). World {W}x{H} metatiles, {int(g.is_map.sum())} real map "
             f"cells, {int((~g.is_map).sum())} gap cells, {int(painted.sum())} cells painted by the user, "
             f"{int(inside.mean() * 100)}% inside the flight bounds, {int((visible & ~g.is_map).sum())} gap cells "
             f"the camera can show (mask_visible.png), {len(keys)} tileset pairs.\n")
    (OUT / "README.md").write_text(readme + stats, encoding="utf-8", newline="\n")
    (OUT / "HANDOVER_SPEC.md").write_text(HANDOVER.read_text(encoding="utf-8").replace("{PACK_ID}", pack_id(gv)),
                                          encoding="utf-8", newline="\n")
    tpl = OUT / "handover_template"
    tpl.mkdir()
    (tpl / "manifest.json").write_text(json.dumps(TEMPLATE_MANIFEST | {"pack_id": pack_id(gv)}, indent=2) + "\n",
                                       encoding="utf-8", newline="\n")
    (tpl / "HANDOVER.md").write_text(TEMPLATE_NOTES, encoding="utf-8", newline="\n")

    z = OUT.with_suffix(".zip")
    with zipfile.ZipFile(z, "w", zipfile.ZIP_DEFLATED) as f:
        for p in sorted(OUT.rglob("*")):
            if p.is_file():
                f.write(p, p.relative_to(OUT.parent))
    print(f"packed {sum(1 for _ in OUT.rglob('*') if _.is_file())} files -> {z} ({z.stat().st_size / 2**20:.1f} MiB)")


if __name__ == "__main__":
    main()

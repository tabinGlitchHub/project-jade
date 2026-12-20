"""The bounds/ folder of Claude Design's pack: where the player walks and where the rider flies, as pictures and data.

    py jade/tools/soar_bounds_pack.py      # just this folder, as out/soar_bounds_addon.zip (for a session that
                                           # already has the main pack); soar_design_pack.py includes it too

Writes, under the given folder:
- README.md: the guide (jade/docs/design/SOAR_BOUNDS_GUIDE.md);
- walkable_overview.png, walkable_over_map.png, walkable_chunks/: real-map cells by what the player can do there
  (walk, surf, ledge, blocked, scenery), the barrier band the gap must fill behind them, and open edges;
- soarable_overview.png, soarable_chunks/: the flight bounds, what the camera can show, what it never shows, the
  picture's outer ring, Mirage spot circles and the user's wall edits;
- walkable.json, soarable.json: the same as data (masks, open edges, every tile's role on vanilla maps).
"""
from __future__ import annotations

import base64
import json
import shutil
import sys
import zipfile
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mapview as mv  # noqa: E402
import soar_walk as sw  # noqa: E402
import soarmap as sm  # noqa: E402

ROOT = mv.ROOT
GUIDE = ROOT / "jade" / "docs" / "design" / "SOAR_BOUNDS_GUIDE.md"
CHUNK = (224, 245)
BAND = 3                       # gap cells this close to walkable land are the barrier band
SEA_BAND = 3

# flat colours, shared by the pictures and the guide's legend
WALK_COL = {
    "walk": (255, 176, 40), "ledge": (190, 120, 20), "surf": (40, 110, 225), "blocked": (60, 60, 64),
    "scenery": (150, 150, 105), "gap": (236, 236, 236), "band1": (230, 40, 40), "band23": (255, 170, 170),
    "sea_band": (165, 210, 255), "open_edge": (255, 0, 220),
}
SOAR_COL = {
    "inside_gap": (250, 250, 250), "inside_map": (190, 190, 196), "edge": (230, 30, 30),
    "visible": (255, 200, 110), "never": (55, 55, 66), "ring": (255, 0, 220), "mirage": (0, 200, 220),
    "wall_add": (60, 190, 60), "wall_remove": (140, 0, 0),
}


def font(size: int):
    for name in ("arial.ttf", "DejaVuSans.ttf"):
        try:
            return ImageFont.truetype(name, size)
        except OSError:
            pass
    return ImageFont.load_default()


F12, F14, F16 = font(12), font(14), font(16)


def bits(a: np.ndarray) -> str:
    return base64.b64encode(np.packbits(a.astype(bool).ravel()).tobytes()).decode()


def visible_of(inside: np.ndarray) -> np.ndarray:
    """What the camera can ever show: the screen is 60x40 metatiles at the soaring zoom, centred on the rider,
    who stays inside the bounds."""
    v = inside.copy()
    for dx in range(1, 31):
        v[:, dx:] |= inside[:, :-dx]
        v[:, :-dx] |= inside[:, dx:]
    v2 = v.copy()
    for dy in range(1, 21):
        v2[dy:] |= v[:-dy]
        v2[:-dy] |= v[dy:]
    return v2


def _near(mask: np.ndarray, r: int) -> np.ndarray:
    """Cells within r steps (Chebyshev) of mask."""
    out = mask.copy()
    for _ in range(r):
        p = np.pad(out, 1)
        out = out | p[:-2, 1:-1] | p[2:, 1:-1] | p[1:-1, :-2] | p[1:-1, 2:] \
            | p[:-2, :-2] | p[:-2, 2:] | p[2:, :-2] | p[2:, 2:]
    return out


def _touch(mask: np.ndarray) -> np.ndarray:
    """Cells that share a side with mask."""
    p = np.pad(mask, 1)
    return p[:-2, 1:-1] | p[2:, 1:-1] | p[1:-1, :-2] | p[1:-1, 2:]


def walk_layers(cls: np.ndarray) -> dict[str, np.ndarray]:
    gap = cls == sw.GAP
    land = (cls == sw.WALK) | (cls == sw.LEDGE)
    sea = cls == sw.SURF
    band1 = gap & _touch(land)
    band = gap & _near(land, BAND)
    return {"band1": band1, "band23": band & ~band1, "sea_band": gap & _near(sea, SEA_BAND) & ~band}


def _legend(d: ImageDraw.ImageDraw, x: int, y: int, items: list[tuple[tuple, str]], title: str) -> None:
    d.text((x, y), title, fill=(0, 0, 0), font=F16)
    x0 = x
    y += 22
    for col, label in items:
        tw = d.textlength(label, font=F14)
        if x + 22 + tw > x0 + 1700:
            x, y = x0, y + 22
        d.rectangle([x, y, x + 16, y + 16], fill=col, outline=(0, 0, 0))
        d.text((x + 22, y), label, fill=(0, 0, 0), font=F14)
        x += 22 + int(tw) + 22


def _flat(rgb: np.ndarray, px: int, x0: int, y0: int, maps: dict, open_runs: list | None, title: str,
          legend: list, every: int) -> Image.Image:
    """A flat-colour picture, px per cell, with a header legend, coordinate margins and a grid."""
    h, w = rgb.shape[:2]
    body = np.repeat(np.repeat(rgb, px, 0), px, 1)
    top, left = 90, 44
    im = Image.new("RGB", (left + w * px + 8, top + h * px + 8), (255, 255, 255))
    im.paste(Image.fromarray(body), (left, top))
    d = ImageDraw.Draw(im, "RGBA")
    _legend(d, 8, 6, legend, title)
    for gx in range((x0 + every - 1) // every * every, x0 + w, every):
        X = left + (gx - x0) * px
        d.line([(X, top), (X, top + h * px)], fill=(0, 0, 0, 50))
        d.text((X + 2, top - 16), str(gx), fill=(0, 0, 0), font=F12)
    for gy in range((y0 + every - 1) // every * every, y0 + h, every):
        Y = top + (gy - y0) * px
        d.line([(left, Y), (left + w * px, Y)], fill=(0, 0, 0, 50))
        d.text((2, Y + 2), str(gy), fill=(0, 0, 0), font=F12)
    for m, v in maps.items():
        X, Y = left + (v["x"] - x0) * px, top + (v["y"] - y0) * px
        X2, Y2 = X + v["w"] * px - 1, Y + v["h"] * px - 1
        if X2 < left or Y2 < top or X > left + w * px or Y > top + h * px:
            continue
        cx0, cy0 = max(X, left), max(Y, top)                        # clip to the picture, not the legend
        cx1, cy1 = min(X2, left + w * px - 1), min(Y2, top + h * px - 1)
        k = (0, 0, 0, 255)
        if Y >= top:
            d.line([(cx0, Y), (cx1, Y)], fill=k, width=2)
        if Y2 <= top + h * px - 1:
            d.line([(cx0, Y2), (cx1, Y2)], fill=k, width=2)
        if X >= left:
            d.line([(X, cy0), (X, cy1)], fill=k, width=2)
        if X2 <= left + w * px - 1:
            d.line([(X2, cy0), (X2, cy1)], fill=k, width=2)
        d.text((max(X, left) + 4, max(Y, top) + 3), sm.pretty_map(m), fill=(255, 255, 255, 255),
               font=F16 if px >= 8 else F14, stroke_width=3, stroke_fill=(0, 0, 0, 255))
    for r in open_runs or []:
        for x, y in r["cells"]:
            X, Y = left + (x - x0) * px, top + (y - y0) * px
            if not (left <= X < left + w * px and top <= Y < top + h * px):
                continue
            k = max(2, px // 3)
            box = {"N": [X, Y, X + px - 1, Y + k - 1], "S": [X, Y + px - k, X + px - 1, Y + px - 1],
                   "W": [X, Y, X + k - 1, Y + px - 1], "E": [X + px - k, Y, X + px - 1, Y + px - 1]}[r["side"]]
            d.rectangle(box, fill=WALK_COL["open_edge"] + (255,))
    return im


def build(dest: Path, w: dict, g, inside: np.ndarray, spots: list, paint: dict, pack_id: str) -> dict:
    """Write the bounds/ folder into dest. g: the current terrain grid (with the user's painting)."""
    dest.mkdir(parents=True, exist_ok=True)
    (dest / "walkable_chunks").mkdir(exist_ok=True)
    (dest / "soarable_chunks").mkdir(exist_ok=True)
    H, W = g.H, g.W
    cls = sw.map_classes(w)
    lay = walk_layers(cls)
    runs = sw.open_edges(w, cls)
    roles = sw.tile_roles(w)
    maps = w["maps"]

    # ------------------------------------------------------------------ walkable
    rgb = np.zeros((H, W, 3), np.uint8)
    rgb[:] = WALK_COL["gap"]
    rgb[lay["sea_band"]] = WALK_COL["sea_band"]
    rgb[lay["band23"]] = WALK_COL["band23"]
    rgb[lay["band1"]] = WALK_COL["band1"]
    for code, name in sw.NAMES.items():
        if code != sw.GAP:
            rgb[cls == code] = WALK_COL[name]
    wl = [(WALK_COL["walk"], "walk: player's ground"), (WALK_COL["ledge"], "ledge"),
          (WALK_COL["surf"], "surf: player's water"), (WALK_COL["blocked"], "blocked (trees, rock, buildings)"),
          (WALK_COL["scenery"], "scenery: open but unreachable"), (WALK_COL["band1"], "gap, touches walk: MUST be barrier (M10)"),
          (WALK_COL["band23"], "gap, 2-3 cells from walk: barrier (S9)"),
          (WALK_COL["sea_band"], "gap near player's water: sea goes on"), (WALK_COL["gap"], "other gap: scenery"),
          (WALK_COL["open_edge"], "open edge: player space meets the gap")]
    _flat(rgb, 4, 0, 0, maps, runs, "Walkable: where the player can go on the real maps, 4 px per metatile",
          wl, 50).save(dest / "walkable_overview.png", optimize=True)
    for cy in range(0, H, CHUNK[1]):
        for cx in range(0, W, CHUNK[0]):
            x1, y1 = min(W, cx + CHUNK[0]), min(H, cy + CHUNK[1])
            _flat(rgb[cy:y1, cx:x1], 8, cx, cy, maps, runs,
                  f"Walkable, cells x {cx}-{x1 - 1}, y {cy}-{y1 - 1}, 8 px per metatile (same area as "
                  f"map/full_16px/chunk_x{cx:03}_y{cy:03}.png)", wl, 10).save(
                dest / "walkable_chunks" / f"walk_x{cx:03}_y{cy:03}.png", optimize=True)
    # the same over the art, for orientation
    art = np.zeros((H * 4, W * 4, 3), np.uint8)
    cache = {}
    for y in range(H):
        for x in range(W):
            k = (int(g.pair[y, x]), int(g.mid[y, x]))
            if k not in cache:
                cache[k] = sm.shrink(g.pairs[k[0]].metatile(k[1]), 4, "avg")
            art[y * 4:(y + 1) * 4, x * 4:(x + 1) * 4] = cache[k]
    tint = np.zeros((H, W, 4), np.uint8)
    for name, mask in (("walk", cls == sw.WALK), ("ledge", cls == sw.LEDGE), ("surf", cls == sw.SURF),
                       ("band1", lay["band1"]), ("band23", lay["band23"])):
        tint[mask] = WALK_COL[name] + (150,)
    t = Image.fromarray(np.repeat(np.repeat(tint, 4, 0), 4, 1), "RGBA")
    over = Image.fromarray(art).convert("RGBA")
    over.alpha_composite(t)
    over.convert("RGB").save(dest / "walkable_over_map.png", optimize=True)

    # ------------------------------------------------------------------ soarable
    visible = visible_of(inside)
    ring = np.zeros((H, W), bool)
    ring[0, :] = ring[-1, :] = ring[:, 0] = ring[:, -1] = True
    edge = inside & _touch(~inside)
    mirage = [s for s in spots if s.get("map") is None]
    yy, xx = np.mgrid[0:H, 0:W]
    circ = np.zeros((H, W), bool)
    for s in mirage:
        circ |= (xx - s["x"]) ** 2 + (yy - s["y"]) ** 2 <= sm.MIRAGE_RADIUS ** 2
    circ_edge = circ & _touch(~circ)
    b = paint.get("bounds") or {}
    srgb = np.zeros((H, W, 3), np.uint8)
    srgb[:] = SOAR_COL["never"]
    srgb[visible] = SOAR_COL["visible"]
    srgb[inside] = SOAR_COL["inside_gap"]
    srgb[inside & g.is_map] = SOAR_COL["inside_map"]
    srgb[edge] = SOAR_COL["edge"]
    srgb[circ_edge] = SOAR_COL["mirage"]
    for key, col in (("add", "wall_add"), ("remove", "wall_remove")):
        for x, y in b.get(key, []):
            if 0 <= x < W and 0 <= y < H:
                srgb[y, x] = SOAR_COL[col]
    srgb[ring] = SOAR_COL["ring"]
    sl = [(SOAR_COL["inside_gap"], "inside the flight bounds: the rider flies here"),
          (SOAR_COL["inside_map"], "real map (always inside)"), (SOAR_COL["edge"], "bounds edge: last cell the rider reaches"),
          (SOAR_COL["visible"], "outside, but the camera shows it: must look finished"),
          (SOAR_COL["never"], "never on screen: plain fill"), (SOAR_COL["mirage"], "Mirage spot circle"),
          (SOAR_COL["wall_add"], "user's wall edit: added"), (SOAR_COL["wall_remove"], "user's wall edit: removed"),
          (SOAR_COL["ring"], "picture's outer ring: never inside")]
    ov = _flat(srgb, 4, 0, 0, maps, None, "Soarable: where the rider can fly, and what the camera can show, "
               "4 px per metatile", sl, 50)
    d = ImageDraw.Draw(ov)
    for s in mirage:
        d.text((44 + s["x"] * 4 - 20, 90 + s["y"] * 4 + sm.MIRAGE_RADIUS * 4 + 2), s["kind"], fill=(0, 120, 140),
               font=F12)
    ov.save(dest / "soarable_overview.png", optimize=True)
    for cy in range(0, H, CHUNK[1]):
        for cx in range(0, W, CHUNK[0]):
            x1, y1 = min(W, cx + CHUNK[0]), min(H, cy + CHUNK[1])
            _flat(srgb[cy:y1, cx:x1], 8, cx, cy, maps, None,
                  f"Soarable, cells x {cx}-{x1 - 1}, y {cy}-{y1 - 1}, 8 px per metatile", sl, 10).save(
                dest / "soarable_chunks" / f"soar_x{cx:03}_y{cy:03}.png", optimize=True)

    # ------------------------------------------------------------------ data
    role_json: dict[str, dict] = {}
    for (sec, mid), r in sorted(roles.items(), key=lambda t: (t[0][0], t[0][1])):
        role_json.setdefault(sec, {})[str(mid)] = r
    (dest / "walkable.json").write_text(json.dumps({
        "pack_id": pack_id, "width": W, "height": H,
        "class_codes": {str(k): v for k, v in sw.NAMES.items()},
        "encoding": "class: int8 per cell, row-major, base64 (-1 = gap). barrier_band_1, barrier_band_2_3, "
                    "sea_band: 1 bit per cell, numpy.packbits order, base64",
        "class": base64.b64encode(cls.astype(np.int8).tobytes()).decode(),
        "barrier_band_1": bits(lay["band1"]), "barrier_band_2_3": bits(lay["band23"]), "sea_band": bits(lay["sea_band"]),
        "open_edges": runs,
        "tile_roles_note": "per tileset (\"General\" for ids 0-511, else the secondary tileset), per metatile id "
                           "(decimal): the share of its cells on vanilla outdoor maps that are walkable ground, "
                           "water, blocked or ledge; role = the largest. Barrier tiles are role blocked or water.",
        "tile_roles": role_json,
    }), encoding="utf-8")
    (dest / "soarable.json").write_text(json.dumps({
        "pack_id": pack_id, "width": W, "height": H,
        "encoding": "1 bit per cell, numpy.packbits order, base64",
        "inside": bits(inside), "visible": bits(visible), "never_visible": bits(~visible), "outer_ring": bits(ring),
        "how_bounds_are_made": f"every cell within {sm.BOUND} metatiles (round reach) of a real map or within "
                               f"{sm.MIRAGE_RADIUS} of a Mirage spot, then the user's wall edits, then the picture's "
                               "outer ring removed; must be one piece",
        "camera": "the screen shows 60x40 metatiles centred on the rider (30 left/right, 20 up/down)",
        "mirage_spots": [{k: s[k] for k in ("kind", "name", "x", "y")} | {"radius": sm.MIRAGE_RADIUS} for s in mirage],
        "user_wall_edits": {"add": b.get("add", []), "remove": b.get("remove", [])},
    }), encoding="utf-8")
    shutil.copy(GUIDE, dest / "README.md")
    land_cells = sum(len(r["cells"]) for r in runs if r["kind"] == "land")
    return {"open_land_edge_cells": land_cells, "band1": int(lay["band1"].sum()), "band23": int(lay["band23"].sum()),
            "visible_outside": int((visible & ~inside).sum()), "mirage": len(mirage)}


def main() -> None:
    import soarpaint as spaint
    from soar_design_pack import pack_id
    st = spaint.State()
    g, _ = sm.terrain(st.w, paint=True)
    paint = sm.load_paint()
    inside = sm.apply_bounds(st.g.bounds(st.spots), paint, g.is_map)
    out = ROOT / "out" / "soar_bounds_addon" / "bounds"
    if out.parent.exists():
        for c in out.parent.iterdir():
            shutil.rmtree(c) if c.is_dir() else c.unlink()
    info = build(out, st.w, g, inside, st.spots, paint, pack_id(st.g))
    z = ROOT / "out" / "soar_bounds_addon.zip"
    with zipfile.ZipFile(z, "w", zipfile.ZIP_DEFLATED) as f:
        for p in sorted(out.rglob("*")):
            if p.is_file():
                f.write(p, p.relative_to(out.parent))
    print(info)
    print(f"-> {z} ({z.stat().st_size / 2**20:.1f} MiB)")


if __name__ == "__main__":
    main()

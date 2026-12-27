"""The soar kit's teaching pictures, drawn with the kit itself (called by soar_kit.py pack)."""
from __future__ import annotations

from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

INK, DIM, BACK, RED, GREEN = (235, 238, 242), (160, 172, 188), (24, 28, 34), (255, 90, 78), (120, 215, 140)


def font(n):
    for f in ("arial.ttf", "DejaVuSans.ttf"):
        try:
            return ImageFont.truetype(f, n)
        except OSError:
            pass
    return ImageFont.load_default()


F13, F16, F22 = font(13), font(16), font(22)


class Board:
    def __init__(self, w, h, title):
        self.im = Image.new("RGB", (w, h), BACK)
        self.d = ImageDraw.Draw(self.im)
        self.d.text((16, 12), title, INK, F22)

    def text(self, x, y, s, c=INK, f=F13):
        self.d.text((x, y), s, c, f)

    def put(self, a, x, y, z=1, frame=None):
        i = Image.fromarray(a)
        i = i.resize((i.width * z, i.height * z), Image.NEAREST)
        self.im.paste(i, (x, y))
        if frame:
            self.d.rectangle([x - 2, y - 2, x + i.width + 1, y + i.height + 1], outline=frame, width=2)
        return i.size


def build(out: Path, sk, f: dict, T: np.ndarray, ix: dict, r: dict, new4: np.ndarray) -> None:
    ID = sk.at.ID

    def scene(t, z=None, audit=False):
        """Terrain names or ids, and heights, as a picture at 16 px a cell."""
        t = np.array([[ID[c] if isinstance(c, str) else c for c in row] for row in t], np.uint8)
        H, W = t.shape
        z = np.zeros((H, W), np.uint8) if z is None else np.array(z, np.uint8)
        q = sk.run(ix, W, H, terrain=t, height=z, audit=audit)
        return sk.draw(T, sk.cells(q["tiles"], W * H), W, H, 16), q["audit"]

    def field(W, H, fn):
        return [[fn(x, y) for x in range(W)] for y in range(H)]
    rng = np.random.default_rng(4)
    wave = lambda x, a, p, s: a * np.sin(x / p + s) + a * 0.6 * np.sin(x / (p * 0.43) + s * 2.1)

    # 1. every terrain
    ts = ix["terrains"]
    b = Board(1240, 60 + 118 * -(-len(ts) // 5), "Every terrain: its colour in terrain.png, its name, and how it is drawn")
    for i, t in enumerate(ts):
        x, y = 16 + i % 5 * 244, 52 + i // 5 * 118
        b.put(scene([[t["name"]] * 14] * 6)[0][:80], x, y)
        b.d.rectangle([x, y + 84, x + 14, y + 98], fill=tuple(t["rgb"]))
        b.text(x + 20, y + 83, f"{t['name']}  {' '.join(map(str, t['rgb']))}" + ("  MADE" if t["made"] else ""), GREEN if t["made"] else INK)
    b.im.save(out / "01_terrains.png", optimize=True)

    # 2. corners
    b = Board(1180, 640, "Neighbours: a tile is chosen by the terrain at its four corners")
    g0, s0 = ix["terrain"]["grass"], ix["terrain"]["sand"]
    for m in range(16):
        x, y = 20 + m % 8 * 144, 56 + m // 8 * 150
        t = T[s0][..., :3].copy()
        if m:
            o = T[g0 + ix["codes"][m]]
            t[o[..., 3] > 0] = o[o[..., 3] > 0][:, :3]
        b.put(t, x, y, 6)
        for k, (cx, cy) in enumerate(((0, 0), (96, 0), (0, 96), (96, 96))):
            on = m >> k & 1
            b.d.ellipse([x + cx - 7, y + cy - 7, x + cx + 7, y + cy + 7], fill=(40, 150, 90) if on else (235, 205, 120), outline=(0, 0, 0))
        b.text(x + 30, y + 112, "none" if not m else "all" if m == 15 else "+".join(n for k, n in enumerate(("TL", "TR", "BL", "BR")) if m >> k & 1), DIM)
    b.text(20, 366, "Two terrains need 16 corner cases. Each terrain is an overlay with nothing outside its ragged edge, so they stack lowest first:", INK, F16)
    parts = [["sand"] * 8] * 6, field(8, 6, lambda x, y: "grass" if x + y > 5 else "sand"), field(8, 6, lambda x, y: "jungle" if x > 5 and y > 1 else "grass" if x + y > 5 else "sand")
    for k, (p, n) in enumerate(zip(parts, ("1. sand everywhere", "2. grass over it", "3. trees over both: three terrains, one point"))):
        b.put(scene(p)[0], 20 + k * 300, 404, 2)
        b.text(20 + k * 300, 604, n, DIM)
    b.im.save(out / "02_neighbours.png", optimize=True)

    # 3. elevation
    b = Board(1180, 760, "Elevation: paint levels, get cliffs")
    W, H = 34, 20
    z = np.zeros((H, W), int)
    yy, xx = np.mgrid[0:H, 0:W]
    a = np.arctan2(yy - 9.5, (xx - 16.5) / 1.6)
    rad = np.hypot((xx - 16.5) / 1.6, yy - 9.5)
    z[rad < 8.4 + np.sin(a * 3 + 1) * 0.9 + np.sin(a * 7) * 0.5] = 1
    z[np.hypot((xx - 14.5) / 1.7, yy - 8) < 4.6 + np.sin(a * 4) * 0.6] = 2
    terr = field(W, H, lambda x, y: "rock" if z[y, x] or rad[y, x] < 9.6 + np.sin(a[y, x] * 5) * 0.7 else "scree" if rad[y, x] < 11.4 + np.sin(a[y, x] * 4 + 2) else "grass")
    im, _ = scene(terr, z)
    b.put(im, 16, 56)
    for y in range(H):
        for x in range(W):
            c = {0: (44, 58, 52), 1: (150, 116, 104), 2: (214, 176, 162)}[z[y, x]]
            b.d.rectangle([580 + x * 17, 56 + y * 16, 580 + x * 17 + 15, 56 + y * 16 + 14], fill=c)
            b.text(585 + x * 17, 56 + y * 16, str(z[y, x]), (20, 20, 20) if z[y, x] else (110, 130, 120), F13)
    b.text(16, 384, "What you get", DIM), b.text(580, 384, "What you paint in height.png (0, 60, 120, 180 grey = level 0, 1, 2, 3)", DIM)
    names = {4: "BR", 0: ""}
    order = [(8, "top left"), (12, "top edge"), (4, "top right"), (10, "left side"), (15, "level ground"), (5, "right side"), (2, "bottom left"), (3, "south face"), (1, "bottom right"),
             (14, "inner"), (13, "inner"), (11, "inner"), (7, "inner")]
    base = ix["cliff"]["rock"]
    for k, (m, n) in enumerate(order):
        x, y = (16 + k % 3 * 110, 420 + k // 3 * 108) if k < 9 else (400 + (k - 9) % 2 * 110, 420 + (k - 9) // 2 * 108)
        t = T[g0][..., :3].copy() if m != 15 else T[ix["terrain"]["rock"]][..., :3].copy()
        o = T[base + m] if m != 15 else None
        if o is not None:
            t[o[..., 3] > 0] = o[o[..., 3] > 0][:, :3]
        b.put(t, x, y, 5)
        b.text(x, y + 83, n, DIM)
    for k, s in enumerate(("Light comes from the top left. The top edge is a thin bright lip,", "the left side is lit, the right side is dark, and the south face is", "the tall dark wall. That is why height reads at all.",
                           "", "Rules", "- One level at a time: 0 to 1 to 2, never 0 to 2.", "- Keep each level at least 3 cells wide.", "- Only rock is raised. Its lip is always rock, even under trees.",
                           "- Outlines step and bulge. A long level cliff is a seam too.", "- Leave 1 to 3 cells of flat rock, then scree, before grass or trees.")):
        b.text(640, 424 + k * 26, s, INK, F16)
    b.im.save(out / "03_elevation.png", optimize=True)

    # 4. coasts
    b = Board(1180, 560, "Coasts: a beach, a bank and a cliff are three different edges")
    W, H = 70, 26

    def coast(x, y):
        c = 11 + wave(x, 1.7, 5.1, 0.4) + wave(x, 0.8, 2.2, 2)
        if x < 25 + wave(y, 1.2, 3, 0):
            return "grass" if y < c - 5 + wave(x, .8, 3, 1) else "sand" if y < c else "shoal" if y < c + 3.5 + wave(x, 1.1, 3.7, 3) else "sea" if y < c + 10 + wave(x, 1.6, 6, 1) else "deep"
        if x < 47 + wave(y, 1.1, 3.5, 2):
            return "jungle" if y < c - 4 + wave(x, 1, 2.6, 0) else "grass" if y < c else "sea" if y < c + 11 + wave(x, 1.4, 5, 4) else "deep"
        return "grass" if y < c - 7 + wave(x, .8, 3, 1) else "scree" if y < c - 5 + wave(x, .7, 2.4, 2) else "rock" if y < c + 1 else "sea" if y < c + 11 + wave(x, 1.5, 5, 2) else "deep"
    t = field(W, H, coast)
    zz = [[1 if t[y][x] == "rock" and all(t[min(H - 1, max(0, y + q))][min(W - 1, max(0, x + p))] in ("rock", "sea") for q in (-1, 0, 1) for p in (-1, 0, 1)) else 0 for x in range(W)] for y in range(H)]
    b.put(scene(t, zz)[0], 30, 52)
    for x, h, s in ((30, "Beach", "grass, sand 3 to 6 wide, shoal, sea, deep. Foam line."), (440, "Bank", "trees, grass 2 to 5 wide, sea. Earth lip, shaded water."), (790, "Cliff", "grass, scree, raised rock, sea. No beach under it.")):
        b.text(x, 478, h, INK, F16), b.text(x, 502, s, DIM)
    b.im.save(out / "04_coasts.png", optimize=True)

    # 5. bridges
    rows = [("rock_lava", "jungle"), ("rock_lava", "grass"), ("rock_ash", "forest"), ("ashwood", "jungle"), ("ash", "grass"), ("rock_lava", "rock_ash"), ("rock", "rock_ash"), ("sand", "forest"), ("rock", "jungle")]
    b = Board(1180, 60 + len(rows) * 116, "From one land to another: the steps in between (made for this kit where vanilla has none)")
    for k, (p, q) in enumerate(rows):
        way = _path(ix, p, q)
        w = [9 if i in (0, len(way) - 1) else 5 for i in range(len(way))]
        edge = np.cumsum(w)
        W = int(edge[-1])
        t = field(W, 6, lambda x, y: way[min(len(way) - 1, int(np.searchsorted(edge[:-1], x + wave(y, 1.0, 1.4, x // 6 + k), "right")))])
        b.put(scene(t)[0], 16, 56 + k * 116)
        b.text(30 + W * 16, 84 + k * 116, " > ".join(way), INK, F16)
    b.im.save(out / "05_bridges.png", optimize=True)

    # 6. seams
    b = Board(1180, 700, "What counts as a seam")
    W, H = 34, 17
    bad1 = field(W, H, lambda x, y: "jungle" if x < 17 else "rock_lava")
    bad2 = field(W, H, lambda x, y: "jungle" if x + y < 25 else "rock_lava")
    good = field(W, H, lambda x, y: _band(x + wave(y, 1.9, 2.7, 1) + wave(y, .8, 1.1, 3)))
    good2 = field(W, H, lambda x, y: _band((x + y) * .8 - 3 + wave(x - y, 2.0, 3.1, 0) + wave(x - y, .8, 1.3, 2)))
    for k, (t, s, ok) in enumerate(((bad1, "WRONG: a straight line, and lava rock against trees", 0), (good, "RIGHT: rock, scorched ground, dry grass, trees, wandering", 1),
                                    (bad2, "WRONG: a slanted line is still a straight line", 0), (good2, "RIGHT: the same slope, but no stretch of it is straight", 1))):
        im, au = scene(t, audit=True)
        x, y = 16 + k % 2 * 580, 56 + k // 2 * 320
        b.put(im, x, y, 1, GREEN if ok else RED)
        b.text(x, y + 280, s, GREEN if ok else RED, F16)
        c = au["count"]
        b.text(x, y + 300, f"audit: STRAIGHT {c['STRAIGHT']}, CONTACT {c['CONTACT']}", DIM)
    b.im.save(out / "06_seams.png", optimize=True)

    # 7. a map's edge, before and after
    old = Image.open(sk.ROOT / "jade" / "docs" / "design" / "soar_kit_before.png").convert("RGB")   # the map of 2026-12-15
    box = (400, 180, 1290, 760)
    b = Board(1800, 660, "Real maps: the ground runs on through a map's edge")
    n = Image.fromarray(new4).crop(box)
    d = ImageDraw.Draw(n)
    for v in f["w"]["maps"].values():
        d.rectangle([v["x"] * 4 - box[0], v["y"] * 4 - box[1], (v["x"] + v["w"]) * 4 - box[0] - 1, (v["y"] + v["h"]) * 4 - box[1] - 1], outline=(255, 255, 255))
    b.im.paste(old, (8, 50))
    b.text(8, 636, "Before: each gap copied its nearest map, so areas met in straight and slanted lines", RED, F16)
    x = 904
    b.im.paste(n, (x, 50))
    b.text(x, 636, "The draft in this pack, map edges in white: most ground crosses them. The top edge of this gap still shows; fix those by hand", GREEN, F16)
    b.im.save(out / "07_map_edges.png", optimize=True)

    # 8. the whole draft at game zoom, halved
    im = Image.fromarray(new4)
    im.resize((im.width // 2, im.height // 2), Image.BOX).save(out / "08_draft_map.png", optimize=True)


def _band(v):
    return "jungle" if v < 11 else "drygrass" if v < 15.5 else "scree_lava" if v < 20.5 else "rock_lava"


def _path(ix, a, b):
    """The same shortest way soarkit.js takes: water is never a step between two lands."""
    names = [t["name"] for t in ix["terrains"]]
    wet = {t["name"] for t in ix["terrains"] if t["family"] == "water"}
    near = {n: set() for n in names}
    for p, q in ix["touch"]:
        near[p].add(q), near[q].add(p)
    step, todo = {b: b}, [b]
    while todo:
        c = todo.pop(0)
        for n in names:
            if n in near[c] and n not in step and not (c != b and c in wet and b not in wet and n not in wet):
                step[n] = c
                todo.append(n)
    out = [a]
    while out[-1] != b:
        out.append(step[out[-1]])
    return out

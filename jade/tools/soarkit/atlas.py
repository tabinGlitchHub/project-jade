"""Soar kit atlas (goal 13, second Claude Design attempt): one 16x16 tile atlas that can draw any terrain next to any
other. Used by jade/tools/soar_kit.py.

A cell is drawn from the terrain at its four corners. Each terrain has a full tile plus an overlay for every way it can
fill some of the corners, with a ragged edge and nothing outside it, so terrains stack lowest first and any two (or
three, or four) meet without a tile of their own. Edges cross a cell's side at one of two places, picked per side, so
both neighbours agree and long borders don't repeat.

Vanilla art is copied where it exists (fills, trees, cliffs, boulders). Made here, because Emerald has none: the overlay
edges, the shore rims, and the in-between terrains marked MADE in TERRAINS.
"""
from __future__ import annotations

import numpy as np

TL, TR, BL, BR = 1, 2, 4, 8
CROSS = (6, 10)                                  # where an edge may cross a cell's side, in pixels
FILLS = 4                                        # variants of a full tile
GRASS = [(115, 197, 164), (164, 213, 197), (65, 180, 131)]
SAND_RIM = (222, 164, 82)

# name, paint colour, family, made here?, what it is for. The order is the stacking order, lowest first.
TERRAINS = [
    ("deep", (20, 40, 120), "water", False, "Open ocean far from land."),
    ("sea", (40, 80, 200), "water", False, "The normal sea, and rivers that reach it."),
    ("shoal", (150, 165, 215), "water", False, "Pale shallows round beaches, reefs and islets."),
    ("pond", (90, 190, 250), "water", False, "Still lakes and ponds. Never touches the sea."),
    ("sand", (230, 210, 140), "ground", False, "Beaches and Route 111's desert."),
    ("scrubsand", (205, 205, 120), "ground", True, "Sand with grass tufts: sand to grass."),
    ("dirt", (150, 100, 90), "ground", False, "Bare brown earth."),
    ("ash", (175, 175, 145), "ground", False, "Volcanic ash ground of Routes 113 and 114."),
    ("cinder", (190, 145, 140), "ground", False, "Pinkish gravel round Fallarbor."),
    ("ashgrass", (150, 195, 150), "ground", True, "Grass dusted with ash: ash to grass."),
    ("drygrass", (185, 200, 100), "ground", True, "Parched grass: scorched ground, dirt or sand to grass."),
    ("grass", (115, 220, 150), "ground", False, "Plain grass."),
    ("meadow", (190, 245, 210), "ground", False, "Light grass for clearings."),
    ("scree", (170, 140, 110), "ground", True, "Grass broken by brown stones: brown rock to grass or trees."),
    ("scree_ash", (140, 140, 105), "ground", True, "Ash broken by olive stones: ash rock to ash or ash grass."),
    ("scree_lava", (150, 60, 45), "ground", True, "Scorched earth with red stones: lava rock to anything living."),
    ("rock", (200, 150, 130), "rock", False, "Brown mountain rock (Routes 111 to 116, sea cliffs)."),
    ("rock_dust", (190, 180, 140), "rock", True, "Brown rock turning to ash rock."),
    ("rock_ash", (210, 210, 170), "rock", False, "Ash-grey rock (Route 113 and 114, Meteor Falls)."),
    ("rock_rust", (205, 120, 95), "rock", True, "Brown rock turning to lava rock."),
    ("rock_cinder", (175, 130, 100), "rock", True, "Lava rock turning to ash rock."),
    ("rock_lava", (220, 90, 70), "rock", False, "Mt. Chimney's red rock (Route 112, Lavaridge)."),
    ("rock_white", (245, 245, 235), "rock", False, "White crater rock (Sootopolis, Route 126)."),
    ("forest", (40, 130, 60), "forest", False, "Big round trees (Littleroot, Petalburg, Rustboro, Route 121)."),
    ("jungle", (20, 90, 40), "forest", False, "Dense conifers (Routes 117 to 120 and 123, Fortree)."),
    ("palmwood", (90, 140, 40), "forest", False, "Dewford's trees, standing on sand."),
    ("ashpine", (95, 125, 50), "forest", True, "Dusty conifers: jungle or forest to ash woods."),
    ("emberwood", (120, 80, 30), "forest", True, "Singed conifers: scorched ground to forest."),
    ("ashwood", (130, 150, 60), "forest", False, "Fallarbor's olive bushes (Routes 113 and 114)."),
]
ID = {t[0]: i for i, t in enumerate(TERRAINS)}

# Which terrains may touch. Anything else needs the steps between them (the shortest way through this list).
TOUCH = """deep sea|sea shoal|sea sand|sea grass|sea scree|sea rock|sea rock_white|sea rock_ash|sea rock_dust|shoal sand
shoal grass|shoal rock|shoal rock_white|shoal scree|pond grass|pond rock|pond sand|pond ashgrass|pond rock_ash|pond scree
sea ashgrass|sand scrubsand|sand grass|sand rock|sand palmwood|sand dirt|scrubsand grass|scrubsand drygrass|scrubsand palmwood
scrubsand rock|scrubsand scree|palmwood grass|palmwood forest|dirt drygrass|dirt grass|dirt scree|dirt rock|dirt cinder
ash ashgrass|ash cinder|ash scree_ash|ash rock_ash|ash ashwood|cinder ashwood|cinder scree_ash|cinder rock_ash|cinder rock_dust
ashgrass grass|ashgrass ashpine|ashgrass ashwood|ashgrass scree_ash|ashgrass scree|drygrass grass|drygrass scree
drygrass emberwood|drygrass forest|drygrass jungle|grass meadow|grass scree|grass forest|grass jungle|grass ashpine|grass rock
meadow forest|meadow jungle|scree rock|scree rock_dust|scree rock_rust|scree forest|scree jungle|scree scree_ash|scree ashpine
scree_ash rock_ash|scree_ash rock_dust|scree_ash ashwood|scree_ash ashpine|scree_lava rock_lava|scree_lava rock_rust
scree_lava rock_cinder|scree_lava drygrass|scree_lava emberwood|scree_lava dirt|scree_lava scree|rock rock_dust|rock rock_rust
rock_dust rock_ash|rock_rust rock_lava|rock_cinder rock_lava|rock_cinder rock_ash|rock rock_white|forest jungle|forest ashpine
jungle ashpine|jungle emberwood|forest emberwood|ashpine ashwood|sand scree
sea rock_lava|sea rock_rust|sea rock_cinder|sea scree_lava|sea scree_ash|sea ash|sea cinder|sea dirt|sea drygrass|sea scrubsand
sea meadow|pond meadow|pond scree_ash|pond dirt|pond drygrass|scree_lava ash|scree_lava cinder|scree_lava rock_ash
scree_lava rock_dust|scree_lava rock|scree_lava scree_ash|scree rock_cinder|scree rock_ash|cinder dirt|cinder ashgrass""".replace("\n", "|")
# rock drawn on a cliff's edge when the raised ground isn't rock
ROCK_OF = {"ash": "rock_ash", "cinder": "rock_ash", "ashgrass": "rock_ash", "scree_ash": "rock_ash", "ashwood": "rock_ash",
           "ashpine": "rock_dust", "scree_lava": "rock_lava", "emberwood": "rock_rust"}
CLIFF_MIDS = {BR: 0x68, BL | BR: 0x69, BL: 0x6A, TR | BR: 0x70, TL | BL: 0x72, TR: 0x78, TL | TR: 0x79, TL: 0x7A,
              15 - TL: 0xBE, 15 - TR: 0xBF, 15 - BL: 0x89, 15 - BR: 0x74}


def rgba(rgb: np.ndarray, a=255) -> np.ndarray:
    out = np.empty((*rgb.shape[:2], 4), np.uint8)
    out[..., :3], out[..., 3] = rgb, a
    return out


def cut(rgb: np.ndarray, back) -> np.ndarray:
    """The tile with its background removed: `back` colours reachable from the tile's border."""
    is_back = np.zeros(rgb.shape[:2], bool)
    for c in back:
        is_back |= (rgb == np.array(c, np.uint8)).all(-1)
    n, m = is_back.shape
    out = np.zeros_like(is_back)
    todo = [(y, x) for y in range(n) for x in range(m) if y in (0, n - 1) or x in (0, m - 1)]
    while todo:
        y, x = todo.pop()
        if 0 <= y < n and 0 <= x < m and is_back[y, x] and not out[y, x]:
            out[y, x] = True
            todo += [(y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)]
    r = rgba(rgb)
    r[out] = 0
    return r


def crossings(m: int) -> str:
    """Sides of the cell an edge crosses, in the order of the variant's bits."""
    c = [bool(m & b) for b in (TL, TR, BL, BR)]
    return "".join(s for s, on in (("T", c[0] != c[1]), ("R", c[1] != c[3]), ("B", c[2] != c[3]), ("L", c[0] != c[2])) if on)


def codes() -> list[int]:
    """First tile of each corner mask inside a terrain's row; mask 15 (full) comes first."""
    at, n = [0] * 16, FILLS
    for m in range(1, 15):
        at[m] = n
        n += 1 << len(crossings(m))
    return at + [n]


def shape(m: int, v: int) -> np.ndarray:
    """16x16 True where the terrain is, for corner mask m and crossing variant v."""
    if m == 15:
        return np.ones((16, 16), bool)
    if bin(m).count("1") == 3:                                    # one corner missing
        return ~shape(15 - m, v)
    pos = {s: CROSS[v >> i & 1] for i, s in enumerate(crossings(m))}
    rng = np.random.default_rng(m * 97 + v)
    a, f = rng.uniform(0.6, 1.5), rng.choice([2, 3])
    yy, xx = np.mgrid[0:16, 0:16] + 0.5

    def corner(b):
        top, left = b in (TL, TR), b in (TL, BL)
        rx, ry = pos["T" if top else "B"], pos["L" if left else "R"]
        if not left:
            rx = 16 - rx
        if not top:
            ry = 16 - ry
        dx, dy = (xx if left else 16 - xx), (yy if top else 16 - yy)
        ang = np.arctan2(dy, dx)
        rag = 1 + 0.13 * a * np.sin(2 * f * ang) * np.sin(2 * ang)
        return (dx / rx) ** 1.8 + (dy / ry) ** 1.8 < rag ** 1.8
    ones = [b for b in (TL, TR, BL, BR) if m & b]
    if len(ones) == 1:
        return corner(ones[0])
    if m in (TL | BR, TR | BL):
        return corner(ones[0]) | corner(ones[1])
    s = {TL | TR: ("L", "R", xx, yy), BL | BR: ("L", "R", xx, yy), TL | BL: ("T", "B", yy, xx), TR | BR: ("T", "B", yy, xx)}[m]
    t = s[2] / 16
    line = pos[s[0]] + (pos[s[1]] - pos[s[0]]) * t * t * (3 - 2 * t) + a * np.sin(np.pi * t) * np.sin(np.pi * f * t)
    return s[3] < line if m in (TL | TR, TL | BL) else s[3] >= line


def grow(a: np.ndarray, n: int = 1) -> np.ndarray:
    for _ in range(n):
        p = np.pad(a, 1, mode="edge")
        a = a | p[:-2, 1:-1] | p[2:, 1:-1] | p[1:-1, :-2] | p[1:-1, 2:]
    return a


# little shapes for made ground, all kept off the tile's border so any two tiles meet
STONE = ["022", "2113", "1133", ".33"]
PEBBLE = ["21", "13"]
TUFT = ["1.1", "121", ".2."]
SPECK = ["1"]


def ground(base, marks, seed) -> np.ndarray:
    rng = np.random.default_rng(seed)
    t = np.empty((16, 16, 3), np.uint8)
    t[:] = base
    used = np.zeros((16, 16), bool)
    for art, cols, n in marks:
        h, w = len(art), max(map(len, art))
        for _ in range(n):
            for _try in range(12):
                y, x = rng.integers(1, 16 - h), rng.integers(1, 16 - w)
                if not used[y:y + h, x:x + w].any():
                    used[max(0, y - 1):y + h + 1, max(0, x - 1):x + w + 1] = True
                    for j, row in enumerate(art):
                        for i, ch in enumerate(row):
                            if ch not in ". ":
                                t[y + j, x + i] = cols[int(ch) % len(cols)]
                    break
    return t


def build(tile) -> tuple[np.ndarray, dict]:
    """tile(tileset name, metatile) -> 16x16x3. Returns the atlas (tiles, 16, 16, 4) and its index."""
    G = lambda m: tile("Petalburg", m)
    F = lambda m: tile("Fallarbor", m)
    L = lambda m: tile("Lavaridge", m)
    M = lambda m: tile("Mossdeep", m)

    # rock colours: the same drawing in each family, so a colour map is read off matching pixels
    def ramp(pairs):
        votes = {}
        for a, b in pairs:
            for ca, cb in zip(a.reshape(-1, 3).tolist(), b.reshape(-1, 3).tolist()):
                votes.setdefault(tuple(ca), {}).setdefault(tuple(cb), 0)
                votes[tuple(ca)][tuple(cb)] += 1
        return {a: max(v, key=v.get) for a, v in votes.items()}
    R = [(238, 213, 205), (222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82)]

    def by_light(tiles):
        """The family's rock colours, light to dark, stretched over brown rock's six."""
        px = np.concatenate([t.reshape(-1, 3) for t in tiles])
        cols, n = np.unique(px, axis=0, return_counts=True)
        keep = [tuple(c) for c, k in zip(cols.tolist(), n) if k >= 8 and tuple(c) not in GRASS
                and not (c[2] > c[0] + 20) and not (abs(c[0] - c[1]) < 6 and abs(c[2] - c[0]) in range(5, 12))]
        keep.sort(key=lambda c: -(c[0] * 3 + c[1] * 6 + c[2]))
        at = np.linspace(0, len(keep) - 1, 6)
        arr = np.array(keep, float)
        return [tuple(int(v) for v in arr[int(round(k))]) for k in at]
    fam = {"rock": R, "rock_ash": by_light([F(0x238), F(0x241), F(0x249), F(0x242)]),
           "rock_lava": by_light([L(0x26B), L(0x271), L(0x274), L(0x272)]),
           "rock_white": by_light([M(0x2AB), M(0x2B1), M(0x2B9), M(0x2B2)])}
    mix = lambda a, b, k=0.5: [tuple(int(round(p * (1 - k) + q * k)) for p, q in zip(c, d)) for c, d in zip(a, b)]
    fam["rock_dust"] = mix(fam["rock"], fam["rock_ash"])
    fam["rock_rust"] = mix(fam["rock"], fam["rock_lava"])
    fam["rock_cinder"] = mix(fam["rock_lava"], fam["rock_ash"])

    def recolour(img, src, dst):
        out = img.copy()
        for a, b in zip(src, dst):
            out[(img[..., :3] == np.array(a, np.uint8)).all(-1), :3] = b
        return out

    def tint(img, to, k):
        """Pull a tile toward a colour, keeping its light and dark."""
        a = img[..., :3].astype(float)
        lum = a @ (0.3, 0.59, 0.11)
        want = np.array(to, float) * (lum / max(1.0, np.dot(to, (0.3, 0.59, 0.11))))[..., None]
        out = img.copy()
        out[..., :3] = np.clip(a * (1 - k) + want * k, 0, 255).astype(np.uint8)
        return out

    g0, g1, g2 = GRASS
    dry, ashg, sand, dirt = (180, 197, 123), (148, 189, 148), (222, 205, 123), (156, 115, 106)
    ashc = tuple(int(v) for v in np.median(F(0x218).reshape(-1, 3), 0))
    burnt = (139, 82, 65)
    lava, ashr = fam["rock_lava"], fam["rock_ash"]
    made = {
        "scrubsand": lambda s: ground(sand, [(TUFT, [g2, g2, (41, 148, 98)], 3), (SPECK, [(238, 230, 164)] * 2, 5), (SPECK, [g0, g0], 5)], s),
        "ashgrass": lambda s: ground(ashg, [(PEBBLE, [ashc, ashc, (197, 197, 172), ashc], 4), (TUFT, [g2, (98, 172, 123), g2], 2), (SPECK, [(197, 205, 180)] * 2, 6)], s),
        "drygrass": lambda s: ground(dry, [(TUFT, [(139, 164, 74), (139, 164, 74), (115, 139, 65)], 3), (SPECK, [(213, 222, 156)] * 2, 6), (SPECK, [g0, g0], 4)], s),
        "scree": lambda s: ground(tuple(int(v) for v in np.mean([g0, R[2]], 0)), [(STONE, [R[1], R[1], R[0], R[4]], 2), (PEBBLE, [R[2], R[2], R[1], R[4]], 3), (TUFT, [g2, g2, g0], 2)], s),
        "scree_ash": lambda s: ground(tuple(int(v) for v in np.mean([ashc, ashr[2]], 0)), [(STONE, [ashr[1], ashr[1], ashr[0], ashr[4]], 2), (PEBBLE, [ashr[2], ashr[2], ashr[1], ashr[4]], 4)], s),
        "scree_lava": lambda s: ground(burnt, [(STONE, [lava[1], lava[1], lava[0], lava[5]], 2), (PEBBLE, [lava[2], lava[2], lava[1], lava[5]], 3), (SPECK, [(90, 49, 41)] * 2, 7), (SPECK, [dry, dry], 2)], s),
    }
    fir = [G(0xC6), G(0xC7)]
    trees = {"jungle": fir, "palmwood": [tile("Dewford", 0x243)] * 2,
             "ashpine": [tint(t, (148, 164, 82), 0.62) for t in fir], "emberwood": [tint(t, (148, 98, 41), 0.6) for t in fir]}
    big = [G(m) for m in (0x1D4, 0x1D5, 0x1DC, 0x1DD)]
    bush = [F(m) for m in (0x26B, 0x26C, 0x273, 0x274)]
    canopy = {**trees, "forest": big, "ashwood": bush}

    def floor(name, s):
        """Undergrowth in the canopy's own average colour, so a gap between trees never shows at 1/4 zoom."""
        px = np.concatenate([t.reshape(-1, 3) for t in canopy[name]]).astype(float)
        c = px.mean(0)
        dark, light = c * 0.72, c * 0.5 + np.percentile(px, 80, axis=0) * 0.5
        q = lambda v: tuple(int(x) for x in np.clip(v, 0, 255))
        return ground(q(c), [(TUFT, [q(light), q(light), q(dark)], 4), (PEBBLE, [q(dark), q(c * 0.85), q(dark), q(dark)], 3), (SPECK, [q(light)] * 2, 6)], s)

    plain = {"deep": G(0x14F), "sea": G(0x170), "shoal": G(0x19E), "pond": G(0xA1), "sand": G(0x124), "dirt": G(0x10C),
             "ash": F(0x218), "cinder": F(0x279), "grass": G(0x001), "meadow": G(0x1D9)}

    def fill(name, k):
        if name in plain:
            return plain[name]
        if name in made:
            return made[name](ID[name] * 10 + k)
        if name in fam:
            return recolour(G(0x71), R, fam[name])
        return floor(name, ID[name] * 10 + k)

    tiles, index = [], {"terrain": {}, "rim": {}, "cliff": {}, "tree": {}, "big": {}, "object": {}}
    at = codes()
    masks = [(m, v) for m in range(1, 15) for v in range(1 << len(crossings(m)))]

    # terrains: four fills, then an overlay per mask and variant
    for i, (name, _, family, *_x) in enumerate(TERRAINS):
        index["terrain"][name] = len(tiles)
        fills = [fill(name, k) for k in range(FILLS)]
        tiles += [rgba(f) for f in fills]
        body = np.concatenate([f.reshape(-1, 3) for f in fills]).astype(float).mean(0)
        rim = np.array(SAND_RIM if name == "sand" else body * (0.62 if family == "forest" else 0.80), float)
        for m, v in masks:
            s = shape(m, v)
            t = rgba(fills[v % FILLS], 0)
            t[s, 3] = 255
            edge = s & grow(~s)
            rng = np.random.default_rng(i * 1000 + m * 20 + v)
            if family == "water":                                   # water depths melt into each other
                t[edge & (rng.random((16, 16)) < 0.5), 3] = 0
            else:
                t[edge, :3] = rim.astype(np.uint8)
            near = ~s & grow(s, 3)
            crumbs = near & (rng.random((16, 16)) < (0.22 if family == "water" else 0.13))
            t[crumbs] = [*fills[0][8, 8], 255]
            tiles.append(t)

    # rims laid over a land-water edge: a beach (foam) or a grassy bank (earth lip, shaded water)
    for name in ("beach", "bank"):
        index["rim"][name] = len(tiles) - FILLS                     # so the same code offsets work
        for m, v in masks:
            s = shape(m, v)
            t = np.zeros((16, 16, 4), np.uint8)
            if name == "beach":
                t[~s & grow(s, 3)] = (115, 148, 230, 255)
                t[~s & grow(s, 1)] = (205, 222, 246, 255)
                t[s & grow(~s, 1)] = (*SAND_RIM, 255)
            else:
                t[~s & grow(s, 3)] = (57, 82, 172, 255)
                t[~s & grow(s, 1)] = (41, 57, 131, 255)
                t[s & grow(~s, 2)] = (131, 90, 90, 255)
                t[s & grow(~s, 1)] = (98, 65, 82, 255)
            tiles.append(t)

    # cliffs, one set per rock: vanilla's nine pieces and four inner corners, cut free of the grass behind them
    for name, cols in fam.items():
        index["cliff"][name] = start = len(tiles)
        parts = {m: recolour(cut(G(mid), GRASS), R, cols) for m, mid in CLIFF_MIDS.items()}
        for m in range(16):
            if m in parts:
                tiles.append(parts[m])
            elif m in (TL | BR, TR | BL):                           # two raised corners touching at a point
                a, b = (parts[TL], parts[BR]) if m == TL | BR else (parts[TR], parts[BL])
                t = a.copy()
                t[b[..., 3] > 0] = b[b[..., 3] > 0]
                tiles.append(t)
            else:
                tiles.append(np.zeros((16, 16, 4), np.uint8))
        assert len(tiles) == start + 16

    for name, ts in trees.items():
        index["tree"][name] = len(tiles)
        tiles += [rgba(t) for t in ts]
    index["big"]["forest"] = len(tiles)
    tiles += [rgba(t) for t in big]
    index["big"]["ashwood"] = len(tiles)
    tiles += [rgba(t) for t in bush]

    # single things that stand on open ground
    lone = cut(G(0x00E), GRASS)
    boulder = cut(G(0x0E1), GRASS)
    obj = {
        "tree_green": lone, "tree_ash": tint(lone, (148, 164, 82), 0.62), "tree_ember": tint(lone, (148, 98, 41), 0.6),
        "flowers": cut(G(0x004), GRASS), "tallgrass": cut(G(0x015), GRASS), "fern": cut(G(0x00D), GRASS),
        "boulder": boulder, "boulder_ash": recolour(boulder, R, ashr), "boulder_lava": recolour(boulder, R, lava),
        "searock": cut(G(0x194), [tuple(c) for c in np.unique(G(0x19E).reshape(-1, 3), axis=0).tolist()]),
    }
    for name, t in obj.items():
        index["object"][name] = len(tiles)
        tiles.append(t)
    index.update(codes=at[:16], row=at[16], fills=FILLS, count=len(tiles), columns=at[16],
                 terrains=[{"name": n, "rgb": list(c), "family": f, "made": md, "use": u} for n, c, f, md, u in TERRAINS],
                 touch=[p.split() for p in TOUCH.split("|")], rock_of=ROCK_OF)
    return np.array(tiles), index


def sheet(tiles: np.ndarray, columns: int) -> np.ndarray:
    rows = -(-len(tiles) // columns)
    out = np.zeros((rows * 16, columns * 16, 4), np.uint8)
    for i, t in enumerate(tiles):
        y, x = divmod(i, columns)
        out[y * 16:y * 16 + 16, x * 16:x * 16 + 16] = t
    return out

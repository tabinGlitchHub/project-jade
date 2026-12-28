"""The soaring map in the four seasons (goals 13 and 27), for soarmap.py.

Every full-size tile gets the season's own colours before it is shrunk, read from what the ground uses: the colour tables of
src/jade_season.c and the snowy roofs of src/data/jade_seasons_gfx.h. So a new season colour there reaches this map with the
next `soarmap.py --export`. Summer is the map as it is.
"""
from __future__ import annotations

import re

import numpy as np

import mapview as mv
import soarmap as sm

SEASONS = ["spring", "summer", "autumn", "winter"]              # as enum JadeSeason
OTHER = {"spring": 0, "autumn": 1, "winter": 2}                 # the place in jade_season.c's tables, which leave summer out
ICE = (0xB4, 0xDE, 0xF6)                                        # ICE_COLOR
TREES = range(468, 488)                                         # as IsTreeAt
SECOND = {"Petalburg", "Lilycove", "Dewford", "Sootopolis", "Rustboro"}     # FindSecondTreePalette: tilesets with a third tree colour
NO_ICE = ("SOOTOPOLIS", "SAFARI", "MT_PYRE")                    # HasFreezingPonds


def _hex(s: str) -> tuple:
    return tuple(bytes.fromhex(s))


def _five(c) -> int:
    return (int(c[0]) >> 3) << 10 | (int(c[1]) >> 3) << 5 | int(c[2]) >> 3


def _lum(c) -> np.ndarray:
    return np.asarray(c, float) @ (.3, .59, .11)


class Tables:
    """What the ground uses."""

    def __init__(self):
        src = (sm.ROOT / "src" / "jade_season.c").read_text(encoding="utf-8")
        self.rows = [[_hex(v) for v in m] for m in
                     re.findall(r"^\s+COLOR\(0x(\w+), 0x(\w+), 0x(\w+), 0x(\w+)\)", src, re.M)]
        part = lambda name: [_hex(v) for v in re.findall(r"HEX\(0x(\w+)\)", re.search(name + r"\S* =.*?\n\{(.*?)\n\};", src, re.S).group(1))]
        self.flowers, self.trees = part(r"sFlowerColors\[3\]"), part(r"sTreeColors\[3\]")
        if len(self.rows) < 10 or len(self.flowers) != 9 or len(self.trees) != 24:
            raise SystemExit("soar_seasons: the colour tables in src/jade_season.c look different now")
        gfx = (sm.ROOT / "src" / "data" / "jade_seasons_gfx.h").read_text(encoding="utf-8")
        self.snow = {}
        for name, body in re.findall(r"sSnowTiles_(\w+)\[\] =\n\{(.*?)\n\};", gfx, re.S):
            words = [int(v, 16) for v in re.findall(r"0x(\w{8})", body)]
            runs = re.findall(r"\{(\d+), (\d+)\}", re.search(rf"sSnowRuns_{name}\[\] =\n\{{(.*?)\n\}};", gfx, re.S).group(1))
            ids = [t for a, n in runs for t in range(int(a), int(a) + int(n))]
            if len(ids) * 8 != len(words):
                raise SystemExit(f"soar_seasons: {name}'s snow tiles and runs differ in number")
            self.snow[name] = {t: np.array([[words[i * 8 + y] >> 4 * x & 15 for x in range(8)] for y in range(8)], np.uint8)
                               for i, t in enumerate(ids)}

    def ground(self, img: np.ndarray, season: str, soft: bool) -> np.ndarray:
        """Swap the ground's greens. soft: greens the game's tables don't have (tiles made for the gaps) follow the nearest shades."""
        if season == "summer":
            return img
        k = OTHER[season] + 1
        lut = {_five(r[0]): r[k] for r in self.rows}
        cols, inv = np.unique(img.reshape(-1, 3), axis=0, return_inverse=True)
        out = cols.copy()
        for i, c in enumerate(cols):
            exact = lut.get(_five(c))
            if exact:
                out[i] = exact
            elif soft:
                r, g, b = map(float, c)
                green = np.clip((g - max(r, b)) / 14, 0, 1) * np.clip((g - b) / 10 + .4, 0, 1)
                if green > 0:
                    leaf = _lum(c) < 118
                    ids = [3, 2, 1, 0] if leaf else [9, 8, 7, 6]    # rows of sSeasonColors, dark to light
                    x = [_lum(self.rows[j][0]) for j in ids]
                    to = np.array([np.interp(_lum(c), x, [self.rows[j][k][q] for j in ids]) for q in range(3)])
                    f = green * (.95 if leaf else .8)
                    out[i] = np.clip(np.array(c, float) * (1 - f) + to * f, 0, 255)
        return out[inv.reshape(-1)].reshape(img.shape)

    def tree(self, img: np.ndarray, season: str, colour: int) -> np.ndarray:
        """A tree in its second or third colour (sTreeColors)."""
        out = img.copy()
        c = (img[..., 0].astype(int) >> 3) << 10 | (img[..., 1].astype(int) >> 3) << 5 | img[..., 2] >> 3
        for r, new in zip(self.rows[:4], self.trees[OTHER[season] * 8 + (colour - 1) * 4:]):
            out[..., :3][c == _five(r[0])] = new
        out[..., :3] = self.ground(out[..., :3], season, False)
        return out


def season_pair(p, key, season: str, t: Tables):
    """A tileset pair in a season's colours; key: its two tilesets' names."""
    q = sm.Pair(p.lay)
    if season == "summer":
        return q
    q.pals = t.ground(p.pals, season, False).copy()
    if key[0].endswith("General"):
        q.pals[2, 9:12] = t.flowers[OTHER[season] * 3:][:3]
    if season == "winter":
        for first, name in ((0, key[0][9:]), (512, key[1][9:])):
            q.tiles.update({first + n: v for n, v in t.snow.get(name, {}).items()})
    return q


def sky_isle(season: str) -> tuple[np.ndarray, list]:
    """The floating island (G25-k) over its shadow, half the size of the ground's maps: 128x128 colour numbers (0: see-through) and the 16 colours."""
    from PIL import Image
    lay = mv.Layout("MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND")
    p = season_pair(sm.Pair(lay), ("gTileset_General", "gTileset_SkyIsle"), season, Tables())
    x0, y0, n, size = 6, 0, 64, 128                              # the island without its small neighbours
    big = np.concatenate([np.concatenate([p.metatile(lay.blocks[y * lay.width + x] & 0x3FF) for x in range(x0, x0 + n)], 1)
                          for y in range(y0, y0 + n)])
    sky = np.isin(big.astype(int) @ (65536, 256, 1), [int(np.dot(c, (65536, 256, 1))) for c in p.pals[6][1:5]])
    parts, _ = sm._label(~sky)
    body = (parts == np.bincount(parts[parts > 0]).argmax()).astype(float)
    area = lambda a: np.asarray(Image.fromarray(a.astype(np.float32)).resize((size, size), Image.BOX))
    cover = area(body)
    rgb = np.stack([area(big[..., c] * body) for c in range(3)], -1) / np.maximum(cover, .01)[..., None]
    on = cover > .5
    pad = np.pad(on, 1)
    rim = on & ~(pad[:-2, 1:-1] & pad[2:, 1:-1] & pad[1:-1, :-2] & pad[1:-1, 2:])
    im = Image.fromarray(np.clip((rgb - 128) * 1.12 + 128, 0, 255).astype(np.uint8)[on & ~rim][None])
    q = im.quantize(14, Image.Quantize.MAXCOVERAGE, kmeans=4, dither=Image.Dither.NONE)
    out = np.zeros((size, size), np.uint8)
    out[on & ~rim], out[rim] = np.asarray(q)[0] + 2, 1
    pal = q.getpalette()[:42]
    pal += [0] * (42 - len(pal))
    return out, [(0, 0, 0), (49, 41, 57)] + [tuple(pal[i:i + 3]) for i in range(0, 42, 3)]


def render(g, season: str) -> np.ndarray:
    """Grid.render(4, "avg") in a season's colours."""
    if season == "summer":
        return g.render(4, "avg")
    t, keys = Tables(), g.pair_keys()
    general = [k[0].endswith("General") for k in keys]
    second = [k[1][9:] in SECOND for k in keys]
    pairs = [season_pair(p, key, season, t) for p, key in zip(g.pairs, keys)]

    # a colour per tree, in the ground's shares (GetTreePalette): 4, 3 and 3 of 10; 7 and 3 where there are only two
    pick = np.random.default_rng(27).integers(0, 10, (g.H + 2, g.W + 2))
    three = np.where(pick < 4, 0, np.where(pick < 7, 1, 2))
    two = np.where((pick >= 4) & (pick < 8) & ~(pick < 4), 1, 0)
    beh, no_ice = mv.behaviors(), np.zeros((g.H, g.W), bool)
    for m, v in g.w["maps"].items():
        if any(k in m for k in NO_ICE):
            no_ice[v["y"]:v["y"] + v["h"], v["x"]:v["x"] + v["w"]] = True

    img, memo = np.zeros((g.H * 4, g.W * 4, 3), np.uint8), {}
    for y in range(g.H):
        for x in range(g.W):
            i, m = int(g.pair[y, x]), int(g.mid[y, x])
            colour = ice = 0
            if general[i]:
                if m in TREES:                                  # a tree is 2x2: both halves ask for its top left
                    colour = int((three if second[i] else two)[y - (m >> 3 & 1), x - (m & 1)])
                if season == "winter" and not no_ice[y, x]:
                    a = g.pairs[i].lay.metatile(m)[1] & 0xFF
                    ice = a < len(beh) and beh[a] in ("MB_POND_WATER", "MB_PUDDLE")
            k = (i, m, colour, ice)
            if k not in memo:
                a = t.tree(g.pairs[i].metatile(m), season, colour) if colour else pairs[i].metatile(m)
                if ice:
                    a = a.copy()
                    a[(a[..., 2].astype(int) > a[..., 0].astype(int) + 20) & (a[..., 2] >= a[..., 1])] = ICE
                memo[k] = sm.shrink(a, 4, "avg")
            img[y * 4:y * 4 + 4, x * 4:x * 4 + 4] = memo[k]
    if g.design:
        import soar_kit
        tiles, stacks = soar_kit.saved(g)
        first = soar_kit.tiles_and_index(g)[1]["big"]["forest"]
        own = tiles.copy()
        own[..., :3] = t.ground(tiles[..., :3], season, True)
        if season == "winter":                                  # its ponds freeze like the maps' own, or a pond on the border is half ice
            pond = np.unique(sm.Pair(mv.Layout("MAP_ROUTE119")).metatile(0xA1)[..., :3].reshape(-1, 3), axis=0)
            own[..., :3][(tiles[..., None, :3] == pond).all(-1).any(-1)] = ICE
        big = tiles[first:first + 4]
        own = np.concatenate([own, t.tree(big, season, 1), t.tree(big, season, 2)])

        def put(k, x, y):
            j = k - first
            if not 0 <= j < 4:
                return k
            c = int(three[y - (j >> 1), x - (j & 1)])
            return k if c == 0 else len(tiles) + (c - 1) * 4 + j
        stacks = [tuple(put(k, n % g.W, n // g.W) for k in s) for n, s in enumerate(stacks)]
        soar_kit.draw(own, stacks, g.W, g.H, 4, img)
    return img

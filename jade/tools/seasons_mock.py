"""Mock-ups for goal 27 (seasons): real map tiles, redrawn per season. Nothing here is used by the game.

A = palette swaps only. B = palette swaps plus new tiles (mixed trees, snow on roofs, ice, leaves and petals) and particles.
Writes out/seasons_mock/<scene>_<A|B>_<season>.png (240x160, one GBA screen each).
"""
import random
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).parent))
import mapview as v  # noqa: E402

OUT = Path(__file__).resolve().parents[2] / "out" / "seasons_mock"
SCENES = {"town": ("MAP_PETALBURG_CITY", 60, 0), "route": ("MAP_ROUTE102", 548, 72)}
SEASONS = ["spring", "summer", "autumn", "winter"]
H = lambda s: tuple(int(s[i:i + 2], 16) for i in (0, 2, 4))

# the outdoor greens: light leaf, leaf, dark leaf, outline; pale ground, ground, ground speck, shade
KEYS = ["b4ff83", "83c562", "398b31", "395200", "a4d5c5", "73c5a4", "41b483", "18a46a"]
PAL = {
    "spring": ["deff94", "9cd55a", "52a439", "396218", "d5eeac", "94d58b", "62bd6a", "41a45a"],
    "summer": KEYS,
    "autumn": ["ffde62", "f69c39", "c55229", "6a2918", "e6d58b", "c5bd73", "a49c4a", "8b7b39"],
    "winter": ["ffffff", "cddeee", "6a9ca4", "31526a", "ffffff", "dee6f6", "bdcde6", "9cb4d5"],
}
WATER = {"winter": {"73bdf6": "b4def6", "62acee": "a4d5ee", "4a73ac": "7ba4c5"}, "autumn": {"73bdf6": "6aacde"}}
FLOWER = {  # petal light, petal, petal dark
    "spring": ["ffd5e6", "f68bb4", "de528b"], "summer": ["ffc594", "de6a62", "cd4152"],
    "autumn": ["ffee9c", "eeb439", "c57b20"], "winter": ["ffffff", "cddeee", "9cb4d5"],
}
TREES = {  # B: the leaf colours a tree can have
    "spring": [PAL["spring"][:4], ["ffeef6", "ffb4cd", "de7b9c", "834a5a"], ["fff6fa", "ffcdde", "e694b4", "945a6a"]],
    "summer": [KEYS[:4]],
    "autumn": [["ffde62", "f69c39", "c55229", "6a2918"], ["ffee83", "e6c541", "ac8329", "624a18"], ["ff9c62", "de5231", "9c2929", "521820"]],
    "winter": [["ffffff", "dee6f6", "5a8b83", "294a52"], ["ffffff", "cddeee", "7b9cac", "394a62"]],
}


def scene(map_id):
    """Per pixel: RGB, palette, colour index, metatile."""
    L = v.Layout(map_id)
    h, w = L.height * 16, L.width * 16
    rgb, pal, idx, mid = np.zeros((h, w, 3), np.uint8), np.zeros((h, w), int), np.zeros((h, w), int), np.zeros((h, w), int)
    for b, block in enumerate(L.blocks):
        m = block & 0x3FF
        mt, _ = L.metatile(m)
        bx, by = b % L.width * 16, b // L.width * 16
        mid[by:by + 16, bx:bx + 16] = m
        for k, e in enumerate(mt or ()):
            t = np.array(L.tile(e & 0x3FF)).reshape(8, 8)
            t = t[:, ::-1] if e >> 10 & 1 else t
            t = t[::-1] if e >> 11 & 1 else t
            y, x = by + k // 2 % 2 * 8, bx + k % 2 * 8
            on = t > 0
            rgb[y:y + 8, x:x + 8][on] = np.array(L.palette(e >> 12), np.uint8)[t[on]]
            pal[y:y + 8, x:x + 8][on], idx[y:y + 8, x:x + 8][on] = e >> 12, t[on]
    return rgb, pal, idx, mid


def is_tree(m):
    return ((m >= 454) & (m <= 499)) | ((m >= 589) & (m <= 598))


def draw(name, season, tiles):
    map_id, X, Y = SCENES[name]
    rgb, pal, idx, mid = scene(map_id)
    out = rgb.copy()
    rnd = random.Random(7)
    swap = lambda a, b, where=True: out.__setitem__((rgb == H(a)).all(-1) & where, H(b))
    for a, b in zip(KEYS, PAL[season]):
        swap(a, b)
    for a, b in WATER.get(season, {}).items():
        swap(a, b)
    for i, c in zip((9, 10, 11), FLOWER[season]):
        out[(pal == 2) & (idx == i)] = H(c)
    if tiles:
        h, w = mid.shape
        # every tree gets its own colours: a crown (468/469 and their kin) and the tile below it
        crown = {}
        for ty in range(h // 16):
            for tx in range(0, w // 16):
                m = mid[ty * 16, tx * 16]
                if m in (468, 470):
                    crown[tx, ty] = rnd.choice(TREES[season])
        for (tx, ty), cols in crown.items():
            y0, x0 = ty * 16, tx * 16
            sl = np.s_[max(0, y0 - 6):y0 + 32, x0:x0 + 32]
            box = np.zeros((h, w), bool)
            box[sl] = True
            box[y0 + 28:y0 + 32, x0:x0 + 32] &= idx[y0 + 28:y0 + 32, x0:x0 + 32] > 2  # the next tree's tip
            box &= (pal == 2) & is_tree(mid)
            for i, c in enumerate(cols, 1):
                out[box & (idx == i)] = H(c)
        ground = (mid == 1)
        if season == "winter":
            for lo, hi, p, cols in ((8, 10, 1, "ffffff eef6ff dee6f6 cddeee"), (424, 453, 5, "ffffff f6faff eef6ff dee6f6")):
                on = (mid >= lo) & (mid <= hi) & (pal == p)
                for i, c in zip((11, 12, 13, 14), cols.split()):
                    out[on & (idx == i)] = H(c)
            # snow hangs unevenly over the second roof row
            for tx in range(w):
                for ty in range(h // 16):
                    if 16 <= mid[ty * 16, tx] <= 18:
                        n = 3 + int(2.5 * np.sin(tx / 3.1) + 1.5 * np.sin(tx / 1.3))
                        for y in range(max(n, 1)):
                            if pal[ty * 16 + y, tx] == 1 and idx[ty * 16 + y, tx] > 10:
                                out[ty * 16 + y, tx] = H("ffffff") if y < n - 1 else H("bdcde6")
            # ice: long pale glints and a crack or two
            ice = (rgb == H("73bdf6")).all(-1)
            yy, xx = np.indices((h, w))
            out[ice & ((xx + yy) % 46 < 5)] = H("e6f6ff")
            out[ice & ((xx + yy) % 46 == 8)] = H("e6f6ff")
            for _ in range(60):
                x, y = rnd.randrange(w), rnd.randrange(h)
                for _ in range(9):
                    if 0 <= x < w and 0 <= y < h and ice[y, x]:
                        out[y, x] = H("7bb4d5")
                    x, y = x + 1, y + rnd.choice((-1, 0, 1))
        else:
            litter = {"spring": ["ffb4cd", "ffdee6"], "autumn": ["de5231", "f69c39", "ac5229"], "summer": []}[season]
            for (tx, ty) in crown:  # fallen leaves and petals lie near the trees
                for _ in range(16 if litter else 0):
                    x, y = tx * 16 + 16 + int(rnd.gauss(0, 26)), ty * 16 + 26 + int(rnd.gauss(0, 20))
                    if 1 <= x < w - 2 and 1 <= y < h - 2 and ground[y, x]:
                        c = H(rnd.choice(litter))
                        out[y, x] = out[y, x + 1] = c
                        out[y + rnd.choice((-1, 1)), x + rnd.choice((0, 1))] = c
        out = out[Y:Y + 160, X:X + 240].copy()
        n, cols = {"spring": (16, ["ffffff", "ffb4cd"]), "summer": (0, []), "autumn": (12, ["f69c39", "de5231"]), "winter": (46, ["ffffff"])}[season]
        for i in range(n):  # in the air
            x, y, c = rnd.randrange(2, 236), rnd.randrange(2, 156), H(rnd.choice(cols))
            if season == "winter":
                s = 1 + i % 3 // 1 % 2
                out[y + s, x:x + s] = H("9cb4d5")
                out[y:y + s, x:x + s] = c
            else:
                out[y, x:x + 3] = c
                out[y + 1, x + 1:x + 4] = c
                out[y + 2, x + 2:x + 4] = H("7b4a4a")
    else:
        out = out[Y:Y + 160, X:X + 240]
    return Image.fromarray(out)


if __name__ == "__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    for name in SCENES:
        for s in SEASONS:
            for k in "AB":
                draw(name, s, k == "B").save(OUT / f"{name}_{k}_{s}.png")

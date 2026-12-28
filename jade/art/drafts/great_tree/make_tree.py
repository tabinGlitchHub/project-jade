"""Project Jade (G19-b): the Thousand-Year Tree on Route 120, drawn from the General tileset's own tree (palette 2).

Builds an 80x80 picture for metatiles (6-10, 72-76) of Route 120: a crown of the forest's leaf crowns heaped into a dome,
a trunk in the tree palette's browns, and a secret-power bush at the foot of the trunk. Writes preview.png (the tree in
place, 4x) and tree.png (80x80, palette 2 indices) for the tile export.
"""
import sys, random
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "jade" / "tools"))
import mapview  # noqa: E402

L = mapview.Layout("MAP_ROUTE120")
PAL = L.palette(2)  # 0 transparent, 1-4 greens light->dark, 5 tan, 6 grey-brown, 7 brown, 8 near-black, 12-15 ground


def metatile(mid, layers=(0, 1), keep0=False):
    """A metatile as 16x16 palette-2 indices (None = transparent); assumes palette 2 tiles."""
    m, _ = L.metatile(mid)
    out = [[None] * 16 for _ in range(16)]
    for layer in layers:
        for k in range(4):
            e = m[layer * 4 + k]
            t, hf, vf, p = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1, e >> 12
            px = L.tile(t)
            for y in range(8):
                for x in range(8):
                    c = px[y * 8 + x]
                    if c == 0 and not (keep0 and layer == 0):
                        continue
                    X, Y = (k % 2) * 8 + (7 - x if hf else x), (k // 2) * 8 + (7 - y if vf else y)
                    out[Y][X] = (p, c)
    return out


def lone_crown():
    """The lone tree's crown, 16 wide, without its trunk and shadow: rows of palette-2 indices or None."""
    top, bottom = metatile(0x0F, (1,)), metatile(0x17, (0,))
    rows = top + bottom
    crown = []
    for r in rows[:26]:
        crown.append([c[1] if c and c[0] == 2 and 1 <= c[1] <= 4 else None for c in r])
    return crown


CROWN = lone_crown()
SHADE = {1: 2, 2: 3, 3: 4, 4: 4}


def stamp(canvas, x0, y0, shade=0):
    for y, row in enumerate(CROWN):
        for x, c in enumerate(row):
            if c is None:
                continue
            for _ in range(shade):
                c = SHADE[c]
            X, Y = x0 + x, y0 + y
            if 0 <= X < len(canvas[0]) and 0 <= Y < len(canvas):
                canvas[Y][X] = c


def leaf_texture(W, H):
    """The forest's canopy: lone crowns stamped in a staggered grid, as in the forest metatiles."""
    tex = [[None] * W for _ in range(H)]
    for row, y in enumerate(range(-20, H, 9)):
        for x in range(-16 + (row % 2) * 8, W, 16):
            stamp(tex, x, y)
    return tex


# Leaf masses (centre x, centre y, radius x, radius y), drawn back to front: each is lit on top, in shade below, with a
# dark rim underneath, so the crown reads as a few big masses of one tree instead of many small trees.
MASSES = [
    (40, 10, 22, 14),
    (20, 20, 20, 13), (60, 20, 20, 13),
    (40, 26, 22, 14),
    (12, 34, 14, 10), (68, 34, 13, 10),
    (30, 36, 17, 10), (52, 36, 17, 10),
]


def build():
    W, H = 80, 80
    cv = [[None] * W for _ in range(H)]
    tex = leaf_texture(W, H)
    for mx, my, rx, ry in MASSES:
        for y in range(max(0, my - ry), min(H, my + ry + 1)):
            for x in range(max(0, mx - rx), min(W, mx + rx + 1)):
                d = ((x - mx) / rx) ** 2 + ((y - my) / ry) ** 2
                if d > 1:
                    continue
                c = tex[y][x] or 2
                v = (y - my) / ry  # -1 top .. 1 bottom
                shade = 0 if v < -0.35 else (1 if v < 0.35 else 2)
                if d > 0.72 and v > 0.05:
                    c, shade = 4, 0  # the rim under the mass
                elif d > 0.8 and v < -0.3 and c in (2, 3):
                    c, shade = c - 1, 0  # light catching the top edge
                for _ in range(shade):
                    c = SHADE[c]
                cv[y][x] = c
    # Cut the crown to the tree's own cells: cols 6 and 10 (x < 16, x >= 64) only down to row 74 (y < 48).
    for y in range(48, 80):
        for x in list(range(0, 16)) + list(range(64, 80)):
            cv[y][x] = None
    return cv


def trunk(cv):
    """A thick trunk lit from the left (5 tan, 7 brown, 6 grey-brown, 8 dark): wavy bark ridges, a base that flares into
    roots, the roots split by dark seams that run out onto the ground."""
    import math
    cx = 40
    DARKER = {5: 7, 7: 6, 6: 8, 8: 8}
    for y in range(40, 80):
        t = max(0.0, (y - 60) / 19)
        half = 12 + 12 * t ** 2.4  # 24 wide under the crown, 48 at the ground
        for x in range(16, 64):
            rel = x - cx + 0.5
            if abs(rel) >= half:
                continue
            if cv[y][x] in (1, 2, 3, 4) and y < 50:
                continue  # the crown hangs over the top of the trunk
            u = (rel + half) / (2 * half)
            if u < 0.06 or u > 0.95:
                c = 8
            elif u < 0.3:
                c = 5
            elif u < 0.6:
                c = 7
            else:
                c = 6
            # wavy bark ridges about every 5 pixels, spreading out with the flare
            along = rel / half * 12
            wave = math.sin(y / 3.5 + along) * 0.7
            if abs(((along + wave) % 5) - 2.5) > 2.0:
                c = DARKER[c]
            # root seams near the ground: dark lines running out from the trunk
            if t > 0.45 and abs(rel) > 10:
                for seam in (-17, -9, 9, 17):
                    if abs(rel - seam * (0.6 + 0.4 * t)) < 0.8:
                        c = 8
            cv[y][x] = c
    # Shade under the crown on the trunk's top.
    for x in range(80):
        for y in range(40, 80):
            if cv[y][x] in (5, 6, 7, 8):
                for k in range(3):
                    if y + k < 80 and cv[y + k][x] in (5, 7):
                        cv[y + k][x] = 6 if k < 2 else cv[y + k][x]
                break
    # The hollow above the bush: a dark arch that the bush (at the cell's bottom) half hides.
    for y in range(60, 80):
        for x in range(cx - 7, cx + 7):
            dd = (x - cx + 0.5) ** 2 / 42 + (y - 80) ** 2 / 300
            if dd < 1:
                cv[y][x] = 8 if dd < 0.8 else 6
    return cv


def bush():
    """The secret-power bush (Fortree's shrub, metatile 0x271's top layer): 16x16 palette-2 indices or None."""
    left, right = metatile(0x270, (1,)), metatile(0x272, (1,))
    rows = [left[y][:8] + right[y][8:] for y in range(16)]
    # Only the leaves: its ground pixels (palette 2's ground greens 12-15) are dropped so the trunk's hollow shows
    # behind the bush instead of a square of grass.
    return [[c[1] if c and c[1] not in (0, 12, 13, 14, 15) else None for c in row] for row in rows]


CELLS = [(x, y) for y in range(72, 75) for x in range(6, 11)] + [(x, y) for y in range(75, 77) for x in range(7, 10)]
BUSH_CELL = (8, 76)


def compose():
    """The tree over the original map (scratchpad copy of Route 120 before G19-b): an RGBA 80x80 and the index grid."""
    cv = trunk(build())
    b = bush()
    return cv, b


if __name__ == "__main__":
    from io import BytesIO
    here = Path(__file__).parent
    cv, b = compose()
    full = Image.open(BytesIO(mapview.render_map("MAP_ROUTE120"))).convert("RGBA")
    orig = Image.open(here / "route120_orig_area.png").convert("RGBA")  # cols 2-14, rows 68-80 before the tree
    area = orig.copy()
    ox, oy = (6 - 2) * 16, (72 - 68) * 16
    for (cx, cy) in CELLS:
        for y in range(16):
            for x in range(16):
                X, Y = (cx - 6) * 16 + x, (cy - 72) * 16 + y
                c = cv[Y][X]
                if (cx, cy) == BUSH_CELL and b[y][x] is not None:
                    c = b[y][x]
                if c is not None:
                    area.putpixel((ox + X, oy + Y), PAL[c] + (255,))
    area.resize((area.width * 4, area.height * 4), Image.NEAREST).save(here / "preview.png")

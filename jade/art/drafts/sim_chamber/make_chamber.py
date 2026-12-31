"""The Space Center's simulation chamber (user, 2026-12-31): "a white room with space colour paint on it (matching the
space battle background)". Claude's draft, for the user's approval.

A 10x9 room (the Battle Tower battle room's shape), top-down like every room in the game. User, 2026-12-31, on the first
draft ("it looks like the front view of a space craft"): floor tiles, and a wall that shows space as seen from a steep
angle, purple for now. So: the Space Center's own floor (its 1F's tiles, the shaded row under the wall, the side edges,
the doormat), and a two-row wall with a trim, a band of space squashed into horizontal streaks (purple, a few stars,
brighter toward the floor) and a skirting board.

usage: python make_chamber.py preview OUT.png | export
export writes data/tilesets/secondary/sim_chamber/ and data/layouts/MossdeepCity_SpaceCenter_SimChamber/map.bin.
"""
import math
import random
import struct
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[4]
W, H = 10, 9                       # metatiles
NAME = "MossdeepCity_SpaceCenter_SimChamber"

# The Space Center's own floor (its 1F: floor, the shaded row under the wall, the side edge, the doormat)
F0, F1, F2, F3, F4, F5 = (98, 98, 123), (139, 148, 164), (172, 180, 189), (222, 222, 222), (65, 74, 106), (106, 123, 123)
MAT_BLUE, MAT_RED = (164, 172, 222), (222, 74, 0)
K = (40, 44, 64)
# the wall: space seen from a steep angle, in purple for now (user, 2026-12-31: "just colour it purple at this point")
P0, P1, P2, P3, P4 = (24, 16, 48), (40, 24, 72), (56, 32, 96), (80, 48, 128), (104, 72, 160)
ST, ST2 = (240, 240, 255), (168, 152, 224)

PAL_WALL = [(0, 0, 0), K, F3, F2, F1, F0, F4, P0, P1, P2, P3, P4, ST, ST2]             # slot 6
BLACK = (0, 0, 0)
PAL_FLOOR = [(0, 0, 0), F0, F1, F2, F3, F4, F5, MAT_BLUE, MAT_RED, BLACK]             # slot 7 (black: the border)
PALS = [PAL_WALL, PAL_FLOOR]


def noise(rnd, w, h, sx, sy):
    """Smooth value noise in 0..1, stretched (sx wide, sy tall cells)."""
    gw, gh = w // sx + 2, h // sy + 2
    g = [[rnd.random() for _ in range(gw)] for _ in range(gh)]
    out = [[0.0] * w for _ in range(h)]
    for y in range(h):
        for x in range(w):
            fx, fy = x / sx, y / sy
            x0, y0 = int(fx), int(fy)
            tx, ty = fx - x0, fy - y0
            tx, ty = tx * tx * (3 - 2 * tx), ty * ty * (3 - 2 * ty)
            a = g[y0][x0] * (1 - tx) + g[y0][x0 + 1] * tx
            b = g[y0 + 1][x0] * (1 - tx) + g[y0 + 1][x0 + 1] * tx
            out[y][x] = a * (1 - ty) + b * ty
    return out


def space_center_cells():
    sys.path.insert(0, str(ROOT / "jade" / "tools"))
    import io
    import mapview as M
    im = Image.open(io.BytesIO(M.render_map("MAP_MOSSDEEP_CITY_SPACE_CENTER_1F"))).convert("RGB")
    cell = lambda x, y: im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
    return {"floor": cell(7, 4), "under_wall": cell(7, 2), "edge": cell(0, 4),
            "mat_l": cell(7, 9), "mat_r": cell(8, 9)}


def room():
    rnd = random.Random(31)
    c = space_center_cells()
    im = Image.new("RGB", (W * 16, H * 16), F3)
    px = im.load()
    # floor: the Space Center's tiles; the shaded row under the wall; its side edges, mirrored on the right
    for cy in range(2, H):
        for cx in range(W):
            t = c["under_wall"] if cy == 2 else c["floor"]
            if cx == 0:
                t = c["edge"]                # (the 1F's own corner cell holds a machine)
            elif cx == W - 1:
                t = c["edge"].transpose(Image.FLIP_LEFT_RIGHT)
            im.paste(t, (cx * 16, cy * 16))
    im.paste(c["mat_l"], (4 * 16, 8 * 16))
    im.paste(c["mat_r"], (5 * 16, 8 * 16))
    # the wall, rows 0-1: a trim on top, then space seen from above at a steep angle (the sky squashed into
    # horizontal streaks, a little brighter toward the floor), then a skirting board
    nz = noise(rnd, W * 16, 32, 22, 3)
    for y in range(32):
        for x in range(W * 16):
            if y == 0:
                col = K
            elif y < 3:
                col = F3 if y == 1 else F2
            elif y == 3:
                col = K
            elif y >= 29:
                col = (F1, F0, F4)[y - 29]
            elif y == 28:
                col = K
            else:
                v = nz[y][x] * 0.75 + (y - 4) / 24 * 0.35
                col = (P0, P1, P1, P2, P2, P3, P4)[min(6, int(v * 7))]
            px[x, y] = col
    for _ in range(18):
        x, y = rnd.randrange(W * 16), rnd.randrange(5, 27)
        px[x, y] = ST if rnd.random() < 0.5 else ST2
    return im


def blocks_attr(cx, cy):
    """(collision/elevation bits in the map, metatile behaviour)."""
    if cy < 2:
        return 0x0400, 0x00           # walls: impassable
    return 0x3000, 0x00               # floor: elevation 3, walkable


def export():
    out = ROOT / "data/tilesets/secondary/sim_chamber"
    (out / "palettes").mkdir(parents=True, exist_ok=True)
    im = room()
    px = im.load()
    tiles = {bytes(64): 0}
    order = [bytes(64)]
    mets, key, blocks = [], {}, []
    for cy in range(H):
        for cx in range(W):
            ent = []
            for k in range(4):
                ox, oy = cx * 16 + k % 2 * 8, cy * 16 + k // 2 * 8
                cols = [px[ox + x, oy + y] for y in range(8) for x in range(8)]
                p = next((i for i, pal in enumerate(PALS) if set(cols) <= set(pal[1:])), None)
                assert p is not None, (cx, cy, k, set(cols) - set(PAL_FLOOR) - set(PAL_WALL))
                idx = bytes(PALS[p].index(c, 1) for c in cols)
                for f in range(4):
                    t = bytes(idx[(7 - y if f & 2 else y) * 8 + (7 - x if f & 1 else x)] for y in range(8) for x in range(8))
                    if t in tiles:
                        break
                else:
                    f, t = 0, idx
                    tiles[t] = len(order)
                    order.append(t)
                ent.append(512 + tiles[t] | f << 10 | (6 + p) << 12)
            bits, behaviour = blocks_attr(cx, cy)
            kk = (tuple(ent), behaviour | 0x1000)
            if kk not in key:
                key[kk] = len(mets)
                mets.append(kk)
            blocks.append(512 + key[kk] | bits)
    # the border outside the room: a black block, as every room has
    black = bytes([PAL_FLOOR.index(BLACK, 1)]) * 64
    tiles[black] = len(order)
    order.append(black)
    border_mt = len(mets)
    mets.append(((512 + tiles[black] | 7 << 12,) * 4, 0x1000))
    assert len(order) <= 512 and len(mets) <= 512, (len(order), len(mets))
    rows = -(-len(order) // 16)
    sheet = Image.new("P", (128, rows * 8))
    sheet.putpalette([v for c in (PAL_WALL + [(0, 0, 0)] * 16)[:16] for v in c])
    for n, t in enumerate(order):
        for i, v in enumerate(t):
            sheet.putpixel((n % 16 * 8 + i % 8, n // 16 * 8 + i // 8), v)
    sheet.save(out / "tiles.png", bits=4)
    for n in range(16):
        p = PALS[n - 6] if 6 <= n < 6 + len(PALS) else []
        p = (p + [(0, 0, 0)] * 16)[:16]
        (out / f"palettes/{n:02}.pal").write_text("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in p), newline="\n")
    (out / "metatiles.bin").write_bytes(b"".join(struct.pack("<8H", *e, 0, 0, 0, 0) for e, a in mets))
    (out / "metatile_attributes.bin").write_bytes(b"".join(struct.pack("<H", a) for e, a in mets))
    d = ROOT / "data/layouts" / NAME
    d.mkdir(parents=True, exist_ok=True)
    (d / "map.bin").write_bytes(struct.pack(f"<{W * H}H", *blocks))
    (d / "border.bin").write_bytes(struct.pack("<4H", *([512 + border_mt | 0x0400] * 4)))
    print(len(order), "tiles", len(mets), "metatiles")


if __name__ == "__main__":
    if sys.argv[1] == "preview":
        room().resize((W * 16 * 4, H * 16 * 4), Image.NEAREST).save(sys.argv[2])
    else:
        export()

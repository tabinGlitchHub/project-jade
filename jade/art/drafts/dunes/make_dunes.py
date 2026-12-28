"""The sand dunes and tinted rocks of area F (G25-l): makes data/tilesets/secondary/dunes/ and the blocks of its three maps.

plan.json holds each map as drawn with the General and Mossdeep tiles, and where its dunes lie (dune: 1 = low, 2 = a second one on top).
Everything but the dunes keeps the game's own tiles, so it follows the seasons and moves by itself. A dune's back (north) is open, its
sides are closed and its front is a ledge to jump down, wherever there is room to land.

tint: [x, y, w, h, name]: a rock made of the General tileset's own tiles for rocks on sand, in a palette of TINTS instead of 3, standing on rock ground.

    python jade/art/drafts/dunes/make_dunes.py OUT_DIR      # from the repo root; writes OUT_DIR/<map>.json with w, h and blocks
"""
import json
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[4]
sys.path[:0] = [str(ROOT / "jade/tools"), str(Path(__file__).parent)]
import dune
import mapview as mv

beh = {n: i for i, n in enumerate(mv.behaviors())}
SAND, DEEP_SAND, JUMP_SOUTH = beh["MB_SAND"], beh["MB_DEEP_SAND"], beh["MB_JUMP_SOUTH"]
GEN = mv.Layout("MAP_MOSSDEEP_CITY")
order, index, mets, key = [bytes(64)], {bytes(64): 0}, [], {}


def tile(px):
    """number and flips of an 8x8 picture of palette numbers"""
    px = np.asarray(px, np.uint8)
    for f in range(4):
        q = px[::-1] if f & 2 else px
        q = q[:, ::-1] if f & 1 else q
        if q.tobytes() in index:
            return 512 + index[q.tobytes()] | f << 10 if q.any() else 0
    index[px.tobytes()] = len(order)
    order.append(px.tobytes())
    return 512 + len(order) - 1


def own(e):
    """one of Mossdeep's tiles (the round trees) in this tileset"""
    if e & 1023 < 512:
        return e
    f = tile(np.array(GEN.tile(e & 1023), np.uint8).reshape(8, 8))
    return (f ^ (e & 0xC00)) | e & 0xF000 if f else 0


def met(entries, attr):
    k = tuple(int(e) for e in entries), attr
    if k not in key:
        key[k] = len(mets)
        mets.append(k)
    return 512 + key[k]


def flat(i):
    out = np.zeros((16, 16), int)
    for j, e in enumerate(GEN.metatile(i)[0][:8]):
        q = np.array(GEN.tile(e & 1023)).reshape(8, 8)
        q = q[:, ::-1] if e >> 10 & 1 else q
        q = q[::-1] if e >> 11 & 1 else q
        s = out[(j % 4) // 2 * 8:(j % 4) // 2 * 8 + 8, j % 2 * 8:j % 2 * 8 + 8]
        s[q > 0] = q[q > 0]
    return out


# The rocks of the three Regis: palette number and the rock's seven colours, darkest first. Palettes 10 (trees) and 12 (the seasons' trees) are taken.
TINTS = {
    "red": (7, [(66, 24, 33), (115, 33, 41), (156, 49, 49), (189, 74, 66), (214, 107, 90), (238, 148, 123), (255, 206, 189)]),
    "ice": (8, [(41, 57, 99), (57, 98, 148), (82, 139, 189), (115, 172, 214), (148, 205, 238), (189, 230, 247), (230, 247, 255)]),
    "steel": (9, [(41, 41, 41), (74, 74, 74), (106, 106, 106), (139, 139, 139), (172, 172, 172), (205, 205, 205), (246, 246, 246)]),
}
ROCK_COLORS = (8, 14, 13, 12, 11, 10, 9)  # the same seven in palette 3
ground = flat(292)
plan = json.loads((Path(__file__).parent / "plan.json").read_text(encoding="utf-8"))
around = lambda a, y, x: tuple(int(v) for v in np.pad(a, 1)[y:y + 3, x:x + 3].reshape(-1))
result = {}
for name, p in plan.items():
    M, bits, D = (np.array([[int(v) for v in r.split()] for r in p[k]]) for k in ("metatile", "bits", "dune"))
    H, W = M.shape
    out = np.zeros((H, W), int)
    n = [[(around(D >= 1, y, x), around(D >= 2, y, x)) for x in range(W)] for y in range(H)]
    front = np.array([[any(k[4] and not k[7] for k in n[y][x]) for x in range(W)] for y in range(H)])
    side = np.array([[any(k[4] and k[7] and not (k[3] and k[5]) for k in n[y][x]) for x in range(W)] for y in range(H)])
    closed = (bits & 3 > 0) | front | side
    for y in range(H):
        for x in range(W):
            i, b = int(M[y, x]), int(bits[y, x])
            if any(n[y][x][0]):
                assert i == 292 and b == 12, (name, x, y, i, b)
                a = JUMP_SOUTH if front[y, x] and not closed[y + 1, x] and not closed[y - 1, x] else DEEP_SAND if D[y, x] and not closed[y, x] else SAND
                pic = dune.tile(ground, *n[y][x])
                i = met([tile(pic[j // 2 * 8:j // 2 * 8 + 8, j % 2 * 8:j % 2 * 8 + 8]) | 5 << 12 for j in range(4)] + [0] * 4, 0x1000 | a)
                b |= bool(closed[y, x])
            elif i >= 512:
                e, a = GEN.metatile(i)
                i = met([own(int(v)) for v in e[:8]], a)
            for tx, ty, tw, th, tint in p.get("tint", []):
                if tx <= x < tx + tw and ty <= y < ty + th:
                    e, a = GEN.metatile(i)
                    assert i in (128, 129, 130, 136, 138, 144, 146), (name, x, y, i)  # the sand is their lower layer
                    i = met([int(v) for v in GEN.metatile(113)[0][:4]] + [int(v) & 0xFFF | TINTS[tint][0] << 12 for v in e[4:8]], a)
            out[y, x] = i | b << 10
    result[name] = dict(w=W, h=H, blocks=[int(v) for v in out.reshape(-1)])
assert len(order) <= 512 and len(mets) <= 512, (len(order), len(mets))
print("tiles", len(order), "metatiles", len(mets))

o = ROOT / "data/tilesets/secondary/dunes"
(o / "palettes").mkdir(parents=True, exist_ok=True)
rows = -(-len(order) // 16)
a = np.zeros((rows * 8, 128), np.uint8)
for k, t in enumerate(order):
    a[k // 16 * 8:k // 16 * 8 + 8, k % 16 * 8:k % 16 * 8 + 8] = np.frombuffer(t, np.uint8).reshape(8, 8)
im = Image.fromarray(a, "P")
im.putpalette([int(v) for c in GEN.palette(5) for v in c])
im.save(o / "tiles.png", bits=4)
src = ROOT / "data/tilesets/secondary/mossdeep/palettes"
for k in range(16):
    (o / f"palettes/{k:02}.pal").write_bytes((src / f"{k:02}.pal").read_bytes().replace(b"\r\n", b"\n"))
for number, colors in TINTS.values():
    pal = [tuple(int(v) for v in c) for c in GEN.palette(3)]
    for k, c in zip(ROCK_COLORS, colors):
        pal[k] = c
    pal[5] = tuple(int(v) for v in GEN.palette(3)[12])  # the shadow round the foot, on rock instead of sand
    (o / f"palettes/{number:02}.pal").write_text("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in pal), newline="\n")
(o / "metatiles.bin").write_bytes(b"".join(struct.pack("<8H", *e) for e, _ in mets))
(o / "metatile_attributes.bin").write_bytes(b"".join(struct.pack("<H", v) for _, v in mets))
for name, r in result.items():
    (Path(sys.argv[1]) / f"{name}.json").write_text(json.dumps(r), newline="\n")

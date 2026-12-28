"""Treecko Village's rooms (G25-j): Fortree's treehouse room, emptied, its wood weathered, with the Treecko's own leaf nests.

usage: python make_hut.py preview OUT.png | export
export writes data/tilesets/secondary/treecko_hut/ and the two layouts' map.bin (TreeckoVillage_EldersHouse, _House1).
"""
import io, math, random, struct, sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT / "jade" / "tools"))
import mapview as M

H = lambda s: tuple(int(s[i:i + 2], 16) // 8 * 8 for i in (0, 2, 4))
# Fortree's colour -> weathered
WOOD = {k: H(v) for k, v in {
    "FFCD8B": "D0B080", "F68B62": "A88058", "CD6239": "886040", "AC5A31": "704C30",   # walls
    "DEAC52": "D0A458", "BD8B31": "B08438", "9C6A10": "8C6420", "414A6A": "403840",   # floor, trunk, outlines
    "8B8B94": "706860", "000000": "000000"}.items()}
LEAF = {k: H(v) for k, v in {"d": "28502C", "m": "48803C", "l": "78AC4C", "h": "A8D068",  # leaves, dark to light
                             "t": "6C4C28", "s": "C8A850", "y": "E0CC78"}.items()}       # twigs, straw
SMALL = ["..dd..", ".dlhd.", "dmlld.", ".ddd.."], ["dd....", "dhld..", ".dlmd.", "..ddd."], [".dd.", "dhld", "dlmd", ".dd."]


def base():
    im = Image.open(io.BytesIO(M.render_map("MAP_FORTREE_CITY_HOUSE1"))).convert("RGB")
    cell = lambda x, y: im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
    im.paste(cell(5, 1), (16, 16))   # the drawers: wall
    im.paste(cell(6, 2), (16, 32))   # and floor
    im.paste(cell(2, 5), (48, 80))   # the doormat: floor
    im.paste(cell(2, 5), (64, 80))
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            px[x, y] = WOOD["%02X%02X%02X" % px[x, y]]
    return im


def stamp(px, art, x, y):
    for j, row in enumerate(art):
        for i, c in enumerate(row):
            if c != ".":
                px[x + i, y + j] = LEAF[c]


def nest(px, x0, y0, w, h, rnd):
    """A round nest: a rim of twigs and straw, leaves inside."""
    cx, cy, rx, ry = x0 + w / 2 - .5, y0 + h / 2 - .5, w / 2 - .5, h / 2 - .5
    inside = []
    for y in range(y0, y0 + h):
        for x in range(x0, x0 + w):
            dx, dy = (x - cx) / rx, (y - cy) / ry
            r = math.hypot(dx, dy)
            if r > 1.03:
                continue
            if r > .88:
                c = "t"
            elif r > .62:
                a = math.atan2(dy, dx) * (rx + ry) / 2
                c = "yst"[int(a + r * 9) % 3] if dy < .1 else "sst"[int(a - r * 9) % 3]
            else:
                c = "d" if dy < -.25 else "m"
                inside.append((x, y))
            px[x, y] = LEAF[c]
    spots = [(x, y) for x, y in inside if (x - x0) % 4 == 1 and (y - y0) % 3 == 1]
    rnd.shuffle(spots)
    for x, y in spots:
        art = rnd.choice((("hl.", ".lm"), (".lh", "ml."), ("lh.", "mlm")))
        for j, row in enumerate(art):
            for i, c in enumerate(row):
                if c != "." and (x + i, y + j) in inside:
                    px[x + i, y + j] = LEAF[c]


def vine(px, x, y, n, rnd):
    """A vine that has grown in under the roof and hangs down the wall."""
    for j in range(n):
        px[x, y + j] = LEAF["d"]
        if j % 3 == 1:
            s = 1 if (j // 3) % 2 else -1
            px[x + s, y + j] = LEAF["l"]; px[x + 2 * s, y + j] = LEAF["m"]; px[x + s, y + j + 1] = LEAF["m"]
    px[x, y + n] = LEAF["m"]


def mat(px):
    """Woven leaves where the way out is."""
    for y in range(83, 95):
        for x in range(50, 78):
            e = x in (50, 77) or y in (83, 94)
            c = "d" if e else "lmh"[0 if (x // 4 + y // 3) % 2 else 1]
            if not e and (x % 4 == 0 if (x // 4 + y // 3) % 2 else y % 3 == 0):
                c = "d" if c == "m" else "m"
            px[x, y] = LEAF[c]
    for x in range(51, 77, 5):
        px[x, 95] = LEAF["m"]


def room(which):
    rnd = random.Random(7)
    im = base(); px = im.load()
    vine(px, 38, 4, 10, rnd); vine(px, 92, 4, 14, rnd); vine(px, 99, 5, 7, rnd)
    if which == "elder":
        nest(px, 81, 48, 30, 16, rnd)          # the elder's and the grandchild's, tiles 5-6,3
        leaves = [(20, 40), (34, 62), (10, 66), (104, 70)]
    else:
        nest(px, 17, 32, 15, 15, rnd); nest(px, 97, 49, 15, 15, rnd); nest(px, 17, 65, 15, 14, rnd)
        leaves = [(38, 52), (86, 36), (100, 70), (36, 84)]
    for i, (x, y) in enumerate(leaves):
        stamp(px, SMALL[i % 3], x, y)
    mat(px)
    return im


# ------------------------------------------------------------------ export
NAMES = {"elder": "TreeckoVillage_EldersHouse", "house": "TreeckoVillage_House1"}


def export():
    out = ROOT / "data/tilesets/secondary/treecko_hut"; (out / "palettes").mkdir(parents=True, exist_ok=True)
    wood = [(0, 0, 0)] + list(dict.fromkeys(WOOD.values()))
    floor = [WOOD[k] for k in ("DEAC52", "BD8B31", "9C6A10", "414A6A")]
    leafy = [(0, 0, 0)] + floor + list(LEAF.values())
    wall = [(0, 0, 0)] + [WOOD[k] for k in ("FFCD8B", "F68B62", "CD6239", "AC5A31", "414A6A", "000000")] + [LEAF[k] for k in "dmlh"]
    pals = [wood, leafy, wall]      # slots 6, 7, 8
    assert all(len(p) <= 16 for p in pals), [len(p) for p in pals]
    src = M.Layout("MAP_FORTREE_CITY_HOUSE1")
    tiles = {bytes(64): (0, 0)}; order = [bytes(64)]; mets = []; key = {}; maps = {}
    black = bytes([wood.index((0, 0, 0), 1)]) * 64; tiles[black] = (1, 0); order.append(black)
    dark = ((512 + 1 | 6 << 12,) * 4, 0x1000); mets += [dark, dark]; key[dark] = 0   # the border is metatile 0x201
    for which in NAMES:
        im = room(which); px = im.load(); blocks = []
        for cy in range(6):
            for cx in range(8):
                ent = []
                for k in range(4):
                    ox, oy = cx * 16 + k % 2 * 8, cy * 16 + k // 2 * 8
                    cols = [px[ox + x, oy + y] for y in range(8) for x in range(8)]
                    p = next((i for i, pal in enumerate(pals) if set(cols) <= set(pal[1:])), None)
                    assert p is not None, (which, ox, oy, [c for c in set(cols)])
                    idx = bytes(pals[p].index(c, 1) for c in cols)
                    for f in range(4):
                        t = bytes(idx[(7 - y if f & 2 else y) * 8 + (7 - x if f & 1 else x)] for y in range(8) for x in range(8))
                        if t in tiles:
                            break
                    else:
                        f, t = 0, idx; tiles[t] = (len(order), 0); order.append(t)
                    ent.append(512 + tiles[t][0] | f << 10 | (6 + p) << 12)
                old = src.blocks[cy * 8 + cx]
                if (cx, cy) == (1, 2):
                    old = src.blocks[2 * 8 + 6]
                elif (cx, cy) == (1, 1):
                    old = src.blocks[8 + 5]
                attr = src.metatile(old & 0x3FF)[1] & 0xFF | 0x1000
                kk = (tuple(ent), attr)
                if kk not in key:
                    key[kk] = len(mets); mets.append(kk)
                blocks.append(512 + key[kk] | old & 0xFC00)
        maps[which] = blocks
    rows = -(-len(order) // 16)
    sheet = Image.new("P", (128, rows * 8)); sheet.putpalette([v for c in (wood + [(0, 0, 0)] * 16)[:16] for v in c])
    for n, t in enumerate(order):
        for i, v in enumerate(t):
            sheet.putpixel((n % 16 * 8 + i % 8, n // 16 * 8 + i // 8), v)
    sheet.save(out / "tiles.png", bits=4)
    for n in range(16):
        p = (pals[n - 6] if 6 <= n < 9 else []) ; p = (p + [(0, 0, 0)] * 16)[:16]
        (out / f"palettes/{n:02}.pal").write_text("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in p), newline="\n")
    (out / "metatiles.bin").write_bytes(b"".join(struct.pack("<8H", *e, 0, 0, 0, 0) for e, a in mets))
    (out / "metatile_attributes.bin").write_bytes(b"".join(struct.pack("<H", a) for e, a in mets))
    for which, name in NAMES.items():
        d = ROOT / "data/layouts" / name; d.mkdir(exist_ok=True)
        (d / "map.bin").write_bytes(struct.pack("<48H", *maps[which]))
        (d / "border.bin").write_bytes((ROOT / "data/layouts/FortreeCity_House1/border.bin").read_bytes())
    print(len(order), "tiles", len(mets), "metatiles")


if sys.argv[1] == "preview":
    ims = [room(w) for w in NAMES]; o = Image.new("RGB", (128 * 5 * 2 + 20, 96 * 5), (60, 60, 60))
    for i, im in enumerate(ims):
        o.paste(im.resize((640, 480), 0), (i * 660, 0))
    o.save(sys.argv[2])
else:
    export()

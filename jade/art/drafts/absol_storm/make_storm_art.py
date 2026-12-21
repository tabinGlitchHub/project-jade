"""Draft art for QUEST_ABSOL_OMEN: lightning bolt + impact (OBJ, battle Thunder palette) and a scorched-grass
metatile for Route 120 (BG palette 2 of the General tileset, the palette both grass metatiles use).
Usage: py make_storm_art.py <repo root> <out dir>"""
import sys, io
from pathlib import Path
from PIL import Image

ROOT = Path(sys.argv[1]); OUT = Path(sys.argv[2]); OUT.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(ROOT / "jade" / "tools"))
import os; os.chdir(ROOT)
import mapview

lay = mapview.Layout("MAP_ROUTE120")
PAL2 = lay.palette(2)

# ------------------------------------------------------------------ scorch metatile (indices into PAL2)
def metatile_indices(mid):
    """16x16 grid of (palette, colour index) for the bottom layer of metatile `mid`."""
    mt, _ = lay.metatile(mid)
    g = [[None] * 16 for _ in range(16)]
    for k, e in enumerate(mt[:4]):
        n, h, v, p = e & 0x3FF, e >> 10 & 1, e >> 11 & 1, e >> 12 & 15
        idx = lay.tile(n); ox, oy = (k % 2) * 8, (k // 2) * 8
        for y in range(8):
            for x in range(8):
                g[oy + y][ox + x] = (p, idx[(7 - y if v else y) * 8 + (7 - x if h else x)])
    return g

# a = darkest char (8), b = ash grey-brown (6), c = singed red-brown (7), d = dark olive (4, singed grass),
# e = hot ember (9), r = red ember (10), . = keep the grass
SCORCH = [
    "................",
    "......d.........",
    "...d...c...d....",
    ".....dcbc.c.....",
    "..d.cbbabbcd....",
    "...cbaaaaabc.d..",
    ".dcbaaeaaaabcd..",
    "..cbaaaaraaabc..",
    ".dcbaraaaaaeabcd",
    "..cbaaaaaaaabc..",
    "..dcbaaeaaabbcd.",
    "...dcbbaabbc.d..",
    ".....cdbbc......",
    "...d...c..d.....",
    ".......d........",
    "................",
]
CODE = {"a": 8, "b": 6, "c": 7, "d": 4, "e": 9, "r": 10}

def scorch_metatile(mid, cooled=False):
    g = metatile_indices(mid)
    out = [[g[y][x][1] for x in range(16)] for y in range(16)]
    for y, row in enumerate(SCORCH):
        for x, ch in enumerate(row):
            if ch in CODE:
                out[y][x] = CODE[ch]
                if cooled and ch in "er":
                    out[y][x] = 6 if ch == "e" else 8
    return out

def paint_bg(indices):
    im = Image.new("RGB", (16, 16)); px = im.load()
    for y in range(16):
        for x in range(16):
            px[x, y] = PAL2[indices[y][x]]
    return im

# ------------------------------------------------------------------ bolt + impact (OBJ palette = battle lightning)
bolt_src = Image.open(ROOT / "graphics/battle_anims/sprites/lightning.png")
BOLT_PAL = [tuple(bolt_src.getpalette()[i:i + 3]) for i in range(0, 48, 3)]
WHITE, LAV1, LAV2, LAV3, PUR, PUR2 = 1, 2, 3, 4, 5, 6
PALEY, YEL1, YEL2 = 8, 9, 10

def line(p, q):
    (x0, y0), (x1, y1) = p, q
    pts = []; dx, dy = abs(x1 - x0), -abs(y1 - y0); sx = 1 if x0 < x1 else -1; sy = 1 if y0 < y1 else -1; err = dx + dy
    while True:
        pts.append((x0, y0))
        if (x0, y0) == (x1, y1): break
        e2 = 2 * err
        if e2 >= dy: err += dy; x0 += sx
        if e2 <= dx: err += dx; y0 += sy
    return pts

TRUNK = [(17, 0), (13, 9), (19, 18), (12, 28), (18, 37), (13, 47), (20, 57), (14, 68), (19, 78), (15, 88), (16, 95)]
BRANCHES = [[(12, 28), (7, 36), (4, 43)], [(13, 47), (9, 53)], [(20, 57), (25, 63), (28, 71)], [(19, 18), (24, 24)]]

def poly(points):
    s = []
    for a, b in zip(points, points[1:]):
        s += line(a, b)
    return s

def bolt_frame(kind):
    W, H = 32, 96
    g = [[0] * W for _ in range(H)]
    def put(x, y, c, only_empty=False):
        if 0 <= x < W and 0 <= y < H and (not only_empty or g[y][x] == 0):
            g[y][x] = c
    trunk = poly(TRUNK); branches = [poly(b) for b in BRANCHES]
    if kind == "fade":
        for i, (x, y) in enumerate(trunk):
            if (y // 6) % 3 != 2:  # broken segments
                put(x, y, YEL2); put(x + 1, y, PUR, True)
        return g
    core = set(trunk) | {(x + 1, y) for x, y in trunk}
    thin = set(p for b in branches for p in b)
    glow = 2 if kind == "flash" else 1
    # outer glow rings, outermost first
    for r, col in ((glow + 1, LAV2), (glow, LAV1)):
        for (x, y) in core:
            for dx in range(-r, r + 1):
                if (x + dx + y) % 2 or r == glow:
                    put(x + dx, y, col, True)
    for (x, y) in thin:
        put(x - 1, y, LAV2, True); put(x + 1, y, LAV2, True)
    for (x, y) in core:
        put(x - 1, y, PALEY); put(x + 1, y, PALEY)
    for (x, y) in thin:
        put(x, y, YEL1)
    for (x, y) in core:
        put(x, y, WHITE)
    return g

def impact_frame(n):
    W, H = 32, 32; cx, cy = 16, 22
    g = [[0] * W for _ in range(H)]
    rx, ry = (6, 3) if n == 0 else (10, 5)
    for y in range(H):
        for x in range(W):
            d = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
            if n == 0:
                if d <= 0.45: g[y][x] = WHITE
                elif d <= 1.0: g[y][x] = PALEY
                elif d <= 1.6 and (x + y) % 2: g[y][x] = LAV1
            else:
                if 0.55 <= d <= 1.0: g[y][x] = LAV1 if (x + y) % 2 else LAV2
                elif d < 0.55 and (x * 3 + y) % 5 == 0: g[y][x] = YEL1
    rays = [(-1, 0), (1, 0), (-1, -1), (1, -1), (0, -1), (-1, 1), (1, 1)]
    for dx, dy in rays:
        r0, r1 = (rx + 1, rx + 5) if n == 0 else (rx + 2, rx + 9)
        for t in range(r0, r1):
            x, y = cx + dx * t, cy + int(dy * t * 0.5)
            if 0 <= x < W and 0 <= y < H:
                g[y][x] = YEL1 if n == 0 else (PUR if t % 2 else 0)
    return g

def paint_obj(g, pal):
    H, W = len(g), len(g[0])
    im = Image.new("RGBA", (W, H), (0, 0, 0, 0)); px = im.load()
    for y in range(H):
        for x in range(W):
            if g[y][x]:
                px[x, y] = pal[g[y][x]] + (255,)
    return im

def indexed(g, pal):
    """4bpp-ready indexed PNG (colour 0 transparent) like the repo's sprite sheets."""
    H, W = len(g), len(g[0])
    im = Image.new("P", (W, H)); im.putpalette([c for rgb in pal for c in rgb] + [0] * (768 - 48))
    im.putdata([v for row in g for v in row]); return im

# ------------------------------------------------------------------ write assets
bolts = [bolt_frame("strike"), bolt_frame("flash"), bolt_frame("fade")]
impacts = [impact_frame(0), impact_frame(1)]
sheet = Image.new("P", (32 * 3, 96)); sheet.putpalette(bolt_src.getpalette())
for i, g in enumerate(bolts):
    sheet.paste(indexed(g, BOLT_PAL), (32 * i, 0))
sheet.save(OUT / "lightning_bolt_32x96_3frames.png")
isheet = Image.new("P", (64, 32)); isheet.putpalette(bolt_src.getpalette())
for i, g in enumerate(impacts):
    isheet.paste(indexed(g, BOLT_PAL), (32 * i, 0))
isheet.save(OUT / "lightning_impact_32x32_2frames.png")

scorch = {}
cool = scorch_metatile(0x001, cooled=True)
im = Image.new("P", (16, 16)); im.putpalette([c for rgb in PAL2 for c in rgb] + [0] * (768 - 48))
im.putdata([v for row in cool for v in row]); im.save(OUT / "scorch_on_001_cooled_palette2.png")
for mid in (0x001, 0x291):
    s = scorch_metatile(mid); scorch[mid] = s
    im = Image.new("P", (16, 16)); im.putpalette([c for rgb in PAL2 for c in rgb] + [0] * (768 - 48))
    im.putdata([v for row in s for v in row]); im.save(OUT / f"scorch_on_{mid:03x}_palette2.png")

# ------------------------------------------------------------------ previews
def zoom(im, k): return im.resize((im.width * k, im.height * k), Image.NEAREST)
row = Image.new("RGB", (16 * 5 + 16, 16), (40, 40, 40))
row.paste(paint_bg(cool), (64 + 16, 0))
row.paste(paint_bg(metatile_indices(0x001) and [[c for _, c in r] for r in metatile_indices(0x001)]), (0, 0))
row.paste(paint_bg(scorch[0x001]), (16 + 4, 0))
row.paste(paint_bg([[c for _, c in r] for r in metatile_indices(0x291)]), (32 + 8, 0))
row.paste(paint_bg(scorch[0x291]), (48 + 12, 0))
zoom(row, 8).save(OUT / "preview_scorch_8x.png")

fx = Image.new("RGBA", (32 * 5 + 16, 96), (24, 41, 82, 255))
for i, g in enumerate(bolts):
    fx.alpha_composite(paint_obj(g, BOLT_PAL), (36 * i, 0))
for i, g in enumerate(impacts):
    fx.alpha_composite(paint_obj(g, BOLT_PAL), (36 * (3 + i), 64))
zoom(fx, 4).save(OUT / "preview_bolt_4x.png")

# ------------------------------------------------------------------ storyboard on the real map
full = Image.open(io.BytesIO(mapview.render_map("MAP_ROUTE120"))).convert("RGBA")
def sprite(path, frame, w=16, h=32, pal=None):
    im = Image.open(ROOT / path)
    if pal:
        lines = (ROOT / pal).read_text().split("\n")[3:19]
        cols = [tuple(int(v) for v in l.split()[:3]) for l in lines if l.strip()]
        im = im.copy(); im.putpalette([c for rgb in cols for c in rgb] + [0] * (768 - 48))
    fr = im.crop((frame * w, 0, frame * w + w, h)); data = list(fr.get_flattened_data())
    rgba = fr.convert("RGBA"); px = rgba.load()
    for i, v in enumerate(data):
        if v == 0: px[i % w, i // w] = (0, 0, 0, 0)
    return rgba
PLAYER = sprite("graphics/object_events/pics/people/brendan/walking.png", 0)
WOMAN = sprite("graphics/object_events/pics/people/pokefan_f.png", 0)
MAN = sprite("graphics/object_events/pics/people/man_1.png", 0)
ABSOL = sprite("graphics/pokemon/absol/overworld.png", 1, 32, 32, "graphics/pokemon/absol/overworld_normal.pal")

ROWY, XS, AX, AY = 36, (31, 32, 33), 32, 38   # couple at 31,32; player at 33; Absol 2 tiles south
def scene(stage):
    cam_x, cam_y = XS[2] - 7, ROWY - 5
    img = full.crop((cam_x * 16, cam_y * 16, cam_x * 16 + 240, cam_y * 16 + 160)).copy()
    def at(sp, tx, ty, dy=0):
        img.alpha_composite(sp, ((tx - cam_x) * 16 + (16 - sp.width) // 2, (ty - cam_y) * 16 + 16 - sp.height + dy))
    py = ROWY if stage == 0 else ROWY - 1
    if stage == 2:
        sc = paint_bg(scorch[0x001]).convert("RGBA")
        img.alpha_composite(sc, ((XS[2] - cam_x) * 16, (ROWY - cam_y) * 16))
    if stage == 1:
        b = paint_obj(bolts[1], BOLT_PAL); im_ = paint_obj(impacts[0], BOLT_PAL)
        bx = (XS[2] - cam_x) * 16 + 8 - 16; by = (ROWY - cam_y) * 16 + 10 - 96
        img.alpha_composite(b, (bx, by)); img.alpha_composite(im_, (bx, (ROWY - cam_y) * 16 + 10 - 22))
    for sp, x in ((WOMAN, XS[0]), (MAN, XS[1]), (PLAYER, XS[2])):
        at(sp, x, py, -4)
    if stage < 2:
        at(ABSOL, AX, AY, -2)
    # thunderstorm darkening; the strike frame is lit up instead
    dark = Image.new("RGBA", img.size, (20, 24, 60, 90 if stage != 1 else 0))
    img = Image.alpha_composite(img, dark)
    if stage == 1:
        img = Image.alpha_composite(img, Image.new("RGBA", img.size, (255, 255, 255, 60)))
    return img.convert("RGB")

panels = [scene(0), scene(1), scene(2)]
board = Image.new("RGB", (240 * 3 + 16, 160), (16, 16, 16))
for i, p in enumerate(panels):
    board.paste(p, (i * 248, 0))
zoom(board, 2).save(OUT / "storyboard_2x.png")
print("ok", OUT)

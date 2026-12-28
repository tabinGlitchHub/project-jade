# Project Jade (G19-a): the graphics of the PokéNav's QUESTS page, made from Match Call's (user, 2026-12-28: "B: jade
# panels", out/quests_pokenav/b_*.png from quests_pokenav_mock.py).
#   graphics/pokenav/left_headers/quests.png  the QUESTS header plate, its letters taken from the other headers
#   graphics/pokenav/quests/ui.pal            Match Call's frame and backdrop in jade, with the flag's colours
#   graphics/pokenav/quests/list.pal          Match Call's list in jade, with the flag's colours
#   graphics/pokenav/region_map/quest_flag.png the tracked quest's flag on the region maps (G19-p)
# usage: python quests_pokenav_gfx.py
import colorsys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
HEADERS = ROOT / "graphics" / "pokenav" / "left_headers"
MATCH_CALL = ROOT / "graphics" / "pokenav" / "match_call"
OUT = ROOT / "graphics" / "pokenav" / "quests"

HUE = 0.47  # the mock's jade
KEEP = {(255, 255, 255), (82, 82, 74), (106, 115, 123), (0, 0, 0)}  # ink, shadows and black stay
FLAG = (255, 98, 65)
POLE = (82, 82, 74)
# the header plate: the jade of QUESTS on the main menu
PLATE, PLATE_LIGHT, PLATE_DARK = (41, 189, 164), (123, 230, 205), (16, 115, 98)


def hue_shift(c):
    if c in KEEP:
        return c
    h, l, s = colorsys.rgb_to_hls(*(v / 255 for v in c))
    r, g, b = colorsys.hls_to_rgb(HUE, l, s)
    return (round(r * 255), round(g * 255), round(b * 255))


def read_pal(path):
    lines = path.read_text().split()
    n = int(lines[2])
    v = list(map(int, lines[3:3 + 3 * n]))
    return [tuple(v[i:i + 3]) for i in range(0, 3 * n, 3)]


def write_pal(path, colours):
    colours = (colours + [(0, 0, 0)] * 16)[:16]
    text = "JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in colours)
    path.write_text(text, newline="\n")


def png_pal(path):
    p = Image.open(path).getpalette()[:48]
    return [tuple(p[i:i + 3]) for i in range(0, 48, 3)]


# --- the header ---------------------------------------------------------------------------------------------

def cell(name, x, y):
    im = Image.open(HEADERS / f"{name}.png")
    return [[im.getpixel((x + i, y + j)) for i in range(6)] for j in range(10)]


def glyphs():
    g = {
        "U": [[1, 2, 8, 8, 1, 2]] * 8 + [[2, 1, 1, 1, 2, 2], [8, 2, 2, 2, 2, 8]],
        "E": cell("search", 19, 4),
        "S": cell("search", 13, 4),
        "T": cell("match_call", 27, 7),
    }
    # Q: the O of CONDITION with a tail
    q = [row[:] for row in cell("condition", 22, 7)]
    q[6] = [1, 2, 1, 8, 1, 2]
    q[7] = [1, 2, 2, 1, 1, 2]
    q[8] = [2, 1, 1, 1, 2, 1]
    q[9] = [8, 2, 2, 2, 2, 2]
    g["Q"] = q
    return g


def header():
    base = Image.open(HEADERS / "match_call.png")
    im = base.copy()
    w = im.size[0]
    # the two halves of the plate: the first 64 px are rows 0-31, the rest rows 32-63
    def put(x, y, v):
        if x < 64:
            im.putpixel((x, y), v)
        else:
            im.putpixel((x - 64, y + 32), v)

    def get(x, y):
        return base.getpixel((x, y)) if x < 64 else base.getpixel((x - 64, y + 32))

    for y in range(7, 17):  # clear MATCH CALL
        for x in range(0, 86):
            if get(x, y) in (1, 2):
                put(x, y, 8)
    g = glyphs()
    word = "QUESTS"
    right = 72  # where MATCH CALL's last letter ends
    x0 = right - 6 * len(word)
    for k, ch in enumerate(word):
        for j, row in enumerate(g[ch]):
            for i, v in enumerate(row):
                if v != 8:
                    put(x0 + 6 * k + i, 7 + j, v)
    pal = png_pal(HEADERS / "match_call.png")
    pal[8], pal[9], pal[10] = PLATE, PLATE_LIGHT, PLATE_DARK
    flat = [v for c in pal for v in c]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(HEADERS / "quests.png", transparency=0)
    return im


def quest_flag():
    """graphics/pokenav/region_map/quest_flag.png: the tracked quest's flag on the region maps (G19-p), 16x16, its
    pole's foot at (4, 13)."""
    pal = [(0, 197, 0), (41, 41, 41), (156, 156, 148), FLAG, (197, 49, 24), (255, 255, 255)]
    px = {}
    for y in range(1, 14):
        px[(4, y)] = 2
    rows = {1: 7, 2: 8, 3: 9, 4: 8, 5: 7}  # the flag's width on each row: a pennant
    for y, w in rows.items():
        for x in range(5, 5 + w):
            px[(x, y)] = 4 if y == 5 or x == 4 + w else 3
    px[(6, 2)] = px[(7, 2)] = 5  # a glint
    shape = set(px)
    for (x, y) in list(shape):  # a dark outline, so it shows on sea, grass and towns alike
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            q = (x + dx, y + dy)
            if q not in shape and 0 <= q[0] < 16 and 0 <= q[1] < 16:
                px[q] = 1
    im = Image.new("P", (16, 16), 0)
    flat = [v for c in pal for v in c]
    im.putpalette(flat + [0] * (48 - len(flat)))
    for (x, y), v in px.items():
        im.putpixel((x, y), v)
    path = ROOT / "graphics" / "pokenav" / "region_map" / "quest_flag.png"
    im.save(path, transparency=0)
    return path


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    header()
    quest_flag()
    ui = [hue_shift(c) for c in png_pal(MATCH_CALL / "ui.png")]
    ui[0] = (0, 197, 0)
    ui[12], ui[13] = FLAG, POLE
    write_pal(OUT / "ui.pal", ui)
    lst = [hue_shift(c) for c in read_pal(MATCH_CALL / "list_window.pal")]
    lst[0] = (0, 197, 0)
    lst[6], lst[7] = FLAG, POLE
    lst[8] = hue_shift((197, 172, 123))  # the stage marks and the scroll arrows
    write_pal(OUT / "list.pal", lst)
    for p in (HEADERS / "quests.png", OUT / "ui.pal", OUT / "list.pal",
              ROOT / "graphics" / "pokenav" / "region_map" / "quest_flag.png"):
        print(p.relative_to(ROOT))


if __name__ == "__main__":
    main()

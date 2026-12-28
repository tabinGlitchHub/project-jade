"""Goal 28 step 3 (flow 25): mock-ups of the triple battle screen, drawn from the game's own art.
py -X utf8 jade/tools/triple_mock.py   -> out/triple_mock/*.png (1x) and sheets (3x)
Not used by the build."""
import re
import struct
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "triple_mock"

# ---------------------------------------------------------------- the game's art


def jasc(path):
    lines = Path(path).read_text().split("\n")
    n = int(lines[2])
    return [tuple(int(v) for v in lines[3 + i].split()) for i in range(n)]


def background(env="tall_grass"):
    d = ROOT / "graphics" / "battle_environment" / env
    tiles = Image.open(d / "tiles.png")
    pal = jasc(d / "palette.pal")
    raw = (d / "map.bin").read_bytes()
    ent = struct.unpack("<%dH" % (len(raw) // 2), raw)
    im = Image.new("RGB", (240, 160))
    tw = tiles.width // 8
    for ty in range(20):
        for tx in range(30):
            e = ent[ty * 32 + tx]
            t, hf, vf, slot = e & 0x3FF, e >> 10 & 1, e >> 11 & 1, e >> 12
            line = max(0, slot - 2)
            for y in range(8):
                for x in range(8):
                    sx, sy = (7 - x if hf else x), (7 - y if vf else y)
                    px = tiles.getpixel((t % tw * 8 + sx, t // tw * 8 + sy))
                    im.putpixel((tx * 8 + x, ty * 8 + y), pal[line * 16 + px][:3])
    return im


def mon(species, back=False):
    d = ROOT / "graphics" / "pokemon" / species
    f = d / ("back.png" if back else "anim_front.png")
    if not f.exists():
        f = d / "front.png"
    im = Image.open(f)
    pal = jasc(d / "normal.pal")
    im = im.crop((0, 0, 64, 64))
    out = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    for y in range(64):
        for x in range(64):
            p = im.getpixel((x, y))
            if p:
                out.putpixel((x, y), pal[p][:3] + (255,))
    return out


def bottom(im):
    for y in range(63, -1, -1):
        if any(im.getpixel((x, y))[3] for x in range(64)):
            return y
    return 63


# ---------------------------------------------------------------- the small font

def charmap():
    m = {}
    for line in (ROOT / "charmap.txt").read_text(encoding="utf-8").split("\n"):
        r = re.match(r"^'(.)'\s*=\s*([0-9A-F]{2})\s*$", line)
        if r:
            m.setdefault(r.group(1), int(r.group(2), 16))
    return m


CMAP = charmap()
_src = (ROOT / "src" / "fonts.c").read_text()


def _font(var, png):
    w = re.search(var + r"GlyphWidths\[\] = \{(.*?)\};", _src, re.S).group(1)
    return [int(v) for v in re.findall(r"\d+", w)], Image.open(ROOT / "graphics" / "fonts" / png)


FONTS = [_font("gFontSmallLatin", "latin_small.png"), _font("gFontSmallNarrowLatin", "latin_small_narrow.png"),
         _font("gFontSmallNarrowerLatin", "latin_small_narrower.png"), _font("gFontNormalLatin", "latin_normal.png")]
NORMAL = 3
INK, PAPER, SHADOW = (65, 65, 65), (255, 255, 222), (222, 213, 180)


def width(s, f=0):
    return sum(FONTS[f][0][CMAP[c]] for c in s)


def fit(s, room):
    """GetFontIdToFit: the first of small, narrow, narrower that fits."""
    for f in range(3):
        if width(s, f) <= room:
            return f
    return 2


def text(im, x, y, s, ink=INK, shadow=SHADOW, f=0):
    widths, sheet = FONTS[f]
    for ch in s:
        g = CMAP[ch]
        w = widths[g]
        gx, gy = g % 16 * 16, g // 16 * 16
        for j in range(16):
            for i in range(w):
                p = sheet.getpixel((gx + i, gy + j))
                c = {1: ink, 2: shadow}.get(p)
                if c and 0 <= x + i < im.width and 0 <= y + j - 3 < im.height:
                    im.putpixel((x + i, y + j - 3), c)
        x += w
    return x


# ---------------------------------------------------------------- the HP card (as in hpbox_art.py)

EDGE, DROP, RULE = (0, 57, 49), (82, 106, 98), (189, 205, 172)
TYPES = dict(FLYING=((131, 148, 230), "######. ####### ..##### .###### ...#### ..####. ...#..."),
             STEEL=((139, 148, 172), "..###.. .#####. ###.### ##...## ###.### .#####. ..###.."),
             DARK=((90, 82, 90), "..####. .###... ###.... ###.... ###.... .###... ..####."),
             FIRE=((238, 98, 49), "...#... ...##.. ..###.. .####.# ####### ###.### .##.##."),
             FIGHTING=((189, 74, 57), "....... .#.#.#. .#####. ####### ####### .#####. ..####."),
             WATER=((65, 148, 238), "...#... ...#... ..###.. .#####. .####.# .###.## ..###.."),
             GROUND=((205, 156, 74), "....... ...#... ..###.. ..#.##. .##..## ####### #######"),
             PSYCHIC=((238, 98, 139), ".#####. #.....# #.###.# #.#.#.# #.##..# #.....# .####.."),
             FAIRY=((238, 139, 205), "...#... ...#... ..###.. ####### ..###.. ...#... ...#..."),
             NORMAL=((156, 156, 139), ".#####. ##...## #.....# #.....# #.....# ##...## .#####."),
             GRASS=((90, 180, 74), ".....## ..##### .####.# .###.## .##.### .#.###. #......"),
             POISON=((172, 82, 164), ".#####. ####### #..#..# ####### .##.##. .#####. .#.#.#."))


def soft(c):
    return tuple((v * 3 + 255) // 4 for v in c)


def rect(im, x, y, w, h, c, cut=0):
    for j in range(h):
        k = max(0, cut - min(j, h - 1 - j))
        for i in range(k, w - k):
            if 0 <= x + i < im.width and 0 <= y + j < im.height:
                im.putpixel((x + i, y + j), c)


def type_sign(im, x, y, t, small=False):
    c, s = TYPES[t]
    if small: # 7x7 pip, no sign
        rect(im, x, y, 7, 7, soft(c), 1)
        rect(im, x + 2, y + 2, 3, 3, (255, 255, 255))
        return
    rect(im, x, y, 12, 11, soft(c))
    for j, r in enumerate(s.split()):
        for i, b in enumerate(r):
            if b == "#":
                im.putpixel((x + 2 + i, y + 2 + j), (255, 255, 255))


def bar(im, x, y, w, frac, thick=3):
    rect(im, x, y, w, thick + 2, (49, 74, 66))
    rect(im, x + 1, y + 1, w - 2, thick, (57, 74, 74))
    fill = int((w - 2) * frac)
    g = [(189, 255, 213), (106, 238, 164), (49, 164, 98)] if frac > .5 else \
        [(255, 246, 164), (246, 205, 49), (189, 139, 16)] if frac > .2 else [(255, 189, 172), (238, 82, 57), (164, 41, 32)]
    for j in range(thick):
        rect(im, x + 1, y + 1 + j, fill, 1, g[0] if j == 0 else g[1] if j < thick - 1 else g[2])


STATUS = dict(PSN=(189, 90, 189), BRN=(238, 98, 49), PAR=(222, 180, 24), SLP=(139, 148, 156))


def status_tag(im, x, y, s):
    rect(im, x, y, 17, 7, STATUS[s], 1)
    # the box's 3x5 letters
    L = dict(P="110101110100100", S="011100010001110", N="101111111111101", B="110101110101110", R="110101110101101",
             A="010101111101101", L="100100100100111")
    for k, ch in enumerate(s):
        b = L[ch]
        for j in range(5):
            for i in range(3):
                if b[j * 3 + i] == "1":
                    im.putpixel((x + 2 + k * 5 + i, y + 1 + j), (255, 255, 255))


def full_card(im, x, y, m, hi=False):
    """The goal 26 double battle card, 112 x 23, types in the top right notch."""
    W, H = 112, 23
    rect(im, x + 2, y + 2, W, H, DROP, 2)
    rect(im, x, y, W, H, (230, 90, 82) if hi else EDGE, 2)
    rect(im, x + 1, y + 1, W - 2, H - 2, PAPER, 1)
    rect(im, x + 1, y + 12, W - 2, 1, RULE)
    nx = len(m["types"]) * 13 + 2
    for k, t in enumerate(m["types"]):
        type_sign(im, x + W - nx + 1 + k * 13, y + 1, t)
    lv = "Lv%d" % m["lv"]
    text(im, x + W - nx - 2 - width(lv), y + 2, lv)
    text(im, x + 5, y + 2, m["name"])
    bx = x + 5
    if m.get("status"):
        status_tag(im, x + 4, y + 14, m["status"])
        bx = x + 24
    bar(im, bx, y + 14, x + W - 5 - bx, m["hp"])


def slim_card(im, x, y, m, hi=False, w=88):
    """A short card, 18 high: name, level and the types' notch over a thin bar; status left of the bar."""
    H = 18
    rect(im, x + 2, y + 2, w, H, DROP, 2)
    rect(im, x, y, w, H, (230, 90, 82) if hi else EDGE, 2)
    rect(im, x + 1, y + 1, w - 2, H - 2, PAPER, 1)
    nx = x + w - 1 - len(m["types"]) * 10
    for k, t in enumerate(m["types"]): # 9x9 tiles in the notch, the type's sign inside
        c, sign = TYPES[t]
        rect(im, nx + k * 10, y + 1, 10 if k == len(m["types"]) - 1 else 9, 9, soft(c))
        for j, r in enumerate(sign.split()):
            for i, b in enumerate(r):
                if b == "#":
                    im.putpixel((nx + k * 10 + 1 + i, y + 2 + j), (255, 255, 255))
    rect(im, nx - 1, y + 1, 1, 9, EDGE)
    rect(im, nx - 1, y + 10, x + w - nx, 1, EDGE)
    lv = "Lv%d" % m["lv"]
    if width(m["name"], 2) + width(lv) > nx - 7 - (x + 4):
        lv = "%d" % m["lv"]
    lx = nx - 3 - width(lv)
    text(im, lx, y + 1, lv)
    f = fit(m["name"], lx - 3 - (x + 4))
    text(im, x + 4, y + 1, m["name"], f=f)
    bx = x + 4
    if m.get("status"):
        status_tag(im, x + 3, y + 11, m["status"])
        bx = x + 22
    bar(im, bx, y + 11, x + w - 4 - bx, m["hp"], thick=3)


# ---------------------------------------------------------------- the scene

FOES = [ # screen left to right: the foes' right, middle, left
    dict(sp="mightyena", name="Mightyena", lv=34, types=["DARK"], hp=.9, pos=(116, 72)),
    dict(sp="skarmory", name="Skarmory", lv=35, types=["STEEL", "FLYING"], hp=.35, status="PAR", pos=(164, 64)),
    dict(sp="breloom", name="Breloom", lv=34, types=["GRASS", "FIGHTING"], hp=.7, pos=(210, 72)),
]
MINE = [ # the player's left, middle, right
    dict(sp="combusken", name="Combusken", lv=33, types=["FIRE", "FIGHTING"], hp=.8, pos=(36, 118)),
    dict(sp="kirlia", name="Kirlia", lv=32, types=["PSYCHIC", "FAIRY"], hp=1.0, pos=(82, 114)),
    dict(sp="marshtomp", name="Marshtomp", lv=33, types=["WATER", "GROUND"], hp=.15, status="PSN", pos=(128, 118)),
]


def field(dim=(), flash=()):
    im = background().convert("RGBA")
    # the middles stand a little further back, behind the edges
    order = [(FOES, 1), (FOES, 0), (FOES, 2), (MINE, 1), (MINE, 0), (MINE, 2)]
    for side, k in order:
        m = side[k]
        s = mon(m["sp"], back=side is MINE)
        if id(m) in dim:
            px = s.load()
            for yy in range(64):
                for xx in range(64):
                    r, g, b, a = px[xx, yy]
                    if a:
                        px[xx, yy] = ((r + 2 * 60) // 3, (g + 2 * 70) // 3, (b + 2 * 70) // 3, a)
        if id(m) in flash: # the blink, caught while bright
            px = s.load()
            for yy in range(64):
                for xx in range(64):
                    r, g, b, a = px[xx, yy]
                    if a:
                        px[xx, yy] = ((r + 255) // 2, (g + 255) // 2, (b + 255) // 2, a)
        x, ground = m["pos"] # ground: the line the sprite's lowest pixel sits on
        im.alpha_composite(s, (x - 32, ground - bottom(s)))
    return im


def textbox(im, kind="action", who="Kirlia"):
    # Emerald's text box, from a capture of the double battle
    shots = ROOT / "out" / "shots"
    if not (shots / "hpbox_doubles").exists(): # the triple-battles clone: the main tree's captures
        shots = ROOT.parent / "project-jade" / "out" / "shots"
    cap = Image.open(shots / ("hpbox_doubles/b1_menu.png" if kind == "action" else "hpbox_doubles/b4_moves.png")).convert("RGBA")
    box = cap.crop((0, 112, 240, 160))
    im.alpha_composite(box, (0, 112))
    if kind == "action": # repaint the name
        rect(im, 8, 118, 112, 32, cap.getpixel((60, 140))[:3] + (255,))
        text(im, 10, 121, "What will", (255, 255, 255), (98, 98, 115))
        text(im, 10, 137, who + " do?", (255, 255, 255), (98, 98, 115))


def layout_a(im):
    """Slim cards in two stacks, as in Emerald's double battle: foes top left, mine bottom right."""
    for k, m in enumerate(FOES):
        slim_card(im, 1, 1 + k * 19, m)
    for k, m in enumerate(MINE):
        slim_card(im, 149, 54 + k * 19, m, hi=(k == 1))


def layout_b(im):
    """The goal 26 cards, fanned: each card shows its header and bar; the one choosing is on top."""
    for k, m in enumerate(FOES):
        full_card(im, 2 + k * 4, 1 + k * 15, m)
    top = 1
    order = [k for k in range(3) if k != top] + [top]
    ys = {0: 44, 1: 59, 2: 74}
    for k in order:
        full_card(im, 124 - (2 - k) * 4, ys[k] + 13, MINE[k], hi=(k == top))


def layout_c(im):
    """A rail of slim cards along the top for the foes and above the text box for mine, each card in its Pokémon's
    third of the screen."""
    for k, m in enumerate(FOES):
        slim_card(im, k * 80, 0, m, w=78)
    for k, m in enumerate(MINE):
        slim_card(im, k * 80, 92, m, hi=(k == 1), w=78)


INK2, SHADOW2 = (74, 65, 82), (213, 213, 205)
MOVES = ["Double Kick", "Peck", "Flame Wheel", "Bulk Up"]


def move_box(im, cap_moves, reach=None):
    im.alpha_composite(cap_moves, (0, 112))
    rect(im, 5, 116, 150, 40, (255, 255, 255))
    rect(im, 164, 116, 72, 40, (255, 255, 255))
    for k, mv in enumerate(MOVES):
        text(im, 16 + k % 2 * 72, 118 + k // 2 * 16, mv, INK2, SHADOW2, f=NORMAL)
    text(im, 9, 118, "▶" if "▶" in CMAP else ">", INK2, SHADOW2, f=NORMAL)
    text(im, 167, 118, "PP", INK2, SHADOW2, f=NORMAL)
    text(im, 231 - width("30/30", NORMAL), 118, "30/30", INK2, SHADOW2, f=NORMAL)
    if reach is None:
        text(im, 167, 134, "TYPE/Fighting", INK2, SHADOW2, f=1)
        return
    # the reach map: foes on top (screen order), mine below; filled = can be hit, ring = out of reach, blue = the user
    for row, cells in enumerate(reach):
        for k, c in enumerate(cells):
            x, y = 167 + k * 10, 134 + row * 7
            if c == "user":
                rect(im, x, y, 9, 5, (65, 148, 238), 1)
            elif c == "aim":
                rect(im, x, y, 9, 5, (230, 90, 82), 1)
            elif c == "can":
                rect(im, x, y, 9, 5, (246, 189, 172), 1)
                rect(im, x + 1, y + 1, 7, 3, (238, 140, 120))
            else:
                rect(im, x, y, 9, 5, (189, 189, 189), 1)
                rect(im, x + 1, y + 1, 7, 3, (255, 255, 255))
    text(im, 199, 134, "Fighting", INK2, SHADOW2, f=1)


def target_scene(with_map):
    shots = ROOT / "out" / "shots"
    if not (shots / "hpbox_doubles").exists():
        shots = ROOT.parent / "project-jade" / "out" / "shots"
    cap = Image.open(shots / "hpbox_doubles/b4_moves.png").convert("RGBA").crop((0, 112, 240, 160))
    # Combusken (the player's left) aims Double Kick at Mightyena; Breloom, in the far corner, is out of reach
    im = field(dim={id(FOES[2])}, flash={id(FOES[0])})
    for k, m in enumerate(FOES):
        slim_card(im, 1, 1 + k * 19, m, hi=(k == 0))
    for k, m in enumerate(MINE):
        slim_card(im, 149, 54 + k * 19, m)
    move_box(im, cap, [["aim", "can", "out"], ["user", "out", "out"]] if with_map else None)
    return im


def scene(layout, kind="action"):
    im = field()
    layout(im)
    textbox(im, kind)
    return im


def sheet(images, labels, cols=1, scale=3):
    from PIL import ImageDraw, ImageFont
    font = ImageFont.truetype("arialbd.ttf", 34)
    cw, ch = 240 * scale, 160 * scale
    rows = (len(images) + cols - 1) // cols
    out = Image.new("RGB", (cols * (cw + 20) + 20, rows * (ch + 70) + 20), (24, 24, 28))
    d = ImageDraw.Draw(out)
    for k, (im, lab) in enumerate(zip(images, labels)):
        x, y = 20 + k % cols * (cw + 20), 20 + k // cols * (ch + 70)
        d.text((x, y), lab, font=font, fill=(240, 240, 240))
        out.paste(im.convert("RGB").resize((cw, ch), 0), (x, y + 50))
    return out


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    a, b = scene(layout_a), scene(layout_c)
    for n, im in (("a_stacks", a), ("b_rails", b)):
        im.convert("RGB").save(OUT / f"{n}.png")
    sheet([a, b], ["A: two stacks, as in doubles", "B: rails, each card in its third"]).save(OUT / "sheet_layouts.png")
    x, y = target_scene(False), target_scene(True)
    x.convert("RGB").save(OUT / "t_dim.png")
    y.convert("RGB").save(OUT / "t_dim_map.png")
    sheet([x, y], ["X: out of reach is dimmed", "Y: dimmed + reach map"]).save(OUT / "sheet_targets.png")


if __name__ == "__main__":
    main()

"""Battle UI redesign mockups (Sword/Shield-like): the commands as a vertical stack on the right that the moves
replace, and a short message bar. 240x160 screens drawn over real captures in the game's own fonts, for the user
to approve before any code.

    py jade/tools/battleui_mock.py      -> out/battleui_mock/*.png (+ sheet.png at 2x)

Base captures: `jade.py shot holiday jade/tools/shot/ui_base.txt` (a grass battle; b1_bare is the scene without
BG0 and sprites, b1_nobg0 the scene with sprites and HP boxes but no text boxes).
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from PIL import Image, ImageChops, ImageDraw

from startmenu_mock import FONTS, _widths, draw_text, text_width, _CHARMAP

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "battleui_mock"
SHOTS = ROOT / "out" / "shots" / "ui_base"
FONTS["narrower"] = (Image.open(ROOT / "graphics/fonts/latin_small_narrower.png"), _widths("gFontSmallNarrowerLatinGlyphWidths[]"))
_CHARMAP.setdefault("'", _CHARMAP["’"])

INK = (24, 32, 32)
WHITE, SHADOW = (255, 255, 255), (64, 72, 72)
# command colours (SwSh order: Fight red, Pokemon green, Bag yellow, Run blue), Emerald-muted
CMD = [("Fight", (216, 72, 56)), ("Pokémon", (64, 168, 80)), ("Bag", (224, 160, 32)), ("Run", (56, 120, 208))]
TYPE = {"electric": (232, 184, 24), "normal": (168, 168, 120), "steel": (168, 168, 192), "flying": (152, 136, 232)}
PILL_H, PILL_GAP, SLANT = 13, 0, 3


def load(f):
    return Image.open(SHOTS / f).convert("RGBA").resize((240, 160), Image.NEAREST)


def shade(c, k):
    return tuple(max(0, min(255, round(v * k))) for v in c)


def mix(a, b, t):
    return tuple(round(x + (y - x) * t) for x, y in zip(a, b))


def pill(im, x, y, w, col, selected):
    """A slanted button that runs off the right edge: ink outline, a light top row, a darker bottom."""
    d = ImageDraw.Draw(im)
    fill = col if selected else shade(col, 0.78)
    for r in range(PILL_H):
        left = x + SLANT * (PILL_H - 1 - r) // (PILL_H - 1)
        if r in (0, PILL_H - 1):
            d.line((left, y + r, 239, y + r), fill=INK)
            continue
        c = mix(fill, (255, 255, 255), 0.35) if r == 1 else shade(fill, 0.8) if r >= PILL_H - 3 else fill
        d.line((left + 1, y + r, 239, y + r), fill=c)
        d.point((left, y + r), fill=INK)
    if selected:   # a white rim inside the ink, like the SwSh highlight
        for r in range(1, PILL_H - 1):
            left = x + SLANT * (PILL_H - 1 - r) // (PILL_H - 1)
            d.point((left + 1, y + r), fill=WHITE)
        d.line((x + SLANT * (PILL_H - 2) // (PILL_H - 1) + 1, y + 1, 239, y + 1), fill=WHITE)


def text(im, x, y, s, font="normal", fg=WHITE, sh=SHADOW):
    return draw_text(im, x, y, s.replace("'", "’"), font, fg, sh)


# the old box's colours, as the bar keeps them
EM_DARK, EM_RED, EM_GREY, EM_TEAL, EM_SHADOW = (74, 65, 82), (213, 74, 57), (131, 139, 139), (106, 164, 164), (106, 90, 115)


# ---- layout (single battle), as built: BG0 tiles are 8 px, the frame sits in the bottom half of tile row 15 ----
FRAME_TOP = 124        # the bar's dark edge; teal from y 128 (B_WIN_MSG rows 16-19, two lines at y 129 and 145)
STACK_X = 176          # pills run from here to the right edge (the chosen one slides 6 px further left)
MOVE_X = 136
STACK_TOP = 108        # under the player's HP box (it ends at y 107), down to the screen's bottom
PLAYER_DY = 12         # the Pokemon 12 px lower, its platform one tile lower: as on the old box, a few rows hidden
PLAYER_DX = 0
CMD_BAR_W = 168        # 21 tiles: the prompt's bar on the action page
MOVE_BAR_W = 128       # 16 tiles: the move info bar on the move page


def scene(top):
    """The battle background as the game will draw it: BG3's rows 11-13 (the player's platform is rows 12-13, y 96-111)
    move down one tile and row 15 is row 13 flipped (the platform's widest row, mirrored), so the platform shows down to
    the bar's frame (y 124) and the Pokemon, 12 px lower, stands on it."""
    bare = load("m_bare.png")
    im = Image.new("RGBA", (240, 160))
    im.paste(bare.crop((0, 0, 240, 112)), (0, 0))
    im.paste(bare.crop((0, 88, 240, 112)), (0, 96))
    im.paste(bare.crop((0, 104, 240, 112)).transpose(Image.FLIP_TOP_BOTTOM), (0, 120))
    for y in (128, 144):                               # under the bar (seen only beside the pills)
        im.paste(bare.crop((0, 80, 240, 96)), (0, y))
    return im


def framed(im, shape, lines, fill=None):
    """Draws a bar of any shape (a mask) with the old box's frame along every edge that is inside the screen:
    dark, red, red, grey, then teal. The left and bottom screen edges are open (the bar runs off them)."""
    from PIL import ImageFilter
    big = Image.new("L", (248, 168), 0)
    big.paste(shape, (4, 0))
    ImageDraw.Draw(big).rectangle((0, 0, 3, 167), fill=0)
    for x in range(4):        # off the left edge and below the bottom: inside
        big.paste(shape.crop((0, 0, 1, 160)), (x, 0))
        big.paste(shape.crop((239, 0, 240, 160)), (244 + x, 0))   # and off the right edge, where the bar reaches it
    big.paste(big.crop((0, 159, 248, 160)).resize((248, 8)), (0, 160))
    layers = [big]
    for _ in range(4):
        layers.append(layers[-1].filter(ImageFilter.MinFilter(3)))
    cols = [EM_DARK, EM_RED, EM_RED, EM_GREY, EM_TEAL]
    px = im.load()
    for y in range(160):
        for x in range(240):
            if not big.getpixel((x + 4, y)):
                continue
            k = sum(1 for L in layers[1:] if L.getpixel((x + 4, y)))
            px[x, y] = cols[k] + (255,)
    for i, s in enumerate(lines):
        s, fg = s if isinstance(s, tuple) else (s, WHITE)
        text(im, 6, FRAME_TOP + 5 + i * 16, s, "normal", fg, EM_SHADOW)


def bar_shape(width, tail=None):
    m = Image.new("L", (240, 160), 0)
    d = ImageDraw.Draw(m)
    d.rectangle((0, FRAME_TOP, width - 1, 159), fill=255)
    if tail:
        d.polygon(tail, fill=255)
    return m


def tail_to(row):
    """The speech-bubble tail from the bar's right edge to the chosen move's pill (its left tip, at the pill's
    middle). The top pill is above the bar, so its tail leans up from the bar's top corner."""
    yc = STACK_TOP + row * (PILL_H + PILL_GAP) + PILL_H // 2
    tip = MOVE_X - 6 - 1
    if yc < FRAME_TOP + 8:
        return [(MOVE_BAR_W - 22, FRAME_TOP), (MOVE_BAR_W - 1, FRAME_TOP), (MOVE_BAR_W - 1, FRAME_TOP + 12), (tip, yc)]
    y0 = max(FRAME_TOP + 4, yc - 5)
    return [(MOVE_BAR_W - 1, y0), (MOVE_BAR_W - 1, y0 + 10), (tip, yc)]


def sprites_layer(with_, without, box):
    a, b = load(with_), load(without)
    mask = ImageChops.difference(a.convert("RGB"), b.convert("RGB")).convert("L").point(lambda v: 255 if v > 8 else 0)
    keep = Image.new("L", a.size, 0)
    keep.paste(mask.crop(box), box[:2])
    layer = Image.new("RGBA", a.size, (0, 0, 0, 0))
    layer.paste(a, mask=keep)
    return layer.crop(box), box[:2]


def back_sprite(species="pikachu"):
    im = Image.open(ROOT / f"graphics/pokemon/{species}/back.png")
    lines = (ROOT / f"graphics/pokemon/{species}/normal.pal").read_text().split("\n")[3:]
    pal = [c for l in lines if l.strip() for c in map(int, l.split())]
    im.putpalette(pal + [0] * (768 - len(pal)))
    rgba = im.convert("RGBA")
    px, src = rgba.load(), im.load()
    for y in range(im.height):
        for x in range(im.width):
            if src[x, y] == 0:
                px[x, y] = (0, 0, 0, 0)
    return rgba


def find_sprite(shot, spr, area):
    """Where the sprite sits in the capture: the offset with the most matching opaque pixels."""
    best, at = -1, None
    sp, sh = spr.load(), shot.load()
    pts = [(x, y) for y in range(spr.height) for x in range(spr.width) if sp[x, y][3]]
    for oy in range(area[1], area[3]):
        for ox in range(area[0], area[2]):
            n = 0
            for x, y in pts[::7]:
                X, Y = ox + x, oy + y
                if 0 <= X < 240 and 0 <= Y < 112 and sh[X, Y][:3] == sp[x, y][:3]:
                    n += 1
            if n > best:
                best, at = n, (ox, oy)
    return at


# ---- the pieces from the captures ----
def pieces():
    nob = load("m_nobg0.png")      # the action menu's frame without BG0: Pikachu out, both HP boxes with their types
    mv = nob
    bare = load("m_bare.png")
    def cut(box, src=None):
        a, b = (src or nob).crop(box), bare.crop(box)
        mask = ImageChops.difference(a.convert("RGB"), b.convert("RGB")).convert("L").point(lambda v: 255 if v > 4 else 0)
        out = Image.new("RGBA", a.size, (0, 0, 0, 0))
        out.paste(a, mask=mask)
        return out
    foe_box = cut((0, 0, 124, 56))
    foe_mon = cut((124, 0, 240, 74))
    pbox = cut((120, 66, 240, 112), mv)
    pb = pbox.getbbox()
    pbox = pbox.crop(pb)
    hint = cut((0, 66, 32, 112))
    hint_moves = cut((0, 66, 32, 112), load("m_moves.png"))
    spr = back_sprite()
    at = find_sprite(mv, spr, (0, 30, 80, 70))
    return dict(foe_box=foe_box, foe_mon=foe_mon, pbox=pbox, pbox_at=(120 + pb[0], 66 + pb[1]), hint=hint, hint_moves=hint_moves,
                mon=spr, mon_at=at)


def compose(P, stack=None, lines=(), width=240, tail=None, hint=None):
    im = scene(FRAME_TOP)
    im.alpha_composite(P["foe_mon"], (124, 0))
    im.alpha_composite(P["foe_box"], (0, 0))
    mx, my = P["mon_at"]
    im.alpha_composite(P["mon"], (mx + PLAYER_DX, my + PLAYER_DY))
    im.alpha_composite(P["pbox"], P["pbox_at"])
    if hint:
        im.alpha_composite(P[hint], (0, 66))
    framed(im, bar_shape(width, tail), lines)
    if stack:
        stack(im, FRAME_TOP)
    return im


def command_stack(sel):
    def draw(im, top):
        for i, (name, col) in enumerate(CMD):
            y = STACK_TOP + i * (PILL_H + PILL_GAP)
            x = STACK_X - (6 if i == sel else 0)
            pill(im, x, y, 0, col, i == sel)
            text(im, x + SLANT + 6, y, name, "small", WHITE, shade(col, 0.45))
    return draw


MOVES = [("Electroweb", "electric", 15, 15), ("Double Team", "normal", 15, 15), ("Shock Wave", "electric", 20, 20),
         ("Discharge", "electric", 12, 15)]


def move_stack(sel):
    def draw(im, top):
        for i, (name, t, pp, mx) in enumerate(MOVES):
            y = STACK_TOP + i * (PILL_H + PILL_GAP)
            x = MOVE_X - (6 if i == sel else 0)
            col = TYPE[t]
            pill(im, x, y, 0, col, i == sel)
            text(im, x + SLANT + 5, y, name, "small", WHITE, shade(col, 0.45))
            s = f"{pp}/{mx}"
            text(im, 237 - text_width(s, "small"), y, s, "small", WHITE, shade(col, 0.45))
    return draw


GOOD = (255, 236, 96)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    P = pieces()
    shots = {
        "now_menu": load("m_menu.png"),
        "now_moves": load("m_moves.png"),
        "new_command": compose(P, command_stack(0), ["What will", "Pikachu do?"], CMD_BAR_W, hint="hint"),
        "new_moves_0": compose(P, move_stack(0), ["Special · 55", ("Super effective", GOOD)], MOVE_BAR_W, tail_to(0), hint="hint_moves"),
        "new_moves_2": compose(P, move_stack(2), ["Special · 60", ("Super effective", GOOD)], MOVE_BAR_W, tail_to(2), hint="hint_moves"),
        "new_moves_3": compose(P, move_stack(3), ["Special · 80", ("Super effective", GOOD)], MOVE_BAR_W, tail_to(3), hint="hint_moves"),
        "new_message": compose(P, None, ["The wild Skarmory's Defense", "rose sharply!"]),
    }
    for k, v in shots.items():
        v.convert("RGB").save(OUT / f"{k}.png")
    print("wrote", OUT, P["mon_at"], P["pbox_at"])


if __name__ == "__main__":
    main()

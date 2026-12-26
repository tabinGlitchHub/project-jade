# Project Jade (G10-k): Brendan's battle back sprite in the space suit, for the Theta-Deoxys battle (Claude's draft,
# for the user's approval). Keeps vanilla's four throw frames: the palette turns the clothes into the suit (white and
# grey, a blue air pack, blue gloves and collar; the bare arms become sleeves) and the head (the same block in every
# frame, shifted) becomes a round helmet with a blue visor, as the overworld suit (brendan_suit_*.png).
# May's (user, 2026-12-25: "also fill in for May") follows the same idea: her red top becomes the white suit, the
# shorts, gloves and collar blue, the arms sleeves; her head, bandana and long hair become the same helmet.
#   py -I jade/art/drafts/space/suit_back.py  ->  suit_back_brendan.png, suit_back_may.png (64x256, 16 colours each)
#   + suit_back_preview.png (vanilla and suited, Brendan then May)
import math
from pathlib import Path
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SRC = ROOT / "graphics" / "trainers" / "back_pics" / "brendan.png"

PALETTE = [
    (115, 197, 164),  # 0 transparent
    (248, 248, 248),  # 1 skin light -> sleeve highlight
    (208, 212, 224),  # 2 skin -> sleeve
    (160, 168, 184),  # 3 skin dark -> sleeve shade
    (88, 96, 112),    # 4 skin outline -> suit outline
    (232, 236, 244),  # 5 shirt light -> suit
    (184, 192, 208),  # 6 shirt -> suit shade
    (128, 136, 160),  # 7 shirt dark -> suit dark
    (40, 48, 72),     # 8 outline
    (216, 224, 236),  # 9 hair -> helmet
    (120, 184, 248),  # 10 green light -> air pack / visor light
    (56, 112, 208),   # 11 green -> air pack / visor
    (96, 160, 232),   # 12 red -> gloves, collar
    (40, 80, 168),    # 13 red dark -> gloves, collar shade
    (255, 255, 255),  # 14 white
    (0, 0, 0),        # 15 black
]

HEAD_OFFSETS = [(0, 0), (5, 1), (-6, 2), (4, -1)]  # the head block's shift from frame 0
HELMET_C = (33.0, 27.0)                            # helmet centre in frame 0
HELMET_R = 12.5


def head_mask(px):
    """Frame 0's head: every drawn pixel above the shoulders right of the arm."""
    return {(x, y): px[x, y] for y in range(39) for x in range(8 if y < 36 else 12, 64) if px[x, y]}


def helmet_pixel(x, y, cx, cy, r, dome=9):
    dx, dy = x + 0.5 - cx, y + 0.5 - cy
    d = math.hypot(dx, dy)
    if d >= r:
        return None
    if d >= r - 1.2:
        return 8
    # the visor: a rounded window on the right side, facing the way he looks
    ex, ey = (dx - r * 0.72) / (r * 0.5), (dy - r * 0.08) / (r * 0.6)
    e = ex * ex + ey * ey
    if e < 1.0:
        if e > 0.62 and ex < 0.2:
            return 8                    # its rim
        if -0.75 < ey < -0.35 and -0.55 < ex < 0.1:
            return 14                   # a glint
        return 10 if ey < 0.05 else 11
    # the dome: light from the top left, shade to the bottom left and the bottom
    shade = (-dx * 0.35 + dy * 0.9) / r
    if dx < -2 and dy < -4 and d < r * 0.62:
        return 14
    if shade > 0.62:
        return 3
    if shade > 0.32:
        return 2
    return dome


def make_brendan():
    src = Image.open(SRC)
    out = src.copy()
    spx, opx = src.load(), out.load()
    mask = head_mask(spx)
    for f, (ox, oy) in enumerate(HEAD_OFFSETS):
        top = f * 64
        # erase the head where the frame still shows it
        for (x, y), v in mask.items():
            X, Y = x + ox, y + oy
            w = spx[X, top + Y] if 0 <= X < 64 and 0 <= Y < 64 else 0
            if w == v or w in (5, 6, 9, 14, 15):   # the head, or its hair where the frames differ by a pixel
                opx[X, top + Y] = 0
        # the helmet goes where the head was or nothing was: arms and shoulders stay in front of it
        cx, cy = HELMET_C[0] + ox, HELMET_C[1] + oy
        for Y in range(64):
            for X in range(64):
                v0 = opx[X, top + Y]
                # keep the gloves and the arms (skin not in the head block) in front of the helmet
                if v0 in (12, 13) or (v0 in (1, 2, 3, 4) and (X - ox, Y - oy) not in mask):
                    continue
                v = helmet_pixel(X, Y, cx, cy, HELMET_R)
                if v is not None:
                    opx[X, top + Y] = v
    flat = [c for rgb in PALETTE for c in rgb]
    out.putpalette(flat)
    out.save(HERE / "suit_back_brendan.png")
    return src, out


# ---- May ----
MAY_SRC = ROOT / "graphics" / "trainers" / "back_pics" / "may.png"
MAY_PALETTE = [
    (115, 197, 164),  # 0 transparent
    (248, 248, 248),  # 1 skin light -> sleeve highlight
    (208, 212, 224),  # 2 skin -> sleeve
    (160, 168, 184),  # 3 skin dark -> sleeve shade
    (88, 96, 112),    # 4 hair, arm edges -> suit outline
    (64, 120, 216),   # 5 grey -> glove and collar, mid
    (32, 56, 128),    # 6 dark grey -> glove and collar, dark
    (216, 224, 236),  # 7 hair light (all erased) -> helmet
    (40, 48, 72),     # 8 outline
    (96, 160, 232),   # 9 glove -> blue glove
    (120, 184, 248),  # 10 green light -> shorts, cuffs, glove light, visor light
    (56, 112, 208),   # 11 green -> shorts, cuffs, visor
    (248, 248, 252),  # 12 red light -> suit highlight
    (220, 224, 236),  # 13 red -> suit
    (255, 255, 255),  # 14 white
    (0, 0, 0),        # 15 black
]
MAY_OFFSETS = [(0, 0), (6, 0), (-8, 2), (1, -1)]   # her head block's shift from frame 0
MAY_HELMET_C = (33.0, 30.0)
MAY_HELMET_R = 13.5
# the gloves near head height, in each frame's own coordinates: (x0, y0, x1, y1), kept as they are
MAY_GLOVES = [[(0, 37, 13, 63)], [(0, 26, 14, 63)], [(39, 24, 63, 41)], []]


def may_head_zone(x, y):
    """Frame 0 coordinates of her head, bandana and hair: above the collar, plus the hair's tips on the right."""
    return y <= 43 or (y <= 45 and (x >= 43 or x <= 25))


def in_boxes(x, y, boxes):
    return any(x0 <= x <= x1 and y0 <= y <= y1 for x0, y0, x1, y1 in boxes)


def make_may():
    src = Image.open(MAY_SRC)
    out = src.copy()
    spx, opx = src.load(), out.load()
    for f, (ox, oy) in enumerate(MAY_OFFSETS):
        top = f * 64
        frame = {(X, Y): spx[X, top + Y] for Y in range(64) for X in range(64)}
        cx, cy = MAY_HELMET_C[0] + ox, MAY_HELMET_C[1] + oy
        # the throw frame's arm runs up beside her face: it goes behind the helmet (it would cross the visor), and
        # what shows of it outside the helmet stays (its skin, and the outline beside it)
        arm = set()
        if f == 2:
            arm = {(X, Y) for (X, Y), v in frame.items() if v in (1, 2, 3) and X >= 30 and 30 <= Y <= 47}
            arm |= {(X + dx, Y) for X, Y in list(arm) for dx in (-1, 1)
                    if frame.get((X + dx, Y)) in (8, 15) and (X + dx, Y) not in arm}
        for Y in range(64):
            for X in range(64):
                v = helmet_pixel(X, Y, cx, cy, MAY_HELMET_R, dome=7)
                if in_boxes(X, Y, MAY_GLOVES[f]) or (X, Y) in arm:
                    if v is None:
                        if frame[X, Y] in (4, 7):      # her hair behind the hand
                            opx[X, top + Y] = 0
                        continue
                if not may_head_zone(X - ox, Y - oy):
                    continue
                opx[X, top + Y] = v if v is not None else 0
        if f == 2:   # the outline of her hair's edge under the raised hand
            for Y in range(37, 42):
                for X in range(42, 48):
                    if opx[X, top + Y] == 8:
                        opx[X, top + Y] = 0
        # the gloves' white turns light blue, so white is left for the helmet's glint
        for Y in range(64):
            for X in range(64):
                if opx[X, top + Y] == 14 and helmet_pixel(X, Y, cx, cy, MAY_HELMET_R, dome=7) is None:
                    opx[X, top + Y] = 10
    out.putpalette([c for rgb in MAY_PALETTE for c in rgb])
    out.save(HERE / "suit_back_may.png")
    return src, out


def main():
    pairs = [make_brendan(), make_may()]
    # preview: vanilla and the suit, 4x; Brendan, then May
    prev = Image.new("RGB", (532 * 2 + 40, 1024), (40, 40, 48))
    for i, (src, out) in enumerate(pairs):
        a = src.convert("RGB").resize((256, 1024), Image.NEAREST)
        b = out.convert("RGB").resize((256, 1024), Image.NEAREST)
        prev.paste(a, (i * 572, 0))
        prev.paste(b, (i * 572 + 276, 0))
    prev.save(HERE / "suit_back_preview.png")
    print("wrote suit_back_brendan.png, suit_back_may.png and suit_back_preview.png")


if __name__ == "__main__":
    main()

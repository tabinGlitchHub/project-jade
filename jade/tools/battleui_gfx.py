"""Goal 29 (flow 95 §12): the short battle message bar's tiles and BG0 tilemap.

    py jade/tools/battleui_gfx.py      -> graphics/battle_interface/textbox.png (4 tiles added at 48-51)
                                          graphics/battle_interface/jade_textbox_map.bin
                                          graphics/battle_interface/jade_move_bar.png

BG0 in battle is 32x64 tiles: three pages that the game shows by scrolling (rows 0-19 messages, 20-39 the action
menu, 40-59 the move menu). Emerald's box filled rows 14-19 of each page; the bar fills rows 16-19 (32 px of teal)
under a 4 px frame in the bottom half of row 15, in the old box's colours. On the action page it stops at column
20 (the command stack's sprites are to the right), on the move page at column 15. Columns 30-31 (off screen) and
every other row keep the vanilla map.

jade_move_bar.png is the move page's bar as pictures of 136x56 (x 0-135, y 104-159), one for each stack row the
chosen move can sit on: the bar with a speech-bubble tail out of its right edge to that move's button (0-3), and the
tail alone for the open bar, the move info (4-7: only the rows round the tail, from x 118); 8 is a triple battle's
top row with a shorter tail. The game copies
one into a window that covers columns 0-16 of rows 53-59 and prints the move's info on it (src/jade_battle_ui.c).
Never hand-edit the outputs: change this script and run it.
"""
import math
import sys
import struct
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
GFX = ROOT / "graphics" / "battle_interface"
TILES = GFX / "textbox.png"
VANILLA_MAP = GFX / "textbox_map.bin"
OUT_MAP = GFX / "jade_textbox_map.bin"

DARK, RED, GREY, TEAL = 9, 13, 10, 15          # textbox palette 0
RING = [DARK, RED, RED, GREY]                  # depth 0..3 from the bar's edge, then teal
T_TOP, T_FILL, T_RIGHT, T_CORNER = 48, 49, 50, 51


def colour(depth):
    return RING[depth] if depth < 4 else TEAL


def tile_pixels(kind):
    px = [[0] * 8 for _ in range(8)]
    for y in range(8):
        for x in range(8):
            if kind == T_TOP:
                px[y][x] = 0 if y < 4 else colour(y - 4)
            elif kind == T_FILL:
                px[y][x] = TEAL
            elif kind == T_RIGHT:
                px[y][x] = colour(7 - x)
            else:  # the top-right corner, rounded: depth from a circle round (4, 8), radius 4
                if y < 4:
                    continue
                if x < 4:
                    d = y - 4
                else:
                    d = math.floor(4 - math.hypot(x + 0.5 - 4, y + 0.5 - 8))
                    d = min(d, y - 4)
                px[y][x] = colour(d) if d >= 0 else 0
    return px


def write_tiles():
    im = Image.open(TILES)
    assert im.mode == "P" and im.size == (128, 128), im.size
    tw = im.width // 8
    for t in (T_TOP, T_FILL, T_RIGHT, T_CORNER):
        x0, y0 = (t % tw) * 8, (t // tw) * 8
        cur = [[im.getpixel((x0 + x, y0 + y)) for x in range(8)] for y in range(8)]
        new = tile_pixels(t)
        assert cur == new or all(v == 0 for row in cur for v in row), f"tile {t} is in use"
        for y in range(8):
            for x in range(8):
                im.putpixel((x0 + x, y0 + y), new[y][x])
    im.save(TILES)


def write_map():
    data = list(struct.unpack(f"<{32 * 64}H", VANILLA_MAP.read_bytes()))

    def put(row, col, tile):
        data[row * 32 + col] = tile  # palette 0, no flips

    for page, bar_end in ((0, None), (20, 20), (40, 15)):
        for col in range(30):
            put(page + 14, col, 0)
            for r in (15, 16, 17, 18, 19):
                if bar_end is not None and col > bar_end:
                    put(page + r, col, 0)
                elif bar_end is not None and col == bar_end:
                    put(page + r, col, T_CORNER if r == 15 else T_RIGHT)
                else:
                    put(page + r, col, T_TOP if r == 15 else T_FILL)
    OUT_MAP.write_bytes(struct.pack(f"<{32 * 64}H", *data))


# ---- the move page's bar with its tail (one picture per stack row) ----
FRAME_TOP = 124            # the frame's dark edge
BAR_W = 112                # x 0-111: the tail gets 24 px to the buttons (the static map's bar is never seen)
STACK_TOP, PILL_H = 108, 13
MOVE_X = 142               # the move buttons' left edge; the chosen one slides 6 px left, to x 136
WIN_X, WIN_Y, WIN_W, WIN_H = 0, 104, 136, 56
TIP_X = 135                # the tail's point: the last column of the window, next to the chosen button


OPEN_TOP = 98              # the open bar (the move info, L): its top, as src/jade_move_info.c draws it on BG2
OPEN_W = 124               # x 0-123, the frame's dark edge at x 123


def tail(row, bar_w=BAR_W, top=FRAME_TOP, short=False):
    """The tail's outline from the bar's right edge to the button's middle (screen coordinates). Buttons above or
    level with the bar's top corner get a tail that leans up out of the bar's top edge. short (picture 8, triple
    battles, user 2026-12-30): the top move's tail rises less and from nearer the corner, so it hides less of the
    player's right Pokémon, and points at the button's lower half."""
    yc = STACK_TOP + row * PILL_H + PILL_H // 2
    if yc < top and short:
        return [(bar_w - 6, top), (bar_w - 1, top), (bar_w - 1, top + 16), (TIP_X, yc + 2)]
    if yc < top:
        return [(bar_w - 30, top), (bar_w - 1, top), (bar_w - 1, top + 16), (TIP_X, yc)]
    y0 = min(max(top, yc - 8), 159 - 16)
    return [(bar_w - 1, y0), (bar_w - 1, y0 + 16), (TIP_X, yc)]


def move_bar(row, bar_w=BAR_W, top=FRAME_TOP, short=False):
    """One picture: a mask of bar + tail, then each pixel coloured by how deep it is inside (the distance to the
    nearest pixel outside, as the old box's frame: dark, red, red, grey, then teal). Off the left and bottom screen
    edges counts as inside: the bar runs off them."""
    from PIL import ImageDraw
    m = Image.new("L", (WIN_W + 16, WIN_H + 16), 0)   # 8 px margin round the window
    d = ImageDraw.Draw(m)
    ox, oy = 8 - WIN_X, 8 - WIN_Y
    d.rectangle((0, top + oy, bar_w - 1 + ox, m.height - 1), fill=255)
    d.polygon([(x + ox, y + oy) for x, y in tail(row, bar_w, top, short)], fill=255)
    px = m.load()
    inside = lambda x, y: px[x, y] or (x < 8 and px[8, y]) or (y >= 8 + WIN_H and px[x, 8 + WIN_H - 1])
    out = Image.new("P", (WIN_W, WIN_H), 0)
    o = out.load()
    for y in range(WIN_H):
        for x in range(WIN_W):
            X, Y = x + 8, y + 8
            if not inside(X, Y):
                continue
            best = 9.0
            for dy in range(-5, 6):
                for dx in range(-5, 6):
                    if not inside(X + dx, Y + dy):
                        best = min(best, math.hypot(dx, dy))
            o[x, y] = colour(int(best) - 1)
    return out


def write_move_bars():
    pal = Image.open(TILES).getpalette()[:48]
    sheet = Image.new("P", (WIN_W, WIN_H * 9), 0)
    sheet.putpalette(pal)
    for row in range(4):
        sheet.paste(move_bar(row), (0, row * WIN_H))
    # 4-7: the open bar's tail, drawn over BG2's bar: only its band of rows, from x 118 (the details end at x 117)
    for row in range(4):
        pic = move_bar(row, OPEN_W, OPEN_TOP)
        y0 = tail(row, OPEN_W, OPEN_TOP)[0][1] if tail(row, OPEN_W, OPEN_TOP)[0][1] > OPEN_TOP else OPEN_TOP
        px = pic.load()
        for y in range(WIN_H):
            sy = WIN_Y + y
            for x in range(WIN_W):
                if x < OPEN_W - 6 or not (y0 - 6 <= sy <= y0 + 22):
                    px[x, y] = 0
        sheet.paste(pic, (0, (4 + row) * WIN_H))
    # 8: a triple battle's top row, the short tail (the closed bar; the open bar's tail is level with its top already)
    sheet.paste(move_bar(0, short=True), (0, 8 * WIN_H))
    sheet.save(GFX / "jade_move_bar.png")


if __name__ == "__main__":
    if "--bars" in sys.argv:
        write_move_bars()
        print("wrote", (GFX / "jade_move_bar.png").relative_to(ROOT))
        sys.exit()
    write_move_bars()
    write_tiles()
    write_map()
    print("wrote", TILES.relative_to(ROOT), OUT_MAP.relative_to(ROOT))

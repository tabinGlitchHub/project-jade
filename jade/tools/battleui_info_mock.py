"""Goal 29 mock-up: the move info panel (L) merged into the move page's bar. Collapsed, the bar shows two lines
(category and power, then effectiveness or accuracy); L opens it upward into the panel's contents (name on a band in
the type's colour, power after your boosts and accuracy, a row per foe with its HP after the hit), L again closes it.
Drawn over in-game captures of the built stacks (jade/tools/shot/ui_moves.txt, hpbox_doubles.txt).

    py jade/tools/battleui_info_mock.py      -> out/battleui_mock/info_*.png
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from PIL import Image, ImageDraw

import battleui_mock as M
from battleui_mock import text, text_width, WHITE, EM_SHADOW
from startmenu_mock import _CHARMAP

_CHARMAP.setdefault("→", 0x7C)
_CHARMAP.setdefault("–", _CHARMAP["-"])

ROOT = M.ROOT
OUT = M.OUT
BAR_W = 112                 # the move page's bar, x 0-111 (as built)
OPEN_W = 128                # open: x 0-127, as wide as the old panel's text
TIP_X = 135
STACK_TOP, PILL_H = 108, 13
GOLD, DIM, UP = (255, 236, 96), (213, 205, 213), (173, 239, 255)
INK = (74, 65, 82)
W = [OPEN_W]                # the open bar's width, for the content's right edge


def shot(path):
    return Image.open(ROOT / "out" / "shots" / path).convert("RGBA").resize((240, 160), Image.NEAREST)


def shape(top, row, w=BAR_W):
    yc = STACK_TOP + row * PILL_H + PILL_H // 2
    m = Image.new("L", (240, 160), 0)
    d = ImageDraw.Draw(m)
    d.rectangle((0, top, w - 1, 159), fill=255)
    if yc < top:
        d.polygon([(w - 30, top), (w - 1, top), (w - 1, top + 16), (TIP_X, yc)], fill=255)
    else:
        y0 = min(max(top, yc - 8), 159 - 16)
        d.polygon([(w - 1, y0), (w - 1, y0 + 16), (TIP_X, yc)], fill=255)
    return m


def base(capture, top, row, w=BAR_W):
    """The capture with the bar redrawn at `top`; the old bar's tail is wiped with the scene first."""
    im = shot(capture)
    sc = M.scene(M.FRAME_TOP)
    im.paste(sc.crop((BAR_W, 108, 136, 160)), (BAR_W, 108))
    M.framed(im, shape(top, row, w), [])
    return im


def category_icon(i):
    return Image.open(ROOT / "graphics/interface/category_icons.png").convert("RGBA").crop((0, i * 16, 16, i * 16 + 16))


def header(im, y, name, col, cat, tag=""):
    d = ImageDraw.Draw(im)
    fill = M.shade(col, 0.78)   # as an unchosen move button
    d.rounded_rectangle((4, y, W[0] - 6, y + 14), radius=2, fill=fill, outline=INK)
    d.line((5, y + 1, W[0] - 7, y + 1), fill=M.mix(fill, (255, 255, 255), 0.35))
    d.rectangle((5, y + 12, W[0] - 7, y + 13), fill=M.shade(fill, 0.65))
    text(im, 8, y, name, "normal", WHITE, M.shade(col, 0.4))
    ic = category_icon(cat)
    im.alpha_composite(ic, (W[0] - 6 - 17, y - 1))
    if tag:
        text(im, W[0] - 6 - 20 - text_width(tag, "narrower"), y + 2, tag, "narrower", (230, 230, 220), M.shade(col, 0.4))


def numbers(im, y, power, power_col, acc):
    x = text(im, 6, y, "Power", "small", GOLD, EM_SHADOW) + 3
    text(im, x, y, power, "small", power_col, EM_SHADOW)
    x = W[0] - 7 - text_width(acc, "small")
    text(im, x, y, acc, "small", WHITE, EM_SHADOW)
    text(im, x - 3 - text_width("Acc.", "small"), y, "Acc.", "small", GOLD, EM_SHADOW)


def damage_bar(im, x, y, w, hp, lo, hi):
    d = ImageDraw.Draw(im)
    d.rectangle((x, y, x + w - 1, y + 4), fill=INK)
    d.rectangle((x + 1, y + 1, x + w - 2, y + 3), fill=(64, 64, 76))
    inner = w - 2
    px = lambda f: x + 1 + round(inner * max(0.0, min(1.0, f)))
    left_hi, left_lo = hp - hi, hp - lo
    if left_hi > 0:
        d.rectangle((x + 1, y + 1, px(left_hi) - 1, y + 3), fill=(88, 208, 128))
    if left_lo > 0:
        d.rectangle((px(max(left_hi, 0)), y + 1, px(left_lo) - 1, y + 3), fill=(248, 208, 56))
    d.rectangle((px(max(left_lo, 0)), y + 1, px(hp) - 1, y + 3), fill=(232, 72, 56))


def target(im, y, name, hp, lo, hi, verdict):
    """A foe's row: name, its HP bar after the hit, the damage as a share of its HP, then the verdict at the right."""
    text(im, 6, y, name, "narrow", WHITE, EM_SHADOW)
    damage_bar(im, 46, y + 5, 22, hp, lo, hi)
    pct = f"{round(lo * 100)}–{round(hi * 100)}%"
    text(im, W[0] - 7 - text_width(pct, "narrow"), y, pct, "narrow", WHITE, EM_SHADOW)


def collapsed_lines(im, top, lines):
    for i, (s, fg) in enumerate(lines):
        text(im, 6, top + 5 + i * 16, s, "normal", fg, EM_SHADOW)


def l_hint(im, label):
    """The L prompt sits on the bar's top edge when it is open, so the panel can be closed with what opened it."""
    pass


def expanded_single_damage():
    top = 92
    im = base("ui_moves/m0.png", top, 0, OPEN_W)
    header(im, top + 6, "Electroweb", M.TYPE["electric"], 1)
    numbers(im, top + 23, "55 → 82", UP, "95")
    target(im, top + 36, "Skarmory", 1.0, 0.24, 0.29, "")
    text(im, 6, top + 48, "Super effective", "narrow", GOLD, EM_SHADOW)
    text(im, W[0] - 7 - text_width("5 hits", "narrow"), top + 48, "5 hits", "narrow", DIM, EM_SHADOW)
    return im


def expanded_single_status():
    top = 104
    im = base("ui_moves/m1.png", top, 1, OPEN_W)
    header(im, top + 6, "Double Team", M.TYPE["normal"], 2, "Self")
    numbers(im, top + 23, "--", WHITE, "--")
    y = top + 36
    x = text(im, 6, y, "Evasion", "narrower", WHITE, EM_SHADOW)
    x = text(im, 42, y, "×1", "narrower", WHITE, EM_SHADOW)
    x = text(im, x + 4, y, "→", "narrower", DIM, EM_SHADOW)
    text(im, x + 4, y, "×1.33", "narrower", UP, EM_SHADOW)
    return im


def collapsed(capture, row, lines):
    im = base(capture, M.FRAME_TOP, row)
    collapsed_lines(im, M.FRAME_TOP, lines)
    return im


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    pics = {
        "info_0_closed": collapsed("ui_moves/m0.png", 0, [("Special · 55", WHITE), ("Super effective", GOLD)]),
        "info_1_open": expanded_single_damage(),
        "info_2_closed_status": collapsed("ui_moves/m1.png", 1, [("Status", WHITE), ("Never misses", WHITE)]),
        "info_3_open_status": expanded_single_status(),
    }
    for k, im in pics.items():
        im.convert("RGB").save(OUT / f"{k}.png")
    print("wrote", OUT)


if __name__ == "__main__":
    main()

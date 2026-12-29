"""Goal 29 mock-ups: the command stack (Fight / Pokemon / Bag / Run) restyled in Emerald's own colours, after the
user found the red/green/yellow/blue pills too colourful for a Gen 3 game. Drawn over the battleui_mock.py scene.

    py jade/tools/battleui_cmd_mock.py   -> out/battleui_mock/cmd_<style>_<sel>.png
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from PIL import Image, ImageDraw

import battleui_mock as M

OUT = M.OUT
NAMES = ["Fight", "Pokémon", "Bag", "Run"]
H, SLANT, X0, TOP = 13, 3, 176, 108

# colours taken from the captures
CREAM, CREAM_SH, BOX_INK = (255, 255, 222), (222, 213, 180), (49, 74, 65)     # the HP boxes
TXT, TXT_SH = (65, 65, 65), (222, 213, 180)                                  # dark text on cream, as in the HP boxes
MENU_W, MENU_SH = (255, 255, 255), (213, 213, 205)                            # Emerald's menu window
DARK, RED, GREY, TEAL, TEAL_SH = M.EM_DARK, M.EM_RED, M.EM_GREY, M.EM_TEAL, M.EM_SHADOW
MUTED = [(184, 96, 80), (96, 152, 104), (192, 160, 80), (88, 128, 176)]      # Fight, Pokemon, Bag, Run, desaturated


def slant_rows(d, x, y, fn):
    for r in range(H):
        left = x + SLANT * (H - 1 - r) // (H - 1)
        fn(d, r, left, y + r)


def pill(im, x, y, fill, ink, hi, lo, rim=None, tab=None):
    d = ImageDraw.Draw(im)

    def row(d, r, left, yy):
        if r in (0, H - 1):
            d.line((left, yy, 239, yy), fill=ink)
            return
        c = hi if r == 1 else lo if r >= H - 3 else fill
        d.line((left + 1, yy, 239, yy), fill=c)
        d.point((left, yy), fill=ink)
        if tab:
            d.line((left + 1, yy, left + 4, yy), fill=tab)
        if rim:
            d.point((left + 1, yy), fill=rim)
    slant_rows(d, x, y, row)
    if rim:
        d.line((x + SLANT + 1, y + 1, 239, y + 1), fill=rim)
        d.line((x + 1, y + H - 2, 239, y + H - 2), fill=rim)


def arrow(im, x, y, col, sh):
    """Emerald's menu cursor: a small right-pointing triangle with a shadow."""
    d = ImageDraw.Draw(im)
    for i in range(4):
        d.line((x + i + 1, y + i + 1, x + i + 1, y + 7 - i + 1), fill=sh)
    for i in range(4):
        d.line((x + i, y + i, x + i, y + 7 - i), fill=col)


def stack_cream(sel, tabs=False):
    def draw(im, top):
        for i, name in enumerate(NAMES):
            y = TOP + i * H
            x = X0 - (6 if i == sel else 0)
            on = i == sel
            pill(im, x, y, CREAM, BOX_INK if not on else DARK, (255, 255, 255), CREAM_SH,
                 rim=RED if on else None, tab=MUTED[i] if tabs else None)
            tx = x + SLANT + (9 if tabs else 6)
            M.text(im, tx, y, name, "small", TXT, TXT_SH)
    return draw


def stack_teal(sel):
    def draw(im, top):
        for i, name in enumerate(NAMES):
            y = TOP + i * H
            x = X0 - (6 if i == sel else 0)
            on = i == sel
            fill = M.mix(TEAL, (255, 255, 255), 0.18) if on else TEAL
            pill(im, x, y, fill, DARK, M.mix(fill, (255, 255, 255), 0.35), M.shade(fill, 0.85), rim=RED if on else None)
            M.text(im, x + SLANT + 6, y, name, "small", (255, 255, 255), TEAL_SH)
    return draw


def stack_window(sel):
    """One Emerald menu window for all four, the cursor arrow beside the chosen one (no slide)."""
    def draw(im, top):
        d = ImageDraw.Draw(im)
        x0, y0 = 170, TOP - 2
        d.rectangle((x0, y0, 239, 159), fill=DARK)
        d.rectangle((x0 + 1, y0 + 1, 239, 159), fill=GREY)
        d.rectangle((x0 + 2, y0 + 2, 239, 159), fill=MENU_W)
        d.point((x0, y0), fill=im.getpixel((x0 - 1, y0)))   # a rounded corner as on Emerald's frames
        d.point((x0 + 1, y0 + 1), fill=DARK)
        for i, name in enumerate(NAMES):
            y = y0 + 3 + i * 12
            M.text(im, x0 + 14, y, name, "small", (98, 98, 98), MENU_SH)
            if i == sel:
                arrow(im, x0 + 5, y + 3, (98, 98, 98), MENU_SH)
    return draw


STYLES = {
    "A": lambda s: stack_window(s),
    "B": lambda s: stack_cream(s),
    "C": lambda s: stack_teal(s),
    "D": lambda s: stack_cream(s, tabs=True),
}


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    P = M.pieces()
    for k, f in STYLES.items():
        for sel in (0, 1):
            im = M.compose(P, f(sel), ["What will", "Pikachu do?"], M.CMD_BAR_W, hint="hint")
            im.convert("RGB").save(OUT / f"cmd_{k}_{sel}.png")
    M.compose(P, M.command_stack(0), ["What will", "Pikachu do?"], M.CMD_BAR_W, hint="hint").convert("RGB").save(OUT / "cmd_now_0.png")
    print("wrote", OUT)


if __name__ == "__main__":
    main()

"""Animated mock of the meteor run's Dragon Rush (T5b) at the chosen 96-tall ride, to agree the feel before the
screen is coded. Normal flight shows Rayquaza down to the end of its first band (the red-ringed segment under the
rider, sprite rows 0-63) with the rest cropped off the bottom. On a boost it switches to the rush frame, slides up
until all 96 rows are in view while shaking, holds, then eases back down. The same timings go into
src/jade_meteor_run.c. Writes work/run_anim.gif (2x, 60 fps frames shown at 30 fps). From the repo root:
py -I jade/art/drafts/space/run_anim.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

D = Path("jade/art/drafts/space")
H = 96
PLAIN_W = 48
FIRST_BAND_END = 64                    # first sprite row below the first band
Y_NORMAL = 160 - FIRST_BAND_END        # 96: rows 0-63 on screen
Y_RUSH = 160 - H                       # 64: the whole ride on screen
# frames (at 60 fps): rise, hold, ease back
RISE, HOLD, FALL = 10, 40, 24
SHAKE = [(-2, 0), (2, -1), (-1, 1), (1, 0), (-2, 1), (2, 0), (0, -1), (1, 1)]   # jitter table, cycles every 8 frames
ROCKS = [(32, 10, 28), (32, 3, 196), (16, 0, 92), (16, 1, 60), (32, 6, 8), (64, 2, 170), (16, 2, 140)]
SCROLL = 3                             # meteor fall, px per frame; doubled during the rush


def sprite(path, x0, w):
    im = Image.open(path)
    a = np.array(im)[:, x0:x0 + w]
    rgba = np.array(im.convert("RGBA"))[:, x0:x0 + w]
    rgba[a == 0, 3] = 0
    return Image.fromarray(rgba)


def put(scr, im, x, y):
    """Draw im at (x, y), clipped to the 240x160 screen."""
    top, bot = max(0, -y), min(im.size[1], 160 - y)
    if bot > top:
        scr.alpha_composite(im.crop((0, top, im.size[0], bot)), (x, y + top))


def ease_out(t):
    return 1 - (1 - t) ** 2


def ease_in_out(t):
    return t * t * (3 - 2 * t)


def timeline():
    """(y, rushing, shake) per frame: 30 frames of plain flight, the boost, 30 more."""
    out = [(Y_NORMAL, False, False)] * 30
    out += [(round(Y_NORMAL + (Y_RUSH - Y_NORMAL) * ease_out((i + 1) / RISE)), True, True) for i in range(RISE)]
    out += [(Y_RUSH, True, True)] * HOLD
    out += [(round(Y_RUSH + (Y_NORMAL - Y_RUSH) * ease_in_out((i + 1) / FALL)), i < FALL // 3, False)
            for i in range(FALL)]
    out += [(Y_NORMAL, False, False)] * 30
    return out


def main():
    bg = Image.open(D / "space_bg.png").convert("RGBA")
    sheet = Image.open(D / f"ride_back_{H}.png")
    plain = sprite(D / f"ride_back_{H}.png", 0, PLAIN_W)
    rush = sprite(D / f"ride_back_{H}.png", PLAIN_W, sheet.size[0] - PLAIN_W)
    rocks = [(sprite(D / f"meteors_{s}.png", i * s, s), x, (k * 53) % 200 - 40) for k, (s, i, x) in enumerate(ROCKS)]
    frames, fall = [], 0
    for f, (y, rushing, shaking) in enumerate(timeline()):
        fall += SCROLL * (2 if rushing else 1)
        scr = bg.copy()
        for im, x, y0 in rocks:
            ry = (y0 + fall) % 220 - 40
            put(scr, im, x, ry)
        ride = rush if rushing else plain
        dx, dy = SHAKE[f % len(SHAKE)] if shaking else (0, 0)
        x = (240 - ride.size[0]) // 2 + dx
        put(scr, ride, x, y + dy)
        d = ImageDraw.Draw(scr)
        d.text((4, 148), "DRAGON RUSH" if rushing else "", fill=(232, 248, 240, 255))
        if f % 2 == 0:
            frames.append(scr.convert("RGB").resize((480, 320), Image.NEAREST))
    out = D / "work" / "run_anim.gif"
    frames[0].save(out, save_all=True, append_images=frames[1:], duration=33, loop=0)
    print(out, len(frames), "frames")


if __name__ == "__main__":
    sys.exit(main())

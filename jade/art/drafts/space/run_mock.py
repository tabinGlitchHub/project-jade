"""Mock screens of the meteor run (T5b) to choose the ride's size: the cutscene backdrop, meteors, a sketch of the
progress bar, and the ride at each size in ride_back_<h>.png, plain (top row) and Dragon Rush (bottom row).
Writes work/run_mock.png (2x). Run ride_back.py and meteors.py first, then from the repo root:
py -I jade/art/drafts/space/run_mock.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

D = Path("jade/art/drafts/space")
SIZES = (64, 96, 128)
# meteors: (sheet size, frame, x, y)
ROCKS = [(64, 11, 150, -6), (32, 10, 28, 18), (32, 3, 196, 70), (16, 0, 92, 8), (16, 1, 60, 84), (32, 6, 8, 104),
         (64, 2, 186, 112)]


def sprite(path, x0, w):
    im = Image.open(path)
    a = np.array(im)[:, x0:x0 + w]
    rgba = np.array(im.convert("RGBA"))[:, x0:x0 + w]
    rgba[a == 0, 3] = 0
    return Image.fromarray(rgba)


def screen(h, rush):
    bg = Image.open(D / "space_bg.png").convert("RGBA")
    for size, i, x, y in ROCKS:
        bg.alpha_composite(sprite(D / f"meteors_{size}.png", i * size, size), (x, y)) if y >= 0 else \
            bg.alpha_composite(sprite(D / f"meteors_{size}.png", i * size, size).crop((0, -y, size, size)), (x, 0))
    sheet = Image.open(D / f"ride_back_{h}.png")
    pw = {64: 32, 96: 48, 128: 64}[h]
    ride = sprite(D / f"ride_back_{h}.png", pw if rush else 0, sheet.size[0] - pw if rush else pw)
    x = (240 - ride.size[0]) // 2
    y = 160 - ride.size[1] + (h // 8)          # the tail runs off the bottom edge
    bg.alpha_composite(ride, (x, y))
    d = ImageDraw.Draw(bg)
    d.rectangle((8, 6, 120, 11), fill=(16, 48, 56, 255), outline=(232, 248, 240, 255))
    d.rectangle((9, 7, 9 + (70 if not rush else 84), 10), fill=(72, 200, 152, 255))
    d.text((126, 3), f"{h} tall" + (" - DRAGON RUSH" if rush else ""), fill=(232, 248, 240, 255))
    return bg.convert("RGB")


def main():
    W, H = 240 * 2, 160 * 2
    out = Image.new("RGB", (len(SIZES) * (W + 12), 2 * (H + 12)), (40, 40, 40))
    for c, h in enumerate(SIZES):
        for r, rush in enumerate((False, True)):
            out.paste(screen(h, rush).resize((W, H), Image.NEAREST), (c * (W + 12), r * (H + 12)))
    out.save(D / "work" / "run_mock.png")
    print(D / "work" / "run_mock.png")


if __name__ == "__main__":
    sys.exit(main())

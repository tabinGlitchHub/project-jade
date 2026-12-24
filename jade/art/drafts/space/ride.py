"""The player riding Rayquaza in the space suit (Theta chapter art A7): two 64x64 frames, one 16-colour palette.

Vanilla's Rayquaza frames as drawn (graphics/object_events/pics/pokemon_old/): the climbing one (the 5th of
rayquaza_cutscene.png, flying up the screen) and the coiled one (rayquaza_still.png), with suited Brendan's
front sitting frame (brendan_suit_sitting.png frame 0, from suit.py) on it: on the neck below the head while it
climbs, on the coil beside the head while it rests. Placed by eye so Rayquaza's face stays clear (2026-12-24).
Rayquaza's palette leaves slots 1, 7 and 14 free; they take the suit's visor blue, dark grey and white, so the
frames need no second palette. Writes rayquaza_ride.png and work/ride_preview.png. Run suit.py first, then from
the repo root: py -I jade/art/drafts/space/ride.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
RAY = Path("graphics/object_events/pics/pokemon_old")
OUT = D / "rayquaza_ride.png"
PREVIEW = D / "work" / "ride_preview.png"
# suited Brendan's palette indices (vanilla Brendan's order)
T, S, s, d, K, n, N, m, M, W, g, G, r, R, w, k = range(16)
# -> Rayquaza's palette: 14 white, 5/6 its eye greys, 7 dark grey, 1 blue, 15 black, 2/3 its pale yellow-orange
TO_RAY = {w: 14, W: 5, n: 6, N: 7, G: 1, g: 1, m: 1, k: 15, K: 15, S: 2, s: 2, d: 3, M: 15, R: 12, r: 11}
FREE = {1: (72, 136, 216), 7: (106, 115, 148), 14: (255, 255, 255)}
PLACES = {"climb": (26, 24), "coiled": (40, 31)}   # rider's top-left in the 64x64 frame


def main():
    cut = Image.open(RAY / "rayquaza_cutscene.png")
    pal = cut.getpalette()[:48]
    for i, c in FREE.items():
        pal[i * 3:i * 3 + 3] = list(c)
    climb = np.array(cut)[:, 256:320]
    coiled = np.array(Image.open(RAY / "rayquaza_still.png"))
    sit = np.array(Image.open(D / "brendan_suit_sitting.png"))[:, 0:32]
    ys, xs = np.where(sit != T)
    rider = sit[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    rider = np.vectorize(lambda v: 0 if v == T else TO_RAY.get(int(v), int(v)))(rider)
    frames = []
    for base, name in ((climb, "climb"), (coiled, "coiled")):
        f = base.copy()
        x, y = PLACES[name]
        h, wd = rider.shape
        sub = f[y:y + h, x:x + wd]
        sub[rider != 0] = rider[rider != 0]
        frames.append(f)
    out = Image.fromarray(np.hstack(frames).astype(np.uint8), "P")
    out.putpalette(pal + [0] * (768 - 48))
    out.save(OUT)
    bg = Image.new("RGB", (128, 64), (16, 16, 40))
    a = np.array(out.convert("RGBA"))
    a[np.array(out) == 0, 3] = 0
    bg.paste(Image.fromarray(a), (0, 0), Image.fromarray(a))
    bg.resize((768, 384), Image.NEAREST).save(PREVIEW)
    print(OUT, PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

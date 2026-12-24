"""The Theta chapter's space backdrop (art A6/A19) from the user's AI image: 240x160, one 16-colour palette.

Source: src/space_ai.png (git-ignored), 1248x832: a 240x160 picture drawn at 5.2 screen pixels per cell. Kept as
drawn:
  1. each cell -> the median colour of its inside;
  2. the watermark (the grey four-pointed sparkle, bottom right) is removed: its cells take the sky 10 cells to the
     left (an even step, so the checkerboard dither stays in phase);
  3. the colours -> 16, snapped to the GBA's 5-bit steps: 11 for the sky (k-means over its colours, so the blues
     and purples of the nebula keep their weight) and 5 for the stars (started from the most distinct colours).
Writes space_bg.png (indexed, 16 colours, nothing transparent: it is a backdrop) and work/space_bg_preview.png
(AI | game, 4x). Run from the repo root: py -I jade/art/drafts/space/space_bg.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
SRC = D / "src" / "space_ai.png"
OUT = D / "space_bg.png"
PREVIEW = D / "work" / "space_bg_preview.png"
W, H = 240, 160
NCOL = 16
NSTAR = 5          # palette entries for the stars
STAR_LUM = 95      # brighter than any sky
# the watermark's cells (x0, x1, y0, y1), and how far left the patch is taken from
MARK = (208, 226, 128, 146)
PATCH_DX = -10


def lum(c):
    return 0.299 * c[..., 0] + 0.587 * c[..., 1] + 0.114 * c[..., 2]


def kmeans(px, k, it=60):
    cent = [px[np.argmin(px.sum(1))]]
    d = ((px - cent[0]) ** 2).sum(1)
    for _ in range(k - 1):
        cent.append(px[np.argmax(d)])
        d = np.minimum(d, ((px - cent[-1]) ** 2).sum(1))
    cent = np.array(cent, float)
    for _ in range(it):
        lab = np.argmin(((px[:, None, :] - cent[None]) ** 2).sum(2), 1)
        for j in range(k):
            if (lab == j).any():
                cent[j] = px[lab == j].mean(0)
    return cent


def kmeans_plain(px, k, it=60):
    """k-means started evenly over brightness: the big sky areas share the colours by how much of them there is."""
    order = np.argsort(lum(px))
    cent = px[order[np.linspace(0, len(px) - 1, k).astype(int)]].astype(float)
    for _ in range(it):
        lab = np.argmin(((px[:, None, :] - cent[None]) ** 2).sum(2), 1)
        for j in range(k):
            if (lab == j).any():
                cent[j] = px[lab == j].mean(0)
    return cent


def main():
    im = np.array(Image.open(SRC).convert("RGB")).astype(int)
    cs = im.shape[1] / W
    g = np.zeros((H, W, 3), int)
    for y in range(H):
        for x in range(W):
            y0, y1 = int(y * cs + 1.2), int((y + 1) * cs - 1.2)
            x0, x1 = int(x * cs + 1.2), int((x + 1) * cs - 1.2)
            g[y, x] = np.median(im[y0:y1, x0:x1].reshape(-1, 3), 0)
    # watermark: grey (low saturation), lighter than the sky around it
    x0, x1, y0, y1 = MARK
    box = g[y0:y1, x0:x1]
    sat = box.max(2) - box.min(2)
    mask = (lum(box) > 70) & (sat < 45)
    # grow by one cell: the soft edge of the sparkle
    grown = mask.copy()
    grown[1:] |= mask[:-1]
    grown[:-1] |= mask[1:]
    grown[:, 1:] |= mask[:, :-1]
    grown[:, :-1] |= mask[:, 1:]
    ys, xs = np.where(grown)
    for y, x in zip(ys + y0, xs + x0):
        g[y, x] = g[y, x + PATCH_DX]
    print(f"watermark: {int(grown.sum())} cells patched")
    # the sky gets most of the palette (its blues and purples), the stars the rest
    px = g.reshape(-1, 3).astype(float)
    star = lum(px) > STAR_LUM
    pal = np.vstack([kmeans_plain(px[~star], NCOL - NSTAR), kmeans(px[star], NSTAR)])
    pal = np.clip(np.round(pal / 8) * 8, 0, 248).astype(int)
    pal = pal[np.argsort(lum(pal))]
    idx = np.argmin(((g[:, :, None, :] - pal[None, None]) ** 2).sum(3), 2).astype(np.uint8)
    pim = Image.fromarray(idx, "P")
    pim.putpalette([int(v) for v in pal.flatten()] + [0] * (768 - 48))
    pim.save(OUT)
    tiles = {idx[y:y + 8, x:x + 8].tobytes() for y in range(0, H, 8) for x in range(0, W, 8)}
    print(f"{OUT}: {W}x{H}, {len(np.unique(idx))} colours, {len(tiles)} distinct 8x8 tiles of {W * H // 64}")
    for c in pal:
        print("   ", tuple(int(v) for v in c))
    ai = Image.open(SRC).convert("RGB").resize((W * 4, H * 4), Image.LANCZOS)
    sheet = Image.new("RGB", (W * 8 + 16, H * 4), (40, 40, 40))
    sheet.paste(ai, (0, 0))
    sheet.paste(pim.convert("RGB").resize((W * 4, H * 4), Image.NEAREST), (W * 4 + 16, 0))
    sheet.save(PREVIEW)
    print(PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

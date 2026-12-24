"""Brendan in the space suit (Theta chapter art A7/A17), drawn from vanilla's own frames.

Every frame of graphics/object_events/pics/people/brendan/walking.png (16x32) and surfing.png (32x32, the sitting
poses: riding Rayquaza, floating) gets:
  * a helmet: a round white dome over the head (black outline, grey shading), and on front and side frames a blue
    visor with his face showing through and a glint at its top corner; the back frames show the plain dome;
  * the suit: the red shirt -> white, the dark clothes -> mid grey, the hands -> grey gloves, the black legs ->
    dark grey inside their black outline, the green straps -> the visor blue (the suit's air pack).
The palette is vanilla Brendan's with the navy and green slots reused for the suit greys and the visor blues, so it
matches the SPACE SUIT bag icon (white suit, blue visor). Writes brendan_suit_walking.png, brendan_suit_sitting.png
and work/suit_preview.png. Run from the repo root: py -I jade/art/drafts/space/suit.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
SRC = Path("graphics/object_events/pics/people/brendan")
PREVIEW = D / "work" / "suit_preview.png"

# Vanilla Brendan's palette indices
T, S, s, d, K, n, N, m, M, W, g, G, r, R, w, k = range(16)
SUIT_PAL = {
    n: (164, 172, 197),   # suit mid grey (was the cap's navy outline)
    N: (106, 115, 148),   # suit dark grey
    m: (32, 72, 152),     # visor rim, dark blue
    g: (152, 208, 248),   # visor glint, light blue
    G: (72, 136, 216),    # visor blue
}
FACE = {S, s, d, K, M}
HAT = {n, w, W}


def helmet(f: np.ndarray, facing: str) -> np.ndarray:
    """Draws the helmet over the head of one frame (indices)."""
    H, Wd = f.shape
    op = np.argwhere(f != T)
    top = op[:, 0].min()
    hat = np.argwhere(np.isin(f[top:top + 6], list(HAT)))
    cx = (hat[:, 1].min() + hat[:, 1].max()) / 2 + (0.5 if facing != "left" else 0)
    cy = top + 6.5
    rx, ry = 6.6, 6.4
    out = f.copy()
    yy, xx = np.mgrid[0:H, 0:Wd]
    inside = ((xx - cx + 0.5) / rx) ** 2 + ((yy - cy + 0.5) / ry) ** 2 <= 1.0
    edge = inside & ~(np.roll(inside, 1, 0) & np.roll(inside, -1, 0) & np.roll(inside, 1, 1) & np.roll(inside, -1, 1))
    # dome: white, light grey to the lower right, mid grey along the bottom
    for y, x in np.argwhere(inside):
        u, v = (x - cx + 0.5) / rx, (y - cy + 0.5) / ry
        out[y, x] = w if u + v < 0.55 else (W if v < 0.75 else n)
    if facing in ("down", "left"):
        vx = cx - (1.5 if facing == "left" else 0)
        vis = ((xx - vx + 0.5) / 4.8) ** 2 + ((yy - (cy + 2.0) + 0.5) / 3.9) ** 2 <= 1.0
        vis &= inside & ~edge
        vedge = vis & ~(np.roll(vis, 1, 0) & np.roll(vis, -1, 0) & np.roll(vis, 1, 1) & np.roll(vis, -1, 1))
        for y, x in np.argwhere(vis):
            out[y, x] = f[y, x] if f[y, x] in FACE else G
        for y, x in np.argwhere(vedge):
            if out[y, x] not in FACE or f[y, x] == K:
                out[y, x] = m
        tl = np.argwhere(vis & ~vedge)
        if len(tl):
            y0, x0 = tl[np.lexsort((tl[:, 1], tl[:, 0]))][0]
            for y, x in ((y0, x0), (y0, x0 + 1), (y0 + 1, x0)):
                if vis[y, x] and not vedge[y, x]:
                    out[y, x] = g
    out[edge] = k
    return out, inside


def suit(f: np.ndarray, helm: np.ndarray) -> np.ndarray:
    """Recolours everything outside the helmet: the arms beside the head too."""
    out = f.copy()
    H, Wd = f.shape
    fig = f != T
    for y in range(H):
        for x in range(Wd):
            v = f[y, x]
            if v == T or helm[y, x]:
                continue
            edge = any(not (0 <= y + a < H and 0 <= x + b < Wd) or not fig[y + a, x + b]
                       for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            out[y, x] = {r: w, R: W, M: n, m: N, S: W, s: W, d: n, K: k, W: w, w: w, n: N, N: N,
                         g: g, G: G}.get(v, v)
            if v == k and not edge:
                out[y, x] = N
    return out


def convert(path: Path, fw: int, facings: list[str]) -> Image.Image:
    im = Image.open(path)
    a = np.array(im)
    frames = []
    for i, face in enumerate(facings):
        f = a[:, i * fw:(i + 1) * fw]
        if face == "right":      # vanilla flips the left frames; keep the source frame as drawn
            face = "left"
        h, helm = helmet(f, face)
        frames.append(suit(h, helm))
    out = Image.fromarray(np.hstack(frames).astype(np.uint8), "P")
    pal = im.getpalette()[:48]
    for i, c in SUIT_PAL.items():
        pal[i * 3:i * 3 + 3] = list(c)
    out.putpalette(pal + [0] * (768 - 48))
    return out


def main():
    # walking.png: down, up, left, then two walking frames each
    walk = convert(SRC / "walking.png", 16, ["down", "up", "left", "down", "down", "up", "up", "left", "left"])
    walk.save(D / "brendan_suit_walking.png")
    # surfing.png (sitting): down, down (arms out), up, up (arms out), left, right
    sit = convert(SRC / "surfing.png", 32, ["down", "down", "up", "up", "left", "right"])
    sit.save(D / "brendan_suit_sitting.png")
    rows = [Image.open(SRC / "walking.png"), walk, Image.open(SRC / "surfing.png"), sit]
    Wd = max(r.size[0] for r in rows) * 6
    sheet = Image.new("RGB", (Wd, sum(r.size[1] * 6 + 8 for r in rows)), (16, 16, 40))
    y = 0
    for r in rows:
        sheet.paste(r.convert("RGB").resize((r.size[0] * 6, r.size[1] * 6), Image.NEAREST), (0, y))
        y += r.size[1] * 6 + 8
    sheet.save(PREVIEW)
    print(D / "brendan_suit_walking.png", D / "brendan_suit_sitting.png", PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

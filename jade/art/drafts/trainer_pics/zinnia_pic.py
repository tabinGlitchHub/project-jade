"""Zinnia's battle front pic (Theta chapter art A2) from the user's AI image: 64x64, 15 colours + transparent.

Source: src/zinnia_ai_lowres.png (git-ignored), the user's second, lower-resolution image (2026-12-24): 1024x1024 on
a white background, drawn on an 80x80 grid (12.8 screen pixels per cell). The art is kept as drawn:
  1. each cell -> the median colour of its inside (ignores the AI's noise and soft edges);
  2. background = the white cells connected to the border (white inside the figure stays: the scarf);
  3. the figure's colours -> 15 clusters (k-means started from the most distinct colours, so the red hair tie and
     the cream scarf keep their own), snapped to the GBA's 5-bit steps (multiples of 8);
  4. the figure is 43x69 cells, taller than a 64x64 pic allows (vanilla figures are at most 61 tall), so whole
     rows and columns are dropped, each time the one most like its neighbour (long runs of cloak, legs and boots),
     never inside the face, until it is 61 tall and keeps its proportions; every other pixel stays as drawn;
  5. cleanup: a lone pixel whose 4 neighbours agree takes their colour (not eyes, mouth, outline, hair tie);
     the silhouette edge becomes the outline colour;
  6. placed like a vanilla pic: feet on row 62, centred.
Writes zinnia.png (indexed, index 0 = transparent) and work/zinnia_preview_8x.png (AI | native 1:1 | game pic |
game pic on the battle box colour). The first version, from the 512px image (2x2 majority), is kept as
work/zinnia_v1.png and work/zinnia_pic_v1.py. Run from the repo root: py -I jade/art/drafts/trainer_pics/zinnia_pic.py
"""
import sys
from collections import deque
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/trainer_pics")
SRC = D / "src" / "zinnia_ai_lowres.png"
OUT = D / "zinnia.png"
PREVIEW = D / "work" / "zinnia_preview_8x.png"   # shows the AI image: stays local (git-ignored)
BG = (115, 197, 164)   # index 0, transparent in game (same as the other pics)
NCOL = 15
GRID = 80
TARGET_H = 61


def lum(c):
    return 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]


def sample(img: np.ndarray) -> np.ndarray:
    cs = img.shape[0] / GRID
    g = np.zeros((GRID, GRID, 3), int)
    for y in range(GRID):
        for x in range(GRID):
            y0, y1 = int(y * cs + 3), int((y + 1) * cs - 3)
            x0, x1 = int(x * cs + 3), int((x + 1) * cs - 3)
            g[y, x] = np.median(img[y0:y1, x0:x1].reshape(-1, 3), 0)
    return g


def background(g: np.ndarray) -> np.ndarray:
    white = (g.min(2) > 225) & ((g.max(2) - g.min(2)) < 25)
    bg = np.zeros(white.shape, bool)
    q = deque((y, x) for y in range(GRID) for x in (0, GRID - 1) if white[y, x])
    for y, x in q:
        bg[y, x] = True
    while q:
        y, x = q.popleft()
        for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            Y, X = y + a, x + b
            if 0 <= Y < GRID and 0 <= X < GRID and not bg[Y, X] and white[Y, X]:
                bg[Y, X] = True
                q.append((Y, X))
    return bg


def kmeans(px: np.ndarray, k: int, it: int = 60) -> np.ndarray:
    w = np.array([0.30, 0.59, 0.11]) ** 0.5
    pw = px * w
    cent = [pw[np.argmin(pw.sum(1))]]
    d = ((pw - cent[0]) ** 2).sum(1)
    for _ in range(k - 1):
        cent.append(pw[np.argmax(d)])
        d = np.minimum(d, ((pw - cent[-1]) ** 2).sum(1))
    cent = np.array(cent, float)
    for _ in range(it):
        lab = np.argmin(((pw[:, None, :] - cent[None]) ** 2).sum(2), 1)
        for j in range(k):
            if (lab == j).any():
                cent[j] = pw[lab == j].mean(0)
    return cent / w


def shrink(idx: np.ndarray, n: int, axis: int, protect: tuple[int, int]) -> np.ndarray:
    """Drop n rows (axis 0) or columns (axis 1), each time the one that differs least from a neighbour."""
    a = idx if axis == 0 else idx.T
    keep = list(range(a.shape[0]))
    for _ in range(n):
        best = None
        for i in range(1, len(keep) - 1):
            r = keep[i]
            if protect[0] <= r <= protect[1]:
                continue
            cost = min((a[r] != a[keep[i - 1]]).sum(), (a[r] != a[keep[i + 1]]).sum())
            if best is None or cost < best[0]:
                best = (cost, i)
        keep.pop(best[1])
    out = a[keep]
    return out if axis == 0 else out.T


def main():
    img = np.array(Image.open(SRC).convert("RGB")).astype(int)
    g = sample(img)
    fg = ~background(g)
    ys, xs = np.where(fg)
    g, fg = g[ys.min():ys.max() + 1, xs.min():xs.max() + 1], fg[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    pal = kmeans(g[fg].astype(float), NCOL)
    pal = np.clip(np.round(pal / 8) * 8, 0, 248).astype(int)
    outline = int(np.argmin([lum(c) for c in pal]))
    idx = np.argmin(((g[:, :, None, :] - pal[None, None]) ** 2).sum(3), 2)
    idx[~fg] = -1
    native = idx.copy()
    h, w = idx.shape
    # the face: the skin rows of the top third (eyes, mouth), never dropped
    skin = [j for j, c in enumerate(pal) if c[0] > 200 and c[0] - c[2] > 50]
    face_rows = [y for y in range(h // 3) if np.isin(idx[y], skin).sum() >= 3]
    face = (min(face_rows) - 1, max(face_rows) + 1) if face_rows else (-1, -1)
    face_cols = [x for x in range(w) if np.isin(idx[max(0, face[0]):face[1] + 1, x], skin).any()]
    fcols = (min(face_cols) - 1, max(face_cols) + 1) if face_cols else (-1, -1)
    drop_h = max(0, h - TARGET_H)
    idx = shrink(idx, drop_h, 0, face)
    drop_w = round(w * drop_h / h)
    idx = shrink(idx, drop_w, 1, fcols)
    # cleanup: a lone pixel whose 4 neighbours agree takes their colour (not eyes, mouth, outline, hair tie)
    H, W = idx.shape
    new = idx.copy()
    for y in range(1, H - 1):
        for x in range(1, W - 1):
            if idx[y, x] < 0:
                continue
            c0 = pal[idx[y, x]]
            if lum(c0) < 70 or max(c0) - min(c0) > 90:
                continue
            nb = [idx[y - 1, x], idx[y + 1, x], idx[y, x - 1], idx[y, x + 1]]
            if idx[y, x] not in nb and nb.count(nb[0]) == 4 and nb[0] >= 0:
                new[y, x] = nb[0]
    idx = new
    # silhouette edge -> outline
    fig = idx >= 0
    for y in range(H):
        for x in range(W):
            if fig[y, x] and lum(pal[idx[y, x]]) > 90 and any(
                    not (0 <= y + a < H and 0 <= x + b < W) or not fig[y + a, x + b]
                    for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                idx[y, x] = outline
    # place: feet on row 62, centred
    placed = np.full((64, 64), -1)
    dy, dx = 62 - (H - 1), (64 - W) // 2
    placed[dy:dy + H, dx:dx + W] = idx
    used = sorted(set(placed[placed >= 0].tolist()), key=lambda j: (j != outline, lum(pal[j])))
    remap = {j: i + 1 for i, j in enumerate(used)}
    out = np.zeros((64, 64), np.uint8)
    for j, i in remap.items():
        out[placed == j] = i
    flat = list(BG) + [v for j in used for v in pal[j]]
    flat += [0] * (768 - len(flat))
    pim = Image.fromarray(out, "P")
    pim.putpalette(flat)
    pim.save(OUT)
    print(f"{OUT}: {len(used)} colours + transparent; native {w}x{h}, dropped {drop_h} rows and {drop_w} "
          f"columns (face rows {face}, cols {fcols} kept) -> {W}x{H} at x {dx}-{dx + W - 1}, y {dy}-62")

    def render(ix, size):
        a = np.zeros(ix.shape + (3,), np.uint8)
        a[:] = (248, 248, 248)
        for j, c in enumerate(pal):
            a[ix == j] = c
        return Image.fromarray(a).resize(size, Image.NEAREST)

    ai = Image.open(SRC).convert("RGB").resize((512, 512), Image.LANCZOS)
    nat = Image.new("RGB", (80, 80), (248, 248, 248))
    nat.paste(render(native, (native.shape[1], native.shape[0])),
              ((80 - native.shape[1]) // 2, 80 - native.shape[0] - 1))
    game = pim.convert("RGB").resize((512, 512), Image.NEAREST)
    a = np.array(pim.convert("RGB"))
    a[out == 0] = (248, 248, 248)
    sheet = Image.new("RGB", (512 * 4 + 48, 512), (40, 40, 40))
    sheet.paste(ai, (0, 0))
    sheet.paste(nat.resize((512, 512), Image.NEAREST), (512 + 16, 0))
    sheet.paste(game, (1024 + 32, 0))
    sheet.paste(Image.fromarray(a).resize((512, 512), Image.NEAREST), (1536 + 48, 0))
    sheet.save(PREVIEW)
    print(PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

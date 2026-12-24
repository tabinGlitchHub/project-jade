"""The Theta chapter's meteors (art A8/A18) from the user's AI sheet: 16x16, 32x32 and 64x64 sprite frames, one palette.

Source: src/meteors_ai.png (git-ignored), 1024x1024: 28 rocks on a grey background, drawn on a 4-pixel grid
(256x256 cells). Kept as drawn, one game pixel per cell:
  1. each cell -> the median of its inside (the sheet is soft and noisy, like a JPEG);
  2. the rocks: dark outline cells, thickened by 2, every shape they close filled, thinned back by 2 (closes the
     outline's gaps without eating into the rock); anything not inside a rock is transparent;
  3. the watermark (the four-pointed sparkle on the last rock) is removed: its pale cells are filled from the
     outside in with the median of their rock neighbours;
  4. all rocks share one palette: transparent + 15 (k-means over the rock colours, so the grey and brown ramps
     share it by how much of each there is), snapped to the GBA's 5-bit steps;
  5. cleanup: a lone pixel whose 4 neighbours agree takes their colour; the silhouette edge is the outline colour;
  6. each rock goes in the smallest of 16, 32 or 64 that holds it, centred; a rock one cell too big for 32 loses
     its most repetitive row/column instead of moving up to 64.
Writes meteors_16.png, meteors_32.png, meteors_64.png (one row of frames each, indexed, index 0 transparent, the
same palette) and work/meteors_preview.png. Order: the sheet's reading order. Run from the repo root:
py -I jade/art/drafts/space/meteors.py
"""
import sys
from collections import Counter, deque
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
SRC = D / "src" / "meteors_ai.png"
PREVIEW = D / "work" / "meteors_preview.png"
N = 256
CELL = 4
WALL = 65          # darker than this: outline
CLOSE = 2
BG = (115, 197, 164)
NCOL = 15
MARK = (219, 233, 217, 233)   # x0, x1, y0, y1 cells around the watermark
SIZES = (16, 32, 64)


def lum(c):
    c = np.asarray(c, float)
    return 0.299 * c[..., 0] + 0.587 * c[..., 1] + 0.114 * c[..., 2]


def dil(m, r):
    o = m.copy()
    for a in range(-r, r + 1):
        for b in range(-r, r + 1):
            o |= np.roll(np.roll(m, a, 0), b, 1)
    return o


def flood_from_border(block):
    out = np.zeros(block.shape, bool)
    q = deque()
    for i in range(N):
        for p in ((0, i), (N - 1, i), (i, 0), (i, N - 1)):
            if not block[p] and not out[p]:
                out[p] = True
                q.append(p)
    while q:
        y, x = q.popleft()
        for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            Y, X = y + a, x + b
            if 0 <= Y < N and 0 <= X < N and not out[Y, X] and not block[Y, X]:
                out[Y, X] = True
                q.append((Y, X))
    return out


def components(m):
    lab = np.zeros(m.shape, int)
    out = []
    for y in range(N):
        for x in range(N):
            if m[y, x] and not lab[y, x]:
                n = len(out) + 1
                q = deque([(y, x)])
                lab[y, x] = n
                pts = []
                while q:
                    a, b = q.popleft()
                    pts.append((a, b))
                    for c, d in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        Y, X = a + c, b + d
                        if 0 <= Y < N and 0 <= X < N and m[Y, X] and not lab[Y, X]:
                            lab[Y, X] = n
                            q.append((Y, X))
                out.append(pts)
    return lab, out


def kmeans(px, k, it=60):
    order = np.argsort(lum(px))
    cent = px[order[np.linspace(0, len(px) - 1, k).astype(int)]].astype(float)
    for _ in range(it):
        lab = np.argmin(((px[:, None, :] - cent[None]) ** 2).sum(2), 1)
        for j in range(k):
            if (lab == j).any():
                cent[j] = px[lab == j].mean(0)
    return cent


def drop_one(a: np.ndarray, axis: int) -> np.ndarray:
    """Drop the row (axis 0) or column (axis 1) most like its neighbour."""
    t = a if axis == 0 else a.T
    best = min(range(1, t.shape[0] - 1), key=lambda i: min((t[i] != t[i - 1]).sum(), (t[i] != t[i + 1]).sum()))
    t = np.delete(t, best, 0)
    return t if axis == 0 else t.T


def main():
    im = np.array(Image.open(SRC).convert("RGB")).astype(int)
    g = np.zeros((N, N, 3), int)
    for y in range(N):
        for x in range(N):
            g[y, x] = np.median(im[y * CELL + 1:y * CELL + 3, x * CELL + 1:x * CELL + 3].reshape(-1, 3), 0)
    wall = lum(g) < WALL
    rock = ~dil(~(~flood_from_border(dil(wall, CLOSE))), CLOSE)
    # watermark: pale, greyish cells inside the rock near MARK; filled from the outside in
    x0, x1, y0, y1 = MARK
    box = g[y0:y1, x0:x1]
    pale = (lum(box) > 125) & ((box.max(2) - box.min(2)) < 45)
    mask = np.zeros((N, N), bool)
    mask[y0:y1, x0:x1] = pale & rock[y0:y1, x0:x1]
    mask = dil(mask, 1) & rock
    print(f"watermark: {int(mask.sum())} cells filled")
    todo = mask.copy()
    while todo.any():
        nxt = todo.copy()
        for y, x in zip(*np.where(todo)):
            nb = [g[y + a, x + b] for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (-1, -1), (1, -1), (-1, 1))
                  if rock[y + a, x + b] and not todo[y + a, x + b]]
            if len(nb) >= 3:
                g[y, x] = np.median(nb, 0)
                nxt[y, x] = False
        if (nxt == todo).all():
            break
        todo = nxt
    lab, comps = components(rock)
    comps = [p for p in comps if len(p) > 30]
    # reading order: rows of the sheet (by top, in bands), then left to right
    comps.sort(key=lambda p: (min(q[0] for q in p) // 24, min(q[1] for q in p)))
    pal = kmeans(g[rock].astype(float), NCOL)
    pal = np.clip(np.round(pal / 8) * 8, 0, 248).astype(int)
    pal = pal[np.argsort(lum(pal))]
    outline = 0
    idx_all = np.argmin(((g[:, :, None, :] - pal[None, None]) ** 2).sum(3), 2)
    frames = {s: [] for s in SIZES}
    for pts in comps:
        ys = [p[0] for p in pts]
        xs = [p[1] for p in pts]
        ya, yb, xa, xb = min(ys), max(ys) + 1, min(xs), max(xs) + 1
        sub = idx_all[ya:yb, xa:xb].copy()
        own = lab[ya:yb, xa:xb] == lab[pts[0]]
        sub[~own] = -1
        # cleanup
        H, W = sub.shape
        new = sub.copy()
        for y in range(1, H - 1):
            for x in range(1, W - 1):
                if sub[y, x] >= 0 and sub[y, x] != outline:
                    nb = [sub[y - 1, x], sub[y + 1, x], sub[y, x - 1], sub[y, x + 1]]
                    if sub[y, x] not in nb and nb.count(nb[0]) == 4 and nb[0] >= 0:
                        new[y, x] = nb[0]
        sub = new
        fig = sub >= 0
        for y in range(H):
            for x in range(W):
                if fig[y, x] and any(not (0 <= y + a < H and 0 <= x + b < W) or not fig[y + a, x + b]
                                     for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                    sub[y, x] = outline
        size = next(s for s in SIZES if max(H, W) <= s or (s == 32 and max(H, W) == 33))
        while sub.shape[0] > size:
            sub = drop_one(sub, 0)
        while sub.shape[1] > size:
            sub = drop_one(sub, 1)
        H, W = sub.shape
        f = np.full((size, size), -1)
        f[(size - H) // 2:(size - H) // 2 + H, (size - W) // 2:(size - W) // 2 + W] = sub
        frames[size].append(f)
    flat = list(BG) + [int(v) for c in pal for v in c]
    flat += [0] * (768 - len(flat))
    sheets = []
    for s in SIZES:
        fr = frames[s]
        strip = np.zeros((s, s * len(fr)), np.uint8)
        for i, f in enumerate(fr):
            strip[:, i * s:(i + 1) * s] = np.where(f >= 0, f + 1, 0)
        p = Image.fromarray(strip, "P")
        p.putpalette(flat)
        p.save(D / f"meteors_{s}.png")
        sheets.append(p)
        print(f"meteors_{s}.png: {len(fr)} frames of {s}x{s}")
    print("palette:", [tuple(int(v) for v in c) for c in pal])
    # preview: AI sheet | the frames on a space colour, 4x
    ai = Image.open(SRC).convert("RGB").resize((512, 512), Image.LANCZOS)
    rows = [s.convert("RGBA") for s in sheets]
    width = max(r.size[0] for r in rows) * 3
    canvas = Image.new("RGB", (width, sum(r.size[1] * 3 + 12 for r in rows)), (16, 16, 40))
    y = 0
    for r, sh in zip(rows, sheets):
        a = np.array(r)
        a[np.array(sh) == 0, 3] = 0
        canvas.paste(Image.fromarray(a).resize((r.size[0] * 3, r.size[1] * 3), Image.NEAREST), (0, y),
                     Image.fromarray(a).resize((r.size[0] * 3, r.size[1] * 3), Image.NEAREST))
        y += r.size[1] * 3 + 12
    out = Image.new("RGB", (512 + 16 + canvas.size[0], max(512, canvas.size[1])), (40, 40, 40))
    out.paste(ai, (0, 0))
    out.paste(canvas, (528, 0))
    out.save(PREVIEW)
    print(PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

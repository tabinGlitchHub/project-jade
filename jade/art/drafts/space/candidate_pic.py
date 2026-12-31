"""The space simulation chamber's candidates in battle (user, 2026-12-31): the user's floating astronaut
(src/candidate_source.png, git-ignored: 1024x1024 AI pixel art on white), made into a GBA trainer front pic: 64x64, 15 colours and
transparency. The white background is removed by a flood fill from the edges; the art is taken back to its own pixels
(4x4 cells), a 15-colour palette is drawn from it, and it is scaled to the whole 64 px height with exact-area colour
shares per output pixel: contrasting details (lines, visor, reds, the ball's band and button) keep their pixel, the rest
takes the footprint's average. The sampling grid's sub-pixel offset is the one that matches the art best. Then the
figure's edge is closed with the outline.

Writes candidate_front.png (64x64) and candidate_pic_preview.png (source and result, x6).
Run from the repo root: python -I jade/art/drafts/space/candidate_pic.py
"""
from collections import deque
from pathlib import Path

from PIL import Image

D = Path("jade/art/drafts/space")
SRC = D / "src" / "candidate_source.png"  # the user's AI art, git-ignored like the other space sources
SIZE = 64
TRANSPARENT = (115, 197, 164)


def remove_background(im):
    """Flood fill near-white from the borders; returns an RGBA image."""
    w, h = im.size
    px = im.load()
    bg = [[False] * w for _ in range(h)]
    q = deque()
    for x in range(w):
        q.append((x, 0)); q.append((x, h - 1))
    for y in range(h):
        q.append((0, y)); q.append((w - 1, y))
    while q:
        x, y = q.popleft()
        if not (0 <= x < w and 0 <= y < h) or bg[y][x]:
            continue
        r, g, b = px[x, y][:3]
        if min(r, g, b) < 236:
            continue
        bg[y][x] = True
        q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    out = im.convert("RGBA")
    opx = out.load()
    for y in range(h):
        for x in range(w):
            if bg[y][x]:
                opx[x, y] = (0, 0, 0, 0)
    return out


FIT = 64            # the whole 64 px height (user, 2026-12-31: the first pass lost too much detail)
CELL = 4            # the source's art pixels are about 4 screen pixels (colour runs come in 4s)


def kmeans(px, k, seeds, it=30):
    import numpy as np
    rng = np.random.default_rng(1)
    cent = np.vstack([np.array(seeds, float), px[rng.choice(len(px), k - len(seeds), replace=False)]])
    for _ in range(it):
        lab = np.argmin(((px[:, None, :] - cent[None]) ** 2).sum(2), 1)
        for j in range(len(seeds), k):           # the seeded colours stay put
            if (lab == j).any():
                cent[j] = px[lab == j].mean(0)
    return cent


def main():
    import numpy as np
    src = Image.open(SRC).convert("RGB")
    rgba = remove_background(src)
    fig = rgba.crop(rgba.getbbox())
    a = np.array(fig).astype(float)
    # 1. back to the art's own pixels: the median of each 4x4 cell (alpha: opaque if most of the cell is)
    nh, nw = a.shape[0] // CELL, a.shape[1] // CELL
    cells = a[:nh * CELL, :nw * CELL].reshape(nh, CELL, nw, CELL, 4).transpose(0, 2, 1, 3, 4).reshape(nh, nw, CELL * CELL, 4)
    native = np.median(cells[..., :3], axis=2)
    nalpha = (cells[..., 3] > 128).mean(2) > 0.5
    # 2. the palette from the art itself, with the colours that carry the detail kept: outline, visor, reds, white
    seeds = [(44, 50, 70), (24, 26, 40), (226, 60, 60), (150, 36, 46), (250, 250, 250)]
    px = native[nalpha]
    pal = kmeans(px, 15, seeds)
    pal = np.clip(np.round(pal / 8) * 8, 0, 248)
    lab = np.argmin(((native[..., None, :] - pal[None, None]) ** 2).sum(3), 2)
    lab[~nalpha] = -1
    # 3. down to 64 px tall. Each output pixel covers about 2.5 x 2.5 art pixels; the share of every palette colour
    #    in it is measured by exact (fractional) area. A colour that covers a good part of the pixel and stands out
    #    from what is around it wins it (dark lines, the visor, the reds, the ball's band and button, white
    #    highlights); elsewhere the footprint's average colour is used, which keeps the soft shading. The sampling
    #    grid is shifted by the sub-pixel offset that reproduces the art best.
    scale = FIT / max(nh, nw)
    th, tw = round(nh * scale), round(nw * scale)
    K = len(pal)
    onehot = np.zeros((nh, nw, K))
    for k in range(K):
        onehot[..., k] = lab == k
    def weights(n_out, n_in, off):
        w = np.zeros((n_out, n_in))
        for o in range(n_out):
            a0, a1 = o / scale + off, (o + 1) / scale + off
            for i in range(max(0, int(a0)), min(n_in, int(np.ceil(a1)))):
                w[o, i] = max(0.0, min(a1, i + 1) - max(a0, i))
        return w
    def render(offy, offx):
        wy, wx = weights(th, nh, offy), weights(tw, nw, offx)
        area = np.einsum("yi,xj->yx", wy, wx)
        cov = np.einsum("yi,ij,xj->yx", wy, nalpha.astype(float), wx) / np.maximum(area, 1e-9)
        share = np.einsum("yi,ijk,xj->yxk", wy, onehot, wx)
        share /= np.maximum(share.sum(2, keepdims=True), 1e-9)
        mean = np.einsum("yi,ijc,xj->yxc", wy, native * nalpha[..., None], wx)
        mean /= np.maximum(np.einsum("yi,ij,xj->yx", wy, nalpha.astype(float), wx), 1e-9)[..., None]
        # the surroundings: the 3x3 output neighbourhood's average colour
        pad = np.pad(mean * (cov[..., None] > 0), ((1, 1), (1, 1), (0, 0)))
        cnt = np.pad((cov > 0).astype(float), 1)
        ring = sum(pad[1 + dy:1 + dy + th, 1 + dx:1 + dx + tw] for dy in (-1, 0, 1) for dx in (-1, 0, 1))
        rc = sum(cnt[1 + dy:1 + dy + th, 1 + dx:1 + dx + tw] for dy in (-1, 0, 1) for dx in (-1, 0, 1))
        ring /= np.maximum(rc, 1)[..., None]
        out = np.full((th, tw), -1)
        for y in range(th):
            for x in range(tw):
                if cov[y, x] < 0.5:
                    continue
                sh = share[y, x]
                if sh[2] + sh[3] >= 0.34:                       # red
                    out[y, x] = 2 if sh[2] >= sh[3] else 3
                    continue
                best, bscore = -1, 0.0
                for k in np.nonzero(sh >= 0.28)[0]:
                    d = np.sqrt(((pal[k] - ring[y, x]) ** 2).sum())
                    if k in (0, 1):                             # outline and visor: the lines
                        d += 60
                    if d >= 70 and sh[k] * d > bscore:
                        best, bscore = k, sh[k] * d
                if best < 0:
                    best = int(np.argmin(((pal - mean[y, x]) ** 2).sum(1)))
                out[y, x] = best
        # error of the result against the art, at the art's resolution
        up = np.where(out[..., None] >= 0, pal[np.maximum(out, 0)], 0)
        back = np.einsum("yi,yxc,xj->ijc", wy, up, wx) / np.maximum(np.einsum("yi,xj->ij", wy, wx), 1e-9)[..., None]
        err = (((back - native) ** 2).sum(2) * nalpha).sum()
        return out, err
    best = None
    for offy in np.arange(0, 1 / scale, 0.5):
        for offx in np.arange(0, 1 / scale, 0.5):
            o, e = render(offy, offx)
            if best is None or e < best[1]:
                best = (o, e, offy, offx)
    small = best[0]
    print(f"grid offset {best[2]:.1f},{best[3]:.1f}")
    out = np.zeros((SIZE, SIZE), np.uint8)
    ox, oy = (SIZE - tw) // 2, SIZE - th
    out[oy:oy + th, ox:ox + tw] = small + 1
    edge = np.zeros_like(out, bool)
    for y in range(SIZE):
        for x in range(SIZE):
            if out[y, x] and any(not (0 <= y + dy < SIZE and 0 <= x + dx < SIZE) or out[y + dy, x + dx] == 0
                                 for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                edge[y, x] = True
    out[edge & (out != 2)] = 1                               # the outline colour (palette slot 0 + 1)
    palette = [TRANSPARENT] + [tuple(int(v) for v in c) for c in pal]
    im = Image.new("P", (SIZE, SIZE))
    im.putpalette([v for c in palette for v in c] + [0] * (768 - 48))
    im.putdata(out.flatten().tolist())
    im.save(D / "candidate_front.png")
    prev = Image.new("RGB", (SIZE * 6 * 2 + 16, SIZE * 6), (16, 16, 40))
    prev.paste(src.crop(rgba.getbbox()).resize((round(tw * 6), round(th * 6)), Image.LANCZOS), (0, SIZE * 6 - th * 6))
    prev.paste(im.convert("RGB").resize((SIZE * 6, SIZE * 6), Image.NEAREST), (SIZE * 6 + 16, 0))
    prev.save(D / "candidate_pic_preview.png")
    print(D / "candidate_front.png", f"native {nw}x{nh} -> {tw}x{th}")


if __name__ == "__main__":
    main()

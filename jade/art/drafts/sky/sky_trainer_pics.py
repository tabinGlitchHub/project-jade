"""The Sky Trainers' battle pictures (G13-o; user, 2027-01-01: the user's sprites for the male and female trainers; the
female's second, lower-resolution version replaced the first the same day, which is kept as sky_trainer_f_source_v1.png).

The sources (src/sky_trainer_[mf]_source.png, git-ignored: 1024x1024 AI pixel art on a grey textured background, with the
generator's sparkle mark in the bottom-right corner) are taken back to their own pixels and made into GBA trainer front
pics: 64x64, 15 colours and transparency. Only what the hardware forces:
  - each art pixel is read at the art's own grid (about 17 px a pixel for the female, 20.5 for the male; the grid's
    size and offset are the ones that line up best with the art's colour edges), from the middle of its cell;
  - the background is removed by a flood fill from the edges over the grey (the black outline stops it); the sparkle
    mark is removed (on the male it sits on his boot: those few pixels take the boot's colours around them);
  - 15 colours are drawn from the figure (k-means), each pixel takes the nearest;
  - the figure stands at the bottom of the 64x64 frame, centred, at its own size (no rescaling).

Writes graphics/trainers/front_pics/sky_trainer_[mf].png and sky_trainer_pics_preview.png (source and result).
Run from the repo root: python -I jade/art/drafts/sky/sky_trainer_pics.py
"""
from collections import Counter, deque
from pathlib import Path

from PIL import Image

D = Path("jade/art/drafts/sky")
OUT = Path("graphics/trainers/front_pics")
SIZE = 64
TRANSPARENT = (115, 197, 164)
# Sources drawn on an even grid of this many art pixels (measured: the nearest-pixel copy at 80 reproduces the female's
# second version with a clear minimum of error). The male is an uneven upscale: his cell edges are found instead.
EVEN_GRID = {"f": 80}


def edge_score(px, w, h, p, off):
    hit = tot = 0
    for y in range(0, h, 6):
        for x in range(1, w):
            a, b = px[x - 1, y], px[x, y]
            if abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2]) > 100:
                tot += 1
                f = ((x - off) / p) % 1
                hit += f < 0.15 or f > 0.85
    return hit / max(tot, 1)


def find_grid(im, lo=140, hi=240):
    """The art's pixel size (tenths of a source pixel from lo to hi) and offset (the same both ways)."""
    px = im.load()
    w, h = im.size
    best = max((edge_score(px, w, h, p / 10, 0), p / 10) for p in range(lo, hi))
    p = best[1]
    off = max((edge_score(px, w, h, p, o / 4), o / 4) for o in range(int(p * 4)))[1]
    return p, off


def sample(im, p, off):
    """Each cell's colour: the most common colour in the middle half of the cell."""
    px = im.load()
    w, h = im.size
    cols, rows = int((w - off) / p), int((h - off) / p)
    grid = []
    for r in range(rows):
        row = []
        for c in range(cols):
            x0, y0 = off + c * p, off + r * p
            seen = Counter()
            for y in range(int(y0 + p * 0.25), int(y0 + p * 0.75) + 1):
                for x in range(int(x0 + p * 0.25), int(x0 + p * 0.75) + 1):
                    if x < w and y < h:
                        r_, g, b = px[x, y][:3]
                        seen[(r_ >> 3, g >> 3, b >> 3)] += 1
            q = seen.most_common(1)[0][0]
            row.append((q[0] << 3 | 4, q[1] << 3 | 4, q[2] << 3 | 4))
        grid.append(row)
    return grid


def even_grid_offset(im, n):
    """The offset of an even n x n grid whose nearest-pixel copy reproduces the source best."""
    import numpy as np
    a = np.asarray(im).astype(int)
    size = a.shape[0]
    p = size / n
    best = None
    for off in np.linspace(0, p, 16, endpoint=False):
        xs = (off + np.arange(n) * p + p / 2).astype(int).clip(0, size - 1)
        idx = ((np.arange(size) - off) // p).astype(int).clip(0, n - 1)
        e = np.abs(a[np.ix_(xs, xs)][np.ix_(idx, idx)] - a).mean()
        if best is None or e < best[0]:
            best = (e, off)
    return best[1]

def boundaries(im, axis, p):
    """The art's cell edges along one axis: where colours change in many rows (columns), chosen by dynamic programming
    with gaps between 0.7 and 1.3 of the pixel size p (the AI upscale isn't even)."""
    px = im.load()
    w, h = im.size
    n = w if axis == 0 else h
    hist = [0] * (n + 1)
    for a in range(1, n):
        for b in range(0, h if axis == 0 else w, 2):
            c0 = px[a - 1, b] if axis == 0 else px[b, a - 1]
            c1 = px[a, b] if axis == 0 else px[b, a]
            if abs(c0[0] - c1[0]) + abs(c0[1] - c1[1]) + abs(c0[2] - c1[2]) > 60:
                hist[a] += 1
    lo, hi = int(p * 0.7), int(p * 1.3) + 1
    best = [None] * (n + 1)
    prev = [None] * (n + 1)
    for a in range(0, n + 1):
        if a < hi:
            best[a], prev[a] = hist[a], -1
        for d in range(lo, hi + 1):
            if a - d >= 0 and best[a - d] is not None and (best[a] is None or best[a - d] + hist[a] > best[a]):
                best[a], prev[a] = best[a - d] + hist[a], a - d
    end = max(range(n - hi, n + 1), key=lambda a: best[a] if best[a] is not None else -1)
    out = []
    while end != -1:
        out.append(end)
        end = prev[end]
    return out[::-1]


def sample_cells(im, xs, ys):
    px = im.load()
    grid = []
    for r in range(len(ys) - 1):
        row = []
        for c in range(len(xs) - 1):
            x0, x1, y0, y1 = xs[c], xs[c + 1], ys[r], ys[r + 1]
            seen = Counter()
            for y in range(y0 + (y1 - y0) // 4, y1 - (y1 - y0) // 4):
                for x in range(x0 + (x1 - x0) // 4, x1 - (x1 - x0) // 4):
                    r_, g, b = px[x, y][:3]
                    seen[(r_ >> 3, g >> 3, b >> 3)] += 1
            q = seen.most_common(1)[0][0] if seen else (0, 0, 0)
            row.append((q[0] << 3 | 4, q[1] << 3 | 4, q[2] << 3 | 4))
        grid.append(row)
    return grid


def clear_background_cells(grid, mask, size, xs, ys):
    w, h = size
    out = []
    for r, row in enumerate(grid):
        new = []
        for c, col in enumerate(row):
            x0, x1, y0, y1 = xs[c], xs[c + 1], ys[r], ys[r + 1]
            n = sum(mask[y * w + x] for y in range(y0, min(y1, h)) for x in range(x0, min(x1, w)))
            new.append(None if n * 2 > max(1, (x1 - x0) * (y1 - y0)) else col)
        out.append(new)
    return out


def is_white(c):
    return min(c) > 215


def background_mask(im):
    """The backdrop, at full size: from the edges, pixels near the backdrop's own grey (the median of the border), or the
    mid grey of its drop shadow round the figure, low in colour. The black outline stops it; the figure's skin, whites
    and light blues are further from it."""
    px = im.load()
    w, h = im.size
    border = sorted(px[x, y] for x in range(0, w, 4) for y in (0, h - 1)) + sorted(px[x, y] for y in range(0, h, 4) for x in (0, w - 1))
    ref = tuple(sorted(c[t] for c in border)[len(border) // 2] for t in range(3))
    mask = bytearray(w * h)
    q = deque((x, y) for x in range(w) for y in (0, h - 1))
    q.extend((x, y) for y in range(h) for x in (0, w - 1))
    while q:
        x, y = q.popleft()
        if not (0 <= x < w and 0 <= y < h) or mask[y * w + x]:
            continue
        r, g, b = px[x, y][:3]
        near = abs(r - ref[0]) + abs(g - ref[1]) + abs(b - ref[2]) <= 75
        shadow = max(r, g, b) - min(r, g, b) <= 30 and 80 <= (r + g + b) / 3 <= 180  # its drop shadow round the figure
        if not (near or shadow) or max(r, g, b) - min(r, g, b) > 34:
            continue
        mask[y * w + x] = 1
        q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    return mask


def clear_background(grid, mask, size, p, off):
    """None for a cell that is mostly backdrop."""
    w, h = size
    out = []
    for r, row in enumerate(grid):
        new = []
        for c, col in enumerate(row):
            x0, y0 = int(off + c * p), int(off + r * p)
            x1, y1 = min(int(off + (c + 1) * p), w), min(int(off + (r + 1) * p), h)
            n = sum(mask[y * w + x] for y in range(y0, y1) for x in range(x0, x1))
            new.append(None if n * 2 > (x1 - x0) * (y1 - y0) else col)
        out.append(new)
    return out


def keep_figure(grid):
    """Only the largest connected piece (the sparkle mark alone on the background goes)."""
    rows, cols = len(grid), len(grid[0])
    seen = [[False] * cols for _ in range(rows)]
    pieces = []
    for r in range(rows):
        for c in range(cols):
            if grid[r][c] is None or seen[r][c]:
                continue
            piece, q = [], deque([(r, c)])
            seen[r][c] = True
            while q:
                y, x = q.popleft()
                piece.append((y, x))
                for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (1, -1), (-1, 1), (-1, -1)):
                    ny, nx = y + dy, x + dx
                    if 0 <= ny < rows and 0 <= nx < cols and not seen[ny][nx] and grid[ny][nx] is not None:
                        seen[ny][nx] = True
                        q.append((ny, nx))
            pieces.append(piece)
    keep = set(max(pieces, key=len))
    return [[grid[r][c] if (r, c) in keep else None for c in range(len(grid[0]))] for r in range(rows)]


def remove_mark(grid, p, off, size):
    """The sparkle mark at about (903, 905) in the source: its white cells take their neighbours' commonest colour."""
    cx, cy = int((903 - off) / p), int((905 - off) / p)
    rad = max(2, int(40 / p) + 1)
    for _ in range(3):
        for r in range(cy - rad, cy + rad + 1):
            for c in range(cx - rad, cx + rad + 1):
                if not (0 <= r < len(grid) and 0 <= c < len(grid[0])) or grid[r][c] is None or not is_white(grid[r][c]):
                    continue
                around = Counter(grid[y][x] for y in range(r - 1, r + 2) for x in range(c - 1, c + 2)
                                 if 0 <= y < len(grid) and 0 <= x < len(grid[0]) and grid[y][x] is not None
                                 and not is_white(grid[y][x]))
                if around:
                    grid[r][c] = around.most_common(1)[0][0]
    return grid


def kmeans(px, k, it=40):
    import numpy as np
    order = np.argsort(px.sum(1))
    cent = px[order[np.linspace(0, len(px) - 1, k).astype(int)]].astype(float)  # spread over dark to light
    for _ in range(it):
        lab = np.argmin(((px[:, None, :] - cent[None]) ** 2).sum(2), 1)
        for j in range(k):
            if (lab == j).any():
                cent[j] = px[lab == j].mean(0)
    return np.clip(np.round(cent / 8) * 8, 0, 248)


def shrink(native, alpha, pal, scale):
    """Down by `scale` (< 1): each output pixel's footprint is measured by exact area. A palette colour that covers a
    good part of it and stands out from what is around it wins it (outlines, eyes, the ball, highlights); elsewhere the
    footprint's average colour, which keeps the soft shading (as the Candidate's pic, jade/art/drafts/space)."""
    import numpy as np
    nh, nw = alpha.shape
    th, tw = max(1, round(nh * scale)), max(1, round(nw * scale))
    lab = np.argmin(((native[..., None, :] - pal[None, None]) ** 2).sum(3), 2)
    K = len(pal)
    onehot = np.stack([(lab == k) & alpha for k in range(K)], 2).astype(float)

    def weights(n_out, n_in):
        w = np.zeros((n_out, n_in))
        for o in range(n_out):
            a0, a1 = o / scale, (o + 1) / scale
            for i in range(max(0, int(a0)), min(n_in, int(np.ceil(a1)))):
                w[o, i] = max(0.0, min(a1, i + 1) - max(a0, i))
        return w
    wy, wx = weights(th, nh), weights(tw, nw)
    area = np.einsum("yi,xj->yx", wy, wx)
    af = alpha.astype(float)
    cov = np.einsum("yi,ij,xj->yx", wy, af, wx) / np.maximum(area, 1e-9)
    share = np.einsum("yi,ijk,xj->yxk", wy, onehot, wx)
    share /= np.maximum(share.sum(2, keepdims=True), 1e-9)
    mean = np.einsum("yi,ijc,xj->yxc", wy, native * af[..., None], wx)
    mean /= np.maximum(np.einsum("yi,ij,xj->yx", wy, af, wx), 1e-9)[..., None]
    pad = np.pad(mean * (cov[..., None] > 0), ((1, 1), (1, 1), (0, 0)))
    cnt = np.pad((cov > 0).astype(float), 1)
    ring = sum(pad[1 + dy:1 + dy + th, 1 + dx:1 + dx + tw] for dy in (-1, 0, 1) for dx in (-1, 0, 1))
    ring /= np.maximum(sum(cnt[1 + dy:1 + dy + th, 1 + dx:1 + dx + tw] for dy in (-1, 0, 1) for dx in (-1, 0, 1)), 1)[..., None]
    dark = pal.sum(1) < 200
    out = np.full((th, tw), -1)
    for y in range(th):
        for x in range(tw):
            if cov[y, x] < 0.5:
                continue
            sh = share[y, x]
            best, bscore = -1, 0.0
            for k in np.nonzero(sh >= 0.28)[0]:
                d = np.sqrt(((pal[k] - ring[y, x]) ** 2).sum()) + (60 if dark[k] else 0)
                if d >= 70 and sh[k] * d > bscore:
                    best, bscore = k, sh[k] * d
            if best < 0:
                best = int(np.argmin(((pal - mean[y, x]) ** 2).sum(1)))
            out[y, x] = best
    return out


def make(name):
    import numpy as np
    src = Image.open(D / "src" / f"sky_trainer_{name}_source.png").convert("RGB")
    if name in EVEN_GRID:  # a clean even grid: read it exactly (the offset that reproduces the source best)
        n = EVEN_GRID[name]
        step = src.size[0] / n
        eoff = even_grid_offset(src, n)
        xs = ys = [min(src.size[0], int(round(eoff + i * step))) for i in range(n + 1) if eoff + i * step <= src.size[0]]
    else:        # an uneven AI upscale: find the cell edges
        p, _ = find_grid(src, 60, 140)
        xs, ys = boundaries(src, 0, p), boundaries(src, 1, p)
    grid = sample_cells(src, xs, ys)
    grid = clear_background_cells(grid, background_mask(src), src.size, xs, ys)
    cellw = (xs[-1] - xs[0]) / (len(xs) - 1)
    grid = remove_mark(grid, cellw, xs[0], src.size)
    grid = keep_figure(grid)
    cells = [(r, c) for r in range(len(grid)) for c in range(len(grid[0])) if grid[r][c] is not None]
    top, bottom = min(r for r, _ in cells), max(r for r, _ in cells)
    left, right = min(c for _, c in cells), max(c for _, c in cells)
    nh, nw = bottom - top + 1, right - left + 1
    native = np.zeros((nh, nw, 3))
    alpha = np.zeros((nh, nw), bool)
    for r, c in cells:
        native[r - top, c - left] = grid[r][c]
        alpha[r - top, c - left] = True
    pal = kmeans(native[alpha], 15)
    scale = min(1.0, SIZE / max(nh, nw))
    if scale < 1:
        lab = shrink(native, alpha, pal, scale)
    else:
        lab = np.argmin(((native[..., None, :] - pal[None, None]) ** 2).sum(3), 2)
        lab[~alpha] = -1
    th, tw = lab.shape
    im = Image.new("P", (SIZE, SIZE), 0)
    im.putpalette([v for col in [TRANSPARENT] + [tuple(int(t) for t in c) for c in pal] for v in col] + [0] * 3 * (256 - 16))
    ox, oy = (SIZE - tw) // 2, SIZE - th
    for y in range(th):
        for x in range(tw):
            if lab[y, x] >= 0:
                im.putpixel((ox + x, oy + y), int(lab[y, x]) + 1)
    im.save(OUT / f"sky_trainer_{name}.png")
    print(f"{name}: art pixels about {cellw:.1f} px, figure {nw}x{nh} art pixels, {tw}x{th} in the pic")
    return src, im


def main():
    pairs = [make("m"), make("f")]
    prev = Image.new("RGB", (2 * (256 + 64 * 4 + 24), 256 + 16), (40, 40, 48))
    for i, (src, im) in enumerate(pairs):
        x = i * (256 + 64 * 4 + 24)
        prev.paste(src.resize((256, 256)), (x + 8, 8))
        prev.paste(im.convert("RGB").resize((256, 256), Image.NEAREST), (x + 256 + 16, 8))
    prev.save(D / "sky_trainer_pics_preview.png")


if __name__ == "__main__":
    main()

"""The space simulation chamber's candidates in battle (user, 2026-12-31): the user's floating astronaut
(src/candidate_source.png, git-ignored: 1024x1024 AI pixel art on white), made into a GBA trainer front pic: 64x64, 15 colours and
transparency. The white background is removed by a flood fill from the edges (the figure has a dark outline, so its
white suit stays), the figure is cropped, scaled down to fit 62 px with an area average, and quantised to 15 colours;
then a dark outline is closed around it and stray single pixels are cleaned.

Writes candidate_front.png (64x64) and candidate_pic_preview.png (source and result, x6).
Run from the repo root: python -I jade/art/drafts/space/candidate_pic.py
"""
from collections import deque
from pathlib import Path

from PIL import Image

D = Path("jade/art/drafts/space")
SRC = D / "src" / "candidate_source.png"  # the user's AI art, git-ignored like the other space sources
SIZE = 64
FIT = 62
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


# A fixed palette in the game's style (Brendan's suited back pic and the SPACE SUIT icon), so the suit stays clean
PALETTE = [
    TRANSPARENT,       # 0
    (40, 44, 64),      # 1 outline
    (88, 96, 120),     # 2 dark grey
    (136, 146, 168),   # 3 grey
    (180, 188, 206),   # 4 light grey
    (214, 220, 230),   # 5 pale
    (244, 246, 248),   # 6 white
    (20, 22, 36),      # 7 visor black
    (64, 72, 104),     # 8 visor shade
    (140, 152, 188),   # 9 visor glint
    (232, 56, 56),     # 10 red
    (160, 32, 44),     # 11 dark red
    (255, 255, 255),   # 12 highlight
    (104, 112, 136),   # 13 boot sole
    (0, 0, 0),         # 14 black
    (200, 206, 220),   # 15 suit shade
]
THIN = {1: 0.22, 10: 0.18, 11: 0.18, 7: 0.3}   # thin features win a cell with this share


def nearest(c):
    r, g, b = c
    best, bd = 1, 1 << 30
    for i, (pr, pg, pb) in enumerate(PALETTE[1:], 1):
        if i == 14:
            continue
        dr, dg, db = r - pr, g - pg, b - pb
        d = 3 * dr * dr + 4 * dg * dg + 2 * db * db
        if d < bd:
            best, bd = i, d
    return best


def main():
    src = Image.open(SRC).convert("RGB")
    rgba = remove_background(src)
    box = rgba.getbbox()
    fig = rgba.crop(box)
    fw, fh = fig.size
    scale = FIT / max(fw, fh)
    tw, th = max(1, round(fw * scale)), max(1, round(fh * scale))
    fpx = fig.load()
    cache = {}
    idx = [[0] * SIZE for _ in range(SIZE)]
    ox, oy = (SIZE - tw) // 2, SIZE - th - 1     # stands near the bottom, as trainer pics do
    for ty in range(th):
        for tx in range(tw):
            x0, x1 = int(tx / scale), max(int(tx / scale) + 1, int((tx + 1) / scale))
            y0, y1 = int(ty / scale), max(int(ty / scale) + 1, int((ty + 1) / scale))
            counts, total, opaque = {}, 0, 0
            for y in range(y0, min(y1, fh)):
                for x in range(x0, min(x1, fw)):
                    r, g, b, a = fpx[x, y]
                    total += 1
                    if a < 128:
                        continue
                    opaque += 1
                    c = (r, g, b)
                    i = cache.get(c)
                    if i is None:
                        i = cache[c] = nearest(c)
                    counts[i] = counts.get(i, 0) + 1
            if total == 0 or opaque * 2 < total:
                continue
            pick = max(counts, key=counts.get)
            for i, share in THIN.items():
                if counts.get(i, 0) >= share * opaque and pick not in THIN:
                    pick = i
                    break
            idx[oy + ty][ox + tx] = pick
    # clean the speckle the reduction leaves: a pixel with at most one like it among its 8 neighbours takes their
    # most common colour (outline and visor kept, twice over)
    for _ in range(2):
        new = [row[:] for row in idx]
        for y in range(1, SIZE - 1):
            for x in range(1, SIZE - 1):
                v = idx[y][x]
                if v in (0, 1, 7):
                    continue
                nb = [idx[y + b][x + a] for b in (-1, 0, 1) for a in (-1, 0, 1) if a or b]
                if nb.count(v) <= 1:
                    opts = [n for n in nb if n not in (0,)]
                    if opts:
                        new[y][x] = max(set(opts), key=opts.count)
        idx = new
    # close the outline where the figure meets transparency
    for y in range(SIZE):
        for x in range(SIZE):
            if idx[y][x] and idx[y][x] not in (1, 7) and any(
                    not (0 <= x + a < SIZE and 0 <= y + b < SIZE) or idx[y + b][x + a] == 0
                    for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                idx[y][x] = 1
    for y in range(SIZE):                         # lone pixels
        for x in range(SIZE):
            if idx[y][x] and not any(0 <= x + a < SIZE and 0 <= y + b < SIZE and idx[y + b][x + a]
                                     for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                idx[y][x] = 0
    out = Image.new("P", (SIZE, SIZE))
    out.putpalette([v for c in PALETTE for v in c] + [0] * (768 - 48))
    out.putdata([idx[y][x] for y in range(SIZE) for x in range(SIZE)])
    out.save(D / "candidate_front.png")
    prev = Image.new("RGB", (SIZE * 6 * 2 + 16, SIZE * 6), (16, 16, 40))
    prev.paste(src.resize((SIZE * 6, SIZE * 6), Image.LANCZOS), (0, 0))
    prev.paste(out.convert("RGB").resize((SIZE * 6, SIZE * 6), Image.NEAREST), (SIZE * 6 + 16, 0))
    prev.save(D / "candidate_pic_preview.png")
    print(D / "candidate_front.png")


if __name__ == "__main__":
    main()

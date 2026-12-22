"""Clean an AI trainer front pic into a game-ready 64x64, 16-colour PNG.

Pipeline: the AI image is a 64x64 grid at 16x -> sample each cell's centre
(work/<name>_grid.npy) -> flood-fill the grey background from the border
(drops the watermark too) -> keep the biggest connected figure -> nearest
colour in the hand palette -> despeckle -> silhouette outline -> hand fixes
(FIX rows, one 64-char string per row, '?' keeps the pixel) -> exports.
Run from the repo root.
"""
import sys, numpy as np
from collections import deque, Counter
from PIL import Image, ImageDraw

D = 'jade/art/drafts/trainer_pics'

# letter -> colour; index order is the PNG palette order (0 = transparent)
PALETTES = {
    'drake_orange': [
        ('.', (115, 197, 164)),
        ('K', (16, 16, 24)),     # outline
        ('d', (40, 40, 56)),     # hair and trousers shadow, shirt
        ('m', (64, 64, 80)),     # trousers, shirt light
        ('l', (104, 104, 120)),  # trousers light, buckle shadow
        ('h', (72, 60, 64)),     # hair (overworld H)
        ('L', (112, 96, 96)),    # hair highlight (overworld L)
        ('S', (248, 192, 144)),  # skin light
        ('s', (216, 136, 96)),   # skin mid
        ('o', (144, 72, 48)),    # skin dark / skin outline
        ('R', (224, 64, 64)),    # vest light
        ('r', (176, 40, 48)),    # vest
        ('q', (104, 16, 32)),    # vest shadow
        ('W', (248, 248, 240)),  # gloves, eyes, teeth, ball
        ('G', (184, 184, 192)),  # glove shade, buckle
        ('g', (136, 136, 152)),  # glove/buckle shadow
    ],
}

def gba(c):
    return tuple((v >> 3) << 3 for v in c)

def segment(g):
    border = np.vstack([g[:3].reshape(-1, 3), g[-3:].reshape(-1, 3), g[:, :3].reshape(-1, 3), g[:, -3:].reshape(-1, 3)])
    bg = np.median(border, 0)
    isbg = (np.abs(g - bg).max(2) < 38) & ((g.max(2) - g.min(2)) < 30)
    seen = np.zeros((64, 64), bool); q = deque()
    for y in range(64):
        for x in range(64):
            if (y in (0, 63) or x in (0, 63)) and isbg[y, x]:
                seen[y, x] = 1; q.append((y, x))
    while q:
        y, x = q.popleft()
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            yy, xx = y + dy, x + dx
            if 0 <= yy < 64 and 0 <= xx < 64 and not seen[yy, xx] and isbg[yy, xx]:
                seen[yy, xx] = 1; q.append((yy, xx))
    fg = ~seen
    # keep the largest 8-connected component (drops the watermark)
    lab = np.zeros((64, 64), int); n = 0; sizes = {}
    for y in range(64):
        for x in range(64):
            if fg[y, x] and not lab[y, x]:
                n += 1; lab[y, x] = n; q = deque([(y, x)]); k = 0
                while q:
                    a, b = q.popleft(); k += 1
                    for dy in (-1, 0, 1):
                        for dx in (-1, 0, 1):
                            yy, xx = a + dy, b + dx
                            if 0 <= yy < 64 and 0 <= xx < 64 and fg[yy, xx] and not lab[yy, xx]:
                                lab[yy, xx] = n; q.append((yy, xx))
                sizes[n] = k
    big = max(sizes, key=sizes.get)
    return lab == big

N4 = ((1, 0), (-1, 0), (0, 1), (0, -1))

def despeckle(idx, keep=()):
    """A pixel whose 4 neighbours all differ from it and agree on >=3 takes that colour."""
    out = idx.copy()
    for y in range(1, 63):
        for x in range(1, 63):
            v = idx[y, x]
            if v == 0 or v in keep:
                continue
            nb = [idx[y + dy, x + dx] for dy, dx in N4]
            if v in nb:
                continue
            c, k = Counter(nb).most_common(1)[0]
            if k >= 3 and c != 0:
                out[y, x] = c
    return out

def outline(idx, K, skin, skin_line):
    """Every figure pixel touching the background becomes outline (skin -> dark skin)."""
    out = idx.copy()
    for y in range(64):
        for x in range(64):
            if idx[y, x] == 0:
                continue
            if any(not (0 <= y + dy < 64 and 0 <= x + dx < 64) or idx[y + dy, x + dx] == 0 for dy, dx in N4):
                out[y, x] = skin_line if idx[y, x] in skin else K
    return out

HIGHLIGHT = {}

def build(name, fix=None, remap=()):
    pal = PALETTES[name]
    letters = ''.join(l for l, _ in pal)
    P = np.array([c for _, c in pal], float)
    g = np.load(f'{D}/work/{name}_grid.npy')
    fg = segment(g)
    d2 = ((g[:, :, None] - P[None, None, 1:]) ** 2).sum(-1)
    idx = d2.argmin(-1) + 1
    idx[~fg] = 0
    np.save(f'{D}/work/{name}_q.npy', idx)
    for (y0, y1, x0, x1, table) in remap:      # region colour swaps, before cleanup
        blk = idx[y0:y1, x0:x1]
        new = blk.copy()
        for a, b in table.items():
            new[blk == letters.index(a)] = letters.index(b)
        idx[y0:y1, x0:x1] = new
    idx = despeckle(idx)
    # arms keep the AI's black outline; the face's brown outline is hand-drawn in FIX
    idx = outline(idx, letters.index('K'), {letters.index(c) for c in 'Ss'}, letters.index('K'))
    for y0, y1, x0, x1, a, b in HIGHLIGHT.get(name, ()):   # lit edge: first a in each row -> b
        for y in range(y0, y1):
            for x in range(x0, x1):
                if idx[y, x] == letters.index(a):
                    idx[y, x] = letters.index(b)
                    break
    for y, row in (fix or {}).items():
        assert len(row) == 64, (y, len(row))
        for x, ch in enumerate(row):
            if ch != '?':
                idx[y, x] = letters.index(ch)
    return idx, letters, [gba(c) for _, c in pal]

def dump(idx, letters, y0=0, y1=64):
    for y in range(y0, y1):
        print(f'{y:2d} ' + ''.join(letters[v] for v in idx[y]))

def export(name, idx, pal):
    im = Image.fromarray(idx.astype(np.uint8), 'P')
    im.putpalette([v for c in pal for v in c])
    im.save(f'{D}/{name}.png')
    rgb = np.array(pal, np.uint8)[idx]
    Image.fromarray(rgb).resize((512, 512), Image.NEAREST).save(f'{D}/{name}_preview_8x.png')

if __name__ == '__main__':
    sys.path.insert(0, D)
    from tp_fixes import FIX, REMAP, HIGHLIGHT as H
    HIGHLIGHT.update(H)
    for name in PALETTES:
        idx, letters, pal = build(name, FIX.get(name), REMAP.get(name, ()))
        export(name, idx, pal)
        if '--dump' in sys.argv:
            dump(idx, letters)
        print('wrote', name, 'colours used:', len(set(idx.ravel())))

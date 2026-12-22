"""Turn an AI trainer front pic into a game-ready 64x64, 16-colour PNG.

The AI image is already drawn on a 64x64 grid (16 screen pixels per cell), so
the art is kept as drawn: sample each cell's centre (work/<name>_grid.npy),
swap every colour for the nearest entry of a 15-colour palette taken from the
image itself, then clean up only what downscaling breaks:
  - the background, the watermark and the grey-brown halo the AI blurs around
    the figure are removed (border flood fill, biggest component, halo colour);
  - halo pixels left outside the black outline are trimmed;
  - lone pixels take their neighbours' colour;
  - the silhouette edge becomes the outline colour;
  - a few pixels the sampler missed (half-cell eye whites, the shirt logo)
    are put back from the AI image in POINTS.
Run from the repo root. --dump prints the letter map.
"""
import sys, numpy as np
from collections import deque, Counter
from PIL import Image

D = 'jade/art/drafts/trainer_pics'

# letter -> (final colour, AI colours that map to it). Index order = PNG palette
# order, 0 = transparent. The AI colours are the cluster centres of the sampled
# figure; '_' is the halo the AI blurs into the background (dropped).
PALETTES = {
    'drake_orange': [
        ('.', (115, 197, 164), []),
        ('K', (24, 24, 24),    [(22, 22, 22)]),                    # outline
        ('h', (40, 32, 32),    [(33, 27, 28), (43, 29, 31)]),      # hair
        ('H', (64, 56, 56),    [(58, 52, 54)]),                    # hair light
        ('d', (40, 40, 48),    [(37, 35, 40), (40, 39, 44)]),      # shirt, trouser shadow
        ('m', (64, 64, 72),    [(64, 62, 66)]),                    # trousers
        ('l', (96, 96, 104),   []),                                # boot shine
        ('q', (88, 24, 32),    [(84, 20, 28)]),                    # vest shadow
        ('v', (136, 32, 40),   [(131, 30, 37)]),                   # vest mid
        ('r', (192, 48, 56),   [(191, 50, 54)]),                   # vest
        ('R', (240, 104, 96),  []),                                # ball logo light
        ('o', (128, 64, 48),   [(118, 70, 49)]),                   # skin shadow
        ('s', (208, 128, 88),  [(203, 128, 90)]),                  # skin mid
        ('S', (248, 184, 136), [(248, 187, 140)]),                 # skin light
        ('W', (248, 248, 240), [(242, 241, 239)]),                 # gloves, teeth, eyes
        ('G', (176, 176, 184), [(173, 172, 173)]),                 # glove shade, buckle
        ('_', None,            [(106, 94, 87)]),                   # halo -> background
    ],
}

# What a halo-coloured pixel inside the figure becomes (a real mid grey).
HALO_INSIDE = {'drake_orange': 'l'}

# Region swaps after quantizing: (y0, y1, x0, x1, {from: to}).
REMAP = {
    'drake_orange': [
        (20, 53, 0, 64, {'H': 'm', 'h': 'd'}),   # hair tones inside shirt/trousers
        (53, 64, 0, 64, {'H': 'l', 'h': 'd'}),   # boots: the AI's grey shine
    ],
}

# Rows to move the figure down so the feet touch the bottom edge.
SHIFT_DOWN = {'drake_orange': 3}

# Colours whose edge pixels keep their colour, outlined from outside.
LIGHT = {'drake_orange': 'SsWGRrl'}

# Background showing through the bent arm (the AI blurs it grey).
HOLES = {'drake_orange': [(29, 39), (29, 40), (30, 39), (30, 40), (31, 39), (28, 47)]}

# Single pixels put back from the AI image: (y, x, letter).
POINTS = {
    'drake_orange': [
        (12, 28, 'K'), (12, 29, 'o'),            # left brow (sampled off-centre)
        (13, 28, 'W'), (13, 29, 'K'),            # eyes: white outside, pupil inside
        (13, 32, 'K'), (13, 33, 'W'),
        (15, 29, 'o'),                           # cheek line
        (16, 29, 's'), (16, 30, 'W'), (16, 31, 'W'), (16, 32, 's'),   # gritted teeth
        (17, 30, 's'), (17, 31, 's'),            # lower lip
        (26, 29, 'R'), (26, 30, 'r'),            # Poke Ball logo on the shirt
        (27, 29, 'W'), (27, 30, 'G'),
    ],
}

def gba(c):
    return tuple((v >> 3) << 3 for v in c)

N4 = ((1, 0), (-1, 0), (0, 1), (0, -1))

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
        for dy, dx in N4:
            yy, xx = y + dy, x + dx
            if 0 <= yy < 64 and 0 <= xx < 64 and not seen[yy, xx] and isbg[yy, xx]:
                seen[yy, xx] = 1; q.append((yy, xx))
    return biggest(~seen)

def biggest(fg):
    """Keep the largest 8-connected component (drops the watermark)."""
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
    return lab == max(sizes, key=sizes.get)

def at(idx, y, x):
    return idx[y, x] if 0 <= y < 64 and 0 <= x < 64 else 0

def trim_halo(idx, K):
    """Drop a non-outline edge pixel that sits outside the outline: it touches
    the background on one side and the outline on the opposite side."""
    out = idx.copy()
    for y in range(64):
        for x in range(64):
            v = idx[y, x]
            if v in (0, K):
                continue
            for dy, dx in N4:
                if at(idx, y + dy, x + dx) == 0 and at(idx, y - dy, x - dx) == K:
                    out[y, x] = 0
                    break
    return out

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
            if k >= 3:
                out[y, x] = c
    return out

def outline(idx, K, light):
    """Close the silhouette with the outline colour. A light edge pixel (skin,
    white, red) keeps its colour and gets the outline drawn outside it, so
    thin shapes like the glove keep the AI's width; a dark edge pixel is
    already the AI's outline and just becomes K."""
    out = idx.copy()
    for y in range(64):
        for x in range(64):
            v = idx[y, x]
            if not v or not any(at(idx, y + dy, x + dx) == 0 for dy, dx in N4):
                continue
            if v in light:
                for dy, dx in N4:
                    if 0 <= y + dy < 64 and 0 <= x + dx < 64 and idx[y + dy, x + dx] == 0:
                        out[y + dy, x + dx] = K
            else:
                out[y, x] = K
    return out

def build(name):
    pal = PALETTES[name]
    letters = ''.join(l for l, _, _ in pal)
    src, dst = [], []
    for i, (_, _, ai) in enumerate(pal):
        for c in ai:
            src.append(c); dst.append(i)
    src = np.array(src, float); dst = np.array(dst)
    g = np.load(f'{D}/work/{name}_grid.npy').astype(float)
    fg = segment(g)
    idx = dst[((g[:, :, None] - src[None, None]) ** 2).sum(-1).argmin(-1)]
    idx[~fg] = 0
    # halo: peel halo-coloured pixels from the outside in; any left inside
    # the figure are real greys (boot shine, glove shade) and keep a colour
    halo = letters.index('_')
    while True:
        peel = (idx == halo) & np.array([[any(at(idx, y + dy, x + dx) == 0 for dy, dx in N4)
                                          for x in range(64)] for y in range(64)])
        if not peel.any():
            break
        idx[peel] = 0
    inner = [(y, x) for y, x in zip(*np.nonzero(idx == halo))]
    idx[idx == halo] = letters.index(HALO_INSIDE[name])
    idx[~biggest(idx > 0)] = 0
    L = letters.index
    for y0, y1, x0, x1, table in REMAP.get(name, ()):
        blk = idx[y0:y1, x0:x1]
        new = blk.copy()
        for a, b in table.items():
            new[blk == L(a)] = L(b)
        idx[y0:y1, x0:x1] = new
    K = L('K')
    idx = trim_halo(idx, K)
    idx[~biggest(idx > 0)] = 0
    for y, x in HOLES.get(name, ()):
        idx[y, x] = 0
    idx = despeckle(idx)
    idx = outline(idx, K, {L(c) for c in LIGHT[name]})
    for y, x, ch in POINTS.get(name, ()):
        idx[y, x] = L(ch)
    dy = SHIFT_DOWN.get(name, 0)            # stand on the bottom edge like vanilla pics
    if dy:
        assert not idx[64 - dy:].any()
        idx = np.vstack([np.zeros((dy, 64), idx.dtype), idx[:64 - dy]])
    used = [p for p in pal if p[1] is not None]
    assert len(used) <= 16
    return idx, letters, [gba(c) for _, c, _ in used]

def dump(idx, letters, y0=0, y1=64):
    for y in range(y0, y1):
        print(f'{y:2d} ' + ''.join(letters[v] for v in idx[y]))

def export(name, idx, pal):
    im = Image.fromarray(idx.astype(np.uint8), 'P')
    im.putpalette([v for c in pal for v in c] + [0, 0, 0] * (16 - len(pal)))
    im.save(f'{D}/{name}.png')
    rgb = np.array(pal, np.uint8)[idx]
    Image.fromarray(rgb).resize((512, 512), Image.NEAREST).save(f'{D}/{name}_preview_8x.png')

if __name__ == '__main__':
    for name in PALETTES:
        idx, letters, pal = build(name)
        export(name, idx, pal)
        if '--dump' in sys.argv:
            dump(idx, letters)
        print('wrote', name, 'colours used:', len(set(idx.ravel())))

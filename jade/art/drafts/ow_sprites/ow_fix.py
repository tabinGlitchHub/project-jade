"""Clean AI overworld sheets into game-ready 16x32 strips.

Pipeline: sampled 48x96 grid (quant.py) -> palette indices -> per-frame
row overrides -> walk frames rebuilt (head/torso = stand shifted 1px down,
only legs below SPLIT come from the walk art) -> exports.
"""
import sys, json, numpy as np
from PIL import Image, ImageDraw
sys.path.insert(0, 'jade/art/drafts/ow_sprites')
from quant import PAL
from fixes import FIX, LET, SPLIT, SHIFT_LEFT, PAL_FINAL, SWAP

OUT = 'jade/art/drafts/ow_sprites'
GAME = [(0, 3, 4), (1, 5, 6), (2, 7, 8)]          # (row of 3x3) -> game frame index

def gba(c):  # snap to 15-bit colour the way the GBA will show it
    return tuple((v >> 3) << 3 for v in c)

def build(name):
    idx = np.load(f'{OUT}/work/{name}_idx.npy')
    letters = LET[name]
    F = [[idx[r*32:(r+1)*32, c*16:(c+1)*16].copy() for c in range(3)] for r in range(3)]
    if SHIFT_LEFT.get(name):
        for r, n in SHIFT_LEFT[name].items():
            for c in range(3):
                F[r][c] = np.hstack([F[r][c][:, n:], np.zeros((32, n), int)])
    for (r, c), (rows, a, b) in SWAP.get(name, {}).items():
        ia, ib = letters.index(a), letters.index(b)
        blk = F[r][c][rows[0]:rows[1]]
        F[r][c][rows[0]:rows[1]] = np.where(blk == ia, ib, np.where(blk == ib, ia, blk))
    fx = FIX.get(name, {})
    def apply(r, c):
        for y, s in fx.get((r, c), {}).items():
            assert len(s) == 16, (name, r, c, y, s)
            F[r][c][y] = [letters.index(ch) for ch in s]
    for r in range(3):
        apply(r, 0)
        st = np.vstack([np.zeros((1, 16), int), F[r][0][:-1]])
        for c in (1, 2):
            F[r][c][:SPLIT] = st[:SPLIT]
            apply(r, c)
    return F

def check(name, F):
    out = []
    for r in range(3):
        for c in range(3):
            m = F[r][c] != 0
            # transparent pixels fully enclosed by sprite = holes
            from collections import deque
            seen = np.zeros_like(m); q = deque()
            for y in range(32):
                for x in range(16):
                    if (y in (0, 31) or x in (0, 15)) and not m[y, x]:
                        seen[y, x] = 1; q.append((y, x))
            while q:
                y, x = q.popleft()
                for dy, dx in ((1,0),(-1,0),(0,1),(0,-1)):
                    yy, xx = y+dy, x+dx
                    if 0 <= yy < 32 and 0 <= xx < 16 and not m[yy, xx] and not seen[yy, xx]:
                        seen[yy, xx] = 1; q.append((yy, xx))
            holes = [(x, y) for y in range(32) for x in range(16) if not m[y, x] and not seen[y, x]]
            # isolated pixels (no 4-neighbour of the sprite)
            iso = [(x, y) for y in range(32) for x in range(16) if m[y, x] and not any(
                0 <= y+dy < 32 and 0 <= x+dx < 16 and m[y+dy, x+dx] for dy, dx in ((1,0),(-1,0),(0,1),(0,-1)))]
            if holes or iso:
                out.append(f'{name} r{r}c{c} holes={holes} isolated={iso}')
    return out

def export(name, F, tag):
    pal = [gba(c) for c in PAL_FINAL[name]]
    pal += [(0, 0, 0)] * (16 - len(pal))
    strip = np.zeros((32, 144), np.uint8)
    for r in range(3):
        for c in range(3):
            g = GAME[r][c]
            strip[:, g*16:(g+1)*16] = F[r][c]
    im = Image.fromarray(strip, 'P'); im.putpalette([v for c in pal for v in c])
    im.save(f'{OUT}/{tag}.png')                       # game format: 144x32, 16-colour, index 0 transparent
    grid = np.zeros((96, 48), np.uint8)
    for r in range(3):
        for c in range(3):
            grid[r*32:(r+1)*32, c*16:(c+1)*16] = F[r][c]
    rgb = np.array(pal, np.uint8)[grid]
    big = Image.fromarray(rgb).resize((384, 768), Image.NEAREST)
    d = ImageDraw.Draw(big)
    for k in (1, 2):
        d.line([(k*128, 0), (k*128, 768)], fill=(60, 60, 60), width=2)
        d.line([(0, k*256), (384, k*256)], fill=(60, 60, 60), width=2)
    big.save(f'{OUT}/{tag}_preview_8x.png')
    # transparent-background copy for viewing
    rgba = np.dstack([rgb, np.where(grid == 0, 0, 255).astype(np.uint8)])
    Image.fromarray(rgba, 'RGBA').resize((384, 768), Image.NEAREST).save(f'{OUT}/{tag}_transparent_8x.png')
    return grid, pal

def compare(name, F, tag):
    before = np.load(f'{OUT}/work/{name}_idx.npy')
    pal = np.array([gba(c) for c in PAL_FINAL[name]], np.uint8)
    after = np.zeros((96, 48), int)
    for r in range(3):
        for c in range(3):
            after[r*32:(r+1)*32, c*16:(c+1)*16] = F[r][c]
    S = 10
    def img(g):
        return Image.fromarray(pal[g]).resize((480, 960), Image.NEAREST)
    canvas = Image.new('RGB', (480*2+20, 960), (255, 255, 255))
    canvas.paste(img(before), (0, 0)); canvas.paste(img(after), (500, 0))
    d = ImageDraw.Draw(canvas)
    for ox in (0, 500):
        for x in range(49):
            d.line([(ox+x*S, 0), (ox+x*S, 960)], fill=(255,255,255) if x % 16 == 0 else (140,140,140))
        for y in range(97):
            d.line([(ox, y*S), (ox+480, y*S)], fill=(255,255,255) if y % 32 == 0 else (140,140,140))
    canvas.save(f'{OUT}/work/{tag}_compare.png')

def gif(name, F, tag, S=6):
    pal = np.array([gba(c) for c in PAL_FINAL[name]], np.uint8)
    frames = []
    # Gen 3 cycle: walk A, stand, walk B, stand; right = mirrored left
    for k in range(4):
        row = []
        for r, flip in ((0, 0), (1, 0), (2, 0), (2, 1)):
            f = F[r][(1, 0, 2, 0)[k]]
            row.append(f[:, ::-1] if flip else f)
        g = np.hstack(row)
        frames.append(Image.fromarray(pal[g]).resize((g.shape[1]*S, 32*S), Image.NEAREST))
    frames[0].save(f'{OUT}/{tag}_walk.gif', save_all=True, append_images=frames[1:], duration=133, loop=0)

if __name__ == '__main__':
    for name, tag in [('teal_girl_ai', 'lisia'), ('black_hair_ai', 'zinnia'), ('drake_orange_ai', 'drake_orange')]:
        F = build(name)
        for line in check(name, F): print(line)
        export(name, F, tag); compare(name, F, tag); gif(name, F, tag)
        print('wrote', tag)

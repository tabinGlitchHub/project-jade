"""Condensed Will item icon (draft): the Eviolite icon recoloured pitch black, with a plain white twinkle.

Usage: py make_condensed_will.py <repo root> <out dir>
Writes condensed_will.png (24x24, 4bpp indexed like every item icon), condensed_will.pal (JASC) and
preview_8x.png (Eviolite and Condensed Will side by side, on the bag's light background and on black).
"""
import sys, os
from PIL import Image

root, out = sys.argv[1], sys.argv[2]
src = Image.open(os.path.join(root, 'graphics/items/icons/eviolite.png'))

# Eviolite's indices: 1 rim, 2 light facet, 3 mid facet, 4 bottom outline, 5 sparkle, 6 shade, 7 core.
PAL = [
    (255, 0, 128),   # 0 transparent
    (104, 104, 120), # 1 rim light (cool grey, so the stone reads on dark backgrounds)
    (72, 72, 88),    # 2 light facet
    (48, 48, 60),    # 3 mid facet
    (8, 8, 12),      # 4 bottom outline
    (48, 48, 60),    # 5 Eviolite's pink sparkle: now just a facet
    (28, 28, 36),    # 6 shade
    (12, 12, 16),    # 7 core, pitch black
    (255, 255, 255), # 8 the twinkle
] + [(0, 0, 0)] * 7

img = src.copy()
px = img.load()
# A plain white 4-point twinkle in the centre of the stone (it spans 6-18 both ways; the round body's
# middle is 12,13): longer up and down.
for x, y in [(12, 13), (11, 13), (13, 13), (12, 12), (12, 14), (12, 11), (12, 15)]:
    px[x, y] = 8
img.putpalette([c for rgb in PAL for c in rgb])
img.save(os.path.join(out, 'condensed_will.png'), transparency=0)
with open(os.path.join(out, 'condensed_will.pal'), 'w', newline='\n') as f:
    f.write('JASC-PAL\n0100\n16\n' + ''.join(f'{r} {g} {b}\n' for r, g, b in PAL))

def flat(im, bg):
    rgb = im.convert('RGB').convert('RGBA')
    base = Image.new('RGBA', rgb.size, bg)
    mask = Image.frombytes('L', im.size, bytes(0 if i == 0 else 255 for i in im.tobytes()))
    base.paste(rgb, (0, 0), mask)
    return base

src_rgb = src.copy()
tiles = []
for bg in [(248, 248, 224, 255), (0, 0, 0, 255)]:
    row = Image.new('RGBA', (52, 24), bg)
    row.paste(flat(src_rgb, bg), (0, 0))
    row.paste(flat(img, bg), (28, 0))
    tiles.append(row)
prev = Image.new('RGBA', (52, 48))
prev.paste(tiles[0], (0, 0)); prev.paste(tiles[1], (0, 24))
prev.resize((52 * 8, 48 * 8), Image.NEAREST).save(os.path.join(out, 'preview_8x.png'))
print('ok')

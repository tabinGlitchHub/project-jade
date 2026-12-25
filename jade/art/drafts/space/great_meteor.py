"""The great meteor (Theta chapter art A8): the biggest rock of meteors_64.png in the Cosmic Rune's space purple.

User, 2026-12-25: show the biggest meteor (at double size) and give it the same space purple as the COSMIC RUNE
item (graphics/items/icon_palettes/cosmic_rune.pal), the stone it comes from. The rock is kept as drawn; only its
colours change: its shades, dark to light, map onto a ramp through the rune's indigo purples (32,24,64) ->
(48,40,96) -> (72,64,128) -> (112,104,168), extended one step lighter for the lit edge,
by brightness leaning dark (gamma 1.4) like the rune. The rune's pink
(248,88,136 / 248,184,208) is left for the cracked frame's glow. In game it is drawn at 2x (an affine sprite), so
the preview doubles it. Writes great_meteor.png (64x64, rune purple) and work/great_meteor_preview.png.
Run meteors.py first, then from the repo root: py -I jade/art/drafts/space/great_meteor.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
PREVIEW = D / "work" / "great_meteor_preview.png"
RUNE = [(16, 12, 32), (32, 24, 64), (48, 40, 96), (72, 64, 128), (112, 104, 168), (136, 128, 192)]


def lum(c):
    c = np.asarray(c, float)
    return 0.299 * c[..., 0] + 0.587 * c[..., 1] + 0.114 * c[..., 2]


def main():
    sheet = Image.open(D / "meteors_64.png")
    a = np.array(sheet)
    frames = [a[:, i * 64:(i + 1) * 64] for i in range(a.shape[1] // 64)]
    big = max(range(len(frames)), key=lambda i: (frames[i] > 0).sum())
    f = frames[big]
    pal = np.array(sheet.getpalette()[:48]).reshape(16, 3)
    used = sorted(set(f[f > 0].tolist()), key=lambda i: lum(pal[i]))
    # each used colour -> the ramp by its brightness, leaning dark like the rune (gamma 1.4); the outline stays
    # the darkest step
    ramp = np.array(RUNE)
    ls = np.array([lum(pal[i]) for i in used])
    t = ((ls - ls.min()) / (ls.max() - ls.min())) ** 1.4 * (len(ramp) - 1)
    newpal = pal.copy()
    for i, ti in zip(used, t):
        lo = int(np.floor(ti))
        hi = min(lo + 1, len(ramp) - 1)
        c = ramp[lo] + (ramp[hi] - ramp[lo]) * (ti - lo)
        newpal[i] = np.round(c / 8) * 8
    # the same pixels on its own palette: the natural one only goes in the preview, for comparison
    nat = Image.fromarray(f.astype(np.uint8), "P")
    nat.putpalette([int(v) for v in pal.flatten()] + [0] * (768 - 48))
    pur = Image.fromarray(f.astype(np.uint8), "P")
    pur.putpalette([int(v) for v in newpal.flatten()] + [0] * (768 - 48))
    pur.save(D / "great_meteor.png")
    print(f"great meteor: frame {big} of meteors_64.png, {int((f > 0).sum())} pixels -> great_meteor.png (rune purple)")
    bg = Image.open(D / "space_bg.png").convert("RGBA")
    for im, x in ((nat, 8), (pur, 104)):
        rgba = np.array(im.convert("RGBA"))
        rgba[f == 0, 3] = 0
        big2 = Image.fromarray(rgba).resize((128, 128), Image.NEAREST)
        bg.alpha_composite(big2, (x, 16))
    bg.convert("RGB").resize((720, 480), Image.NEAREST).save(PREVIEW)
    print(PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

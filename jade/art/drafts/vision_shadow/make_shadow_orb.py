"""The invader in the meeting 4 Sky Pillar vision, as the user picked it: a plain dark circle, no eyes.

It reuses the light orb's pixels (graphics/object_events/pics/misc/light.png, shaded bright at the centre, dark at
the rim) with a new palette that runs the other way: near-black in the middle, a dim violet glow at the rim.
Writes graphics/object_events/palettes/jade_shadow_orb.pal and a mock-up of the beam moment.
Run: py jade/art/drafts/vision_shadow/make_shadow_orb.py
"""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[4]
HERE = Path(__file__).resolve().parent
RIM, CORE = (104, 70, 160), (12, 6, 20)


def palette():
    cols = [(110, 198, 165)]  # index 0, transparent (same as light.pal)
    for i in range(1, 16):
        t = min(1.0, (i - 1) / 14 * 1.7)  # 0 at the rim, flat black for the inner ~40%
        cols.append(tuple(round(RIM[k] + (CORE[k] - RIM[k]) * t) for k in range(3)))
    return cols


def main():
    cols = palette()
    with open(ROOT / 'graphics/object_events/palettes/jade_shadow_orb.pal', 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in cols))
    orb = Image.open(ROOT / 'graphics/object_events/pics/misc/light.png').copy()
    orb.putpalette([c for rgb in cols for c in rgb] + [0] * (768 - 48))

    canvas = Image.new('RGBA', (240, 160), (120, 168, 216, 255))
    canvas.paste((148, 132, 108, 255), (0, 48, 240, 160))
    ray = Image.open(ROOT / 'graphics/object_events/pics/pokemon_old/rayquaza_cutscene.png').crop((192, 0, 256, 64))
    light = Image.open(ROOT / 'graphics/object_events/pics/misc/light.png')

    def obj(sprite, tx, ty):
        rgba = sprite.convert('RGBA')
        px, src = rgba.load(), sprite.load()
        for y in range(sprite.height):
            for x in range(sprite.width):
                if src[x, y] == 0:
                    px[x, y] = (0, 0, 0, 0)
        w, h = sprite.size
        canvas.alpha_composite(rgba, ((tx - 7) * 16 + 8 - w // 2, (ty + 1) * 16 - h))

    for ty in range(4, 10):
        obj(light, 14, ty)
    obj(ray, 14, 3)
    obj(orb, 11, 6)
    canvas.resize((720, 480), Image.NEAREST).save(HERE / 'shadow_orb_mock.png')


main()

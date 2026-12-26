"""Storyboard of T6, the space cutscene after the meteor run (Theta chapter), for the user to approve before it is
built. User, 2026-12-25: the player stays on Rayquaza (no floating in the suit: it would need more assets and
animation), and the user supplies Mega Rayquaza's art. So the cutscene goes on from the meteor run's own screen, at
its scale (the 96-tall ride from behind):

  1. the run ends with the great meteor (A8, 2x) filling the top;
  2. Dragon Ascent: the ride's Dragon Rush frame glows and dashes up into the meteor;
  3. the meteor shatters: a white flash, a shake, purple pieces (A10, the run's 16x16 rocks in the meteor's colours);
  4. Mega Rayquaza (the user's art, a placeholder box here) comes back down with the player on its back, and
     Theta-Deoxys rises out of the pieces (its 64x64 battle picture, with Theta's markings), then the battle (T7).
Writes work/t6_storyboard.png (the four 240x160 panels at 2x, captioned). From the repo root:
py -I jade/art/drafts/space/t6_mock.py
"""
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

D = Path("jade/art/drafts/space")
OUT = D / "work" / "t6_storyboard.png"
W, H = 240, 160


def sprite(path, frame=0, fw=None, fh=None):
    im = Image.open(path)
    a = np.array(im.convert("RGBA"))
    a[np.array(im) == 0, 3] = 0
    s = Image.fromarray(a)
    fh = fh or s.size[1]
    fw = fw or fh
    return s.crop((frame * fw, 0, frame * fw + fw, fh))


def tint(s, rgb, k):
    """Blends the sprite's colours toward rgb by k (alpha kept): the green Dragon Ascent glow, the purple pieces."""
    a = np.array(s).astype(float)
    a[..., :3] = a[..., :3] * (1 - k) + np.array(rgb, float) * k
    return Image.fromarray(np.uint8(a))


def flash(img, k):
    a = np.array(img.convert("RGB")).astype(float)
    return Image.fromarray(np.uint8(a + (255 - a) * k))


def put(can, s, cx, y):
    can.alpha_composite(s, (int(cx - s.size[0] / 2), int(y)))


def main():
    bg = Image.open(D / "space_bg.png").convert("RGBA")
    meteor = sprite(D / "great_meteor.png")
    meteor2 = meteor.resize((128, 128), Image.NEAREST)
    ride = sprite(D / "ride_back_96.png", 0, 48, 96)
    rush = sprite(D / "ride_back_96.png", 0, 128, 96).crop((48, 0, 128, 96))
    deoxys = sprite("graphics/pokemon/deoxys/theta/anim_front.png", 0, 64, 64)
    rocks = [sprite(D / "meteors_16.png", i, 16, 16) for i in range(3)]
    purple = (150, 110, 200)
    rng = np.random.default_rng(3)

    panels = []
    # 1. the run's end: the great meteor over the ride (the run's framing: the ride at y 96, the rest below the edge)
    c = bg.copy()
    put(c, meteor2, W / 2, -24)
    put(c, ride, W / 2, 96)
    panels.append((c, "1. The run ends below the great meteor"))
    # 2. Dragon Ascent: the rush frame, raised and glowing, streaks behind
    c = bg.copy()
    put(c, meteor2, W / 2, -40)
    d = ImageDraw.Draw(c)
    for i, x in enumerate(range(92, 149, 8)):
        d.line([(x, 100 + (i % 3) * 8), (x, 160)], fill=(170, 255, 190, 255), width=1)
    put(c, tint(rush, (160, 255, 170), 0.3), W / 2, 36)
    panels.append((c, "2. Dragon Ascent: glow, dash up into it"))
    # 3. the shatter: flash, pieces flying out
    c = bg.copy()
    for k in range(16):
        ang = rng.uniform(0, 2 * np.pi)
        r = rng.uniform(20, 80)
        put(c, tint(rocks[k % 3], purple, 0.55), W / 2 + np.cos(ang) * r * 1.4, 30 + np.sin(ang) * r * 0.7)
    put(c, tint(rush, (255, 255, 255), 0.5), W / 2, 20)
    c = flash(c, 0.45).convert("RGBA")
    panels.append((c, "3. It shatters: white flash, shake, pieces"))
    # 4. Mega Rayquaza back (placeholder), Theta-Deoxys rises from the pieces
    c = bg.copy()
    for k in range(8):
        ang = rng.uniform(0, 2 * np.pi)
        r = rng.uniform(50, 100)
        put(c, tint(rocks[k % 3], purple, 0.55), W / 2 + np.cos(ang) * r * 1.3, 16 + np.sin(ang) * r * 0.45)
    put(c, deoxys, W / 2, 0)
    d = ImageDraw.Draw(c)
    d.rectangle([W / 2 - 32, 80, W / 2 + 32, 159], outline=(255, 200, 80, 255))
    d.multiline_text((W / 2 - 26, 104), "your Mega\nRayquaza\n+ rider", fill=(255, 220, 140, 255))
    panels.append((c, "4. Mega Rayquaza returns, Theta-Deoxys rises"))

    cap = 14
    sheet = Image.new("RGB", ((W * 2 + 8) * 2, (H * 2 + cap * 2 + 8) * 2), (24, 24, 32))
    d = ImageDraw.Draw(sheet)
    for i, (p, text) in enumerate(panels):
        x, y = (i % 2) * (W * 2 + 8), (i // 2) * (H * 2 + cap * 2 + 8)
        sheet.paste(p.convert("RGB").resize((W * 2, H * 2), Image.NEAREST), (x, y))
        d.text((x + 4, y + H * 2 + 4), text, fill=(230, 230, 240))
    OUT.parent.mkdir(exist_ok=True)
    sheet.save(OUT)
    print(OUT)


if __name__ == "__main__":
    main()

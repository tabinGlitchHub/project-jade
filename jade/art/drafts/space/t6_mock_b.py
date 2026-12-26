"""Storyboard of T6, draft B (user, 2026-12-25): a dedicated transformation and hit cutscene from the user's Mega
Rayquaza images (mega_draft.py), then the face-off. Draft A (t6_mock.py) stays as it is.

  1. after the meteor run, the side view: Rayquaza roars with the player on its back, the great meteor ahead;
  2. Mega Evolution: the light (in the game, the battle engine's Mega Evolution effect);
  3. Mega Rayquaza, side view;
  4. Dragon Ascent on the move's own battle background (BG_COSMIC, sliding, with its mint-green blend, as in
     gBattleAnimMove_DragonAscent): the dash frames cross the screen toward the meteor;
  5. the hit: the second dash frame at the meteor, a white flash, purple pieces;
  6. face to face: Mega Rayquaza from behind, Theta-Deoxys (its battle picture) above it among the pieces; the battle
     (T7) begins.
Writes work/t6_storyboard_b.png (the six 240x160 panels at 2x, captioned). From the repo root:
py -I jade/art/drafts/space/t6_mock_b.py
"""
import math
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

D = Path("jade/art/drafts/space")
OUT = D / "work" / "t6_storyboard_b.png"
W, H = 240, 160
ANIM_BG = Path("graphics/battle_anims/backgrounds")


def rgba(path, box=None):
    im = Image.open(path)
    a = np.array(im.convert("RGBA"))
    a[np.array(im) % 16 == 0, 3] = 0
    s = Image.fromarray(a)
    return s.crop(box) if box else s


def tint(s, rgb, k):
    a = np.array(s).astype(float)
    a[..., :3] = a[..., :3] * (1 - k) + np.array(rgb, float) * k
    return Image.fromarray(np.uint8(a))


def flash(img, k):
    a = np.array(img.convert("RGB")).astype(float)
    return Image.fromarray(np.uint8(a + (255 - a) * k)).convert("RGBA")


def put(can, s, x, y):
    can.alpha_composite(s, (int(x), int(y)))


def cosmic(scroll_x, blend):
    """BG_COSMIC as the battle engine draws it (32x32 map of the 2x16-tile sheet), blended toward Dragon Ascent's
    RGB(21, 31, 27) by blend/16."""
    sheet = Image.open(ANIM_BG / "cosmic.png")
    pal = np.array(sheet.getpalette()[:48]).reshape(16, 3)
    t = np.array(sheet)
    tiles = [t[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8] for ty in range(t.shape[0] // 8) for tx in range(t.shape[1] // 8)]
    m = np.fromfile(ANIM_BG / "cosmic.bin", dtype="<u2").reshape(32, 32)
    big = np.zeros((256, 256), np.uint8)
    for y in range(32):
        for x in range(32):
            e = int(m[y, x])
            tile = tiles[e & 0x3FF]
            if e & 0x400:
                tile = tile[:, ::-1]
            if e & 0x800:
                tile = tile[::-1]
            big[y * 8:y * 8 + 8, x * 8:x * 8 + 8] = tile
    big = np.roll(big, -scroll_x, 1)[:H, :W]
    rgb = pal[big].astype(float)
    rgb += (np.array((168, 248, 216)) - rgb) * blend / 16
    return Image.fromarray(np.uint8(rgb)).convert("RGBA")


def main():
    bg = Image.open(D / "space_bg.png").convert("RGBA")
    meteor = rgba(D / "great_meteor.png")
    meteor2 = meteor.resize((128, 128), Image.NEAREST)
    before = rgba(D / "mega_side_before_120.png")
    after = rgba(D / "mega_side_after_120.png")
    dash1 = rgba(D / "mega_dash1_136.png")
    dash2 = rgba(D / "mega_dash2_136.png")
    back = rgba(D / "mega_back_112.png")
    deoxys = rgba("graphics/pokemon/deoxys/theta/anim_front.png", (0, 0, 64, 64))
    rocks = [rgba(D / "meteors_16.png", (i * 16, 0, i * 16 + 16, 16)) for i in range(3)]
    purple = (150, 110, 200)
    rng = np.random.default_rng(5)
    panels = []

    # 1. side view, the meteor ahead (top left)
    c = bg.copy()
    put(c, meteor, 4, 4)
    put(c, before, 120, 34)
    panels.append((c, "1. Rayquaza roars, the great meteor ahead"))
    # 2. Mega Evolution: white silhouette in the light
    c = bg.copy()
    put(c, meteor, 4, 4)
    d = ImageDraw.Draw(c)
    cx, cy = 172, 94
    for r, col in ((70, (255, 120, 160, 255)), (62, (255, 220, 120, 255)), (54, (140, 240, 170, 255)),
                   (46, (120, 200, 255, 255)), (38, (200, 150, 255, 255))):
        d.ellipse([cx - r, cy - r, cx + r, cy + r], outline=col, width=2)
    put(c, tint(before, (255, 255, 255), 0.85), 120, 34)
    panels.append((c, "2. Mega Evolution (the battle's effect)"))
    # 3. Mega Rayquaza
    c = bg.copy()
    put(c, meteor, 4, 4)
    d = ImageDraw.Draw(c)
    for k in range(10):
        a = rng.uniform(0, 2 * math.pi)
        r = rng.uniform(50, 75)
        x, y = 172 + math.cos(a) * r, 94 + math.sin(a) * r * 0.8
        d.line([(x - 3, y), (x + 3, y)], fill=(255, 255, 220, 255))
        d.line([(x, y - 3), (x, y + 3)], fill=(255, 255, 220, 255))
    put(c, after, 118, 34)
    panels.append((c, "3. Mega Rayquaza"))
    # 4. Dragon Ascent on BG_COSMIC, toward the meteor (top left)
    c = cosmic(40, 6)
    put(c, meteor2, -56, -60)
    put(c, dash1, 92, 30)
    panels.append((c, "4. Dragon Ascent (BG_COSMIC, green blend)"))
    # 5. the hit: at the meteor, flash, pieces
    c = cosmic(96, 9)
    put(c, meteor2, -56, -60)
    put(c, dash2, 0, -14)
    for k in range(18):
        a = rng.uniform(0, 2 * math.pi)
        r = rng.uniform(10, 70)
        put(c, tint(rocks[k % 3], purple, 0.55), 8 + math.cos(a) * r * 1.3 + 30, 4 + math.sin(a) * r * 0.8 + 20)
    c = flash(c, 0.25)
    panels.append((c, "5. The hit: flash, the meteor shatters"))
    # 6. face to face
    c = bg.copy()
    for k in range(10):
        a = rng.uniform(0, 2 * math.pi)
        r = rng.uniform(50, 110)
        put(c, tint(rocks[k % 3], purple, 0.55), 112 + math.cos(a) * r * 1.2, 24 + math.sin(a) * r * 0.4)
    put(c, deoxys, 88, 0)
    put(c, back, (W - back.size[0]) // 2, H - back.size[1] + 12)
    panels.append((c, "6. Face to face, then the battle"))

    cap = 14
    sheet = Image.new("RGB", ((W * 2 + 8) * 3, (H * 2 + cap * 2 + 8) * 2), (24, 24, 32))
    d = ImageDraw.Draw(sheet)
    for i, (p, text) in enumerate(panels):
        x, y = (i % 3) * (W * 2 + 8), (i // 3) * (H * 2 + cap * 2 + 8)
        sheet.paste(p.convert("RGB").resize((W * 2, H * 2), Image.NEAREST), (x, y))
        d.text((x + 4, y + H * 2 + 4), text, fill=(230, 230, 240))
    OUT.parent.mkdir(exist_ok=True)
    sheet.save(OUT)
    print(OUT)


if __name__ == "__main__":
    main()

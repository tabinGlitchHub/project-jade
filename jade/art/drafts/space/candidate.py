"""The space simulation chamber's candidate trainers (user, 2026-12-31): "Brendan's space suit sprite but put a black
visor". Claude's draft, for the user's approval.

  * overworld: suit.py's Brendan in the space suit (walking.png's nine 16x16... 16x32 frames) with the visor solid black,
    no face showing through, and a small glint; the suit's air pack (the visor blue in suit.py) turns dark grey with it;
  * battle front pic: vanilla Brendan's front pic (64x64) in the same suit: a palette swap turns the clothes white and
    grey, the bag and cuffs blue as on the back pic (suit_back.py), and a round helmet with a black visor covers the head.

Writes candidate_walking.png (144x32), candidate_front.png (64x64) and candidate_preview.png (both, beside vanilla, x6).
Run from the repo root: python -I jade/art/drafts/space/candidate.py
"""
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
sys.path.insert(0, str(D))
import suit  # noqa: E402  (Brendan in the suit, overworld)

# --- overworld: suit.py with a black visor ------------------------------------------------------------------------
T, S, s, d, K, n, N, m, M, W, g, G, r, R, w, k = range(16)
BLACK_VISOR_PAL = {
    G: (24, 26, 36),      # visor (was blue): near black
    m: (64, 68, 84),      # visor rim: dark grey
    g: (168, 176, 196),   # glint: a soft grey, not blue
}


def black_helmet(f, facing):
    out, inside = suit.helmet(f, facing)
    if facing in ("down", "left"):
        # the face that showed through the visor becomes visor too
        a = np.array(out)
        face = np.isin(a, list(suit.FACE)) & inside
        a[face] = G
        out = a
    return out, inside


def overworld():
    src = Image.open(suit.SRC / "walking.png")
    a = np.array(src)
    frames = []
    for i, face in enumerate(["down", "up", "left", "down", "down", "up", "up", "left", "left"]):
        f = a[:, i * 16:(i + 1) * 16]
        h, helm = black_helmet(f, face)
        frames.append(suit.suit(h, helm))
    out = Image.fromarray(np.hstack(frames).astype(np.uint8), "P")
    pal = src.getpalette()[:48]
    for i, c in {**suit.SUIT_PAL, **BLACK_VISOR_PAL}.items():
        pal[i * 3:i * 3 + 3] = list(c)
    out.putpalette(pal + [0] * (768 - 48))
    return out


# --- battle front pic ----------------------------------------------------------------------------------------------
FRONT_PAL = [
    (115, 197, 164),  # 0 transparent
    (248, 248, 252),  # 1 skin light -> sleeve light
    (216, 220, 232),  # 2 skin -> sleeve
    (168, 176, 196),  # 3 skin dark -> sleeve shade
    (96, 104, 124),   # 4 skin outline -> suit outline
    (236, 240, 248),  # 5 clothes light -> suit
    (196, 202, 218),  # 6 clothes -> suit shade
    (144, 152, 174),  # 7 clothes dark -> suit dark
    (48, 52, 70),     # 8 clothes outline -> dark outline
    (226, 230, 240),  # 9 hat white -> helmet
    (120, 184, 248),  # 10 bag light -> air pack light
    (56, 112, 208),   # 11 bag -> air pack
    (232, 236, 246),  # 12 red shirt -> suit (white, as on the back pic)
    (186, 192, 210),  # 13 red dark -> suit shade
    (255, 255, 255),  # 14 white
    (0, 0, 0),        # 15 black
]
HEAD_TOP, HEAD_BOTTOM = 8, 23      # rows of the cap, hair and face
HELMET_C = (29.5, 15.8)
HELMET_R = 9.6
VISOR_C = (27.9, 17.6)             # a little to his right (the viewer's left), where he looks
VISOR_R = (5.3, 3.6)


def front():
    src = Image.open("graphics/trainers/front_pics/brendan.png")
    a = np.array(src).astype(np.int32)
    out = a.copy()
    cx, cy = HELMET_C
    for y in range(HEAD_TOP, HEAD_BOTTOM + 1):
        for x in range(64):
            if math.hypot(x + 0.5 - cx, y + 0.5 - cy) >= HELMET_R and y < HEAD_BOTTOM - 1:
                out[y, x] = 0          # the cap's brim and hair outside the dome
    for y in range(64):
        for x in range(64):
            dx, dy = x + 0.5 - cx, y + 0.5 - cy
            dist = math.hypot(dx, dy)
            if dist >= HELMET_R:
                continue
            if dist >= HELMET_R - 1.1:
                out[y, x] = 15
                continue
            ex = (x + 0.5 - VISOR_C[0]) / VISOR_R[0]
            ey = (y + 0.5 - VISOR_C[1]) / VISOR_R[1]
            e = ex * ex + ey * ey
            if e < 1.0:
                if e > 0.7:
                    out[y, x] = 8      # the visor's rim
                elif -0.8 < ey < -0.45 and -0.7 < ex < -0.15:
                    out[y, x] = 14     # a glint on its upper left
                else:
                    out[y, x] = 15     # black glass
                continue
            shade = (-dx * 0.35 + dy * 0.9) / HELMET_R
            if dx < -2.5 and dy < -4 and dist < HELMET_R * 0.6:
                out[y, x] = 14
            elif shade > 0.62:
                out[y, x] = 3
            elif shade > 0.32:
                out[y, x] = 2
            else:
                out[y, x] = 9
    im = Image.fromarray(out.astype(np.uint8), "P")
    im.putpalette([v for c in FRONT_PAL for v in c] + [0] * (768 - 48))
    return im


def main():
    ow = overworld()
    ow.save(D / "candidate_walking.png")
    fp = front()
    fp.save(D / "candidate_front.png")
    van_ow = Image.open(suit.SRC / "walking.png").convert("RGB")
    van_fp = Image.open("graphics/trainers/front_pics/brendan.png").convert("RGB")
    S6 = 6
    sheet = Image.new("RGB", (144 * S6 + 64 * S6 * 2 + 48, max(64 * S6, 32 * S6 * 2 + 16)), (16, 16, 40))
    sheet.paste(van_ow.resize((144 * S6, 32 * S6), Image.NEAREST), (0, 0))
    sheet.paste(ow.convert("RGB").resize((144 * S6, 32 * S6), Image.NEAREST), (0, 32 * S6 + 16))
    sheet.paste(van_fp.resize((64 * S6, 64 * S6), Image.NEAREST), (144 * S6 + 16, 0))
    sheet.paste(fp.convert("RGB").resize((64 * S6, 64 * S6), Image.NEAREST), (144 * S6 + 64 * S6 + 32, 0))
    sheet.save(D / "candidate_preview.png")
    print(D / "candidate_walking.png", D / "candidate_front.png", D / "candidate_preview.png")


if __name__ == "__main__":
    main()

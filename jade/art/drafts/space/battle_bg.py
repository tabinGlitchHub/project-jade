"""The space battle background with the Earth below (Theta chapter art A13), from the user's AI image.

User, 2026-12-25: this backdrop is for battles only; the first one (space_bg.py) is for cutscenes. Source:
src/space_earth_ai.png (git-ignored), 1248x832: a 240x160 picture drawn at 5.2 screen pixels per cell, the same
sky as the cutscene backdrop with the Earth's curve along the bottom.
  1. each cell -> the median of its inside;
  2. the watermark (the grey sparkle, right of the Earth's edge) is the same sparkle in the same sky as the cutscene
     image: its cells take that image's cells, patched the way space_bg.py patches them;
  3. the battle UI's bar (goal 29) covers the bottom 36 rows, and the Earth is in the bottom 31: the screen shows
     source rows 36-159 above the bar (the whole curve stays in view, 36 rows of empty sky leave the top); the rows
     under the bar repeat the last one (never seen; with the old 48-row text box they showed as streaks);
  4. a battle background has three 16-colour palettes, one per 8x8 tile: the tiles are split into 3 groups and
     each group gets its own 15 colours (k-means), each tile moving to the group that draws it best, 6 rounds;
     colours snapped to the GBA's 5-bit steps.
Writes battle_space_bg.png (240x160 indexed: palette p colour c at index 16p+c, c never 0) and
work/battle_bg_preview.png (AI | game | game with the text box and two Pokemon, 3x). Run from the repo root:
py -I jade/art/drafts/space/battle_bg.py
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import space_bg  # noqa: E402

D = Path("jade/art/drafts/space")
# User, 2026-12-31: a version with more of the Earth, to be used as it is (no shift, no backfill, no watermark)
SRC = D / "src" / "space_earth_full.png"
FULL = True
SKY = D / "src" / "space_ai.png"
OUT = D / "battle_space_bg.png"
PREVIEW = D / "work" / "battle_bg_preview.png"
W, H = 240, 160
SHIFT = 0 if FULL else 36   # source rows dropped from the top: the Earth's lower edge meets the battle bar (user, 2026-12-31:
                    # with the old 112 the repeated rows showed as streaks above the new UI's shorter bar)
BOX = 124           # the battle UI's bar (goal 29) starts here (its frame's top row)
NPAL, NC = 3, 15


def lum(c):
    c = np.asarray(c, float)
    return 0.299 * c[..., 0] + 0.587 * c[..., 1] + 0.114 * c[..., 2]


def sample(path):
    im = np.array(Image.open(path).convert("RGB")).astype(int)
    cs = im.shape[1] / W
    g = np.zeros((H, W, 3), int)
    for y in range(H):
        for x in range(W):
            y0, y1 = int(y * cs + 1.2), int((y + 1) * cs - 1.2)
            x0, x1 = int(x * cs + 1.2), int((x + 1) * cs - 1.2)
            g[y, x] = np.median(im[y0:y1, x0:x1].reshape(-1, 3), 0)
    return g


def kmeans(px, k, it=40):
    order = np.argsort(lum(px))
    cent = px[order[np.linspace(0, len(px) - 1, k).astype(int)]].astype(float)
    for _ in range(it):
        lab = np.argmin(((px[:, None, :] - cent[None]) ** 2).sum(2), 1)
        for j in range(k):
            if (lab == j).any():
                cent[j] = px[lab == j].mean(0)
    return cent


def main():
    g = sample(SRC)
    if FULL:
        sky = None
    # the cutscene sky patches the watermark; without it (git-ignored, not on every machine) the image's own sky does
    else:
        sky = sample(SKY) if SKY.exists() else g.copy()
    if sky is not None:
        # the image's own sky: copy from the right, where the limb is lower (from the left came the glow's blue)
        patch_dx = space_bg.PATCH_DX if SKY.exists() else 12
        # the cutscene image's sky, with its watermark patched like space_bg.py does
        x0, x1, y0, y1 = space_bg.MARK
        box = sky[y0:y1, x0:x1]
        m = (lum(box) > 70) & ((box.max(2) - box.min(2)) < 45)
        grown = m.copy()
        grown[1:] |= m[:-1]
        grown[:-1] |= m[1:]
        grown[:, 1:] |= m[:, :-1]
        grown[:, :-1] |= m[:, 1:]
        for y, x in zip(*np.where(grown)):
            sky[y + y0, x + x0] = sky[y + y0, min(W - 1, x + x0 + patch_dx)]
        # the same sparkle here: grey cells near it that the Earth image has and the clean sky doesn't
        b = g[y0:y1, x0:x1]
        mark = (lum(b) > 70) & ((b.max(2) - b.min(2)) < 45)
        mg = mark.copy()
        mg[1:] |= mark[:-1]
        mg[:-1] |= mark[1:]
        mg[:, 1:] |= mark[:, :-1]
        mg[:, :-1] |= mark[:, 1:]
        n = 0
        for y, x in zip(*np.where(mg)):
            g[y + y0, x + x0] = sky[y + y0, x + x0]
            n += 1
        print(f"watermark: {n} cells from the cutscene sky")
    # layout: source rows SHIFT.. above the box, then the last rows repeated under it
    scr = np.zeros_like(g)
    scr[:H - SHIFT] = g[SHIFT:]
    scr[H - SHIFT:] = g[H - 1][None]
    # three palettes, chosen per tile
    tiles = [(ty, tx) for ty in range(H // 8) for tx in range(W // 8)]
    tpx = {t: scr[t[0] * 8:t[0] * 8 + 8, t[1] * 8:t[1] * 8 + 8].reshape(-1, 3).astype(float) for t in tiles}
    # start: by how bright and how blue/green the tile is (sky, the glow, the Earth)
    feat = {t: (lum(p).mean(), (p[:, 2] - p[:, 0]).mean()) for t, p in tpx.items()}
    grp = {t: (0 if f[0] < 40 else (1 if f[1] > 60 and f[0] > 90 else 2)) for t, f in feat.items()}
    for _ in range(6):
        pals = []
        for k in range(NPAL):
            px = np.vstack([tpx[t] for t in tiles if grp[t] == k] or [np.zeros((1, 3))])
            pals.append(np.clip(np.round(kmeans(px, NC) / 8) * 8, 0, 248))
        for t in tiles:
            errs = [((tpx[t][:, None, :] - p[None]) ** 2).sum(2).min(1).sum() for p in pals]
            grp[t] = int(np.argmin(errs))
    idx = np.zeros((H, W), np.uint8)
    for t in tiles:
        p = pals[grp[t]]
        lab = np.argmin(((tpx[t][:, None, :] - p[None]) ** 2).sum(2), 1)
        idx[t[0] * 8:t[0] * 8 + 8, t[1] * 8:t[1] * 8 + 8] = (grp[t] * 16 + 1 + lab).reshape(8, 8)
    flat = []
    for p in pals:
        flat += [0, 0, 0] + [int(v) for c in p for v in c]
    out = Image.fromarray(idx, "P")
    out.putpalette(flat + [0] * (768 - len(flat)))
    out.save(OUT)
    counts = [sum(1 for t in tiles if grp[t] == k) for k in range(NPAL)]
    uniq = len({idx[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8].tobytes() for ty, tx in tiles if ty * 8 < BOX})
    print(f"{OUT}: tiles per palette {counts}; {uniq} distinct tiles above the text box")
    # preview: AI | game | game with the text box and Rayquaza (back) vs Deoxys (front)
    game = out.convert("RGBA")
    mock = game.copy()
    for path, pal, pos in (("graphics/pokemon/deoxys/anim_front.png", "graphics/pokemon/deoxys/normal.pal", (144, 8)),
                           ("graphics/pokemon/rayquaza/back.png", "graphics/pokemon/rayquaza/normal.pal", (40, 48))):
        sp = Image.open(path)
        cols = [tuple(int(v) for v in l.split()) for l in Path(pal).read_text().splitlines()[3:19]]
        a = np.array(sp)[:64, :64]
        rgba = np.zeros((64, 64, 4), np.uint8)
        for i, c in enumerate(cols):
            rgba[a == i] = c + (0 if i == 0 else 255,)
        mock.alpha_composite(Image.fromarray(rgba), pos)
    box = Image.new("RGBA", (W, H - BOX), (40, 80, 104, 255))
    mock.alpha_composite(box, (0, BOX))
    ai = Image.open(SRC).convert("RGB").resize((W * 3, H * 3), Image.LANCZOS)
    sheet = Image.new("RGB", (W * 9 + 32, H * 3), (40, 40, 40))
    sheet.paste(ai, (0, 0))
    sheet.paste(game.convert("RGB").resize((W * 3, H * 3), Image.NEAREST), (W * 3 + 16, 0))
    sheet.paste(mock.convert("RGB").resize((W * 3, H * 3), Image.NEAREST), (W * 6 + 32, 0))
    sheet.save(PREVIEW)
    print(PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

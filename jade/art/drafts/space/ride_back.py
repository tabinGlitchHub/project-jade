"""The player riding Rayquaza seen from behind (Theta chapter art A7) and its Dragon Rush frame (the meteor run's boost,
T5b), from the user's two AI images: lower-resolution candidates for the user to approve.

Sources (git-ignored): src/ride_ai.png and src/ride_rush_ai.png, 1024x1024 on white, drawn on a 4-pixel grid
(256x256 cells); the figure is 86x180 cells, far bigger than any sprite, so it is scaled down:
  1. each cell -> the median of its inside;
  2. background: the near-white cells joined to the border (the rush image's faint watermark text is near-white
     too, so it goes with it);
  3. both images cropped to the same box (the plain figure's), scaled by area average (transparent cells don't
     bleed in), a cell kept where at least half of it is figure;
  4. one palette for both frames (they swap in the meteor run): transparent + 15, k-means over the full-size
     colours (not the averaged ones, which wash small sizes out) started from the most distinct colours so the
     yellow rings, the red bands, the suit and the aura keep their own; at 64 tall the palette's contrast and
     saturation are also raised a little; snapped to the GBA's 5-bit steps;
  5. cleanup: a lone pixel whose 4 neighbours agree takes their colour (not dark or saturated ones); the
     silhouette edge is the outline colour;
  6. the greens and reds take vanilla Rayquaza's shades (the aura's colours stay), and the suit is outlined where
     it meets the body (user, 2026-12-25).
Sizes (RIDE_H): Rayquaza 64 tall (overworld scale, like the 64x64 vanilla Rayquaza and 16x32 Brendan), 96 and 128
tall (candidates for the meteor run; the user found 128 a bit big). Writes ride_back_<h>.png (plain | rush) and work/ride_back_preview.png. Run from the repo root:
py -I jade/art/drafts/space/ride_back.py
"""
import sys
from collections import deque
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
SRCS = {"plain": D / "src" / "ride_ai.png", "rush": D / "src" / "ride_rush_ai.png"}
PREVIEW = D / "work" / "ride_back_preview.png"
N = 256
CELL = 4
BG = (115, 197, 164)
NCOL = 15
RIDE_H = (64, 96, 128)


def lum(c):
    c = np.asarray(c, float)
    return 0.299 * c[..., 0] + 0.587 * c[..., 1] + 0.114 * c[..., 2]


def sample(path):
    im = np.array(Image.open(path).convert("RGB")).astype(int)
    g = np.zeros((N, N, 3), int)
    for y in range(N):
        for x in range(N):
            g[y, x] = np.median(im[y * CELL + 1:y * CELL + 3, x * CELL + 1:x * CELL + 3].reshape(-1, 3), 0)
    white = (g.min(2) > 222) & ((g.max(2) - g.min(2)) < 30)
    bg = np.zeros((N, N), bool)
    q = deque()
    for i in range(N):
        for p in ((0, i), (N - 1, i), (i, 0), (i, N - 1)):
            if white[p] and not bg[p]:
                bg[p] = True
                q.append(p)
    while q:
        y, x = q.popleft()
        for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            Y, X = y + a, x + b
            if 0 <= Y < N and 0 <= X < N and not bg[Y, X] and white[Y, X]:
                bg[Y, X] = True
                q.append((Y, X))
    # specks: figure cells with fewer than 2 figure neighbours are background (watermark crumbs, aura dust)
    fig = ~bg
    nb = sum(np.roll(np.roll(fig, a, 0), b, 1) for a in (-1, 0, 1) for b in (-1, 0, 1)) - fig
    fig &= nb >= 2
    return g, fig


def scale(g, fig, box, s):
    """Area-average the cells inside box (y0, y1, x0, x1) by factor s."""
    y0, y1, x0, x1 = box
    rgb = g[y0:y1, x0:x1].astype(float)
    a = fig[y0:y1, x0:x1].astype(float)
    h, w = a.shape
    H, W = max(1, round(h * s)), max(1, round(w * s))
    pre = Image.fromarray(np.uint8(np.clip(rgb * a[..., None], 0, 255)))
    pre = np.array(pre.resize((W, H), Image.BOX)).astype(float)
    al = np.array(Image.fromarray(np.uint8(a * 255)).resize((W, H), Image.BOX)).astype(float) / 255
    out = pre / np.maximum(al[..., None], 1e-6)
    return np.clip(out, 0, 255), al >= 0.5


CONTRAST_UP_TO = 64     # sizes this small also get the palette's contrast and saturation raised
CONTRAST, SATURATION = 1.15, 1.2


def contrast(pal):
    """Raises the palette's contrast around mid grey and its saturation (small sprites read as flat otherwise)."""
    pal = np.asarray(pal, float)
    l = lum(pal)[:, None]
    pal = l + (pal - l) * SATURATION
    pal = 128 + (pal - 128) * CONTRAST
    return np.clip(pal, 0, 255)


def kmeans(px, k, it=60):
    w = np.array([0.30, 0.59, 0.11]) ** 0.5
    pw = px * w
    cent = [pw[np.argmin(pw.sum(1))]]
    d = ((pw - cent[0]) ** 2).sum(1)
    for _ in range(k - 1):
        cent.append(pw[np.argmax(d)])
        d = np.minimum(d, ((pw - cent[-1]) ** 2).sum(1))
    cent = np.array(cent, float)
    for _ in range(it):
        lab = np.argmin(((pw[:, None, :] - cent[None]) ** 2).sum(2), 1)
        for j in range(k):
            if (lab == j).any():
                cent[j] = pw[lab == j].mean(0)
    return cent / w


def tidy(idx, pal, outline):
    H, W = idx.shape
    new = idx.copy()
    for y in range(1, H - 1):
        for x in range(1, W - 1):
            v = idx[y, x]
            if v < 0:
                continue
            c = pal[v]
            if lum(c) < 70 or max(c) - min(c) > 90:
                continue
            nb = [idx[y - 1, x], idx[y + 1, x], idx[y, x - 1], idx[y, x + 1]]
            if v not in nb and nb.count(nb[0]) == 4 and nb[0] >= 0:
                new[y, x] = nb[0]
    fig = new >= 0
    for y in range(H):
        for x in range(W):
            if fig[y, x] and any(not (0 <= y + a < H and 0 <= x + b < W) or not fig[y + a, x + b]
                                 for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                if lum(pal[new[y, x]]) > 60 and max(pal[new[y, x]]) - min(pal[new[y, x]]) < 150:
                    new[y, x] = outline
    return new


# vanilla Rayquaza's greens and reds (npc_3.pal, dark to light), plus a highlight in the same hue for a 4th step
# (user, 2026-12-25: "can we make the generated have the same green and red base shade?")
VANILLA_GREEN = [(16, 57, 0), (65, 123, 0), (115, 189, 0), (176, 224, 64)]
VANILLA_RED = [(82, 16, 0), (148, 57, 41), (205, 98, 74), (240, 152, 120)]


def hue(c):
    r, g, b = (v / 255 for v in c)
    mx, mn = max(r, g, b), min(r, g, b)
    if mx == mn:
        return None, 0.0
    d = mx - mn
    h = ((g - b) / d % 6) if mx == r else ((b - r) / d + 2) if mx == g else ((r - g) / d + 4)
    return h * 60, d / mx


def vanilla_tone(pal, skip=()):
    """Each saturated green and red ramp of the palette, dark to light, takes vanilla Rayquaza's colours (3 steps:
    vanilla's 3; 4: the highlight too). skip: entries left alone (the Dragon Rush aura's cyans and lilacs).
    Returns the new palette and the green and red entries."""
    pal = [tuple(int(v) for v in c) for c in pal]
    greens, reds = [], []
    for i, c in enumerate(pal):
        h, sat = hue(c)
        if i in skip or h is None or sat <= 0.35:
            continue
        if 90 <= h <= 185:
            greens.append(i)
        elif h >= 310 or h <= 20:
            reds.append(i)
    for ramp, colours in ((greens, VANILLA_GREEN), (reds, VANILLA_RED)):
        ramp.sort(key=lambda i: lum(pal[i]))
        for k, i in enumerate(ramp):
            pal[i] = colours[min(len(colours) - 1, k if len(ramp) <= len(colours) else
                                 round(k * (len(colours) - 1) / (len(ramp) - 1)))]
    return np.array(pal, int), greens, reds


def suit_box(idx, pal):
    """The rider's box: around the suit's whites and pale greys (light, unsaturated), one pixel bigger."""
    light = [i for i, c in enumerate(pal) if lum(c) > 150 and hue(c)[1] < 0.2]
    if not len(light):
        raise ValueError("no suit colours")
    ys, xs = np.where(np.isin(idx, light))
    return ys.min() - 1, ys.max() + 2, xs.min() - 1, xs.max() + 2


def outline_suit(idx, pal, greens, box, outline=0, aura=()):
    """Inside the rider's box (outside it, the same greys shade the coil), user 2026-12-25 ("the player in space suit
    lacks borders/black lines", then "some noise and holes in the player's butt area"):
      - the aura's lilacs and cyans (Dragon Rush's, not its whites) take the nearest other colour;
      - a green pixel with suit on both sides (up and down, or left and right) is one of the suit's seams, which the
        palette put on a green: it becomes the outline colour;
      - the suit's light edge where it touches Rayquaza's mid or light green (or its yellow rings) becomes the outline
        colour, as the silhouette's is."""
    sat = [hue(c)[1] for c in pal]
    # the aura's own hues (lilac, cyan); its whites and cool greys are the suit's too
    aura = {i for i in aura if sat[i] >= 0.2 and not 200 <= (hue(pal[i])[0] or 0) <= 240}
    keep = [i for i in range(len(pal)) if i not in aura]
    body = {i for i in greens if lum(pal[i]) > 60} | {i for i, c in enumerate(pal) if hue(c)[0] is not None
                                                       and 40 <= hue(c)[0] < 90 and sat[i] > 0.35}
    light = {i for i, c in enumerate(pal) if i != outline and i not in aura and lum(c) > 130 and sat[i] < 0.3}
    suit = light | {i for i, c in enumerate(pal) if i != outline and lum(c) > 60 and sat[i] < 0.3}
    y0, y1, x0, x1 = (max(0, box[0]), min(idx.shape[0], box[1]), max(0, box[2]), min(idx.shape[1], box[3]))
    H, W = idx.shape
    new = idx.copy()

    def at(y, x):
        return new[y, x] if 0 <= y < H and 0 <= x < W else -1

    for y in range(y0, y1):
        for x in range(x0, x1):
            if new[y, x] in aura:
                c = pal[new[y, x]]
                new[y, x] = min(keep, key=lambda i: ((pal[i] - c) ** 2).sum())
    for y in range(y0, y1):
        for x in range(x0, x1):
            if new[y, x] in greens and ((at(y - 1, x) in suit and at(y + 1, x) in suit)
                                        or (at(y, x - 1) in suit and at(y, x + 1) in suit)):
                new[y, x] = outline
    edge = new.copy()
    for y in range(y0, y1):
        for x in range(x0, x1):
            if new[y, x] in light and any(at(y + a, x + b) in body for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                edge[y, x] = outline
    return edge


def main():
    data = {k: sample(p) for k, p in SRCS.items()}
    ys, xs = np.where(data["plain"][1])
    body = (ys.min(), ys.max() + 1, xs.min(), xs.max() + 1)
    ys2, xs2 = np.where(data["rush"][1])
    # the rush frame: same scale and the same body position, wider for the aura
    cx = (body[2] + body[3]) / 2
    half = max(cx - xs2.min(), xs2.max() + 1 - cx)
    rush_box = (min(body[0], ys2.min()), max(body[1], ys2.max() + 1), int(cx - half), int(cx + half + 0.5))
    sheets = []
    for h in RIDE_H:
        s = h / (body[1] - body[0])
        plain, pm = scale(*data["plain"], body, s)
        rush, rm = scale(*data["rush"], rush_box, s)
        # the palette comes from the full-size colours, not the averaged ones: averaging blends the greens with the
        # outline and the suit and washes small sizes out (user, 2026-12-25: "the 64 version looks washed out")
        px = np.vstack([data["plain"][0][data["plain"][1]], data["rush"][0][data["rush"][1]]]).astype(float)
        pal = kmeans(px, NCOL)
        if h <= CONTRAST_UP_TO:
            pal = contrast(pal)
        pal = np.clip(np.round(pal / 8) * 8, 0, 248).astype(int)
        pal = pal[np.argsort(lum(pal))]
        outline = 0
        frames = []
        for img, m in ((plain, pm), (rush, rm)):
            idx = np.argmin(((img[:, :, None, :] - pal[None, None]) ** 2).sum(3), 2)
            idx[~m] = -1
            frames.append(tidy(idx, pal, outline))
        # vanilla's greens and reds, the aura's colours (mostly in the rush frame) left alone; the suit outlined,
        # its box found in the plain frame and moved by the rush frame's offset
        use = [np.bincount(f[f >= 0].ravel(), minlength=NCOL) for f in frames]
        aura = {i for i in range(NCOL) if use[1][i] > 3 * use[0][i]}
        pal, greens, _ = vanilla_tone(pal, aura)
        box = suit_box(frames[0], pal)
        dy, dx = round((body[0] - rush_box[0]) * s), round((body[2] - rush_box[2]) * s)
        frames[0] = outline_suit(frames[0], pal, greens, box, outline, aura)
        frames[1] = outline_suit(frames[1], pal, greens, (box[0] + dy, box[1] + dy, box[2] + dx, box[3] + dx), outline,
                                 aura)
        # canvases: plain W rounded up to 16, rush likewise; both h tall (+ the rush's extra rows above)
        def canvas(f, cw, ch, oy):
            c = np.full((ch, cw), -1)
            fh, fw = f.shape
            ox = (cw - fw) // 2
            c[oy:oy + fh, max(0, ox):max(0, ox) + min(fw, cw)] = f[:, max(0, -ox):max(0, -ox) + min(fw, cw)]
            return c
        pw = -(-frames[0].shape[1] // 16) * 16
        rw = -(-frames[1].shape[1] // 16) * 16
        ch = -(-max(frames[0].shape[0], frames[1].shape[0]) // 16) * 16
        a = canvas(frames[0], pw, ch, ch - frames[0].shape[0])
        b = canvas(frames[1], rw, ch, ch - frames[1].shape[0])
        strip = np.hstack([a, b])
        img = Image.fromarray(np.where(strip >= 0, strip + 1, 0).astype(np.uint8), "P")
        img.putpalette(list(BG) + [int(v) for c in pal for v in c] + [0] * (768 - 48))
        img.save(D / f"ride_back_{h}.png")
        sheets.append(img)
        print(f"ride_back_{h}.png: plain {pw}x{ch} (figure {frames[0].shape[1]}x{frames[0].shape[0]}), "
              f"rush {rw}x{ch} (figure {frames[1].shape[1]}x{frames[1].shape[0]})")
    # preview: each size at 4x on space blue, with vanilla Brendan (16x32) and Rayquaza (64x64) for scale
    ref = [Image.open("graphics/object_events/pics/people/brendan/walking.png").crop((16, 0, 32, 32)),
           Image.open("graphics/object_events/pics/pokemon_old/rayquaza_still.png")]
    items = ref + sheets
    W = sum(i.size[0] for i in items) + 8 * len(items)
    Hh = max(i.size[1] for i in items)
    can = Image.new("RGBA", (W, Hh), (16, 16, 40, 255))
    x = 0
    for i in items:
        a = np.array(i.convert("RGBA"))
        a[np.array(i) == 0, 3] = 0
        can.alpha_composite(Image.fromarray(a), (x, Hh - i.size[1]))
        x += i.size[0] + 8
    can.convert("RGB").resize((W * 4, Hh * 4), Image.NEAREST).save(PREVIEW)
    print(PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

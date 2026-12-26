"""Mega Rayquaza's cutscene art for T6 draft B (Theta chapter), from the user's five AI images (2026-12-25):
side views before and after Mega Evolution (the transformation), two Dragon Ascent dash frames (the hit), and Mega
Rayquaza from behind (the face-off with Theta-Deoxys). The player rides on all of them.

Sources (git-ignored): src/mega_side_before_ai.png, mega_side_after_ai.png, mega_dash1_ai.png, mega_dash2_ai.png,
mega_back_ai.png, 1024x1024 on white. Steps, as ride_back.py's:
  1. 4-pixel cells (median), the white joined to the border is background; so is enclosed white that is pure white
     (median >= 251 in every channel: the coil's loops, the gap under the neck), while the suit's whites are greyer;
  2. area-average scale to the height in SIZES;
  3. palette: k-means over the full-size colours (15, transparent + 15; the dash frames, too colourful for one
     palette, get three, one per 8x8 tile, as a BG layer would), contrast lift, 5-bit snap; lone pixels tidied, silhouette
     outlined;
  4. tone: the "before" view takes vanilla Rayquaza's overworld greens and reds (as the ride it follows on from); the
     Mega views take Mega Rayquaza's battle palette (graphics/pokemon/rayquaza/mega/normal.pal: its greens, golds and
     darks), as the battle that follows them;
  5. the suit outlined where it meets the body (ride_back.outline_suit);
  6. despeckle: stray dark pixels, near-white fringe pixels and specks (the AI image's soft edges).
Writes mega_<name>_<h>.png (indexed; index 0 transparent; the dash frames' palettes in rows of 16) and
work/mega_draft_preview.png. Run from the repo root: py -I jade/art/drafts/space/mega_draft.py
"""
import sys
from collections import deque
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
sys.path.insert(0, str(D.resolve()))
import ride_back as rb  # noqa: E402

SIZES = {"side_before": 120, "side_after": 120, "dash1": 136, "dash2": 136, "back": 112}
TWO_PALETTES = {"dash1", "dash2"}
PREVIEW = D / "work" / "mega_draft_preview.png"

# tone ramps, dark to light, by hue range (degrees) and minimum saturation
OVERWORLD = {"green": ((90, 185), rb.VANILLA_GREEN), "red": ((310, 20), rb.VANILLA_RED)}
MEGA = {"green": ((90, 185), [(40, 80, 64), (72, 128, 112), (88, 184, 136), (144, 216, 176)]),
        "gold": ((12, 70), [(96, 64, 24), (216, 144, 24), (224, 152, 32), (232, 208, 64)]),
        "red": ((320, 11), [(112, 48, 56), (248, 56, 72)])}


def holes(g, fig):
    white = (g.min(2) > 222) & ((g.max(2) - g.min(2)) < 30) & fig
    seen = np.zeros_like(white)
    n = white.shape[0]
    for y0, x0 in zip(*np.where(white)):
        if seen[y0, x0]:
            continue
        seen[y0, x0] = True
        q, cells = deque([(y0, x0)]), []
        while q:
            y, x = q.popleft()
            cells.append((y, x))
            for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                Y, X = y + a, x + b
                if 0 <= Y < n and 0 <= X < n and white[Y, X] and not seen[Y, X]:
                    seen[Y, X] = True
                    q.append((Y, X))
        if np.median(np.array([g[c] for c in cells]), 0).min() >= 251:
            for c in cells:
                fig[c] = False
    return fig


def in_hue(h, rng):
    lo, hi = rng
    return lo <= h <= hi if lo <= hi else (h >= lo or h <= hi)


def tone(pal, ramps):
    """Each ramp's saturated entries, dark to light, take its colours. Returns the palette and the green entries."""
    pal = [tuple(int(v) for v in c) for c in pal]
    found = {k: [] for k in ramps}
    for i, c in enumerate(pal):
        h, sat = rb.hue(c)
        if h is None or sat <= 0.35:
            continue
        for k, (rng, _) in ramps.items():
            if in_hue(h, rng):
                found[k].append(i)
                break
    for k, ramp in found.items():
        colours = ramps[k][1]
        ramp.sort(key=lambda i: rb.lum(pal[i]))
        for j, i in enumerate(ramp):
            pal[i] = colours[min(len(colours) - 1, j if len(ramp) <= len(colours) else
                                 round(j * (len(colours) - 1) / (len(ramp) - 1)))]
    return np.array(pal, int), found.get("green", [])


def despeckle(idx, cols, clear):
    """Stray dark pixels (user, 2026-12-25: "there are some stray black pixels"): a dark pixel (lum < 70) with at most
    one dark 8-neighbour (a fleck, not part of an outline run) becomes transparent on the silhouette's edge (the AI
    image's soft dark edges along the streamers and swirls) and its neighbours' commonest colour inside; a near-white
    pixel on the edge becomes transparent (user: "stray white pixels especially at the edge of mega rayquaza's dragon
    ascent": the swirls' fringe into the white background; the suit is outlined, so its whites are never on the
    edge); a figure pixel with at most one figure 8-neighbour (a speck) becomes transparent. Outline runs
    and the eyes keep their colour. idx: colour ids, cols: id -> RGB, clear: the transparent id."""
    for _ in range(4):
        H, W = idx.shape
        fig = idx != clear
        rgb = cols[np.where(fig, idx, 0)].astype(int)
        dark = fig & (rb.lum(rgb) < 70)
        pale = fig & (rb.lum(rgb) > 225) & (rgb.max(2) - rgb.min(2) < 36)
        new = idx.copy()
        for y in range(H):
            for x in range(W):
                if not fig[y, x]:
                    continue
                y0, y1, x0, x1 = max(0, y - 1), min(H, y + 2), max(0, x - 1), min(W, x + 2)
                nfig = fig[y0:y1, x0:x1].sum() - 1
                if nfig <= 1:
                    new[y, x] = clear
                    continue
                edge = any(not (0 <= y + a < H and 0 <= x + b < W) or not fig[y + a, x + b]
                           for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)))
                if pale[y, x] and edge:
                    new[y, x] = clear
                    continue
                if not dark[y, x]:
                    continue
                ndark = dark[y0:y1, x0:x1].sum() - 1
                if ndark <= 1 and edge:
                    new[y, x] = clear
                elif ndark <= 1:
                    nb = [idx[y + a, x + b] for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))
                          if 0 <= y + a < H and 0 <= x + b < W and fig[y + a, x + b] and not dark[y + a, x + b]]
                    if nb:
                        new[y, x] = max(set(nb), key=nb.count)
        idx = new
    return idx


def quantize(img, m, px, ncol, small):
    pal = rb.kmeans(px, ncol)
    if small:
        pal = rb.contrast(pal)
    pal = np.clip(np.round(pal / 8) * 8, 0, 248).astype(int)
    pal = pal[np.argsort(rb.lum(pal))]
    idx = np.argmin(((img[:, :, None, :] - pal[None, None]) ** 2).sum(3), 2)
    idx[~m] = -1
    return idx, pal


def one(name):
    g, fig = rb.sample(D / "src" / f"mega_{name}_ai.png")
    fig = holes(g, fig)
    ys, xs = np.where(fig)
    box = (ys.min(), ys.max() + 1, xs.min(), xs.max() + 1)
    h = SIZES[name]
    img, m = rb.scale(g, fig, box, h / (box[1] - box[0]))
    px = g[fig].astype(float)
    ramps = OVERWORLD if name == "side_before" else MEGA
    if name not in TWO_PALETTES:
        idx, pal = quantize(img, m, px, rb.NCOL, True)
        idx = rb.tidy(idx, pal, 0)
        idx = despeckle(idx, pal, -1)
        pal, greens = tone(pal, ramps)
        try:
            idx = rb.outline_suit(idx, pal, greens, rb.suit_box(idx, pal))
        except ValueError:
            pass
        out = Image.fromarray(np.where(idx >= 0, idx + 1, 0).astype(np.uint8), "P")
        out.putpalette(list(rb.BG) + [int(v) for c in pal for v in c] + [0] * (768 - 48))
    else:
        # three palettes, one per 8x8 tile (the body's, the effects', the suit's); tiles go to the one that draws
        # them best, a few rounds
        H, W = m.shape
        Hp, Wp = -(-H // 8) * 8, -(-W // 8) * 8
        im2 = np.zeros((Hp, Wp, 3))
        m2 = np.zeros((Hp, Wp), bool)
        im2[:H, :W], m2[:H, :W] = img, m
        tiles = [(ty, tx) for ty in range(Hp // 8) for tx in range(Wp // 8)
                 if m2[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8].any()]
        tpx = {t: im2[t[0] * 8:t[0] * 8 + 8, t[1] * 8:t[1] * 8 + 8][m2[t[0] * 8:t[0] * 8 + 8, t[1] * 8:t[1] * 8 + 8]]
               for t in tiles}
        sat = lambda p: (p.max(1) - p.min(1)).mean()  # noqa: E731
        # three groups to start: the body (dark or mid), the effects (light and saturated: swirls, streamers) and the
        # suit (light and grey), so the suit keeps its whites (user, 2026-12-25: the second frame's suit looked lilac
        # when it shared the swirls' palette)
        grp = {t: 2 if rb.lum(tpx[t]).mean() > 150 and sat(tpx[t]) < 25 else
               0 if rb.lum(tpx[t]).mean() < 120 or sat(tpx[t]) < 40 else 1 for t in tiles}
        for _ in range(5):
            pals = []
            for k in range(3):
                pk = np.vstack([tpx[t] for t in tiles if grp[t] == k] or [np.zeros((1, 3))])
                p = np.clip(np.round(rb.contrast(rb.kmeans(pk, rb.NCOL, 30)) / 8) * 8, 0, 248).astype(int)
                pals.append(p[np.argsort(rb.lum(p))])
            for t in tiles:
                grp[t] = int(np.argmin([((tpx[t][:, None] - p[None]) ** 2).sum(2).min(1).sum() for p in pals]))
        pals = [tone(p, MEGA)[0] for p in pals]
        idx = np.zeros((Hp, Wp), np.uint8)
        for t in tiles:
            p = pals[grp[t]]
            blk = im2[t[0] * 8:t[0] * 8 + 8, t[1] * 8:t[1] * 8 + 8]
            lab = np.argmin(((blk[:, :, None] - p[None, None]) ** 2).sum(3), 2)
            msk = m2[t[0] * 8:t[0] * 8 + 8, t[1] * 8:t[1] * 8 + 8]
            idx[t[0] * 8:t[0] * 8 + 8, t[1] * 8:t[1] * 8 + 8] = np.where(msk, grp[t] * 16 + 1 + lab, 0)
        cols = np.vstack([np.vstack([np.array(rb.BG)[None], p]) for p in pals])
        idx = np.where(idx % 16 == 0, 0, idx)
        idx = despeckle(idx.astype(int), cols, 0).astype(np.uint8)
        out = Image.fromarray(idx, "P")
        flat = []
        for p in pals:
            flat += list(rb.BG) + [int(v) for c in p for v in c]
        out.putpalette(flat + [0] * (768 - len(flat)))
    path = D / f"mega_{name}_{h}.png"
    out.save(path)
    print(f"{path}: {out.size[0]}x{out.size[1]}")
    return out


def rgba(im):
    a = np.array(im.convert("RGBA"))
    a[np.array(im) % 16 == 0, 3] = 0
    return Image.fromarray(a)


def main():
    outs = [rgba(one(n)) for n in SIZES]
    W = sum(o.size[0] for o in outs) + 8 * (len(outs) + 1)
    H = max(o.size[1] for o in outs) + 8
    can = Image.new("RGBA", (W, H), (16, 16, 40, 255))
    x = 8
    for o in outs:
        can.alpha_composite(o, (x, H - 4 - o.size[1]))
        x += o.size[0] + 8
    can.convert("RGB").resize((W * 3, H * 3), Image.NEAREST).save(PREVIEW)
    print(PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

"""The player on Rayquaza, coiled, seen from behind: the overworld object for the take-off (Theta chapter T5, A7).

The flying ride (ride_back_64.png) is cut off halfway down at overworld size; the user sent a coiled pose for when the
player gets on (2026-12-25: "use this coiled version I generated, downscale it to similar style and tone").

Source (git-ignored): src/ride_coiled_ai.png, 1024x1024 on white, on the same 4-pixel grid as the other rides. It goes
through ride_back.py's steps unchanged (cell median, background flood, area average, k-means palette from the full-size
colours with the 64-size contrast lift, 5-bit snap, lone-pixel cleanup, outlined silhouette), plus one step: the white
inside the coil's loop is background too, and, as in ride_back.py, the greens and reds
take vanilla Rayquaza's shades and the suit is outlined where it meets the body. Scaled so the figure fits 64x64, the vanilla Rayquaza's frame. Writes ride_coiled_64.png (64x64, indexed, index 0 transparent) and
work/ride_coiled_preview.png. ride_ow.py turns it into the object's pic and palette. Run from the repo root:
py -I jade/art/drafts/space/ride_coiled.py
"""
import sys
from collections import deque
from pathlib import Path

import numpy as np
from PIL import Image

D = Path("jade/art/drafts/space")
sys.path.insert(0, str(D.resolve()))
import ride_back as rb  # noqa: E402

SRC = D / "src" / "ride_coiled_ai.png"
OUT = D / "ride_coiled_64.png"
PREVIEW = D / "work" / "ride_coiled_preview.png"
SIZE = 64
HOLE_TOP = 130      # cell row: enclosed white below it (the coil's loop, the gap by the right arm) is background;
                    # above it, enclosed white is the suit and helmet


def holes(g, fig):
    """Enclosed white cells the border flood can't reach: those wholly below HOLE_TOP join the background."""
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
        if min(c[0] for c in cells) >= HOLE_TOP:
            for c in cells:
                fig[c] = False
    return fig


def main():
    g, fig = rb.sample(SRC)
    fig = holes(g, fig)
    ys, xs = np.where(fig)
    box = (ys.min(), ys.max() + 1, xs.min(), xs.max() + 1)
    s = SIZE / max(box[1] - box[0], box[3] - box[2])
    img, m = rb.scale(g, fig, box, s)
    pal = rb.contrast(rb.kmeans(g[fig].astype(float), rb.NCOL))
    pal = np.clip(np.round(pal / 8) * 8, 0, 248).astype(int)
    pal = pal[np.argsort(rb.lum(pal))]
    idx = np.argmin(((img[:, :, None, :] - pal[None, None]) ** 2).sum(3), 2)
    idx[~m] = -1
    idx = rb.tidy(idx, pal, 0)
    pal, greens, reds = rb.vanilla_tone(pal)
    idx = rb.outline_suit(idx, pal, greens, rb.suit_box(idx, pal))
    fh, fw = idx.shape
    c = np.full((SIZE, SIZE), -1)
    c[SIZE - fh:, (SIZE - fw) // 2:(SIZE - fw) // 2 + fw] = idx      # bottom-aligned, centred
    out = Image.fromarray(np.where(c >= 0, c + 1, 0).astype(np.uint8), "P")
    out.putpalette(list(rb.BG) + [int(v) for col in pal for v in col] + [0] * (768 - 48))
    out.save(OUT)
    print(f"{OUT}: figure {fw}x{fh}")
    # preview at 4x on the summit's purple and on space blue, beside the flying ride and the vanilla Rayquaza
    items = [Image.open("graphics/object_events/pics/pokemon_old/rayquaza_still.png"),
             Image.open(D / "ride_back_64.png"), out]
    W = sum(i.size[0] for i in items) + 8 * (len(items) + 1)
    rows = []
    for bgc in ((104, 96, 136), (16, 16, 40)):
        can = Image.new("RGBA", (W, SIZE + 8), bgc + (255,))
        x = 8
        for i in items:
            a = np.array(i.convert("RGBA"))
            a[np.array(i) == 0, 3] = 0
            can.alpha_composite(Image.fromarray(a), (x, 4 + SIZE - i.size[1]))
            x += i.size[0] + 8
        rows.append(np.array(can.convert("RGB")))
    prev = Image.fromarray(np.vstack(rows))
    prev.resize((prev.size[0] * 4, prev.size[1] * 4), Image.NEAREST).save(PREVIEW)
    print(PREVIEW)


if __name__ == "__main__":
    sys.exit(main())

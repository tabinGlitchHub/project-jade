"""Shared pixel-icon engine for Project Jade's tools (start menu icons, item icons).

Shapes are sets of (x, y) pixels on a 24x24 grid; Icon paints them with 3-colour ramps (dark bottom/right edge,
light top/left edge) and adds a 1-pixel outline outside the silhouette, the Gen 3 item-icon look.
"""
from PIL import Image, ImageDraw

OUTLINE = (48, 40, 56)


# --- icon engine -------------------------------------------------------------------------------------------

def _mask(fn):
    im = Image.new("1", (24, 24), 0)
    fn(ImageDraw.Draw(im))
    return {(x, y) for y in range(24) for x in range(24) if im.getpixel((x, y))}


def rect(x0, y0, x1, y1):
    return _mask(lambda d: d.rectangle((x0, y0, x1, y1), fill=1))


def rrect(x0, y0, x1, y1, r):
    return _mask(lambda d: d.rounded_rectangle((x0, y0, x1, y1), radius=r, fill=1))


def ell(x0, y0, x1, y1):
    return _mask(lambda d: d.ellipse((x0, y0, x1, y1), fill=1))


def poly(pts):
    return _mask(lambda d: d.polygon(pts, fill=1))


def pattern(x0, y0, rows):
    return {(x0 + x, y0 + y) for y, row in enumerate(rows) for x, c in enumerate(row) if c == "#"}


class Icon:
    def __init__(self):
        self.px = {}
        self.post = {}

    def shade(self, mask, ramp):
        """ramp = (dark, base, light): bottom/right edge dark, top/left edge light."""
        dark, base, light = ramp
        for (x, y) in mask:
            if (x + 1, y) not in mask or (x, y + 1) not in mask:
                c = dark
            elif (x - 1, y) not in mask or (x, y - 1) not in mask:
                c = light
            else:
                c = base
            self.px[(x, y)] = c
        return self

    def solid(self, mask, colour, post=False):
        for p in mask:
            (self.post if post else self.px)[p] = colour
        return self

    def punch(self, mask):
        for p in mask:
            self.px.pop(p, None)
        return self

    def image(self):
        im = Image.new("RGBA", (24, 24), (0, 0, 0, 0))
        for (x, y), c in self.px.items():
            im.putpixel((x, y), c + (255,))
        for y in range(24):
            for x in range(24):
                if (x, y) in self.px:
                    continue
                if any((x + dx, y + dy) in self.px for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                    im.putpixel((x, y), OUTLINE + (255,))
        for (x, y), c in self.post.items():
            im.putpixel((x, y), c + (255,))
        return im


RED = ((176, 32, 40), (232, 64, 56), (248, 136, 120))
BLUE = ((40, 72, 160), (72, 120, 216), (136, 176, 240))
STEEL = ((96, 104, 120), (160, 168, 184), (216, 224, 232))
SILVER = ((96, 104, 136), (152, 168, 200), (208, 216, 240))
WHITE = ((168, 176, 200), (232, 232, 240), (255, 255, 255))
BROWN = ((120, 72, 40), (176, 112, 64), (216, 160, 104))
GREEN = ((40, 136, 64), (88, 192, 96), (168, 240, 152))
YELLOW = ((200, 144, 32), (248, 208, 64), (248, 240, 160))
CYAN = ((40, 120, 160), (88, 184, 216), (168, 232, 248))
SCREEN = ((88, 152, 96), (136, 200, 136), (184, 232, 168))
TAN = ((168, 112, 56), (224, 168, 96), (248, 216, 152))


def ward_reduce(weight, n):
    """Merge colours (Ward: dist^2 * wa*wb/(wa+wb)) into weighted averages until n remain; returns (colours, cost)."""
    cl = [[c, w] for c, w in weight.items()]
    cost = 0.0
    while len(cl) > n:
        best = None
        for i in range(len(cl)):
            for j in range(i + 1, len(cl)):
                (a, wa), (b, wb) = cl[i], cl[j]
                d = sum((a[k] - b[k]) ** 2 for k in range(3)) * wa * wb / (wa + wb)
                if best is None or d < best[0]:
                    best = (d, i, j)
        d, i, j = best
        (a, wa), (b, wb) = cl[i], cl[j]
        cl[i] = [tuple((a[k] * wa + b[k] * wb) / (wa + wb) for k in range(3)), wa + wb]
        cl.pop(j)
        cost += d
    return [gba(tuple(round(v) for v in c)) for c, _ in cl], cost


def gba(c):
    return tuple(min(248, (v + 4) // 8 * 8) for v in c[:3])


def save_indexed(path, rows, palette):
    h, w = len(rows), len(rows[0])
    im = Image.new("P", (w, h))
    flat = []
    for c in palette + [(0, 0, 0)] * (16 - len(palette)):
        flat += list(c)
    im.putpalette(flat)
    im.putdata([v for r in rows for v in r])
    im.save(path)



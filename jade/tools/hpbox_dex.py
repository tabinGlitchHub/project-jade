"""Goal 26, third round: three takes on concept D (the Pokédex), calmer in colour and without predicted damage.
py -X utf8 jade/tools/hpbox_dex.py   -> out/hpbar_mock/dex_{1,2,3}.png (single battle above, double battle below)"""
from PIL import Image
from hpbox_concepts import OUT, TYPES, GLYPHS, GREEN, YELLOW, RED, EMPTY, Pen, clean, level

INK, CREAM, SHADE = (65, 65, 65), (255, 255, 222), (222, 213, 180)
DEEP, EDGE, SOFT, DROP = (24, 90, 74), (0, 57, 49), (57, 131, 106), (65, 115, 98)
WHITE = (255, 255, 255)


def ramp(hp):
    return GREEN if hp > .5 else YELLOW if hp > .2 else RED


def bar(p, x, y, w, h, d, frame=(49, 74, 66)):
    """A full-height bar; `was` is the HP before the last hit, still lit and about to drain."""
    p.rect(x - 1, y - 1, w + 2, h + 2, frame, 1)
    c, end, was = ramp(d["hp"]), round(w * d["hp"]), round(w * d.get("was", 0))
    for i in range(w):
        for j in range(h):
            r = min(3, j * 4 // h)
            p.dot(x + i, y + j, c[r] if i < end else ((255, 246, 230), (246, 213, 189), (238, 189, 164), (205, 148, 123))[r] if i < was else EMPTY[r])
    for part in (.25, .5):
        p.rect(x + round(w * part), y + h - 1, 1, 2, frame)


def glyph(p, x, y, name, c):
    for j, row in enumerate(GLYPHS[name]):
        for i, b in enumerate(row):
            if b == "#":
                p.dot(x + i, y + j, c)


def disc(p, cx, cy, r, c):
    for j in range(-r, r + 1):
        for i in range(-r, r + 1):
            if i * i + j * j <= r * r + r * .6:
                p.dot(cx + i, cy + j, c)


def extras(p, x, y, d, room):
    if d.get("status"):
        p.status(x, y, d["status"])
        x += 17
    for s in d.get("stats", [])[:room]:
        p.chip(x, y, *s)
        x += 20


def exp(p, x, y, w):
    p.rect(x, y, w, 2, (98, 115, 115))
    p.rect(x, y, w * 6 // 10, 2, (65, 180, 255))


def dex_1(p, x, y, d, foe, small):
    """The device: an emerald Pokédex, its lens glowing in the HP colour, types on two small keys."""
    w, h = 106, 24 if small else 36 if foe else 39
    p.rect(x + 2, y + 2, w, h, DROP, 3)
    p.rect(x, y, w, h, EDGE, 3)
    p.rect(x + 1, y + 1, w - 2, h - 2, DEEP, 2)
    p.rect(x + 3, y + 1, w - 6, 1, SOFT)
    n = len(d["types"])
    # the paper screen, stepped round the lens like the lid of the Pokédex
    p.rect(x + 3, y + 14, w - 6, h - 17, EDGE, 1)
    p.rect(x + 4, y + 15, w - 8, h - 19, CREAM)
    p.text(x + 17, y + 3, d["name"], WHITE, (8, 57, 49))
    p.right(x + w - 4, y + 3, level(d), WHITE, (8, 57, 49))
    c = ramp(d["hp"])
    disc(p, x + 8, y + 8, 6, EDGE)
    disc(p, x + 8, y + 8, 5, WHITE)
    disc(p, x + 8, y + 8, 4, c[3])
    disc(p, x + 8, y + 8, 3, c[2])
    disc(p, x + 7, y + 7, 1, c[0])
    keys = n * 9
    bar(p, x + 7, y + 17 if not small else y + 16, w - 15 - keys, 4, d)
    for i, t in enumerate(d["types"]):
        kx = x + w - 5 - keys + i * 9
        p.rect(kx, y + 15 if not small else y + 14, 8, 8, TYPES[t], 1)
        glyph(p, kx + 1, y + 16 if not small else y + 15, t, WHITE)
    if small:
        return
    extras(p, x + 6, y + 25, d, 2 if d.get("status") else 3)
    p.right(x + w - 5, y + 24, d["num"], INK, SHADE)
    if not foe:
        exp(p, x + 6, y + h - 3, w - 12)


def dex_2(p, x, y, d, foe, small):
    """The page: a cream index card with a folder tab, and type ribbons over the edge."""
    w, h = 104, 24 if small else 33 if foe else 36
    p.rect(x + 2, y + 5, w, h - 3, DROP, 2)
    tab = 76
    p.rect(x, y, tab, 12, EDGE, 2)
    p.rect(x, y + 4, w, h - 4, EDGE, 2)
    p.rect(x + 1, y + 1, tab - 2, 12, CREAM, 1)
    p.rect(x + 1, y + 5, w - 2, h - 6, CREAM, 1)
    for k in range(4): # the tab slopes into the card
        p.rect(x + tab - 1 + k, y + 1 + k, 1, 5 - k, CREAM)
        p.dot(x + tab - 1 + k, y + k, EDGE)
    p.text(x + 5, y + 2, d["name"], INK, SHADE)
    p.right(x + tab + 24, y + 5, level(d), INK, SHADE)
    p.rect(x + 1, y + 13, 72, 1, (189, 205, 172))
    for i, t in enumerate(d["types"]): # ribbons
        rx = x + w - 1 if foe else x - 9
        ry = y + 6 + i * 9
        p.rect(rx, ry, 10, 8, EDGE)
        p.rect(rx + (0 if foe else 1), ry + 1, 9, 6, TYPES[t])
        glyph(p, rx + (1 if foe else 2), ry + 1, t, WHITE)
    bar(p, x + 6, y + 16, w - 12, 4, d)
    if small:
        return
    extras(p, x + 5, y + 23, d, 2 if d.get("status") else 3)
    p.right(x + w - 4, y + 23, d["num"], INK, SHADE)
    if not foe:
        exp(p, x + 6, y + h - 3, w - 12)


def soft(c, k=.25):
    """A type colour, calmed towards the paper."""
    return tuple(round(a * (1 - k) + b * k) for a, b in zip(c, (205, 205, 180)))


def page(p, x, y, d, foe, small, filled):
    """D2, second take: the types fill the notch at the card's top right, inside one shared outline."""
    w, h = 108, 24 if small else 33 if foe else 36
    n = len(d["types"])
    p.rect(x + 2, y + 2, w, h, DROP, 2)
    p.rect(x, y, w, h, EDGE, 2)
    p.rect(x + 1, y + 1, w - 2, h - 2, CREAM, 1)
    seg, top = 12, 11
    start = w - 1 - n * seg - 1
    for j in range(top): # each part leans like the folder tab's slope
        lean = (top - 1 - j) // 3
        for i in range(start - 4, w - 1):
            at = i - start + lean
            if at < 0 or (j == 0 and i == w - 2):
                continue
            k = min(n - 1, at // seg)
            line = at == 0 or (at % seg == 0 and at // seg < n)
            tint = soft(TYPES[d["types"][k]])
            fill = tint if filled else (238, 238, 205)
            if j == 0 and filled:
                fill = tuple(min(255, v + 28) for v in tint)
            p.dot(x + i, y + 1 + j, EDGE if line and at == 0 else (tuple(v * 7 // 10 for v in tint) if filled else SHADE) if line else fill)
    for i in range(start, w - 1): # the notch's floor, the card goes on below
        p.dot(x + i, y + 1 + top, EDGE)
    for i, t in enumerate(d["types"]):
        glyph(p, x + start + i * seg + 3, y + 4, t, WHITE if filled else tuple(v * 8 // 10 for v in TYPES[t]))
        if filled: # a soft shadow under the sign
            pass
    p.text(x + 5, y + 2, d["name"], INK, SHADE)
    p.right(x + start - 4, y + 2, level(d), INK, SHADE)
    p.rect(x + 1, y + 1 + top, start - 1, 1, (189, 205, 172))
    bar(p, x + 6, y + 16, w - 12, 4, d)
    if small:
        return
    extras(p, x + 5, y + 23, d, 2 if d.get("status") else 3)
    p.right(x + w - 4, y + 23, d["num"], INK, SHADE)
    if not foe:
        exp(p, x + 6, y + h - 3, w - 12)


def page_a(p, x, y, d, foe, small):
    page(p, x, y, d, foe, small, True)


def page_b(p, x, y, d, foe, small):
    page(p, x, y, d, foe, small, False)


LCD, LCD2, DARK, FAINT = (205, 230, 189), (189, 217, 172), (32, 65, 49), (156, 189, 148)
WARN = dict(ok=(LCD, LCD2, FAINT), low=((246, 230, 156), (238, 213, 131), (205, 180, 106)), bad=((255, 197, 172), (246, 180, 156), (213, 139, 123)))


def dex_3(p, x, y, d, foe, small):
    """The scanner: a one-colour screen in an emerald case. The whole screen turns amber, then red, as HP falls."""
    w, h = 106, 25 if small else 36 if foe else 39
    lcd, line, faint = WARN["ok" if d["hp"] > .5 else "low" if d["hp"] > .2 else "bad"]
    p.rect(x + 2, y + 2, w, h, DROP, 3)
    p.rect(x, y, w, h, EDGE, 3)
    p.rect(x + 1, y + 1, w - 2, h - 2, DEEP, 2)
    p.rect(x + 3, y + 1, w - 6, 1, SOFT)
    p.rect(x + 3, y + 3, w - 6, h - 6 - (0 if foe or small else 2), EDGE, 1)
    sh = h - 8 - (0 if foe or small else 2)
    for j in range(sh):
        p.rect(x + 4, y + 4 + j, w - 8, 1, line if j % 2 else lcd)
    for cx, sx in ((x + 5, 1), (x + w - 6, -1)): # viewfinder corners
        for k in range(3):
            p.dot(cx + k * sx, y + 5, faint)
            p.dot(cx, y + 5 + k, faint)
    p.text(x + 8, y + 5, d["name"].replace("♂", ""), DARK, faint)
    n = sum(5 if c not in "l" else 4 for c in d["name"][:-1])
    p.text(x + 8 + n, y + 5, "♂", DARK)
    p.right(x + w - 6, y + 5, level(d), DARK, faint)
    bw = w - 14
    cells = bw // 3
    for k in range(cells):
        at = (k + .5) / cells
        on, was = at < d["hp"], at < d.get("was", 0)
        for j in range(5 if not small else 4):
            for i in range(2):
                p.dot(x + 7 + k * 3 + i, y + 16 + j, DARK if on else (faint if not was or j % 2 else DARK))
    p.rect(x + 7 + cells // 2 * 3 - 1, y + 14, 1, 2, DARK)
    p.rect(x + 7 + cells // 4 * 3 - 1, y + 14, 1, 2, DARK)
    if small:
        for i, t in enumerate(d["types"]):
            bx = x + w + i * 9 if foe else x - 9 * (len(d["types"]) - i)
            p.rect(bx, y + 7, 9, 10, EDGE, 1)
            p.rect(bx + 1, y + 8, 7, 8, lcd)
            glyph(p, bx + 1, y + 9, t, DARK)
        return
    cx = x + 7
    for t in d["types"]:
        glyph(p, cx, y + 24, t, DARK)
        cx += 9
    if d.get("status"):
        p.rect(cx, y + 23, 15, 7, DARK, 1)
        p.tiny(cx + 2, y + 24, d["status"], lcd)
        cx += 17
    for stat, up in d.get("stats", [])[:2 if foe else 1]:
        for j, wide in enumerate((1, 3, 5) if up else (5, 3, 1)):
            p.rect(cx + 2 - wide // 2, y + 25 + j, wide, 1, DARK)
        p.tiny(cx + 6, y + 24, stat, DARK)
        cx += 20
    p.right(x + w - 6, y + 22, d["num"], DARK, faint)
    if not foe:
        exp(p, x + 5, y + h - 4, w - 10)


def scene(draw):
    one, two = clean("a2_moves.png", False), clean("c4_moves.png", True)
    skarm = dict(name="Skarmory♂", lv=40, types=["steel", "flying"])
    pika = dict(name="Pikachu♂", lv=30, types=["electric"])
    p = Pen(one)
    draw(p, 6, 5, skarm | dict(hp=.62, was=.82, num="62%", status="PAR", stats=[("DEF", True)]), True, False)
    p.balls(10, 46, 4)
    draw(p, 128, 71, pika | dict(hp=.43, num="32/75", stats=[("SPE", True)]), False, False)
    p = Pen(two)
    draw(p, 8, 3, skarm | dict(hp=1, num=""), True, True)
    draw(p, 2, 29, dict(name="Wurmple♂", lv=40, types=["bug"], hp=.6, was=.8, num=""), True, True)
    draw(p, 124, 60, pika | dict(hp=.44, num=""), False, True)
    draw(p, 130, 86, dict(name="Geodude♂", lv=30, types=["rock", "ground"], hp=.18, num=""), False, True)
    sheet = Image.new("RGB", (240, 228), (24, 26, 30))
    sheet.paste(one.crop((0, 0, 240, 112)), (0, 0))
    sheet.paste(two.crop((0, 0, 240, 112)), (0, 116))
    return sheet


if __name__ == "__main__":
    for i, draw in enumerate((dex_1, dex_2, dex_3), 1):
        scene(draw).save(OUT / f"dex_{i}.png")
    scene(page_a).save(OUT / "page_1.png")
    scene(page_b).save(OUT / "page_2.png")

"""Goal 26, second round: HP boxes with a new layout and new functions, drawn on real captures (options_battle a2 and c4).
py -X utf8 jade/tools/hpbox_concepts.py   -> out/hpbar_mock/concept_{D,E,F}.png (240x224: single battle above, double battle below)"""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
SHOTS, OUT = ROOT / "out/shots/options_battle", ROOT / "out/hpbar_mock"
FONT = Image.open(ROOT / "graphics/fonts/latin_small.png").convert("RGBA").convert("RGB")
WIDTH = {c: 5 for c in range(256)} | {0xB5: 7, 0xB6: 7, 0x34: 8, 0x5B: 7, 0xDD: 4, 0xE0: 4, 0xE8: 5, 0x00: 3}

GREEN = [(189, 255, 213), (115, 255, 172), (74, 205, 123), (41, 148, 90)]
YELLOW = [(255, 246, 164), (255, 222, 57), (222, 172, 24), (172, 123, 8)]
RED = [(255, 189, 172), (255, 90, 57), (205, 57, 41), (148, 32, 32)]
EMPTY = [(41, 57, 57), (49, 65, 65), (57, 74, 74), (65, 82, 82)]
TYPES = dict(electric=(238, 180, 24), steel=(140, 148, 172), flying=(131, 148, 230), rock=(180, 148, 74), ground=(205, 164, 82), bug=(148, 172, 32), unknown=(90, 98, 98))
GLYPHS = dict(
    electric=["...##.", "..##..", ".####.", "...##.", "..##..", ".##..."], steel=[".####.", "##..##", "#....#", "#....#", "##..##", ".####."],
    flying=["....##", "..####", "#####.", ".####.", "..###.", "...#.."], rock=["..##..", ".####.", "###.##", "##.###", "#.####", "######"],
    ground=["......", "..#...", ".###..", ".####.", "#####.", "######"], bug=["#....#", ".#..#.", ".####.", "##..##", ".####.", "#.##.#"],
    unknown=[".####.", "##..##", "...##.", "..##..", "......", "..##.."])
TINY = dict(A="010101111101101", C="011100100100011", D="110101101101110", E="111100110100111", F="111100110100100", K="101101110101101", P="110101110100100",
            R="110101110101101", S="011100010001110", T="111010010010010", N="101111111111101", B="110101110101110", L="100100100100111", H="101101111101101", X="101101010101101")
STATUS = dict(PAR=(189, 180, 24), PSN=(189, 90, 189), BRN=(230, 115, 82))


class Pen:
    def __init__(self, im):
        self.im, self.px = im, im.load()

    def dot(self, x, y, c):
        if c and 0 <= x < self.im.width and 0 <= y < self.im.height:
            self.px[x, y] = c

    def rect(self, x, y, w, h, c, cut=0):
        for j in range(h):
            k = max(0, cut - min(j, h - 1 - j))
            for i in range(k, w - k):
                self.dot(x + i, y + j, c)

    def text(self, x, y, s, ink, shade=None):
        for ch in s:
            code = {"♂": 0xB5, "♀": 0xB6, "/": 0xBA, "%": 0x5B, "?": 0xAC, " ": 0, "~": 0x34}.get(ch)
            if code is None:
                code = 0xA1 + int(ch) if ch.isdigit() else (0xBB + ord(ch) - 65 if ch.isupper() else 0xD5 + ord(ch) - 97)
            for j in range(16):
                for i in range(WIDTH[code]):
                    v = FONT.getpixel((code % 16 * 16 + i, code // 16 * 16 + j))
                    colour = (74, 180, 246) if ch == "♂" else ink
                    self.dot(x + i, y + j - 3, colour if v[2] < 110 else shade if v[2] < 235 and v[2] - v[0] < 30 else None)
            x += WIDTH[code]
        return x

    def right(self, x, y, s, ink, shade=None):
        self.text(x - sum(WIDTH[{"/": 0xBA, "%": 0x5B, "~": 0x34}.get(c, 0xA1)] for c in s), y, s, ink, shade)

    def tiny(self, x, y, s, c):
        for ch in s:
            for i, b in enumerate(TINY[ch]):
                if b == "1":
                    self.dot(x + i % 3, y + i // 3, c)
            x += 4

    def type(self, x, y, name, edge):
        self.rect(x, y, 10, 10, edge, 1)
        self.rect(x + 1, y + 1, 8, 8, TYPES[name])
        for j, row in enumerate(GLYPHS[name]):
            for i, b in enumerate(row):
                if b == "#":
                    self.dot(x + 2 + i, y + 2 + j, (255, 255, 255))

    def chip(self, x, y, stat, up):
        c = (41, 139, 90) if up else (189, 65, 57)
        self.rect(x, y, 19, 7, c, 1)
        self.tiny(x + 7, y + 1, stat, (255, 255, 255))
        for j, w in enumerate((1, 3, 5) if up else (5, 3, 1)):
            for i in range(w):
                self.dot(x + 3 - w // 2 + i, y + 2 + j, (255, 255, 255))

    def status(self, x, y, name):
        self.rect(x, y, 15, 7, STATUS[name], 1)
        self.tiny(x + 2, y + 1, name, (255, 255, 255))

    def balls(self, x, y, left, total=6):
        for i in range(total):
            self.rect(x + i * 6, y, 5, 5, (57, 57, 65), 1)
            self.rect(x + i * 6 + 1, y + 1, 3, 1, (230, 74, 65) if i < left else (115, 115, 123))
            self.rect(x + i * 6 + 1, y + 3, 3, 1, (246, 246, 246) if i < left else (115, 115, 123))

    def bar(self, x, y, w, h, hp, loss=None, frame=(57, 82, 74), ticks=True):
        """loss: (sure, possible) share of the full bar the chosen move takes."""
        self.rect(x - 1, y - 1, w + 2, h + 2, frame, 1)
        ramp = GREEN if hp > .5 else YELLOW if hp > .2 else RED
        end, sure, maybe = round(w * hp), w * 2, w * 2
        if loss:
            sure, maybe = round(w * max(0, hp - loss[0])), round(w * max(0, hp - loss[1]))
        for i in range(w):
            for j in range(h):
                r = min(3, j * 4 // h)
                c = ramp[r] if i < end else EMPTY[r]
                if maybe <= i < end:
                    c = (255, 255, 255) if i >= sure or (i + j) % 2 else (255, 164, 74)
                    if i >= sure:
                        c = (255, 205, 123) if j in (0, h - 1) else (255, 139, 57)
                self.dot(x + i, y + j, c)
        if ticks:
            for part in (.25, .5):
                self.rect(x + round(w * part), y + h - 1, 1, 2, frame)


def level(d):
    return "~" + str(d["lv"])


def box_d(p, x, y, d, foe, small):
    """Pokédex card: a type-coloured header, the bar across the whole card, stat changes below."""
    w, h = 104, (24 if small else 35 if foe else 37)
    ink, cream, edge = (65, 65, 65), (255, 255, 222), (0, 74, 57)
    p.rect(x + 2, y + 2, w, h, (65, 115, 98), 2)
    p.rect(x, y, w, h, edge, 2)
    p.rect(x + 1, y + 1, w - 2, h - 2, cream, 1)
    a, b = TYPES[d["types"][0]], TYPES[d["types"][-1]]
    for j in range(12):
        for i in range(w - 2):
            c = a if i + j < w * 6 // 10 else b
            if not (j == 0 and i in (0, w - 3)):
                p.dot(x + 1 + i, y + 1 + j, tuple(min(255, v + 26) for v in c) if j == 0 else c)
    p.rect(x + 1, y + 13, w - 2, 1, edge)
    for i, t in enumerate(d["types"]):
        p.type(x + 3 + i * 11, y + 2, t, (255, 255, 255))
    p.text(x + 5 + len(d["types"]) * 11, y + 2, d["name"], (255, 255, 255), (65, 74, 82))
    p.right(x + w - 3, y + 2, level(d), (255, 255, 255), (65, 74, 82))
    p.bar(x + 5, y + 16, w - 10, 5, d["hp"], d.get("loss"))
    if small:
        return
    cx = x + 4
    if d.get("status"):
        p.status(cx, y + 25, d["status"])
        cx += 17
    for s in d.get("stats", [])[:2 if not foe else 3]:
        p.chip(cx, y + 25, *s)
        cx += 20
    p.right(x + w - 4, y + 24, d["num"], ink, (222, 213, 180))
    if not foe:
        p.rect(x + 5, y + h - 2, w - 10, 1, (98, 115, 115))
        p.rect(x + 5, y + h - 2, 61, 1, (65, 180, 255))


def box_e(p, x, y, d, foe, small):
    """Rayquaza: dark emerald, gold lines, and a bar of ten body segments (each is 10%)."""
    w, h = 106, (24 if small else 34 if foe else 36)
    dark, mid, gold = (8, 65, 49), (16, 98, 74), (255, 213, 65)
    for j in range(h): # slanted ends
        s = (h - 1 - j) // 3 if foe else j // 3
        for i in range(w):
            on_edge = i == 0 or i == w - 1 or j in (0, h - 1)
            p.dot(x + s + i, y + j, (0, 32, 24) if on_edge else gold if j == 1 or (j == h - 2 and not small) else mid if j < 13 else dark)
    s = lambda j: x + ((h - 1 - j) // 3 if foe else j // 3)
    p.text(s(8) + 5, y + 3, d["name"], (255, 255, 255), (0, 41, 32))
    p.right(s(8) + w - 5, y + 3, level(d), gold, (0, 41, 32))
    ramp = GREEN if d["hp"] > .5 else YELLOW if d["hp"] > .2 else RED
    bx, by = s(17) + 5, y + 14
    for k in range(10):
        full = d["hp"] * 10 - k
        lost = d.get("loss")
        for i in range(8):
            for j in range(6):
                if (i in (0, 7)) and j in (0, 5):
                    continue
                r = min(3, j * 4 // 6)
                at = (k + (i + .5) / 8) / 10
                c = ramp[r] if at < d["hp"] else EMPTY[r]
                if lost and d["hp"] - lost[1] <= at < d["hp"]:
                    c = (255, 139, 57) if at >= d["hp"] - lost[0] else ((255, 255, 255) if (i + j) % 2 else (255, 164, 74))
                p.dot(bx + k * 9 + i, by + j, c)
        if full >= .5 and not (lost and k / 10 >= d["hp"] - lost[1]):
            p.rect(bx + k * 9 + 3, by + 2, 2, 2, gold) # the ring marks
    if small:
        for i, t in enumerate(d["types"]):
            p.type(s(12) + (w + 1 if foe else -len(d["types"]) * 11) + i * 11, y + 7, t, (0, 32, 24))
        return
    cx = s(26) + 4
    for t in d["types"]:
        p.type(cx, y + 22, t, (0, 32, 24))
        cx += 11
    if d.get("status"):
        p.status(cx + 1, y + 23, d["status"])
        cx += 17
    for q in d.get("stats", [])[:1]:
        p.chip(cx + 1, y + 23, *q)
    p.right(s(26) + w - 5, y + 23, d["num"], (255, 255, 255), (0, 41, 32))
    if not foe:
        p.rect(s(h - 2) + 1, y + h - 2, w - 2, 1, (0, 32, 24))
        p.rect(s(h - 2) + 1, y + h - 2, 62, 1, (82, 205, 255))


def gem(p, x, y, n, ramp, crack):
    """An emerald cut n px square in the colour of the HP state."""
    edge = (24, 41, 41)
    p.rect(x, y, n, n, edge, 5)
    p.rect(x + 1, y + 1, n - 2, n - 2, ramp[2], 5)
    for k in range(1, n - 1): # facets: light from the top left
        for j in range(1, n - 1):
            if p.px[x + k, y + j] == ramp[2]:
                ring = min(k, j, n - 1 - k, n - 1 - j)
                if ring < 4:
                    p.dot(x + k, y + j, ramp[0] if j == ring and k + j < n else ramp[1] if k == ring else ramp[3])
    if crack:
        for i, (cx, cy) in enumerate([(5, 1), (6, 2), (6, 3), (7, 4), (6, 5), (n - 4, n - 3), (n - 5, n - 4), (n - 5, n - 5), (n - 6, n - 6)]):
            p.dot(x + cx, y + cy, (255, 255, 255))


def box_f(p, x, y, d, foe, small):
    """The emerald: a gem shows the HP state and percentage, the bar grows out of it."""
    n = 23 if small else 31
    w, h = 82 if small else 84, 21 if small else 29
    ramp = GREEN if d["hp"] > .5 else YELLOW if d["hp"] > .2 else RED
    cream, edge = (255, 255, 222), (0, 74, 57)
    bx, by = x + n - 6, y + 1
    p.rect(bx + 2, by + 2, w, h, (65, 115, 98), 2)
    p.rect(bx, by, w, h, edge, 2)
    p.rect(bx + 1, by + 1, w - 2, h - 2, cream, 1)
    tx = bx + 9
    p.text(tx, by + 2, d["name"], (65, 65, 65), (222, 213, 180))
    p.right(bx + w - 3, by + 2, level(d), (65, 65, 65), (222, 213, 180))
    p.bar(bx + 6, by + 13, w - 10, 5, d["hp"], d.get("loss"))
    gem(p, x, y, n, ramp, d["hp"] <= .5)
    pct = str(round(d["hp"] * 100))
    tw = len(pct) * 5
    p.text(x + (n - tw) // 2 + 1, y + n // 2 - 4, pct, (255, 255, 255), (24, 65, 49) if ramp is GREEN else (90, 57, 24))
    if small:
        for i, t in enumerate(d["types"]):
            p.type(bx + w + 1 + i * 11 if foe else x - 11 * (i + 1), by + 6, t, edge)
        return
    cx = bx + 9
    if d.get("status"):
        p.status(cx, by + 20, d["status"])
        cx += 17
    for s in d.get("stats", [])[:3 if not d.get("status") else 2]:
        p.chip(cx, by + 20, *s)
        cx += 20
    for i, t in enumerate(d["types"]):
        p.type(x + 2 + i * 11 if foe else x - 11, y + n + 1 if foe else y + 10 + 11 * i, t, edge)
    if not foe:
        p.rect(bx + 9, by + h, w - 12, 2, (98, 115, 115))
        p.rect(bx + 9, by + h, 40, 2, (65, 180, 255))
        p.right(bx + w - 3, by + 19, d["num"], (65, 65, 65), (222, 213, 180))


def clean(name, double):
    im = Image.open(SHOTS / name).convert("RGB").resize((240, 160), 0)
    px = im.load()
    spans = [((0, 122), range(4, 55), 122), ((118, 240), range(73, 112), 110)] if double else [((0, 116), range(4, 46), 118), ((122, 240), range(73, 112), 118)]
    if double:
        spans[0] = ((0, 118), range(4, 56), 119)
        spans[1] = ((116, 240), range(62, 112), 114)
    for (a, b), rows, src in spans:
        for y in rows:
            for x in range(134 if double and 61 < y < 73 else a, b):
                c = px[src, y]
                if double and (a, y > 55) == (0, False) and y > 48 or not (max(c) - min(c) < 60 and min(c) > 190):
                    c = px[2, 58] if a == 0 else px[src, 74]
                px[x, y] = c
    return im


def concept(draw):
    one, two = clean("a2_moves.png", False), clean("c4_moves.png", True)
    skarm = dict(name="Skarmory♂", lv=40, types=["steel", "flying"])
    pika = dict(name="Pikachu♂", lv=30, types=["electric"])
    p = Pen(one)
    draw(p, 6, 7, skarm | dict(hp=.82, loss=(.45, .58), num="82%", status="PAR", stats=[("DEF", True)]), True, False)
    p.balls(34 if draw is box_f else 8, 46 if draw is box_f else 48, 4)
    draw(p, 121 if draw is box_e else 128, 73, pika | dict(hp=.43, num="32/75", stats=[("SPE", True)]), False, False)
    p = Pen(two)
    draw(p, 8, 4, skarm | dict(hp=1, loss=(.31, .37), num=""), True, True)
    draw(p, 2, 30, dict(name="Wurmple♂", lv=40, types=["bug"], hp=.6, loss=(.42, .52), num=""), True, True)
    draw(p, 124, 62, pika | dict(hp=1, num=""), False, True)
    draw(p, 126 if draw is box_e else 130, 87, dict(name="Geodude♂", lv=30, types=["rock", "ground"], hp=.18, num=""), False, True)
    sheet = Image.new("RGB", (240, 228), (24, 26, 30))
    sheet.paste(one.crop((0, 0, 240, 112)), (0, 0))
    sheet.paste(two.crop((0, 0, 240, 112)), (0, 116))
    return sheet


if __name__ == "__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    for key, draw in dict(D=box_d, E=box_e, F=box_f).items():
        concept(draw).save(OUT / f"concept_{key}.png")
    print("wrote", OUT)

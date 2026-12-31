#!/usr/bin/env python3
"""Project Jade: approval mock of the Hall of Fame JOURNEY RECORD screen (user 2026-12-31), drawn at the GBA's
240x160 with the game's fonts and Pokémon icons. It comes after the Hall of Fame has shown every Pokémon and the
trainer, before the game saves. Nothing here is in the game yet; the numbers are made up.

    python jade/tools/hof_stats_mock.py      # out/hof_stats_mock/page1..6.png (x3) and sheet.png
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

sys.path.insert(0, str(Path(__file__).resolve().parent))
from startmenu_mock import draw_text as _draw_text, text_width as _text_width, key_icon  # the game's fonts  # noqa: E402


def draw_text(img, x, y, s, *a):
    return _draw_text(img, x, y, s.replace("'", "’"), *a)  # the game writes the apostrophe as ’


def text_width(s, *a):
    return _text_width(s.replace("'", "’"), *a)

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "hof_stats_mock"
W, H, SCALE = 240, 160, 3

INK = (40, 48, 56)
INK_SHADOW = (200, 196, 184)
CREAM = (248, 240, 216)
CREAM_DARK = (224, 212, 184)
RIM = (32, 40, 48)
GOLD = (248, 208, 72)
GOLD_DARK = (168, 120, 24)
WHITE = (248, 248, 248)
TEAL_TOP = (16, 64, 80)
TEAL_BOTTOM = (8, 24, 40)
DIM = (120, 112, 96)
MEDALS = [((248, 208, 72), (168, 120, 24)), ((208, 216, 224), (120, 128, 144)), ((224, 152, 96), (136, 80, 40))]


def background():
    img = Image.new("RGB", (W, H))
    px = img.load()
    for y in range(H):
        t = y / (H - 1)
        base = tuple(int(a + (b - a) * t) for a, b in zip(TEAL_TOP, TEAL_BOTTOM))
        for x in range(W):
            # Jade's slow diagonal stripes (the start menu's), faint
            stripe = ((x + y) // 6) % 2 == 0
            px[x, y] = tuple(min(255, c + (6 if stripe else 0)) for c in base)
    # a little of the Hall of Fame's confetti, kept to the edges so the card stays clear
    confetti = [(6, 22, GOLD), (14, 40, WHITE), (229, 26, GOLD), (234, 58, (120, 200, 248)), (4, 96, (248, 120, 152)),
                (233, 110, GOLD), (11, 128, WHITE), (226, 134, (120, 200, 248)), (3, 70, GOLD), (236, 88, WHITE)]
    for x, y, c in confetti:
        img.putpixel((x, y), c)
        img.putpixel((x + 1, y), c)
        img.putpixel((x, y + 1), tuple(v * 3 // 4 for v in c))
    return img


def header(img, title, page, pages):
    d = ImageDraw.Draw(img)
    d.rectangle((0, 0, W - 1, 15), fill=(8, 16, 24))
    d.line((0, 16, W - 1, 16), fill=GOLD_DARK)
    draw_text(img, 4, 0, "HALL OF FAME", "normal", GOLD, (96, 64, 16))
    x = 4 + text_width("HALL OF FAME", "normal") + 4
    draw_text(img, x, 1, title, "small", WHITE, (64, 72, 80))
    # page dots
    for i in range(pages):
        cx = W - 8 - (pages - 1 - i) * 7
        d.ellipse((cx - 2, 6, cx + 2, 10), fill=GOLD if i == page else (64, 80, 96))


def subheader(img):
    draw_text(img, 6, 17, "BRENDAN", "small", WHITE, (24, 40, 56))
    s = "CHAMPION · HARD · NUZLOCKE"
    draw_text(img, 6 + text_width("BRENDAN", "small") + 6, 17, s, "narrow", (168, 216, 224), (24, 40, 56))
    s = "DAY 12"
    draw_text(img, W - 6 - text_width(s, "small"), 17, s, "small", WHITE, (24, 40, 56))


def card(img, box):
    d = ImageDraw.Draw(img)
    x0, y0, x1, y1 = box
    d.rounded_rectangle((x0, y0, x1, y1), radius=4, fill=CREAM, outline=RIM)
    d.line((x0 + 3, y0 + 1, x1 - 3, y0 + 1), fill=WHITE)
    d.line((x0 + 3, y1 - 1, x1 - 3, y1 - 1), fill=CREAM_DARK)


def footer(img, last):
    d = ImageDraw.Draw(img)
    d.rectangle((0, 145, W - 1, H - 1), fill=(8, 16, 24))
    d.line((0, 144, W - 1, 144), fill=GOLD_DARK)
    x = 4
    for k, label in (("L", ""), ("R", "PAGE")):
        ic = key_icon(k)
        img.paste(ic, (x, 146), ic)
        x += ic.width + 1
        if label:
            x = draw_text(img, x, 145, label, "small", WHITE, (64, 72, 80)) + 8
    ic = key_icon("A")
    s = "SAVE THE RECORD" if last else "NEXT"
    xr = W - 4 - text_width(s, "small")
    img.paste(ic, (xr - ic.width - 2, 146), ic)
    draw_text(img, xr, 145, s, "small", WHITE, (64, 72, 80))


def rows(img, items, top=36, left=10, right=W - 10, step=13, cols=1):
    """label ........ value rows on the card; cols=2 splits them into two columns"""
    d = ImageDraw.Draw(img)
    per = (len(items) + cols - 1) // cols
    colw = (right - left - (cols - 1) * 8) // cols
    for i, (label, value, note) in enumerate(items):
        c, r = divmod(i, per)
        x0 = left + c * (colw + 8)
        x1 = x0 + colw
        y = top + r * step
        # a value that would run into its label takes the narrow font (GetFontIdToFit in game)
        vfont = "small" if text_width(label, "small") + 6 + text_width(value, "small") <= colw else "narrow"
        draw_text(img, x0, y, label, "small", DIM, None)
        vw = text_width(value, vfont)
        lx = x0 + text_width(label, "small") + 3
        for dx in range(lx, x1 - vw - 3, 3):
            d.point((dx, y + 9), fill=CREAM_DARK)
        draw_text(img, x1 - vw, y, value, vfont, INK, INK_SHADOW)
        if note:
            draw_text(img, x1 - vw - text_width(note, "narrow") - 3, y, note, "narrow", (168, 144, 104), None)


def icon(species):
    src = Image.open(ROOT / "graphics" / "pokemon" / species / "icon.png").crop((0, 0, 32, 32))
    im = src.convert("RGBA")
    px, idx = im.load(), src.load()
    for y in range(32):
        for x in range(32):
            if idx[x, y] == 0:  # colour 0 is the clear one, as in game
                px[x, y] = (0, 0, 0, 0)
    return im


def ranked(img, entries, top, line2):
    """three rows: medal, icon, name and level, stat line, a bar of their share"""
    d = ImageDraw.Draw(img)
    best = max(e[3] for e in entries if e[3] is not None)
    for i, (species, name, level, value, detail) in enumerate(entries):
        y = top + i * 34
        fill, dark = MEDALS[i]
        d.ellipse((12, y + 9, 24, y + 21), fill=fill, outline=dark)
        draw_text(img, 15 if i else 16, y + 7, str(i + 1), "small", INK, None)
        ic = icon(species)
        img.paste(ic, (26, y - 1), ic)
        draw_text(img, 60, y + 1, name, "normal", INK, INK_SHADOW)
        draw_text(img, 60 + text_width(name, "normal") + 4, y + 3, f"Lv{level}", "small", DIM, None)
        draw_text(img, 60, y + 15, detail, "narrow", DIM, None)
        s = line2(value)
        draw_text(img, W - 14 - text_width(s, "normal"), y + 1, s, "normal", INK, INK_SHADOW)
        bx0, bx1 = 166, W - 14  # right of the detail line, under the number
        d.rectangle((bx0, y + 19, bx1, y + 22), fill=CREAM_DARK)
        share = 1 if value is None else value / best  # never fainted: a full bar
        d.rectangle((bx0, y + 19, bx0 + int((bx1 - bx0) * share), y + 22), fill=dark)
        if i < 2:
            d.line((12, y + 30, W - 12, y + 30), fill=CREAM_DARK)


def page(n, pages, title, body):
    img = background()
    header(img, title, n, pages)
    subheader(img)
    card(img, (4, 30, W - 5, 141))
    body(img)
    footer(img, n == pages - 1)
    return img


def journey(img):
    rows(img, [
        ("PLAY TIME", "38:42", ""),
        ("DAYS ON THE ROAD", "12", ""),
        ("STEPS TAKEN", "61,284", ""),
        ("BADGES", "8", ""),
        ("POKéDEX", "142 / 231", "caught / seen"),
        ("MONEY EARNED", "¥318,450", ""),
        ("QUESTS DONE", "37", ""),
        ("FIRST CHAMPION", "Day 12", ""),
    ], top=36, step=13)


def battles(img):
    rows(img, [
        ("BATTLES", "612", ""),
        ("TRAINERS", "214", ""),
        ("WILD", "398", ""),
        ("WINS", "205", ""),
        ("LOSSES", "9", ""),
        ("WIN RATE", "95.8%", ""),
        ("KNOCKOUTS", "1,138", ""),
        ("OWN FAINTED", "87", ""),
        ("BEST WIN STREAK", "48", ""),
        ("REMATCHES WON", "23", ""),
        ("CLOSE CALLS", "31", ""),
        ("ONE-HIT KOs", "402", ""),
    ], top=38, step=16, cols=2)


def pokemon(img):
    rows(img, [
        ("ENCOUNTERED", "1,927", ""),
        ("CAUGHT", "168", ""),
        ("FIRST-BALL CATCHES", "97", ""),
        ("SHINY FOUND", "2", ""),
        ("EVOLVED", "41", ""),
        ("EGGS BRED", "23", ""),
        ("EGGS HATCHED", "19", ""),
        ("TRADED", "4", ""),
        ("FALLEN (NUZLOCKE)", "11", ""),
        ("BIGGEST", "XL WAILORD", ""),
        ("TOP BALL", "ULTRA BALL", ""),
        ("BEST FRIEND", "BLAZIKEN", ""),
        ("FISH HOOKED", "210", ""),
        ("POKéMON CENTERS", "133", ""),
        ("RARE CANDIES", "12", ""),
        ("MEGA EVOLUTIONS", "6", ""),
    ], top=34, step=13, cols=2)


def mvp(img):
    draw_text(img, 10, 32, "KOs per time fainted · never fainted ranks first", "narrow", DIM, None)
    ranked(img, [
        ("metagross", "METAGROSS", 75, None, "never fainted"),
        ("salamence", "SALAMENCE", 76, 152, "304 KOs · fainted 2"),
        ("blaziken", "BLAZIKEN", 78, 103, "412 KOs · fainted 4"),
    ], 46, lambda v: "189 KOs" if v is None else f"×{v}")


def fun(img):
    rows(img, [
        ("STRUGGLED", "2", ""),
        ("ITEMS FOUND", "288", ""),
        ("REPELS USED", "74", ""),
        ("SOARED", "196 times", ""),
        ("SURF RACES WON", "5", ""),
        ("MAIL FROM DELIBIRD", "17", ""),
        ("CONTESTS WON", "6", ""),
        ("MOST VISITED", "LILYCOVE", ""),
        ("LONGEST SESSION", "3:12", ""),
        ("DEXNAV SCANS", "512", ""),
        ("SEASONS SEEN", "4", ""),
        ("SAVES", "286", ""),
    ], top=38, step=16, cols=2)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    # MOST USED and MVP were dropped (user, 2026-12-31: not worth the save space)
    pages = [("JOURNEY", journey), ("BATTLES", battles), ("POKéMON", pokemon), ("FUN FACTS", fun)]
    shots = []
    for i, (title, body) in enumerate(pages):
        img = page(i, len(pages), title, body)
        shots.append(img)
        img.resize((W * SCALE, H * SCALE), Image.NEAREST).save(OUT / f"page{i + 1}.png")
    sheet = Image.new("RGB", (W * 3 + 16, H * 2 + 12), (32, 32, 40))
    for i, img in enumerate(shots):
        sheet.paste(img, (4 + (i % 3) * (W + 4), 4 + (i // 3) * (H + 4)))
    sheet.resize((sheet.width * 2, sheet.height * 2), Image.NEAREST).save(OUT / "sheet.png")
    for old in OUT.glob("page*.png"):
        if int(old.stem[4:]) > len(pages):
            old.unlink()
    print(OUT.relative_to(ROOT), f"page1..{len(pages)}.png, sheet.png")


if __name__ == "__main__":
    main()

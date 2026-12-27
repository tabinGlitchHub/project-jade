"""Goal 26: the HP boxes redrawn on a real battle capture, one picture per proposal, for the user to choose from.
py jade/tools/hpbar_mock.py CAPTURE.png   (a 480x320 or 240x160 battle capture) -> out/hpbar_mock/options.png"""
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "hpbar_mock"
CREAM, SHADE, SHADE2, FRAME, FRAME2, SHADOW, EDGE = (255, 255, 222), (222, 213, 180), (197, 189, 115), (32, 57, 0), (57, 82, 65), (82, 106, 98), (123, 148, 131)
FILL_MID, FILL_LIGHT, WHITE, BAR = (90, 213, 131), (115, 255, 172), (255, 255, 255), (82, 106, 90)
GREEN = [(189, 255, 213), (115, 255, 172), (90, 213, 131), (57, 164, 98)]
YELLOW = [(255, 246, 164), (255, 222, 57), (222, 172, 24), (172, 123, 8)]
RED = [(255, 189, 172), (255, 90, 57), (205, 57, 41), (148, 32, 32)]
EMPTY = [(49, 65, 65), (57, 74, 74), (65, 82, 82), (65, 82, 82)]
# box: left, top, right, bottom of the card inside its frame; the bar's fill
BOXES = [dict(box=(14, 17, 102, 39), bar=(53, 32, 48)), dict(box=(136, 76, 224, 106), bar=(174, 91, 48))]


def recolour(im, table, area):
    for y in range(area[1], area[3]):
        for x in range(area[0], area[2]):
            p = im.getpixel((x, y))
            if p in table:
                im.putpixel((x, y), table[p])


def find_bar(im, area):
    xs = [(x, y) for y in range(area[1], area[3]) for x in range(area[0], area[2]) if im.getpixel((x, y)) == FILL_MID]
    return min(x for x, _ in xs), min(y for _, y in xs) - 1, max(x for x, _ in xs) + 1


def draw_bar(im, spot, colours, part, thick):
    x0, y0, x1 = spot
    end = x0 + round((x1 - x0) * part)
    for x in range(x0, x1):
        for r in range(4):
            c = colours[r] if x < end else EMPTY[r]
            if not thick and r in (0, 3):
                c = WHITE
            im.putpixel((x, y0 + r), c)
    if thick:
        for r in range(4): # the ends, white in the old bar
            for x in (x0 - 1, x1):
                if im.getpixel((x, y0 + r)) == WHITE:
                    im.putpixel((x, y0 + r), BAR)


def proposal(base, kind):
    im = base.copy()
    areas = [(10, 15, 112, 44), (130, 74, 236, 111)]
    parts = [(YELLOW, .42), (GREEN, 1.0)]
    for area, spec, (colours, part) in zip(areas, BOXES, parts):
        spot = find_bar(im, area)
        if kind == "now":
            draw_bar(im, spot, [None, colours[2], colours[1], None], part, False)
            continue
        draw_bar(im, spot, colours, part, True)
        l, t, r, b = spec["box"]
        if kind in "AB":
            recolour(im, {FRAME: (0, 74, 57), FRAME2: (41, 98, 82), SHADOW: (65, 115, 98), EDGE: (123, 164, 139), SHADE2: (164, 189, 131)}, area)
        if kind == "B":
            strip = (l, t, r, spot[1] - 2)
            recolour(im, {CREAM: (197, 238, 205), SHADE: (148, 197, 164), SHADE2: (123, 180, 148)}, strip)
            for x in range(l + 1, r):
                if im.getpixel((x, strip[3])) == CREAM:
                    im.putpixel((x, strip[3]), (123, 189, 156))
        if kind == "C":
            recolour(im, {FRAME: (0, 82, 82), FRAME2: (41, 106, 106), SHADOW: (49, 115, 115), EDGE: (115, 164, 164),
                          CREAM: (230, 255, 246), SHADE: (172, 213, 205), SHADE2: (139, 197, 189)}, area)
    return im


def main():
    base = Image.open(sys.argv[1]).convert("RGB").resize((240, 160), 0)
    OUT.mkdir(parents=True, exist_ok=True)
    names = [("now", "Now"), ("A", "A  Same box, fuller bar, emerald frame"), ("B", "B  A, with a green name strip"), ("C", "C  Colours of the settings menu")]
    scale, view = 4, (0, 8, 240, 112)
    w, h = 240 * scale, (view[3] - view[1]) * scale
    font = ImageFont.truetype("arialbd.ttf", 30)
    sheet = Image.new("RGB", (w * 2 + 30, (h + 50) * 2 + 10), (24, 28, 32))
    draw = ImageDraw.Draw(sheet)
    for i, (kind, title) in enumerate(names):
        x, y = 10 + (i % 2) * (w + 10), (i // 2) * (h + 50) + 6
        draw.text((x + 4, y + 4), title, font=font, fill=(240, 240, 240))
        sheet.paste(proposal(base, kind).crop(view).resize((w, h), 0), (x, y + 44))
    sheet.save(OUT / "options.png")
    print("wrote", OUT / "options.png")


if __name__ == "__main__":
    main()

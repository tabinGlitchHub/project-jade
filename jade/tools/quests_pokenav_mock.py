# Project Jade (G19-a): mock-ups of the quest log as a PokéNav page, drawn over a capture of Match Call
# (out/shots/pokenav_ref/r05_mc_440.png, `jade.py shot quests jade/tools/shot/pokenav_ref.txt`).
# usage: python quests_pokenav_mock.py OUTDIR
import colorsys
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).parent))
import triple_mock as tm  # noqa: E402  (game fonts)

ROOT = Path(__file__).resolve().parents[2]
BASE = ROOT / "out" / "shots" / "pokenav_ref" / "r05_mc_440.png"
PANEL = (246, 197, 123)
WHITE, GREY = (255, 255, 255), (106, 115, 123)
INK, INK_SH = (255, 255, 255), (82, 82, 74)
DARK, DARK_SH = (82, 82, 74), (197, 172, 123)
BAR = (32, 222, 148)

QUESTS = [("Dad’s Gym", "2/2", True, False), ("The professor’s child", "DONE", False, False),
          ("A new home", "DONE", False, False)]


def fill(im, box, c):
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            im.putpixel((x, y), c)


def recolour(im, box, pairs):
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            p = im.getpixel((x, y))
            if p in pairs:
                im.putpixel((x, y), pairs[p])


def hue_shift(c, hue):
    h, l, s = colorsys.rgb_to_hls(*(v / 255 for v in c))
    r, g, b = colorsys.hls_to_rgb(hue, l, s)
    return (round(r * 255), round(g * 255), round(b * 255))


def flag(im, x, y):
    for j in range(8):
        im.putpixel((x, y + j), DARK)
    for j in range(4):
        for i in range(1, 5 - j // 2):
            im.putpixel((x + i, y + j), (255, 98, 65))


def tri(im, x, y, right, c=(90, 156, 131)):
    for j in range(7):
        w = 4 - abs(3 - j)
        for i in range(w):
            im.putpixel((x + i if right else x + 3 - i, y + j), c)


def base():
    im = Image.open(BASE).convert("RGB").resize((240, 160), Image.NEAREST)
    # the header plate: red to the jade of QUESTS on the main menu
    recolour(im, (0, 0, 90, 24), {(255, 65, 32): (41, 189, 164), (180, 0, 0): (16, 115, 98),
                                  (255, 148, 90): (123, 230, 205)})
    fill(im, (8, 4, 80, 18), (41, 189, 164))
    tm.text(im, 22, 7, "QUESTS", INK, (16, 115, 98), f=tm.NORMAL)
    # the left plate, the left box, the list, the help bar: empty them
    fill(im, (2, 40, 86, 56), PANEL)
    fill(im, (2, 71, 86, 136), PANEL)
    fill(im, (100, 7, 236, 136), PANEL)
    fill(im, (0, 146, 100, 159), BAR)
    return im


def help_bar(im, s):
    tm.text(im, 6, 149, s, INK, (16, 115, 98), f=1)


def tabs(im, name):
    tri(im, 6, 45, False)
    tri(im, 77, 45, True)
    x = 44 - tm.width(name, tm.NORMAL) // 2
    tm.text(im, x, 44, name, INK, DARK, f=tm.NORMAL)


def list_screen(tint=None):
    im = base()
    tabs(im, "MAIN")
    tm.text(im, 4, 74, "NOW", INK, DARK, f=0)
    for i, line in enumerate(["Help Wally catch", "his first", "Pokémon."]):
        tm.text(im, 4, 88 + i * 12, line, INK, DARK, f=0)
    for i, (name, status, tracked, new) in enumerate(QUESTS):
        y = 10 + i * 16
        if i == 0:
            tri(im, 103, y + 1, True)
        if tracked:
            flag(im, 110, y)
        sx = 232 - tm.width(status, 1)
        room = sx - 117 - 4
        tm.text(im, 117, y, name, INK, DARK, f=tm.NORMAL if tm.width(name, tm.NORMAL) <= room else tm.fit(name, room))
        tm.text(im, sx, y + 1, status, INK, DARK, f=1)
    help_bar(im, "A PAGE  START TRACK  B BACK")
    return tinted(im, tint)


def detail_screen(tint=None):
    im = base()
    tabs(im, "MAIN")
    tm.text(im, 4, 74, "REWARD", INK, DARK, f=0)
    tm.text(im, 4, 88, "Potion x3", INK, DARK, f=0)
    tm.text(im, 4, 110, "PROGRESS", INK, DARK, f=0)
    tm.text(im, 4, 122, "2/2", INK, DARK, f=0)
    flag(im, 104, 10)
    tm.text(im, 111, 10, "Dad’s Gym", INK, DARK, f=tm.NORMAL)
    lines = ["Dad leads the Petalburg", "Gym. He wants to see", "how strong you have", "become.", "",
             "+ Win four badges", "> Battle Dad at the Gym"]
    for i, line in enumerate(lines):
        tm.text(im, 104, 28 + i * 13, line, INK, DARK, f=0)
    help_bar(im, "A/B BACK  START TRACK")
    return tinted(im, tint)


def tinted(im, hue):
    """The panels and the backdrop in another hue (the header and the bar keep theirs)."""
    if hue is None:
        return im
    out = im.copy()
    for y in range(0, 144):
        for x in range(240):
            if y < 24 and x < 90:
                continue
            p = im.getpixel((x, y))
            if p in (INK, DARK, GREY, (0, 0, 0)):
                continue
            out.putpixel((x, y), hue_shift(p, hue))
    return out


def main():
    out = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / "out" / "quests_pokenav")
    out.mkdir(parents=True, exist_ok=True)
    for name, im in (("a_list", list_screen()), ("a_page", detail_screen()),
                     ("b_list", list_screen(0.47)), ("b_page", detail_screen(0.47))):
        im.resize((480, 320), Image.NEAREST).save(out / f"{name}.png")
        print(out / f"{name}.png")


if __name__ == "__main__":
    main()

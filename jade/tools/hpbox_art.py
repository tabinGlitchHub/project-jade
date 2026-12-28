"""Goal 26 (flow 95 §10): the HP boxes' card art and the signs drawn into it by src/jade_healthbox.c.
py -X utf8 jade/tools/hpbox_art.py   -> graphics/battle_interface/healthbox_*.png (the five cards) + src/data/jade_healthbox_gfx.h
Edit a sign or a colour here and run it again; out/hpbar_mock/signs.png shows the signs enlarged."""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
GFX = ROOT / "graphics" / "battle_interface"

# The box palette. 1-3 are the text's ink, paper and shadow; 6 is also the foe's shadow on the ground and flashes on a
# level up (AnimTask_FlashHealthboxOnLevelUp); 10 and 11 are the gender signs' colours in the strings; 12-15 one per battler.
PAL = [(0, 0, 0), (65, 65, 65), (255, 255, 222), (222, 213, 180), (189, 205, 172), (41, 139, 90), (82, 106, 98), (0, 57, 49),
       (255, 255, 255), (98, 115, 115), (230, 90, 82), (65, 180, 255), (189, 90, 189), (189, 90, 189), (189, 90, 189), (189, 90, 189)]
PAPER, RULE, DROP, EDGE = 2, 4, 6, 7
# The bar's: frame, empty light/dark, then light/mid/dark of green, yellow, red and of the HP just lost.
BAR = [(0, 0, 0), (49, 74, 66), (41, 57, 57), (57, 74, 74), (189, 255, 213), (106, 238, 164), (49, 164, 98), (255, 246, 164), (246, 205, 49),
       (189, 139, 16), (255, 189, 172), (238, 82, 57), (164, 41, 32), (255, 238, 222), (246, 205, 180), (213, 156, 131)]

W, TOP = 112, 1 # the card's width; it starts one line down in the sprite, so text fits above it
CARDS = dict(healthbox_singles_player=(64, 36), healthbox_singles_opponent=(32, 24), healthbox_singles_opponent_large=(64, 33),
             healthbox_doubles_player=(32, 24), healthbox_doubles_opponent=(32, 24), healthbox_safari=(64, 33))
# Goal 28 (G28-f): a triple battle's short card, the same for all six: (sheet height, card height, width, rule's row)
TRIPLE_CARDS = dict(healthbox_triple=(32, 19, 78, 10))

# Type: colour before calming, sign (7x7)
TYPES = [
    ("NONE", (106, 115, 115), ".####.. ##..##. ....##. ...##.. ..##... ....... ..##..."),
    ("NORMAL", (156, 156, 139), ".#####. ##...## #.....# #.....# #.....# ##...## .#####."),
    ("FIGHTING", (189, 74, 57), "....... .#.#.#. .#####. ####### ####### .#####. ..####."),
    ("FLYING", (131, 148, 230), "######. ####### ..##### .###### ...#### ..####. ...#..."),
    ("POISON", (172, 82, 164), ".#####. ####### #..#..# ####### .##.##. .#####. .#.#.#."),
    ("GROUND", (205, 156, 74), "....... ...#... ..###.. ..#.##. .##..## ####### #######"),
    ("ROCK", (172, 139, 74), "..###.. .##.##. ##.#### #.##### ####.## ###.### .#####."),
    ("BUG", (148, 172, 32), "#.....# .#.#.#. ..###.. ####### .##.##. ####### .#.#.#."),
    ("GHOST", (106, 98, 172), ".#####. ####### #..#..# #..#..# ####### ####### #.#.#.#"),
    ("STEEL", (139, 148, 172), "..###.. .#####. ###.### ##...## ###.### .#####. ..###.."),
    ("MYSTERY", (106, 115, 115), ".####.. ##..##. ....##. ...##.. ..##... ....... ..##..."),
    ("FIRE", (238, 98, 49), "...#... ...##.. ..###.. .####.# ####### ###.### .##.##."),
    ("WATER", (65, 148, 238), "...#... ...#... ..###.. .#####. .####.# .###.## ..###.."),
    ("GRASS", (90, 180, 74), ".....## ..##### .####.# .###.## .##.### .#.###. #......"),
    ("ELECTRIC", (238, 180, 24), "...###. ..###.. .###... .#####. ...##.. ..##... ..#...."),
    ("PSYCHIC", (238, 98, 139), ".#####. #.....# #.###.# #.#.#.# #.##..# #.....# .####.."),
    ("ICE", (90, 197, 213), "...#... .#.#.#. ..###.. ####### ..###.. .#.#.#. ...#..."),
    ("DRAGON", (106, 98, 230), "##...## ###.### .#####. .##.##. .#####. ..###.. ...#..."),
    ("DARK", (90, 82, 90), "..####. .###... ###.... ###.... ###.... .###... ..####."),
    ("FAIRY", (238, 139, 205), "...#... ...#... ..###.. ####### ..###.. ...#... ...#..."),
    ("STELLAR", (106, 115, 115), ".####.. ##..##. ....##. ...##.. ..##... ....... ..##..."),
]
LETTERS = dict(A="010101111101101", B="110101110101110", C="011100100100011", D="110101101101110", E="111100110100111", F="111100110100100",
               K="101101110101101", L="100100100100111", N="101111111111101", P="110101110100100", R="110101110101101", S="011100010001110",
               T="111010010010010", V="101101101101010", Z="111001010100111")
STATS = ["ATK", "DEF", "SPE", "SPA", "SPD", "ACC", "EVA"] # in the order of enum Stat, from STAT_ATK
STATUSES = ["PSN", "PAR", "SLP", "FRZ", "BRN", "FRB"]


def pack_triple(im):
    """A triple card is a 64x32 sprite and a 16x32 one (40 tiles, not 64: G28-f's six cards must leave sprite memory
    for the pop-ups and move animations). The sheet is 64 wide, the second sprite's 2x4 tiles in its last row."""
    out = Image.new("P", (64, 40), 0)
    out.putpalette(im.getpalette())
    out.paste(im.crop((0, 0, 64, 32)), (0, 0))
    for t in range(8):
        x, y = 64 + t % 2 * 8, t // 2 * 8
        out.paste(im.crop((x, y, x + 8, y + 8)), (t * 8, 32))
    return out


def card(name, sheet_h, h, w=W, rule=12, triple=False):
    im = Image.new("P", (128, sheet_h), 0)
    im.putpalette([v for c in PAL for v in c])

    def rect(x, y, w, hh, c, cut=0):
        for j in range(hh):
            k = max(0, cut - min(j, hh - 1 - j))
            for i in range(k, w - k):
                im.putpixel((x + i, y + j + TOP), c)

    rect(2, 2, w, h, DROP, 2)
    rect(0, 0, w, h, EDGE, 2)
    rect(1, 1, w - 2, h - 2, PAPER, 1)
    rect(1, rule, w - 2, 1, RULE)
    if triple:
        assert w + 2 <= 80
        im = pack_triple(im)
    im.save(GFX / f"{name}.png", bits=4)


def soft(c):
    return tuple(round(a * .75 + b * .25) for a, b in zip(c, (205, 205, 180)))


def rgb(c):
    return "RGB({}, {}, {})".format(*(min(31, round(v / 255 * 31)) for v in c))


def bits(rows):
    return "{" + ", ".join("0x%02X" % sum(1 << i for i, b in enumerate(r) if b == "#") for r in rows) + "}"


def letter(ch):
    s = LETTERS[ch]
    return [s[k:k + 3].replace("1", "#").replace("0", ".") for k in range(0, 15, 3)]


def main():
    for name, (sheet_h, h) in CARDS.items():
        card(name, sheet_h, h)
    for name, (sheet_h, h, w, rule) in TRIPLE_CARDS.items():
        card(name, sheet_h, h, w, rule, triple=True)
    out = ["// Generated by jade/tools/hpbox_art.py (goal 26); edit there.", ""]
    for name, pal in (("sBoxPalette", PAL), ("sBarPalette", BAR)):
        out += [f"static const u16 {name}[16] =", "{"] + [f"    {rgb(c)}," for c in pal] + ["};", ""]
    out += ["static const u16 sTypeTints[NUMBER_OF_MON_TYPES] =", "{"] + [f"    [TYPE_{n}] = {rgb(soft(c))}," for n, c, _ in TYPES] + ["};", ""]
    out += ["// one byte per row, bit 0 on the left", "static const u8 sTypeSigns[NUMBER_OF_MON_TYPES][7] =", "{"]
    out += [f"    [TYPE_{n}] = {bits(s.split())}," for n, _, s in TYPES] + ["};", ""]
    for name, words, prefix in (("sStatWords", STATS, "stat"), ("sStatusWords", STATUSES, "status")):
        out += [f"static const u8 {name}[][3][5] = // {', '.join(words)}", "{"]
        out += ["    {" + ", ".join(bits(letter(ch)) for ch in w) + "}," for w in words] + ["};", ""]
    (ROOT / "src/data/jade_healthbox_gfx.h").write_text("\n".join(out[:-1]) + "\n", encoding="utf-8", newline="\n")

    sheet = Image.new("RGB", (7 * 13, 3 * 12), (30, 30, 30))
    for k, (n, c, s) in enumerate(TYPES):
        assert [len(r) for r in s.split()] == [7] * 7, n
        x, y = k % 7 * 13, k // 7 * 12
        for j in range(11):
            for i in range(12):
                sheet.putpixel((x + i, y + j), soft(c))
        for j, r in enumerate(s.split()):
            for i, b in enumerate(r):
                if b == "#":
                    sheet.putpixel((x + 2 + i, y + 2 + j), (255, 255, 255))
    (ROOT / "out/hpbar_mock").mkdir(parents=True, exist_ok=True)
    sheet.resize((sheet.width * 10, sheet.height * 10), 0).save(ROOT / "out/hpbar_mock/signs.png")
    print("wrote", len(CARDS), "cards and", len(TYPES), "signs")


if __name__ == "__main__":
    main()

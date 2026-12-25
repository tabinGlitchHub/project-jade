"""Move info redesign mockups (the L-button panel in the FIGHT menu): 240x160 screens in the game's own fonts,
drawn over real captures of the FIGHT menu (out/shots/minfo_cur/), for the user to approve before any code.

    py jade/tools/moveinfo_mock.py      -> out/moveinfo_mock/*.png (+ sheet.png at 2x)

The panel runs the screen's width between the foes' HP boxes and the move list (y 53..111), its background at 70%
opacity over the battle scene; the rim, the type-coloured header and all text stay solid. Every HP box stays in
view: the foes' above the panel, the player's on top of it at the right, where they always are; the move's details
take the panel's left part. Contents: name, category, contact; power (base -> after the user's own boosts) and
accuracy; then for a damaging move a row per target with its HP bar after the hit and the damage as a share of its
HP, from the game's own damage formula (real stats; a foe's unrevealed ability or item is left out), for a status
move what it changes. No description and no list of modifiers (user, 2026-12-25). Same element registry as
battleinfo_mock: overlapping texts, icons or HP boxes fail.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from PIL import Image, ImageChops, ImageDraw

from battleinfo_mock import ROOT, Screen, png, sheet, text_width, WHITE
from startmenu_mock import _CHARMAP

_CHARMAP.setdefault("→", 0x7C)   # charmap.txt RIGHT_ARROW
_CHARMAP.setdefault("–", _CHARMAP["-"])
_CHARMAP.setdefault("—", _CHARMAP["-"])
_CHARMAP.setdefault("'", _CHARMAP["’"])

OUT = ROOT / "out" / "moveinfo_mock"
SHOTS = ROOT / "out" / "shots" / "minfo_cur"

INK = (40, 42, 58)          # the battle info menu's ink
RIM = (108, 140, 161)
OPACITY = 0.70              # GBA: BLDALPHA 11/16 panel over 5/16 scene
GOLD, DIM, LABEL = (248, 216, 112), (152, 152, 168), (214, 214, 206)
BLACK = (16, 16, 24)
UP, DOWN = (173, 239, 255), (255, 190, 180)
TYPE_COL = {"psychic": ((232, 80, 136), (168, 48, 96))}

TOP, BOTTOM = 53, 111        # under the foes' HP boxes (they end at y 51); the move list starts at y 112
RIGHT = 126                  # the move's details end here; the player's HP boxes start at x 128


def load(f):
    return Image.open(SHOTS / f).convert("RGBA").resize((240, 160), Image.NEAREST)


def player_hp_boxes(with_boxes, without):
    """The player's HP boxes as a layer: the pixels where the capture with them differs from the one without,
    right of x 120 (the move-info prompt at the left edge is not a box)."""
    a, b = load(with_boxes), load(without)
    mask = ImageChops.difference(a.convert("RGB"), b.convert("RGB")).convert("L").point(lambda v: 255 if v > 8 else 0)
    ImageDraw.Draw(mask).rectangle((0, 0, 119, 159), fill=0)
    layer = Image.new("RGBA", a.size, (0, 0, 0, 0))
    layer.paste(a, mask=mask)
    return layer


def category_icon(i):
    return png("graphics/interface/category_icons.png", (0, i * 16, 16, i * 16 + 16))


def base(name, move):
    """move: the capture suffix, e.g. 'zen' for c_zen.png (HP boxes shown) and h_zen.png (hidden)."""
    s = Screen(name)
    s.img.alpha_composite(load(f"h_{move}.png"))
    veil = Image.new("RGBA", s.img.size, (0, 0, 0, 0))
    ImageDraw.Draw(veil).rounded_rectangle((1, TOP + 1, 238, BOTTOM - 1), radius=3, fill=INK + (round(255 * OPACITY),))
    s.img.alpha_composite(veil)
    s.d.rounded_rectangle((0, TOP, 239, BOTTOM), radius=4, outline=BLACK)
    s.d.rounded_rectangle((1, TOP + 1, 238, BOTTOM - 1), radius=3, outline=RIM)
    s.blit(player_hp_boxes(f"c_{move}.png", f"h_{move}.png"), (0, 0), "player HP boxes")
    return s


def header(s, name, type_, cat, tag):
    """The name on a band in the type's colour (the PP box below names the type), contact or target and the
    category icon at its right end."""
    light, dark = TYPE_COL[type_]
    y = TOP + 2
    s.d.rounded_rectangle((2, y, RIGHT, y + 15), radius=2, fill=dark)
    s.d.rectangle((3, y + 1, RIGHT - 1, y + 2), fill=light)
    s.text(6, y + 1, name, "normal", WHITE, BLACK)
    s.blit(category_icon(cat), (RIGHT - 17, y), "category icon")
    s.text(RIGHT - 20 - text_width(tag, "narrower"), y + 3, tag, "narrower", LABEL, BLACK)


def numbers(s, power, power_col, accuracy):
    y = TOP + 19
    x = s.text(6, y, "Power", "small", GOLD, BLACK) + 3
    s.text(x, y, power, "small", power_col, BLACK)
    x = RIGHT - 2 - text_width(accuracy, "small")
    s.text(x, y, accuracy, "small", WHITE, BLACK)
    s.text(x - 3 - text_width("Acc.", "small"), y, "Acc.", "small", GOLD, BLACK)


def damage_bar(s, x, y, w, hp, lo, hi):
    """HP now; the hit's min..max roll taken off: certain loss red, the roll's spread yellow, what is left green."""
    d = s.d
    d.rectangle((x, y, x + w - 1, y + 4), fill=BLACK)
    d.rectangle((x + 1, y + 1, x + w - 2, y + 3), fill=(64, 64, 76))
    inner = w - 2
    px = lambda f: x + 1 + round(inner * max(0.0, min(1.0, f)))
    left_hi, left_lo = hp - hi, hp - lo
    if left_hi > 0:
        d.rectangle((x + 1, y + 1, px(left_hi) - 1, y + 3), fill=(88, 208, 128))
    if left_lo > 0:
        d.rectangle((px(max(left_hi, 0)), y + 1, px(left_lo) - 1, y + 3), fill=(248, 208, 56))
    d.rectangle((px(max(left_lo, 0)), y + 1, px(hp) - 1, y + 3), fill=(232, 72, 56))
    s.rect((x, y, x + w - 1, y + 4), "damage bar")


def target_row(s, row, name, hp, lo, hi, verdict, unknown=False):
    """One target: name (dim with a ? when the estimate could not count its ability), its HP bar after the hit,
    the damage as a share of its max HP and what that means at its HP now."""
    y = TOP + 32 + row * 12
    s.text(6, y, name + ("?" if unknown else ""), "narrow", DIM if unknown else WHITE, BLACK)
    damage_bar(s, 46, y + 5, 23, hp, lo, hi)
    s.text(71, y, f"{round(lo * 100)}–{round(hi * 100)}%", "narrow", WHITE, BLACK)
    s.text(RIGHT - 2 - text_width(verdict, "narrower"), y, verdict, "narrower", GOLD if verdict == "KO" else LABEL, BLACK)


def screen_physical():
    s = base("zen", "zen")
    header(s, "Zen Headbutt", "psychic", 0, "Contact")
    numbers(s, "80 → 120", UP, "90")
    target_row(s, 0, "Blissey", 1.0, 1.03, 1.21, "KO", unknown=True)
    target_row(s, 1, "Blissey", 0.5, 1.03, 1.21, "KO")
    s.check()
    return s.img


def screen_special():
    s = base("boost", "boost")
    header(s, "Psycho Boost", "psychic", 1, "")
    numbers(s, "140 → 210", UP, "90")
    target_row(s, 0, "Blissey", 1.0, 0.52, 0.62, "2 hits", unknown=True)
    target_row(s, 1, "Blissey", 0.5, 0.52, 0.62, "KO")
    s.check()
    return s.img


def screen_status():
    s = base("cosmic", "cosmic")
    header(s, "Cosmic Power", "psychic", 2, "Self")
    numbers(s, "—", WHITE, "—")
    y = TOP + 32
    for stat, now, after in (("Defense", "×0.4", "×0.5"), ("Sp. Def", "×1", "×1.5")):
        s.text(6, y, stat, "narrow", WHITE, BLACK)
        x = s.text(46, y, now, "narrow", DOWN if now.startswith("×0") else WHITE, BLACK)
        x = s.text(x + 4, y, "→", "narrow", DIM, BLACK)
        s.text(x + 4, y, after, "narrow", DOWN if after.startswith("×0") else UP, BLACK)
        y += 12
    s.check()
    return s.img


def screen_skill_swap():
    """A status move aimed at a foe: the ability you would get from each, ??? while it is unrevealed."""
    s = base("skill", "skill")
    header(s, "Skill Swap", "psychic", 2, "One foe")
    numbers(s, "—", WHITE, "—")
    y = TOP + 32
    for name, theirs in (("Blissey", "???"), ("Blissey", "Natural Cure")):
        x = s.text(6, y, name, "narrow", WHITE, BLACK)
        x = s.text(x + 4, y, "gives", "narrow", DIM, BLACK)
        s.text(x + 4, y, theirs, "narrow", DIM if theirs == "???" else WHITE, BLACK)
        y += 12
    s.check()
    return s.img


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    shots = [
        (load("m03_info_next.png"), "Now: Zen Headbutt (L in the FIGHT menu)"),
        (screen_physical(), "1. Physical: power after your boosts, damage per foe; Blissey? = ability not revealed"),
        (screen_special(), "2. Special: '2 hits' at the foe's HP now, KO = this hit is enough"),
        (screen_status(), "3. Status move on itself: the stat multipliers now -> after"),
        (load("m02_info.png"), "Now: Cosmic Power"),
        (screen_skill_swap(), "4. Status move on a foe: the ability each would give you"),
    ]
    for i, (im, _) in enumerate(shots):
        im.convert("RGB").save(OUT / f"{i}.png")
    sheet([x[0] for x in shots], [x[1] for x in shots]).save(OUT / "sheet.png")
    print("wrote", OUT / "sheet.png")


if __name__ == "__main__":
    main()

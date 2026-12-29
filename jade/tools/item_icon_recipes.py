"""Recipes for Project Jade items that have no later-game art to adapt (jade/tools/item_icon.py draw <recipe>).

A recipe is a function named after the icon file (graphics/items/icons/<name>.png) that returns a 24x24 RGBA image,
usually built with pixel_icon's shapes and ramps. Keep the body inside 1..22 so the outline fits, use at most 15
colours, and keep colours on the GBA grid (multiples of 8). A recipe may take keyword options (e.g. a tint) to
compare variants; `draw` calls it with none.
"""
from pixel_icon import GREEN, RED, STEEL, WHITE, YELLOW, Icon, ell, poly, rect, rrect

# Meteorite tints (darkest, dark, base, light), lit from the top left.
ROCK_TINTS = {
    "slate": ((40, 40, 64), (64, 64, 88), (88, 88, 112), (128, 120, 152)),       # dark grey, a hint of purple
    "gen3": ((88, 56, 56), (128, 80, 80), (160, 104, 104), (208, 136, 128)),     # vanilla Emerald's Meteorite
    "charcoal": ((32, 32, 40), (56, 56, 64), (80, 80, 88), (120, 120, 128)),     # the later games' Meteorite
    "iron": ((48, 32, 32), (80, 56, 48), (112, 80, 64), (160, 120, 96)),         # rusty iron meteorite
    "indigo": ((32, 24, 64), (48, 40, 96), (72, 64, 128), (112, 104, 168)),      # deep space blue
}
# Psychic-type pink: shadow, base, glow.
PSYCHIC_PINK = ((160, 40, 88), (248, 88, 136), (248, 184, 208))
STAR = (248, 216, 232)


def _n4(x, y):
    return ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1))


def _rock(icon, mask, ramp):
    """Four-tone rock lit from the top left (two dark bands bottom/right, a light band top/left), speckled all over
    so every part of the face has the same grain."""
    darkest, dark, base, light = ramp
    for (x, y) in mask:
        if (x + 1, y + 1) not in mask or (x + 1, y) not in mask or (x, y + 1) not in mask:
            c = darkest
        elif (x + 2, y + 2) not in mask or (x + 2, y) not in mask or (x, y + 2) not in mask:
            c = dark
        elif (x - 1, y) not in mask or (x, y - 1) not in mask or (x - 1, y - 1) not in mask:
            c = light
        else:
            c = base
            if (x * 5 + y * 3) % 7 == 0:
                c = dark
            elif (x * 3 + y * 7) % 13 == 0:
                c = light
        icon.px[(x, y)] = c


def _crater(icon, cx, cy, r, ramp):
    """A pit: shadowed on its top left inner side, lit on its bottom right rim (the opposite of a bump)."""
    pit = ell(cx - r, cy - r, cx + r, cy + r) & set(icon.px)
    for (x, y) in pit:
        icon.px[(x, y)] = ramp[0] if (x - cx) + (y - cy) < 0 else ramp[1]
    for (x, y) in ell(cx - r, cy - r, cx + r + 1, cy + r + 1) - pit:
        if (x, y) in icon.px and (x - cx) + (y - cy) > 0:
            icon.px[(x, y)] = ramp[3]


def cosmic_rune(tint="indigo"):
    """Cosmic Rune (G6-f): a meteorite (lumpy, cratered, speckled) with a theta in psychic pink set into its face,
    and a star speck."""
    ramp = ROCK_TINTS[tint]
    rock = poly([(5, 4), (11, 2), (17, 3), (21, 8), (21, 15), (18, 20), (11, 22), (5, 20), (2, 14), (2, 8)])
    rock |= ell(13, 1, 19, 7) | ell(1, 11, 6, 18)  # lumps
    rock = {(x, y) for (x, y) in rock if 1 <= x <= 22 and 1 <= y <= 22
            and sum(n in rock for n in _n4(x, y)) >= 2}
    icon = Icon()
    _rock(icon, rock, ramp)
    for cx, cy, r in ((4, 9, 2), (18, 16, 2), (17, 5, 1), (7, 19, 1)):
        _crater(icon, cx, cy, r, ramp)
    ring = ell(7, 6, 16, 17) - ell(9, 8, 14, 15)
    bar = rect(9, 11, 14, 12)
    sign = ring | bar
    # The rock's grain runs straight through the sign's openings: no shadow or glow around the strokes.
    shade, base, glow = PSYCHIC_PINK
    icon.solid(sign, base)
    icon.solid({(x, y) for (x, y) in sign if (x, y + 1) not in sign and (x + 1, y) not in sign}, shade)
    icon.solid({(x, y) for (x, y) in ring if y <= 7 or (x <= 8 and y <= 12)}, glow)
    # A star speck off the rock's top right, drawn after the outline so it floats.
    icon.solid({(22, 1), (21, 2), (22, 2), (23, 2), (22, 3)}, STAR, post=True)
    return icon.image()


GLASS = ((120, 152, 176), (184, 216, 232), (232, 248, 248))
CORK = ((112, 72, 40), (168, 112, 64), (208, 160, 104))
VISOR = ((24, 32, 72), (40, 64, 128), (120, 168, 232))


def meteor_sample():
    """Meteor Sample (G10-k): Prof. Cozmo's sample vial, a cork on top, with a chip of the indigo space rock inside
    that glows psychic pink (the virus the Space Center finds)."""
    icon = Icon()
    glass = rrect(7, 6, 16, 21, 3)
    icon.shade(glass, GLASS)
    # The glass's highlight streak and a darker back wall, so it reads as a tube.
    icon.solid(rect(9, 8, 9, 17), GLASS[2])
    icon.solid(rect(14, 8, 14, 18), GLASS[0])
    icon.shade(rrect(8, 2, 15, 6, 1), CORK)
    icon.solid(rect(7, 6, 16, 6), CORK[0])  # the cork's lip
    chip = poly([(10, 14), (13, 13), (15, 15), (14, 19), (11, 20), (9, 18)])
    chip = {(x, y) for (x, y) in chip if 8 <= x <= 15 and 12 <= y <= 20}
    _rock(icon, chip, ROCK_TINTS["indigo"])
    shade, base, glow = PSYCHIC_PINK
    icon.solid({(12, 16), (11, 17), (12, 17)}, base)
    icon.solid({(13, 15)}, glow)
    # Two glints of the glow on the glass above the chip.
    icon.solid({(12, 11), (11, 12)}, PSYCHIC_PINK[2])
    return icon.image()


def space_suit():
    """Space Suit (G10-k): the Space Center's suit, a white helmet with a dark blue visor over the suit's shoulders,
    a chest panel with a red and a green light."""
    icon = Icon()
    body = rrect(3, 13, 20, 22, 3)
    icon.shade(body, WHITE)
    icon.solid(rect(11, 14, 12, 22), WHITE[0])  # the zip down the front
    helmet = ell(5, 1, 18, 14)
    icon.shade(helmet, WHITE)
    visor = ell(7, 4, 16, 11)
    icon.shade(visor, VISOR)
    icon.solid({(9, 5), (10, 5), (8, 6), (9, 6)}, VISOR[2])  # the visor's glint
    icon.solid(rect(6, 13, 17, 13), STEEL[0])  # the neck ring
    panel = rect(6, 16, 9, 19)
    icon.solid(panel, STEEL[1])
    icon.solid({(7, 17)}, RED[1])
    icon.solid({(8, 18)}, GREEN[1])
    return icon.image()


def mail_box():
    """Mail Box (G22): Mom's portable mailbox, a red box with a rounded top, a letter in its slot and a small flag."""
    icon = Icon()
    box = rrect(3, 7, 18, 20, 4) | rect(3, 14, 18, 20)
    icon.shade(box, RED)
    icon.solid(rect(3, 19, 18, 20), RED[0])
    letter = rect(6, 4, 15, 11)
    icon.solid(letter, WHITE[2])
    icon.solid(rect(6, 11, 15, 11), RED[0])     # the slot's lip
    icon.solid({(6, 4), (7, 5), (8, 6), (9, 7), (10, 8), (11, 8), (12, 7), (13, 6), (14, 5), (15, 4)}, WHITE[0])
    icon.solid(rect(6, 14, 15, 17), WHITE[1])   # the name plate
    icon.solid(rect(8, 15, 13, 15), STEEL[1])
    icon.solid(rect(20, 6, 20, 15), STEEL[1])   # the flag's pole, up: there is mail
    icon.solid(rect(20, 4, 22, 7), GREEN[1])
    return icon.image()


EGG = ((200, 184, 136), (240, 232, 200), (255, 255, 248))
HEAT = ((168, 64, 24), (232, 120, 40), (248, 192, 88))


def incubator():
    """Incubator (G19-i): the Day-Care's egg warmer, a glass dome over a Pokémon egg (cream, green spots) on an
    orange heating base with a glowing strip."""
    icon = Icon()
    dome = ell(3, 2, 20, 24) & rect(3, 2, 20, 16)
    icon.shade(dome, GLASS)
    icon.solid({(6, 6), (6, 7), (5, 8), (5, 9), (7, 5)}, GLASS[2])  # the glass's glint
    egg = ell(8, 6, 15, 16)
    icon.shade(egg, EGG)
    icon.solid({(10, 9), (11, 9), (10, 10), (13, 12), (14, 12), (13, 13), (10, 14), (11, 14)}, GREEN[1])
    base = rrect(2, 16, 21, 21, 2)
    icon.shade(base, HEAT)
    icon.solid(rect(5, 18, 18, 18), YELLOW[2])  # the warm glow strip
    icon.solid(rect(3, 16, 20, 16), STEEL[1])   # the dome's metal rim
    return icon.image()


# Letters in bottles (G25-d): sea-glass tints (dark, base, light) and the paper.
SEA_GLASS = {
    1: ((48, 112, 80), (104, 176, 128), (184, 232, 192)),   # green
    2: ((56, 96, 152), (112, 160, 208), (192, 224, 248)),   # blue
    3: ((144, 96, 40), (208, 152, 72), (240, 208, 136)),    # amber
}
PAPER = ((200, 184, 144), (240, 232, 200), (255, 255, 240))
INK = (64, 48, 40)
DIGITS = {1: ["010", "110", "010", "010", "111"], 2: ["110", "001", "010", "100", "111"],
          3: ["110", "001", "010", "001", "110"], 5: ["111", "100", "110", "001", "110"]}


def _digit(icon, n, x0, y0):
    icon.solid({(x0 + x, y0 + y) for y, row in enumerate(DIGITS[n]) for x, c in enumerate(row) if c == "1"}, INK)


def _bottle_letter(n):
    icon = Icon()
    body = rrect(5, 9, 18, 22, 4)
    icon.shade(body, SEA_GLASS[n])
    icon.shade(rect(9, 4, 14, 9), SEA_GLASS[n])
    icon.shade(rrect(9, 1, 14, 4, 1), CORK)
    paper = rrect(9, 11, 14, 20, 1)
    icon.shade(paper, PAPER)
    _digit(icon, n, 10, 13)
    icon.solid({(7, 12), (7, 13), (7, 14), (8, 11)}, SEA_GLASS[n][2])  # the glass's glint
    return icon.image()


def bottle_letter_1():
    """Letter No. 1 (G25-d): a green sea-glass bottle, corked, a rolled letter with a 1 inside."""
    return _bottle_letter(1)


def bottle_letter_2():
    """Letter No. 2 (G25-d): the same in blue glass, a 2 on the letter."""
    return _bottle_letter(2)


def bottle_letter_3():
    """Letter No. 3 (G25-d): the same in amber glass, a 3 on the letter."""
    return _bottle_letter(3)


def brothers_letter():
    """Letter No. 5 (G25-d): the brother's new letter, a cream envelope with a red wax seal and a 5."""
    icon = Icon()
    env = rect(2, 6, 21, 19)
    icon.shade(env, PAPER)
    flap = {(x, y) for x in range(2, 22) for y in range(6, 14) if y - 6 <= min(x - 2, 21 - x) * 7 // 10}
    icon.solid({(x, y) for (x, y) in flap if (x, y + 1) not in flap or y == 13}, PAPER[0])
    icon.shade(ell(9, 10, 14, 15), RED)
    _digit(icon, 5, 16, 13)
    return icon.image()

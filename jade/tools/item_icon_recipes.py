"""Recipes for Project Jade items that have no later-game art to adapt (jade/tools/item_icon.py draw <recipe>).

A recipe is a function named after the icon file (graphics/items/icons/<name>.png) that returns a 24x24 RGBA image,
usually built with pixel_icon's shapes and ramps. Keep the body inside 1..22 so the outline fits, use at most 15
colours, and keep colours on the GBA grid (multiples of 8). A recipe may take keyword options (e.g. a tint) to
compare variants; `draw` calls it with none.
"""
from pixel_icon import Icon, ell, poly, rect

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

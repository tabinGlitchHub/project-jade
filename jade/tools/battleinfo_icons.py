"""Condition icons for the battle info menu, cut from the game's own battle-animation sprites
(graphics/battle_anims/sprites/*.png): the Spikes caltrop, Perish Song's music note, Leech Seed's sprout, the
Gen 3 confusion duck... Each is cropped to one frame, shrunk to fit 12x12 when it is larger, and given a 1px dark
stroke (no tile behind it). The few states with no sprite (Trick Room, Gravity...) are drawn in the same style.

    py jade/tools/battleinfo_icons.py          -> out/battleinfo_mock/icons.png (every icon, 4x, with names)
    py jade/tools/battleinfo_icons.py export   -> graphics/jade/battle_info/*.png + src/data/jade_battle_info_gfx.h
"""
import re
import sys
from pathlib import Path

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
SPR = ROOT / "graphics" / "battle_anims" / "sprites"
STROKE = (40, 40, 56, 255)
SIZE = 12           # glyph box; the stroke makes it 14x14


def read_pal(path):
    lines = Path(path).read_text().split()
    n = int(lines[2])
    return [tuple(int(v) for v in lines[3 + i * 3: 6 + i * 3]) for i in range(n)]


def sprite(name, frame=0, fw=None, fh=None, pal=None):
    """One frame of an animation sprite sheet as RGBA (index 0 transparent)."""
    im = Image.open(SPR / f"{name}.png")
    fw = fw or im.width
    fh = fh or min(im.width, im.height)
    per_row = im.width // fw
    x0, y0 = (frame % per_row) * fw, (frame // per_row) * fh
    im = im.crop((x0, y0, x0 + fw, y0 + fh))
    colors = read_pal(SPR / f"{pal}.pal") if pal else None
    flat = im.getpalette()
    out = Image.new("RGBA", im.size, (0, 0, 0, 0))
    src, px = im.load(), out.load()
    for y in range(im.height):
        for x in range(im.width):
            i = src[x, y]
            if i:
                px[x, y] = (colors[i] if colors else tuple(flat[i * 3: i * 3 + 3])) + (255,)
    return out


def trim(im):
    bb = im.getbbox()
    return im.crop(bb) if bb else im


def shrink(im, size=SIZE):
    """Fit into size x size: nearest-neighbour halving when it divides cleanly, else an alpha-weighted box filter."""
    im = trim(im)
    if im.width <= size and im.height <= size:
        return im
    scale = size / max(im.width, im.height)
    w, h = max(1, round(im.width * scale)), max(1, round(im.height * scale))
    # premultiply, box-filter, threshold alpha
    pre = Image.new("RGBA", im.size)
    sp, pp = im.load(), pre.load()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = sp[x, y]
            pp[x, y] = (r * a // 255, g * a // 255, b * a // 255, a)
    small = pre.resize((w, h), Image.BOX)
    out = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    s, o = small.load(), out.load()
    for y in range(h):
        for x in range(w):
            r, g, b, a = s[x, y]
            if a >= 100:
                o[x, y] = (min(255, r * 255 // a), min(255, g * 255 // a), min(255, b * 255 // a), 255)
    return out


def stroke(glyph, size=SIZE):
    """Centre the glyph in a (size+2)^2 cell and outline it (8 neighbours) in the dark ink."""
    cell = Image.new("RGBA", (size + 2, size + 2), (0, 0, 0, 0))
    g = trim(glyph)
    cell.alpha_composite(g, (1 + (size - g.width) // 2, 1 + (size - g.height) // 2))
    src = cell.load()
    out = cell.copy()
    o = out.load()
    for y in range(cell.height):
        for x in range(cell.width):
            if src[x, y][3]:
                continue
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    xx, yy = x + dx, y + dy
                    if 0 <= xx < cell.width and 0 <= yy < cell.height and src[xx, yy][3]:
                        o[x, y] = STROKE
    return out


def side_by_side(glyphs, gap=-1):
    w = sum(g.width for g in glyphs) + gap * (len(glyphs) - 1)
    h = max(g.height for g in glyphs)
    im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    x = 0
    for g in glyphs:
        im.alpha_composite(g, (x, h - g.height))
        x += g.width + gap
    return im


def recolor(im, mapping):
    out = im.copy()
    px = out.load()
    for y in range(im.height):
        for x in range(im.width):
            if px[x, y][3]:
                px[x, y] = mapping(px[x, y][:3]) + (255,)
    return out


def pixels(rows, colors):
    im = Image.new("RGBA", (len(rows[0]), len(rows)), (0, 0, 0, 0))
    for y, row in enumerate(rows):
        for x, c in enumerate(row):
            if c in colors:
                im.putpixel((x, y), colors[c] + (255,))
    return im


def wall(pal):
    """The Reflect / Light Screen wall (green_light_wall.png in the move's palette), as a small pane."""
    w = sprite("green_light_wall", 0, 64, 64, pal)
    return shrink(trim(w).crop((0, 0, 40, 56)), SIZE)


# --- the icons ---------------------------------------------------------------------------------------------

def caltrop(name, pal=None):
    return trim(sprite(name, 0, 16, 16, pal))


def spikes(layers):
    c = shrink(caltrop("spikes_new"), 7)
    return side_by_side([c] * layers, -1)


def toxic_spikes(layers):
    c = shrink(caltrop("toxic_spikes"), 7)
    return side_by_side([c] * layers, -1)


C = {
    "k": (40, 40, 56), "w": (255, 255, 255), "p": (240, 120, 200), "P": (176, 64, 160), "q": (255, 200, 240),
    "v": (160, 112, 232), "V": (96, 64, 176), "s": (184, 184, 200), "S": (120, 120, 140),
    "y": (248, 216, 64), "Y": (200, 152, 24), "r": (232, 72, 64), "b": (112, 184, 248), "B": (48, 104, 200),
}

TRICK_ROOM = pixels([
    "PPPPPPPPPPPP",
    "PqpqpqpqpqpP",
    "PpPPPPPPPPpP",
    "PqP......PqP",
    "PpP......PpP",
    "PqP......PqP",
    "PpP......PpP",
    "PqP......PqP",
    "PpPPPPPPPPpP",
    "PqpqpqpqpqpP",
    "PPPPPPPPPPPP",
], C)

GRAVITY = pixels([
    "..vv....vv..",
    "..vv....vv..",
    "..vv....vv..",
    "vvvvvv.vvvvvv"[:12],
    ".vvvv...vvvv",
    "..vv.....vv.",
    "............",
    "SSSSSSSSSSSS",
    "SssssssssssS",
    "SSSSSSSSSSSS",
], C)

WEB = pixels([
    "w....w....w.",
    ".w...w...w..",
    "..wwwwwww...",
    "..w..w..w...",
    "wwww.w.wwwww",
    "..w..w..w...",
    "..w.www.w...",
    "..wwwwwww...",
    ".w...w...w..",
    "w....w....w.",
], C)

SAFEGUARD = pixels([
    ".gggggggggg.",
    "gGGGGGGGGGGg",
    "gGGwGGGGGGGg",
    "gGwGGGGGGGGg",
    "gGGGGGGGGGGg",
    ".gGGGGGGGGg.",
    ".gGGGGGGGGg.",
    "..gGGGGGGg..",
    "...gGGGGg...",
    "....gGGg....",
    ".....gg.....",
], {**C, "g": (56, 144, 72), "G": (120, 216, 120)})

SPIRAL = pixels([
    "...pppppp...",
    "..p......p..",
    ".p..pppp..p.",
    "p..p....p..p",
    "p.p..pp..p.p",
    "p.p.p..p.p.p",
    "p.p.p.p..p.p",
    "p.p..p..p..p",
    "p..p...p..p.",
    ".p..ppp..p..",
    "..p.....p...",
    "...ppppp....",
], {**C, "p": (240, 96, 184)})

# Jade G10-k: Space Terrain, a ringed planet
SPACE = pixels([
    "..........w.",
    "....VVVV....",
    "..VVvvvvVV..",
    ".VvvvvvvvvV.",
    "yyyyyyyyyyyy",
    ".YVvvvvvvVY.",
    "..VVvvvvVV..",
    "....VVVV....",
    ".w..........",
], C)

WONDER_ROOM = recolor(TRICK_ROOM, lambda c: (112, 184, 248) if c == C["p"] else (48, 104, 200) if c == C["P"] else (200, 232, 255))
MAGIC_ROOM = recolor(TRICK_ROOM, lambda c: (248, 216, 64) if c == C["p"] else (200, 120, 24) if c == C["P"] else (255, 240, 176))


def icons():
    """name -> (14x14 RGBA icon, what it shows)."""
    I = {}

    def add(key, glyph, note):
        I[key] = (stroke(shrink(glyph)), note)

    # side conditions
    add("reflect", wall("blue_light_wall"), "Reflect: its blue wall")
    add("lightscreen", wall(None), "Light Screen: its green wall")
    add("auroraveil", recolor(wall("blue_light_wall"), lambda c: (min(255, c[0] + 60), min(255, c[1] + 40), 255) if sum(c) > 380 else (c[0] // 2 + 80, c[1], c[2])), "Aurora Veil: an icy wall")
    add("tailwind", recolor(trim(sprite("whirlwind_lines")), lambda c: (152, 216, 248) if sum(c) > 400 else (72, 144, 216)), "Tailwind: its wind streaks")
    add("safeguard", SAFEGUARD, "Safeguard: a green veil (drawn)")
    add("mist", sprite("mist_cloud", 0, 32, 16), "Mist: its cloud")
    add("luckychant", sprite("gold_stars", 0, 16, 24), "Lucky Chant: its gold stars")
    add("stealthrock", side_by_side([trim(sprite("stealth_rock", 0, 16, 16))] * 2, -2), "Stealth Rock: the pointed stones")
    for n in (1, 2, 3):
        add(f"spikes{n}", spikes(n), f"Spikes: {n} caltrop(s), one per layer")
    for n in (1, 2):
        add(f"toxicspikes{n}", toxic_spikes(n), f"Toxic Spikes: {n} poison caltrop(s)")
    add("stickyweb", WEB, "Sticky Web: the web (redrawn small)")
    # the Pokemon's own states
    add("confusion", sprite("duck", 0, 16, 16), "Confusion: Gen 3's circling duck")
    add("perish", sprite("music_notes", 0, 16, 16), "Perish Song: the note")
    add("leechseed", sprite("leech_seed", 1, 16, 16), "Leech Seed: the sprout")
    add("taunt", sprite("anger", 0, 16, 16), "Taunt: the anger mark")
    add("encore", sprite("clapping", 0, 16, 16), "Encore: clapping hands")
    add("infatuation", sprite("magenta_heart", 0, 16, 16), "Infatuation: the heart")
    add("curse", sprite("curse_nail", 0, 32, 16), "Curse: the nail")
    add("ingrain", sprite("roots", 1, 32, 32), "Ingrain: the roots")
    add("aquaring", sprite("bubble", 0, 16, 16), "Aqua Ring: a bubble")
    add("crit", sprite("focus_energy", 3, 16, 16), "Focus Energy: its flame")
    add("drowsy", sprite("letter_z", 0, 32, 32), "Yawn: Rest's Z")
    add("lockon", sprite("lock_on", 0, 32, 32), "Lock-On: the reticle")
    add("cantescape", sprite("mean_look", 0, 64, 64), "Can't escape: Mean Look's eye")
    add("bound", sprite("chain_link", 0, 16, 16), "Bound / Octolock: a chain link")
    add("destinybond", sprite("ghostly_spirit", 0, 32, 32), "Destiny Bond: the spirit")
    add("grudge", sprite("purple_flame", 0, 16, 16), "Grudge: the purple flame")
    add("charge", sprite("spark_1", 1, 16, 16, "spark"), "Charge: the spark")
    add("saltcure", sprite("salt_particle", 0, 16, 16), "Salt Cure: a salt crystal")
    add("syrupy", sprite("syrup_bomb_blob", 0, 16, 16), "Syrup Bomb: the blob")
    add("autotomize", sprite("gear", 0, 32, 32), "Autotomize: the gear")
    add("identified", sprite("magnifying_glass", 0, 32, 32), "Foresight / Miracle Eye: the lens")
    add("torment", sprite("devil", 0, 32, 32), "Torment: the devil")
    add("noability", sprite("x_sign", 0, 64, 64), "Gastro Acid / disabled: the X")
    add("tarshot", sprite("poison_bubble", 0, 16, 16), "Tar Shot: a tar bubble")
    # field
    add("trickroom", TRICK_ROOM, "Trick Room (drawn)")
    add("wonderroom", WONDER_ROOM, "Wonder Room (drawn)")
    add("magicroom", MAGIC_ROOM, "Magic Room (drawn)")
    add("gravity", GRAVITY, "Gravity (drawn)")
    add("electric", sprite("spark_1", 0, 16, 16, "spark"), "Electric Terrain: the spark")
    add("grassy", sprite("leaf", 0, 16, 16), "Grassy Terrain: a leaf")
    add("misty", sprite("pink_cloud", 0, 32, 32), "Misty Terrain: the pink mist")
    add("psychic", SPIRAL, "Psychic Terrain: the spiral (redrawn small)")
    add("space", SPACE, "Space Terrain: a ringed planet (drawn)")
    add("sun", weather_glyph("sun"), "Sun: the battle's weather glyph")
    add("rain", weather_glyph("rain"), "Rain: the battle's weather glyph")
    add("sandstorm", weather_glyph("sandstorm"), "Sandstorm")
    add("snow", weather_glyph("snow"), "Snow")
    add("fog", weather_glyph("fog"), "Fog")
    add("strongwinds", recolor(trim(sprite("whirlwind_lines")), lambda c: (232, 232, 240) if sum(c) > 400 else (136, 136, 168)), "Strong Winds: gray wind streaks")
    # the rest of the states the menu lists
    add("nightmare", recolor(sprite("snore_z"), lambda c: (176, 112, 232) if sum(c) > 300 else (96, 48, 160)), "Nightmare: a purple Z")
    add("healblock", HEAL_BLOCK, "Heal Block: a crossed-out heart (drawn)")
    add("embargo", sprite("item_bag"), "Embargo: the bag")
    add("stockpile", sprite("orbs", 0, 16, 16), "Stockpile: an orb")
    add("telekinesis", sprite("pink_orb"), "Telekinesis: a psychic orb")
    add("magnetrise", sprite("electric_orbs", 0, 8, 8), "Magnet Rise: electric orbs")
    add("mudsport", sprite("dirt_mound"), "Mud Sport: mud")
    add("watersport", sprite("water_droplet", 0, 32, 32), "Water Sport: a droplet")
    add("wish", sprite("yellow_star"), "Wish: the star")
    add("trickortreat", sprite("wisp_fire", 0, 32, 32), "Trick-or-Treat: a ghostly wisp")
    add("imprison", sprite("hexes", 0, 16, 16), "Imprison: a hex")
    add("forestscurse", sprite("leaves", 0, 16, 16), "Forest's Curse: leaves")
    add("bide", sprite("red_fist"), "Bide: the fist")
    add("rampage", sprite("red_explosion", 0, 32, 32), "Rampaging: the explosion")
    add("futuresight", sprite("eye_sparkle", 0, 16, 16), "Future Sight: the sparkle")
    add("uproar", sprite("jagged_music_note", 0, 32, 32), "Uproar: the jagged note")
    add("smackdown", sprite("rock_small", 0, 16, 40), "Smack Down: a rock")
    add("fairylock", recolor(sprite("chain_link", 0, 16, 16), lambda c: (248, 168, 216) if sum(c) > 380 else (200, 88, 160)), "Fairy Lock: a pink chain")
    add("rainbow", sprite("rainbow_rings", 0, 8, 8), "Rainbow: the rings")
    add("swamp", sprite("mud_bomb", 0, 32, 32), "Swamp: mud")
    add("seaoffire", sprite("small_ember", 0, 32, 32), "Sea of Fire: the embers")
    add("throatchop", sprite("chop"), "Throat Chop: the chop")
    add("laserfocus", sprite("reticle", 0, 16, 16), "Laser Focus: the reticle")
    add("gmaxfire", sprite("fire", 0, 32, 32), "G-Max Wildfire: fire")
    add("gmaxrock", sprite("rocks", 0, 32, 32), "G-Max Volcalith: rocks")
    add("steelsurge", recolor(side_by_side([trim(sprite("stealth_rock", 0, 16, 16))] * 2, -2), lambda c: (216, 224, 232) if sum(c) > 330 else (128, 136, 152)), "G-Max Steelsurge: steel shards")
    add("gmaxvine", sprite("razor_leaf", 0, 16, 16), "G-Max Vine Lash: a leaf blade")
    add("gmaxwater", sprite("water_column", 0, 16, 16), "G-Max Cannonade: water")
    add("wideopen", sprite("sword", 0, 32, 32), "Glaive Rush: the sword")
    add("powertrick", sprite("power_trick", 0, 32, 32), "Power Trick / swaps")
    add("slowstart", sprite("speed_dust", 0, 16, 16), "Slow Start: dust")
    add("recharge", sprite("sweat_bead"), "Recharging: the sweat bead")
    add("charging", sprite("lightbulb", 0, 16, 16), "Charging a move")
    add("skyhigh", sprite("white_feather", 0, 32, 32), "In the sky: the feather")
    add("submerged", sprite("small_bubbles", 0, 16, 16), "Underwater: bubbles")
    add("underground", sprite("dirt_mound"), "Underground: the mound")
    add("concealed", sprite("gray_smoke", 0, 16, 16, "purple_gas_cloud"), "Vanished: a dark cloud")
    add("minimized", MINIMIZED, "Minimized (drawn)")
    add("flashfire", sprite("small_ember", 0, 32, 32), "Flash Fire: the flame")
    add("micle", sprite("berry_normal", 0, 32, 32), "Micle Berry: the berry")
    add("generic", GENERIC, "anything else (drawn)")
    return I


HEAL_BLOCK = pixels([
    "..pp....pp..",
    ".pqqp..pqqp.",
    "pqqqqppqqqqp",
    "pqqqqqqqqqqp",
    "pqqqqqqqqqrp",
    ".pqqqqqqqrp.",
    "..pqqqqqrp..",
    "...pqqqrp...",
    "....pqrp....",
    "....rrp.....",
    "...rr.......",
    "..rr........",
], {**C, "p": (176, 64, 160), "q": (248, 152, 200)})

MINIMIZED = pixels([
    "....ss....",
    "...swws...",
    "...swws...",
    "....ss....",
], C)

GENERIC = pixels([
    "..wwwwww..",
    ".wbbbbbbw.",
    "wbbbwwbbbw",
    "wbbbbbbbbw",
    "wbbbwwbbbw",
    "wbbbwwbbbw",
    "wbbbwwbbbw",
    ".wbbbbbbw.",
    "..wwwwww..",
], C)


# --- export to the ROM -------------------------------------------------------------------------------------

# Every enum BattleInfoLabels entry that gets its own picture; the rest use "generic".
LABEL_ICON = {
    "HARSH_SUNLIGHT": "sun", "EXTREMELY_HARSH_SUNLIGHT": "sun", "RAIN": "rain", "HEAVY_RAIN": "rain",
    "SANDSTORM": "sandstorm", "SNOW": "snow", "FOG": "fog", "STRONG_WINDS": "strongwinds",
    "ELECTRIC_TERRAIN": "electric", "GRASSY_TERRAIN": "grassy", "MISTY_TERRAIN": "misty", "PSYCHIC_TERRAIN": "psychic",
    "TRICK_ROOM": "trickroom", "MAGIC_ROOM": "magicroom", "WONDER_ROOM": "wonderroom", "GRAVITY": "gravity",
    "CRITICAL_HIT_BOOST": "crit", "CONFUSION": "confusion", "INFATUATION": "infatuation", "NIGHTMARE": "nightmare",
    "DROWSY": "drowsy", "ENCORE": "encore", "NO_ABILITY": "noability", "TORMENT": "torment", "TAILWIND": "tailwind",
    "LUCKY_CHANT": "luckychant", "GRUDGE": "grudge", "HEALING_PREVENTED": "healblock", "IDENTIFIED": "identified",
    "MOVE_DISABLED": "noability", "CANT_ESCAPE": "cantescape", "LOCK_ON": "lockon", "EMBARGO": "embargo",
    "CHARGE": "charge", "MIST": "mist", "SAFEGUARD": "safeguard", "STEALTH_ROCK": "stealthrock",
    "STOCKPILING": "stockpile", "TAUNT": "taunt", "TELEKINESIS": "telekinesis", "MAGNET_RISE": "magnetrise",
    "TOXIC_SPIKES": "toxicspikes1", "MUD_SPORT": "mudsport", "WISH": "wish", "STICKY_WEB": "stickyweb",
    "INGRAIN": "ingrain", "CURSE": "curse", "TRICK_OR_TREAT": "trickortreat", "LIGHT_SCREEN": "lightscreen",
    "REFLECT": "reflect", "IMPRISON": "imprison", "PERISHING": "perish", "SPIKES": "spikes1",
    "WATER_SPORT": "watersport", "DESTINY_BOND": "destinybond", "FORESTS_CURSE": "forestscurse",
    "LEECH_SEED": "leechseed", "BOUND": "bound", "BIDE": "bide", "RAMPAGING": "rampage",
    "FUTURE_ATTACK": "futuresight", "UPROAR": "uproar", "AQUA_RING": "aquaring", "AUTOTOMIZE": "autotomize",
    "SMACK_DOWN": "smackdown", "FAIRY_LOCK": "fairylock", "RAINBOW": "rainbow", "SWAMP": "swamp",
    "SEA_OF_FIRE": "seaoffire", "THROAT_CHOP": "throatchop", "AURORA_VEIL": "auroraveil",
    "LASER_FOCUS": "laserfocus", "TAR_SHOT": "tarshot", "OCTOLOCK": "bound", "G_MAX_WILDFIRE": "gmaxfire",
    "G_MAX_VOLCALITH": "gmaxrock", "G_MAX_STEELSURGE": "steelsurge", "G_MAX_VINE_LASH": "gmaxvine",
    "G_MAX_CANNONADE": "gmaxwater", "WIDE_OPEN": "wideopen", "STANCE_SWAP": "powertrick",
    "SLOW_START": "slowstart", "SALT_CURE": "saltcure", "SYRUPY": "syrupy", "RECHARGING": "recharge",
    "CHARGING": "charging", "SKY_HIGH": "skyhigh", "SUBMERGED": "submerged", "UNDERGROUND": "underground",
    "CONCEALED": "concealed", "MINIMIZED": "minimized", "ATK_DEF_SWAPPED": "powertrick", "FLASH_FIRE": "flashfire",
    "MICLE_BERRY": "micle",
    "SPACE_TERRAIN": "space", "SPACE_TERRAIN_MOVES": "space", "SPACE_TERRAIN_AIM": "space",
}
# Layered hazards: the C code adds (layers - 1) to the first icon's enum value, so icons() adds them in order.

GFX = ROOT / "graphics" / "jade" / "battle_info"
HEADER = ROOT / "src" / "data" / "jade_battle_info_gfx.h"
ICON_PAL_FIRST, ICON_PAL_COUNT = 7, 8      # BG palettes 7..14 hold the icons
ICON_TILE_FIRST = 4                        # BG2 tiles 0..3 stay blank


def gba(c):
    return tuple(min(248, (v + 4) // 8 * 8) for v in c[:3])


def save_indexed(path, rows, palette):
    im = Image.new("P", (len(rows[0]), len(rows)))
    flat = []
    for c in list(palette) + [(0, 0, 0)] * (16 - len(palette)):
        flat += list(c)
    im.putpalette(flat)
    im.putdata([v for r in rows for v in r])
    im.save(path)


def rgb555(c):
    return (c[0] >> 3) | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def pack_palettes(icons16):
    """Split the icons into ICON_PAL_COUNT groups of similar colours (k-means over a hue/value histogram), then
    give each group one 14-colour palette (median cut over all its pixels; colour 1 is the stroke).
    Returns [{"keys": [...], "pal": [14 colours]}] and the icons remapped to their group's palette."""
    import colorsys
    import random
    stroke_c = gba(STROKE)
    keys = list(icons16)

    def feature(im):
        h = [0.0] * 14
        n = 0
        for p in im.get_flattened_data():
            if p[3] < 128 or gba(p) == stroke_c:
                continue
            hh, ll, ss = colorsys.rgb_to_hls(*(v / 255 for v in p[:3]))
            if ss < 0.18 or ll > 0.92 or ll < 0.1:
                h[12 if ll > 0.5 else 13] += 1     # greys: light / dark
            else:
                h[int(hh * 12) % 12] += 1
            n += 1
        return [v / max(1, n) for v in h]

    feats = {k: feature(icons16[k]) for k in keys}
    dist = lambda a, b: sum((x - y) ** 2 for x, y in zip(a, b))
    rnd = random.Random(7)
    best = None
    for attempt in range(12):
        cents = [feats[k] for k in rnd.sample(keys, ICON_PAL_COUNT)]
        for _ in range(40):
            assign = {k: min(range(ICON_PAL_COUNT), key=lambda c: dist(feats[k], cents[c])) for k in keys}
            new = []
            for c in range(ICON_PAL_COUNT):
                mem = [feats[k] for k in keys if assign[k] == c]
                new.append([sum(v) / len(mem) for v in zip(*mem)] if mem else cents[c])
            if new == cents:
                break
            cents = new
        cost = sum(dist(feats[k], cents[assign[k]]) for k in keys)
        if best is None or cost < best[0]:
            best = (cost, assign)
    assign = best[1]
    groups, out = [], {}
    for c in range(ICON_PAL_COUNT):
        mem = [k for k in keys if assign[k] == c]
        if not mem:
            continue
        px = [p[:3] for k in mem for p in icons16[k].get_flattened_data() if p[3] >= 128 and gba(p) != stroke_c]
        uniq = sorted({gba(p) for p in px})
        if len(uniq) <= 14:
            pal = uniq
        else:
            rgb = Image.new("RGB", (len(px), 1))
            rgb.putdata(px)
            q = rgb.quantize(14, Image.Quantize.MEDIANCUT)
            lut = q.getpalette()[:14 * 3]
            pal = sorted({gba(tuple(lut[i * 3:i * 3 + 3])) for i in range(14)})
        for k in mem:
            im = icons16[k].copy()
            o = im.load()
            for y in range(16):
                for x in range(16):
                    p = o[x, y]
                    if p[3] >= 128 and gba(p) != stroke_c:
                        c2 = gba(p)
                        o[x, y] = min(pal, key=lambda q: sum((q[j] - c2[j]) ** 2 for j in range(3))) + (255,)
            out[k] = im
        groups.append({"keys": mem, "pal": pal, "cols": set(pal)})
    return groups, out


def chrome_tiles():
    """BG1 chrome: 0 = background ink, 1..9 = a rounded box (TL T TR / L C R / BL B BR) inset 1px.
    Indices: 1 ink, 2 rim, 3 fill, 4 top light, 5 bottom shade."""
    W = 24
    box = [[1] * W for _ in range(W)]
    for y in range(1, W - 1):
        for x in range(1, W - 1):
            edge = x in (1, W - 2) or y in (1, W - 2)
            box[y][x] = 2 if edge else 3
    for y in range(2, W - 2):          # inner light and shade lines
        for x in range(2, W - 2):
            if y == 2:
                box[y][x] = 4
            elif y == W - 3:
                box[y][x] = 5
    for (cx, cy) in ((1, 1), (W - 2, 1), (1, W - 2), (W - 2, W - 2)):   # round the corners
        box[cy][cx] = 1
        dx, dy = (1 if cx == 1 else -1), (1 if cy == 1 else -1)
        box[cy][cx + dx] = 2
        box[cy + dy][cx] = 2
        box[cy + dy][cx + dx] = 2
    tiles = [[[1] * 8 for _ in range(8)]]
    for ty in range(3):
        for tx in range(3):
            tiles.append([row[tx * 8:tx * 8 + 8] for row in box[ty * 8:ty * 8 + 8]])
    rows = []
    for y in range(8):
        line = []
        for t in tiles:
            line += t[y]
        rows.append(line)
    return rows


INK_BG = (40, 42, 58)
CHROME_PALS = {   # name -> (rim, fill, light, shade)
    "PLAYER": ((41, 123, 180), (57, 148, 222), (104, 180, 240), (41, 123, 180)),
    "PLAYER_SEL": ((255, 255, 255), (96, 176, 240), (160, 216, 255), (57, 148, 222)),
    "FOE": ((164, 74, 0), (197, 106, 16), (224, 140, 56), (164, 74, 0)),
    "FOE_SEL": ((255, 255, 255), (224, 136, 64), (248, 184, 120), (197, 106, 16)),
    "PANEL_PLAYER": ((41, 123, 180), (76, 104, 132), (96, 124, 152), (60, 84, 112)),
    "PANEL_FOE": ((164, 74, 0), (124, 92, 80), (144, 112, 96), (100, 72, 64)),
}


def export():
    GFX.mkdir(parents=True, exist_ok=True)
    I = icons()
    keys = list(I)
    icons16 = {}
    for k in keys:
        cell = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
        cell.alpha_composite(I[k][0], (1, 1))
        icons16[k] = cell
    groups, icons16 = pack_palettes(icons16)
    stroke_c = gba(STROKE)
    table, tile = {}, ICON_TILE_FIRST
    gfx_lines, load_lines = [], []
    for gi, g in enumerate(groups):
        pal = [(0, 0, 0), stroke_c] + g["pal"]
        rows = []
        for fi, k in enumerate(g["keys"]):
            table[k] = (tile + fi * 4, ICON_PAL_FIRST + gi)
            for y in range(16):
                line = []
                for x in range(16):
                    p = icons16[k].getpixel((x, y))
                    if p[3] < 128:
                        line.append(0)
                    else:
                        c = gba(p)
                        line.append(1 if c == stroke_c else pal.index(c))
                rows.append(line)
        save_indexed(GFX / f"icons_{gi}.png", rows, pal)
        gfx_lines.append(f'static const u32 sBInfoIcons{gi}_Gfx[] = INCGFX_U32("graphics/jade/battle_info/icons_{gi}.png", ".4bpp");')
        gfx_lines.append(f'static const u16 sBInfoIcons{gi}_Pal[] = INCGFX_U16("graphics/jade/battle_info/icons_{gi}.png", ".gbapal");')
        load_lines.append(f"    {{sBInfoIcons{gi}_Gfx, sBInfoIcons{gi}_Pal, {len(g['keys']) * 4}, {tile}, {ICON_PAL_FIRST + gi}}},")
        tile += len(g["keys"]) * 4
    assert tile <= 512, "icons overflow BG2's charblock"
    save_indexed(GFX / "chrome.png", chrome_tiles(), [(0, 0, 0), INK_BG] + [c for c in CHROME_PALS["PLAYER"]])

    enum_name = lambda k: "BINFO_ICON_" + k.upper()
    order = keys
    h = ["// Generated by jade/tools/battleinfo_icons.py export. Don't edit: change the tool and run it again.",
         "// Condition icons for the battle info menu: 16x16 BG2 blocks (TL TR BL BR tiles) and their palettes.",
         "#ifndef GUARD_JADE_BATTLE_INFO_GFX_H", "#define GUARD_JADE_BATTLE_INFO_GFX_H", "",
         "enum BattleInfoIcon", "{"]
    h += [f"    {enum_name(k)}," for k in order]
    h += ["    BINFO_ICON_COUNT", "};", "",
          "struct BattleInfoIconGfx { u16 tile; u8 palette; };",
          "static const struct BattleInfoIconGfx sBattleInfoIconGfx[BINFO_ICON_COUNT] =", "{"]
    h += [f"    [{enum_name(k)}] = {{{table[k][0]}, {table[k][1]}}}," for k in order]
    h += ["};", ""]
    h += gfx_lines
    h += ["", "struct BattleInfoIconSheet { const u32 *gfx; const u16 *pal; u16 tiles; u16 firstTile; u8 palette; };",
          "static const struct BattleInfoIconSheet sBattleInfoIconSheets[] =", "{"]
    h += load_lines
    h += ["};", "", "// enum BattleInfoLabels -> icon",
          "static const u8 sBattleInfoLabelIcon[INFO_COUNT] =", "{"]
    labels = re.findall(r"^\s+INFO_(\w+),", (ROOT / "include/constants/battle_info.h").read_text(), re.M)
    for lab in labels:
        if lab in ("NONE", "COUNT"):
            continue
        h.append(f"    [INFO_{lab}] = {enum_name(LABEL_ICON.get(lab, 'generic'))},")
    h += ["};", "", f'static const u32 sBattleInfoChrome_Gfx[] = INCGFX_U32("graphics/jade/battle_info/chrome.png", ".4bpp");',
          "#define BINFO_CHROME_TILE_COUNT 10", "",
          "enum BattleInfoChromePalette", "{"]
    h += [f"    BINFO_CHROME_{n}," for n in CHROME_PALS]
    h += ["    BINFO_CHROME_COUNT", "};", "",
          "// colour 1 background ink, 2 rim, 3 fill, 4 top light, 5 bottom shade",
          "static const u16 sBattleInfoChromePals[BINFO_CHROME_COUNT][6] =", "{"]
    for n, (rim, fill, light, shade) in CHROME_PALS.items():
        vals = ", ".join(f"0x{rgb555(c):04X}" for c in ((0, 0, 0), INK_BG, rim, fill, light, shade))
        h.append(f"    [BINFO_CHROME_{n}] = {{{vals}}},")
    h += ["};", "", "#endif // GUARD_JADE_BATTLE_INFO_GFX_H", ""]
    HEADER.write_text("\n".join(h), encoding="utf-8", newline="\n")
    missing = [lab for lab in labels if lab not in ("NONE", "COUNT") and lab not in LABEL_ICON]
    print(f"{len(order)} icons in {len(groups)} palettes, {tile - ICON_TILE_FIRST} tiles; generic for: {', '.join(missing)}")
    # preview straight from the indexed sheets, as the GBA will show them
    out = ROOT / "out" / "battleinfo_mock"
    out.mkdir(parents=True, exist_ok=True)
    prev = Image.new("RGB", (16 * 12 + 4, ((len(order) + 11) // 12) * 18 + 4), CHROME_PALS["PLAYER"][1])
    for i, k in enumerate(order):
        t, p = table[k]
        gi = p - ICON_PAL_FIRST
        sheet = Image.open(GFX / f"icons_{gi}.png")
        fi = (t - sum(len(groups[j]["keys"]) * 4 for j in range(gi)) - ICON_TILE_FIRST) // 4
        cell = sheet.crop((0, fi * 16, 16, fi * 16 + 16))
        rgba = cell.convert("RGBA")
        px, src = rgba.load(), cell.load()
        for y in range(16):
            for x in range(16):
                if src[x, y] == 0:
                    px[x, y] = (0, 0, 0, 0)
        prev.paste(rgba, (2 + (i % 12) * 16, 2 + (i // 12) * 18), rgba)
    prev.resize((prev.width * 4, prev.height * 4), Image.NEAREST).save(out / "icons_rom.png")
    print("wrote", HEADER.relative_to(ROOT), "and", out / "icons_rom.png")


def weather_glyph(name):
    """The glyph of graphics/battle_interface/weather_indicators/<name>.png without its cream tile
    (the glyph uses palette indices 9 and up, Sandstorm also the tile's tans inside the cream)."""
    im = Image.open(ROOT / "graphics/battle_interface/weather_indicators" / f"{name}.png")
    flat, src = im.getpalette(), im.load()
    out = Image.new("RGBA", im.size, (0, 0, 0, 0))
    o = out.load()
    for y in range(im.height):
        for x in range(im.width):
            i = src[x, y]
            if 10 <= x <= 21 and y <= 12 and (i >= 9 or i not in (0, 2)):  # sand uses the tile's own tans
                o[x, y] = tuple(flat[src[x, y] * 3: src[x, y] * 3 + 3]) + (255,)
    return trim(out)


def main():
    out = ROOT / "out" / "battleinfo_mock"
    out.mkdir(parents=True, exist_ok=True)
    I = icons()
    cols, scale = 6, 4
    cw, ch = 150, 14 * scale + 26
    rows = (len(I) + cols - 1) // cols
    s = Image.new("RGBA", (cols * cw, rows * ch), (24, 26, 32, 255))
    d = ImageDraw.Draw(s)
    for i, (k, (im, note)) in enumerate(I.items()):
        x, y = (i % cols) * cw, (i // cols) * ch
        bg = Image.new("RGBA", (14 * scale + 8, 14 * scale + 8), (57, 148, 222, 255))
        s.alpha_composite(bg, (x + 4, y + 4))
        s.alpha_composite(im.resize((14 * scale, 14 * scale), Image.NEAREST), (x + 8, y + 8))
        s.alpha_composite(im, (x + 14 * scale + 18, y + 8))  # 1x
        d.text((x + 14 * scale + 18, y + 26), k, fill=(230, 230, 235))
        d.text((x + 4, y + 14 * scale + 12), note[:24], fill=(170, 170, 180))
    s.save(out / "icons.png")
    print("wrote", out / "icons.png", len(I), "icons")


if __name__ == "__main__":
    export() if sys.argv[1:] == ["export"] else main()

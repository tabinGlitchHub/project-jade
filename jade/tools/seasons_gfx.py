"""Season tiles (goal 27, flow 45): snow on roofs, fallen petals and leaves, and what lies in the air.

Writes src/data/jade_seasons_gfx.h. The game copies these tiles over the tileset's own once it is loaded, so the maps and
the tilesets stay as they are. `preview` draws the changed metatiles to out/seasons_mock/roofs.png.
"""
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import mapview as v  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]

# Roofs: metatiles -> how the snow lies. Colours: palette index of the roof -> index of the snow, in the same palette.
# "cover": the whole surface. "drip": the first rows only, with an uneven edge.
WARM = {11: 1, 12: 1, 13: 2, 14: 3}
FLAT = {11: 1, 12: 1, 13: 1, 14: 2}
BLUE = {9: 1, 10: 1, 11: 1, 12: 1, 13: 2, 14: 3}  # 11 to 14 as WARM: Mart and Pokémon Center share tiles
ROOFS = {
    "gTileset_General": [
        ([8, 9, 10], 1, WARM, "cover"),  # houses
        ([72, 73, 74, 75], 1, WARM, "cover"), ([80, 81, 82, 83], 1, WARM, "drip"),  # Pokémon Center
        ([40, 41, 43], 0, BLUE, "cover"), ([48, 49, 50, 51], 0, BLUE, "drip"),      # Mart
        ([426, 427, 428, 434, 435, 436, 440, 441, 442, 443, 444, 450, 451, 453], 5, FLAT, "cover"),  # Gyms
    ],
}

# The towns' own roofs: metatiles whose whole surface gets snow, and those where it only hangs over. The colours are found
# (Left as in vanilla: Dewford and Fallarbor, no whites to use; Lavaridge, hot springs; Slateport's green hut, uneven.)
# in the palette: a roof's colours are the saturated ones that are not outline, the snow is the palette's own whites.
TOWN_ROOFS = {
    "gTileset_Petalburg": ([520, 521, 522, 528, 608, 609, 620, 621, 622, 524, 525, 526, 578, 579], []),
    "gTileset_Rustboro": ([584, 585, 586, 587, 588, 589, 616, 617, 618, 619, 620], [592, 593, 594, 595, 596, 597]),
    "gTileset_Lilycove": ([557, 558, 559, 605, 606, 607, 595, 596, 586, 659, 660, 661, 840, 841, 842], [848, 849, 850]),
    "gTileset_Slateport": ([661, 662, 663, 669, 670, 671], []),
    "gTileset_Mauville": ([643, 644, 645, 701, 702, 904, 905, 906], []),
}


# Roofs whose ridge and slope share a palette: only tiles with this colour, the ridge's own, get snow.
RIDGE = {("gTileset_Petalburg", 10): 11}
# Tiles that other metatiles use too, where those show the same ridge (looked at one by one).
SAME_RIDGE = {"gTileset_Petalburg": {516, 532}, "gTileset_Lilycove": {697, 713}}


def town_roofs(sym):
    T = v.tileset(sym)
    out = []
    for ids, how in zip(TOWN_ROOFS[sym], ("cover", "drip")):
        for m in ids:
            for pal in sorted({e >> 12 for e in T.metatiles[m - 512] if (e & 0x3FF) >= 512}):
                lum = lambda c: (c[0] * 3 + c[1] * 6 + c[2]) / 10
                cols = (T if pal >= 6 else v.tileset("gTileset_General")).palettes[pal]
                white = sorted((i for i, c in enumerate(cols) if i and lum(c) >= 200 and max(c) - min(c) <= 40), key=lambda i: -lum(cols[i]))
                roof = [i for i, c in enumerate(cols) if i and i != 15 and lum(c) >= 85 and max(c) - min(c) > 40 and i not in white]
                if not white or not roof:
                    print(f"  {sym} {m}: palette {pal} has no whites")
                    continue
                top = max(lum(cols[i]) for i in roof)
                low = min(lum(cols[i]) for i in roof)
                step = lambda i: 0 if top == low else (top - lum(cols[i])) / (top - low)  # 0 light, 1 dark
                colours = {}
                for i in roof:  # with too few whites the roof's dark lines stay as they are
                    shade = 0 if step(i) < 0.45 else 1 if step(i) < 0.85 else 2
                    if shade < len(white):
                        colours[i] = white[shade]
                out.append(([m], pal, colours, how))
    return out


ROOFS.update({sym: town_roofs(sym) for sym in TOWN_ROOFS})
EDGE = [3, 4, 5, 4, 4, 5, 4, 3]  # how deep the snow hangs, per column; the same mirrored, so tiles meet and can be flipped

# Litter: four ground tiles per season, on general tiles that nothing uses.
LITTER_FIRST = 490
PETALS = [[(1, 2), (5, 6)], [(3, 4)], [(6, 1), (2, 6)], [(4, 2)]]
SHAPE = [(0, 0), (1, 0), (1, 1)]


def litter(season):
    G = v.tileset("gTileset_General")
    out = []
    for i, spots in enumerate(PETALS):
        t = list(G.tile_indices(2 + i % 2))
        for n, (x, y) in enumerate(spots):
            for k, (dx, dy) in enumerate(SHAPE):
                colours = (9, 10) if season == "spring" else (2, 3)
                t[(y + dy) % 8 * 8 + (x + dx) % 8] = colours[1 if k == 2 or (n + i) % 2 else 0]
        out.append(t)
    return out


# What drifts through the air: two frames each. a and b are colours 10 and 11 of the weather palette, the only two no other
# picture uses (9 is the shadow under people); w is its white, 15.
DRIFT = {
    "spring": ["........ .wa..... waab.... .aab.... ..b..... ........ ........ ........",
               "........ ..wa.... ..waa... ...ab... ...b.... ........ ........ ........"],
    "autumn": ["...a.... ..aaa... .aaaab.. ..aabb.. ...ab... ....b... ........ ........",
               "........ .aa..... .aaaa... ..aaab.. ...abb.. ....bb.. ........ ........"],
    "winter": ["........ .ww..... .wwa.... ..ab.... ........ ........ ........ ........",
               "........ ..w..... .www.... wwwwa... .wwab... ..ab.... ........ ........"],
}


def drift(season):
    return [[{".": 0, "a": 10, "b": 11, "w": 15}[c] for c in frame if c != " "] for frame in DRIFT[season]]


ICE, GLINT, ICE_SHADE = 9, 5, 10  # colours of the second tree palette in winter that no tree uses
TREE_TILES = (8, 9, 10, 11, 24, 25, 27, 40, 41, 43, 56, 57, 59, 204, 205, 384, 385, 400, 401, 416, 417, 418, 419, 420, 421)


def ice():
    """A glint across the tile, its spill over the next and the one before, and a thin one. They meet along the diagonals. Then the shade."""
    def tile(on):
        return [GLINT if on(x + y) else ICE for y in range(8) for x in range(8)]
    # the band is five pixels wide where x + y, counted from the first tile, is 5 to 9
    return [tile(lambda s: 5 <= s <= 9), tile(lambda s: s + 8 <= 9), tile(lambda s: s - 8 >= 5), tile(lambda s: s == 7), [ICE_SHADE] * 64]


def ice_tile(tx, ty):
    """The tile of ice drawn at a place, in tiles of the map: as GetIceTile (src/jade_season.c)."""
    tx, ty = tx + 14, ty + 14  # MAP_OFFSET
    glint = lambda x, y: (x + y) % 6 == 0 and (x - y + (x + y) // 6 * 10 + 1024) % 28 < 18
    a, b, c, d, _ = ice()
    if glint(tx, ty):
        return a
    if glint(tx - 1, ty) and glint(tx, ty - 1):
        return b
    if glint(tx + 1, ty) and glint(tx, ty + 1):
        return c
    return d if glint(tx - 1, ty - 1) else [ICE] * 64


NEVER_FREEZE = ("MAP_SOOTOPOLIS_CITY", "MAP_MT_PYRE_SUMMIT", "MAP_SAFARI_ZONE")


HOLE_Y = 23  # the hole's middle in its picture


def hole(rx, ry, line=None):
    """A round hole in the ice, 16x32 as eight tiles, in the weather palette: white rim, grey wall at the back, blue water.

    line: (x, y) of the pixel under the rod's tip, for the fishing line down into the water."""
    def color(x, y):
        dx, dy = x - 7.5, y - HOLE_Y
        if line and x == line[0] and line[1] <= y <= HOLE_Y:
            return 4
        if (dx / rx) ** 2 + (dy / ry) ** 2 > 1:
            return 0
        if (dx / (rx - 1)) ** 2 + (dy / (ry - 1)) ** 2 > 1:
            return 15
        return 4 if (dx / (rx - 1)) ** 2 + ((dy - 1.6) / (ry - 1)) ** 2 > 1 else 3
    return [[color(tx + x, ty + y) for y in range(8) for x in range(8)] for ty in (0, 8, 16, 24) for tx in (0, 8)]


def battle_palettes(name):
    """A battle background's 48 colours, vanilla then {season: ...}: its greens in the season's colours."""
    import colorsys

    lines = (ROOT / f"graphics/battle_environment/{name}/palette.pal").read_text().split("\n")[3:]
    old = [tuple(map(int, line.split())) for line in lines if line.strip()]

    def swap(i, c, season, ice=False):
        h, l, s = colorsys.rgb_to_hls(*(x / 255 for x in c))
        d = h * 360
        # colours 1 and 11 to 15 are the sky behind, in all four pictures; the rest is ground
        if ice and 175 < d < 240 and s > 0.4 and l < 0.8:  # the water
            h, l, s = 0.56, l + (1 - l) * 0.55, 0.7
        elif not (50 if name == "plain" else 62) <= d <= (200 if name == "plain" else 175) or s < 0.12:
            return c
        elif season == "spring":
            h, l, s = (0.93, l + (1 - l) * 0.4, min(s, 0.6)) if i % 16 in (1, 11, 12, 13, 14, 15) else (0.27, l, s * 0.85)
        elif season == "autumn":
            h, l, s = 0.105 if l < 0.6 else 0.125, l * 0.93, min(s, 0.62)
        else:
            h, l, s = 0.58, l + (1 - l) * 0.55, min(s, 0.45)
        return tuple(round(x * 255) for x in colorsys.hls_to_rgb(h, l, s))

    new = {season: [swap(i, c, season) for i, c in enumerate(old)] for season in ("spring", "autumn", "winter")}
    new["ice"] = [swap(i, c, "winter", True) for i, c in enumerate(old)]
    return old, new


def snow_tiles(sym):
    T = v.tileset(sym)
    base = 0 if sym == "gTileset_General" else 512
    done, by = {}, {}
    for ids, pal, colours, how in ROOFS[sym]:
        for m in ids:
            for k, e in enumerate(T.metatiles[m - base]):
                n, hflip, vflip = e & 0x3FF, e >> 10 & 1, e >> 11 & 1
                if e >> 12 != pal or not n or n < base or (how == "drip" and k % 4 >= 2):
                    continue
                n -= base
                t = list(T.tile_indices(n))
                new = t[:]
                if (sym, pal) in RIDGE and RIDGE[sym, pal] not in t:
                    continue
                for y in range(8):
                    for x in range(8):
                        sx, sy = 7 - x if hflip else x, 7 - y if vflip else y  # as seen on the map
                        c = t[y * 8 + x]
                        if c in colours and (how == "cover" or sy < EDGE[sx]):
                            new[y * 8 + x] = 3 if how == "drip" and sy == EDGE[sx] - 1 else colours[c]
                if new == t:
                    continue
                if n in done and done[n] != new:
                    print(f"  tile {n}: metatiles {by[n]} and {m} want different snow; the first wins")
                    continue
                done[n], by[n] = new, m
    roof = {m for ids, *_ in ROOFS[sym] for m in ids}
    others = defaultdict(set)
    for m, mt in enumerate(T.metatiles):
        for e in mt:
            if (e & 0x3FF) - base in done and m + base not in roof:
                others[m + base].add(e & 0x3FF)
    if others and base:  # a fence or a wall with the same tile: that tile keeps its look
        for n in set().union(*others.values()) - SAME_RIDGE.get(sym, set()):
            del done[n - base]
    elif others:
        print("  also changes metatiles", dict(others))
    return done


def packed(tile):
    return [sum(tile[y * 8 + x] << 4 * x for x in range(8)) for y in range(8)]


def write():
    out = ["// Generated by jade/tools/seasons_gfx.py. Do not edit.\n", f"#define LITTER_TILE {LITTER_FIRST}\n"]

    def tiles(name, ts):
        body = "\n".join("    " + " ".join(f"0x{w:08X}," for w in packed(t)) for t in ts)
        out.append(f"static const u32 {name}[] =\n{{\n{body}\n}};\n")

    for s in ("spring", "autumn"):
        tiles(f"sLitterTiles_{s.title()}", litter(s))
    for s in ("spring", "autumn", "winter"):
        tiles(f"sDriftTiles_{s.title()}", drift(s))
    tiles("sIceTiles", ice())
    tiles("sHoleTiles_Small", hole(4, 3.4))
    tiles("sHoleTiles_Full", hole(6.6, 5.6))
    tiles("sHoleTiles_Line", hole(6.6, 5.6, (6, 15)))  # the rod held still, then pulled up by a bite
    tiles("sHoleTiles_LongLine", hole(6.6, 5.6, (7, 5)))
    row = lambda p: "{" + ", ".join(f"0x{r >> 3 | g >> 3 << 5 | b >> 3 << 10:04X}" for r, g, b in p) + "}"
    for name in ("tall_grass", "long_grass", "plain", "pond_water"):
        _, new = battle_palettes(name)
        out.append(f"static const u16 sBattlePalettes_{name.title().replace('_', '')}[3][48] = // spring, autumn, winter\n{{\n"
                   + "\n".join(f"    {row(new[s])}," for s in ("spring", "autumn", "winter")) + "\n};\n")
        if name == "pond_water":
            out.append(f"static const u16 sBattlePalette_FrozenPond[48] = {row(new['ice'])};\n")
    rows = []
    for sym in ROOFS:
        done = snow_tiles(sym)
        name = sym.removeprefix("gTileset_")
        order = sorted(done)
        tiles(f"sSnowTiles_{name}", [done[n] for n in order])
        runs, i = [], 0  # neighbouring tiles are copied together
        while i < len(order):
            j = i
            while j + 1 < len(order) and order[j + 1] == order[j] + 1:
                j += 1
            runs.append((order[i], j - i + 1))
            i = j + 1
        out.append(f"static const struct SeasonTileRun sSnowRuns_{name}[] =\n{{\n" + "\n".join(f"    {{{a}, {n}}}," for a, n in runs) + "\n};\n")
        rows.append(f"    {{&{sym}, sSnowTiles_{name}, sSnowRuns_{name}, ARRAY_COUNT(sSnowRuns_{name})}},")
        print(f"{name}: {len(order)} snow tiles in {len(runs)} runs")
    out.append("static const struct SeasonTileset sSnowTilesets[] =\n{\n" + "\n".join(rows) + "\n};\n")
    (ROOT / "src/data/jade_seasons_gfx.h").write_text("\n".join(out), encoding="utf-8", newline="\n")


OUTDOOR = ("MAP_TYPE_TOWN", "MAP_TYPE_CITY", "MAP_TYPE_ROUTE", "MAP_TYPE_OCEAN_ROUTE")


def outdoor_maps():
    for m in v.map_folders():
        j = v.map_json(m)
        if j["map_type"] in OUTDOOR and v.layouts()[j["layout"]]["primary_tileset"] == "gTileset_General":
            yield m


def draw(L, x0, y0, w, h, patches=None):
    """Pixels of a part of a map as (palette, colour index) of the visible layer, with the snow tiles if given."""
    import numpy as np

    pal, idx, tile = (np.zeros((h * 16, w * 16), int) for _ in range(3))
    for ty in range(h):
        for tx in range(w):
            if not (0 <= x0 + tx < L.width and 0 <= y0 + ty < L.height):
                continue
            for k, e in enumerate(L.metatile(L.blocks[(y0 + ty) * L.width + x0 + tx] & 0x3FF)[0] or ()):
                n = e & 0x3FF
                t = np.array((patches or {}).get(n) or L.tile(n)).reshape(8, 8)
                t = t[:, ::-1] if e >> 10 & 1 else t
                t = t[::-1] if e >> 11 & 1 else t
                y, x = ty * 16 + k // 2 % 2 * 8, tx * 16 + k % 2 * 8
                on = t > 0
                for a, val in ((pal, e >> 12), (idx, t[on]), (tile, n)):
                    a[y:y + 8, x:x + 8][on] = val
    return pal, idx, tile


def secondary_patches(L_json):
    lay = v.layouts()[L_json["layout"]]
    out = {}
    for sym, base in ((lay["primary_tileset"], 0), (lay["secondary_tileset"], 512)):
        if sym in ROOFS:
            out.update({n + base: t for n, t in PATCHES[sym].items()})
    return out


def check():
    """Compares every changed tile with the vanilla one, by itself and in place on every outdoor map."""
    import numpy as np

    bad = 0

    def fail(text):
        nonlocal bad
        bad += 1
        print("  BAD:", text)

    for sym in ROOFS:
        T = v.tileset(sym)
        for n, new in PATCHES[sym].items():
            old = T.tile_indices(n)
            if [c == 0 for c in old] != [c == 0 for c in new]:
                fail(f"{sym} tile {n}: the see-through part changed")
            surface = set().union(*(set(c) for _, _, c, _ in ROOFS[sym]))
            for a, b in zip(old, new):
                if a != b and a not in surface:
                    fail(f"{sym} tile {n}: colour {a} is not roof but became {b}")
                    break
    G = v.tileset("gTileset_General")
    taken = {c for n in TREE_TILES for c in G.tile_indices(n)} & {ICE, GLINT, ICE_SHADE}
    if taken:
        fail(f"colours {sorted(taken)} are both ice and tree")
    for i in range(LITTER_FIRST, LITTER_FIRST + 5):
        if len(set(G.tile_indices(i))) != 1:
            fail(f"litter tile {i} is not blank in vanilla")
    # in place: snow must not stop at a tile's edge where vanilla's roof runs on. Every pair of neighbouring metatiles
    # on the outdoor maps is looked at once per pair of tilesets.
    seams, maps, buildings, seen = Counter(), 0, 0, set()
    surfaces = {(p, c) for sym in ROOFS for _, p, colours, _ in ROOFS[sym] for c in colours}
    for m in outdoor_maps():
        L = v.Layout(m)
        maps += 1
        patches = secondary_patches(L.json)
        tiles_of = {b: [e & 0x3FF for e in L.metatile(b)[0] or ()] for b in {b & 0x3FF for b in L.blocks}}
        if any(LITTER_FIRST <= n < LITTER_FIRST + 5 for ts in tiles_of.values() for n in ts):
            fail(f"{m} uses a litter tile")
        snowy = {b for b, ts in tiles_of.items() if any(n in patches for n in ts)}
        buildings += bool(snowy)
        for at, block in enumerate(L.blocks):
            x, y, a = at % L.width, at // L.width, block & 0x3FF
            for dx, dy in ((1, 0), (0, 1)):
                if x + dx >= L.width or y + dy >= L.height:
                    continue
                b = L.blocks[at + dx + dy * L.width] & 0x3FF
                key = (L.json["layout"] if max(a, b) >= 512 else "", a, b, dx)
                if key in seen or not (a in snowy or b in snowy):
                    continue
                seen.add(key)
                pal, idx, _ = draw(L, x, y, 1 + dx, 1 + dy)
                _, new, _ = draw(L, x, y, 1 + dx, 1 + dy, patches)
                if dy:  # turned, so that the line to look at always runs downwards
                    pal, idx, new = pal.T, idx.T, new.T
                for line in (8, 16):  # inside the first metatile, and between the two
                    for q in range(idx.shape[0]):
                        one, two = (pal[q, line - 1], idx[q, line - 1]), (pal[q, line], idx[q, line])
                        if one[0] == two[0] and one in surfaces and two in surfaces \
                                and (idx[q, line - 1] != new[q, line - 1]) != (idx[q, line] != new[q, line]):
                            seams["left/right" if dx else "above/below", a if line == 8 else (a, b)] += 1
    print(f"{maps} outdoor maps, {buildings} with snowy roofs, {bad} bad tiles")
    for k, n in seams.most_common(20):
        print("  snow stops at a tile edge:", k, n, "pixels")
    return bad


def season_tables():
    """The colour tables of src/jade_season.c, so that the check uses what the game uses."""
    import re

    src = (ROOT / "src/jade_season.c").read_text(encoding="utf-8")
    h = lambda t: tuple(int(t[i:i + 2], 16) >> 3 for i in (0, 2, 4))
    greens = [[h(c) for c in row] for row in re.findall(r"COLOR\(0x(\w+), 0x(\w+), 0x(\w+), 0x(\w+)\)", src)]
    after = lambda name: [h(c) for c in re.findall(r"HEX\(0x(\w+)\)", src[src.index(name):src.index("};", src.index(name))])]
    return greens, after("sFlowerColors[3][3]"), after("sTreeColors[3][2][4]")


SEASONS = ["spring", "autumn", "winter"]
DRIFT_COLORS = {"spring": ("FFB4CD", "DE7B9C"), "autumn": ("EE8431", "A43920"), "winter": ("CDDEEE", "9CB4D5")}  # as sDriftColors
ICE_LOOK = [{9: (0xB4 >> 3, 0xDE >> 3, 0xF6 >> 3), ICE_SHADE: (0x7B >> 3, 0xA4 >> 3, 0xC5 >> 3), GLINT: (0xE6 >> 3, 0xF6 >> 3, 0xFF >> 3)}.get(i, (99, 99, 99)) for i in range(16)]


def compare(png, map_id, season, px, py, reach=0):
    """Every 8x8 tile of a capture (240x160) must be a tile vanilla has at that place, in one of the season's versions.

    Tiles under people, Pokémon and signs cannot match; they are listed as places, to look at. Returns the places.
    """
    import numpy as np
    from PIL import Image

    s = SEASONS.index(season)
    greens, flowers, trees = season_tables()
    swap = {row[0]: row[1 + s] for row in greens}
    shot = np.asarray(Image.open(png).convert("RGB")) >> 3
    L = v.Layout(map_id)
    patches = secondary_patches(L.json) if season == "winter" else {}
    look = []
    for p in range(13):
        cols = [tuple(c >> 3 for c in col) for col in L.palette(p)]
        cols = [swap.get(c, c) for c in cols]
        if p == 2:
            cols[9:12] = flowers[3 * s:3 * s + 3]
        look.append(cols)
    look += [[(99, 99, 99)] * 16] * 3  # 13 to 15 are not the map's: never a match
    tree_looks = [look[2][:1] + trees[8 * s + 4 * a:8 * s + 4 * a + 4] + look[2][5:] for a in (0, 1)]
    litter_tiles = litter(season) if season != "winter" else []

    frames = []  # the ground flowers move: tiles 508 to 511
    for i in range(3):
        im = Image.open(ROOT / f"data/tilesets/primary/general/anim/flower/{i}.png")
        a = np.asarray(im) & 15
        frames.append([a[y:y + 8, x:x + 8].ravel().tolist() for y in range(0, a.shape[0], 8) for x in range(0, a.shape[1], 8)])
    flakes = {tuple(int(c[i:i + 2], 16) >> 3 for i in (0, 2, 4)) for c in ("FFFFFF", *DRIFT_COLORS[season])}
    known = {}

    def variants(tx, ty):
        if (tx, ty) not in known:
            known[tx, ty] = make_variants(tx, ty)
        return known[tx, ty]

    def make_variants(tx, ty):  # in tiles of 8 pixels
        mx, my = tx // 2, ty // 2
        if not (0 <= mx < L.width and 0 <= my < L.height):
            return None
        mid = L.blocks[my * L.width + mx] & 0x3FF
        mt = L.metatile(mid)[0]
        k = ty % 2 * 2 + tx % 2
        layers = [mt[k], mt[k + 4]]
        what = v.behaviors()[L.metatile(mid)[1] & 0xFF]
        ice_here = None
        if season == "winter" and what in ("MB_POND_WATER", "MB_PUDDLE") and not map_id.startswith(NEVER_FREEZE):
            if mt[k] & 0x3FF == 270:
                ice_here = [ICE_SHADE] * 64
            elif mt[k] & 0x3FF == 286 or what == "MB_POND_WATER":
                ice_here = ice_tile(tx, ty)
        out = []
        flower = next((e & 0x3FF for e in layers if 508 <= e & 0x3FF < 512), None)
        for lit in [None] + (litter_tiles if mid == 1 else []) + ([f[flower - 508] for f in frames] if flower else []):
            for a in range(3):
                for b in range(3):  # the tree and the tip over it have their own colours
                    img = np.zeros((8, 8, 3), int)
                    for n, (e, alt) in enumerate(zip(layers, (a, b))):
                        t = np.array((lit if lit and (e & 0x3FF == flower if flower else n == 0) else None) or patches.get(e & 0x3FF) or L.tile(e & 0x3FF)).reshape(8, 8)
                        t = t[:, ::-1] if e >> 10 & 1 else t
                        t = t[::-1] if e >> 11 & 1 else t
                        pal = look[e >> 12] if e >> 12 != 2 or not alt else tree_looks[alt - 1]
                        if ice_here and n == 0:
                            t, pal = np.array(ice_here).reshape(8, 8), ICE_LOOK
                        img[t > 0] = np.array(pal)[t[t > 0]]
                    out.append(img)
        return out

    def misses(ox, oy, step=1):
        bad = []
        for ty in range(0, 21, step):
            for tx in range(0, 31, step):
                x, y = tx * 8 - ox % 8, ty * 8 - oy % 8
                if x < 0 or y < 0 or x > 232 or y > 152:
                    continue
                vs = variants((ox + x) // 8, (oy + y) // 8)
                if vs is None:
                    continue
                here = shot[y:y + 8, x:x + 8]
                fits = False
                for img in vs:  # what drifts through the air may cover a few pixels
                    off = (here != img).any(-1)
                    if off.sum() <= 20 and all(tuple(c) in flakes for c in here[off]):
                        fits = True
                        break
                if not fits:
                    bad.append((x, y))
        return bad

    # the place given is where the player was put; after a walk, the nearest place that fits best
    best = None
    for d in range(0, reach + 1):
        for x in {px - d, px + d}:
            ox, oy = x * 16 - 112, py * 16 - 72
            rough = len(misses(ox, oy, 4))
            if best is None or rough < best[0]:
                best = (rough, x, ox, oy)
    return best[1], misses(best[2], best[3])


SPOTS = [("MAP_PETALBURG_CITY", 5, 1, 6, 6), ("MAP_PETALBURG_CITY", 11, 3, 8, 7), ("MAP_PETALBURG_CITY", 23, 8, 6, 6),
         ("MAP_PETALBURG_CITY", 18, 12, 6, 6)]


def town_preview(syms, name):
    """For every town roof metatile the first place it stands on a map, vanilla above, snow below."""
    from PIL import Image

    shots, seen = [], set()
    for sym in syms:
        for m in outdoor_maps():
            L = v.Layout(m)
            if v.layouts()[L.json["layout"]]["secondary_tileset"] != sym:
                continue
            for at, b in enumerate(L.blocks):
                b &= 0x3FF
                if b in TOWN_ROOFS[sym][0] and (sym, b) not in seen:
                    x, y = max(0, at % L.width - 2), max(0, at // L.width - 1)
                    area = [L.blocks[(y + j) * L.width + x + i] & 0x3FF for j in range(6) for i in range(7)
                            if y + j < L.height and x + i < L.width]
                    seen.update((sym, a) for a in area)
                    pics = []
                    for patches in (None, secondary_patches(L.json)):
                        pal, idx, _ = draw(L, x, y, 7, 6, patches)
                        im = Image.new("RGB", (112, 96))
                        im.putdata([L.palette(p)[c] for p, c in zip(pal.ravel().tolist(), idx.ravel().tolist())])
                        pics.append(im)
                    shots.append(pics)
    cols = 5
    W = Image.new("RGB", (cols * 116, -(-len(shots) // cols) * 204), (200, 0, 200))
    for i, (a, b) in enumerate(shots):
        W.paste(a, (i % cols * 116, i // cols * 204))
        W.paste(b, (i % cols * 116, i // cols * 204 + 100))
    W.resize((W.width * 2, W.height * 2), 0).save(ROOT / f"out/seasons_mock/{name}.png")
    print(name, len(shots), "places")


def preview():
    """Real buildings from the maps, vanilla above, snow below."""
    from PIL import Image

    spots = SPOTS
    k = 3
    W = Image.new("RGB", (sum(s[3] for s in spots) * 16 + 8 * len(spots), 2 * 7 * 16 + 8), (30, 30, 34))
    X = 0
    for m, x, y, w, h in spots:
        L = v.Layout(m)
        for row, patches in enumerate((None, secondary_patches(L.json))):
            pal, idx, _ = draw(L, x, y, w, h, patches)
            im = Image.new("RGB", (w * 16, h * 16))
            im.putdata([L.palette(p)[c] for p, c in zip(pal.ravel().tolist(), idx.ravel().tolist())])
            W.paste(im, (X, row * (7 * 16 + 8)))
        X += w * 16 + 8
    W.resize((W.width * k, W.height * k), 0).save(ROOT / "out/seasons_mock/roofs.png")


PATCHES = {}

if __name__ == "__main__":
    PATCHES.update({sym: snow_tiles(sym) for sym in ROOFS})
    if "check" in sys.argv:
        sys.exit(1 if check() else 0)
    if "towns" in sys.argv:  # towns NAME...
        names = sys.argv[sys.argv.index("towns") + 1:]
        town_preview(["gTileset_" + n for n in names], "towns")
        sys.exit()
    if "compare" in sys.argv:  # compare [reach=N] PNG MAP season x y [PNG MAP season x y ...]
        a = sys.argv[sys.argv.index("compare") + 1:]
        reach = int(a.pop(0)[6:]) if a[0].startswith("reach=") else 0
        for i in range(0, len(a), 5):
            at, bad = compare(a[i], a[i + 1], a[i + 2], int(a[i + 3]), int(a[i + 4]), reach)
            print(f"{Path(a[i]).stem} at {at},{a[i + 4]}: {len(bad)} of 600 tiles differ: {bad}")
        sys.exit()
    write()
    preview()

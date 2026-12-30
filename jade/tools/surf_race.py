"""Project Jade G30: the Slateport surf race's course (flow 100).

The race runs from the beach of Route 109 down to Route 108's west end, round a buoy and back (the user's pick, 2026-12-29).
This tool reads the real water of both maps, plans every racer's line through the checkpoints, adds each rival's mistakes and
writes the game's table, src/data/jade_surf_race.h. It also prints the race times and draws a review picture.

    python jade/tools/surf_race.py            # check and print the times
    python jade/tools/surf_race.py --apply    # write src/data/jade_surf_race.h
    python jade/tools/surf_race.py --png OUT.png

Coordinates are the course's: Route 109's own tiles; Route 108 (60x20, joined to 109's left edge at 109's y 40) is x - 60,
y + 40. Lines are on the grid, one tile at a time, as the player moves: a racer at F frames a tile takes F * tiles frames,
plus its stalls.
"""
from __future__ import annotations

import argparse
import json
import heapq
import io
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mapview  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
OUT_H = ROOT / "src" / "data" / "jade_surf_race.h"

R108_DX, R108_DY = -60, 40          # Route 108 tile (x, y) is course (x - 60, y + 40)

# Racers line up in the water off the beach's southern tip, facing south; the finish is the same water line on the way back.
START_Y = 26
FINISH_Y = 25                       # reaching this row (or above) after the last checkpoint finishes the race
# The start line: six tiles a tile apart (the user, 2026-12-29). The player's slot comes from the last race's place: 1st on
# the far left (the inside line, a perk of winning), 6th or out on the far right; the first race in the middle
# (FIRST_SLOT). The rivals fill the other slots in their order.
SLOTS = [15, 17, 19, 21, 23, 25]
FIRST_SLOT = 2
PLAYER_START = (SLOTS[FIRST_SLOT], START_Y)     # the review picture's player


def rival_slots(player_slot):
    return [k for k in range(len(SLOTS)) if k != player_slot]

# Checkpoints in order. A buoy counts as passed once the racer reaches its line: the buoy's column on a leg that runs west
# or east, its row on one that runs north or south ("pass", the way the leg runs), anywhere across the water (the user,
# 2026-12-29: touching the buoy is not needed). Rivals plan the same way, so their best is the player's best.
# 108(x, y) means a Route 108 tile.
def r108(x, y):
    return (x + R108_DX, y + R108_DY)

CHECKPOINTS = [
    # name,            buoy,             pass
    ("West isle",      (6, 45),          "W"),
    ("Old ship",       r108(28, 7),      "W"),
    ("Turn buoy",      r108(2, 8),       "W"),
    ("Rocks 1",        r108(12, 14),     "E"),
    ("Rocks 2",        r108(35, 14),     "E"),
    ("Rocks 3",        r108(52, 13),     "E"),
    ("Home buoy",      (14, 37),         "N"),
]
PASS_DIRS = {"S": 1, "N": 2, "W": 3, "E": 4}     # DIR_SOUTH.. in the game


def crossed(q, buoy, way):
    """Has a racer on tile q reached the buoy's line?"""
    return {"W": q[0] <= buoy[0], "E": q[0] >= buoy[0], "N": q[1] <= buoy[1], "S": q[1] >= buoy[1]}[way]

# The rivals: name, rider (female: May's surfing sprite, else Brendan's, in racers' colours), mount, frames a tile (1.6x = 5, 1.33x = 6, 1x = 8), start tile, mistakes.
# A mistake is ("stall", after_checkpoint, frames_into_leg_tiles, frames)  the racer bumps and stops (an "!")
#            or ("via", leg, (x, y))                              the racer goes through that tile on that leg (a wide or
#                                                                 long line); leg n runs from checkpoint n-1 to n (leg 0 from the
#                                                                 start, leg 7 to the finish).
# Their Pokémon are at the next badge's level cap (the user, 2026-12-29: "so it seems more fair"); speed comes from its
# Speed stat as the player's does (G18-d): iv, ev and nature (+10% Speed) below, the two fast rivals' trained for it.
# top: the rider's colour (light, mid, dark): a swimmer's cap and trunks, a swimmer girl's swimsuit.
RIVALS = [
    dict(name="RAY", female=False, mount="SHARPEDO", iv=31, ev=252, nature=True,
         top=((255, 98, 74), (205, 41, 32), (106, 16, 16)),
         mistakes=[("stall", 2, 6, 160), ("via", 5, r108(44, 12))]),
    dict(name="MARINA", female=True, mount="STARMIE", iv=31, ev=0, nature=False,
         top=((123, 189, 255), (49, 115, 222), (24, 49, 115)),
         mistakes=[("via", 3, r108(1, 13)), ("stall", 4, 10, 60), ("via", 7, (24, 34))]),
    dict(name="DUNCAN", female=False, mount="GOLDUCK", iv=15, ev=0, nature=False,
         top=((115, 222, 98), (41, 156, 57), (16, 74, 32)),
         mistakes=[("via", 1, (14, 46)), ("stall", 3, 4, 60), ("via", 6, (30, 48))]),
    dict(name="CORAL", female=True, mount="SEAKING", iv=15, ev=0, nature=False,
         top=((255, 164, 213), (222, 90, 156), (115, 32, 82)),
         mistakes=[("stall", 1, 12, 50), ("via", 4, r108(20, 9)), ("via", 7, (8, 31))]),
    dict(name="WADE", female=False, mount="KINGLER", iv=15, ev=0, nature=False,
         top=((255, 222, 74), (222, 156, 16), (115, 74, 0)),
         mistakes=[("via", 2, r108(20, 11)), ("via", 5, r108(42, 7)), ("stall", 6, 8, 70)]),
]
CAPS = (31, 33, 42, 46, 58)     # the vanilla caps from badge 5 on (src/jade_difficulty.c sLevelCaps), for the report


def speed_stat(base, level, iv, ev, nature):
    s = (2 * base + iv + ev // 4) * level // 100 + 5
    return s * 110 // 100 if nature else s


def frames_per_tile(speed):
    """src/jade_surf.c JadeSurf_FramesPerTile."""
    mult = 800
    if speed > 40:
        mult += (speed - 40) * 5
    mult = min(mult, 2000)
    return (8 * 1000 * 2 + mult) // (2 * mult)


def base_speed(species):
    data = json.loads((ROOT / "jade" / "data" / "gamedata.json").read_text(encoding="utf-8"))
    return next(s["base"]["spe"] for s in data["species"] if s["const"] == f"SPECIES_{species}")

DIRS = {(0, 1): 1, (0, -1): 2, (-1, 0): 3, (1, 0): 4}   # DIR_SOUTH, DIR_NORTH, DIR_WEST, DIR_EAST
DIR_NAMES = {1: "DIR_SOUTH", 2: "DIR_NORTH", 3: "DIR_WEST", 4: "DIR_EAST"}


def load_water():
    """The set of course tiles a surfer can be on."""
    water = set()
    for m, (dx, dy) in (("MAP_ROUTE109", (0, 0)), ("MAP_ROUTE108", (R108_DX, R108_DY))):
        ti = mapview.tile_info(m)
        lay = mapview.Layout(m)
        w = lay.width
        blocked = set(ti["blocked"])
        for i in ti["water"]:
            if i not in blocked:
                water.add((i % w + dx, i // w + dy))
    return water


def shortest(water, start, goal_fn, first_dir=None):
    """Fewest tiles from start to a tile where goal_fn is true; among those, the fewest turns. Returns the tiles after start."""
    s0 = (start, first_dir)
    dist = {s0: (0, 0)}
    parent = {}
    pq = [(0, 0, start, first_dir or (0, 0))]
    while pq:
        steps, turns, p, d = heapq.heappop(pq)
        d = d if d != (0, 0) else None
        key = (p, d)
        if dist.get(key) != (steps, turns):
            continue
        if p != start and goal_fn(p):
            path = []
            while key in parent:
                path.append(key[0])
                key = parent[key]
            return path[::-1]
        for v in DIRS:
            q = (p[0] + v[0], p[1] + v[1])
            if q not in water:
                continue
            cost = (steps + 1, turns + (1 if d is not None and v != d else 0))
            nk = (q, v)
            if cost < dist.get(nk, (1 << 30, 0)):
                dist[nk] = cost
                parent[nk] = key
                heapq.heappush(pq, (cost[0], cost[1], q, v))
    raise SystemExit(f"no water path from {start}")


def plan(water, start, mistakes=()):
    """The tile-by-tile line over every buoy's line to the finish, and the stalls as (tile index, frames)."""
    vias = {}
    stalls = []
    for m in mistakes:
        if m[0] == "via":
            if m[2] not in water:
                raise SystemExit(f"via tile {m[2]} is not water")
            vias.setdefault(m[1], []).append(m[2])
    legs = list(CHECKPOINTS) + [None]
    tiles = []
    p = start
    d = (0, 1)
    leg_start = {}
    for leg, cp in enumerate(legs):
        leg_start[leg] = len(tiles)
        for v in vias.get(leg, []):
            seg = shortest(water, p, lambda q, v=v: q == v, d)
            tiles += seg
            a = tiles[-2] if len(tiles) > 1 else start
            p = tiles[-1]
            d = (p[0] - a[0], p[1] - a[1])
        if cp is None:
            goal = lambda q: q[1] <= FINISH_Y   # the game: any tile on or above the row, once every buoy is passed
        else:
            _, buoy, way = cp
            goal = lambda q, b=buoy, w=way: crossed(q, b, w)
            if goal(p):
                continue
        seg = shortest(water, p, goal, d)
        tiles += seg
        a = tiles[-2] if len(tiles) > 1 else start
        p = tiles[-1]
        d = (p[0] - a[0], p[1] - a[1])
    for m in mistakes:
        if m[0] == "stall":
            stalls.append((leg_start[m[1]] + m[2], m[3]))
    return tiles, sorted(stalls)


def runs(start, tiles, stalls):
    """The line as (dir, count) runs; a stall is (0, frames) before the tile it stops at."""
    out = []
    stall_at = dict(stalls)
    p = start
    for i, q in enumerate(tiles):
        if i in stall_at:
            f = stall_at[i]
            while f > 0:
                out.append((0, min(f, 255)))
                f -= 255
        d = DIRS[(q[0] - p[0], q[1] - p[1])]
        if out and out[-1][0] == d and out[-1][1] < 255:
            out[-1] = (d, out[-1][1] + 1)
        else:
            out.append((d, 1))
        p = q
    return out


def race_frames(n_tiles, frames, stalls):
    return n_tiles * frames + sum(f for _, f in stalls)


def build():
    water = load_water()
    for name, buoy, way in CHECKPOINTS:
        if buoy not in water:
            print(f"note: buoy of {name} at {buoy} is not on water")
    bests = []          # per player slot: the best line from it
    racers = []         # per player slot: (rival, start, tiles, stalls) for each rival
    for k, x in enumerate(SLOTS):
        if (x, START_Y) not in water:
            raise SystemExit(f"start slot {k} ({x}, {START_Y}) is on land")
        bests.append(plan(water, (x, START_Y))[0])
        row = []
        for r, rk in zip(RIVALS, rival_slots(k)):
            start = (SLOTS[rk], START_Y)
            tiles, stalls = plan(water, start, r["mistakes"])
            row.append((r, start, tiles, stalls))
        racers.append(row)
    return water, bests, racers


def report(bests, all_racers):
    print("the player's best line from each slot: " + ", ".join(f"{k}: {len(b)}" for k, b in enumerate(bests)))
    best, racers = bests[FIRST_SLOT], all_racers[FIRST_SLOT]
    print(f"from the first race's slot {FIRST_SLOT}: {len(best)} tiles")
    for f in (4, 5, 6, 7, 8, 9, 10):
        t = race_frames(len(best) - 1, f, [])   # the finish counts as the last step starts
        print(f"  player at {f} frames a tile: {t} frames ({t / 60:.1f} s)")
    print("at the caps (level: frames a tile and finish frames; the player's best line at 8 frames a tile: "
          f"{race_frames(len(best) - 1, 8, [])})")
    for r, start, tiles, stalls in racers:
        base = base_speed(r["mount"])
        cells = []
        for lv in CAPS:
            f = frames_per_tile(speed_stat(base, lv, r["iv"], r["ev"], r["nature"]))
            cells.append(f"L{lv} {f}:{race_frames(len(tiles) - 1, f, stalls)}")
        print(f"  {r['name']:7s} {r['mount']:9s} {len(tiles)} tiles, stalls {sum(f for _, f in stalls):3d}  " + "  ".join(cells))


def write_header(bests, all_racers):
    L = []
    L.append("// Generated by jade/tools/surf_race.py: the Slateport surf race's course (G30, flow 100). Don't edit by hand.")
    L.append("// Course coordinates: Route 109's tiles; Route 108 is x - 60, y + 40 (it joins 109's left edge at y 40).")
    L.append("")
    L.append(f"#define SURF_RACE_START_Y {START_Y}")
    L.append(f"#define SURF_RACE_FINISH_Y {FINISH_Y}")
    L.append(f"#define SURF_RACE_SLOTS {len(SLOTS)}")
    L.append(f"#define SURF_RACE_FIRST_SLOT {FIRST_SLOT}")
    L.append(f"#define SURF_RACE_CHECKPOINTS {len(CHECKPOINTS)}")
    L.append(f"#define SURF_RACE_RIVALS {len(RIVALS)}")
    L.append("")
    L.append("static const s8 sSurfRaceSlotX[SURF_RACE_SLOTS] = {" + ", ".join(str(x) for x in SLOTS) + "};")
    L.append("")
    L.append("static const struct JadeSurfRaceCheckpoint sSurfRaceCheckpoints[SURF_RACE_CHECKPOINTS] = {")
    for name, buoy, way in CHECKPOINTS:
        L.append(f"    {{ .name = COMPOUND_STRING(\"{name.upper()}\"), .buoyX = {buoy[0]}, .buoyY = {buoy[1]}, .passDir = {PASS_DIRS[way]} }},")
    L.append("};")
    L.append("")
    L.append("static const struct JadeSurfRaceRival sSurfRaceRivals[SURF_RACE_RIVALS] = {")
    rows = rider_rows()
    for r in RIVALS:
        top = ", ".join(f"RGB({c[0] >> 3}, {c[1] >> 3}, {c[2] >> 3})" for c in r["top"])
        L.append(f"    {{ .name = COMPOUND_STRING(\"{r['name']}\"), .female = {'TRUE' if r['female'] else 'FALSE'}, .mount = SPECIES_{r['mount']},"
                 f" .speedIv = {r['iv']}, .speedEv = {r['ev']}, .speedNature = {'TRUE' if r['nature'] else 'FALSE'}, .top = {{{top}}},"
                 f" .riderRow = {rows[RIVALS.index(r)]} }},")
    L.append("};")
    L.append("")
    for k, (best, racers) in enumerate(zip(bests, all_racers)):
        L.append(f"// The player in slot {k} (x {SLOTS[k]}).")
        body = ", ".join(f"{{{d}, {c}}}" for d, c in runs((SLOTS[k], START_Y), best, []))
        L.append(f"static const struct JadeSurfRaceRun sSurfRaceBest{k}[] = {{ {body} }};")
        for i, (r, start, tiles, stalls) in enumerate(racers):
            body = ", ".join(f"{{{d}, {c}}}" for d, c in runs(start, tiles, stalls))
            L.append(f"static const struct JadeSurfRaceRun sSurfRaceLine{k}_{i}[] = {{ {body} }};")
    L.append("")

    def line(name, start, tiles, stalls):
        return (f"{{ .runs = {name}, .length = ARRAY_COUNT({name}), .steps = {len(tiles)},"
                f" .stallFrames = {sum(f for _, f in stalls)}, .startX = {start[0]} }}")
    L.append("// The best line from each slot (the captures' autopilot and the tests).")
    L.append("static const struct JadeSurfRaceLine sSurfRaceBestLines[SURF_RACE_SLOTS] = {")
    for k, best in enumerate(bests):
        L.append("    " + line(f"sSurfRaceBest{k}", (SLOTS[k], START_Y), best, []) + ",")
    L.append("};")
    L.append("")
    L.append("// Each rival's line, by the player's slot.")
    L.append("static const struct JadeSurfRaceLine sSurfRaceLines[SURF_RACE_SLOTS][SURF_RACE_RIVALS] = {")
    for k, racers in enumerate(all_racers):
        L.append("    {")
        for i, (r, start, tiles, stalls) in enumerate(racers):
            L.append("        " + line(f"sSurfRaceLine{k}_{i}", start, tiles, stalls) + f",   // {r['name']}")
        L.append("    },")
    L.append("};")
    OUT_H.write_text("\n".join(L) + "\n", encoding="utf-8", newline="\n")
    print(f"wrote {OUT_H.relative_to(ROOT)}")


def draw(bests, all_racers, out):
    best, racers = bests[FIRST_SLOT], [(r, t, st) for r, _, t, st in all_racers[FIRST_SLOT]]
    starts = [start for _, start, _, _ in all_racers[FIRST_SLOT]]
    from PIL import Image, ImageDraw
    r109 = Image.open(io.BytesIO(mapview.render_map("MAP_ROUTE109"))).convert("RGB")
    r108 = Image.open(io.BytesIO(mapview.render_map("MAP_ROUTE108"))).convert("RGB")
    W, H = 100 * 16, 63 * 16
    img = Image.new("RGB", (W, H), (20, 20, 30))
    img.paste(r108, (0, 40 * 16))
    img.paste(r109, (60 * 16, 0))
    d = ImageDraw.Draw(img)

    def px(p, off=0):
        return ((p[0] + 60) * 16 + 8 + off, p[1] * 16 + 8 + off)
    for name, buoy, way in CHECKPOINTS:
        c = px(buoy)
        if way in "WE":     # the buoy's line, across the whole picture
            d.line([(c[0], 0), (c[0], H)], fill=(255, 120, 0), width=1)
        else:
            d.line([(0, c[1]), (W, c[1])], fill=(255, 120, 0), width=1)
        d.ellipse([c[0] - 6, c[1] - 6, c[0] + 6, c[1] + 6], fill=(255, 120, 0), outline=(0, 0, 0))
    cols = [(255, 40, 40), (255, 220, 0), (80, 255, 80), (200, 120, 255), (255, 150, 220)]
    lines = [((255, 255, 255), PLAYER_START, best, [], 0)] + [(cols[i], starts[i], t, s, (i - 2) * 2) for i, (r, t, s) in enumerate(racers)]
    for col, start, tiles, stalls, off in lines:
        pts = [px(start, off)] + [px(t, off) for t in tiles]
        d.line(pts, fill=col, width=3 if col != (255, 255, 255) else 2)
        for i, f in stalls:
            c = px(tiles[i], off)
            d.rectangle([c[0] - 7, c[1] - 7, c[0] + 7, c[1] + 7], outline=col, width=3)
    img.save(out)
    print(f"wrote {out}")


# The riders' sheets (G30-m): the standing swimmers, all the men in one palette and the women in another (16 sprite palettes
# are few with ten racers on screen). A man's cap, goggles and trunks take two colour slots of his own (their darkest
# shade is shared); a woman's swimsuit three.
PEOPLE = ROOT / "graphics" / "object_events" / "pics" / "people"
RIDERS_M = ROOT / "graphics" / "jade" / "surf_race" / "riders_m.png"
RIDERS_F = ROOT / "graphics" / "jade" / "surf_race" / "riders_f.png"
MALE_FIXED = {1: 1, 2: 2, 3: 3, 4: 4, 6: 6, 7: 7, 13: 5, 14: 8, 15: 9}    # the swimmer's index -> the sheet's
MALE_TOP = (11, 12)                                                      # recoloured, in slots 10 + 2 * row
FEMALE_TOP = (8, 9, 10)                                                  # recoloured, in slots 5 + 3 * row


def rider_rows():
    """rival index -> its row in its sheet (men and women counted apart)."""
    rows, m, f = [], 0, 0
    for r in RIVALS:
        rows.append(f if r["female"] else m)
        if r["female"]:
            f += 1
        else:
            m += 1
    return rows


def write_riders():
    from PIL import Image
    for female, out in ((False, RIDERS_M), (True, RIDERS_F)):
        src = Image.open(PEOPLE / ("swimmer_f_land.png" if female else "swimmer_m_land.png"))
        src_pal = src.getpalette()[:48]
        riders = [r for r in RIVALS if r["female"] == female]
        pal = [0] * 48
        pal[0:3] = src_pal[0:3]
        if female:
            fixed = {i: i for i in range(1, 16) if i not in FEMALE_TOP}
        else:
            fixed = MALE_FIXED
        for a, b in fixed.items():
            pal[b * 3:b * 3 + 3] = src_pal[a * 3:a * 3 + 3]
        sheet = Image.new("P", (src.width, 32 * len(riders)), 0)
        for row, r in enumerate(riders):
            top = FEMALE_TOP if female else MALE_TOP
            base = 5 + 3 * row if female else 10 + 2 * row
            for k in range(len(top)):
                pal[(base + k) * 3:(base + k) * 3 + 3] = list(r["top"][k])
            remap = dict(fixed)
            remap.update({t: base + k for k, t in enumerate(top)})
            remap[0] = 0
            px = src.load()
            for y in range(32):
                for x in range(src.width):
                    v = px[x, y]
                    if v not in remap:
                        raise SystemExit(f"{src.filename}: index {v} has no slot")
                    sheet.putpixel((x, y + 32 * row), remap[v])
        sheet.putpalette(pal + [0] * (768 - len(pal)))
        out.parent.mkdir(parents=True, exist_ok=True)
        sheet.save(out)
        print(f"wrote {out.relative_to(ROOT)}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--png")
    a = ap.parse_args()
    water, best, racers = build()
    load_water.cache = water
    report(best, racers)
    if a.png:
        draw(best, racers, a.png)
    if a.apply:
        write_header(best, racers)
        write_riders()


if __name__ == "__main__":
    main()

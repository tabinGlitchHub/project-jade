"""soar_kit.py blend: grow the ground round the big hidden places on red rock, so they sit in the soaring map without a seam (G25-h).

For the places with "blend": true in hidden_places.json: the red mountain spreads round their paths with a wandering edge and
scorched stones along it, the woods round their meadow likewise, and heights there go flat (the maps bring their own cliffs). It
starts from terrain_before.png and height_before.png each time (kept on the first run), so it can run again after a map changes.
"blend": "gorge" is the river gorge between Mauville and Fortree (G25-i): brown rock left of its river, dense wood right of it.
"blend": "jungle" is the jungle south of Fortree with Treecko Village hidden in it (G25-j).
"blend": "coast" is the land and sea west of Slateport (G25-k).
"blend": "isles" are small islands in open water, all drawn from their maps (G25-l).
Writes terrain.png, height.png, cells.npz and blend_mask.png (which tiles of those maps soarmap.py draws). Outside the places' boxes nothing changes.
"""
import json
import shutil
import subprocess
import tempfile
from pathlib import Path

import mapview as mv
import numpy as np
from PIL import Image

import atlas as at
import soarmap as sm

MARGIN = 40
ROCK = 625                                                     # bare red rock
CLIFF = [611, 796, *range(616, 622), 624, 626, 627, 628, 629, 632, 633, 634, 635, 636, 638, 639]
DECOR = []                                                     # single things the places put on the ground round them
PALE = 113                                                     # plain brown rock
PALE_CLIFF = [*range(104, 111), 112, *range(114, 126), 137, 145, 175, 190, 191, 206, 207]
GIANT = [577, 580, 584, 585, 586, 592, 593, 594, 604, 627]      # Fortree's giant trees
CROWNS = {728: (734, 735), 704: (720, 721)}                    # a lone tree's top left -> its tips one row up
# Lay the steps between terrains and loosen straight borders with the kit, on the cells that aren't held.
JS = """const fs=require('fs'),j=JSON.parse(fs.readFileSync(process.argv[2])),kit=require(j.kit)(JSON.parse(fs.readFileSync(j.index)));
const raw=k=>new Uint8Array(fs.readFileSync(j.dir+'/'+k)),o={W:j.W,H:j.H,terrain:raw('t'),height:raw('z'),real:raw('r'),wall:raw('w'),decor:[]};
kit.despeck(o,14);kit.bridge(o,1.5,3.5,5);kit.despeck(o,4);kit.mend(o,24,5);
for(let k=0;k<24;k++){kit.barrier(o);kit.mend(o,24,k*9+3);const a=kit.audit(kit.world(o),{});
  if(!a.found.STRAIGHT.length&&!a.found.CONTACT.length&&!a.count.BARRIER)break;kit.loosen(o,a.found.STRAIGHT,500+k*11);}
kit.despeck(o,14);kit.mend(o,24,5);kit.barrier(o);fs.writeFileSync(j.dir+'/ot',o.terrain);fs.writeFileSync(j.dir+'/oz',o.height);"""


def steps(sk, ix, terrain, height, held, wall):
    H, W = terrain.shape
    with tempfile.TemporaryDirectory() as td:
        d = Path(td)
        (d / "i.json").write_text(json.dumps(ix), encoding="utf-8")
        (d / "r.js").write_text(JS, encoding="utf-8")
        for k, a in (("t", terrain), ("z", height), ("r", held), ("w", wall)):
            (d / k).write_bytes(np.ascontiguousarray(a).astype(np.uint8).tobytes())
        (d / "j.json").write_text(json.dumps({"kit": str(sk.KIT / "soarkit.js"), "index": str(d / "i.json"), "dir": td, "W": W, "H": H}), encoding="utf-8")
        subprocess.run([shutil.which("node"), str(d / "r.js"), str(d / "j.json")], check=True)
        return [np.frombuffer((d / k).read_bytes(), np.uint8).reshape(H, W).copy() for k in ("ot", "oz")]


def distance(m, n=40):
    H, W = m.shape
    d = np.where(m, 0., 999.)
    for _ in range(n):
        p = np.pad(d, 1, constant_values=999)
        d = np.minimum(d, np.minimum.reduce([p[1 + a:1 + a + H, 1 + b:1 + b + W] + (1.4 if a and b else 1)
                                             for a in (-1, 0, 1) for b in (-1, 0, 1) if a or b]))
    return d


def footprint(places, H, W):
    """The places' tiles on the world: number, walkable?, and the meadow (grass that runs into the woods at their edge)."""
    mid, solid = np.full((H, W), -1, np.int32), np.zeros((H, W), bool)
    for p in places:
        lay = mv.Layout(p["map"])
        a = np.array(lay.blocks, np.int32).reshape(lay.height, lay.width)
        s = np.s_[p["y"]:p["y"] + lay.height, p["x"]:p["x"] + lay.width]
        mid[s], solid[s] = a & 0x3FF, (a >> 10 & 3) > 0
    here = mid >= 0
    lab, _ = sm._label(here & (mid < 512))
    pad = np.pad(here, 1)
    edge = here & ~(pad[:-2, 1:-1] & pad[2:, 1:-1] & pad[1:-1, :-2] & pad[1:-1, 2:])
    meadow = np.isin(lab, np.setdiff1d(np.unique(lab[edge]), [0]))
    wood = np.isin(mid, sm.FOREST)
    meadow &= ~wood | (sm._box((meadow & ~wood).astype(np.int32), 2) > 0)      # the woods further out are the gap's own
    return mid, solid, meadow


def red_rock(places, T, Z, real, wall, sk, ix):
    """The red mountains round the Lavaridge-Verdanturf Trail. Returns terrain, height, drawn tiles and the box they lie in."""
    I = at.ID
    H, W = T.shape
    mid, solid, meadow = footprint(places, H, W)
    here = mid >= 0
    ys, xs = np.nonzero(here)
    box = np.zeros((H, W), bool)
    box[max(ys.min() - MARGIN, 0):ys.max() + MARGIN, max(xs.min() - MARGIN, 0):xs.max() + MARGIN] = True
    rng = np.random.default_rng(21)
    n1, n2, n3 = (sm._value_noise(H, W, c, rng) for c in (13, 5, 8))
    path = here & ~solid & ~meadow
    dp, dm = distance(path), distance(meadow)
    lava0 = (T == I["rock_lava"]) & ~real
    lava = lava0 | ~real & (dp <= 2.2 + 9 * n1 + 6 * (n2 - .35)) & (dm > 1) | ~real & (T == I["scree_lava"]) & (dp < 16) & (dm > 1)
    lava |= ~real & (T == I["pond"]) & (dp < 20)               # a lake drawn before: the map has its own
    red = real & (T == I["rock_lava"])
    for _ in range(2):                                         # rounder, but never off the paths
        lava = np.where(real | (dp < 4), lava, sm._box((lava | red).astype(int), 1) > 4) & ~real
    lava = np.where(box, lava, lava0)
    N = T.copy()
    N[lava] = I["rock_lava"]
    wood = ~real & ~lava & (dm <= 2.5 + 4 * n1 + 2 * n2) & (dm <= dp)
    N[wood] = I["forest"]
    N[~real & ~lava & ~wood & (dm <= 6 + 6 * n1 + 2 * n2) & (dm <= dp)
      & np.isin(N, [I[k] for k in ("rock", "scree_lava", "rock_rust", "scree")])] = I["grass"]
    ring = ~real & ~lava & ~wood & (distance(lava, 8) <= 1.6 + 3.4 * n3) & (distance(lava & ~lava0, 10) < 9)
    N[ring & ~np.isin(N, [I["forest"], I["grass"], I["pond"]])] = I["scree_lava"]
    Z1 = Z.copy()
    Z1[(N != T) | (dp < 16) | (dm < 8)] = 0
    held = real | ~(box & (distance(N != T, 8) < 6))
    N, Z2 = steps(sk, ix, N, Z1, held, wall)
    Z1 = np.where(held, Z1, Z2)
    Z1[~real & (~np.isin(N, [v for k, v in I.items() if k.startswith("rock")]) | (dp < 16))] = 0
    for _ in range(4):                                         # a cliff drops one level at a time
        p = np.pad(np.where(real, 9, Z1), 1, mode="edge")
        low = np.minimum.reduce([p[1 + b:1 + b + H, 1 + c:1 + c + W] for b in (-1, 0, 1) for c in (-1, 0, 1)])
        Z1 = np.where(~real & box, np.minimum(Z1, low + 1), Z1).astype(np.uint8)

    # which of the maps' tiles are drawn: all near the paths; cliffs and trees further out only on the red rock, up to an uneven distance
    d = np.minimum(dp, dm)
    red = N == I["rock_lava"]
    on = here & ~real & ~((mid == ROCK) & solid) & ((d <= 2.9) | red & (d <= 3.5 + 15 * np.clip(n3 - .15, 0, 1)) & (distance(~red & ~real, 6) > 1.5))
    pad = np.pad(here, 1)
    on &= pad[1:-1, :-2] & pad[1:-1, 2:]                        # not the maps' own edge columns: every cliff would stop there
    cliff = np.isin(mid, CLIFF)
    on &= ~(cliff & (N == I["forest"]) & (dm < dp))
    on &= meadow | (mid >= 512) | ~np.isin(mid, sm.FOREST) | (d <= 2.9)
    for crown, tips in CROWNS.items():                          # whole trees or none
        for y, x in zip(*np.nonzero(mid == crown)):
            if not on[y - 1:y + 2, x:x + 2].all():
                on[y:y + 2, x:x + 2] = False
                on[y - 1, x:x + 2] &= ~np.isin(mid[y - 1, x:x + 2], tips)
    lab, n = sm._label(on & cliff)
    full, _ = sm._label(here & cliff)
    for k in range(1, n + 1):                                   # a few cells of a longer cliff are only specks
        c = lab == k
        if c.sum() < 8 and (full == full[c][0]).sum() > c.sum():
            on &= ~c
    return N, Z1, on, box


def gorge(places, T, Z, real, wall, sk, ix):
    """The Mauville-Fortree Gorge: it is drawn from the map itself (its edges are plain rock and wood), and only the ground round it is grown."""
    I = at.ID
    H, W = T.shape
    mid, solid, _ = footprint(places, H, W)
    here = mid >= 0
    p = places[0]
    x0, y0 = p["x"], p["y"]
    h, w = (int(v.max() - v.min()) + 1 for v in np.nonzero(here))
    X, Y = np.meshgrid(np.arange(W), np.arange(H))
    beh = mv.behaviors()
    lay = mv.Layout(p["map"])
    wet = here & np.isin(mid, [i for i in np.unique(mid[here]) if beh[lay.metatile(int(i))[1] & 0xFF] in sm.WATER_BEHAVIOURS])
    lab, _ = sm._label(wet)
    wet &= np.bincount(lab.ravel())[lab] > 20                  # the river, not the pools
    rng = np.random.default_rng(33)
    n1, n2, n3 = (sm._value_noise(H, W, c, rng) for c in (9, 5, 7))
    bank = np.full(H, x0 + 11)                                 # the river's left side, row by row: rock before it, wood after it
    for y in range(y0 + 8, y0 + h):
        bank[y] = wet[y].argmax() if wet[y].any() else bank[y - 1]
    left = X < bank[:, None]
    end = y0 + h - 7                                           # below the rocks that close the river the kit draws
    dp = distance(here & ~solid & ~(left & (mid == PALE)))
    N, Z1 = T.copy(), Z.copy()
    rock0, sea0 = T == I["rock"], T == I["sea"]

    N[here & left] = I["rock"]
    wood = here & ~left
    N[wood] = I["jungle"]
    N[wood & (dp <= 1) & ~np.isin(mid, sm.JUNGLE)] = I["grass"]
    N[wood & (Y < y0 + 5 * n1) & np.isin(T, [I["grass"], I["drygrass"], I["scrubsand"]])] = I["grass"]
    up = ~real & rock0 & (Y < y0) & (X > x0 + 10 + 1.5 * (y0 - Y) + 5 * (n2 - .5))
    N[up] = I["grass"]                                         # above the map its rock's edge bends to where it was
    # the river's last stretch, widening into the water that was there
    k = np.clip((Y - end) / 9, 0, 1)
    a, b = x0 + 21 - 1.5 * k + 1.6 * (n2 - .5) * (k > 0), x0 + 26 + 2 * k + 1.6 * (n1 - .5) * (k > 0)
    low = (Y >= end) & (Y < y0 + h) & here
    N[low & (X < a)] = I["rock"]
    N[here & (Y >= end - 3) & (X >= a) & (X <= b)] = I["sea"]
    N[low & (X > b) & (X <= b + 4.5 + 3 * n2)] = I["grass"]     # its right bank: a strip of sandy grass, then grass, then the wood
    N[low & (X > b) & (X <= b + 1.5 + 2 * n1)] = I["scrubsand"]
    foot = y0 + h - .5 - 4 * n1
    near = distance(rock0 & real & (X < x0), 6) <= 1 + 4 * n2
    N[low & (X < a) & (Y > foot) & ~near] = I["grass"]
    N[low & (X < a - 3) & (Y > foot + 2.5) & (T == I["jungle"]) & ~near] = I["jungle"]

    Z1[here | up] = 0
    # the ridge at the top left goes on above the map and turns west; the one at the bottom left ends in the rock's foot
    edge = X - (x0 + 10 + 1.5 * (y0 - Y) + 5 * (n2 - .5) * (Y < y0 - 1))
    top = ~real & (N == I["rock"]) & (Y < y0) & (X >= x0)
    Z1[top] = np.minimum(Z1[top], 1)
    roof = y0 - 3 - .55 * (X - x0) + 3 * (n1 - .5)
    Z1[top & (edge < 0) & (Y > roof)] = 1
    Z1[top & (edge < -1 - 3 * n3 * (Y < y0 - 1)) & (Y > roof + 1.5 + 2 * n3)] = 2
    Z1[here & (Y < y0 + 2) & (X < x0 + 9)] = 2                 # as the map's own cliff there; further down all is drawn from the map
    Z1[here & (Y < y0 + 2) & (X == x0 + 9)] = 1
    Z1[here & (Y >= end) & (N == I["rock"]) & (X < a - 1.5 - 2 * n3 * k) & (Y < foot - 1.2 - 1.5 * n3)] = 1

    box = np.zeros((H, W), bool)
    box[max(y0 - 12, 0):y0 + h + 4, max(x0 - 4, 0):x0 + w + 4] = True
    free = here & (Y < end)                                    # the rock left of the river is all rock; the wood closes up to the next map
    loose = wood & (Y < y0 + 5) & np.isin(mid, (198, 199))     # the wood's upper edge may wander
    fixed = free & (left | (N == I["jungle"])) & ~loose | here & (Y >= end - 3) & (N == I["sea"])
    held = real | fixed | ~(box & (distance((N != T) | here, 4) < 3))
    N2, Z2 = steps(sk, ix, N, Z1, held, wall)
    N, Z1 = np.where(held, N, N2), np.where(held, Z1, Z2)
    Z1[~real & here & (N != I["rock"])] = 0

    # the map's own tiles down to the river's rocks. At its right edge only trees: a cliff would stop there in a straight cut
    on = here & (Y < end) & ((X < x0 + w - 1) | np.isin(mid, (198, 199))) & ~loose
    # cliffs that run out of the map at its left end in a rockfall
    ends = np.argwhere(on & (X == x0) & np.isin(mid, PALE_CLIFF))
    on[tuple(ends.T)] = False
    DECOR.extend([int(x), int(y), "boulder"] for y, x in ends)
    return N, Z1, on, box


def jungle(places, T, Z, real, wall, sk, ix):
    """The Fortree-Lilycove Jungle: dense wood up to the real maps round it, with the maps' clearings, lake, cove and cliffs in it. A place
    with "canopy" (Treecko Village) isn't drawn at all: from the air there is only wood, and the path to it ends under the trees."""
    I = at.ID
    H, W = T.shape
    mid, solid, _ = footprint(places, H, W)
    here = (mid >= 0) & ~real
    cover = np.zeros((H, W), bool)
    for p in places:
        if p.get("canopy"):
            lay = mv.Layout(p["map"])
            cover[p["y"]:p["y"] + lay.height + 6, p["x"]:p["x"] + lay.width] = True
    y1 = int(np.nonzero(here)[0].max()) + 1
    rng = np.random.default_rng(45)
    n1, n2, n3 = (sm._value_noise(H, W, c, rng) for c in (9, 5, 7))
    plain = np.isin(mid, (198, 199))
    on = here & ~plain & ~cover
    X, Y = np.meshgrid(np.arange(W), np.arange(H))
    rim = int(np.nonzero(cover)[0].max()) + 1                   # the first row below the hidden part: no half trees, and the path ends in grass
    on &= ~((Y < rim + 3) & np.isin(mid, GIANT))
    path_end = on & ~solid & (Y < rim + 2)
    on &= ~path_end
    cliff = on & np.isin(mid, PALE_CLIFF)
    top = int(min(p["y"] for p in places if "land" in p))
    under = cliff & (Y >= top) & (Y < top + 2)                  # cliffs run out under the trees, not in a flat cut at the map's edge
    x1 = int(max(p["x"] + mv.Layout(p["map"]).width for p in places if p.get("canopy")))
    under |= on & (Y < top) & (X >= x1 - 5) & (distance(cliff & (X >= x1 - 5) & (Y < top), 3) <= 1)
    on &= ~under
    N, Z1 = T.copy(), Z.copy()
    rock0 = T == I["rock"]
    N[here] = I["jungle"]
    N[path_end] = I["grass"]
    Z1[here] = 0
    # the brown mountains that reached into the gap keep an uneven foot in the wood, away from what the map draws
    far = distance(on, 8)
    foot = distance(rock0 & ~here, 12)
    rock = here & plain & rock0 & (far > 2.5) & (foot <= 2 + 7 * n1 + 2 * (n2 - .5))
    for _ in range(2):
        rock = here & plain & (far > 2) & (sm._box((rock | rock0 & ~here).astype(int), 1) > 4)
    N[rock] = I["rock"]
    N[here & plain & ~rock & (distance(rock, 6) <= 1 + 2.5 * n3) & (far > 1)] = I["grass"]
    Z1[rock & (foot <= 3 + 3 * n3)] = np.minimum(Z[rock & (foot <= 3 + 3 * n3)], 1)
    # the wooded spit between the cove and the sea gets a shore of its own
    sea = ~real & (T == I["sea"]) & ~here
    N[here & plain & (distance(sea, 6) <= .8 + 2.6 * n2) & (far > 2)] = I["scrubsand"]
    box = np.zeros((H, W), bool)
    ys, xs = np.nonzero(here)
    box[max(ys.min() - 8, 0):y1 + 4, max(xs.min() - 4, 0):xs.max() + 10] = True
    lab, _ = sm._label(~real & (N == I["rock"]))                # slivers beside a real map's rocks
    small = (lab > 0) & (np.bincount(lab.ravel())[lab] < 12) & box
    N[small] = np.where(here, I["jungle"], T)[small]
    wet = small & ~here & (sm._box((T == I["sea"]).astype(int), 2) > 6)
    N[wet] = I["sea"]
    Z1[small] = 0
    lab, _ = sm._label(real & (N == I["rock"]))                 # Route 122's lone rocks stand in the sea: no shore for them on this side
    lone = (lab > 0) & (np.bincount(lab.ravel())[lab] < 60) & box
    N[lone & (sm._box((T == I["sea"]).astype(int), 2) > 6)] = I["sea"]
    held = real | on | path_end | (distance(under, 3) <= 1.5) | ~(box & (distance((N != T) | here, 4) < 3))
    N2, Z2 = steps(sk, ix, N, Z1, held, wall)
    N, Z1 = np.where(held, N, N2), np.where(held, Z1, Z2)
    Z1[here & (N != I["rock"])] = 0
    return N, Z1, on, box


def coast(places, T, Z, real, wall, sk, ix):
    """The Littleroot-Slateport Coast: all of it is drawn from its two maps. Only their plain wood and open sea are the kit's, so these
    run on into the ground round the maps without an edge."""
    I = at.ID
    H, W = T.shape
    mid, _, _ = footprint(places, H, W)
    here = (mid >= 0) & ~real
    N, Z1 = T.copy(), Z.copy()
    wood, sea = here & np.isin(mid, (198, 199)), here & (mid == 368)
    on = here & ~wood & ~sea
    N[here], Z1[here] = I["jungle"], 0
    N[here & ~wood & (distance(sea, 4) < 3)] = I["sea"]         # or the kit would draw a wooded shore into the open water
    ys, xs = np.nonzero(here)
    rng = np.random.default_rng(52)
    n1, n2 = (sm._value_noise(H, W, c, rng) for c in (9, 5))
    far = distance(on, 4)
    round_ = real & (T == I["forest"])      # Littleroot's round trees reach a little way into the conifers
    N[wood & (far > 1.5) & (distance(round_, 12) <= .5 + 8 * n1 + 3 * (n2 - .5))] = I["forest"]
    bay = wood & (np.arange(H)[:, None] < ys.min() + 9) & (far > 2) & (distance(real & (T == I["sea"]), 8) < 7.5)
    N[bay] = T[bay]                                              # Route 103's bay keeps its round end
    box = np.zeros((H, W), bool)
    box[ys.min() - 8:ys.max() + 9, xs.min() - 8:xs.max() + 9] = True
    held = real | here & ~(wood & (far > 2) & (distance(wood & (N != I["jungle"]), 3) <= 2)) | ~(box & (distance(here, 10) < 9))
    N2, Z2 = steps(sk, ix, N, Z1, held, wall)
    on |= sea & (distance(real, 3) < 1.5)                        # the kit drew a dotted line of deep water along Slateport
    on |= (wood | sea) & (distance(on, 3) < 1.5)                 # the row beside it too: no kit edge between a cliff and the wood on it
    return np.where(held, N, N2), np.where(held, Z1, Z2), on, box


def isles(places, T, Z, real, wall, sk, ix):
    """Islands in open water (G25-l): everything but the open sea is drawn from their maps, and the islets the kit had there go."""
    I = at.ID
    H, W = T.shape
    mid, _, _ = footprint(places, H, W)
    here = (mid >= 0) & ~real
    N, Z1 = T.copy(), Z.copy()
    water = np.isin(T, (I["sea"], I["deep"]))
    on = here & (mid != 368)
    on |= here & (mid == 368) & (distance(on, 3) < 1.5)          # and the row of sea beside it: no kit edge along a shore
    lab, _ = sm._label(~water & ~real)
    size = np.bincount(lab.ravel())
    gone = np.setdiff1d(np.unique(lab[here]), [0])
    old = np.isin(lab, gone[size[gone] < 2500])                  # an islet, not the mainland's shore
    n = sm._value_noise(H, W, 6, np.random.default_rng(61))
    near = distance(on, 8) < 1.5 + 6 * n                         # dark water keeps an uneven distance
    N[here & ~water | old | near & ~real & (N == I["deep"])] = I["sea"]
    Z1[here | old] = 0
    box = np.zeros((H, W), bool)
    for m in (here, old):
        ys, xs = np.nonzero(m)
        box[ys.min() - 8:ys.max() + 9, xs.min() - 8:xs.max() + 9] = True
    held = real | on | ~(box & (distance((N != T) | here, 4) < 3))
    N2, Z2 = steps(sk, ix, N, Z1, held, wall)
    return np.where(held, N, N2), np.where(held, Z1, Z2), on, box


def cmd_blend(a) -> None:
    import soar_kit as sk
    places = [p for p in sm.hidden_places() if p.get("blend")]
    f = sk.facts()
    g, real, I = f["g"], f["real"], at.ID
    H, W = real.shape
    tiles, ix = sk.tiles_and_index(g)
    old_tiles, old = sk.saved(g)
    if len(tiles) != len(old_tiles) or (tiles != old_tiles).any():
        raise SystemExit("soar_kit: the kit's tiles changed since this design was applied; run apply again first")
    for n in ("terrain", "height"):
        if not (sk.DESIGN / f"{n}_before.png").exists():
            shutil.copy(sk.DESIGN / f"{n}.png", sk.DESIGN / f"{n}_before.png")
    pic = lambda n: np.array(Image.open(sk.DESIGN / n).convert("RGB")).astype(np.int32)
    t = pic("terrain_before.png")
    T = np.where(real, f["terrain"], np.stack([np.abs(t - k["rgb"]).max(-1) for k in ix["terrains"]]).argmin(0)).astype(np.uint8)
    Z = np.where(real, 0, np.clip(np.round(pic("height_before.png")[..., 0] / 60), 0, 3)).astype(np.uint8)

    N, Z1, on, box = T, Z, np.zeros((H, W), bool), np.zeros((H, W), bool)
    for style, grow in ((True, red_rock), ("gorge", gorge), ("jungle", jungle), ("coast", coast), ("isles", isles)):
        some = [p for p in places if p["blend"] == style]
        if some:
            N, Z1, o, b = grow(some, N, Z1, real, f["wall"], sk, ix)
            on, box = on | o, box | b
    mid, solid, _ = footprint(places, H, W)
    lost = (mid >= 0) & ~solid & real
    if lost.any():
        raise SystemExit(f"soar_kit: {lost.sum()} walkable tiles lie over a real map")

    r = sk.run(ix, W, H, terrain=N, height=Z1, decor=DECOR, real=real, wall=f["wall"], treePhase=f["phase"], visible=f["visible"], audit=True)
    new = sk.cells(r["tiles"], W * H)
    b = box.ravel().tolist()
    stacks = [q if i else o for q, o, i in zip(new, old, b)]
    stream = np.frombuffer(b"".join(bytes([len(s)]) + np.array(s, "<u2").tobytes() for s in stacks), np.uint8)
    print("audit:", r["audit"]["count"], "| cells changed:", int((N != T).sum()), "| tiles drawn:", int(on.sum()))
    rgb = np.array([k["rgb"] for k in ix["terrains"]] + [[0, 0, 0]] * (256 - len(ix["terrains"])), np.uint8)[N]
    rgb[real] = 0
    (sk.DESIGN / "terrain.png").write_bytes(sk.png(rgb))
    (sk.DESIGN / "height.png").write_bytes(sk.png(np.repeat((Z1 * 60)[..., None], 3, 2).astype(np.uint8)))
    (sk.DESIGN / "blend_mask.png").write_bytes(sk.png((on * 255).astype(np.uint8)))
    np.savez_compressed(sk.DESIGN / "cells.npz", tiles=stream, count=len(tiles), columns=ix["columns"])

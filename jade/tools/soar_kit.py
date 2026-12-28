"""Soar kit: the compact pack for Claude Design's second go at the soaring map (goal 13), and what brings it back.

Claude Design paints two small pictures of the gaps, terrain and height, one pixel per metatile. soarkit/soarkit.js picks
the tiles (soarkit/atlas.py draws them) and audits the result for straight or slanted seams. This tool builds the pack,
checks a delivery with that same script, and hands the picture to soarmap.py.

    py -X utf8 jade/tools/soar_kit.py pack               # out/soar_kit/ and out/soar_kit.zip
    py -X utf8 jade/tools/soar_kit.py touchup            # our own finished map: out/soar_maps/ (pictures, touchup_design.zip)
    py -X utf8 jade/tools/soar_kit.py check FILE.zip     # audit a delivery, render it to out/soar_kit_check/
    py -X utf8 jade/tools/soar_kit.py apply FILE.zip     # the same, then save it as jade/input/soar_design/
    py -X utf8 jade/tools/soar_kit.py blend              # fit the big hidden places in (soarkit/blend.py)
    py -X utf8 jade/tools/soar_kit.py remove             # go back to the painted map

After `apply`: `py -X utf8 jade/tools/soarmap.py --export`, then a build. While jade/input/soar_design/ exists soarmap.py
draws the gaps from it and leaves out the painted cells of soar_paint.json (its wall edits still count).
"""
from __future__ import annotations

import argparse
import base64
import io
import json
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE / "soarkit")]
import atlas as at                                                                             # noqa: E402
import soar_bounds_pack as sbp                                                                 # noqa: E402
import soar_walk as sw                                                                         # noqa: E402
import soarmap as sm                                                                           # noqa: E402
from soar_design_pack import pack_id                                                           # noqa: E402

ROOT = sm.ROOT
KIT = HERE / "soarkit"
OUT = ROOT / "out" / "soar_kit"
DESIGN = ROOT / "jade" / "input" / "soar_design"
SCHEMA = "jade-soar-kit/1"
NONE = 255
WALL = 2                    # gap cells this close to walkable ground must be trees, rock or water (user, 2026-12-15)

BIG = {*range(0x1D4, 0x1D8), *range(0x1DC, 0x1E0), *range(0x1E4, 0x1E8), 0x1EC, 0x1ED, *range(0x1F2, 0x1F6), 0x1FC, 0x1FD}
FIR = {0x0C6, 0x0C7, 0x0CE, 0x016, 0x017, 0x00E, 0x00F, 0x01D, 0x040, 0x193, 0x00D, 0x026, 0x027}


def real_terrain(g) -> np.ndarray:
    """Each real-map cell as the kit terrain it looks like; NONE for buildings, roads and anything else."""
    keys = [k[1][9:] for k in g.pair_keys()]
    p_of = {n: i for i, n in enumerate(keys)}
    col = lambda n, m: g.colour(p_of[n], m)
    S = lambda n, *ms: [col(n, m) for m in ms]
    look = {
        sm.WATER: {"deep": S("Petalburg", 0x14F, 0x171), "sea": S("Petalburg", 0x170, 0x14E), "shoal": S("Petalburg", 0x19E),
                   "pond": S("Petalburg", 0x0A1)},
        sm.LAND: {"sand": S("Petalburg", 0x124, 0x119), "dirt": S("Petalburg", 0x10C), "ash": S("Fallarbor", 0x218),
                  "cinder": S("Fallarbor", 0x279), "grass": S("Petalburg", 0x001, 0x00D, 0x015), "meadow": S("Petalburg", 0x1D9),
                  "rock": S("Petalburg", 0x071), "rock_ash": S("Fallarbor", 0x241), "rock_lava": S("Lavaridge", 0x271)},
        sm.ROCK: {"rock": S("Petalburg", 0x071, 0x075, 0x079, 0x073), "rock_ash": S("Fallarbor", 0x241, 0x249, 0x245, 0x243),
                  "rock_lava": S("Lavaridge", 0x271, 0x274, 0x272), "rock_white": S("Mossdeep", 0x2B1, 0x2B9),
                  "sea": S("Petalburg", 0x150, 0x158)},
    }
    memo = {}

    def one(p, m, c):
        if c == sm.TREE:
            if m in BIG:
                return at.ID["forest"]
            if m in FIR:
                return at.ID["jungle"]
            if keys[p] == "Dewford" and m >= 512:
                return at.ID["palmwood"]
            if keys[p] == "Fallarbor" and (0x26B <= m <= 0x276 or 0x204 <= m <= 0x20F):
                return at.ID["ashwood"]
            if m >= 512:
                return at.ID["jungle"]
            c = sm.LAND
        v = g.colour(p, m)
        d, n = min((float(np.abs(v - s).max()), n) for n, ss in look[c].items() for s in ss)
        return at.ID[n] if d < 34 else NONE
    out = np.full((g.H, g.W), NONE, np.uint8)
    for y, x in zip(*np.nonzero(g.is_map)):
        k = (int(g.pair[y, x]), int(g.mid[y, x]), int(g.cls[y, x]))
        if k not in memo:
            memo[k] = one(*k)
        out[y, x] = memo[k]
    return out


def tree_phase(g) -> np.ndarray:
    """Which cells start a 2x2 tree, so woods run on whole past a map's edge: bits 0-1 for forest, 2-3 for ashwood
    (parity of the tree's left column and top row)."""
    out = np.zeros((g.H, g.W), np.uint8)
    keys = [k[1][9:] for k in g.pair_keys()]
    fall = np.array([k == "Fallarbor" for k in keys])[g.pair]
    # (metatiles, column in the tree, row in the tree)
    kinds = [(0, [((0x1D4, 0x1D6), 0, 0), ((0x1D5, 0x1D7), 1, 0), ((0x1DC, 0x1DE), 0, 1), ((0x1DD, 0x1DF), 1, 1)], None),
             (2, [((0x26B,), 0, 0), ((0x26C,), 1, 0), ((0x273,), 0, 1), ((0x274,), 1, 1)], fall)]
    yy, xx = np.mgrid[0:g.H, 0:g.W]
    for shift, parts, only in kinds:
        have = np.full((g.H, g.W), -1, np.int8)
        for ms, cx, cy in parts:
            hit = g.is_map & np.isin(g.mid, ms) & (True if only is None else only)
            have[hit] = (((xx - cx) & 1) | ((yy - cy) & 1) << 1)[hit]
        if not (have >= 0).any():
            continue
        # nearest such tree for every cell, by jump flooding: compare with cells 512, 256 ... 1 away
        sy, sx = np.where(have >= 0, yy, -9999), np.where(have >= 0, xx, -9999)
        best = (sy - yy) ** 2 + (sx - xx) ** 2
        k = 512
        while k:
            for dy in (-k, 0, k):
                for dx in (-k, 0, k):
                    ay, ax = np.clip(yy + dy, 0, g.H - 1), np.clip(xx + dx, 0, g.W - 1)
                    ny, nx = sy[ay, ax], sx[ay, ax]
                    d = (ny - yy) ** 2 + (nx - xx) ** 2
                    m = d < best
                    best[m], sy[m], sx[m] = d[m], ny[m], nx[m]
            k //= 2
        # Follow that tree only near its map, for an uneven distance; one alignment everywhere else. Taking the nearest
        # tree throughout drew a straight slanted line of broken trees halfway between two maps.
        common = np.bincount(have[have >= 0]).argmax()
        reach = 4 + 14 * sm._value_noise(g.H, g.W, 9, np.random.default_rng(13 + shift))
        near = np.where(best < reach ** 2, have[sy, sx], common)
        out |= (near.astype(np.uint8) & 3) << shift
    return out


def facts(guess: bool = False) -> dict:
    """The world as the kit needs it. guess: also where the Town Map has land, for the draft (slow, so only then)."""
    w = sm.world()
    g = sm.Grid(w)
    if guess:
        g.region_fill()
    spots = sm.spots(w, g)
    inside = sm.apply_bounds(g.bounds(spots), sm.load_paint(), g.is_map)
    cls = sw.map_classes(w)
    land = (cls == sw.WALK) | (cls == sw.LEDGE)
    # behind the playable area; not where two joined maps meet
    seam = np.zeros_like(land)
    for r in sw.open_edges(w, cls):
        if r["between_maps"]:
            for x, y in r["cells"]:
                seam[y, x] = True
    return {"w": w, "g": g, "inside": inside, "visible": sbp.visible_of(inside), "real": g.is_map,
            "terrain": real_terrain(g), "wall": ~g.is_map & sbp._near(land & ~seam, WALL),
            "phase": tree_phase(g), "land": ~g.is_map & (g.cls != sm.WATER), "id": pack_id(g)}


def tiles_and_index(g) -> tuple[np.ndarray, dict]:
    p_of = {k[1][9:]: i for i, k in enumerate(g.pair_keys())}
    return at.build(lambda n, m: g.pairs[p_of[n]].metatile(m))


def run(index: dict, W: int, H: int, **a) -> dict:
    """Run cli.js. Arrays in `a` go over as raw bytes; other values as they are."""
    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        (td / "index.json").write_text(json.dumps(index), encoding="utf-8")
        job = {"index": str(td / "index.json"), "W": W, "H": H, "out": str(td / "out")}
        for k, v in a.items():
            if isinstance(v, np.ndarray):
                (td / f"{k}.raw").write_bytes(np.ascontiguousarray(v).astype(np.uint8).tobytes())
                job[k] = str(td / f"{k}.raw")
            elif v is not None:
                job[k] = v
        (td / "job.json").write_text(json.dumps(job), encoding="utf-8")
        node = shutil.which("node")
        if not node:
            raise SystemExit("soar_kit: node is needed to run soarkit.js and wasn't found")
        subprocess.run([node, str(KIT / "cli.js"), str(td / "job.json")], check=True)
        raw = lambda k: np.frombuffer((td / f"out.{k}").read_bytes(), np.uint8)
        return {"tiles": raw("tiles"), "terrain": raw("terrain").reshape(H, W).copy(),
                "height": raw("height").reshape(H, W).copy(), "audit": json.loads((td / "out.json").read_text("utf-8"))}


def cells(stream: np.ndarray, n: int) -> list[tuple]:
    out, p, b = [], 0, stream.tobytes()
    for _ in range(n):
        k = b[p]
        out.append(tuple(b[p + 1 + 2 * i] | b[p + 2 + 2 * i] << 8 for i in range(k)))
        p += 1 + 2 * k
    return out


def draw(tiles: np.ndarray, stacks: list[tuple], W: int, H: int, px: int, img: np.ndarray | None = None) -> np.ndarray:
    """Paint the cells that have tiles; px 16 is full size, 4 the game's zoom (average colour, as soarmap does)."""
    if img is None:
        img = np.zeros((H * px, W * px, 3), np.uint8)
    memo = {}
    for i, s in enumerate(stacks):
        if not s:
            continue
        t = memo.get(s)
        if t is None:
            t = tiles[s[0]][..., :3].copy()
            for k in s[1:]:
                m = tiles[k][..., 3] > 0
                t[m] = tiles[k][m][:, :3]
            t = memo[s] = t if px == 16 else sm.shrink(t, px, "avg")
        y, x = divmod(i, W)
        img[y * px:y * px + px, x * px:x * px + px] = t
    return img


# ------------------------------------------------------------------ the pack
def pack_rle(a: np.ndarray) -> str:
    """base64 of [value, run length (3 bytes)], read by SoarKit.unpack."""
    f = a.astype(np.uint8).ravel()
    at_ = np.concatenate([[0], np.nonzero(np.diff(f))[0] + 1])
    n = np.diff(np.concatenate([at_, [f.size]])).astype("<u4")
    rec = np.zeros((len(at_), 4), np.uint8)
    rec[:, 0] = f[at_]
    rec[:, 1:] = n.view(np.uint8).reshape(-1, 4)[:, :3]
    return base64.b64encode(rec.tobytes()).decode()


def png(a: np.ndarray, colours: int | None = None) -> bytes:
    im = Image.fromarray(a)
    if colours:
        im = im.quantize(colours, dither=Image.Dither.NONE)
    b = io.BytesIO()
    im.save(b, "PNG", optimize=True)
    return b.getvalue()


def data_url(b: bytes) -> str:
    return "data:image/png;base64," + base64.b64encode(b).decode()


def town_map(f: dict) -> tuple[Image.Image, np.ndarray]:
    """Emerald's Town Map, and the same stretched onto the world, 1 px per metatile."""
    gfx = ROOT / "graphics" / "pokenav" / "region_map"
    src = Image.open(gfx / "map.png")
    img = Image.new("P", (512, 512))
    img.putpalette(src.getpalette())
    per = src.width // 8
    for i, t in enumerate((gfx / "map.bin").read_bytes()):
        img.paste(src.crop((t % per * 8, t // per * 8, t % per * 8 + 8, t // per * 8 + 8)), (i % 64 * 8, i // 64 * 8))
    region = img.convert("RGB").crop((0, 0, 256, 160))
    secs, pts = sm.region_sections(), []
    for m, v in f["w"]["maps"].items():
        s = secs.get(sm.mv.map_json(m)["region_map_section"])
        if s and v["group"] == "hoenn":
            pts.append((s["x"] + s["width"] / 2, s["y"] + s["height"] / 2, v["x"] + v["w"] / 2, v["y"] + v["h"] / 2))
    a = np.array(pts)
    fx, fy = np.polyfit(a[:, 0], a[:, 2], 1), np.polyfit(a[:, 1], a[:, 3], 1)
    H, W = f["real"].shape
    rx = np.clip((((np.arange(W) + 0.5 - fx[1]) / fx[0] + 1) * 8).astype(int), 0, 255)
    ry = np.clip((((np.arange(H) + 0.5 - fy[1]) / fy[0] + 1) * 8).astype(int), 0, 159)
    return region, np.array(region)[ry][:, rx]


def cmd_pack(a) -> None:
    import guide
    f = facts(guess=True)
    g, w = f["g"], f["w"]
    H, W = g.H, g.W
    T, ix = tiles_and_index(g)
    layers = {"terrain": f["terrain"], "real": f["real"], "wall": f["wall"], "treePhase": f["phase"], "visible": f["visible"]}
    r = run(ix, W, H, **layers, land=f["land"], draft=True)
    print("draft audit:", r["audit"]["count"])
    OUT.mkdir(parents=True, exist_ok=True)
    for c in OUT.iterdir():                          # generated by this tool; emptied, not deleted: it may be open
        shutil.rmtree(c) if c.is_dir() else c.unlink()
    for d in ("kit", "world", "guide"):
        (OUT / d).mkdir()

    sheet = at.sheet(T, ix["columns"])
    b = png(sheet)
    (OUT / "kit" / "atlas.png").write_bytes(b)
    (OUT / "kit" / "atlas.json").write_text(json.dumps(ix), encoding="utf-8", newline="\n")
    (OUT / "kit" / "atlas.js").write_text(f"const SOAR_ATLAS={{index:{json.dumps(ix)},png:{json.dumps(data_url(b))}}};\n", "utf-8", newline="\n")
    for n in ("soarkit.js", "draft.js"):
        shutil.copy(KIT / n, OUT / "kit" / n)
    for n in ("studio.html", "design.js"):
        shutil.copy(KIT / n, OUT / n)

    # the real maps as a tile sheet and an index, so the studio can show them at full size
    ids, keys, ri = {}, [], np.zeros((H, W), "<u2")
    for y, x in zip(*np.nonzero(g.is_map)):
        k = (int(g.pair[y, x]), int(g.mid[y, x]))
        if k not in ids:
            ids[k] = len(keys)
            keys.append(k)
        ri[y, x] = ids[k]
    rs = at.sheet(np.array([at.rgba(g.pairs[p].metatile(m)) for p, m in keys]), 84)[..., :3]
    town, town_world = town_map(f)
    maps = [{"id": m, "name": sm.pretty_map(m), "x": v["x"], "y": v["y"], "w": v["w"], "h": v["h"]} for m, v in w["maps"].items()]
    enc = {"draft_terrain": r["terrain"], "draft_height": r["height"], "real": f["real"], "wall": f["wall"], "phase": f["phase"],
           "visible": f["visible"], "land": f["land"], "fly": f["inside"]}
    world = {"pack_id": f["id"], "W": W, "H": H, "maps": maps, "layers": {k: pack_rle(v) for k, v in enc.items()}, "real_columns": 84,
             "real_index": base64.b64encode(ri.tobytes()).decode(), "real_png": data_url(png(rs, 256)), "town_png": data_url(png(town_world, 64))}
    (OUT / "world" / "world.js").write_text("const SOAR_WORLD=" + json.dumps(world) + ";\n", "utf-8", newline="\n")
    (OUT / "world" / "maps.json").write_text(json.dumps({"pack_id": f["id"], "W": W, "H": H, "maps": maps}, indent=1), "utf-8", newline="\n")
    rgb = np.array([t["rgb"] for t in ix["terrains"]] + [[0, 0, 0]] * (256 - len(ix["terrains"])), np.uint8)
    flat = rgb[r["terrain"]]
    flat[f["real"]] = 0
    (OUT / "world" / "draft_terrain.png").write_bytes(png(flat))
    hz = np.repeat((r["height"] * 60)[..., None], 3, 2)
    hz[f["real"]] = 0
    (OUT / "world" / "draft_height.png").write_bytes(png(hz))
    town.resize((1024, 640), Image.NEAREST).save(OUT / "world" / "town_map.png", optimize=True)
    base = g.render(4, "avg")
    new = draw(T, cells(r["tiles"], W * H), W, H, 4, base.copy())
    guide.build(OUT / "guide", sys.modules[__name__], f, T, ix, r, new)
    text = lambda n: (ROOT / "jade" / "docs" / "design" / n).read_text("utf-8")
    table = "\n".join(f"| `{t['name']}` | {' '.join(map(str, t['rgb']))} | {t['family']} | {'made' if t['made'] else 'vanilla'} | {t['use']} |" for t in ix["terrains"])
    touch = {n["name"]: [] for n in ix["terrains"]}
    for p, q in ix["touch"]:
        touch[p].append(q)
        touch[q].append(p)
    tt = "\n".join(f"| `{k}` | {', '.join(v)} |" for k, v in touch.items())
    draft = ", ".join(f"{k} {v}" for k, v in r["audit"]["count"].items())
    for src, dst in (("SOAR_KIT_README.md", "README.md"), ("SOAR_KIT_TILES.md", "TILE_GUIDE.md")):
        t = text(src).replace("{{PACK_ID}}", f["id"]).replace("{{W}}", str(W)).replace("{{H}}", str(H))
        (OUT / dst).write_text(t.replace("{{TERRAINS}}", table).replace("{{TOUCH}}", tt).replace("{{DRAFT}}", draft), "utf-8", newline="\n")
    zp = OUT.with_suffix(".zip")
    with zipfile.ZipFile(zp, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for p in sorted(OUT.rglob("*")):
            if p.is_file():
                z.write(p, Path("soar_kit") / p.relative_to(OUT))
    print(f"{zp}: {zp.stat().st_size / 2 ** 20:.1f} MiB, {sum(p.is_file() for p in OUT.rglob('*'))} files, pack {f['id']}")


def cmd_touchup(a) -> None:
    """The draft with touchup.js on top, as a delivery (apply takes it), and pictures of it."""
    f = facts(guess=True)
    g = f["g"]
    T, ix = tiles_and_index(g)
    fly = sm.open_gaps(f["inside"])
    r = run(ix, g.W, g.H, terrain=f["terrain"], real=f["real"], wall=f["wall"], treePhase=f["phase"], visible=f["visible"],
            land=f["land"], fly=fly, draft=True, touchup=True)
    print("audit:", r["audit"]["count"], r["audit"]["made"])
    out = ROOT / "out" / "soar_maps"
    out.mkdir(parents=True, exist_ok=True)
    rgb = np.array([t["rgb"] for t in ix["terrains"]] + [[0, 0, 0]] * (256 - len(ix["terrains"])), np.uint8)[r["terrain"]]
    rgb[f["real"]] = 0
    with zipfile.ZipFile(out / "touchup_design.zip", "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("terrain.png", png(rgb))
        z.writestr("height.png", png(np.repeat((r["height"] * 60)[..., None], 3, 2)))
        z.writestr("design.json", json.dumps({"schema": SCHEMA, "pack_id": f["id"], "decor": []}))
    img = draw(T, cells(r["tiles"], g.W * g.H), g.W, g.H, 4, g.render(4, "avg"))
    for n, p in (("4_touchup_no_haze", img), ("5_touchup_light_haze", sm.haze(img, fly, 4))):
        Image.fromarray(p).resize((g.W * 2, g.H * 2), Image.BOX).save(out / f"{n}.png")
    print("saved", out)


# ------------------------------------------------------------------ bringing a delivery back
def read_delivery(src: Path, f: dict, ix: dict) -> dict:
    """terrain.png, height.png and design.json from a zip or folder. Only pictures and data are read; no code runs."""
    if src.is_dir():
        get = {p.name: p.read_bytes() for p in src.rglob("*") if p.name in ("terrain.png", "height.png", "design.json")}
    else:
        with zipfile.ZipFile(src) as z:
            get = {}
            for n in z.infolist():
                name = Path(n.filename).name
                if name in ("terrain.png", "height.png", "design.json"):
                    if name in get:
                        raise SystemExit(f"soar_kit: two files called {name} in {src.name}")
                    if n.file_size > 20 * 2 ** 20:
                        raise SystemExit(f"soar_kit: {name} is too big")
                    get[name] = z.read(n)
    for n in ("terrain.png", "design.json"):
        if n not in get:
            raise SystemExit(f"soar_kit: {n} is missing")
    meta = json.loads(get["design.json"])
    if meta.get("schema") != SCHEMA or meta.get("pack_id") != f["id"]:
        raise SystemExit(f"soar_kit: this delivery is for pack {meta.get('pack_id')} ({meta.get('schema')}); the maps are now {f['id']}")
    H, W = f["real"].shape

    def pic(n):
        a = np.array(Image.open(io.BytesIO(get[n])).convert("RGB")).astype(np.int32)
        if a.shape[:2] != (H, W):
            raise SystemExit(f"soar_kit: {n} is {a.shape[1]}x{a.shape[0]}, not {W}x{H}")
        return a
    a, gap = pic("terrain.png"), ~f["real"]
    keys = np.array([t["rgb"] for t in ix["terrains"]])
    d = np.stack([np.abs(a - k).max(-1) for k in keys])
    bad = gap & (d.min(0) > 6)
    if bad.any():
        y, x = np.argwhere(bad)[0]
        raise SystemExit(f"soar_kit: {bad.sum()} cells aren't a terrain colour, first at ({x}, {y}): {a[y, x].tolist()}")
    terrain = np.where(gap, d.argmin(0), f["terrain"]).astype(np.uint8)
    height = np.where(gap, np.clip(np.round(pic("height.png")[..., 0] / 60), 0, 3), 0).astype(np.uint8) if "height.png" in get else np.zeros((H, W), np.uint8)
    decor = [[int(x), int(y), n] for x, y, n in meta.get("decor", []) if n in ix["object"] and 0 <= x < W and 0 <= y < H]
    return {"terrain": terrain, "height": height, "decor": decor, "files": get, "dropped": len(meta.get("decor", [])) - len(decor)}


def cmd_check(a, apply: bool = False) -> None:
    f = facts()
    g = f["g"]
    T, ix = tiles_and_index(g)
    d = read_delivery(Path(a.file), f, ix)
    r = run(ix, g.W, g.H, terrain=d["terrain"], height=d["height"], decor=d["decor"], real=f["real"], wall=f["wall"], treePhase=f["phase"],
            visible=f["visible"], audit=True)
    au = r["audit"]
    if d["dropped"]:
        print(f"{d['dropped']} decor entries dropped (unknown name or off the world)")
    for k, v in au["found"].items():
        print(f"{'MUST' if k in au['must'] else 'note'} {k}: {len(v)}")
        for x, y, note in v[:4]:
            print(f"     ({x}, {y}) {note}")
    out = ROOT / "out" / "soar_kit_check"
    out.mkdir(parents=True, exist_ok=True)
    img = draw(T, cells(r["tiles"], g.W * g.H), g.W, g.H, 4, g.render(4, "avg"))
    Image.fromarray(img).save(out / "map.png")
    (out / "audit.json").write_text(json.dumps(au, indent=1), "utf-8", newline="\n")
    print("picture:", out / "map.png")
    if not au["ok"] and not getattr(a, "force", False):
        raise SystemExit("soar_kit: a MUST check failed" + ("; nothing was saved (--force saves it anyway)" if apply else ""))
    if apply:
        DESIGN.mkdir(parents=True, exist_ok=True)
        for n, b in d["files"].items():
            (DESIGN / n).write_bytes(b)
        (DESIGN / "atlas.png").write_bytes(png(at.sheet(T, ix["columns"])))
        np.savez_compressed(DESIGN / "cells.npz", tiles=r["tiles"], count=len(T), columns=ix["columns"])
        print(f"saved {DESIGN.relative_to(ROOT)}; next: soarmap.py --export, then a build")


def saved(g, folder: Path | None = None) -> tuple[np.ndarray, list[tuple]]:
    """The applied design: its tiles and each cell's stack of them."""
    folder = folder or DESIGN
    z = np.load(folder / "cells.npz")
    a, c = np.array(Image.open(folder / "atlas.png").convert("RGBA")), int(z["columns"])
    T = np.array([a[i // c * 16:i // c * 16 + 16, i % c * 16:i % c * 16 + 16] for i in range(int(z["count"]))])
    st = cells(z["tiles"], g.W * g.H)
    if any(bool(s) == bool(m) for s, m in zip(st, g.is_map.ravel().tolist())):
        raise SystemExit("soarmap: a real map moved since this soaring design was applied; run soar_kit.py apply again")
    if g.placed.any():                                      # a hidden place draws its own tiles there (G25-g)
        st = [() if p else s for s, p in zip(st, g.placed.ravel().tolist())]
    return T, st


def lay(g, px: int, img: np.ndarray, folder: Path | None = None) -> None:
    """Draw the saved design over the gaps of soarmap's picture (called by Grid.render)."""
    draw(*saved(g, folder), g.W, g.H, px, img)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("pack").set_defaults(fn=cmd_pack)
    sub.add_parser("touchup").set_defaults(fn=cmd_touchup)
    p = sub.add_parser("check")
    p.add_argument("file")
    p.set_defaults(fn=cmd_check)
    p = sub.add_parser("apply")
    p.add_argument("file")
    p.add_argument("--force", action="store_true", help="save it even if a MUST check fails")
    p.set_defaults(fn=lambda a: cmd_check(a, True))
    import blend
    sub.add_parser("blend", help="grow the ground round the big hidden places (hidden_places.json, \"blend\": true)").set_defaults(fn=blend.cmd_blend)
    sub.add_parser("remove").set_defaults(fn=lambda a: [(DESIGN / n).unlink(missing_ok=True) for n in
                                                        ("terrain.png", "height.png", "design.json", "atlas.png", "cells.npz")])
    a = ap.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()

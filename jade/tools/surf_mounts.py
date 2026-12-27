"""Goal 16 (Surf mounts): make the half-submerged Pokémon sprites that replace Surf's blue blob, and review sheets.

`py jade/tools/surf_mounts.py` reads every species' overworld sprite (the same files the game uses: the
OVERWORLD(...) entry in src/data/pokemon/species_info -> pic table -> graphics/pokemon/<x>/overworld.png and its
palette) and writes to out/surf_mounts/ (nothing in graphics/ or src/ is touched):

  mounts/<key>.png     the Pokémon's three standing frames (down, up, left) cut at a waterline, in its own palette
  ripples.png          the foam that hides the cut, 2 frames per width (the game puts it at the waterline)
  meta.json            per species: size class, waterline, the rider's offset per direction, ripple width
  sheet_NN.png         review sheets: each species with the rider (down, up, left), the way the game would draw it
  sheet_large_NN.png   the same for the big (64x64) sprites

Frame order of a Pokémon's overworld sheet: 0-1 facing down, 2-3 up, 4-5 left; an 8-frame sheet adds 6-7 facing right (a
6-frame sheet is flipped for right). The mount uses 0 (down), 2 (up), 4 (left), 6 (right).

Per-species fixes (the user's notes, 2026-12-16), all in the tables below:
  RIDER_LOWER   the rider sits lower (long thin sea Pokémon whose rider looked like it floated)
  TAIL_ERASE    erase the tail that rises behind the head in the front view, so the rider doesn't seem to sit behind it
  FRAME_USE     use another frame for a direction (the crabs' down frames are drawn rotated; they face the camera in frame 4)

Design (user, 2026-12-16): the rider sits on the Pokémon's back; facing down the rider sits behind its head, so the
Pokémon is drawn over the rider and more of it shows; a slightly higher rider on small Pokémon; the mount is the first
Pokémon that used Surf. Waterline and rider height depend on the Pokémon's visible height (size class).
"""

from __future__ import annotations

import json
import re
import shutil
import sys
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "out" / "surf_mounts"
GRAPHICS_H = ROOT / "src" / "data" / "graphics" / "pokemon.h"
PIC_TABLES = ROOT / "src" / "data" / "object_events" / "object_event_pic_tables_followers.h"
SPECIES_INFO = ROOT / "src" / "data" / "pokemon" / "species_info"
RIDER = {
    "brendan": ROOT / "graphics" / "object_events" / "pics" / "people" / "brendan" / "surfing.png",
}
RIDER_PAL = ROOT / "graphics" / "object_events" / "palettes" / "brendan.pal"
WATER = [(88, 128, 216), (96, 144, 224), (104, 152, 232)]
FOAM = (248, 252, 255)
FOAM2 = (168, 208, 248)

# size class by the Pokémon's visible height in pixels (32x32 frames): visible part above the waterline, and how far down
# the Pokémon's top edge the rider's lowest row rests (fraction of its height). "slightly higher" on the small ones.
CLASSES = [("tiny", 12, 0.76, 0.52), ("small", 18, 0.68, 0.40), ("medium", 26, 0.62, 0.30), ("large", 10 ** 6, 0.58, 0.22)]
MIN_OVERLAP = {"N": 24, "S": 12}   # pixels where rider and Pokémon share a spot, back and front view
FRONT_EXTRA = 0.14      # facing down the rider sits further back and up, behind the head
LOWER_PX = 3            # "a bit lower"
RIDER_LOWER = {f"SPECIES_{n.upper()}": LOWER_PX for n in
               ("gorebyss", "huntail", "croconaw", "feraligatr", "chinchou", "masquerain", "seaking", "mantine", "milotic", "vaporeon")}
RIDER_LOWER.update({"SPECIES_GOREBYSS": 7, "SPECIES_LATIAS": 6, "SPECIES_LATIOS": 6})   # further down (user, round 2)
# Front view: erase the top rows of the sprite that are narrower than this fraction of its widest row (a tail or fin that
# rises behind the head). Applied to the down frame only. The rider also sits LOWER_PX/2 lower.
TAIL_ERASE = {f"SPECIES_{n.upper()}": 0.45 for n in
              ("tauros", "tauros_paldea_aqua", "tauros_paldea_combat", "slowpoke", "slowpoke_galar", "mantine", "suicune", "furret")}
TAIL_ERASE["SPECIES_VAPOREON"] = 8      # its tail fin (the V of rows above the head) fell on the rider's face in the front view; 6 rows, then 2 more
# The rider keeps an exact offset (px, relative to the frame) in a direction, whatever the erased rows do to the placement rule.
PIN_RIDER = {"SPECIES_VAPOREON": {"S": -8}, "SPECIES_MANTINE": {"S": -7}}   # raised 2 px (Vaporeon) and 4 px (Mantine), user round 4
# Size class from the sprite as drawn, not as erased (erasing rows must not change the other directions).
CLASS_FROM_ORIGINAL = {"SPECIES_VAPOREON"}
# Size class from a fixed height (px) instead: Tauros' whole tail is erased in the front view now, which would otherwise make
# the Pokémon "small" and move the rider in the other three views the user had approved.
CLASS_HEIGHT = {"SPECIES_TAUROS": 24, "SPECIES_TAUROS_PALDEA_AQUA": 22, "SPECIES_TAUROS_PALDEA_COMBAT": 24}
# The three Tauros: the tail tuft in the front view is rows 3-12 (Kanto) or 4-13 (Paldea) above the head: erase all of it.
TAIL_ERASE.update({"SPECIES_TAUROS": 10, "SPECIES_TAUROS_PALDEA_AQUA": 10, "SPECIES_TAUROS_PALDEA_COMBAT": 10})
# The rider sits lower in some directions only (px). Tauros' side views (Kanto and both Paldean forms).
DIR_LOWER = {f"SPECIES_{n.upper()}": {"W": 4, "E": 4} for n in ("tauros", "tauros_paldea_aqua", "tauros_paldea_combat")}
# Round 5 (user): tails and fins that still stood up beside or behind the rider in the front view, found by going through every
# species' front frame. Rows (int) from the first opaque row, or rectangles (x0, y0, x1, y1), inclusive, in the 32x32 frame.
TAIL_ERASE.update({"SPECIES_SENTRET": 5, "SPECIES_MEW": 6})          # sentret: the bun (rows 13-17); mew: the tail (rows 5-10)
TAIL_RECTS = {
    "SPECIES_GOREBYSS": [(19, 0, 26, 11)],     # the tail stalk on the right
    "SPECIES_HUNTAIL": [(16, 0, 31, 11)],      # the tail fin on the right
    "SPECIES_DRAGONAIR": [(26, 0, 31, 18)],    # the tail tip curling up on the right
}
# These keep the rider where the user approved it and the size class of the sprite as drawn, so only the tail disappears.
CLASS_FROM_ORIGINAL |= {"SPECIES_GOREBYSS", "SPECIES_HUNTAIL", "SPECIES_SENTRET", "SPECIES_DRAGONAIR", "SPECIES_MEW"}
PIN_RIDER.update({"SPECIES_GOREBYSS": {"S": -10}, "SPECIES_HUNTAIL": {"S": -13}, "SPECIES_SENTRET": {"S": -6},
                  "SPECIES_DRAGONAIR": {"S": -14}, "SPECIES_MEW": {"S": -13}})
# Another frame for a direction (E: None = flip west). The crabs walk sideways, so their down/up frames are drawn at an angle.
FRAME_USE = {"SPECIES_KRABBY": {"S": 6, "N": 4, "W": 0, "E": None}, "SPECIES_KINGLER": {"S": 6, "N": 4, "W": 0, "E": None}}
# The crabs' sheets are 0-3 angled (down/up walking), 4-5 the shell seen from behind, 6-7 the face; east is the flip of west.


def read_pal(path: Path) -> list[tuple[int, int, int]]:
    lines = path.read_text().split()
    n = int(lines[2])
    return [tuple(int(lines[3 + i * 3 + k]) for k in range(3)) for i in range(n)]


def species_sprites() -> dict[str, dict]:
    """SPECIES_X -> {"png": Path, "pal": Path, "size": 32|64, "female": Path|None}."""
    g = GRAPHICS_H.read_text(encoding="utf-8")
    pics = {m.group(1): m.group(2) for m in re.finditer(r'gObjectEventPic_(\w+)\[\]\s*=\s*INCGFX_COMP\("([^"]+)"', g)}
    pals = {m.group(1): m.group(2) for m in re.finditer(r'gOverworldPalette_(\w+)\[\]\s*=\s*INCGFX_U16\("([^"]+)"', g)}
    tables = {}
    for m in re.finditer(r"(sPicTable_\w+)\[\]\s*=\s*\{\s*overworld_ascending_frames\(gObjectEventPic_(\w+)", PIC_TABLES.read_text(encoding="utf-8")):
        tables[m.group(1)] = m.group(2)
    out: dict[str, dict] = {}
    block = re.compile(r"^    \[(SPECIES_\w+)\] =\n    \{\n.*?\n    \},\n", re.S | re.M)
    call = re.compile(r"OVERWORLD(_FEMALE)?\(\s*(sPicTable_\w+)\s*,\s*SIZE_(\d+)x\d+\s*,[^,]+,[^,]+,[^,]+,\s*gOverworldPalette_(\w+)")
    for h in sorted(SPECIES_INFO.glob("gen_*_families.h")):
        for b in block.finditer(h.read_text(encoding="utf-8")):
            for c in call.finditer(b.group(0)):
                fem, table, size, palname = c.groups()
                pic = pics.get(tables.get(table, ""))
                if not pic or palname not in pals:
                    continue
                e = out.setdefault(b.group(1), {"size": int(size)})
                if fem:
                    e["female"] = ROOT / pic
                else:
                    e.update(png=ROOT / pic, pal=ROOT / pals[palname])
    return {k: v for k, v in out.items() if "png" in v}


def load_frames(png: Path, pal: Path, size: int):
    im = Image.open(png)
    colors = read_pal(pal)
    px = im.tobytes()
    rgba = Image.new("RGBA", im.size)
    rgba.putdata([(0, 0, 0, 0) if v == 0 else colors[v] + (255,) for v in px])
    n = im.width // size
    idx = [im.crop((i * size, 0, i * size + size, size)) for i in range(n)]
    return [rgba.crop((i * size, 0, i * size + size, size)) for i in range(n)], idx, colors


def erase_top(frame: Image.Image, idx_frame: Image.Image, fraction: float):
    """Erase the narrow top rows (a tail or fin behind the head): rows above the first row at least `fraction` as wide as
    the widest row. An int instead of a fraction erases exactly that many rows from the first opaque row. Returns (rgba,
    indexed, rows erased)."""
    px = frame.load()
    widths = []
    for y in range(frame.height):
        xs = [x for x in range(frame.width) if px[x, y][3]]
        widths.append(len(xs))
    widest = max(widths) if widths else 0
    first = next((y for y, w in enumerate(widths) if w), None)
    if first is None:
        return frame, idx_frame, 0
    if isinstance(fraction, int):
        stop = first + fraction
    else:
        stop = next((y for y in range(first, frame.height) if widths[y] >= fraction * widest), first)
    out, iout = frame.copy(), idx_frame.copy()
    op, ip = out.load(), iout.load()
    for y in range(first, stop):
        for x in range(frame.width):
            op[x, y] = (0, 0, 0, 0)
            ip[x, y] = 0
    return out, iout, stop - first


def classify(h: int, size: int) -> tuple[str, float, float]:
    hh = h * 32 // size if size == 64 else h   # the big frames hold big Pokémon: judge them on a 32-scale too
    for name, limit, part, rest in CLASSES:
        if h <= limit if size == 32 else name == "large":
            return name, part, rest
    return CLASSES[-1][0], CLASSES[-1][2], CLASSES[-1][3]


# Pixels the picture is raised before the water cuts it: the waterline stays where it would have been, so that many more rows show
# above it (Lugia was too submerged for its face to show).
RAISE = {"SPECIES_LUGIA": 8}


def raise_frame(frame: Image.Image, n: int) -> Image.Image:
    out = Image.new(frame.mode, frame.size, 0 if frame.mode == "P" else (0, 0, 0, 0))
    if frame.mode == "P":
        out.putpalette(frame.getpalette())
    out.paste(frame.crop((0, n, frame.width, frame.height)), (0, 0))
    return out


def cut(frame: Image.Image, idx_frame: Image.Image, part: float, wl_add: int = 0):
    """Hide everything below the waterline. Returns (rgba frame, indexed frame, waterline row, bbox)."""
    bb = frame.getchannel("A").getbbox()
    if not bb:
        return frame, idx_frame, None, None
    wl = bb[1] + max(4, round((bb[3] - bb[1]) * part)) + wl_add
    out = frame.copy()
    px = out.load()
    iout = idx_frame.copy()
    ip = iout.load()
    for y in range(wl, frame.height):
        for x in range(frame.width):
            px[x, y] = (0, 0, 0, 0)
            ip[x, y] = 0
    return out, iout, wl, bb


def row_extent(frame: Image.Image, y: int):
    xs = [x for x in range(frame.width) if frame.getpixel((x, y))[3]]
    return (min(xs), max(xs)) if xs else None


def ripple_width(frame: Image.Image, wl: int) -> int:
    ext = row_extent(frame, wl - 1)
    w = (ext[1] - ext[0] + 1) if ext else 8
    for cand in (16, 24, 32, 40, 48, 64):
        if w + 6 <= cand:
            return cand
    return 64


def foam_span(frame: Image.Image, wl, fallback_cx: int):
    """Where the foam goes in one direction's frame: centred on the body where it meets the water, 2 px wider on each side
    (user, 2026-12-27: the foam used one width for all four directions, measured on the front view and rounded up, so the
    longer side views had foam narrower than the body). Returns (centre x, width)."""
    ext = row_extent(frame, wl - 1) if wl is not None else None
    if not ext:
        return fallback_cx, 16
    w = ext[1] - ext[0] + 1 + 4
    w += w % 2
    return (ext[0] + ext[1] + 1) // 2, w


def pick_foam_indices(cut_idx: dict, colors) -> tuple[list[int], int]:
    """Which palette indices the foam draws in. The foam has no palette slot of its own (sprite palettes are scarce on a crowded
    map), so in the game its two colours are written into indices of the Pokémon's palette that its frames never use. With none
    to spare the foam borrows the nearest colour the Pokémon has. Returns ([white index, light-blue index], overwrite bits)."""
    used = set()
    for im in cut_idx.values():
        used |= set(im.getdata())
    used.discard(0)
    free = [i for i in range(1, 16) if i not in used]

    def nearest(target, exclude):
        cands = [i for i in sorted(used) if i not in exclude] or sorted(used)
        return min(cands, key=lambda i: sum((a - b) ** 2 for a, b in zip(colors[i][:3], target)))

    idx, over = [0, 0], 0
    for n, target in enumerate((FOAM, FOAM2)):
        if free:
            idx[n] = free.pop(0)
            over |= 1 << n
        else:
            idx[n] = nearest(target, {idx[0]} if n else set())
    return idx, over


def bake_foam(frame_idx: Image.Image, wl, cx: int, width: int, phase: int, iw: int, ib: int) -> Image.Image:
    """The mount's frame with its foam drawn in (indices iw = white, ib = light blue), as draw_ripple draws it. The foam used to be
    sprites of its own; in the game it is part of the picture now (see src/jade_surf.c)."""
    im = frame_idx.copy()
    if wl is None:
        return im
    d = ImageDraw.Draw(im)
    y = wl - 1
    x0, x1 = cx - width // 2, cx + width // 2 - 1

    def put(x, yy, v):
        if 0 <= x < im.width and 0 <= yy < im.height:
            d.point((x, yy), fill=v)

    for x in range(x0, x1 + 1):
        if (x + phase * 2) % 7 != 0:
            put(x, y, iw)
    for x in range(x0 + 2 + phase, x1 - 2 - phase + 1):
        put(x, y + 1, ib)
    put(x0 - 1, y + 1, iw)
    put(x1 + 1, y + 1, iw)
    return im


def draw_ripple(img: Image.Image, cx: int, y: int, width: int, phase: int = 0):
    """Foam over the cut: a bright line with gaps, a lighter second line below, a few specks. Two phases for animation."""
    d = ImageDraw.Draw(img)
    x0, x1 = cx - width // 2, cx + width // 2 - 1
    for x in range(x0, x1 + 1):
        if (x + phase * 2) % 7 != 0:
            d.point((x, y), FOAM)
    d.line((x0 + 2 + phase, y + 1, x1 - 2 - phase, y + 1), fill=FOAM2)
    d.point((x0 - 1, y + 1), FOAM)
    d.point((x1 + 1, y + 1), FOAM)


def water_bg(w: int, seed: int) -> Image.Image:
    import random
    rnd = random.Random(seed)
    im = Image.new("RGBA", (w, w), WATER[1] + (255,))
    d = ImageDraw.Draw(im)
    for y in range(w):
        for x in range(w):
            if (x // 8 + y // 4) % 2 == 0:
                d.point((x, y), WATER[0])
    for _ in range(w // 4):
        x, y = rnd.randrange(2, w - 8), rnd.randrange(2, w - 2)
        d.line((x, y, x + 5, y), fill=(168, 200, 248))
    return im


def rider_frames():
    colors = read_pal(RIDER_PAL)
    im = Image.open(RIDER["brendan"])
    px = im.tobytes()
    rgba = Image.new("RGBA", im.size)
    rgba.putdata([(0, 0, 0, 0) if v == 0 else colors[v] + (255,) for v in px])
    return [rgba.crop((i * 32, 0, i * 32 + 32, 32)) for i in range(6)]   # 0-1 down, 2-3 up, 4-5 left, like the Pokémon


def compose(mount: Image.Image, wl, bb, ripple_w, rider: Image.Image, direction: str, rest: float, panel: int, seed: int,
            lower: int = 0, flip_mount: bool = True, pinned: int | None = None):
    """One review panel: water, the mounted Pokémon, the rider. The game does the same with two sprites and an offset."""
    size = mount.width
    pan = water_bg(panel, seed)
    ox = oy = (panel - size) // 2
    flip = direction == "E"
    m = mount.transpose(Image.FLIP_LEFT_RIGHT) if flip and flip_mount else mount
    r = rider.transpose(Image.FLIP_LEFT_RIGHT) if flip else rider
    mb = m.getchannel("A").getbbox()
    rb = r.getchannel("A").getbbox()
    drop = size // 5                                   # the Pokémon sits a little lower in the water than its walking sprite
    layers = []
    if mb:
        top, height = mb[1], (wl - bb[1]) if wl else 1
        target = oy + drop + top + round(height * (rest + (FRONT_EXTRA if direction == "S" else 0)))
        shift = target - (oy + rb[3]) + lower
        dy_rider = shift
    else:
        dy_rider = 0
    mount_layer = Image.new("RGBA", pan.size, (0, 0, 0, 0))
    mount_layer.alpha_composite(m, (ox, oy + drop))
    if wl is not None:
        fcx, fw = foam_span(m, wl, (mb[0] + mb[2]) // 2 if mb else size // 2)
        draw_ripple(mount_layer, ox + fcx, oy + drop + wl - 1, fw)

    def rider_at(dy):
        layer = Image.new("RGBA", pan.size, (0, 0, 0, 0))
        layer.alpha_composite(r, (ox + (size - 32) // 2, oy + dy))   # centred on big (64x64) Pokémon too
        both = ImageChops.multiply(mount_layer.getchannel("A"), layer.getchannel("A"))
        return layer, sum(1 for v in both.getdata() if v)

    # The rider must really sit on the Pokémon: in the back view the rider is drawn in front of it and has to cover part of
    # its back, in the front view the head is in front of the rider. Lower the rider until they overlap enough.
    if pinned is not None:
        dy_rider = pinned
    rider_layer, ov = rider_at(dy_rider)
    need = MIN_OVERLAP.get(direction, 0) if pinned is None else 0
    pushed = 0
    while ov < need and pushed < 10:
        pushed += 1
        rider_layer, ov = rider_at(dy_rider + pushed)
    dy_rider += pushed
    order = (rider_layer, mount_layer) if direction == "S" else (mount_layer, rider_layer)
    for layer in order:
        pan.alpha_composite(layer)
    return pan, dy_rider, ov, pushed


def save_indexed(frames_idx, colors, path: Path):
    size = frames_idx[0].width
    sheet = Image.new("P", (size * len(frames_idx), size), 0)
    pal = []
    for c in colors[:16]:
        pal += list(c)
    pal += [0] * (768 - len(pal))
    sheet.putpalette(pal)
    for i, f in enumerate(frames_idx):
        sheet.paste(f, (i * size, 0))
    path.parent.mkdir(parents=True, exist_ok=True)
    sheet.save(path, transparency=0)


def pool_species() -> set[str]:
    """This game's species that can use Surf (Gen 1-3 and the relatives, with their regional forms)."""
    import sys
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import availability as av
    w = av.World(ROOT / "jade" / "data" / "gamedata.json")
    base, regional = av.pool(w)
    in_pool = {s["const"] for s in base + regional}
    # Only a Pokémon that can use Surf can be the mount: it is in Surf's TM compatibility (`teachable`, which holds every
    # method), or has Surf in its level-up or egg moves (a movepool edit may give it Surf without the TM).
    import json
    gd = json.loads((ROOT / "jade" / "data" / "gamedata.json").read_text(encoding="utf-8"))
    surf = next(m["id"] for m in gd["moves"] if m["const"] == "MOVE_SURF")
    surfers = {s["const"] for s in gd["species"]
               if surf in s.get("teachable", []) or surf in s.get("eggMoves", []) or any(mv == surf for _lv, mv in s.get("levelUp", []))}
    return in_pool & surfers


EDITS = ROOT / "jade" / "input" / "surf_edits.json"


def load_edits() -> dict:
    """The user's hand edits from `jade.py surfedit`: per species, "rider": {dir: [dx, dy]} (replaces the computed rider
    offset) and "pixels": {dir: [[x, y, palette index], ...]} (drawn over the cut frame; index 0 erases)."""
    if EDITS.exists():
        return json.loads(EDITS.read_text(encoding="utf-8"))
    return {}


GAME_GFX = ROOT / "graphics" / "jade_surf"
GAME_HEADER = ROOT / "src" / "data" / "jade_surf_mounts.h"
FOAM_WIDTHS = [16, 24, 32, 40, 48, 64]      # the review sheet ripples.png only; the game uses each direction's own width (foam_span)
# (variant of the 32x8 foam frame, how many pieces, half the distance between pieces) per width
FOAM_PIECES = {16: (0, 1, 0), 24: (1, 1, 0), 32: (2, 1, 0), 40: (1, 2, 10), 48: (1, 2, 12), 64: (2, 2, 16)}


def apply_to_game(meta: dict) -> list[str]:
    """Copy the sprites into graphics/jade_surf/ and write src/data/jade_surf_mounts.h (the species table). Returns what changed."""
    log = []
    mounts = GAME_GFX / "mounts"
    mounts.mkdir(parents=True, exist_ok=True)
    keys = {sp.removeprefix("SPECIES_").lower() for sp in meta}
    for old in mounts.glob("*.png"):
        if old.stem not in keys:
            old.unlink()
            log.append(f"removed {old.name}")
    for key in sorted(keys):
        src, dst = OUT / "mounts" / f"{key}.png", mounts / f"{key}.png"
        if not dst.exists() or dst.read_bytes() != src.read_bytes():
            shutil.copyfile(src, dst)
            log.append(f"graphics/jade_surf/mounts/{key}.png")
    for old in GAME_GFX.glob("foam*.png"):      # the foam used to be sprites with sheets of their own
        old.unlink()
        log.append(f"removed {old.name}")

    lines = ["// Project Jade (goal 16, G18-a): the Surf mount sprites. Written by `py jade/tools/surf_mounts.py --apply`. Do not edit by hand.",
             "// Each is the Pokémon's standing frames (down, up, left, and right when it has its own) cut at a waterline, in its own",
             "// overworld palette. See src/jade_surf.c and jade/tools/surf_mounts.py.", ""]
    entries = []
    for sp, m in sorted(meta.items()):
        key = sp.removeprefix("SPECIES_").lower()
        size = m["frame"]
        wl = m["waterline_dir"]
        rd = m["rider_dy"]
        rx = m.get("rider_dx", {"S": 0, "N": 0, "W": 0, "E": 0})
        fx = m["foam_dx"]
        flags = "-mwidth 4 -mheight 4" if size == 32 else "-mwidth 8 -mheight 8"
        lines.append(f'static const u32 sJadeSurfMount_{key}[] = INCGFX_U32("graphics/jade_surf/mounts/{key}.png", ".4bpp", "{flags}");')
        order = ("S", "N", "W", "E")
        fw = m["foam_w"]
        entries.append(f"    {{ {sp}, {size}, {len(m['frames'])}, {{ {', '.join(str(fw[d]) for d in order)} }}, "
                       f"{{ {', '.join(str(rd[d]) for d in order)} }}, {{ {', '.join(str(rx[d]) for d in order)} }}, "
                       f"{{ {', '.join(str(wl[d]) for d in order)} }}, "
                       f"{{ {', '.join(str(fx[d]) for d in order)} }}, {{ {m['foam_idx'][0]}, {m['foam_idx'][1]} }}, {m['foam_over']}, "
                       f"sJadeSurfMount_{key} }},")
    lines += ["", "static const struct JadeSurfMount sJadeSurfMounts[] =", "{"] + entries + ["};", ""]
    text = "\n".join(lines)
    old = GAME_HEADER.read_text(encoding="utf-8") if GAME_HEADER.exists() else ""
    if old != text:
        GAME_HEADER.write_text(text, encoding="utf-8", newline="\n")
        log.append("src/data/jade_surf_mounts.h")
    return log


def main():
    apply = "--apply" in sys.argv
    sprites = species_sprites()
    pool = pool_species()
    sprites = {k: v for k, v in sprites.items() if k in pool}
    rider = rider_frames()
    (OUT / "mounts").mkdir(parents=True, exist_ok=True)
    (OUT / "mounts_base").mkdir(parents=True, exist_ok=True)
    meta: dict[str, dict] = {}
    panels: dict[str, list] = {"normal": [], "large": []}
    widths = set()
    erased_log: dict[str, int] = {}
    edits = load_edits()
    overlaps: dict[str, dict[str, int]] = {}
    pushed_log: dict[str, dict[str, int]] = {}
    for sp, e in sorted(sprites.items()):
        frames, idx, colors = load_frames(e["png"], e["pal"], e["size"])
        key = sp.removeprefix("SPECIES_").lower()
        n = len(frames)
        use = {"S": 0, "N": 2, "W": 4, "E": 6 if n >= 8 else None}
        use.update(FRAME_USE.get(sp, {}))
        for d, v in edits.get(sp, {}).get("source", {}).items():      # picked by hand in `jade.py surfedit`
            if d not in use:
                continue
            if v.get("src") is None:
                if d == "E":
                    use["E"] = None            # right = the left picture flipped
                continue
            i = int(v["src"])
            if v.get("flip"):
                frames.append(frames[i].transpose(Image.FLIP_LEFT_RIGHT))
                idx.append(idx[i].transpose(Image.FLIP_LEFT_RIGHT))
                i = len(frames) - 1
            use[d] = i
        dirs = [d for d in ("S", "N", "W", "E") if use[d] is not None]
        rise = RAISE.get(sp, 0)
        for i in sorted({use[d] for d in dirs}) if rise else []:
            frames[i], idx[i] = raise_frame(frames[i], rise), raise_frame(idx[i], rise)
        erased = 0
        h_orig = frames[use["S"]].getchannel("A").getbbox()
        if sp in TAIL_ERASE:
            frames[use["S"]], idx[use["S"]], erased = erase_top(frames[use["S"]], idx[use["S"]], TAIL_ERASE[sp])
            erased_log[key] = erased
        for (x0, y0, x1, y1) in TAIL_RECTS.get(sp, []):
            fp, ip = frames[use["S"]].load(), idx[use["S"]].load()
            for yy in range(y0, y1 + 1):
                for xx in range(x0, min(x1, 31) + 1):
                    fp[xx, yy] = (0, 0, 0, 0)
                    ip[xx, yy] = 0
            erased = erased or (y1 - y0 + 1)
            erased_log[key] = erased
        if not all(frames[use[d]].getchannel("A").getbbox() for d in dirs):
            continue
        h = h_orig if sp in CLASS_FROM_ORIGINAL else frames[use["S"]].getchannel("A").getbbox()
        h = CLASS_HEIGHT.get(sp, h[3] - h[1])
        cls, part, rest = classify(h, e["size"])
        cut_rgba, cut_idx, wls, bbs = {}, {}, {}, {}
        for d in dirs:
            c, ci, wl, bb = cut(frames[use[d]], idx[use[d]], part, rise)
            cut_rgba[d], cut_idx[d], wls[d], bbs[d] = c, ci, wl, bb
        for d, plist in edits.get(sp, {}).get("pixels", {}).items():
            if d not in cut_idx:
                continue
            ip, rp = cut_idx[d].load(), cut_rgba[d].load()
            for x, y, i in plist:
                if 0 <= x < e["size"] and 0 <= y < e["size"]:
                    ip[x, y] = i
                    rp[x, y] = (0, 0, 0, 0) if i == 0 else tuple(colors[i]) + (255,)
        foam_idx, foam_over = pick_foam_indices(cut_idx, colors)
        rw = ripple_width(cut_rgba["S"], wls["S"])
        widths.add(rw)
        base_frames = [cut_idx[d] for d in dirs if d != "E" or use["E"] is not None]
        save_indexed(base_frames, colors, OUT / "mounts_base" / f"{key}.png")     # without foam: what the editor shows
        foamed = []
        for d in dirs:
            box = cut_rgba[d].getchannel("A").getbbox()
            cxf, fw = foam_span(cut_rgba[d], wls[d], (box[0] + box[2]) // 2 if box else cut_rgba[d].width // 2)
            for ph in (0, 1):
                foamed.append(bake_foam(cut_idx[d], wls[d], cxf, fw, ph, foam_idx[0], foam_idx[1]))
        save_indexed(foamed, colors, OUT / "mounts" / f"{key}.png")
        row, offs, wl_dir, foam_dx, foam_w = [], {}, {}, {}, {}
        offs_x = {"S": 0, "N": 0, "W": 0, "E": 0}
        lower = RIDER_LOWER.get(sp, 0)
        for name in ("S", "N", "W", "E"):
            if name not in dirs:
                src = "W"
                m_img, wl, bb, flip_mount = cut_rgba["W"], wls["W"], bbs["W"], True
            else:
                src = name
                m_img, wl, bb, flip_mount = cut_rgba[name], wls[name], bbs[name], False
            ri = {"S": 0, "N": 2, "W": 4, "E": 4}[name]
            extra = lower + (LOWER_PX // 2 if sp in TAIL_ERASE and name == "S" else 0) + DIR_LOWER.get(sp, {}).get(name, 0)
            pan, dy, ov, pushed = compose(m_img, wl, bb, rw, rider[ri], name, rest, 48 if e["size"] == 32 else 80, hash(sp) & 0xFFFF,
                                  lower=extra, flip_mount=flip_mount, pinned=PIN_RIDER.get(sp, {}).get(name))
            hand = edits.get(sp, {}).get("rider", {}).get(name)
            if hand:
                offs_x[name], dy = int(hand[0]), int(hand[1])
            row.append(pan)
            offs[name] = dy
            wl_dir[name] = wl
            shown = m_img.transpose(Image.FLIP_LEFT_RIGHT) if (name == "E" and flip_mount) else m_img
            sb = shown.getchannel("A").getbbox()
            fcx, foam_w[name] = foam_span(shown, wl, (sb[0] + sb[2]) // 2 if sb else shown.width // 2)
            foam_dx[name] = fcx - shown.width // 2
            overlaps.setdefault(name, {})[key] = ov
            if pushed:
                pushed_log.setdefault(key, {})[name] = pushed
        meta[sp] = {"class": cls, "height": h, "frame": e["size"], "waterline": [wls[d] for d in dirs], "ripple_width": rw,
                    "rider_dy": offs, "rider_dx": offs_x, "waterline_dir": wl_dir, "foam_dx": foam_dx, "foam_w": foam_w, "frames": dirs, "east": "own frame" if use["E"] is not None else "flip of west",
                    "foam_idx": foam_idx, "foam_over": foam_over, "tail_rows_erased": erased, "rider_lower": lower,
                    "png": str(e["png"].relative_to(ROOT)).replace("\\", "/")}
        panels["normal" if e["size"] == 32 else "large"].append((key, cls, row))
    (OUT / "meta.json").write_text(json.dumps(meta, indent=1) + "\n", encoding="utf-8", newline="\n")
    if apply:
        changed = apply_to_game(meta)
        print("applied to the game:", len(changed), "files changed", changed[:6])

    # ripples.png: each width, 2 frames, in the foam palette (index 1 foam, 2 light blue)
    rip = Image.new("RGBA", (sum(widths) * 2 + 0, 4), (0, 0, 0, 0))
    x = 0
    for w in sorted(widths):
        for ph in (0, 1):
            draw_ripple(rip, x + w // 2, 1, w, ph)
            x += w
    rip.crop((0, 0, x, 4)).save(OUT / "ripples.png")

    font = ImageFont.load_default()
    for kind, scale, panel, perrow, rows in (("normal", 2, 48, 4, 9), ("large", 2, 80, 2, 4)):
        items = panels[kind]
        cell_w = 4 * panel * scale + 10
        cell_h = panel * scale + 16
        per = perrow * rows
        for n in range(0, len(items), per):
            chunk = items[n:n + per]
            sheet = Image.new("RGB", (perrow * cell_w + 8, rows * cell_h + 8), (24, 27, 32))
            d = ImageDraw.Draw(sheet)
            for k, (key, cls, row) in enumerate(chunk):
                cx, cy = 8 + (k % perrow) * cell_w, 8 + (k // perrow) * cell_h
                d.text((cx, cy), f"{key} ({cls})", fill=(230, 233, 238), font=font)
                for j, p in enumerate(row):
                    sheet.paste(p.resize((panel * scale, panel * scale), Image.NEAREST).convert("RGB"), (cx + j * panel * scale, cy + 12))
            name = f"sheet_{n // per + 1:02d}.png" if kind == "normal" else f"sheet_large_{n // per + 1:02d}.png"
            sheet.save(OUT / name)
    # sheet_fixes.png: the species with a per-species fix (RIDER_LOWER, TAIL_ERASE, FRAME_USE). sheet_overlap.png: the others whose
    # rider the overlap rule lowered. Larger than the full sheets, for review.
    def fixes_sheet(keys, name):
        picked = [it for it in panels["normal"] if it[0] in keys]
        if not picked:
            return
        scale, panel, perrow = 3, 48, 2
        cell_w, cell_h = 4 * panel * scale + 10, panel * scale + 16
        rows_n = (len(picked) + perrow - 1) // perrow
        sheet = Image.new("RGB", (perrow * cell_w + 8, rows_n * cell_h + 8), (24, 27, 32))
        d = ImageDraw.Draw(sheet)
        for k, (key, cls, row) in enumerate(picked):
            cx, cy = 8 + (k % perrow) * cell_w, 8 + (k // perrow) * cell_h
            tags = [t for t, tab in (("lower", RIDER_LOWER), ("tail erased", TAIL_ERASE), ("tail erased", TAIL_RECTS), ("own frame", FRAME_USE), ("side lower", DIR_LOWER)) if f"SPECIES_{key.upper()}" in tab]
            if key in pushed_log:
                tags.append("rider lowered to overlap: " + ", ".join(f"{dd} +{n}" for dd, n in pushed_log[key].items()))
            d.text((cx, cy), f"{key} ({cls}): {', '.join(tags)}  | down, up, left, right", fill=(230, 233, 238), font=font)
            for j, pnl in enumerate(row):
                sheet.paste(pnl.resize((panel * scale, panel * scale), Image.NEAREST).convert("RGB"), (cx + j * panel * scale, cy + 12))
        sheet.save(OUT / name)

    fix_keys = {k.removeprefix("SPECIES_").lower() for k in set(RIDER_LOWER) | set(TAIL_ERASE) | set(FRAME_USE) | set(DIR_LOWER) | set(TAIL_RECTS)}
    fixes_sheet(fix_keys, "sheet_fixes.png")
    fixes_sheet(set(pushed_log) - fix_keys, "sheet_overlap.png")
    # sheet_front_NN.png: every species' front view alone, larger, to check tails and fins against the rider
    allp = panels["normal"] + panels["large"]
    allp.sort(key=lambda it: it[0])
    scale, per_row, rows_n = 3, 8, 6
    for n in range(0, len(allp), per_row * rows_n):
        chunk = allp[n:n + per_row * rows_n]
        pw = 48 * scale
        sheet = Image.new("RGB", (per_row * (pw + 4) + 4, rows_n * (pw + 16) + 4), (24, 27, 32))
        d = ImageDraw.Draw(sheet)
        for k, (key, cls, row) in enumerate(chunk):
            cx, cy = 4 + (k % per_row) * (pw + 4), 4 + (k // per_row) * (pw + 16)
            d.text((cx, cy), key, fill=(230, 233, 238), font=font)
            front = row[0]
            if front.width != 48:
                front = front.resize((48, 48), Image.NEAREST)   # the few 64x64 species, scaled down to fit the cell
            sheet.paste(front.resize((pw, pw), Image.NEAREST).convert("RGB"), (cx, cy + 12))
        sheet.save(OUT / f"sheet_front_{n // (per_row * rows_n) + 1:02d}.png")
    by_class: dict[str, int] = {}
    for m in meta.values():
        by_class[m["class"]] = by_class.get(m["class"], 0) + 1
    print(f"{len(meta)} species, classes {by_class}, ripple widths {sorted(widths)}")
    print("tail rows erased:", erased_log)
    print(f"rider lowered to overlap enough: {len(pushed_log)} species", {k: v for k, v in list(pushed_log.items())[:60]})
    for name in ("S", "N"):
        low = sorted((v, k) for k, v in overlaps.get(name, {}).items() if v < 20)
        print(f"overlap of rider and Pokémon, {name} view, under 20 px:", [(k, v) for v, k in low] or "none")
    print(f"normal sheets: {(len(panels['normal']) + 44) // 45}, large sheets: {(len(panels['large']) + 34) // 35}")
    print("written to", OUT)


if __name__ == "__main__":
    main()

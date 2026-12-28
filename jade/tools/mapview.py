"""Map previews for the placement page (jade.py placer): a map drawn from its tilesets, and which tiles are
safe for a static encounter.

render_map(map_id) draws the map's layout the way the game builds it: each block of data/layouts/*/map.bin
is a metatile (2 layers of 2x2 tiles) from the primary or secondary tileset, coloured with the tilesets'
palettes. tile_info(map_id) says, for every tile, whether a static Pokémon may stand there:

- blocked: the tile's collision bit is set, or it is a ledge (the player can't stand there);
- water: surfable water, allowed but only reachable by Surf;
- unreachable: walled off from every warp, map edge with a connection, and object (a warning only);
- unsafe ("red"), with the reasons: hidden under a roof or treetop (the tile's top layer is drawn over sprites), an object stands there (NPC, item ball, rock, berry tree...), a wandering
  NPC's area, a trainer's line of sight (they walk along it to the player), a warp, a script trigger, a
  hidden item, or a tile some cutscene walks an object or the player across (traced from the map's
  applymovement scripts, best effort).
"""

from __future__ import annotations

import io
import json
import re
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAPS = ROOT / "data" / "maps"
TILESETS = ROOT / "data" / "tilesets"

NUM_TILES_IN_PRIMARY = 512       # include/fieldmap.h
NUM_METATILES_IN_PRIMARY = 512
NUM_PALS_IN_PRIMARY = 6
NUM_PALS_TOTAL = 13

DIRS = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


def _read(p: Path) -> str:
    return p.read_text(encoding="utf-8", errors="replace")


# ------------------------------------------------------------------ lookups
@lru_cache(maxsize=None)
def layouts() -> dict:
    return {l["id"]: l for l in json.loads(_read(ROOT / "data" / "layouts" / "layouts.json"))["layouts"] if "id" in l}


@lru_cache(maxsize=None)
def map_folders() -> dict:
    groups = json.loads(_read(MAPS / "map_groups.json"))
    out = {}
    for g in groups["group_order"]:
        for folder in groups[g]:
            out[json.loads(_read(MAPS / folder / "map.json"))["id"]] = folder
    return out


def map_json(map_id: str) -> dict:
    return json.loads(_read(MAPS / map_folders()[map_id] / "map.json"))


@lru_cache(maxsize=None)
def tileset_dirs() -> dict:
    """Tileset symbol (gTileset_X) -> its folder: from src/data/tilesets/graphics.h, else by name."""
    out = {}
    graphics = _read(ROOT / "src" / "data" / "tilesets" / "graphics.h")
    for name, path in re.findall(r"gTilesetTiles_(\w+)\[\]\s*=\s*\w+\(\"(data/tilesets/[^\"]+)/tiles\.png\"", graphics):
        out["gTileset_" + name] = ROOT / path
    by_key = {}
    for tiles in TILESETS.rglob("tiles.png"):
        rel = tiles.parent.relative_to(TILESETS).as_posix()
        key = rel.split("/", 1)[1] if "/" in rel else rel
        by_key.setdefault(key.replace("/", "").replace("_", "").lower(), tiles.parent)
    headers = _read(ROOT / "src" / "data" / "tilesets" / "headers.h")
    for sym in re.findall(r"const struct Tileset (gTileset_\w+)", headers):
        if sym not in out:
            found = by_key.get(sym.removeprefix("gTileset_").replace("_", "").lower())
            if found:
                out[sym] = found
    return out


@lru_cache(maxsize=None)
def behaviors() -> list[str]:
    text = _read(ROOT / "include" / "constants" / "metatile_behaviors.h")
    body = text[text.index("enum"):]
    return re.findall(r"^\s*(MB_\w+)", body, re.M)


# ------------------------------------------------------------------ tilesets
class Tileset:
    def __init__(self, folder: Path):
        from PIL import Image

        img = Image.open(folder / "tiles.png")
        self.cols = img.width // 8
        self.pixels = img.tobytes() if img.mode == "P" else img.convert("P").tobytes()
        self.width = img.width
        self.count = (img.width // 8) * (img.height // 8)
        self.palettes = []
        for i in range(16):
            p = folder / "palettes" / f"{i:02}.pal"
            lines = _read(p).split("\n")[3:19] if p.exists() else []
            self.palettes.append([tuple(int(v) for v in l.split()[:3]) for l in lines if l.strip()] or [(0, 0, 0)] * 16)
        # The secret base secondaries (secret_base/shrub, /tree, ...) share their parent folder's metatiles.
        data = folder if (folder / "metatiles.bin").exists() else folder.parent
        mt = (data / "metatiles.bin").read_bytes()
        self.metatiles = [tuple(int.from_bytes(mt[i + 2 * k:i + 2 * k + 2], "little") for k in range(8))
                          for i in range(0, len(mt) - 15, 16)]
        attrs = (data / "metatile_attributes.bin").read_bytes()
        self.attrs = [int.from_bytes(attrs[i:i + 2], "little") for i in range(0, len(attrs) - 1, 2)]

    def tile_indices(self, n: int) -> list[int]:
        """The 64 colour indices (0-15) of tile n."""
        if n >= self.count:
            return [0] * 64
        tx, ty = (n % self.cols) * 8, (n // self.cols) * 8
        return [self.pixels[(ty + y) * self.width + tx + x] & 15 for y in range(8) for x in range(8)]


@lru_cache(maxsize=None)
def tileset(sym: str) -> Tileset | None:
    folder = tileset_dirs().get(sym)
    return Tileset(folder) if folder else None


class Layout:
    def __init__(self, map_id: str):
        self.json = map_json(map_id)
        lay = layouts()[self.json["layout"]]
        self.width, self.height = lay["width"], lay["height"]
        data = (ROOT / lay["blockdata_filepath"]).read_bytes()
        self.blocks = [int.from_bytes(data[i:i + 2], "little") for i in range(0, 2 * self.width * self.height, 2)]
        self.primary = tileset(lay["primary_tileset"])
        self.secondary = tileset(lay["secondary_tileset"])

    def metatile(self, mid: int):
        if mid < NUM_METATILES_IN_PRIMARY:
            ts, i = self.primary, mid
        else:
            ts, i = self.secondary, mid - NUM_METATILES_IN_PRIMARY
        if not ts or i >= len(ts.metatiles):
            return None, 0
        return ts.metatiles[i], ts.attrs[i] if i < len(ts.attrs) else 0

    def palette(self, n: int):
        if n < NUM_PALS_IN_PRIMARY:
            return self.primary.palettes[n] if self.primary else [(0, 0, 0)] * 16
        return self.secondary.palettes[n] if self.secondary else [(0, 0, 0)] * 16

    def tile(self, n: int) -> list[int]:
        if n < NUM_TILES_IN_PRIMARY:
            return self.primary.tile_indices(n) if self.primary else [0] * 64
        return self.secondary.tile_indices(n - NUM_TILES_IN_PRIMARY) if self.secondary else [0] * 64


# ------------------------------------------------------------------ drawing
def render_map(map_id: str) -> bytes:
    from PIL import Image

    lay = Layout(map_id)
    img = Image.new("RGB", (lay.width * 16, lay.height * 16), lay.palette(0)[0])
    px = img.load()
    cache: dict[tuple, list] = {}
    for b, block in enumerate(lay.blocks):
        mt, _attr = lay.metatile(block & 0x3FF)
        if mt is None:
            continue
        bx, by = (b % lay.width) * 16, (b // lay.width) * 16
        for k, entry in enumerate(mt):
            n, hflip, vflip, pal = entry & 0x3FF, entry >> 10 & 1, entry >> 11 & 1, entry >> 12 & 15
            key = (n, pal)
            if key not in cache:
                cache[key] = lay.tile(n)
            idx, colours = cache[key], lay.palette(pal)
            ox, oy = bx + (k % 2) * 8, by + ((k // 2) % 2) * 8
            for y in range(8):
                for x in range(8):
                    c = idx[(7 - y if vflip else y) * 8 + (7 - x if hflip else x)]
                    if c:  # colour 0 is transparent on both layers
                        px[ox + x, oy + y] = colours[c] if c < len(colours) else (255, 0, 255)
    buf = io.BytesIO()
    img.save(buf, "PNG", optimize=False, compress_level=1)
    return buf.getvalue()


# ------------------------------------------------------------------ safety
@lru_cache(maxsize=None)
def movement_labels() -> dict[str, list[str]]:
    """Movement script label -> its commands, from every map script and data/scripts."""
    out = {}
    files = list(MAPS.glob("*/scripts.inc")) + list((ROOT / "data" / "scripts").glob("*.inc"))
    pat = re.compile(r"^(\w+):{1,2}[ \t]*\n((?:[ \t]+[^\n]*\n)*?)[ \t]+step_end", re.M)
    for f in files:
        for label, body in pat.findall(_read(f)):
            out[label] = [l.strip().split("@")[0].strip() for l in body.splitlines() if l.strip()]
    return out


def steps(command: str) -> list[tuple[int, int]]:
    """The tiles one movement command moves by (empty when it turns, waits or walks in place)."""
    if any(s in command for s in ("in_place", "face_", "delay", "lock", "set_", "emote", "diag")):
        return []
    m = re.search(r"_(up|down|left|right)$", command)
    if not m:
        return []
    d = DIRS[m.group(1)]
    if command.startswith(("jump_2_", "jump_special_")):
        return [d, d]
    return [d]


def tile_info(map_id: str) -> dict:
    lay = Layout(map_id)
    j = lay.json
    w, h = lay.width, lay.height
    blocked, water, reasons = [], [], {}
    ledges = set()
    beh = behaviors()

    def red(x, y, why):
        if 0 <= x < w and 0 <= y < h:
            lst = reasons.setdefault(y * w + x, [])
            if why not in lst:
                lst.append(why)

    covers: dict[int, bool] = {}
    for i, block in enumerate(lay.blocks):
        mid = block & 0x3FF
        mt, attr = lay.metatile(mid)
        name = beh[attr & 0xFF] if (attr & 0xFF) < len(beh) else ""
        if block & 0xC00 or name.startswith("MB_JUMP_"):
            blocked.append(i)
            if name.startswith("MB_JUMP_"):
                ledges.add(i)
            continue
        if "WATER" in name and "SHALLOW" not in name and name != "MB_PUDDLE":
            water.append(i)
        if mid not in covers:
            # Layer type NORMAL (attribute bits 12-15 = 0) draws the top 4 tiles above sprites.
            covers[mid] = bool(mt) and (attr >> 12) == 0 and any(any(lay.tile(e & 0x3FF)) for e in mt[4:])
        if covers[mid]:
            red(i % w, i // w, "hidden under a roof or treetop")

    objects = j.get("object_events", [])
    local_ids = {}
    for n, o in enumerate(objects, start=1):
        x, y = o["x"], o["y"]
        gfx = o.get("graphics_id", "").removeprefix("OBJ_EVENT_GFX_").replace("_", " ").lower()
        local_ids[str(n)] = (x, y)
        if o.get("local_id"):
            local_ids[o["local_id"]] = (x, y)
        red(x, y, f"object: {gfx}")
        mt = o.get("movement_type", "")
        rx, ry = int(o.get("movement_range_x", 0) or 0), int(o.get("movement_range_y", 0) or 0)
        if "WANDER" in mt or "WALK" in mt and "IN_PLACE" not in mt:
            for dx in range(-rx, rx + 1):
                for dy in range(-ry, ry + 1):
                    red(x + dx, y + dy, f"{gfx} walks here")
        if o.get("trainer_type", "TRAINER_TYPE_NONE") != "TRAINER_TYPE_NONE":
            try:
                sight = int(o.get("trainer_sight_or_berry_tree_id", 0))
            except ValueError:
                sight = 0
            facing = [d for d in DIRS if f"_{d.upper()}" in mt and "FACE" in mt] or list(DIRS)
            for d in facing:
                dx, dy = DIRS[d]
                for s in range(1, sight + 1):
                    red(x + dx * s, y + dy * s, "trainer's line of sight (walks to the player)")
    for wv in j.get("warp_events", []):
        red(wv["x"], wv["y"], "warp")
    trigger_starts = {}
    for c in j.get("coord_events", []):
        red(c["x"], c["y"], "script trigger")
        if c.get("script"):
            trigger_starts.setdefault(c["script"], []).append((c["x"], c["y"]))
    for b in j.get("bg_events", []):
        if b.get("type") == "hidden_item":
            red(b["x"], b["y"], "hidden item")

    # Cutscene paths: follow applymovement in this map's scripts.
    script = MAPS / map_folders()[map_id] / "scripts.inc"
    moves = movement_labels()
    if script.exists():
        pos: dict[str, tuple[int, int]] = {}
        player = None
        for line in _read(script).splitlines():
            label = re.match(r"^(\w+):{1,2}\s*$", line)
            if label:
                pos = {}
                starts = trigger_starts.get(label.group(1))
                player = starts[0] if starts and len(starts) == 1 else None
                continue
            m = re.match(r"\s*setobjectxy(?:perm)?\s+(\w+)\s*,\s*(\d+)\s*,\s*(\d+)", line)
            if m:
                pos[m.group(1)] = (int(m.group(2)), int(m.group(3)))
                continue
            m = re.match(r"\s*applymovement\s+(\w+)\s*,\s*(\w+)", line)
            if not m or m.group(2) not in moves:
                continue
            who, label_name = m.group(1), m.group(2)
            is_player = who in ("LOCALID_PLAYER", "OBJ_EVENT_ID_PLAYER", "255")
            at = player if is_player else pos.get(who, local_ids.get(who))
            if at is None:
                continue
            x, y = at
            for cmd in moves[label_name]:
                for dx, dy in steps(cmd):
                    x, y = x + dx, y + dy
                    red(x, y, "cutscene path (player)" if is_player else "cutscene path")
            if is_player:
                player = (x, y)
            else:
                pos[who] = (x, y)

    elevation = [b >> 12 for b in lay.blocks]
    reachable = reach(lay, j, set(blocked) - ledges, set(water), elevation)
    unreachable = [i for i in range(w * h) if i not in reachable and i not in set(blocked)]
    return {"width": w, "height": h, "blocked": blocked, "water": water, "unreachable": unreachable,
            "reasons": {str(k): v for k, v in reasons.items()}, "elevation": elevation}


def reach(lay: Layout, j: dict, walls: set, water: set, elevation: list) -> set:
    """Tiles the player can get to: a walk from every warp, connected map edge and object over open tiles.

    Approximate: elevation must match unless either side is 0 or 15, except at a land/water edge (Surf);
    ledges count as open both ways.
    """
    w, h = lay.width, lay.height
    starts = [(e["x"], e["y"]) for e in j.get("warp_events", []) + j.get("object_events", []) + j.get("coord_events", [])]
    for c in j.get("connections") or []:
        d = c.get("direction")
        if d == "up":
            starts += [(x, 0) for x in range(w)]
        elif d == "down":
            starts += [(x, h - 1) for x in range(w)]
        elif d == "left":
            starts += [(0, y) for y in range(h)]
        elif d == "right":
            starts += [(w - 1, y) for y in range(h)]
    seen, todo = set(), [y * w + x for x, y in starts if 0 <= x < w and 0 <= y < h]
    seen.update(todo)
    while todo:
        i = todo.pop()
        x, y = i % w, i // w
        for dx, dy in DIRS.values():
            nx, ny = x + dx, y + dy
            if not (0 <= nx < w and 0 <= ny < h):
                continue
            n = ny * w + nx
            if n in seen or n in walls:
                continue
            a, b = elevation[i], elevation[n]
            if a == b or a in (0, 15) or b in (0, 15) or (i in water) != (n in water):
                seen.add(n)
                todo.append(n)
    return seen

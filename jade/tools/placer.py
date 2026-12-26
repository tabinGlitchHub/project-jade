"""Goal 3 placement tool: a local web page to put Pokémon into Hoenn's encounter tables and static encounters.

Started by `py jade/tools/jade.py placer`. Serves jade/tools/placer/index.html on 127.0.0.1 and keeps the
user's choices in jade/input/placements.json. Nothing in the game source changes here: a later step
(`jade.py placements apply`, to be written) turns the file into wild_encounters.json edits and map scripts.

Each save reruns availability.analyse() with the placements on top, so the page shows at once which
species (and their evolutions and breeding) become obtainable, and which lose their last source.
"""

from __future__ import annotations

import hashlib
import io
import json
import re
import threading
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

import availability as av
import mapview
import tm_list

ROOT = av.ROOT
PAGE = Path(__file__).resolve().parent / "placer" / "index.html"
PLACEMENTS = ROOT / "jade" / "input" / "placements.json"
GAMEDATA = ROOT / "jade" / "data" / "gamedata.json"

# Region map grid (src/region_map.c): the 28x15 cell grid starts at tile (1, 2) of the background.
GRID_X, GRID_Y, GRID_W, GRID_H = 1, 2, 28, 15
# Map sections the player never wanders into as a place (generic interiors, secret bases, the truck).
SKIP_MAPSECS = {"MAPSEC_DYNAMIC", "MAPSEC_SECRET_BASE", "MAPSEC_INSIDE_OF_TRUCK", "MAPSEC_NONE"}
FORM_LABEL = {"isAlolanForm": "Alola", "isGalarianForm": "Galar", "isHisuianForm": "Hisui", "isPaldeanForm": "Paldea"}
# Goal 3 decision G3-d: the regional forms needed for Obstagoon, Perrserker, Cursola, Sirfetch'd, Mr. Rime, Clodsire.
NEEDED_FORMS = ["SPECIES_ZIGZAGOON_GALAR", "SPECIES_MEOWTH_GALAR", "SPECIES_CORSOLA_GALAR",
                "SPECIES_FARFETCHD_GALAR", "SPECIES_MR_MIME_GALAR", "SPECIES_WOOPER_PALDEA"]
# Bumped when the page needs something new from the server; the page asks for a restart if it is older.
SERVER_VERSION = 8  # 4: saves carry the file hash they were based on (stale pages get 409); 5: items; 6: evoItems; 8: megaItems
METHOD_LABEL = {"land_mons": "Grass / cave", "water_mons": "Surf", "rock_smash_mons": "Rock Smash",
                "fishing_mons": "Fishing"}


# ------------------------------------------------------------------ images
def render_region_map() -> bytes:
    from PIL import Image

    gfx = ROOT / "graphics" / "pokenav" / "region_map"
    tiles = Image.open(gfx / "map.png")
    data = (gfx / "map.bin").read_bytes()  # affine background: one byte per tile, 64 tiles wide
    img = Image.new("P", (512, 512))
    img.putpalette(tiles.getpalette())
    per_row = tiles.width // 8
    for i, t in enumerate(data):
        x, y, tx, ty = i % 64, i // 64, t % per_row, t // per_row
        img.paste(tiles.crop((tx * 8, ty * 8, tx * 8 + 8, ty * 8 + 8)), (x * 8, y * 8))
    # One cell of margin round the grid.
    box = ((GRID_X - 1) * 8, (GRID_Y - 1) * 8, (GRID_X + GRID_W + 1) * 8, (GRID_Y + GRID_H + 1) * 8)
    buf = io.BytesIO()
    img.convert("RGB").crop(box).save(buf, "PNG")
    return buf.getvalue()


def icon_paths() -> dict[str, Path]:
    """SPECIES_X -> its menu icon PNG, from species_info's .iconSprite and graphics/pokemon.h."""
    files: dict[str, str] = {}
    for sym, path in re.findall(r"(gMonIcon_\w+)\[\]\s*=\s*INCGFX_U8\(\"([^\"]+)\"",
                                av._read(ROOT / "src" / "data" / "graphics" / "pokemon.h")):
        files.setdefault(sym, path)  # the first one is the non-GBA-style icon
    out: dict[str, Path] = {}
    for h in sorted((ROOT / "src" / "data" / "pokemon" / "species_info").glob("*.h")):
        text = av._read(h)
        marks = [(m.start(), "sp", m.group(1)) for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=", text)]
        marks += [(m.start(), "ic", m.group(1)) for m in re.finditer(r"\.iconSprite\s*=\s*(gMonIcon_\w+)", text)]
        current = None
        for _pos, kind, name in sorted(marks):
            if kind == "sp":
                current = name
            elif current and current not in out and name in files:
                out[current] = ROOT / files[name]
        # Families built by a macro paste the icon name together: `.iconSprite = gMonIcon_Unown ##letter`
        # inside `#define UNOWN_MISC_INFO(letter, ...)`, used as `[SPECIES_UNOWN_B] = UNOWN_MISC_INFO(B, ...)`.
        pasted: dict[str, tuple[str, int]] = {}
        for m in re.finditer(r"^#define\s+(\w+)\(([^)]*)\)", text, re.M):
            params = [p.strip() for p in m.group(2).split(",")]
            end = text.find("\n\n", m.end())
            ic = re.search(r"\.iconSprite\s*=\s*(gMonIcon_\w*?)\s*##\s*(\w+)", text[m.end():end if end > 0 else None])
            if ic and ic.group(2) in params:
                pasted[m.group(1)] = (ic.group(1), params.index(ic.group(2)))
        for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*(\w+)\(([^)]*)\)", text):
            if m.group(1) not in out and m.group(2) in pasted:
                prefix, i = pasted[m.group(2)]
                args = [a.strip() for a in m.group(3).split(",")]
                if i < len(args) and prefix + args[i] in files:
                    out[m.group(1)] = ROOT / files[prefix + args[i]]
    return out


def render_icon(path: Path) -> bytes:
    from PIL import Image

    img = Image.open(path)
    frame = img.crop((0, 0, 32, 32))
    if frame.mode == "P":
        frame.info["transparency"] = 0
    buf = io.BytesIO()
    frame.convert("RGBA").save(buf, "PNG")
    return buf.getvalue()


# ------------------------------------------------------------------ page data
def load_placements() -> dict:
    if PLACEMENTS.exists():
        return json.loads(PLACEMENTS.read_text(encoding="utf-8"))
    return {"version": 1, "wild": {}, "wild_times": {}, "static": []}


def evo_items(w: av.World) -> dict[str, list[str]]:
    """Item -> the species it evolves (used, or held while levelling or trading), for the page's item list."""
    out: dict[str, list[str]] = {}
    for s in w.species.values():
        for e in s["evolutions"]:
            ids = [e["param"]] if e["method"] == "EVO_ITEM" else []
            ids += [c[1] for c in e.get("conditions", []) if c[0] == "IF_HOLD_ITEM"]
            for i in ids:
                if i and w.sname(e["target"]) not in out.setdefault(w.item(i), []):
                    out[w.item(i)].append(w.sname(e["target"]))
    return out


def mega_items(w: av.World) -> dict[str, list[dict]]:
    """Mega Stone -> the Pokémon it Mega Evolves, for the page's Mega Stones filter (Theta chapter: the shards that fell
    over Hoenn). Only stones for a Pokémon that is in the game."""
    out: dict[str, list[dict]] = {}
    for item, pairs in av.mega_stone_species().items():
        mons = [{"sp": base, "name": w.sname(base), "mega": w.sname(mega)} for base, mega in pairs if base in w.species]
        if mons:
            out[item] = mons
    return out


def file_hash() -> str:
    """Hash of placements.json as it is on disk now ("" if missing). A page sends back the hash it
    loaded with each save, so a page opened before someone else changed the file can't overwrite it."""
    return hashlib.sha1(PLACEMENTS.read_bytes()).hexdigest() if PLACEMENTS.exists() else ""


def display_name(s: dict) -> str:
    form = next((FORM_LABEL[f] for f in s["flags"] if f in FORM_LABEL), None)
    return f"{s['name']} ({form})" if form else s["name"]


def static_data(w: av.World) -> dict:
    group = av.encounter_group()
    layout = av._read(ROOT / "src" / "data" / "region_map" / "region_map_layout.h")
    rows = re.findall(r"\{(MAPSEC_[^}]*)\}", layout)
    cells: dict[str, list] = {}
    for y, row in enumerate(rows):
        for x, sec in enumerate(re.findall(r"MAPSEC_\w+", row)):
            if sec != "MAPSEC_NONE":
                cells.setdefault(sec, []).append([x, y])
    secinfo = {s["id"]: s for s in json.loads(
        av._read(ROOT / "src" / "data" / "region_map" / "region_map_sections.json"))["map_sections"]}

    maps: dict[str, dict] = {}
    for m in w.map_by_id.values():
        sec = m["json"].get("region_map_section", "MAPSEC_NONE")
        if not m["reachable"] or sec in SKIP_MAPSECS:
            continue
        maps[m["id"]] = {"label": w.map_label(m["id"]), "mapsec": sec, "tables": {}, "timeTables": {},
                         "island": m["folder"].startswith(av.EVENT_ONLY_MAPS)}
    for e in group["encounters"]:
        if e.get("map") in maps and e["base_label"] not in av.EVENT_ONLY_TABLES:
            tables = {f["type"]: e[f["type"]] for f in group["fields"] if e.get(f["type"])}
            time = av.table_time(e["base_label"])
            if time:
                maps[e["map"]]["timeTables"][time] = tables
            else:
                maps[e["map"]]["tables"] = tables

    sections: dict[str, dict] = {}
    name_count: dict[str, int] = {}
    for info in secinfo.values():
        name_count[info.get("name", "")] = name_count.get(info.get("name", ""), 0) + 1
    for map_id, m in sorted(maps.items(), key=lambda kv: (not kv[1]["tables"], kv[1]["label"])):
        sec = m["mapsec"]
        info = secinfo.get(sec, {})
        name = info.get("name", "")
        if not name or name_count.get(name, 0) > 1:  # e.g. the seven "UNDERWATER" sections
            name = sec.removeprefix("MAPSEC_").replace("_", " ")
        s = sections.setdefault(sec, {"name": name.title(),
                                      "cells": cells.get(sec, []), "pin": None, "maps": []})
        if not s["cells"] and "x" in info:
            s["pin"] = [info["x"] + (info["width"] - 1) / 2, info["y"] + (info["height"] - 1) / 2]
        s["maps"].append(map_id)

    base, regional = av.pool(w)
    icons = icon_paths()
    species = []
    for s in sorted(w.species.values(), key=lambda s: (s["natDex"], s["id"])):
        if any(f in s["flags"] for f in ("isMegaEvolution", "isPrimalReversion", "isGigantamax", "isTeraForm",
                                          "isTotem")):
            continue
        species.append({"const": s["const"], "name": display_name(s), "natDex": s["natDex"],
                        "types": list(dict.fromkeys(t.removeprefix("TYPE_").title() for t in s["types"])),
                        "icon": s["const"] in icons})
    gift_maps: dict[str, list[str]] = {}
    for m, p in av.script_files(w):
        if m:
            for _cmd, sp, _lv in av.GIFT_PAT.findall(av._read(p)):
                gift_maps.setdefault(sp, []).append(m["id"])
    return {
        "grid": {"x": GRID_X, "y": GRID_Y, "w": GRID_W, "h": GRID_H},
        "methods": {f["type"]: {"rates": f["encounter_rates"], "groups": f.get("groups"),
                                "label": METHOD_LABEL.get(f["type"], f["type"])} for f in group["fields"]},
        "maps": maps,
        "sections": sections,
        "species": species,
        "pool": [s["const"] for s in base],
        "regional": [s["const"] for s in regional],
        "neededForms": NEEDED_FORMS,
        "giftMaps": gift_maps,
        # Items for item balls and hidden items (G3-i): every real item, by name.
        "items": page_items(w),
        "evoItems": evo_items(w),
        "megaItems": mega_items(w),
        "serverVersion": SERVER_VERSION,
        # Hours of each time of day for OW_TIMES_OF_DAY = GEN_6 (include/constants/rtc.h, the "<= GEN_6" block).
        "timeHours": {"morning": "4:00-11:00", "day": "11:00-18:00", "evening": "18:00-21:00", "night": "21:00-4:00"},
    }


def tm_items(w: av.World) -> dict[str, dict]:
    """Goal 15: the TM items under the names the scripts use. gamedata lists them as ITEM_TM01.. with names TM001..; the game's
    scripts and the source scan say ITEM_TM_<MOVE>. The page shows "TM053 Natural Gift" (the slot is the TM's number)."""
    out = {}
    by_const = {m["const"]: m for m in w.moves.values()}
    for n, mv in enumerate(tm_list.load_list(), 1):
        old = f"ITEM_TM{n:02d}" if n < 100 else f"ITEM_TM{n}"
        move = by_const.get(mv, {}).get("name", mv.removeprefix("MOVE_").title())
        out[old] = {"const": "ITEM_TM_" + mv.removeprefix("MOVE_"), "name": f"TM{n:03d} {move}"}
    return out


def page_items(w: av.World) -> list[dict]:
    tms = tm_items(w)
    items = []
    for c, n in w.item_name.items():
        if c == "ITEM_NONE" or not n or n.startswith("?"):
            continue
        if re.fullmatch(r"ITEM_TM\d+", c):
            if c in tms:
                items.append(tms[c])
            continue
        items.append({"const": c, "name": n})
    return sorted(items, key=lambda i: i["name"].lower())


def status(w: av.World, placements: dict | None) -> dict:
    res = av.analyse(w, placements)
    roots = {sp: av.family_root(res, sp) for sp in w.species}
    return {"how": res["how"], "blocked": res["blocked"], "family": roots, "itemSources": res["items"]}


# ------------------------------------------------------------------ server
class State:
    def __init__(self):
        # The islands count as open: the user decided to give their tickets in-game (G3-b).
        self.world = av.World(GAMEDATA, open_islands=True)
        self.static = static_data(self.world)
        self.baseline = status(self.world, None)
        self.icons = icon_paths()
        self.icon_cache: dict[str, bytes] = {}
        self.map_png = render_region_map()
        self.lock = threading.Lock()
        self.previews: dict[str, bytes] = {}
        self.tiles: dict[str, dict] = {}
        # Reading every movement script takes a few seconds: do it now, not on the first map preview.
        threading.Thread(target=mapview.movement_labels, daemon=True).start()


def make_handler(state: State):
    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *_):
            pass

        def send(self, code: int, body: bytes, ctype: str):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(body)))
            # Only good images may be cached: an error kept in the browser's cache outlives a server restart.
            self.send_header("Cache-Control", "max-age=3600" if code == 200 and ctype == "image/png" else "no-store")
            self.end_headers()
            self.wfile.write(body)

        def send_json(self, obj):
            self.send(200, json.dumps(obj).encode("utf-8"), "application/json")

        def do_GET(self):
            path = self.path.split("?")[0]
            if path in ("/", "/index.html"):
                self.send(200, PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path == "/regionmap.png":
                self.send(200, state.map_png, "image/png")
            elif path.startswith("/icon/"):
                sp = path.removeprefix("/icon/").removesuffix(".png")
                if sp not in state.icons:
                    self.send(404, b"", "text/plain")
                    return
                if sp not in state.icon_cache:
                    state.icon_cache[sp] = render_icon(state.icons[sp])
                self.send(200, state.icon_cache[sp], "image/png")
            elif path.startswith("/mapimg/") or path.startswith("/api/map/"):
                map_id = path.rsplit("/", 1)[1].removesuffix(".png")
                if map_id not in state.static["maps"]:
                    self.send(404, b"no such map", "text/plain")
                elif path.startswith("/mapimg/"):
                    if map_id not in state.previews:
                        state.previews[map_id] = mapview.render_map(map_id)
                    self.send(200, state.previews[map_id], "image/png")
                else:
                    if map_id not in state.tiles:
                        state.tiles[map_id] = mapview.tile_info(map_id)
                    self.send_json(state.tiles[map_id])
            elif path == "/api/data":
                with state.lock:
                    placements = load_placements()
                    self.send_json({**state.static, "placements": placements, "baseline": state.baseline,
                                    "current": status(state.world, placements), "fileHash": file_hash()})
            else:
                self.send(404, b"not found", "text/plain")

        def do_POST(self):
            if self.path != "/api/save":
                self.send(404, b"not found", "text/plain")
                return
            # Only same-origin page requests: refuse anything a foreign site's page could send.
            if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                self.send(415, b"json only", "text/plain")
                return
            length = int(self.headers.get("Content-Length", "0"))
            placements = json.loads(self.rfile.read(length) or b"{}")
            if not isinstance(placements, dict):
                self.send(400, b"bad body", "text/plain")
                return
            placements.setdefault("version", 1)
            with state.lock:
                # Refuse a save from a page whose copy is older than the file (edited by hand, by
                # Claude, or by another tab); pages from before SERVER_VERSION 4 send no hash at all.
                if self.headers.get("X-Placements-Base") != file_hash():
                    self.send(409, json.dumps({"conflict": True}).encode(), "application/json")
                    return
                PLACEMENTS.parent.mkdir(parents=True, exist_ok=True)
                PLACEMENTS.write_text(json.dumps(placements, indent=2, ensure_ascii=False) + "\n",
                                      encoding="utf-8", newline="\n")
                self.send_json({"current": status(state.world, placements), "fileHash": file_hash()})

    return Handler


def serve(port: int = 8765, open_browser: bool = True, file: str | None = None):
    global PLACEMENTS
    if file:  # another placements file, e.g. for trying the page without touching the real one
        PLACEMENTS = Path(file).resolve()
    print("Loading game data...")
    state = State()
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(state))
    url = f"http://127.0.0.1:{port}/"
    print(f"Placement tool at {url}  (saves to {PLACEMENTS}; Ctrl+C to stop)", flush=True)
    if open_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()

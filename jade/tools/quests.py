"""Goal 17 quest system: a local web page to write quests and world encounters (ROADMAP G19-a).

`py jade/tools/jade.py quests` serves jade/tools/quests/index.html on 127.0.0.1:8772 and saves jade/input/quests.json:

    {"version": 1,
     "quests": [{                                     # main, side and request quests
         "id": "QUEST_ROGUE_ZORUA", "category": "main|side|request", "title": "...", "summary": "...", "description": "...",
         "visibility": "hidden|teaser|visible", "giver": {...}, "unlock": <condition>, "pause": <condition>,
         "failable": bool, "onFail": "restart_stage|restart_quest|end", "redoAfterFail": bool,
         "repeat": {"mode": "none|after_done|daily|weekly", "cooldownDays": n},
         "fetch": {...} or null,                      # request / fetch form (items or a Pokemon to bring)
         "stages": [{"objective": "...", "pointers": [...], "success": <condition>, "fail": <condition>,
                     "cutscenes": [{"name", "trigger", "map", "beats": [...], "note"}], "encounters": [ids], "note"}],
         "rewards": {...}, "notes": "..."}],
     "encounters": [{                                 # rogue / totem / event Pokemon placed in the world
         "id": "ENC_...", "kind": "rogue|totem|event", "species", "level", "map", "x", "y", "facing",
         "appear": <condition>, "respawn": "once|daily|always|until_beaten", "moves", "ability", "item", "nature", "ivs",
         "shiny", "totem": {"atk": 1, ...}, "aura": bool, "rules": {...}, "after": "...", "quest": {...}, "note"}]}

A <condition> is {"mode": "all|any", "items": [{"type": ..., ...fields}], "note": "..."}. Nothing in the game reads this
file yet: the quest engine (save data, PokéNav screens, script commands) and a generator come next.
"""

from __future__ import annotations

import hashlib
import json
import re
import threading
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

import availability as av
import mapview

ROOT = av.ROOT
PAGE = Path(__file__).resolve().parent / "quests" / "index.html"
QUESTS = ROOT / "jade" / "input" / "quests.json"
GAMEDATA = ROOT / "jade" / "data" / "gamedata.json"
SERVER_VERSION = 1

EMOTES = ["exclamation", "question", "heart", "music note", "anger", "sweat", "ellipsis", "x", "double exclamation"]
NATURES = ["Hardy", "Lonely", "Brave", "Adamant", "Naughty", "Bold", "Docile", "Relaxed", "Impish", "Lax", "Timid", "Hasty",
           "Serious", "Jolly", "Naive", "Modest", "Mild", "Quiet", "Bashful", "Rash", "Calm", "Gentle", "Sassy", "Careful",
           "Quirky"]


def consts(path: Path, prefix: str) -> list[str]:
    seen = []
    for c in re.findall(rf"\b({prefix}\w+)\b", av._read(path)):
        if c not in seen and not c.endswith(("_COUNT", "_START", "_END")):
            seen.append(c)
    return seen


def map_objects(map_id: str) -> list[dict]:
    j = mapview.map_json(map_id)
    out = []
    for i, o in enumerate(j.get("object_events", []), 1):
        out.append({"n": i, "localId": o.get("local_id", ""), "gfx": o.get("graphics_id", ""), "x": o.get("x"), "y": o.get("y"),
                    "script": o.get("script", ""), "trainer": o.get("trainer_type", "") not in ("", "TRAINER_TYPE_NONE"),
                    "flag": o.get("flag", "")})
    return out


def load_quests() -> dict:
    if QUESTS.exists():
        return json.loads(QUESTS.read_text(encoding="utf-8"))
    return {"version": 1, "quests": [], "encounters": []}


def file_hash() -> str:
    return hashlib.sha1(QUESTS.read_bytes()).hexdigest() if QUESTS.exists() else ""


def static_data() -> dict:
    w = av.World(GAMEDATA, open_islands=True)
    raw = json.loads(GAMEDATA.read_text(encoding="utf-8"))
    maps = sorted(({"id": m["id"], "label": w.map_label(m["id"])} for m in w.map_by_id.values()),
                  key=lambda m: m["label"].lower())
    species = [{"const": s["const"], "name": s["name"]} for s in sorted(w.species.values(), key=lambda s: (s["natDex"], s["id"]))
               if s["const"] != "SPECIES_NONE" and s["natDex"]]
    items = sorted(({"const": c, "name": n} for c, n in w.item_name.items() if c != "ITEM_NONE" and n and not n.startswith("?")),
                   key=lambda i: i["name"].lower())
    moves = sorted(({"const": m["const"], "name": m["name"]} for m in raw["moves"] if m["const"] != "MOVE_NONE"),
                   key=lambda m: m["name"].lower())
    abilities = sorted(({"const": a["const"], "name": a["name"]} for a in raw["abilities"] if a["const"] != "ABILITY_NONE"),
                       key=lambda a: a["name"].lower())
    inc = ROOT / "include" / "constants"
    trainers = [t for t in consts(inc / "opponents.h", "TRAINER_") if not t.startswith(("TRAINER_PARTNER", "TRAINER_NONE"))]
    return {
        "serverVersion": SERVER_VERSION,
        "maps": maps, "species": species, "items": items, "moves": moves, "abilities": abilities, "natures": NATURES,
        "trainers": trainers,
        "music": [m for m in consts(inc / "songs.h", "MUS_") if not m.startswith("MUS_RG_")],
        "sounds": consts(inc / "songs.h", "SE_"),
        "sprites": consts(inc / "event_objects.h", "OBJ_EVENT_GFX_"),
        "weathers": consts(inc / "weather.h", "WEATHER_"),
        "emotes": EMOTES,
    }


class State:
    def __init__(self):
        self.lock = threading.Lock()
        self.static = static_data()
        self.images: dict[str, bytes] = {}
        self.tiles: dict[str, dict] = {}


def clean(body: dict) -> dict | None:
    if not isinstance(body, dict) or not isinstance(body.get("quests"), list) or not isinstance(body.get("encounters"), list):
        return None
    return {"version": 1, "quests": body["quests"], "encounters": body["encounters"]}


def make_handler(state: State):
    map_ids = {m["id"] for m in state.static["maps"]}

    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *_):
            pass

        def send(self, code: int, body: bytes, ctype: str):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)

        def send_json(self, obj, code: int = 200):
            self.send(code, json.dumps(obj).encode("utf-8"), "application/json")

        def do_GET(self):
            path = self.path.split("?")[0]
            if path in ("/", "/index.html"):
                self.send(200, PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path == "/api/data":
                with state.lock:
                    self.send_json({**state.static, "file": load_quests(), "fileHash": file_hash()})
            elif path.startswith("/mapimg/") or path.startswith("/api/map/"):
                map_id = path.rsplit("/", 1)[1].removesuffix(".png")
                if map_id not in map_ids:
                    self.send(404, b"no such map", "text/plain")
                elif path.startswith("/mapimg/"):
                    if map_id not in state.images:
                        state.images[map_id] = mapview.render_map(map_id)
                    self.send(200, state.images[map_id], "image/png")
                else:
                    if map_id not in state.tiles:
                        info = mapview.tile_info(map_id)
                        state.tiles[map_id] = {"width": info["width"], "height": info["height"], "blocked": info["blocked"],
                                               "water": info["water"], "objects": map_objects(map_id)}
                    self.send_json(state.tiles[map_id])
            else:
                self.send(404, b"not found", "text/plain")

        def do_POST(self):
            if self.path != "/api/save" or self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                self.send(404, b"not found", "text/plain")
                return
            length = int(self.headers.get("Content-Length", "0"))
            body = json.loads(self.rfile.read(length) or b"{}")
            d = clean(body.get("file"))
            if d is None:
                self.send(400, b"bad body", "text/plain")
                return
            with state.lock:
                # A page loaded before the file changed on disk (by hand, by Claude, another tab) can't save over it.
                if body.get("fileHash", "") != file_hash():
                    self.send_json({"ok": False, "conflict": True}, 409)
                    return
                QUESTS.parent.mkdir(parents=True, exist_ok=True)
                tmp = QUESTS.with_suffix(".tmp")
                tmp.write_text(json.dumps(d, indent=1, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
                tmp.replace(QUESTS)
                self.send_json({"ok": True, "fileHash": file_hash()})

    return Handler


def serve(port: int = 8772, open_browser: bool = True):
    print("Loading game data...")
    state = State()
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(state))
    url = f"http://127.0.0.1:{port}/"
    print(f"Quest page at {url}  (saves to {QUESTS}; Ctrl+C to stop)", flush=True)
    if open_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()

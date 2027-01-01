"""Goal 16 Surf mount editor: a local web page to fine-tune each Pokémon's mount sprite and where the player sits on it.

`py jade/tools/jade.py surfedit` serves jade/tools/surfedit/index.html on 127.0.0.1:8771. For each species you can
  * drag the player (or nudge it with the arrow keys) to where it should sit, per direction,
  * draw and erase pixels on the mount with the species' own palette (the game draws the mount in that palette: 15 colours + clear),
  * preview it in motion with the direction pad (bobbing, foam, scrolling water).
Edits are saved to jade/input/surf_edits.json (schema: see surf_mounts.load_edits). "Apply to game" re-runs
`py jade/tools/surf_mounts.py --apply`, which writes the sprites and src/data/jade_surf_mounts.h; then build.

The same server has a battle sprite editor at /battle (G6-f, battle_sprites.py): front, back and icon pixels of the
species listed in battle_sprites.SPRITES, in their own palettes, saved straight into the PNGs under graphics/.

And at /sky the Sky Trainers' rides on the soaring map (G13-o, sky_mounts.py): where each trainer stands on their ace per
direction and the ace's pixels (two wing frames per direction), saved to jade/input/sky_edits.json; "apply" writes
graphics/jade_soar/sky_mounts/ and src/data/jade_sky_mounts.h.
"""

from __future__ import annotations

import json
import subprocess
import sys
import threading
import webbrowser
from urllib.parse import parse_qs
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

from PIL import Image

import battle_sprites as bs
import sky_mounts as skm
import surf_mounts as sm

PAGE = Path(__file__).resolve().parent / "surfedit" / "index.html"
BATTLE_PAGE = Path(__file__).resolve().parent / "surfedit" / "battle.html"
SKY_PAGE = Path(__file__).resolve().parent / "surfedit" / "sky.html"
TOOL = Path(__file__).resolve().parent / "surf_mounts.py"


def regenerate(apply: bool = False) -> str:
    args = [sys.executable, str(TOOL)] + (["--apply"] if apply else [])
    r = subprocess.run(args, capture_output=True, text=True, encoding="utf-8", errors="replace", cwd=str(sm.ROOT))
    return (r.stdout + r.stderr)[-3000:]


def meta() -> dict:
    path = sm.OUT / "meta.json"
    if not path.exists():
        print("Generating the mount sprites (first run)...", flush=True)
        regenerate()
    return json.loads(path.read_text(encoding="utf-8"))


def sprite_data(key: str) -> dict | None:
    path = sm.OUT / "mounts_base" / f"{key}.png"
    if not path.exists() or "/" in key or "\\" in key or ".." in key:
        return None
    im = Image.open(path)
    pal = im.getpalette() or []
    colors = [pal[i * 3:i * 3 + 3] for i in range(16)]
    size = im.height
    n = im.width // size
    px = im.tobytes()
    frames = []
    for f in range(n):
        frames.append([px[y * im.width + f * size + x] for y in range(size) for x in range(size)])
    return {"size": size, "palette": colors, "frames": frames}


def rider_data() -> dict:
    colors = sm.read_pal(sm.RIDER_PAL)
    im = Image.open(sm.RIDER["brendan"])
    px = im.tobytes()
    frames = []
    for f in range(6):
        frames.append([px[y * im.width + f * 32 + x] for y in range(32) for x in range(32)])
    return {"palette": [list(c) for c in colors], "frames": frames}


def source_data(key: str) -> dict | None:
    """Every frame of the Pokémon's overworld sheet (palette indices), and which one each direction uses now."""
    sp = "SPECIES_" + key.upper()
    e = sm.species_sprites().get(sp)
    if e is None:
        return None
    frames, idx, colors = sm.load_frames(e["png"], e["pal"], e["size"])
    n = len(frames)
    use = {"S": 0, "N": 2, "W": 4, "E": 6 if n >= 8 else None}
    use.update(sm.FRAME_USE.get(sp, {}))
    flips = {}
    for d, v in sm.load_edits().get(sp, {}).get("source", {}).items():
        if d in use:
            use[d] = None if v.get("src") is None else int(v["src"])
            flips[d] = bool(v.get("flip"))
    size = e["size"]
    return {"size": size, "palette": [list(c) for c in colors[:16]], "use": use, "flips": flips,
            "frames": [list(im.tobytes()) for im in idx]}


def make_handler(lock: threading.Lock):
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
            path, _, query = self.path.partition("?")
            if path in ("/", "/index.html"):
                self.send(200, PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path in ("/battle", "/battle.html"):
                self.send(200, BATTLE_PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path in ("/sky", "/sky.html"):
                self.send(200, SKY_PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path == "/api/sky/list":
                with lock:
                    self.send_json(skm.aces())
            elif path == "/api/sky/riders":
                self.send_json({"m": skm.rider_frames(False), "f": skm.rider_frames(True)})
            elif path == "/api/sky/edits":
                with lock:
                    self.send_json(skm.load_edits())
            elif path == "/api/sky/sprite":
                key = query.removeprefix("key=")
                with lock:
                    if key not in skm.aces():
                        self.send(404, b"no such ace", "text/plain")
                        return
                    fr, colors = skm.frames(key)
                self.send_json({"frames": fr, "palette": [list(c) for c in colors], "rider_default": skm.DEFAULT_RIDER})
            elif path == "/api/battle/list":
                with lock:
                    self.send_json(bs.listing())
            elif path == "/api/battle/sprite":
                q = {k: v[0] for k, v in parse_qs(query).items()}
                if q.get("key") not in bs.SPRITES or q.get("part") not in bs.PARTS:
                    self.send(404, b"no such sprite", "text/plain")
                    return
                with lock:
                    self.send_json(bs.sprite(q["key"], q["part"], vanilla=q.get("vanilla") == "1"))
            elif path == "/api/species":
                with lock:
                    self.send_json(meta())
            elif path == "/api/sprite":
                key = query.removeprefix("key=")
                with lock:
                    d = sprite_data(key)
                self.send_json(d, 200) if d else self.send(404, b"no such sprite", "text/plain")
            elif path == "/api/source":
                key = query.removeprefix("key=")
                with lock:
                    d = source_data(key) if key.isalnum() or "_" in key else None
                self.send_json(d, 200) if d else self.send(404, b"no such sprite", "text/plain")
            elif path == "/api/rider":
                self.send_json(rider_data())
            elif path == "/api/edits":
                with lock:
                    self.send_json(sm.load_edits())
            else:
                self.send(404, b"not found", "text/plain")

        def do_POST(self):
            if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                self.send(415, b"json only", "text/plain")
                return
            length = int(self.headers.get("Content-Length", "0"))
            body = json.loads(self.rfile.read(length) or b"{}")
            if self.path == "/api/edits":
                if not isinstance(body, dict):
                    self.send(400, b"bad body", "text/plain")
                    return
                with lock:
                    sm.EDITS.parent.mkdir(parents=True, exist_ok=True)
                    sm.EDITS.write_text(json.dumps(body, indent=1, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
                self.send_json({"ok": True})
            elif self.path == "/api/sky/edits":
                if not isinstance(body, dict):
                    self.send(400, b"bad body", "text/plain")
                    return
                with lock:
                    skm.EDITS.parent.mkdir(parents=True, exist_ok=True)
                    skm.EDITS.write_text(json.dumps(body, indent=1, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
                self.send_json({"ok": True})
            elif self.path == "/api/sky/apply":
                with lock:
                    log = skm.apply_to_game()
                self.send_json({"ok": True, "log": "\n".join(log) or "nothing changed"})
            elif self.path in ("/api/battle/save", "/api/battle/revert"):
                key, part = body.get("key"), body.get("part")
                if key not in bs.SPRITES or part not in bs.PARTS:
                    self.send(400, b"no such sprite", "text/plain")
                    return
                try:
                    with lock:
                        f = bs.save(key, part, body.get("frames")) if self.path.endswith("save") else bs.revert(key, part)
                except (ValueError, RuntimeError, TypeError) as e:
                    self.send_json({"ok": False, "error": str(e)}, 400)
                    return
                self.send_json({"ok": True, "file": f})
            elif self.path == "/api/apply":
                with lock:
                    out = regenerate(apply=bool(body.get("game")))
                self.send_json({"ok": True, "log": out})
            else:
                self.send(404, b"not found", "text/plain")

    return Handler


def serve(port: int = 8771, open_browser: bool = True, page: str = ""):
    lock = threading.Lock()
    try:
        meta()
    except (OSError, ValueError) as e:  # the Surf mounts need jade/data/gamedata.json (`jade.py dump`, the WSL build)
        print(f"Surf mounts unavailable here ({e}); the /battle and /sky pages still work.", flush=True)
    bs.ensure_files()
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(lock))
    url = f"http://127.0.0.1:{port}/"
    print(f"Surf mount editor at {url}  (saves to {sm.EDITS}; Ctrl+C to stop)", flush=True)
    print(f"Battle sprite editor at {url}battle  (saves into graphics/; then build)", flush=True)
    print(f"Sky Trainer rides at {url}sky  (saves to {skm.EDITS}; apply, then build)", flush=True)
    if open_browser:
        webbrowser.open(url + page)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()

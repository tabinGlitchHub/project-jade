"""Goal 13: the soaring map's tile painter, a local web page to redraw the gap fill by hand.

Started by `py jade/tools/jade.py soarpaint`. Serves jade/tools/soarpaint/index.html on 127.0.0.1 and keeps the
user's cells and patches in jade/input/soar_paint.json. soarmap.py lays those cells over its own gap fill
(Grid.apply_paint), so the page's "Export to game" (soarmap.py --export) puts them in graphics/jade_soar/.

The page gets, per tileset pair the maps use:
- every metatile drawn at 16x16 and at the soaring map's 4x4 (atlases, 32 metatiles a row, slot = metatile id);
- how often the real maps put each metatile next to each other one, per side (recommendations: "fits here");
- what the real maps put within 2 cells of it ("used with it"), and its behaviour and colour ("same kind");
- patches: blocks of metatiles the maps repeat (windows up to 4x4) and buildings (walls and roofs in one piece).
"""

from __future__ import annotations

import base64
import hashlib
import io
import json
import subprocess
import sys
import threading
import time
import webbrowser
from collections import Counter
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

import numpy as np
from PIL import Image

import mapview as mv
import soarmap as sm

ROOT = sm.ROOT
PAGE = Path(__file__).resolve().parent / "soarpaint" / "index.html"
PAINT = sm.PAINT
SERVER_VERSION = 1
PER_ROW = 32                     # atlas slots per row: slot = metatile id (secondary ids start at 512)
CO_RADIUS = 2                    # "used with it": what the maps put within this many cells
CO_TOP = 40
PER_THEME = 12                   # repeated-block patches kept per theme (trees, water, ground, rock)
DIRS = ((0, -1), (1, 0), (0, 1), (-1, 0))   # N E S W: neighbour b is on side d of a
# The "Try" view's sprites, as src/jade_soar.c draws them: the Lati's overworld frames and the surfing rider.
SPRITES = {"latios": "graphics/pokemon/latios/overworld.png", "latias": "graphics/pokemon/latias/overworld.png",
           "brendan": "graphics/object_events/pics/people/brendan/surfing.png",
           "may": "graphics/object_events/pics/people/may/surfing.png"}


def sprite_png(name: str) -> bytes:
    """An indexed sprite sheet with colour 0 made transparent."""
    src = Image.open(ROOT / SPRITES[name])
    a = np.array(src.convert("RGBA"))
    a[np.array(src) == 0, 3] = 0
    return _png(a)


def file_hash() -> str:
    return hashlib.sha1(PAINT.read_bytes()).hexdigest() if PAINT.exists() else "none"


def _png(a: np.ndarray) -> bytes:
    buf = io.BytesIO()
    Image.fromarray(a).save(buf, "PNG", compress_level=3)
    return buf.getvalue()


def _bits(a: np.ndarray) -> str:
    return base64.b64encode(np.packbits(a.reshape(-1).astype(np.uint8), bitorder="little").tobytes()).decode()


def _u16(a: np.ndarray) -> str:
    return base64.b64encode(a.astype("<u2").reshape(-1).tobytes()).decode()


def pretty_pair(k: tuple[str, str]) -> str:
    return " + ".join(s.removeprefix("gTileset_") for s in k)


class State:
    def __init__(self):
        t = time.time()
        print("Building the soaring map's terrain (about 10 s)...", flush=True)
        self.w = sm.world()
        self.g, _ = sm.terrain(self.w, paint=False)
        g = self.g
        self.spots = sm.spots(self.w, g)
        self.inside = g.bounds(self.spots)
        self.keys = g.pair_keys()
        self.beh = mv.behaviors()
        print("Drawing tilesets and learning which metatiles go together...", flush=True)
        self.atlas16, self.atlas4, self.pairs = {}, {}, []
        for p, pair in enumerate(g.pairs):
            self.pairs.append(self._pair_info(p, pair))
        self._stats()
        self.lock = threading.Lock()
        self.export = {"running": False, "log": "", "ok": None, "at": None}
        print(f"ready in {time.time() - t:.0f}s", flush=True)

    # -- tilesets
    def _pair_info(self, p: int, pair: sm.Pair) -> dict:
        lay = pair.lay
        n_prim = len(lay.primary.metatiles) if lay.primary else 0
        n_sec = len(lay.secondary.metatiles) if lay.secondary else 0
        mids = list(range(min(n_prim, 512))) + list(range(512, 512 + n_sec))
        rows = (max(mids) // PER_ROW + 1) if mids else 1
        a16 = np.zeros((rows * 16, PER_ROW * 16, 3), np.uint8)
        a4 = np.zeros((rows * 4, PER_ROW * 4, 3), np.uint8)
        beh, colour = {}, {}
        for m in mids:
            img = pair.metatile(m)
            y, x = divmod(m, PER_ROW)
            a16[y * 16:y * 16 + 16, x * 16:x * 16 + 16] = img
            a4[y * 4:y * 4 + 4, x * 4:x * 4 + 4] = sm.shrink(img, 4, "avg")
            _, attr = lay.metatile(m)
            b = attr & 0xFF
            beh[m] = self.beh[b] if b < len(self.beh) else str(b)
            colour[m] = [int(v) for v in self.g.colour(p, m)]
        self.atlas16[p], self.atlas4[p] = _png(a16), _png(a4)
        return {"key": list(self.keys[p]), "name": pretty_pair(self.keys[p]), "mids": mids, "rows": rows,
                "beh": beh, "colour": colour}

    # -- what the real maps do
    def _stats(self):
        g = self.g
        H, W = g.H, g.W
        isn = g.is_map
        P, M = g.pair.astype(np.int64), g.mid.astype(np.int64)
        src = g.src
        key = P * 1024 + M                                        # pair and metatile in one number
        use = Counter()
        u, c = np.unique(key[isn], return_counts=True)
        for k, n in zip(u.tolist(), c.tolist()):
            use[k] = n
        adj: dict[int, dict] = {p: {} for p in range(len(g.pairs))}
        co: dict[int, Counter] = {}
        for d, (dx, dy) in enumerate(DIRS):
            ys0, ys1 = max(0, -dy), H - max(0, dy)
            xs0, xs1 = max(0, -dx), W - max(0, dx)
            a = key[ys0:ys1, xs0:xs1]
            b = key[ys0 + dy:ys1 + dy, xs0 + dx:xs1 + dx]
            ok = (isn[ys0:ys1, xs0:xs1] & isn[ys0 + dy:ys1 + dy, xs0 + dx:xs1 + dx]
                  & (src[ys0:ys1, xs0:xs1] == src[ys0 + dy:ys1 + dy, xs0 + dx:xs1 + dx]))
            pairs, counts = np.unique(a[ok] * (1 << 20) + b[ok], return_counts=True)
            for v, n in zip(pairs.tolist(), counts.tolist()):
                ka, kb = v >> 20, v & ((1 << 20) - 1)
                p = ka >> 10
                adj[p].setdefault(ka & 1023, [{}, {}, {}, {}])[d][kb & 1023] = n
        R = CO_RADIUS
        allp, allc = [], []
        for dy in range(-R, R + 1):
            for dx in range(-R, R + 1):
                if dx == 0 and dy == 0:
                    continue
                ys0, ys1 = max(0, -dy), H - max(0, dy)
                xs0, xs1 = max(0, -dx), W - max(0, dx)
                a = key[ys0:ys1, xs0:xs1]
                b = key[ys0 + dy:ys1 + dy, xs0 + dx:xs1 + dx]
                ok = (isn[ys0:ys1, xs0:xs1] & isn[ys0 + dy:ys1 + dy, xs0 + dx:xs1 + dx]
                      & (src[ys0:ys1, xs0:xs1] == src[ys0 + dy:ys1 + dy, xs0 + dx:xs1 + dx]) & (a != b))
                v, n = np.unique(a[ok] * (1 << 20) + b[ok], return_counts=True)
                allp.append(v)
                allc.append(n)
        v = np.concatenate(allp)
        n = np.concatenate(allc)
        order = np.argsort(v, kind="stable")
        v, n = v[order], n[order]
        uv, start = np.unique(v, return_index=True)
        sums = np.add.reduceat(n, start)
        for x, s in zip(uv.tolist(), sums.tolist()):
            ka = x >> 20
            co.setdefault(ka, Counter())[(x & ((1 << 20) - 1)) & 1023] = s
        # each metatile's usual terrain class on the maps (water, ground, trees, rock)
        self.mid_cls = {}
        cnt = Counter(zip(key[isn].tolist(), g.cls[isn].tolist()))
        best: dict[int, tuple[int, int]] = {}
        for (k, c), n in cnt.items():
            if n > best.get(k, (0, 0))[0]:
                best[k] = (n, c)
        for k, (_, c) in best.items():
            self.mid_cls[(k >> 10, k & 1023)] = int(c)
        for p, info in enumerate(self.pairs):
            info["cls"] = {m: self.mid_cls[(p, m)] for m in info["mids"] if (p, m) in self.mid_cls}
            info["use"] = {m: use[p * 1024 + m] for m in info["mids"] if use[p * 1024 + m]}
            info["adj"] = adj[p]
            info["co"] = {ka & 1023: [[b, s] for b, s in c.most_common(CO_TOP)]
                          for ka, c in co.items() if ka >> 10 == p}
            info["patches"] = self._patches(p)

    def _patches(self, p: int) -> list[dict]:
        """Blocks the maps of pair p repeat: square windows of 2-4 metatiles seen 3+ times (the biggest that
        still repeats as often), and buildings: walls and roofs in one piece, up to 10x10."""
        g = self.g
        out = []
        maps = [(i, m) for i, m in enumerate(g.names) if g.borders[i][0] == p]
        windows: dict[int, Counter] = {k: Counter() for k in (2, 3, 4, 5)}
        builds: Counter = Counter()
        for i, m in maps:
            v = self.w["maps"][m]
            blk = g.mid[v["y"]:v["y"] + v["h"], v["x"]:v["x"] + v["w"]]
            cls = g.cls[v["y"]:v["y"] + v["h"], v["x"]:v["x"] + v["w"]]
            h, w = blk.shape
            for k in windows:
                if h < k or w < k:
                    continue
                for y in range(h - k + 1):
                    for x in range(w - k + 1):
                        win = blk[y:y + k, x:x + k]
                        if (win == win[0, 0]).all():
                            continue
                        windows[k][(k, k, win.tobytes())] += 1
            # buildings: rock-class cells (walls, roofs, fences, signs) that are not the tileset's cliff rock
            solid = cls == sm.ROCK
            lab, n = sm._label(solid)
            for c in range(1, n + 1):
                ys, xs = np.nonzero(lab == c)
                y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
                bh, bw = y1 - y0, x1 - x0
                if 2 <= bh <= 10 and 2 <= bw <= 10 and len(ys) >= 4:
                    win = blk[y0:y1, x0:x1]
                    builds[(int(bh), int(bw), win.tobytes())] += 1
        kept = []
        inner: dict[bytes, int] = {}     # every smaller window inside a kept one -> the most that one repeats
        for k in (5, 4, 3, 2):
            for (h, w, b), n in windows[k].most_common(300):
                if n < 3:
                    break
                win = np.frombuffer(b, np.int16).reshape(h, w)
                # inside a bigger kept window that repeats nearly as often: that one says it better
                if n <= 1.3 * inner.get(b, 0):
                    continue
                kept.append((win, n))
                for j in range(2, k):
                    for y in range(k - j + 1):
                        for x in range(k - j + 1):
                            sb = np.ascontiguousarray(win[y:y + j, x:x + j]).tobytes()
                            inner[sb] = max(inner.get(sb, 0), n)
        kept.sort(key=lambda t: -(t[1] * t[0].size))
        # Variety: one window per set of metatiles (a forest edge shifted by one cell is the same patch), and at
        # most PER_THEME per theme, or the forest's many edges fill the list.
        seen, per_theme = set(), Counter()
        for win, n in kept:
            sig = tuple(sorted(set(win.reshape(-1).tolist())))
            theme = self._theme(p, win)
            if sig in seen or per_theme[theme] >= PER_THEME:
                continue
            seen.add(sig)
            per_theme[theme] += 1
            out.append({"kind": "common", "theme": theme, "w": int(win.shape[1]), "h": int(win.shape[0]),
                        "cells": win.reshape(-1).tolist(), "count": int(n)})
        for (h, w, b), n in sorted(builds.items(), key=lambda t: (-t[1], -t[0][0] * t[0][1]))[:60]:
            win = np.frombuffer(b, np.int16).reshape(h, w)
            out.append({"kind": "building", "theme": "building", "w": int(w), "h": int(h),
                        "cells": win.reshape(-1).tolist(), "count": int(n)})
        return out

    def _theme(self, p: int, win: np.ndarray) -> str:
        c = Counter(self.mid_cls.get((p, int(m)), sm.LAND) for m in win.reshape(-1))
        return sm.CLASS_NAMES[c.most_common(1)[0][0]].replace("land", "ground").replace("tree", "trees")

    # -- the page's data
    def data(self) -> dict:
        g = self.g
        return {
            "version": SERVER_VERSION,
            "W": g.W, "H": g.H, "perRow": PER_ROW,
            "maps": [{"id": m, "name": sm.pretty_map(m), **{k: v[k] for k in ("x", "y", "w", "h")}}
                     for m, v in self.w["maps"].items()],
            "spots": [{"name": s["name"], "kind": s["kind"], "x": s["x"], "y": s["y"]} for s in self.spots],
            "pairs": self.pairs,
            "basePair": _u16(g.pair), "baseMid": _u16(g.mid),
            "isMap": _bits(g.is_map), "inside": _bits(self.inside),
            "paint": sm.load_paint(PAINT), "fileHash": file_hash(),
        }

    def run_export(self):
        with self.lock:
            if self.export["running"]:
                return
            self.export = {"running": True, "log": "", "ok": None, "at": time.time()}
        try:
            r = subprocess.run([sys.executable, str(Path(__file__).with_name("soarmap.py")), "--export",
                                "--paint", str(PAINT)],
                               cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
            self.export.update(log=(r.stdout + r.stderr)[-4000:], ok=r.returncode == 0)
        except Exception as e:  # noqa: BLE001 - shown on the page
            self.export.update(log=str(e), ok=False)
        finally:
            self.export["running"] = False


def make_handler(state: State):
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
            elif path.startswith("/atlas/"):
                name = path.removeprefix("/atlas/").removesuffix(".png")
                try:
                    p, size = (int(v) for v in name.split("_"))
                    body = (state.atlas16 if size == 16 else state.atlas4)[p]
                except (ValueError, KeyError):
                    self.send(404, b"no such atlas", "text/plain")
                    return
                self.send(200, body, "image/png")
            elif path.startswith("/sprite/"):
                name = path.removeprefix("/sprite/").removesuffix(".png")
                if name not in SPRITES:
                    self.send(404, b"no such sprite", "text/plain")
                    return
                self.send(200, sprite_png(name), "image/png")
            elif path == "/api/data":
                with state.lock:
                    self.send_json(state.data())
            elif path == "/api/export":
                self.send_json(state.export)
            else:
                self.send(404, b"not found", "text/plain")

        def do_POST(self):
            # Only same-origin page requests: refuse anything a foreign site's page could send.
            if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                self.send(415, b"json only", "text/plain")
                return
            length = int(self.headers.get("Content-Length", "0"))
            body = self.rfile.read(length) or b"{}"
            if self.path == "/api/export":
                threading.Thread(target=state.run_export, daemon=True).start()
                self.send_json({"started": True})
                return
            if self.path != "/api/save":
                self.send(404, b"not found", "text/plain")
                return
            paint = json.loads(body)
            if not isinstance(paint, dict) or not isinstance(paint.get("cells"), list):
                self.send(400, b"bad body", "text/plain")
                return
            paint["version"] = 1
            with state.lock:
                if self.headers.get("X-Paint-Base") != file_hash():
                    self.send_json({"conflict": True}, 409)
                    return
                PAINT.parent.mkdir(parents=True, exist_ok=True)
                tmp = PAINT.with_name(PAINT.name + ".tmp")
                tmp.write_text(json.dumps(paint, separators=(",", ":")) + "\n", encoding="utf-8", newline="\n")
                tmp.replace(PAINT)
                self.send_json({"fileHash": file_hash()})

    return Handler


def serve(port: int = 8768, open_browser: bool = True, file: str | None = None):
    global PAINT
    if file:  # another paint file, e.g. for trying the page without touching the real one
        PAINT = Path(file).resolve()
    state = State()
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(state))
    url = f"http://127.0.0.1:{port}/"
    print(f"Soaring map painter at {url}  (saves to {PAINT}; Ctrl+C to stop)", flush=True)
    if open_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == "__main__":
    serve()

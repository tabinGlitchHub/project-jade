"""Goal 22: the mail gifts. A local page to choose what Delibird brings, and the step that writes it into the game.

`py jade/tools/jade.py mail` serves jade/tools/mail/index.html on 127.0.0.1:8773 and saves to jade/input/mail.json:

    {"version": 2, "nextSlot": 2,
     "gifts": [{"slot": 0, "item": "ITEM_ORAN_BERRY", "amount": 3, "sender": "mom", "odds": 60, "locked": false,
                "from": "start", "once": false, "message": "", "note": "free text: when it should arrive"}]}

`sender` is an id from SENDERS below: the list, and the odds of who sends a present, are fixed (user, 2026-12-26).
`odds` are whole percentages and add up to 100 for each sender. `slot` is the gift's bit in the save (once-only
gifts), so it stays with the gift and is never handed to another one. `from` is a condition the game checks
(CONDITIONS below). `note` is the user's own wording for anything finer; the game doesn't read it, `check` lists the
notes so that they get built. A version 1 file (free sender names, one total) is converted when it is loaded.

`py jade/tools/jade.py mail check` validates the file; `mail apply` also writes src/data/jade_mail_gifts.h.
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

ROOT = Path(__file__).resolve().parents[2]
MAIL = ROOT / "jade" / "input" / "mail.json"
PAGE = ROOT / "jade" / "tools" / "mail" / "index.html"
GAMEDATA = ROOT / "jade" / "data" / "gamedata.json"
OUT = ROOT / "src" / "data" / "jade_mail_gifts.h"
MAX_GIFTS = 256     # JADE_MAIL_MAX_GIFTS
LINE_CHARS = 36     # a dialogue line
MAX_MESSAGE = 200

# (id, what the page shows, the flag the game checks). In story order.
CONDITIONS = [
    ("start", "From the start", None),
    ("badge1", "Badge 1 (Roxanne)", "FLAG_BADGE01_GET"),
    ("pokenav", "The PokéNav (Mr. Stone)", "FLAG_SYS_POKENAV_GET"),
    ("badge2", "Badge 2 (Brawly)", "FLAG_BADGE02_GET"),
    ("steven", "Steven's letter delivered", "FLAG_DELIVERED_STEVEN_LETTER"),
    ("wally", "Wally beaten in Mauville", "FLAG_DEFEATED_WALLY_MAUVILLE"),
    ("badge3", "Badge 3 (Wattson)", "FLAG_BADGE03_GET"),
    ("cozmo", "Prof. Cozmo met", "FLAG_MET_PROF_COZMO"),
    ("badge4", "Badge 4 (Flannery)", "FLAG_BADGE04_GET"),
    ("badge5", "Badge 5 (Norman)", "FLAG_BADGE05_GET"),
    ("badge6", "Badge 6 (Winona)", "FLAG_BADGE06_GET"),
    ("badge7", "Badge 7 (Tate & Liza)", "FLAG_BADGE07_GET"),
    ("badge8", "Badge 8 (Juan)", "FLAG_BADGE08_GET"),
    ("champion", "Champion", "FLAG_SYS_GAME_CLEAR"),
    ("theta", "After the Theta chapter", "JADE_MAIL_AFTER_THETA"),  # a story stage: src/jade_mail.c CanGiftCome
]
CONDITION_FLAG = {c[0]: c[2] for c in CONDITIONS}

# (id, the page's name, the game's name, JADE_MAIL_SENDER_* or JADE_CHAMP_*, % before the first title, % after it, when
# the player has met them: src/jade_mail.c JadeMail_HasMetSender, src/jade_champion.c JadeChampion_HasMet).
# None = no share of their own then: the champions met split CHAMPION_ODDS evenly after the first title.
CHAMPION_ODDS = 20
_LEAGUE = "you face them as champion or challenger"
SENDERS = [
    ("mom", "Mom", "MOM", "SENDER_MOM", 30, 30, "from the start"),
    ("dad", "Dad", "DAD", "SENDER_DAD", 15, 15, "you see him at Petalburg's Gym"),
    ("birch", "Prof. Birch", "PROF. BIRCH", "SENDER_BIRCH", 5, 5, "from the start"),
    ("may", "May", "{RIVAL}", "SENDER_RIVAL", 14, 10, "from the start"),
    ("wally", "Wally", "WALLY", "SENDER_WALLY", 12, 10, "you help him in Petalburg"),
    ("devon", "Devon", "DEVON CORP", "SENDER_DEVON", 12, 10, "Mr. Stone gives you the PokéNav"),
    ("steven", "Steven", "STEVEN", "CHAMP_STEVEN", 12, None, "you deliver his letter in Granite Cave"),
    ("wallace", "Wallace", "WALLACE", "CHAMP_WALLACE", None, None, "you meet him in the Cave of Origin"),
    ("lisia", "Lisia", "LISIA", "CHAMP_LISIA", None, None, "her show in Slateport"),
    ("scott", "Scott", "SCOTT", "CHAMP_SCOTT", None, None, "you meet him in Petalburg"),
    ("vito", "Vito", "VITO", "CHAMP_VITO", None, None, "you beat him in Victory Road, or " + _LEAGUE),
    ("red", "Red", "RED", "CHAMP_RED", None, None, _LEAGUE),
    ("leaf", "Leaf", "LEAF", "CHAMP_LEAF", None, None, _LEAGUE),
    ("blue", "Blue", "BLUE", "CHAMP_BLUE", None, None, _LEAGUE),
    ("sidney", "Sidney", "SIDNEY", "CHAMP_SIDNEY", None, None, "you beat him in the Elite Four"),
    ("phoebe", "Phoebe", "PHOEBE", "CHAMP_PHOEBE", None, None, "you beat her in the Elite Four"),
    ("glacia", "Glacia", "GLACIA", "CHAMP_GLACIA", None, None, "you beat her in the Elite Four"),
    ("drake", "Drake", "DRAKE", "CHAMP_DRAKE", None, None, "you beat him in the Elite Four"),
    ("drake_orange", "Drake (Orange Islands)", "ORANGE CREW DRAKE", "CHAMP_DRAKE_ORANGE", None, None, _LEAGUE),
]
SENDER_IDS = [s[0] for s in SENDERS]
SENDER_CONST = {s[0]: "JADE_MAIL_" + s[3] if s[3].startswith("SENDER") else f"JADE_MAIL_SENDER_CHAMPION + JADE_{s[3]}"
                for s in SENDERS}
# The names version 1 of the page suggested, where they differ from today's.
OLD_SENDERS = {"rival": "may", "mr. stone": "devon", "devon corp": "devon"}

# What the game's font and our wrapping can take in a message.
TEXT_OK = re.compile(r"^(?:[A-Za-z0-9 .,!?'’“”…:;/()&+\-éÉ♂♀¥\n]|\{PLAYER\}|\{RIVAL\})*$")


# --- items -----------------------------------------------------------------------------------------------------

def load_items() -> list[dict]:
    """Every item that can be sent: const, name, group and icon symbols. Key items are left out."""
    src = (ROOT / "src" / "data" / "items.h").read_text(encoding="utf-8")
    info = {}
    for m in re.finditer(r"^    \[(ITEM_\w+)\] =(.*?)^    \},?$", src, re.M | re.S):
        body = m.group(2)
        get = lambda pat: (re.search(pat, body) or [None, ""])[1]
        info[m.group(1)] = {"pocket": get(r"\.pocket = (\w+)"), "pic": get(r"\.iconPic = (\w+)"),
                            "pal": get(r"\.iconPalette = (\w+)"), "importance": get(r"\.importance = (\d)")}
    groups = {"POCKET_ITEMS": "Items", "POCKET_POKE_BALLS": "Poké Balls", "POCKET_BERRIES": "Berries"}
    gd = json.loads(GAMEDATA.read_text(encoding="utf-8"))
    moves = {m["const"]: m["name"] for m in gd["moves"]}
    tms = json.loads((ROOT / "jade" / "input" / "tutor.json").read_text(encoding="utf-8"))["tms"]
    out = []
    for it in gd["items"]:
        c, i = it["const"], info.get(it["const"], {})
        if c == "ITEM_NONE" or not it["name"].strip("?") or i.get("pocket") == "POCKET_KEY_ITEMS":
            continue
        tm = c.startswith("ITEM_TM")
        if not tm and i.get("importance"):
            continue
        name = it["name"]
        if tm:
            move = tms[int(re.sub(r"\D", "", name)) - 1]
            if not move:
                continue
            name += " " + moves[move]
        out.append({"c": c, "n": name, "g": "TMs" if tm else groups.get(i.get("pocket"), "Items"),
                    "max": 1 if tm else 99, "pic": "gItemIcon_TM" if tm else i.get("pic", ""),
                    "pal": "gItemIconPalette_NormalTMHM" if tm else i.get("pal", "")})
    return out


class Icons:
    """Item icons as PNG, with the item's own palette (many items recolour a shared picture)."""

    def __init__(self, items):
        src = (ROOT / "src" / "data" / "graphics" / "items.h").read_text(encoding="utf-8")
        self.files = dict(re.findall(r'(gItemIcon\w+)\[\] = INCGFX_U\d+\("([^"]+)"', src))
        self.items = {i["c"]: i for i in items}
        self.cache: dict[str, bytes | None] = {}

    def get(self, const):
        if const not in self.cache:
            self.cache[const] = self.render(const)
        return self.cache[const]

    def render(self, const):
        from PIL import Image
        item = self.items.get(const)
        pic, pal = (self.files.get(item[k], "") for k in ("pic", "pal")) if item else ("", "")
        if not pic or not (ROOT / pic).exists():
            return None
        im = Image.open(ROOT / pic)
        if im.mode != "P":
            return None
        if pal.endswith(".pal") and (ROOT / pal).exists():
            rows = (ROOT / pal).read_text().split("\n")[3:19]
            im.putpalette([int(v) for r in rows if r.strip() for v in r.split()[:3]])
        buf = io.BytesIO()
        im.save(buf, "PNG", transparency=0)
        return buf.getvalue()


# --- the file --------------------------------------------------------------------------------------------------

def load() -> dict:
    if not MAIL.exists():
        return {"version": 2, "nextSlot": 0, "gifts": []}
    d = json.loads(MAIL.read_text(encoding="utf-8"))
    return upgrade(d) if d.get("version", 1) < 2 else d


def upgrade(d: dict) -> dict:
    """A version 1 file: sender names become ids, and each sender's odds are stretched to 100 in proportion."""
    ids = {s[1].lower(): s[0] for s in SENDERS} | OLD_SENDERS
    for g in d["gifts"]:
        g["sender"] = ids.get(g["sender"].strip().lower(), g["sender"])
    for sender in {g["sender"] for g in d["gifts"]}:
        rows = [g for g in d["gifts"] if g["sender"] == sender]
        total = sum(g["odds"] for g in rows)
        if total == 100:
            continue
        want = [g["odds"] * 100 / total if total else 100 / len(rows) for g in rows]
        for g, w in zip(rows, want):
            g["odds"] = int(w)
        by_rest = sorted(range(len(rows)), key=lambda i: int(want[i]) - want[i])
        for i in by_rest[:100 - sum(g["odds"] for g in rows)]:
            rows[i]["odds"] += 1
    d["version"] = 2
    return d


def odds_problems(gifts: list[dict]) -> list[str]:
    totals = {}
    for g in gifts:
        totals[g["sender"]] = totals.get(g["sender"], 0) + g["odds"]
    names = {s[0]: s[1] for s in SENDERS}
    return [f"{names.get(s, s)}: the odds add up to {t}, not 100" for s, t in totals.items() if t != 100]


def file_hash() -> str:
    return hashlib.sha1(MAIL.read_bytes()).hexdigest() if MAIL.exists() else "none"


def clean(body: dict) -> dict:
    """The page's data in the file's shape: known keys only, numbers in range. Raises ValueError/KeyError/TypeError."""
    gifts = []
    for g in body["gifts"]:
        gifts.append({"slot": int(g["slot"]), "item": str(g["item"]), "amount": max(1, min(99, int(g["amount"]))),
                      "sender": str(g["sender"]), "odds": int(g["odds"]),
                      "locked": bool(g.get("locked")), "from": str(g["from"]), "once": bool(g["once"]),
                      "message": str(g.get("message", ""))[:MAX_MESSAGE].replace("\r", ""),
                      "note": str(g.get("note", ""))[:1000]})
    return {"version": 2, "nextSlot": int(body["nextSlot"]), "gifts": gifts}


def problems(d: dict, items: list[dict]) -> list[str]:
    by_c = {i["c"]: i for i in items}
    out, gifts = [], d["gifts"]
    if not gifts:
        return out
    out += odds_problems(gifts)
    slots = [g["slot"] for g in gifts]
    if len(set(slots)) != len(slots) or min(slots) < 0 or max(slots) >= MAX_GIFTS or max(slots) >= d["nextSlot"]:
        out.append(f"gift slots must be different numbers from 0 to {MAX_GIFTS - 1}, below nextSlot")
    for n, g in enumerate(gifts, 1):
        where = f"gift {n} ({by_c[g['item']]['n'] if g['item'] in by_c else g['item'] or 'no item'})"
        if g["item"] not in by_c:
            out.append(f"{where}: pick an item")
        elif g["amount"] > by_c[g["item"]]["max"]:
            out.append(f"{where}: at most {by_c[g['item']]['max']}")
        if not 0 <= g["odds"] <= 100:
            out.append(f"{where}: odds must be 0 to 100")
        if g["sender"] not in SENDER_IDS:
            out.append(f"{where}: unknown sender {g['sender']!r}")
        if not TEXT_OK.match(g["message"]):
            bad = sorted(set(re.sub(r"\{PLAYER\}|\{RIVAL\}", "", g["message"])) - set(filter(TEXT_OK.match, set(g["message"]))))
            out.append(f"{where}: the game can't show {' '.join(bad)} in the message")
        if g["from"] not in CONDITION_FLAG:
            out.append(f"{where}: unknown condition {g['from']!r}")
    return out


# --- into the game ---------------------------------------------------------------------------------------------

def wrap_message(text: str) -> str:
    """Dialogue pages of two lines. A line break in the message starts a new page."""
    pages = []
    for para in text.split("\n"):
        lines, line = [], ""
        for word in para.split():
            # A name can be 7 letters long, whatever its placeholder's length.
            shown = re.sub(r"\{\w+\}", "MMMMMMM", f"{line} {word}".strip())
            if line and len(shown) > LINE_CHARS:
                lines.append(line)
                line = word
            else:
                line = f"{line} {word}".strip()
        if line:
            lines.append(line)
        pages += ["\\n".join(lines[i:i + 2]) for i in range(0, len(lines), 2)]
    return "\\p".join(pages)


def render(d: dict) -> str:
    out = ["// Project Jade (G22): the mail gifts. Written by `jade.py mail apply` from jade/input/mail.json (the page",
           "// `jade.py mail`) and SENDERS in jade/tools/mail.py. Do not edit by hand. The odds add up to 100 per",
           "// sender.", "",
           f"#define JADE_MAIL_CHAMPION_ODDS {CHAMPION_ODDS} // %, after the first title: shared by the champions met", "",
           "static const struct JadeMailSender sJadeMailSenders[JADE_MAIL_SENDER_COUNT] =", "{",
           *(f'    [{SENDER_CONST[s[0]]}] = {{COMPOUND_STRING("{s[2]}"), {s[4] or 0}, {s[5] or 0}}},' for s in SENDERS),
           "};", "",
           f"#define JADE_MAIL_GIFT_COUNT {len(d['gifts'])}", "",
           "static const struct JadeMailGift sJadeMailGifts[JADE_MAIL_GIFT_COUNT + 1] =", "{"]
    for g in sorted(d["gifts"], key=lambda g: SENDER_IDS.index(g["sender"])):
        msg = wrap_message(g["message"])
        out += ["    {", f"        .sender = {SENDER_CONST[g['sender']]},"]
        if msg:
            out.append(f'        .message = COMPOUND_STRING("{msg}"),')
        out += [f"        .item = {g['item']},", f"        .flag = {CONDITION_FLAG[g['from']] or 0},",
                f"        .amount = {g['amount']},", f"        .odds = {g['odds']},", f"        .slot = {g['slot']},",
                f"        .once = {'TRUE' if g['once'] else 'FALSE'},", "    },"]
    out += ["    {0} // so the array is never empty", "};", ""]
    return "\n".join(out)


def run(apply: bool) -> int:
    d, items = load(), load_items()
    errs = problems(d, items)
    for e in errs:
        print(f"error: {e}")
    if errs:
        return 1
    print(f"{len(d['gifts'])} gift(s)" + (", odds add up to 100 for each sender" if d["gifts"] else ": the list is empty, no deliveries"))
    for s in SENDERS:
        if not any(g["sender"] == s[0] for g in d["gifts"]):
            print(f"note: {s[1]} has no gifts, so never sends one")
    names = {i["c"]: i["n"] for i in items}
    for g in d["gifts"]:
        if g["note"].strip():
            print(f"note (not read by the game): {names[g['item']]} from {g['sender']}: {g['note'].strip()}")
    if apply:
        text = render(d)
        if OUT.exists() and OUT.read_text(encoding="utf-8") == text:
            print("nothing to change")
        else:
            OUT.write_text(text, encoding="utf-8", newline="\n")
            print(f"wrote {OUT.relative_to(ROOT)}\nnext: py jade/tools/jade.py build")
    return 0


# --- the page --------------------------------------------------------------------------------------------------

def make_handler(items, icons, lock):
    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *_):
            pass

        def send(self, code, body, ctype, cache="no-store"):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", cache)
            self.end_headers()
            self.wfile.write(body)

        def send_json(self, obj, code=200):
            self.send(code, json.dumps(obj).encode("utf-8"), "application/json")

        def do_GET(self):
            path = self.path.split("?")[0]
            if path in ("/", "/index.html"):
                self.send(200, PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path == "/api/data":
                with lock:
                    d = load()
                    self.send_json({"mail": d, "fileHash": file_hash(), "maxGifts": MAX_GIFTS,
                                    "championOdds": CHAMPION_ODDS,
                                    "senders": [{"id": s[0], "n": s[1], "champion": s[3].startswith("CHAMP"),
                                                 "before": s[4], "after": s[5], "met": s[6]} for s in SENDERS],
                                    "conditions": [{"id": c[0], "n": c[1]} for c in CONDITIONS],
                                    "items": [{k: i[k] for k in ("c", "n", "g", "max")} for i in items]})
            elif re.fullmatch(r"/icon/ITEM_\w+", path):
                with lock:
                    png = icons.get(path[6:])
                if png:
                    self.send(200, png, "image/png", "max-age=3600")
                else:
                    self.send(404, b"no icon", "text/plain")
            else:
                self.send(404, b"not found", "text/plain")

        def do_POST(self):
            if self.path != "/api/save":
                return self.send(404, b"not found", "text/plain")
            if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                return self.send(415, b"json only", "text/plain")
            try:
                d = clean(json.loads(self.rfile.read(int(self.headers.get("Content-Length", "0")))))
            except (ValueError, KeyError, TypeError):
                return self.send(400, b"bad body", "text/plain")
            with lock:
                # A page loaded before the file changed on disk can't save over it.
                if self.headers.get("X-Mail-Base") != file_hash():
                    return self.send_json({"conflict": True}, 409)
                if odds_problems(d["gifts"]):
                    return self.send(400, b"each sender's odds must add up to 100", "text/plain")
                MAIL.write_text(json.dumps(d, indent=1, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
                self.send_json({"fileHash": file_hash(), "problems": problems(d, items)})

    return Handler


def serve(port: int = 8773, open_browser: bool = True, file: str | None = None):
    global MAIL
    if file:
        MAIL = Path(file).resolve()
    items = load_items()
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(items, Icons(items), threading.Lock()))
    url = f"http://127.0.0.1:{port}/"
    print(f"Mail gifts at {url}  (saves to {MAIL}; Ctrl+C to stop)", flush=True)
    if open_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()

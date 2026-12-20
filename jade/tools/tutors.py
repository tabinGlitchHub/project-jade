"""Goal 15 TM and move tutor tool: a local web page to lay out the TM list and choose what the tutors teach.

`py jade/tools/jade.py tutor` serves jade/tools/tutor/index.html on 127.0.0.1:8769. The page has
  * a TM tab: 150 fixed slots (TM001..TM150). The first ones hold the game's TMs; the seven damaging HM moves and
    Natural Gift are placed too (decisions G17-a, G17-b). Moves are dragged or numbered into any slot,
  * up to three tutor tabs: the moves each teaches for money, with a Physical / Special / Status balance, and where it lives,
  * on top, a summary (damaging / status, types, and how many Pokémon can learn each move),
  * a suggested list (tutor moves in other games, from tools/learnset_helpers/porymoves_files) and every move.
A move that is already a TM here, or in another tutor's list, is left out of the lists so it can't be picked twice.
Choices are kept in jade/input/tutor.json:

    {"version": 2,
     "tms":    ["MOVE_FOCUS_PUNCH", null, ...],                       # exactly 150: slot i is TM(i+1), null = empty
     "tutors": [{"name": "...", "where": "RustboroCity_House1",
                 "moves": [{"move": "MOVE_IRON_HEAD", "price": 4000}]}]}  # at most 3

Nothing reads that file yet: the tutor NPCs, the 150-slot TM pocket and the step that writes them into the game come later (goal 15).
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
import movepools as mp

ROOT = av.ROOT
PAGE = Path(__file__).resolve().parent / "tutor" / "index.html"
TUTOR = ROOT / "jade" / "input" / "tutor.json"
PORYMOVES = ROOT / "tools" / "learnset_helpers" / "porymoves_files"
TMS_HMS = ROOT / "include" / "constants" / "tms_hms.h"
SERVER_VERSION = 2
NUM_TMS = 150
MAX_TUTORS = 3

GAME_NAMES = {
    "rgb": "Red/Green/Blue", "y": "Yellow", "gs": "Gold/Silver", "c": "Crystal", "rse": "Ruby/Sapphire/Emerald",
    "frlg": "FireRed/LeafGreen", "xd": "XD", "dp": "Diamond/Pearl", "pt": "Platinum", "hgss": "HeartGold/SoulSilver",
    "bw": "Black/White", "b2w2": "Black 2/White 2", "xy": "X/Y", "oras": "Omega Ruby/Alpha Sapphire",
    "sm": "Sun/Moon", "usum": "Ultra Sun/Ultra Moon", "lgpe": "Let's Go", "swsh": "Sword/Shield",
    "bdsp": "Brilliant Diamond/Shining Pearl", "la": "Legends: Arceus", "sv": "Scarlet/Violet", "za": "Legends: Z-A",
}

# Houses that could hold a tutor (checked in data/maps/<map>/map.json, 2026-12-15). Gym order in this game:
# 1 Rustboro, 2 Dewford, 3 Mauville, 4 Lavaridge, 5 Petalburg, 6 Fortree, 7 Mossdeep, 8 Sootopolis.
# "who" is what lives there now (object graphics); a tutor would replace or join them.
CANDIDATES = [
    {"map": "RustboroCity_House1", "town": "Rustboro City", "zone": "west", "gym": 1, "who": "Camper, Hiker",
     "note": "A Hiker already lives here: a rough, practical tutor. First town, so cheap early moves."},
    {"map": "PetalburgCity_House1", "town": "Petalburg City", "zone": "west", "gym": 1, "who": "Girl, Expert (m)",
     "note": "Reachable from the start, near Norman's gym."},
    {"map": "DewfordTown_House2", "town": "Dewford Town", "zone": "west", "gym": 2, "who": "Man, Boy",
     "note": "On the island, so a reason to sail there."},
    {"map": "VerdanturfTown_House", "town": "Verdanturf Town", "zone": "west", "gym": 3, "who": "two Women",
     "note": "Quiet town between Mauville and Rustboro."},
    {"map": "LavaridgeTown_House", "town": "Lavaridge Town", "zone": "middle", "gym": 4, "who": "Old Man, Zigzagoon, Ninja Boy",
     "note": "An old master next to the hot springs; mid game."},
    {"map": "FortreeCity_House3", "town": "Fortree City", "zone": "middle", "gym": 6, "who": "Maniac, School Kid",
     "note": "A Maniac fits odd and status moves."},
    {"map": "FortreeCity_House2", "town": "Fortree City", "zone": "middle", "gym": 6, "who": "Expert (f), Expert (m)",
     "note": "Two experts: a natural fit for special moves."},
    {"map": "MauvilleCity_House2", "town": "Mauville City", "zone": "middle", "gym": 3, "who": "Woman",
     "note": "Central crossroads; one NPC, easy to replace."},
    {"map": "MossdeepCity_House1", "town": "Mossdeep City", "zone": "east", "gym": 7, "who": "Black Belt, Woman",
     "note": "A Black Belt: the natural home for punches and other physical moves. Late."},
    {"map": "SootopolisCity_House1", "town": "Sootopolis City", "zone": "east", "gym": 8, "who": "Black Belt, Kecleon",
     "note": "A Black Belt who has stayed thirty years: very late game."},
    {"map": "LilycoveCity_House1", "town": "Lilycove City", "zone": "east", "gym": 6, "who": "Expert (m), Kecleon",
     "note": "A big city after gym 6; an Expert for special moves."},
    {"map": "PacifidlogTown_House2", "town": "Pacifidlog Town", "zone": "east", "gym": 6, "who": "Gentleman, 2 Azurill",
     "note": "Remote and quiet: a good place for a hard-to-reach tutor."},
]


# NPC gift slots. "move" is the suggestion (None = none yet); "decided" marks gifts the user already settled
# (G17-a, G17-b, G6-b). Every map name was checked in data/maps. Gifts come on top of what the NPC already gives.
GIFT_SLOTS = [
    # --- decided: the HMs' replacements and Natural Gift
    {"id": "cutter", "map": "RustboroCity_CuttersHouse", "town": "Rustboro City", "who": "the Cutter", "move": "MOVE_CUT", "decided": True,
     "note": "was HM Cut"},
    {"id": "rocksmash", "map": "MauvilleCity_House1", "town": "Mauville City", "who": "the Rock Smash man", "move": "MOVE_ROCK_SMASH", "decided": True,
     "note": "was HM Rock Smash"},
    {"id": "strength", "map": "RusturfTunnel", "town": "Rusturf Tunnel", "who": "the Strength giver", "move": "MOVE_STRENGTH", "decided": True,
     "note": "was HM Strength"},
    {"id": "surf", "map": "PetalburgCity_WallysHouse", "town": "Petalburg City", "who": "Wally's family", "move": "MOVE_SURF", "decided": True,
     "note": "was HM Surf"},
    {"id": "fly", "map": "Route119", "town": "Route 119", "who": "the Fly giver", "move": "MOVE_FLY", "decided": True,
     "note": "was HM Fly"},
    {"id": "dive", "map": "MossdeepCity_StevensHouse", "town": "Mossdeep City", "who": "Steven", "move": "MOVE_DIVE", "decided": True,
     "note": "was HM Dive"},
    {"id": "waterfall", "map": "SootopolisCity", "town": "Sootopolis City", "who": "the Waterfall giver", "move": "MOVE_WATERFALL", "decided": True,
     "note": "was HM Waterfall"},
    {"id": "hiker", "map": "GraniteCave_1F", "town": "Granite Cave", "who": "the Hiker (Flash's old gifter)", "move": "MOVE_NATURAL_GIFT", "decided": True,
     "note": "Flash is inherent now, so he gives Natural Gift"},
    # --- suggestions, one thematic reason each
    {"id": "briney", "map": "Route104_MrBrineysHouse", "town": "Route 104", "who": "Mr. Briney", "move": "MOVE_BRINE",
     "note": "a sailor, and Brine is salt water"},
    {"id": "glass", "map": "Route113_GlassWorkshop", "town": "Route 113", "who": "the glass maker", "move": "MOVE_SCORCHING_SANDS",
     "note": "glass is made from hot sand"},
    {"id": "tunneler", "map": "Route116_TunnelersRestHouse", "town": "Route 116", "who": "the Tunneler", "move": "MOVE_BULLDOZE",
     "note": "tunnellers move earth"},
    {"id": "berrymaster", "map": "Route123_BerryMastersHouse", "town": "Route 123", "who": "the Berry Master", "move": "MOVE_GRASSY_TERRAIN",
     "note": "a gardener's field"},
    {"id": "lotad", "map": "SootopolisCity_LotadAndSeedotHouse", "town": "Sootopolis City", "who": "the Lotad and Seedot kids", "move": "MOVE_MEGA_DRAIN",
     "note": "Grass and Water Pokémon draining each other"},
    {"id": "pyre", "map": "MtPyre_1F", "town": "Mt. Pyre", "who": "the old woman (Cleanse Tag)", "move": "MOVE_CURSE",
     "note": "she mourns the dead"},
    {"id": "herbshop", "map": "LavaridgeTown_HerbShop", "town": "Lavaridge Town", "who": "the herb shop elder (Charcoal)", "move": "MOVE_INCINERATE",
     "note": "he burns herbs for a living"},
    {"id": "winstrate", "map": "Route111_WinstrateFamilysHouse", "town": "Route 111", "who": "the Winstrates", "move": "MOVE_LOW_KICK",
     "note": "a family of fighters"},
    {"id": "space", "map": "MossdeepCity_SpaceCenter_1F", "town": "Mossdeep City", "who": "the Space Center scientist", "move": "MOVE_STORED_POWER",
     "note": "cosmic power"},
    {"id": "cozmo", "map": "FallarborTown_CozmosHouse", "town": "Fallarbor Town", "who": "Prof. Cozmo", "move": "MOVE_POWER_GEM",
     "note": "he studies meteorites"},
    {"id": "school", "map": "RustboroCity_PokemonSchool", "town": "Rustboro City", "who": "the teacher (Quick Claw)", "move": "MOVE_FURY_CUTTER",
     "note": "a lesson in claws"},
    {"id": "devon", "map": "RustboroCity_DevonCorp_3F", "town": "Rustboro City", "who": "Devon Corp.", "move": "MOVE_FLASH_CANNON",
     "note": "an industrial steel beam"},
    {"id": "lanette", "map": "Route114_LanettesHouse", "town": "Route 114", "who": "Lanette", "move": "MOVE_VOLT_SWITCH",
     "note": "she runs the PC system"},
    {"id": "bikeshop", "map": "MauvilleCity_BikeShop", "town": "Mauville City", "who": "the bike shop owner", "move": "MOVE_U_TURN",
     "note": "turning on a bike"},
    {"id": "fanclub", "map": "SlateportCity_PokemonFanClub", "town": "Slateport City", "who": "the Fan Club chairman", "move": "MOVE_BABY_DOLL_EYES",
     "note": "he loves how cute Pokémon are"},
    {"id": "mental", "map": "FortreeCity_House4", "town": "Fortree City", "who": "the woman (Mental Herb)", "move": "MOVE_AMNESIA",
     "note": "mental herbs clear the mind"},
    {"id": "trick4", "map": "Route110_TrickHouseEntrance", "town": "Route 110", "who": "the Trick Master, after puzzle 4", "move": "MOVE_PAYBACK",
     "note": "a trick that pays back"},
    {"id": "trick6", "map": "Route110_TrickHouseEntrance", "town": "Route 110", "who": "the Trick Master, after puzzle 6", "move": "MOVE_FLING",
     "note": "he throws things around"},
    {"id": "trick8", "map": "Route110_TrickHouseEntrance", "town": "Route 110", "who": "the Trick Master, after puzzle 8", "move": "MOVE_NASTY_PLOT",
     "note": "the final scheme"},
    {"id": "soda", "map": "Route109_SeashoreHouse", "town": "Route 109", "who": "the seashore house (Soda Pop)", "move": "MOVE_CHILLING_WATER",
     "note": "a cold drink"},
    {"id": "fisher", "map": "MossdeepCity_House3", "town": "Mossdeep City", "who": "the fisherman (Super Rod)", "move": "MOVE_LIQUIDATION",
     "note": "a fisherman's water cutter"},
]


def find_sources() -> dict[str, list[dict]]:
    """TM move -> where the game already hands out ITEM_TM_<MOVE>: item balls (map.json objects), NPC gifts (scripts),
    shops, and the user's placements. Reads data/maps, data/scripts and jade/input/placements.json."""
    out: dict[str, list[dict]] = {}
    pat = re.compile(r"\bITEM_TM_([A-Z0-9_]+)")

    def add(move: str, kind: str, where: str):
        out.setdefault("MOVE_" + move, []).append({"kind": kind, "where": where})

    for f in sorted((ROOT / "data" / "maps").glob("*/map.json")):
        if "Frlg" in f.parent.name:
            continue
        for m in pat.finditer(av._read(f)):
            add(m.group(1), "ball", f.parent.name)
    for f in sorted((ROOT / "data" / "maps").glob("*/scripts.inc")) + sorted((ROOT / "data" / "scripts").glob("*.inc")):
        if "Frlg" in str(f) or "frlg" in f.name or f.name == "debug.inc":
            continue
        where = f.parent.name if f.parent.name != "scripts" else f.name
        for line in av._read(f).splitlines():
            m = pat.search(line)
            if not m or line.lstrip().startswith("@"):
                continue
            kind = "shop" if ".2byte" in line else "gift"
            add(m.group(1), kind, where)
    pl = ROOT / "jade" / "input" / "placements.json"
    if pl.exists():
        for it in json.loads(pl.read_text(encoding="utf-8")).get("items", []):
            m = pat.fullmatch(it.get("item", ""))
            if m:
                add(m.group(1), "placed", it.get("map", ""))
    return out


def tm_defaults() -> tuple[list[str | None], list[int | None]]:
    """The game's TM list as the page starts: the 54 current TMs, the HMs' damaging moves in the next slots,
    then Natural Gift at TM026 (G17-b, tentative) with Earthquake moved to the next free slot.
    Returns (moves, vanilla TM number or None) per slot."""
    text = av._read(TMS_HMS)
    tm_block = text[text.index("FOREACH_TM(F)"):text.index("FOREACH_HM(F)")]
    hm_block = text[text.index("FOREACH_HM(F)"):text.index("FOREACH_TMHM(F)")]
    tms = [f"MOVE_{m}" for m in re.findall(r"\bF\((\w+)\)", tm_block)]
    hms = [f"MOVE_{m}" for m in re.findall(r"\bF\((\w+)\)", hm_block)]
    slots: list[str | None] = [None] * NUM_TMS
    was: list[int | None] = [None] * NUM_TMS
    for i, m in enumerate(tms):
        slots[i] = m
        was[i] = i + 1
    nxt = len(tms)
    for m in hms:
        if m == "MOVE_FLASH":      # no damage: inherent only (G17-b)
            continue
        slots[nxt] = m
        nxt += 1
    if "MOVE_EARTHQUAKE" in slots and slots[25] == "MOVE_EARTHQUAKE":
        slots[25] = "MOVE_NATURAL_GIFT"
        was[25] = None
        slots[nxt] = "MOVE_EARTHQUAKE"
        was[nxt] = 26
    return slots, was


def default_choice() -> dict:
    slots, _ = tm_defaults()
    return {"version": 2, "tms": slots, "tutors": [{"name": f"Tutor {i + 1}", "where": "", "moves": []} for i in range(MAX_TUTORS)],
            "gifts": default_gifts(), "isDefault": True}


def default_gifts() -> dict[str, str | None]:
    return {g["id"]: g["move"] for g in GIFT_SLOTS}


def load_choice(path: Path | None = None) -> dict:
    path = path or TUTOR
    if not path.exists():
        return default_choice()
    d = json.loads(path.read_text(encoding="utf-8"))
    if d.get("version") != 2:
        return default_choice()
    d["tms"] = (list(d.get("tms", [])) + [None] * NUM_TMS)[:NUM_TMS]
    tutors = d.get("tutors", [])[:MAX_TUTORS]
    while len(tutors) < MAX_TUTORS:
        tutors.append({"name": f"Tutor {len(tutors) + 1}", "where": "", "moves": []})
    d["tutors"] = tutors
    # A file saved before the Gifts tab existed has no "gifts": start from the suggestions.
    d["giftsAreSuggestions"] = "gifts" not in d
    gifts = default_gifts()
    gifts.update({k: v for k, v in (d.get("gifts") or {}).items() if k in gifts})
    d["gifts"] = gifts
    return d


def file_hash() -> str:
    return hashlib.sha1(TUTOR.read_bytes() if TUTOR.exists() else b"").hexdigest()[:16]


def tutor_games() -> dict[str, list[str]]:
    """move -> games (file stems) where some Pokémon learns it from a tutor."""
    out: dict[str, set[str]] = {}
    for f in sorted(PORYMOVES.glob("*.json")):
        for by_method in json.loads(f.read_text(encoding="utf-8")).values():
            for mv in by_method.get("TutorMoves", []):
                out.setdefault(mv, set()).add(f.stem)
    return {m: sorted(g) for m, g in out.items()}


def page_data() -> dict:
    base = mp.page_data()
    games = tutor_games()
    pool = []
    can: dict[str, list[int]] = {}
    have: dict[str, set[int]] = {}
    for i, s in enumerate(base["species"]):
        pool.append({"n": s["name"], "form": s["form"]})
        here = {mv for _lv, mv in s["levelUp"]} | set(s["teachable"]) | set(s["egg"])
        for mv in here | set(s["learnable"]):
            can.setdefault(mv, []).append(i)
        for mv in here:
            have.setdefault(mv, set()).add(i)
    teach_here = set(base["teachMoves"])
    moves = []
    for m in base["moves"]:
        c = m["c"]
        e = dict(m)
        e["can"] = can.get(c, [])
        e["have"] = sorted(have.get(c, set()))
        e["games"] = games.get(c, [])
        e["tm"] = c in teach_here
        moves.append(e)
    text = av._read(TMS_HMS)
    vanilla = {f"MOVE_{m}": i + 1 for i, m in enumerate(
        re.findall(r"\bF\((\w+)\)", text[text.index("FOREACH_TM(F)"):text.index("FOREACH_HM(F)")]))}
    return {"serverVersion": SERVER_VERSION, "moves": moves, "species": pool, "games": GAME_NAMES,
            "candidates": CANDIDATES, "vanillaTm": vanilla, "numTms": NUM_TMS, "maxTutors": MAX_TUTORS,
            "giftSlots": GIFT_SLOTS, "sources": find_sources()}


class State:
    def __init__(self):
        self.lock = threading.Lock()
        self.data = page_data()


def clean(body: dict, known: set[str]) -> dict | None:
    tms = body.get("tms")
    tutors = body.get("tutors")
    if not isinstance(tms, list) or len(tms) != NUM_TMS or not isinstance(tutors, list) or len(tutors) > MAX_TUTORS:
        return None
    tms = [m if isinstance(m, str) and m in known else None for m in tms]
    seen: set[str] = {m for m in tms if m}
    out_t = []
    for t in tutors:
        mv = []
        for e in t.get("moves", []):
            c, price = e.get("move"), e.get("price")
            if c in known and c not in seen and isinstance(price, int) and 0 <= price <= 999999:
                seen.add(c)
                mv.append({"move": c, "price": price})
        out_t.append({"name": str(t.get("name", ""))[:24], "where": str(t.get("where", ""))[:60], "moves": mv})
    in_list = {m for m in tms if m}
    gifts = {}
    for g in GIFT_SLOTS:
        v = (body.get("gifts") or {}).get(g["id"], g["move"])
        gifts[g["id"]] = v if isinstance(v, str) and v in in_list else None   # a gift is one of the 150 TMs
    return {"version": 2, "tms": tms, "tutors": out_t, "gifts": gifts}


def dump(d: dict) -> str:
    lines = ['{', '  "version": 2,', '  "tms": [']
    lines.append(",\n".join("    " + (json.dumps(m) if m else "null") for m in d["tms"]))
    lines.append("  ],")
    lines.append('  "tutors": [')
    parts = []
    for t in d["tutors"]:
        mv = ",\n".join(f'        {{"move": "{e["move"]}", "price": {e["price"]}}}' for e in t["moves"])
        parts.append('    {\n      "name": %s,\n      "where": %s,\n      "moves": [%s]\n    }'
                     % (json.dumps(t["name"]), json.dumps(t["where"]), ("\n" + mv + "\n      ") if mv else ""))
    lines.append(",\n".join(parts))
    lines.append("  ],")
    lines.append('  "gifts": {')
    lines.append(",\n".join(f'    {json.dumps(k)}: {json.dumps(v)}' for k, v in d.get("gifts", {}).items()))
    lines.append("  }")
    lines.append("}")
    return "\n".join(lines) + "\n"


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

        def send_json(self, obj):
            self.send(200, json.dumps(obj).encode("utf-8"), "application/json")

        def do_GET(self):
            path = self.path.split("?")[0]
            if path in ("/", "/index.html"):
                self.send(200, PAGE.read_bytes(), "text/html; charset=utf-8")
            elif path == "/api/data":
                with state.lock:
                    self.send_json({**state.data, "choice": load_choice(), "fileHash": file_hash()})
            else:
                self.send(404, b"not found", "text/plain")

        def do_POST(self):
            if self.path != "/api/save":
                self.send(404, b"not found", "text/plain")
                return
            if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
                self.send(415, b"json only", "text/plain")
                return
            length = int(self.headers.get("Content-Length", "0"))
            body = json.loads(self.rfile.read(length) or b"{}")
            d = clean(body if isinstance(body, dict) else {}, {m["c"] for m in state.data["moves"]})
            if d is None:
                self.send(400, b"bad body", "text/plain")
                return
            with state.lock:
                # A page loaded before the file changed on disk (by hand, by Claude, another tab) can't save.
                if self.headers.get("X-Tutor-Base") != file_hash():
                    self.send(409, json.dumps({"conflict": True}).encode(), "application/json")
                    return
                TUTOR.parent.mkdir(parents=True, exist_ok=True)
                TUTOR.write_text(dump(d), encoding="utf-8", newline="\n")
                self.send_json({"fileHash": file_hash()})

    return Handler


def serve(port: int = 8769, open_browser: bool = True, file: str | None = None):
    global TUTOR
    if file:
        TUTOR = Path(file).resolve()
    print("Loading game data...")
    state = State()
    server = ThreadingHTTPServer(("127.0.0.1", port), make_handler(state))
    url = f"http://127.0.0.1:{port}/"
    print(f"Tutor tool at {url}  (saves to {TUTOR}; Ctrl+C to stop)", flush=True)
    if open_browser:
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()

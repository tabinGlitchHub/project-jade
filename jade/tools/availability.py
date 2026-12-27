"""Goal 3: which species of the pool the Emerald game lets the player obtain, and how.

Used by `jade.py avail`. Reads the built game data (jade/data/gamedata.json: species, evolutions, egg
groups, held items) and the source data (maps, scripts, encounter tables, trades, shops) and works out:

- the direct sources: wild tables, gifts and statics, eggs given, in-game trades, starters, the roamer,
  Feebas's tiles;
- which items can be had (item balls, hidden items, shops, script gifts, the Frontier exchange, the
  lottery, Pickup, wild held items with Thief/Covet);
- everything reachable from those by evolution (with each method's item, move, map and trade needs)
  and by breeding (Day Care, incense babies, Ditto for genderless and male-only species).

Only Emerald maps count: the FireRed/LeafGreen maps (`_Frlg`) are in the source but no warp leads there,
and an island reached by ticket counts only once a game script (not a Mystery Gift one) sets its ferry flag
(ISLAND_SHIP_FLAGS; decision G3-i gives the tickets from post-game NPCs).
"""

from __future__ import annotations

import json
import re
import subprocess
from functools import lru_cache
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAPS = ROOT / "data" / "maps"
SCRIPTS = ROOT / "data" / "scripts"

# Reached only with Mystery Gift tickets (Eon, Aurora, Mystic, Old Sea Map).
VANILLA_TAG = "expansion/1.18.0"
EVENT_ONLY_MAPS = ("BirthIsland_", "FarawayIsland_", "NavelRock_", "SouthernIsland_")
ISLAND_SHIP_FLAGS = {"BirthIsland_": "FLAG_ENABLE_SHIP_BIRTH_ISLAND", "FarawayIsland_": "FLAG_ENABLE_SHIP_FARAWAY_ISLAND",
                     "NavelRock_": "FLAG_ENABLE_SHIP_NAVEL_ROCK", "SouthernIsland_": "FLAG_ENABLE_SHIP_SOUTHERN_ISLAND"}
# Altering Cave's other tables need Mystery Gift events; set 1 (Zubat) is the normal one.
EVENT_ONLY_TABLES = {f"gAlteringCave{i}" for i in range(2, 10)}
# Scripts that never run in a normal Emerald game.
# jade_statics.inc: generated from the placements, counted from them. jade_rogue.inc: the rogue Zorua (G10-a); its
# chase battles can't be caught in, and the catch at Victory Road (part 2) isn't built yet.
SKIP_SCRIPTS = ("debug.inc", "jade_statics.inc", "jade_rogue.inc")
SKIP_SCRIPT_PREFIXES = ("gift_",)

METHOD_LABEL = {"land_mons": "grass", "water_mons": "surf", "rock_smash_mons": "Rock Smash",
                "fishing_mons": "fishing", "hidden_mons": "hidden"}

TIME_NAMES = {0: "morning", 1: "day", 2: "evening", 3: "night"}
# Time-of-day encounter tables (G3-e): "<base label>_Day" etc. The plain table is morning, and the fallback for
# every time without a table of its own (OW_TIME_OF_DAY_FALLBACK).
TABLE_TIMES = ("day", "evening", "night")


def table_time(base_label: str) -> str | None:
    """None for a plain (morning/fallback) table, else "day", "evening" or "night"."""
    return next((t for t in TABLE_TIMES if base_label.endswith("_" + t.title())), None)
REGIONS = ["none", "Kanto", "Johto", "Hoenn", "Sinnoh", "Unova", "Kalos", "Alola", "Galar", "Hisui", "Paldea"]
REGION_HOENN = 3  # include/constants/regions.h; GetCurrentRegion() on every Emerald map


def _read(p: Path) -> str:
    return p.read_text(encoding="utf-8", errors="replace")


def islands_opened() -> set[str]:
    """Ticket islands (EVENT_ONLY_MAPS prefixes) whose ferry flag some game script sets: the Mystery Gift
    scripts (gift_*.inc), debug.inc and cable_club.inc (the Eon Ticket by record mixing) don't count, since a
    single-player game never runs them."""
    text = "\n".join(_read(p) for p in [*SCRIPTS.glob("*.inc"), *MAPS.glob("*/scripts.inc")]
                     if p.name not in ("debug.inc", "cable_club.inc") and not p.name.startswith(SKIP_SCRIPT_PREFIXES))
    return {pre for pre, flag in ISLAND_SHIP_FLAGS.items() if re.search(rf"\bsetflag\s+{flag}\b", text)}


class World:
    def __init__(self, gd_path: Path, open_islands: bool | None = None):
        """open_islands: True counts every ticket island as reachable (the placer lets you place there);
        None (default) counts those whose ferry flag a game script sets."""
        self.open_islands = open_islands
        self.islands_open = set(EVENT_ONLY_MAPS) if open_islands else islands_opened()
        raw = json.loads(gd_path.read_text(encoding="utf-8"))
        self.species = {s["const"]: s for s in raw["species"]}
        self.items = {i["id"]: i for i in raw["items"]}
        self.item_name = {i["const"]: i["name"] for i in raw["items"]}
        self.moves = {m["id"]: m for m in raw["moves"]}
        self.types = {t["id"]: t for t in raw["types"]}
        self._load_maps()
        self.mapsecs = [s["id"] for s in json.loads(
            _read(ROOT / "src" / "data" / "region_map" / "region_map_sections.json"))["map_sections"]]

    # ---- maps
    def _load_maps(self):
        mg = json.loads(_read(MAPS / "map_groups.json"))
        self.map_by_num: dict[int, dict] = {}
        self.map_by_id: dict[str, dict] = {}
        for gi, group in enumerate(mg["group_order"]):
            for ni, folder in enumerate(mg[group]):
                j = json.loads(_read(MAPS / folder / "map.json"))
                info = {"folder": folder, "id": j["id"], "name": j.get("name", folder), "json": j,
                        "reachable": "_Frlg" not in folder and (not folder.startswith(EVENT_ONLY_MAPS) or folder.startswith(tuple(self.islands_open)))}
                self.map_by_num[(gi << 8) | ni] = info
                self.map_by_id[j["id"]] = info

    def reachable_maps(self):
        return [m for m in self.map_by_id.values() if m["reachable"]]

    def const_by_name(self) -> dict[str, str]:
        if not hasattr(self, "_const_by_name"):
            self._const_by_name = {}
            for c in self.species:  # the first species of a name is the base form (Swampert, not Mega Swampert)
                self._const_by_name.setdefault(self.sname(c), c)
        return self._const_by_name

    def map_label(self, map_id: str) -> str:
        label = map_id.removeprefix("MAP_").replace("_", " ").title()
        return re.sub(r"([A-Za-z])(\d)", r"\1 \2", label)

    def item(self, item_id: int) -> str:
        it = self.items.get(item_id)
        return it["const"] if it else f"ITEM_{item_id}"

    def iname(self, const: str) -> str:
        return self.item_name.get(const) or const.removeprefix("ITEM_").replace("_", " ").title()

    def sname(self, const: str) -> str:
        sp = self.species.get(const)
        return sp["name"] if sp else const.removeprefix("SPECIES_").title()


MEGA_ITEM = re.compile(r"FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM,\s*(SPECIES_\w+),\s*(ITEM_\w+)")


@lru_cache(maxsize=1)
def mega_stone_species() -> dict[str, list[tuple[str, str]]]:
    """Each Mega Stone -> [(base species, Mega species)] from src/data/pokemon/form_change_tables.h (Theta chapter's
    Mega shards: the placer lists them, placements apply holds them back until the chapter is done)."""
    out: dict[str, list[tuple[str, str]]] = {}
    for mega, item in MEGA_ITEM.findall(_read(ROOT / "src" / "data" / "pokemon" / "form_change_tables.h")):
        base = re.sub(r"_MEGA(_[XYZ])?$", "", mega)
        if (base, mega) not in out.setdefault(item, []):
            out[item].append((base, mega))
    return out


# ------------------------------------------------------------------ direct sources
@lru_cache(maxsize=1)
def vanilla_wild_json() -> str:
    """src/data/wild_encounters.json as the expansion ships it (git tag VANILLA_TAG). Since goal 3's apply step
    the file in the tree is vanilla plus jade/input/placements.json, so the tools start from this one and lay the
    placements on top (placements_apply.py)."""
    return subprocess.run(["git", "show", f"{VANILLA_TAG}:src/data/wild_encounters.json"], cwd=ROOT,
                          capture_output=True, check=True).stdout.decode("utf-8")


def encounter_group() -> dict:
    """The vanilla Emerald wild encounter group (fields and per-map tables); apply_placements adds the changes."""
    enc = json.loads(vanilla_wild_json())
    return next(g for g in enc["wild_encounter_groups"] if g["label"] == "gWildMonHeaders")


def apply_placements(group: dict, placements: dict | None) -> list[dict]:
    """The group's encounter entries with the placement tool's wild changes on top (jade/input/placements.json).

    placements["wild"][map][method] = {"encounter_rate": n, "slots": {"<index>": {species, min_level, max_level}}}
    changes the plain (morning/fallback) table; placements["wild_times"][time][map][method] the same for a
    "day", "evening" or "night" table. A table that doesn't exist yet is created: as a copy of the plain table
    when its change says "copyOf": "morning", else empty (unassigned slots have species None).
    """
    entries = [json.loads(json.dumps(e)) for e in group["encounters"]]
    sizes = {f["type"]: len(f["encounter_rates"]) for f in group["fields"]}
    by_key = {(e.get("map"), table_time(e["base_label"])): e for e in entries}
    changes = [(None, (placements or {}).get("wild", {}))]
    changes += [(t, (placements or {}).get("wild_times", {}).get(t, {})) for t in TABLE_TIMES]
    for time, wild in changes:
        for map_id, methods in wild.items():
            apply_map_change(entries, by_key, sizes, map_id, time, methods)
    return entries


def apply_map_change(entries: list, by_key: dict, sizes: dict, map_id: str, time: str | None, methods: dict):
    e = by_key.get((map_id, time))
    if e is None:
        plain = by_key.get((map_id, None))
        label = plain["base_label"] if plain else "g" + map_id.removeprefix("MAP_").title().replace("_", "")
        e = {"map": map_id, "base_label": label + (f"_{time.title()}" if time else ""), "new": True}
        entries.append(e)
        by_key[(map_id, time)] = e
    for method, change in methods.items():
        if method not in sizes:
            continue
        tbl = e.get(method)
        plain = by_key.get((map_id, None), {}).get(method)
        if tbl is None and change.get("copyOf") == "morning" and plain:
            # A day/evening/night table that starts as a copy of the (already changed) plain table.
            tbl = e[method] = json.loads(json.dumps(plain))
            tbl["new"] = True
            tbl["encounter_rate"] = change.get("encounter_rate", plain["encounter_rate"])
        elif tbl is None:
            tbl = e[method] = {"encounter_rate": change.get("encounter_rate", 20), "new": True,
                               "mons": [{"species": None, "min_level": 5, "max_level": 5}
                                        for _ in range(sizes[method])]}
        for idx, mon in change.get("slots", {}).items():
            i = int(idx)
            if 0 <= i < len(tbl["mons"]) and mon.get("species"):
                tbl["mons"][i] = {"species": mon["species"], "min_level": int(mon["min_level"]),
                                  "max_level": int(mon["max_level"])}


def wild_sources(w: World, placements: dict | None = None) -> dict[str, list[str]]:
    out: dict[str, list[str]] = defaultdict(list)
    group = encounter_group()
    fields = group["fields"]
    seasons = (placements or {}).get("wild_seasons") or {}  # G27-g: {season: {map: {method: {from: to}}}}
    for e in apply_placements(group, placements):
        m = w.map_by_id.get(e.get("map", ""))
        if not m or not m["reachable"] or e["base_label"] in EVENT_ONLY_TABLES:
            continue
        for f in fields:
            tbl = e.get(f["type"])
            if not tbl:
                continue
            rates = f["encounter_rates"]
            parts = f.get("groups") or {f["type"]: list(range(len(rates)))}
            for method, slots in parts.items():
                agg: dict[str, list] = {}
                for i in slots:
                    if i >= len(tbl["mons"]):
                        continue
                    mon = tbl["mons"][i]
                    if not mon["species"]:
                        continue
                    row = agg.setdefault(mon["species"], [0, mon["min_level"], mon["max_level"]])
                    row[0] += rates[i]
                    row[1] = min(row[1], mon["min_level"])
                    row[2] = max(row[2], mon["max_level"])
                label = METHOD_LABEL.get(method, method.replace("_", " "))
                if table_time(e["base_label"]):
                    label = table_time(e["base_label"]) + " " + label
                where = w.map_label(e["map"])
                if e["map"] == "MAP_ROUTE130" and label.startswith("grass"):
                    where = "Mirage Island (Route 130, appears on some days)"
                for sp, (pct, lo, hi) in agg.items():
                    out[sp].append(f"{where} ({label} {pct}%, Lv{lo}-{hi})")
                    for season, maps in seasons.items():
                        to = maps.get(e["map"], {}).get(f["type"], {}).get(sp)
                        if to and to != sp:
                            out[to].append(f"{where} ({season} only: {label} {pct}%, Lv{lo}-{hi})")
    out["SPECIES_FEEBAS"].append("Route 119 (fishing on 6 hidden tiles, Lv20-25)")
    outbreaks = _read(ROOT / "src" / "mass_outbreak.c")
    for sp, lv, where in re.findall(r"\.species\s*=\s*(SPECIES_\w+).*?\.level\s*=\s*(\d+).*?\.location\s*=\s*(MAP_\w+)",
                                    outbreaks, re.S):
        out[sp].append(f"{w.map_label(where)} (mass outbreak after a TV report, Lv{lv})")
    return out


def script_files(w: World):
    for m in w.reachable_maps():
        p = MAPS / m["folder"] / "scripts.inc"
        if p.exists():
            yield m, p
    for p in sorted(SCRIPTS.glob("*.inc")):
        if p.name in SKIP_SCRIPTS or p.name.startswith(SKIP_SCRIPT_PREFIXES) or "frlg" in p.name.lower():
            continue
        yield None, p


GIFT_PAT = re.compile(r"^\s*(givemon|giveegg|setwildbattle|seteventmon)\s+(SPECIES_\w+)(?:\s*,\s*(\d+))?", re.M)


def gift_sources(w: World, placements: dict | None = None) -> dict[str, list[str]]:
    out: dict[str, list[str]] = defaultdict(list)
    kind = {"givemon": "gift", "giveegg": "egg gift", "setwildbattle": "static battle",
            "seteventmon": "static battle"}
    for m, p in script_files(w):
        where = w.map_label(m["id"]) if m else f"script {p.stem}"
        for cmd, sp, lv in GIFT_PAT.findall(_read(p)):
            sp = re.sub(r"_NORMAL$", "", sp) if sp not in w.species else sp
            out[sp].append(f"{where} ({kind[cmd]}{', Lv' + lv if lv else ''})")
    for sp in ("SPECIES_TREECKO", "SPECIES_TORCHIC", "SPECIES_MUDKIP"):
        out[sp].append("starter (Route 101)")
    for sp in ("SPECIES_LATIAS", "SPECIES_LATIOS"):
        out[sp].append("roams Hoenn after the Elite Four (one of the two per game, by the TV answer)")
    used_trades: dict[str, str] = {}  # trades that a reachable map's script offers -> where
    for m, p in script_files(w):
        for t in re.findall(r"INGAME_TRADE_[A-Z_]+", _read(p)):
            used_trades.setdefault(t, w.map_label(m["id"]) if m else p.stem)
    trade = _read(ROOT / "src" / "data" / "trade.h")
    for name, block in re.findall(r"\[(INGAME_TRADE_\w+)\]\s*=(.*?)(?=\[INGAME_TRADE_|\Z)", trade, re.S):
        give = re.search(r"\.species\s*=\s*(SPECIES_\w+)", block)
        want = re.search(r"\.requestedSpecies\s*=\s*(SPECIES_\w+)", block)
        if give and want and name in used_trades:
            out[give.group(1)].append(f"{used_trades[name]} (in-game trade for {w.sname(want.group(1))})")
    kinds = {"static": "static battle (planned)", "gift": "gift (planned)", "egg": "egg gift (planned)"}
    for st in (placements or {}).get("static", []):
        m = w.map_by_id.get(st.get("map", ""))
        if m and m["reachable"] and st.get("species"):
            out[st["species"]].append(f"{w.map_label(m['id'])} ({kinds.get(st.get('kind'), 'static battle (planned)')}"
                                      f", Lv{st.get('level', '?')})")
    return out


# ------------------------------------------------------------------ items
ITEM_CMD = re.compile(r"^\s*(?:giveitem|finditem|additem)\s+(ITEM_\w+)", re.M)
JADE_GIFT = re.compile(r"^\s*jade_gift\s+(\w+)\s*,\s*\w+\s*,\s*(ITEM_\w+)", re.M)


def item_sources(w: World, wild: dict[str, list[str]], placements: dict | None = None) -> dict[str, list[str]]:
    out: dict[str, list[str]] = defaultdict(list)
    for m in w.reachable_maps():
        where = w.map_label(m["id"])
        for o in m["json"].get("object_events", []):
            item = o.get("trainer_sight_or_berry_tree_id", "")
            if str(o.get("local_id", "")).startswith("LOCALID_JADE_ITEM_"):
                continue  # written by placements apply: counted from placements below
            if o.get("script") == "Common_EventScript_FindItem" and item.startswith("ITEM_"):
                out[item].append(f"{where} (item ball)")
        for b in m["json"].get("bg_events", []):
            if b.get("type") == "hidden_item" and not str(b.get("flag", "")).startswith("FLAG_JADE_ITEM_"):
                out[b["item"]].append(f"{where} (hidden)")
    for it in (placements or {}).get("items", []):  # G3-i: placed in the placer
        m = w.map_by_id.get(it.get("map"))
        if m and m["reachable"] and it.get("item"):
            out[it["item"]].append(f"{w.map_label(m['id'])} ({'hidden' if it.get('kind') == 'hidden' else 'item ball'}, placed)")
    for m, p in script_files(w):
        text = _read(p)
        where = w.map_label(m["id"]) if m else f"script {p.stem}"
        for item in ITEM_CMD.findall(text):
            out[item].append(f"{where} (given)")
        for label, item in JADE_GIFT.findall(text):  # G3-j: data/scripts/jade_gifts.inc
            camel = "".join(part.title() for part in item.removeprefix("ITEM_").split("_"))
            who = label.removeprefix("JadeGifts_EventScript_").removesuffix(camel)
            out[item].append(f"{re.sub(r'(?<=[a-z])(?=[A-Z])', ' ', who)} (gift)")
        for label in re.findall(r"^\s*pokemart\s+(\w+)", text, re.M):
            body = re.search(rf"^{label}:\s*\n(.*?)pokemartlistend", text, re.M | re.S)
            if body:
                for item in re.findall(r"\.2byte\s+(ITEM_\w+)", body.group(1)):
                    out[item].append(f"{where} (shop)")

    def table(path: Path, array: str, label: str):
        text = _read(path)
        body = re.search(rf"{array}\[\]\s*=\s*\{{(.*?)\}};", text, re.S)
        for item in re.findall(r"(ITEM_\w+)", body.group(1) if body else ""):
            if item not in ("ITEM_NONE", "ITEM_LIST_END"):
                out[item].append(label)

    table(ROOT / "src" / "battle_script_commands.c", "sPickupTable", "Pickup")
    table(ROOT / "src" / "lottery_corner.c", "sLotteryPrizes", "Lilycove lottery")
    exch = ROOT / "src" / "data" / "battle_frontier" / "battle_frontier_exchange_corner.h"
    for arr in ("sFrontierExchangeCorner_Vitamins", "sFrontierExchangeCorner_HoldItems"):
        table(exch, arr, "Battle Frontier exchange (BP)")
    for sp in wild:
        s = w.species.get(sp)
        for item_id in (s or {}).get("heldItems", []):
            if item_id:
                out[w.item(item_id)].append(f"held by wild {w.sname(sp)} (Thief/Covet)")
    return out


# ------------------------------------------------------------------ evolution and breeding
def describe_and_check(w: World, sp: dict, evo: dict, items: set[str]) -> tuple[bool, str, list[str]]:
    """(possible, how, missing) for one evolution entry."""
    method, param = evo["method"], evo["param"]
    missing: list[str] = []
    parts: list[str] = []
    if method in ("EVO_LEVEL", "EVO_LEVEL_BATTLE_ONLY"):
        parts.append(f"Lv{param}" if param else "level up")
    elif method == "EVO_BATTLE_END":
        parts.append("after a battle")
    elif method == "EVO_ITEM":
        it = w.item(param)
        parts.append(w.iname(it))
        if it not in items:
            missing.append(f"item {w.iname(it)}")
    elif method == "EVO_SPLIT_FROM_EVO":
        parts.append(f"when {w.sname(sp['const'])} evolves, with a free party slot and a Poké Ball")
    elif method == "EVO_TRADE":
        parts.append("trade")
        missing.append("a trade (no trading partner in a single game)")
    else:
        parts.append(method)
        missing.append(f"{method} (no trigger in Hoenn)")
    for cond, a1, a2, _a3 in evo["conditions"]:
        if cond == "IF_HOLD_ITEM":
            it = w.item(a1)
            parts.append(f"holding {w.iname(it)}")
            if it not in items:
                missing.append(f"item {w.iname(it)}")
        elif cond == "IF_MIN_FRIENDSHIP":
            parts.append("high friendship")
        elif cond in ("IF_TIME", "IF_NOT_TIME"):
            parts.append(("not " if cond == "IF_NOT_TIME" else "") + TIME_NAMES.get(a1, str(a1)))
        elif cond == "IF_KNOWS_MOVE":
            mv = w.moves.get(a1, {})
            parts.append(f"knows {mv.get('name', a1)}")
            learn = {m for _lv, m in sp["levelUp"]} | set(sp["teachable"]) | set(sp["eggMoves"])
            if a1 not in learn:
                missing.append(f"move {mv.get('name', a1)} (not learnable)")
        elif cond == "IF_KNOWS_MOVE_TYPE":
            parts.append(f"knows a {w.types.get(a1, {}).get('name', a1)} move")
        elif cond == "IF_USED_MOVE_X_TIMES":
            parts.append(f"used {w.moves.get(a1, {}).get('name', a1)} {a2} times")
        elif cond == "IF_IN_MAP":
            m = w.map_by_num.get(a1)
            parts.append(f"in {m['name'] if m else a1}")
            if not m or not m["reachable"]:
                missing.append(f"map {m['folder'] if m else a1} (not in Emerald)")
        elif cond == "IF_IN_MAPSEC":
            sec = w.mapsecs[a1] if a1 < len(w.mapsecs) else str(a1)
            parts.append(f"in {sec}")
        elif cond == "IF_TRADE_PARTNER_SPECIES":
            missing.append("a trade")
        elif cond in ("IF_ATK_GT_DEF", "IF_ATK_LT_DEF", "IF_ATK_EQ_DEF"):
            parts.append({"IF_ATK_GT_DEF": "Atk > Def", "IF_ATK_LT_DEF": "Atk < Def", "IF_ATK_EQ_DEF": "Atk = Def"}[cond])
        elif cond == "IF_MIN_BEAUTY":
            parts.append("high Beauty (Pokéblocks)")
        elif cond == "IF_CRITICAL_HITS_GE":
            parts.append(f"{a1} critical hits in one battle")
        elif cond == "IF_GENDER":
            parts.append("female" if a1 else "male")
        elif cond in ("IF_REGION", "IF_NOT_REGION"):
            region = REGIONS[a1] if a1 < len(REGIONS) else str(a1)
            if cond == "IF_REGION":
                parts.append(f"in {region}")
                if a1 != REGION_HOENN:
                    missing.append(f"being in {region} (the game is always in Hoenn)")
            elif a1 == REGION_HOENN:
                missing.append("being outside Hoenn")
        elif cond == "IF_BAG_ITEM_COUNT":
            pass
        else:
            parts.append(cond.removeprefix("IF_").lower().replace("_", " "))
    return not missing, ", ".join(parts), missing


INCENSE = {  # baby -> (incense, regular offspring); src/daycare.c sIncenseBabyTable
    "SPECIES_WYNAUT": ("ITEM_LAX_INCENSE", "SPECIES_WOBBUFFET"),
    "SPECIES_AZURILL": ("ITEM_SEA_INCENSE", "SPECIES_MARILL"),
    "SPECIES_MUNCHLAX": ("ITEM_FULL_INCENSE", "SPECIES_SNORLAX"),
    "SPECIES_HAPPINY": ("ITEM_LUCK_INCENSE", "SPECIES_CHANSEY"),
    "SPECIES_MIME_JR": ("ITEM_ODD_INCENSE", "SPECIES_MR_MIME"),
    "SPECIES_CHINGLING": ("ITEM_PURE_INCENSE", "SPECIES_CHIMECHO"),
    "SPECIES_BONSLY": ("ITEM_ROCK_INCENSE", "SPECIES_SUDOWOODO"),
    "SPECIES_BUDEW": ("ITEM_ROSE_INCENSE", "SPECIES_ROSELIA"),
    "SPECIES_MANTYKE": ("ITEM_WAVE_INCENSE", "SPECIES_MANTINE"),
}


def analyse(w: World, placements: dict | None = None) -> dict:
    wild = wild_sources(w, placements)
    gifts = gift_sources(w, placements)
    item_src = item_sources(w, wild, placements)
    items = set(item_src)

    prevo: dict[str, str] = {}
    for s in w.species.values():
        for evo in s["evolutions"]:
            if evo["method"] != "EVO_NONE":
                prevo.setdefault(evo["target"], s["const"])

    how: dict[str, list[str]] = defaultdict(list)
    for src in (wild, gifts):
        for sp, lst in src.items():
            if sp in w.species:
                how[sp].extend(lst)

    blocked: dict[str, list[str]] = defaultdict(list)  # species -> why each way in fails
    ditto = lambda: "SPECIES_DITTO" in how  # noqa: E731

    changed = True
    while changed:
        changed = False
        for sp in list(how):
            s = w.species[sp]
            for evo in s["evolutions"]:
                if evo["method"] == "EVO_NONE" or evo["target"] not in w.species:
                    continue
                ok, desc, missing = describe_and_check(w, s, evo, items)
                text = f"evolve {s['name']} ({desc})"
                if ok:
                    if text not in how[evo["target"]]:
                        how[evo["target"]].append(text)
                        changed = True
                else:
                    note = f"from {s['name']} ({desc}): needs {', '.join(missing)}"
                    if note not in blocked[evo["target"]]:
                        blocked[evo["target"]].append(note)
            # Breeding
            if "EGG_GROUP_NO_EGGS_DISCOVERED" in s["eggGroups"] or sp == "SPECIES_DITTO":
                continue
            if s["genderRatio"] in (0, 255) and not ditto():
                continue  # male-only or genderless: only with Ditto
            base = sp
            while base in prevo and prevo[base] in w.species:
                base = prevo[base]
            eggs = []
            if base in INCENSE:
                incense, regular = INCENSE[base]
                eggs.append((regular, "breed"))
                if incense in items:
                    eggs.append((base, f"breed, parent holding {w.iname(incense)}"))
                elif f"breeding: needs item {w.iname(incense)}" not in blocked[base]:
                    blocked[base].append(f"breeding: needs item {w.iname(incense)}")
            else:
                eggs.append((base, "breed"))
            for egg, kind in eggs:
                text = f"{kind} {s['name']}" + (" with Ditto" if s["genderRatio"] in (0, 255) else "")
                if egg != sp and egg in w.species and not any(h.startswith(("breed", "evolve")) and s['name'] in h for h in how[egg]):
                    how[egg].append(text)
                    changed = True

    return {"how": how, "blocked": blocked, "items": item_src, "prevo": prevo}


# (members, label, text in a source that marks the choice itself)
CHOICE_GROUPS = [
    (("SPECIES_TREECKO", "SPECIES_TORCHIC", "SPECIES_MUDKIP"), "Hoenn starter (Route 101)", "starter ("),
    (("SPECIES_CHIKORITA", "SPECIES_CYNDAQUIL", "SPECIES_TOTODILE"), "Johto starter (Birch, after the Hoenn Pokédex)",
     "Birchs Lab"),
    (("SPECIES_LILEEP", "SPECIES_ANORITH"), "fossil (Root or Claw, Route 111 desert)", "Devon Corp"),
    (("SPECIES_LATIAS", "SPECIES_LATIOS"), "the roaming Eon Pokémon (the TV question after the Elite Four)", "roams Hoenn"),
]


def found_without(w: World, how: dict, sp: str, marker: str, seen: frozenset = frozenset()) -> bool:
    """True if sp has a source other than the choice (sources containing marker), following breed and
    evolve sources back to their parent: Mudkip bred from a placed Swampert counts, from the starter doesn't."""
    for h in how.get(sp, []):
        if marker in h:
            continue
        if not h.startswith(("breed ", "evolve ")):
            return True
        parent = w.const_by_name().get(h.split(" ", 1)[1].split(" (")[0])
        if parent and parent not in seen and found_without(w, how, parent, marker, seen | {sp}):
            return True
    return False


def pool(w: World) -> tuple[list[dict], list[dict]]:
    """(one base entry per National Dex number, regional forms)."""
    by_dex: dict[int, dict] = {}
    regional = []
    for s in sorted(w.species.values(), key=lambda s: s["id"]):
        if any(f in s["flags"] for f in ("isAlolanForm", "isGalarianForm", "isHisuianForm", "isPaldeanForm")):
            regional.append(s)
            continue
        if any(f in s["flags"] for f in ("isMegaEvolution", "isPrimalReversion", "isGigantamax", "isTeraForm", "isTotem")):
            continue
        by_dex.setdefault(s["natDex"], s)
    return [by_dex[k] for k in sorted(by_dex)], regional


def family_root(res: dict, const: str) -> str:
    while const in res["prevo"]:
        const = res["prevo"][const]
    return const


def report(w: World, res: dict) -> str:
    how, blocked = res["how"], res["blocked"]
    base, regional = pool(w)
    have = [s for s in base if s["const"] in how]
    missing = [s for s in base if s["const"] not in how]

    lines = ["# Goal 3: availability sheet", "",
             "Generated by `py jade/tools/jade.py avail` from the built game data and the map, script and",
             "encounter sources. Emerald maps only: no FireRed/LeafGreen maps, no Altering Cave event tables,",
             "and a ticket island (Birth, Faraway, Navel Rock, Southern Island) only if a game script gives",
             "its ticket (G3-i).", "",
             f"**{len(have)} of {len(base)}** species in the pool can be obtained; **{len(missing)}** can't.", ""]

    # Missing, grouped by why
    lines += ["## Not obtainable", "", "| # | Species | Family root | Why not |", "|---|---|---|---|"]
    for s in missing:
        why = "; ".join(blocked.get(s["const"], [])) or "no source: not in the wild, no gift or trade, no evolution or breeding path"
        root = family_root(res, s["const"])
        lines.append(f"| {s['natDex']} | {s['name']} | {w.sname(root)} | {why} |")

    # Items that would unblock evolutions
    need_items: dict[str, set[str]] = defaultdict(set)
    for s in missing:
        for note in blocked.get(s["const"], []):
            for it in re.findall(r"item ([^,;)]+)", note):
                need_items[it.strip()].add(s["name"])
    if need_items:
        lines += ["", "## Missing items", "", "Items no Emerald source gives, that an evolution or a baby needs.", "",
                  "| Item | For |", "|---|---|"]
        for it in sorted(need_items):
            lines.append(f"| {it} | {', '.join(sorted(need_items[it]))} |")

    lines += ["", "## One per game", "",
              "These are choices: one save gets only one of each group from the choice itself (and whatever breeds",
              "or evolves from it). Members found another way too are listed as such.", ""]
    for group, label, marker in CHOICE_GROUPS:
        also = [w.sname(sp) for sp in group if found_without(w, how, sp, marker)]
        note = (" (all also found elsewhere: no species is lost)" if len(also) == len(group)
                else f" (also found elsewhere: {', '.join(also)})" if also else "")
        lines.append(f"- {label}: " + ", ".join(w.sname(sp) for sp in group) + note)

    lines += ["", "## Obtainable", "", "| # | Species | How (first sources) |", "|---|---|---|"]
    for s in have:
        srcs = how[s["const"]]
        shown = "; ".join(srcs[:3]) + (f"; +{len(srcs) - 3} more" if len(srcs) > 3 else "")
        lines.append(f"| {s['natDex']} | {s['name']} | {shown} |")

    lines += ["", "## Regional forms", "",
              "Enabled in the build. Listed for information: the pool counts species, not forms.", "",
              "| Form | Obtainable | How / why not |", "|---|---|---|"]
    for s in regional:
        if s["const"] in how:
            lines.append(f"| {s['const'].removeprefix('SPECIES_')} | yes | {'; '.join(how[s['const']][:2])} |")
        else:
            why = "; ".join(blocked.get(s["const"], [])) or "no source"
            lines.append(f"| {s['const'].removeprefix('SPECIES_')} | no | {why} |")
    return "\n".join(lines) + "\n"

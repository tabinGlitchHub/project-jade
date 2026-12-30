"""Content audit: where the quests, special encounters, items and TMs are, and when in the game.

    python -X utf8 jade/tools/content_audit.py        # writes jade/reports/content_audit.md

Every Hoenn area (a town, route, cave or Jade place, with its inside maps) gets a stage from the badge count needed
to reach it (AREAS below; Claude's reading of Emerald's progression plus Jade's soaring places). Then:
  - quests: quests.json, each by the stage at which it can first be started (QUEST_STAGE);
  - per area: quests that point at it, static encounters, rogue spots, trainers, items, Jade objects;
  - items: every source (item balls, hidden items, script gifts, Jade gift tables, marts, mail, holiday gifts,
    rogue rewards, the surf race, Pickup, wild held items), vanilla or Jade, with its stage.
Vanilla or Jade for script gifts: counted against the upstream tag expansion/1.18.0 (git grep).
"""
import collections
import glob
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "jade" / "reports" / "content_audit.md"
STAGES = ["early", "mid", "late", "post"]
STAGE_NOTE = {"early": "0-2 badges", "mid": "3-5 badges", "late": "6-8 badges, League", "post": "after the Hall of Fame"}

# area name: (stage, map-id prefixes after MAP_). A map belongs to the longest matching prefix.
AREAS = {
    "Littleroot Town": ("early", ["LITTLEROOT_TOWN", "INSIDE_OF_TRUCK"]),
    "Littleroot park (Jade)": ("early", ["LITTLEROOT_PARK"]),
    "Route 101": ("early", ["ROUTE101"]),
    "Oldale Town": ("early", ["OLDALE_TOWN"]),
    "Route 103": ("early", ["ROUTE103"]),
    "Route 102": ("early", ["ROUTE102"]),
    "Petalburg City": ("early", ["PETALBURG_CITY"]),
    "Route 104": ("early", ["ROUTE104"]),
    "Petalburg Woods": ("early", ["PETALBURG_WOODS"]),
    "Rustboro City": ("early", ["RUSTBORO_CITY"]),
    "Route 116": ("early", ["ROUTE116"]),
    "Rusturf Tunnel": ("early", ["RUSTURF_TUNNEL"]),
    "Route 115": ("early", ["ROUTE115"]),
    "Dewford Town": ("early", ["DEWFORD_TOWN"]),
    "Route 106": ("early", ["ROUTE106"]),
    "Granite Cave": ("early", ["GRANITE_CAVE"]),
    "Route 109": ("early", ["ROUTE109"]),
    "Slateport City": ("early", ["SLATEPORT_CITY"]),
    "Route 110": ("early", ["ROUTE110"]),
    "Mauville City": ("early", ["MAUVILLE_CITY"]),
    "Route 117": ("early", ["ROUTE117"]),
    "Verdanturf Town": ("early", ["VERDANTURF_TOWN"]),
    "Route 111 (incl. desert)": ("mid", ["ROUTE111"]),
    "Route 112": ("mid", ["ROUTE112"]),
    "Fiery Path": ("mid", ["FIERY_PATH"]),
    "Mt. Chimney": ("mid", ["MT_CHIMNEY"]),
    "Jagged Pass": ("mid", ["JAGGED_PASS"]),
    "Lavaridge Town": ("mid", ["LAVARIDGE_TOWN"]),
    "Route 113": ("mid", ["ROUTE113"]),
    "Fallarbor Town": ("mid", ["FALLARBOR_TOWN"]),
    "Route 114": ("mid", ["ROUTE114"]),
    "Meteor Falls": ("mid", ["METEOR_FALLS"]),
    "Mirage Tower": ("mid", ["MIRAGE_TOWER"]),
    "Route 105": ("mid", ["ROUTE105", "UNDERWATER_ROUTE105"]),
    "Route 107": ("mid", ["ROUTE107"]),
    "Route 108": ("mid", ["ROUTE108"]),
    "Abandoned Ship": ("mid", ["ABANDONED_SHIP"]),
    "Route 118": ("mid", ["ROUTE118"]),
    "Route 119 (incl. Weather Institute)": ("mid", ["ROUTE119"]),
    "Fortree City": ("mid", ["FORTREE_CITY"]),
    "Route 120": ("mid", ["ROUTE120"]),
    "Scorched Slab": ("mid", ["SCORCHED_SLAB"]),
    "New Mauville": ("mid", ["NEW_MAUVILLE"]),
    "Altering Cave": ("mid", ["ALTERING_CAVE"]),
    "Southern Island (Lati story)": ("mid", ["SOUTHERN_ISLAND"]),
    "Route 121": ("late", ["ROUTE121"]),
    "Safari Zone": ("late", ["SAFARI_ZONE"]),
    "Route 123": ("late", ["ROUTE123"]),
    "Lilycove City": ("late", ["LILYCOVE_CITY"]),
    "Route 122": ("late", ["ROUTE122"]),
    "Mt. Pyre": ("late", ["MT_PYRE"]),
    "Magma Hideout": ("late", ["MAGMA_HIDEOUT"]),
    "Aqua Hideout": ("late", ["AQUA_HIDEOUT"]),
    "Route 124": ("late", ["ROUTE124", "UNDERWATER_ROUTE124"]),
    "Mossdeep City (incl. Space Center)": ("late", ["MOSSDEEP_CITY"]),
    "Route 125": ("late", ["ROUTE125", "UNDERWATER_ROUTE125"]),
    "Shoal Cave": ("late", ["SHOAL_CAVE"]),
    "Route 126": ("late", ["ROUTE126", "UNDERWATER_ROUTE126"]),
    "Route 127": ("late", ["ROUTE127", "UNDERWATER_ROUTE127"]),
    "Route 128": ("late", ["ROUTE128", "UNDERWATER_ROUTE128"]),
    "Seafloor Cavern": ("late", ["SEAFLOOR_CAVERN", "UNDERWATER_SEAFLOOR_CAVERN"]),
    "Sootopolis City": ("late", ["SOOTOPOLIS_CITY", "UNDERWATER_SOOTOPOLIS_CITY"]),
    "Cave of Origin": ("late", ["CAVE_OF_ORIGIN"]),
    "Route 129": ("late", ["ROUTE129", "UNDERWATER_ROUTE129"]),
    "Route 130": ("late", ["ROUTE130"]),
    "Route 131": ("late", ["ROUTE131"]),
    "Sky Pillar": ("late", ["SKY_PILLAR"]),
    "Pacifidlog Town": ("late", ["PACIFIDLOG_TOWN"]),
    "Route 132": ("late", ["ROUTE132"]),
    "Route 133": ("late", ["ROUTE133"]),
    "Route 134": ("late", ["ROUTE134", "UNDERWATER_ROUTE134"]),
    "Slateport-Pacifidlog cave (Jade)": ("late", ["SLATEPORT_PACIFIDLOG_CAVE"]),
    "Sealed Chamber": ("late", ["SEALED_CHAMBER", "UNDERWATER_SEALED_CHAMBER"]),
    "Regi caves (Desert Ruins, Island Cave, Ancient Tomb)": ("late", ["DESERT_RUINS", "ISLAND_CAVE", "ANCIENT_TOMB"]),
    "Victory Road": ("late", ["VICTORY_ROAD_1F", "VICTORY_ROAD_2F", "VICTORY_ROAD_3F", "VICTORY_ROAD_B1F", "VICTORY_ROAD_B2F"]),
    "Ever Grande City": ("late", ["EVER_GRANDE_CITY"]),
    "Mirage spots (soaring)": ("late", ["MIRAGE_ISLAND", "MIRAGE_FOREST", "MIRAGE_MOUNTAIN", "MIRAGE_CAVE"]),
    "Hidden: Verdanturf-Petalburg Glade": ("late", ["VERDANTURF_PETALBURG_GLADE"]),
    "Hidden: Rustboro-Petalburg Lake": ("late", ["RUSTBORO_PETALBURG_LAKE"]),
    "Hidden: Oldale-Verdanturf Spring": ("late", ["OLDALE_VERDANTURF_SPRING"]),
    "Hidden: Petalburg-Rustboro Clearing": ("late", ["PETALBURG_RUSTBORO_CLEARING"]),
    "Hidden: Verdanturf-Rustboro Hollow": ("late", ["VERDANTURF_RUSTBORO_HOLLOW"]),
    "Hidden: Verdanturf-Mauville Meadow": ("late", ["VERDANTURF_MAUVILLE_MEADOW"]),
    "Hidden: Lavaridge-Verdanturf Trail": ("late", ["LAVARIDGE_VERDANTURF_TRAIL"]),
    "Hidden: Mauville-Fortree Gorge": ("late", ["MAUVILLE_FORTREE_GORGE"]),
    "Hidden: Fortree-Lilycove Jungle": ("late", ["FORTREE_LILYCOVE_JUNGLE"]),
    "Hidden: Treecko Village": ("late", ["TREECKO_VILLAGE"]),
    "Hidden: Littleroot-Slateport Coast": ("late", ["LITTLEROOT_SLATEPORT_COAST"]),
    "Hidden: Sky Island": ("late", ["LITTLEROOT_SLATEPORT_SKY_ISLAND"]),
    "Hidden: Mauville-Slateport Dunes": ("late", ["MAUVILLE_SLATEPORT_DUNES"]),
    "Hidden: Mauville-Slateport Lagoon": ("late", ["MAUVILLE_SLATEPORT_LAGOON"]),
    "Hidden: Pacifidlog-Lilycove Rock (Atlas' Lair)": ("late", ["PACIFIDLOG_LILYCOVE_ROCK", "ATLAS_LAIR"]),
    "Hidden: Pacifidlog-Lilycove Sandbanks": ("late", ["PACIFIDLOG_LILYCOVE_SANDBANKS"]),
    "Battle Frontier": ("post", ["BATTLE_FRONTIER", "ARTISAN_CAVE"]),
    "Desert Underpass": ("post", ["DESERT_UNDERPASS"]),
    "Marine and Terra caves": ("post", ["MARINE_CAVE", "UNDERWATER_MARINE_CAVE", "TERRA_CAVE"]),
    "Trainer Hill": ("post", ["TRAINER_HILL"]),
    "S.S. Tidal": ("post", ["SS_TIDAL"]),
    "Faraway / Birth Island / Navel Rock (tickets)": ("post", ["FARAWAY_ISLAND", "BIRTH_ISLAND_EXTERIOR", "BIRTH_ISLAND_HARBOR",
                                                             "NAVEL_ROCK_EXTERIOR", "NAVEL_ROCK_HARBOR", "NAVEL_ROCK_ENTRANCE",
                                                             "NAVEL_ROCK_B1F", "NAVEL_ROCK_FORK", "NAVEL_ROCK_DOWN",
                                                             "NAVEL_ROCK_UP", "NAVEL_ROCK_TOP", "NAVEL_ROCK_BOTTOM"]),
}
# Areas that are towns or cities (the "plain areas" list is for routes, caves and Jade places).
SETTLEMENT_WORDS = ("Town", "City", "Village")

# When a quest can first be started (Claude's reading of its unlock, its map and its notes).
QUEST_STAGE = {
    **{f"QUEST_MAIN_{n:02d}": s for n, s in [(1, "early"), (2, "early"), (3, "early"), (4, "early"), (5, "early"),
                                              (6, "early"), (7, "early"), (8, "early"), (9, "mid"), (10, "mid"),
                                              (11, "mid"), (12, "mid"), (13, "mid"), (14, "late"), (15, "late"),
                                              (16, "late"), (17, "late"), (18, "late"), (19, "late"), (20, "late"),
                                              (21, "late")]},
    "QUEST_SIDE_COZMO": "mid", "QUEST_SIDE_PEEKO_TUNNEL": "early", "QUEST_SIDE_NEW_MAUVILLE": "mid",
    "QUEST_SIDE_TRICK_HOUSE": "early", "QUEST_SIDE_SEASHORE_HOUSE": "early", "QUEST_SIDE_WINGULL_MAIL": "mid",
    "QUEST_SIDE_COIN_CASE": "early", "QUEST_SIDE_GIGA_DRAIN": "late", "QUEST_SIDE_FAN_CLUB": "early",
    "QUEST_SIDE_SHELL_BELL": "late", "QUEST_SIDE_CONTESTS": "late", "QUEST_SIDE_ABANDONED_SHIP": "late",
    "QUEST_SIDE_HOENN_DEX": "early", "QUEST_SIDE_WEATHER_LEGENDS": "post", "QUEST_SIDE_FRONTIER": "post",
    "QUEST_SIDE_TRADE_SEEDOT": "early", "QUEST_SIDE_TRADE_PLUSLE": "mid", "QUEST_SIDE_TRADE_HORSEA": "late",
    "QUEST_SIDE_TRADE_MEOWTH": "post", "QUEST_REQ_GLASS_WORKSHOP": "mid", "QUEST_REQ_BIG_LOTAD": "late",
    "QUEST_REQ_LILYCOVE_LADY": "late", "QUEST_SIDE_REGIS": "late",
    "QUEST_ROGUE_ZORUA": "early", "QUEST_JADE_CHAMPION": "post", "QUEST_THERE_S_ALWAYS_BIGGER_MAGIKARP": "early",
    "QUEST_A_HOT_DELIVERY": "mid", "QUEST_ROGUE_VIGOROTH": "mid", "QUEST_ROGUE_SHIFTRY": "post",
    "QUEST_ABSOL_OMEN": "mid", "QUEST_WEATHER_TAIL": "late",
    "QUEST_ZORUA_2": "early", "QUEST_ZORUA_3": "early", "QUEST_ZORUA_4": "mid", "QUEST_ZORUA_5": "mid",
    "QUEST_ZORUA_6": "late", "QUEST_ZORUA_7": "late", "QUEST_ZORUA_8": "late",
    "QUEST_STILL_HIDING": "early", "QUEST_POND_SKETCHBOOK": "early", "QUEST_OPEN_BALL": "early",
    "QUEST_BOTTLE_LETTERS": "early", "QUEST_WRONG_WAVE": "mid",
    "QUEST_SURF_RACE_1": "mid", "QUEST_SURF_RACE_3": "mid", "QUEST_SURF_RACE_10": "mid",
}
QUEST_STAGE_PREFIX = [("QUEST_MEGA_", "post"), ("QUEST_ROGUE_", "post"), ("QUEST_JADE_THETA_", "post"),
                      ("QUEST_REGI", "post"), ("QUEST_LEGEND_", "post"), ("QUEST_LUGIA", "post"),
                      ("QUEST_HO_OH", "post"), ("QUEST_CELEBI", "post"), ("QUEST_JIRACHI", "post")]

# data/scripts/jade_*.inc with gifts, where they happen (when no map script calls the label).
JADE_SCRIPT_PLACE = {
    "jade_surf_race.inc": "Route 109", "jade_riki.inc": "Route 106", "jade_absol_omen.inc": "Fortree City",
    "jade_weather_tail.inc": "Hidden: Treecko Village", "jade_rainbow_wing.inc": "Lavaridge Town",
    "jade_theta.inc": "Sky Pillar", "jade_soar.inc": "Southern Island (Lati story)",
    "jade_sky_isle.inc": "Hidden: Sky Island", "jade_champion.inc": "Ever Grande City",
    "jade_tickets.inc": "Littleroot Town", "jade_rogue_story.inc": "Route 120", "jade_lisia.inc": "Lilycove City",
    "jade_legend_hints.inc": "Fallarbor Town", "jade_mega.inc": "Mt. Pyre",
}

KEY_GROUPS = [
    ("Evolution items", re.compile(r"_STONE$|^ITEM_(KINGS_ROCK|METAL_COAT|DRAGON_SCALE|UPGRADE|DUBIOUS_DISC|PROTECTOR|"
                                   r"ELECTIRIZER|MAGMARIZER|REAPER_CLOTH|RAZOR_CLAW|RAZOR_FANG|DEEP_SEA_TOOTH|"
                                   r"DEEP_SEA_SCALE|PRISM_SCALE|OVAL_STONE|SACHET|WHIPPED_DREAM|LINKING_CORD|"
                                   r"BLACK_AUGURITE|PEAT_BLOCK|GALARICA_CUFF|GALARICA_WREATH|AUSPICIOUS_ARMOR|"
                                   r"MALICIOUS_ARMOR|SWEET_APPLE|TART_APPLE|SYRUPY_APPLE|CRACKED_POT|CHIPPED_POT|"
                                   r"UNREMARKABLE_TEACUP|MASTERPIECE_TEACUP|METAL_ALLOY|SCROLL_OF_DARKNESS|"
                                   r"SCROLL_OF_WATERS|STRAWBERRY_SWEET)$")),
    ("Mega Stones", re.compile(r"^(?!ITEM_TM_|ITEM_EVIOLITE|ITEM_METEORITE)ITEM_\w+ITE(_X|_Y)?$|^ITEM_(SABLENITE|MAWILITE|ALTARIANITE|DRAGONINITE|FERALIGITE)$")),
    ("Stat items (vitamins, feathers, PP, candy)", re.compile(r"^ITEM_(HP_UP|PROTEIN|IRON|CALCIUM|ZINC|CARBOS|PP_UP|PP_MAX|"
                                                             r"RARE_CANDY|EXP_CANDY_\w+|\w+_FEATHER|ABILITY_CAPSULE|"
                                                             r"ABILITY_PATCH|BOTTLE_CAP|GOLD_BOTTLE_CAP|\w+_MINT)$")),
    ("Battle held items", re.compile(r"^ITEM_(LEFTOVERS|LIFE_ORB|CHOICE_\w+|FOCUS_SASH|ASSAULT_VEST|EVIOLITE|"
                                     r"ROCKY_HELMET|WEAKNESS_POLICY|EXPERT_BELT|BLACK_SLUDGE|AIR_BALLOON|"
                                     r"HEAVY_DUTY_BOOTS|LIGHT_CLAY|SHELL_BELL|SCOPE_LENS|QUICK_CLAW|BRIGHT_POWDER|"
                                     r"KINGS_ROCK|MUSCLE_BAND|WISE_GLASSES|FOCUS_BAND|WHITE_HERB|MENTAL_HERB|"
                                     r"POWER_HERB|RED_CARD|EJECT_BUTTON|EJECT_PACK|THROAT_SPRAY|BLUNDER_POLICY|"
                                     r"ROOM_SERVICE|SAFETY_GOGGLES|PROTECTIVE_PADS|COVERT_CLOAK|LOADED_DICE|"
                                     r"CLEAR_AMULET|MIRROR_HERB|PUNCHING_GLOVE|ABILITY_SHIELD|BOOSTER_ENERGY|"
                                     r"FLAME_ORB|TOXIC_ORB|STICKY_BARB|IRON_BALL|LAGGING_TAIL|BIG_ROOT|"
                                     r"BINDING_BAND|GRIP_CLAW|SHED_SHELL|DESTINY_KNOT|LUCKY_EGG|AMULET_COIN|"
                                     r"EXP_SHARE|SOOTHE_BELL|METRONOME|ZOOM_LENS|WIDE_LENS|RAZOR_CLAW|"
                                     r"ADRENALINE_ORB|TERRAIN_EXTENDER|DAMP_ROCK|HEAT_ROCK|SMOOTH_ROCK|ICY_ROCK|"
                                     r"\w+_SEED|\w+_GEM|\w+_INCENSE|\w+_PLATE|CHARCOAL|MYSTIC_WATER|MIRACLE_SEED|"
                                     r"MAGNET|NEVER_MELT_ICE|BLACK_BELT|POISON_BARB|SOFT_SAND|SHARP_BEAK|"
                                     r"TWISTED_SPOON|SILVER_POWDER|HARD_STONE|SPELL_TAG|DRAGON_FANG|BLACK_GLASSES|"
                                     r"METAL_COAT|SILK_SCARF|FAIRY_FEATHER|POWER_\w+)$")),
    ("Balls", re.compile(r"_BALL$")),
]


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, encoding="utf-8").stdout


def load_maps():
    maps = {}
    for f in glob.glob(str(ROOT / "data" / "maps" / "*" / "map.json")):
        m = json.load(open(f, encoding="utf-8"))
        maps[m["id"]] = dict(json=m, folder=Path(f).parent.name)
    return maps


def area_of(map_id, prefix_index):
    name = map_id[4:] if map_id.startswith("MAP_") else map_id
    best = None
    for pre, area in prefix_index:
        if name.startswith(pre) and (best is None or len(pre) > len(best[0])):
            best = (pre, area)
    return best[1] if best else None


LABEL_RX = re.compile(r"^(\w+)::?[ \t]*$", re.M)


def make_resolver(texts, maps, folder_to_map, prefix_index):
    """(file, offset) -> (map id, area): the map whose events or scripts lead to that line.

    A line belongs to the nearest label above it. A label is placed by the map that names it: a map.json script, or a
    map's scripts.inc. Labels only named by other data/scripts files are followed through them (a few steps)."""
    labels = {rel: [(m.start(), m.group(1)) for m in LABEL_RX.finditer(t)] for rel, t in texts.items()}
    json_refs = collections.defaultdict(set)
    for mid, v in maps.items():
        for w in re.findall(r'"script":\s*"(\w+)"', json.dumps(v["json"])):
            json_refs[w].add(mid)
    word_files = collections.defaultdict(set)
    for rel, t in texts.items():
        for w in set(re.findall(r"\b[A-Z][A-Za-z0-9]*_[A-Za-z0-9_]+\b", t)):
            word_files[w].add(rel)

    def map_of_file(rel):
        if rel.startswith("data/maps/"):
            return folder_to_map.get(rel.split("/")[2])
        return None

    def enclosing(rel, pos):
        best = None
        for start, name in labels[rel]:
            if start <= pos:
                best = name
            else:
                break
        return best

    def place_label(lab, rel, depth, seen):
        if lab in seen or depth > 6:
            return None
        seen.add(lab)
        for mid in sorted(json_refs.get(lab, ())):
            if area_of(mid, prefix_index):
                return mid
        for f in sorted(word_files.get(lab, ())):
            mid = map_of_file(f)
            if mid and area_of(mid, prefix_index):
                return mid
        for f in sorted(word_files.get(lab, ())):
            t = texts[f]
            for m in re.finditer(rf"\b{re.escape(lab)}\b", t):
                if t[m.start():m.end() + 2].endswith("::") or t[m.start():m.end() + 1].endswith(":"):
                    continue
                up = enclosing(f, m.start())
                if up and up != lab:
                    got = place_label(up, f, depth + 1, seen)
                    if got:
                        return got
        return None

    def resolve(rel, pos, label=None):
        mid = map_of_file(rel)
        if mid:
            return mid, area_of(mid, prefix_index)
        seen = set()
        for lab in ([label] if label else []) + [enclosing(rel, pos)]:
            if lab:
                got = place_label(lab, rel, 0, seen)
                if got:
                    return got, area_of(got, prefix_index)
        # fall through: earlier labels in the same file (scripts that run on into the next label)
        for start, name in reversed(labels[rel]):
            if start < pos:
                got = place_label(name, rel, 0, seen)
                if got:
                    return got, area_of(got, prefix_index)
        a = JADE_SCRIPT_PLACE.get(Path(rel).name)
        return None, a

    return resolve


def item_group(item):
    if item.startswith("ITEM_TM_") or item.startswith("ITEM_HM_"):
        return "TMs"
    for name, rx in KEY_GROUPS:
        if rx.search(item):
            return name
    if item.startswith("ITEM_TM_") or item.startswith("ITEM_HM_"):
        return "TMs"
    return None


def main():
    maps = load_maps()
    prefix_index = [(p, a) for a, (_, ps) in AREAS.items() for p in ps]
    folder_to_map = {v["folder"]: k for k, v in maps.items()}
    stage_of_area = {a: s for a, (s, _) in AREAS.items()}
    item_names = {i["const"]: i["name"] for i in json.load(open(ROOT / "jade" / "data" / "gamedata.json",
                                                                  encoding="utf-8"))["items"]}

    # ---------------- per-area facts from the maps
    area = collections.defaultdict(lambda: collections.Counter())
    area_maps = collections.defaultdict(set)
    sources = collections.defaultdict(list)   # item -> [(kind, origin, area, detail, qty)]
    unmapped = set()
    for mid, v in maps.items():
        a = area_of(mid, prefix_index)
        if a is None:
            unmapped.add(mid)
            continue
        area_maps[a].add(mid)
        m = v["json"]
        for o in m.get("object_events") or []:
            if o.get("graphics_id") == "OBJ_EVENT_GFX_ITEM_BALL" or o.get("script") == "Common_EventScript_FindItem":
                item = o.get("trainer_sight_or_berry_tree_id", "")
                if item.startswith("ITEM_"):
                    jade = "FLAG_JADE" in (o.get("flag") or "")
                    sources[item].append(("ball", "jade" if jade else "vanilla", a, mid[4:], 1))
                    area[a]["items_jade" if jade else "items_vanilla"] += 1
                continue
            tt = o.get("trainer_type", "TRAINER_TYPE_NONE")
            if tt not in ("TRAINER_TYPE_NONE", "0"):
                area[a]["trainers"] += 1
            if "JADE" in (o.get("local_id") or "") or "Jade" in (o.get("script") or ""):
                area[a]["jade_objects"] += 1
        for b in m.get("bg_events") or []:
            if b.get("type") == "hidden_item":
                jade = "FLAG_JADE" in (b.get("flag") or "")
                sources[b["item"]].append(("hidden", "jade" if jade else "vanilla", a, mid[4:], 1))
                area[a]["hidden"] += 1

    # wild encounters
    wild = json.load(open(ROOT / "src" / "data" / "wild_encounters.json", encoding="utf-8"))
    wild_species = set()
    for grp in wild["wild_encounter_groups"]:
        for e in grp.get("encounters", []):
            a = area_of(e.get("map", ""), prefix_index)
            for key, val in e.items():
                if key.endswith("_mons") and isinstance(val, dict):
                    for mon in val.get("mons", []) if a else []:
                        wild_species.add(mon["species"])
                    if a:
                        area[a]["wild"] += 1

    # static encounters: map scripts with setwildbattle, plus the placer's statics
    for path in glob.glob(str(ROOT / "data" / "maps" / "*" / "scripts.inc")):
        mid = folder_to_map.get(Path(path).parent.name)
        a = area_of(mid, prefix_index) if mid else None
        if a:
            area[a]["statics"] += len(re.findall(r"\bsetwildbattle\b", open(path, encoding="utf-8").read()))
    placements = json.load(open(ROOT / "jade" / "input" / "placements.json", encoding="utf-8"))
    for s in placements["static"]:
        a = area_of(s["map"], prefix_index)
        if a:
            area[a]["statics_jade"] += 1
    rogue_maps = set(re.findall(r"SPAWN\((\w+),", (ROOT / "src" / "data" / "jade_rogue_spots.h").read_text(encoding="utf-8")))
    for mid in rogue_maps - {"m"}:
        a = area_of("MAP_" + mid, prefix_index)
        if a:
            area[a]["rogue_spot"] += 1

    # ---------------- quests
    quests = json.load(open(ROOT / "jade" / "input" / "quests.json", encoding="utf-8"))["quests"]
    qrows = []
    for q in quests:
        qid = q["id"]
        origin = q.get("origin") or "jade"
        stage = QUEST_STAGE.get(qid) or QUEST_STAGE.get(qid[:13])
        if stage is None:
            stage = next((s for p, s in QUEST_STAGE_PREFIX if qid.startswith(p)), "?")
        qmaps = sorted({p["map"] for st in q["stages"] for p in st.get("pointers", []) if p.get("map")})
        qareas = sorted({area_of(mm, prefix_index) for mm in qmaps} - {None})
        for a in qareas:
            area[a]["quests_jade" if origin == "jade" else "quests_vanilla"] += 1
        qrows.append(dict(id=qid, title=q["title"], origin=origin, cat=q["category"], stage=stage, areas=qareas))

    # ---------------- script gifts (giveitem / finditem / jade_gift), vanilla vs Jade by the upstream tag
    rx = re.compile(r"^\s*(giveitem|finditem|additem)\s+(ITEM_\w+)(?:\s*,\s*(\d+))?", re.M)
    rxgift = re.compile(r"^\s*jade_gift\s+(\w+)\s*,\s*\w+\s*,\s*(ITEM_\w+)", re.M)
    upstream = collections.Counter()
    for line in git("grep", "-n", "-E", r"^\s*(giveitem|finditem|additem)\s+ITEM_", "expansion/1.18.0", "--",
                    "data/maps", "data/scripts").splitlines():
        m = re.match(r"expansion/1\.18\.0:([^:]+):\d+:\s*\w+\s+(ITEM_\w+)", line)
        if m:
            upstream[(m.group(1), m.group(2))] += 1
    script_files = [p for p in glob.glob(str(ROOT / "data" / "maps" / "*" / "scripts.inc")) +
                    glob.glob(str(ROOT / "data" / "scripts" / "*.inc"))
                    if "frlg" not in Path(p).name.lower() and Path(p).name != "debug.inc"]
    texts = {Path(p).relative_to(ROOT).as_posix(): open(p, encoding="utf-8").read() for p in script_files}
    resolve = make_resolver(texts, maps, folder_to_map, prefix_index)
    seen = collections.Counter()
    for rel, t in texts.items():
        for m in rx.finditer(t):
            item, qty = m.group(2), int(m.group(3) or 1)
            if item.startswith("ITEM_NONE"):
                continue
            mid, a = resolve(rel, m.start())
            if a is None and rel.startswith("data/maps/"):
                continue   # a map outside every area (Kanto, Sevii, unused)
            seen[(rel, item)] += 1
            origin = "vanilla" if seen[(rel, item)] <= upstream[(rel, item)] else "jade"
            sources[item].append(("gift", origin, a, a or Path(rel).name, qty))
            if a:
                area[a]["gifts_jade" if origin == "jade" else "gifts_vanilla"] += 1
        for m in rxgift.finditer(t):
            lab, item = m.group(1), m.group(2)
            mid, a2 = resolve(rel, m.start(), label=lab)
            sources[item].append(("gift", "jade", a2, a2 or lab, 1))
            if a2:
                area[a2]["gifts_jade"] += 1

    # marts
    for rel, t in texts.items():
        mid = folder_to_map.get(rel.split("/")[2]) if rel.startswith("data/maps/") else None
        a = area_of(mid, prefix_index) if mid else None
        for lab in re.findall(r"^\s*pokemart\s+(\w+)", t, re.M):
            blk = re.search(rf"^{lab}:\s*\n(.*?)(?:pokemartlistend|ITEM_NONE)", t, re.M | re.S)
            if blk and (a or not rel.startswith("data/maps/")):
                for item in re.findall(r"\.2byte\s+(ITEM_\w+)", blk.group(1)):
                    sources[item].append(("mart", "vanilla", a, (mid or rel)[4:] if mid else rel, 0))

    # Jade tables: mail, holidays, Mega Stone givers, rogue rewards, surf race, Pickup, wild held items
    # Delibird: a roll every JADE_MAIL_ROLL_STEPS steps, JADE_MAIL_ROLL_CHANCE % of them a letter; the sender by the
    # fixed shares of flow 98 (senders with no gifts leave theirs to the others), the gift by its odds.
    mail = (ROOT / "src" / "data" / "jade_mail_gifts.h").read_text(encoding="utf-8")
    consts = (ROOT / "include" / "constants" / "jade_mail.h").read_text(encoding="utf-8")
    roll_steps = int(re.search(r"JADE_MAIL_ROLL_STEPS\s+(\d+)", consts).group(1))
    roll_chance = int(re.search(r"JADE_MAIL_ROLL_CHANCE\s+(\d+)", consts).group(1))
    steps_per_letter = roll_steps * 100 / roll_chance
    gifts = [dict(sender=m.group(1), champ=m.group(2), item=m.group(3), amount=int(m.group(4)), odds=int(m.group(5)),
                  once=m.group(6) == "TRUE")
             for m in re.finditer(r"\.sender = JADE_MAIL_SENDER_(\w+?)(?: \+ JADE_CHAMP_(\w+))?,\s*\.item = (ITEM_\w+),"
                                  r"\s*\.flag = \w+,\s*\.amount = (\d+),\s*\.odds = (\d+),\s*\.slot = \d+,"
                                  r"\s*\.once = (\w+)", mail)]
    after = {"MOM": 30, "DAD": 15, "BIRCH": 5, "RIVAL": 10, "WALLY": 10, "DEVON": 10, "CHAMPION": 20}
    champs = {g["champ"] for g in gifts if g["sender"] == "CHAMPION"}
    total = sum(after.values())
    for g in gifts:
        share = after.get(g["sender"], 0) / total
        frac = share * g["odds"] / 100 / (len(champs) if g["sender"] == "CHAMPION" else 1)
        kind = "mail-once" if g["once"] else "mail"
        who = (f"champion {g['champ'].title()}" if g["sender"] == "CHAMPION"
               else g["sender"].title().replace("Rival", "May"))
        if frac:
            detail = f"Delibird mail from {who}, 1 letter in {round(1 / frac)} (~{steps_per_letter / frac / 1e6:.1f}M steps)"
        else:
            detail = f"Delibird mail from {who}"
        sources[g["item"]].append((kind, "jade", None, detail, g["amount"]))
    for m in re.finditer(r"\.item = (ITEM_\w+)", (ROOT / "src" / "jade_holiday.c").read_text(encoding="utf-8")):
        sources[m.group(1)].append(("holiday", "jade", None, "nurse, on a holiday's date", 1))
    for m in re.finditer(r"\{ JADE_MEGA_GIVER_(\w+),\s*SPECIES_\w+,\s*(ITEM_\w+) \}",
                         (ROOT / "src" / "jade_quest_npcs.c").read_text(encoding="utf-8")):
        sources[m.group(2)].append(("quest", "jade", "post", f"Mega Stone giver {m.group(1).title()}", 1))
    rr = (ROOT / "src" / "jade_rogue_reports.c").read_text(encoding="utf-8")
    for item in sorted(set(re.findall(r"\{(ITEM_\w+), \d+\}", rr)) | {"ITEM_EXP_CANDY_XL", "ITEM_EXP_CANDY_L",
                                                                       "ITEM_EXP_CANDY_M", "ITEM_EXP_CANDY_S"}):
        sources[item].append(("rogue", "jade", "post", "rogue report reward (random by tier)", 1))
    sr = (ROOT / "src" / "jade_surf_race.c").read_text(encoding="utf-8")
    for item in set(re.findall(r"ITEM_(?!NONE)\w+", sr)):
        sources[item].append(("race", "jade", "Route 109", "surf race 1st place, 1 of 3 at random", 1))
    bsc = (ROOT / "src" / "battle_script_commands.c").read_text(encoding="utf-8")
    pick = bsc[bsc.index("sPickupTable[] ="):]
    pick = pick[:pick.index("};")]
    for item in re.findall(r"\{\s*(ITEM_\w+),", pick):
        sources[item].append(("pickup", "vanilla", None, "Pickup ability", 1))
    held = collections.defaultdict(set)
    for f in glob.glob(str(ROOT / "src" / "data" / "pokemon" / "species_info" / "*.h")):
        t = open(f, encoding="utf-8").read()
        for blk in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\{(.*?)\n    \},", t, re.S):
            for kind, item in re.findall(r"\.(itemCommon|itemRare)\s*=\s*(ITEM_\w+)", blk.group(2)):
                if blk.group(1) in wild_species:
                    held[item].add(blk.group(1)[8:].title())
    for item, sp in held.items():
        sources[item].append(("wild", "vanilla", None, "held by wild " + ", ".join(sorted(sp)[:4]) +
                              (f" (+{len(sp) - 4})" if len(sp) > 4 else ""), 1))

    # ---------------- items: summary per item
    FIXED = {"ball", "gift", "quest"}
    CHANCE = {"mail", "mail-once", "rogue", "race", "pickup", "wild", "holiday"}
    rows = {}
    for item, src in sources.items():
        if not item.startswith("ITEM_") or item == "ITEM_NONE":
            continue
        fixed = [s for s in src if s[0] in FIXED]
        hidden = [s for s in src if s[0] == "hidden"]
        mart = [s for s in src if s[0] == "mart"]
        chance = [s for s in src if s[0] in CHANCE]
        stages = sorted({stage_of_area.get(s[2], s[2]) for s in fixed + hidden + mart if s[2]},
                        key=lambda x: STAGES.index(x) if x in STAGES else 9)
        rows[item] = dict(fixed=fixed, hidden=hidden, mart=mart, chance=chance, stages=stages, src=src)

    # TMs: every TM item from jade_tm_items.h
    tm_items = re.findall(r"\[(ITEM_TM_\w+)\]\s*=\s*\{\s*\.name = ITEM_NAME\(\"(TM\d+)\"\)",
                          (ROOT / "src" / "data" / "jade_tm_items.h").read_text(encoding="utf-8"))
    write_report(rows, qrows, area, area_maps, stage_of_area, tm_items, item_names, unmapped, sources,
                 steps_per_letter, roll_steps, roll_chance)


def fmt_src(s):
    kind, origin, a, detail, qty = s
    j = " (Jade)" if origin == "jade" else ""
    q = f" x{qty}" if qty and qty > 1 else ""
    if kind in ("ball", "hidden", "gift", "mart"):
        return f"{kind}{j}: {a or detail}{q}"
    return f"{kind}{j}: {detail}{q}"


def write_report(rows, qrows, area, area_maps, stage_of_area, tm_items, item_names, unmapped, sources,
                 steps_per_letter, roll_steps, roll_chance):
    L = []
    w = L.append
    w("# Content audit: quests, places, items and TMs")
    w("")
    w("Generated by `jade/tools/content_audit.py` (re-run it after content changes). Stages: " +
      ", ".join(f"**{s}** = {STAGE_NOTE[s]}" for s in STAGES) + ". An area's stage is when it can first be reached; "
      "a quest's is when it can first be started; Jade's hidden places and Mirage spots count as late (soaring needs Fly). "
      "Kanto, Sevii and other maps this Emerald build never reaches are left out.")
    w("")

    # quests
    w("## 1. Quests")
    w("")
    cnt = collections.Counter((r["origin"], r["stage"]) for r in qrows)
    w("| | " + " | ".join(STAGES) + " | total |")
    w("|---|" + "---|" * (len(STAGES) + 1))
    for o in ("vanilla", "jade"):
        tot = sum(cnt[(o, s)] for s in STAGES)
        w(f"| {o} | " + " | ".join(str(cnt[(o, s)]) for s in STAGES) + f" | {tot} |")
    w("| all | " + " | ".join(str(cnt[("vanilla", s)] + cnt[("jade", s)]) for s in STAGES) + f" | {len(qrows)} |")
    w("")
    cats = collections.Counter((r["origin"], r["cat"]) for r in qrows)
    w("By kind: " + ", ".join(f"{o} {c} {n}" for (o, c), n in sorted(cats.items())) + ".")
    w("")
    for s in STAGES:
        w(f"**{s.title()}** ({STAGE_NOTE[s]}):")
        for o in ("vanilla", "jade"):
            names = [r["title"] for r in qrows if r["stage"] == s and r["origin"] == o]
            w(f"- {o} ({len(names)}): " + (", ".join(names) if names else "none"))
        w("")

    # areas
    w("## 2. Places: what each area has")
    w("")
    w("Q = quests touching the area (vanilla+Jade), S = static encounters (map scripts + placer), R = rogue report spot, "
      "T = trainers, I = item balls (vanilla+Jade), H = hidden items, G = script gifts, J = Jade objects, W = wild tables.")
    w("")
    for s in STAGES:
        w(f"### {s.title()} ({STAGE_NOTE[s]})")
        w("")
        w("| Area | Q | S | R | T | I | H | G | J | W |")
        w("|---|---|---|---|---|---|---|---|---|---|")
        for a, (st, _) in AREAS.items():
            if st != s:
                continue
            c = area[a]
            if not area_maps.get(a):
                continue
            w(f"| {a} | {c['quests_vanilla']}+{c['quests_jade']} | {c['statics'] + c['statics_jade']} | {c['rogue_spot']} | "
              f"{c['trainers']} | {c['items_vanilla']}+{c['items_jade']} | {c['hidden']} | "
              f"{c['gifts_vanilla'] + c['gifts_jade']} | {c['jade_objects']} | {c['wild']} |")
        w("")
    w("### Areas with no quest, no special encounter and no rogue spot")
    w("")
    w("Routes, caves and Jade places only (towns are left out). \"Plain\" means only trainers, items and wild Pokémon.")
    w("")
    for s in STAGES:
        plain = []
        for a, (st, _) in AREAS.items():
            if st != s or not area_maps.get(a) or any(k in a for k in SETTLEMENT_WORDS):
                continue
            c = area[a]
            if c["quests_vanilla"] + c["quests_jade"] + c["statics"] + c["statics_jade"] + c["rogue_spot"] == 0:
                extra = []
                if c["jade_objects"]:
                    extra.append(f"{c['jade_objects']} Jade objects")
                if c["trainers"] == 0:
                    extra.append("no trainers")
                if c["items_vanilla"] + c["items_jade"] + c["hidden"] == 0:
                    extra.append("no items")
                if c["wild"] == 0:
                    extra.append("no wild Pokémon")
                plain.append(a + (f" ({', '.join(extra)})" if extra else ""))
        w(f"- **{s}**: " + ("; ".join(plain) if plain else "none"))
    w("")

    # items
    def name(i):
        if i.startswith("ITEM_TM_"):
            return i[8:].replace("_", " ").title()
        return item_names.get(i, i)

    w("## 3. Items")
    w("")
    w("Sources: **ball** item ball, **hidden** hidden item (needs the Dowsing Machine or luck), **gift** a script gives it, "
      "**quest** a Jade quest giver, **mart** a shop sells it, **mail** Delibird's random letters, **holiday** the nurse on "
      "a date, **rogue** a rogue report's random reward, **race** a surf race prize, **pickup** the Pickup ability, "
      "**wild** held by a wild Pokémon (catch or Thief). Fixed = ball, gift or quest.")
    w("")
    groups = collections.defaultdict(list)
    for item, r in rows.items():
        g = item_group(item)
        if g:
            groups[g].append(item)
    for g, _ in KEY_GROUPS + [("TMs", None)]:
        if g == "TMs":
            continue
        items = sorted(groups.get(g, []), key=name)
        if not items:
            continue
        w(f"### {g}")
        w("")
        w("| Item | Fixed copies | Hidden | Shop | By chance only? | First stage | Sources |")
        w("|---|---|---|---|---|---|---|")
        for i in items:
            r = rows[i]
            nfixed = sum(s[4] or 1 for s in r["fixed"])
            only_chance = "**yes**" if not r["fixed"] and not r["hidden"] and not r["mart"] and r["chance"] else ""
            first = r["stages"][0] if r["stages"] else ("chance" if r["chance"] else "-")
            srcs = "; ".join(sorted({fmt_src(s) for s in r["src"]}))
            if len(srcs) > 260:
                srcs = srcs[:257] + "..."
            w(f"| {name(i)} | {nfixed} | {len(r['hidden'])} | {'yes' if r['mart'] else ''} | {only_chance} | {first} | {srcs} |")
        w("")

    w("### Every item found only by chance")
    w("")
    w("No item ball, gift, quest, hidden item or shop: only mail, holiday dates, rogue rewards, the surf race, Pickup "
      "or a wild Pokémon's held item. Berries are left out (berry trees are not counted). "
      f"Delibird brings one letter every {steps_per_letter:.0f} steps on average ({roll_chance}% of the rolls every "
      f"{roll_steps} steps); the mail odds in the tables are for the post-game mix of senders, with all of them met.")
    w("")
    by_kind = collections.defaultdict(list)
    for i, r in sorted(rows.items(), key=lambda kv: name(kv[0])):
        if (i.startswith("ITEM_TM_") or i.endswith("_BERRY") or r["fixed"] or r["hidden"] or r["mart"]
                or not r["chance"]):
            continue
        kinds = "+".join(sorted({s[0].replace("mail-once", "mail") for s in r["chance"]}))
        by_kind[kinds].append(name(i))
    for k, names in sorted(by_kind.items(), key=lambda kv: -len(kv[1])):
        w(f"- **{k}** ({len(names)}): " + ", ".join(names))
    w("")
    w("### Items found only as hidden items")
    w("")
    only_h = [f"{name(i)} ({', '.join(sorted({s[2] for s in r['hidden']}))})" for i, r in sorted(rows.items(), key=lambda kv: name(kv[0]))
              if r["hidden"] and not r["fixed"] and not r["mart"]]
    w(", ".join(only_h) if only_h else "none")
    w("")
    w("### Fixed finds by stage (balls, gifts, quests, hidden items; marts left out)")
    w("")
    w("| | " + " | ".join(STAGES) + " | no place |")
    w("|---|" + "---|" * (len(STAGES) + 1))
    for o in ("vanilla", "jade"):
        c = collections.Counter()
        for i, r in rows.items():
            for s_ in r["fixed"] + r["hidden"]:
                if s_[1] == o:
                    c[stage_of_area.get(s_[2], s_[2]) if s_[2] else "none"] += 1
        w(f"| {o} | " + " | ".join(str(c[x]) for x in STAGES) + f" | {c['none']} |")
    w("")

    # TMs
    w("## 4. TMs")
    w("")
    tm_rows = []
    for item, num in tm_items:
        r = rows.get(item)
        src = r["src"] if r else []
        tm_rows.append((num, item, src))
    nosrc = [(n, i) for n, i, s in tm_rows if not s]
    w(f"{len(tm_items)} TMs. With no source at all: **{len(nosrc)}**. "
      f"Sold in a shop: {sum(1 for n, i, s in tm_rows if any(x[0] == 'mart' for x in s))}. "
      f"Only hidden: {sum(1 for n, i, s in tm_rows if s and all(x[0] == 'hidden' for x in s))}. "
      f"More than one fixed copy: {sum(1 for n, i, s in tm_rows if sum(1 for x in s if x[0] in ('ball', 'gift', 'quest')) > 1)}.")
    w("")
    per_stage = collections.Counter()
    for n, i, s in tm_rows:
        st = sorted({stage_of_area.get(x[2], x[2]) for x in s if x[2]}, key=lambda v: STAGES.index(v) if v in STAGES else 9)
        per_stage[st[0] if st else ("chance" if s else "none")] += 1
    w("First found, by stage: " + ", ".join(f"{k} {per_stage[k]}" for k in STAGES + ["chance", "none"] if per_stage[k]) + ".")
    w("")
    w("| TM | Move | Sources |")
    w("|---|---|---|")
    for n, i, s in tm_rows:
        w(f"| {n} | {name(i)} | {'; '.join(sorted({fmt_src(x) for x in s})) or '**none**'} |")
    w("")
    w("## 5. Maps not counted")
    w("")
    hoenn_unmapped = sorted(m[4:] for m in unmapped if not re.match(
        r"MAP_(ROUTE([1-9]|1[0-9]|2[0-5])(_|$)|PALLET|VIRIDIAN|PEWTER|CERULEAN|VERMILION|LAVENDER|CELADON|FUCHSIA|SAFFRON|"
        r"CINNABAR|INDIGO|ONE_|TWO_|THREE_|FOUR_|FIVE_|SIX_|SEVEN_|MT_MOON|ROCK_TUNNEL|DIGLETTS|SEAFOAM|CERULEAN_CAVE|"
        r"VICTORY_ROAD_1F_FRLG|NAVEL_ROCK_\w*FRLG|BIRTH_ISLAND_EXTERIOR_FRLG|MT_EMBER|SAFARI_ZONE_NORTH_FRLG|"
        r"POKEMON_TOWER|SILPH|ROCKET|S_S_ANNE|SSANNE|POKEMON_MANSION|TRAINER_TOWER|POKEMON_LEAGUE_[A-Z]+S_ROOM|"
        r"POKEMON_LEAGUE_HALL|POKEMON_LEAGUE_CHAMPIONS|NAVEL_ROCK_1F|NAVEL_ROCK_SUMMIT|POWER_PLANT|VIRIDIAN_FOREST|UNDERGROUND_PATH|SEVII|NAVEL_ROCK_BASE)", m))
    w("Maps outside every area (indoor rooms of no area, unused or test maps; Kanto/Sevii left out): "
      + ", ".join(hoenn_unmapped[:200]) + (" ..." if len(hoenn_unmapped) > 200 else ""))
    w("")
    OUT.write_text("\n".join(L) + "\n", encoding="utf-8", newline="\n")
    print(OUT)


if __name__ == "__main__":
    main()

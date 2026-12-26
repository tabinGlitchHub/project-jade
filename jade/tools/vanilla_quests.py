"""The vanilla story's quests and requests, as entries for the quest page (G19-a, G19-g).

    py jade/tools/vanilla_quests.py            # check the catalogue against the maps and print a summary
    py jade/tools/vanilla_quests.py --write    # add the entries to jade/input/quests.json (ids already there are kept)
    py jade/tools/vanilla_quests.py --update   # also replace entries with the same id (loses edits made in the page)
    py jade/tools/vanilla_quests.py --md       # rewrite jade/docs/design/VANILLA_QUESTS.md (the overview)

Every chore in vanilla Emerald, and the ones Jade has already built, becomes a quest: the main story in chapters
(Main), one-off tasks with a condition or a job (Side), repeatable ones (Request). Each stage succeeds on a flag,
var or badge the vanilla scripts already set, so the quest engine only has to watch them: no vanilla scene is
rewritten. Free hand-outs with no task (talk once, get an item) are not quests; they are listed in GIFTS so every
one is accounted for.

Every quest is hidden in the PokéNav until it is acquired (user, 2026-12-22): a quest with an NPC giver is acquired
by talking to that NPC once its unlock conditions hold; one with an object giver ("item") by finding or using the
object; one with no giver (the Main chapters, deliveries) when its unlock conditions hold. Nothing shows up as an
unstarted task. Each quest's notes say when it is acquired.

Only a task that is left open counts (user, 2026-12-22): a talk that starts and finishes the job in the same
conversation (a coin guess, a phrase, a trial fought on the spot, a Pokémon shown that the player already has) is
never logged. The engine rule: when the acquiring talk or pick-up ends, the quest is added only if its last stage
is not already done. Carrying something to someone is a quest from the moment the player holds it (the meteorite,
the Scanner). Optional exploration that nobody asks for (the fossils, the braille) is not a quest. Both kinds are
listed in ONE_TALK and EXPLORATION, with the free hand-outs in GIFTS, so every vanilla chore is accounted for.
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAPS = ROOT / "data" / "maps"
QUESTS = ROOT / "jade" / "input" / "quests.json"
DOC = ROOT / "jade" / "docs" / "design" / "VANILLA_QUESTS.md"

_map_cache: dict[str, dict] = {}
PROBLEMS: list[str] = []


def mj(folder: str) -> dict:
    if folder not in _map_cache:
        p = MAPS / folder / "map.json"
        if not p.exists():
            PROBLEMS.append(f"no map folder {folder}")
            _map_cache[folder] = {"id": "MAP_" + folder.upper(), "object_events": []}
        else:
            _map_cache[folder] = json.loads(p.read_text(encoding="utf-8"))
    return _map_cache[folder]


def mid(folder: str) -> str:
    return mj(folder)["id"]


def npc(folder: str, key: str) -> dict:
    """A pointer to the map object whose script label or local id contains key."""
    objs = mj(folder).get("object_events", [])
    hits = [(i, o) for i, o in enumerate(objs, 1) if key in (o.get("script") or "") or key in (o.get("local_id") or "")]
    if not hits:
        PROBLEMS.append(f"{folder}: no object matching {key}")
        return {"map": mid(folder), "tiles": [], "mode": "tile"}
    i, o = hits[0]
    return {"map": mid(folder), "tiles": [[o["x"], o["y"]]], "mode": "tile", "obj": i, "objGfx": o.get("graphics_id", "")}


# ---------- condition helpers ----------
def F(flag, set_=True):
    return {"type": "flag", "flag": flag, "set": "set" if set_ else "not set"}


def V(var, op, value):
    return {"type": "varCmp", "var": var, "op": op, "value": value}


def B(n):
    return {"type": "badge", "count": n}


def Q(qid, state="done"):
    return {"type": "quest", "quest": qid, "state": state, "stage": 0}


def C(text):
    return {"type": "custom", "text": text}


def ITEM(item, qty=1):
    return {"type": "hasItem", "item": item, "qty": qty}


def MON(species, where="party or PC"):
    return {"type": "hasMon", "species": species, "where": where}


def TALK(folder, key):
    return {"type": "talkTo", "ptr": npc(folder, key)}


CLEAR = {"type": "gameClear"}


def allof(*items, note=""):
    return {"mode": "all", "items": list(items), "note": note}


def anyof(*items, note=""):
    return {"mode": "any", "items": list(items), "note": note}


def S(objective, folder, success, note=""):
    """A stage: objective, where (map folder), success condition (a list = all of)."""
    cond = success if isinstance(success, dict) and "mode" in success else allof(*(success if isinstance(success, list) else [success]))
    return {"objective": objective,
            "pointers": [{"map": mid(folder), "tiles": [], "mode": "tiles", "label": objective}] if folder else [],
            "success": cond, "fail": {"mode": "any", "items": [], "note": ""}, "cutscenes": [], "encounters": [],
            "note": note}


def R(items=(), money=0, mons=(), note=""):
    return {"items": [{"item": i, "qty": q} for i, q in items], "money": money,
            "mons": [{"species": s, "level": l} for s, l in mons], "unlockQuests": [], "note": note}


QUESTS_OUT: list[dict] = []
HOW: dict[str, str] = {}  # quest id -> when it is acquired, if not the giver's default


def OBJ(what, folder):
    """An object giver: the quest is acquired when the player finds or uses it."""
    return {"kind": "item", "what": what, "at": {"map": mid(folder), "tiles": [], "mode": "tile"}}


def acquired(giver, how="") -> str:
    if how:
        return f"In the log once acquired: {how}"
    if giver["kind"] == "existing":
        n = giver["npc"]
        o = next((m for m in _map_cache.values() if m["id"] == n["map"]), {"object_events": []})["object_events"]
        who = o[n["obj"] - 1].get("script", "").split("EventScript_")[-1] if n.get("obj") else "the giver"
        return (f"In the log once acquired: the player talks to {who} ({n['map']}) after it unlocks, and the talk "
                "ends with the task still open (done in the same talk: never listed).")
    if giver["kind"] == "item":
        return f"In the log once acquired: the player finds or uses {giver['what']} ({giver['at']['map']})."
    return "In the log once acquired: as soon as its unlock conditions hold."


def quest(qid, cat, title, summary, description, giver, unlock, stages, rewards, notes="", repeat=None,
          origin="vanilla", how=""):
    if isinstance(giver, tuple):
        giver = {"kind": "existing", "npc": npc(*giver)}
    elif giver is None:
        giver = {"kind": "none"}
    QUESTS_OUT.append({
        "id": qid, "category": cat, "title": title, "summary": summary, "description": description,
        "visibility": "hidden",  # hidden until acquired (see the module notes)
        "giver": giver,
        "unlock": unlock if isinstance(unlock, dict) else allof(*(unlock or [])),
        "pause": {"mode": "all", "items": [], "note": ""}, "pausable": False,
        "failable": False, "onFail": "restart_stage", "redoAfterFail": True,
        "repeat": repeat or {"mode": "none", "cooldownDays": 0},
        "fetch": None, "stages": stages, "rewards": rewards,
        "notes": (acquired(giver, how) + " " + ("Vanilla: the game's own scripts run all of this; the quest only tracks their flags. "
                   if origin == "vanilla" else "Jade: already built; the quest only tracks its flags. ") + notes).strip(),
        "origin": origin,
    })
    HOW[qid] = how


def prev(qid):
    return [Q(qid)]


# =====================================================================================================
# MAIN: the story, in chapters. Each chapter unlocks when the one before it is done.
# =====================================================================================================
M = "main"
quest("QUEST_MAIN_01_NEW_HOME", M, "A new home", "Move into Littleroot and meet Prof. Birch.",
      "You've just moved to Littleroot Town. Say hello to the neighbours, then find the professor.",
      None, [], [
          S("Meet the neighbours next door", "LittlerootTown", F("FLAG_ADVENTURE_STARTED")),
          S("Save Prof. Birch on Route 101", "Route101", F("FLAG_RESCUED_BIRCH")),
          S("Choose your first Pokémon", "LittlerootTown_ProfessorBirchsLab", F("FLAG_SYS_POKEMON_GET")),
      ], R(note="Your first Pokémon"), notes="Acquired at the start; the log itself opens with the PokéNav (G19-a).")

quest("QUEST_MAIN_02_RIVAL", M, "The professor's child", "Battle your rival on Route 103.",
      "Prof. Birch's child is out on Route 103. Go and find them.",
      None, prev("QUEST_MAIN_01_NEW_HOME"), [
          S("Battle your rival on Route 103", "Route103", F("FLAG_DEFEATED_RIVAL_ROUTE103")),
          S("Get the Pokédex from Prof. Birch", "LittlerootTown_ProfessorBirchsLab", F("FLAG_SYS_POKEDEX_GET")),
          S("Say goodbye to Mom in Littleroot", "LittlerootTown", V("VAR_LITTLEROOT_TOWN_STATE", ">=", 4)),
      ], R(items=[("ITEM_POKE_BALL", 5)], note="Pokédex"))

quest("QUEST_MAIN_03_DAD", M, "Dad's Gym", "Visit Dad at the Petalburg Gym.",
      "Your father Norman runs the Petalburg City Gym. Go and see him.",
      None, prev("QUEST_MAIN_02_RIVAL"), [
          S("Visit Dad at the Petalburg Gym", "PetalburgCity_Gym", F("FLAG_HIDE_PETALBURG_CITY_WALLY"),
            note="set when Dad sends you out with Wally"),
          S("Help Wally catch his first Pokémon", "Route102", V("VAR_PETALBURG_CITY_STATE", "≥", 3)),
      ], R(note="Dad's advice: get four badges before challenging him"))

quest("QUEST_MAIN_04_STONE_BADGE", M, "The Stone Badge", "Challenge Roxanne in Rustboro City.",
      "Head through Petalburg Woods to Rustboro City and its Gym.",
      None, prev("QUEST_MAIN_03_DAD"), [
          S("Help the Devon researcher in Petalburg Woods", "PetalburgWoods", F("FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT")),
          S("Beat Roxanne at the Rustboro Gym", "RustboroCity_Gym", F("FLAG_BADGE01_GET")),
      ], R(items=[("ITEM_TM_ROCK_TOMB", 1)], note="Stone Badge"))

quest("QUEST_MAIN_05_DEVON_GOODS", M, "The stolen Devon Goods", "Get the Devon Goods back from Team Aqua.",
      "A Team Aqua grunt stole a Devon researcher's package and ran toward Rusturf Tunnel.",
      None, prev("QUEST_MAIN_04_STONE_BADGE"), [
          S("Chase the thief into Rusturf Tunnel", "RusturfTunnel", F("FLAG_RECOVERED_DEVON_GOODS"),
            note="Mr. Briney's Peeko is rescued here too"),
          S("Return the goods to the Devon researcher", "RustboroCity", F("FLAG_RETURNED_DEVON_GOODS")),
          S("Meet the president of Devon", "RustboroCity_DevonCorp_3F", F("FLAG_RECEIVED_POKENAV")),
      ], R(items=[("ITEM_GREAT_BALL", 1)], note="PokéNav; two errands from Mr. Stone (chapters 6 and 7)"))

quest("QUEST_MAIN_06_LETTER", M, "A letter for Steven", "Take Mr. Stone's letter to Steven in Dewford.",
      "Mr. Stone's son Steven is exploring Granite Cave near Dewford Town. Mr. Briney can sail you there.",
      None, prev("QUEST_MAIN_05_DEVON_GOODS"), [
          S("Sail to Dewford with Mr. Briney", "DewfordTown", F("FLAG_MR_BRINEY_SAILING_INTRO")),
          S("Beat Brawly at the Dewford Gym", "DewfordTown_Gym", F("FLAG_BADGE02_GET")),
          S("Give the letter to Steven in Granite Cave", "GraniteCave_StevensRoom", F("FLAG_DELIVERED_STEVEN_LETTER")),
      ], R(items=[("ITEM_TM_STEEL_WING", 1), ("ITEM_TM_POWER_UP_PUNCH", 1)], note="Knuckle Badge"))

quest("QUEST_MAIN_07_DEVON_PARTS", M, "Parts for Capt. Stern", "Deliver the Devon Parts in Slateport.",
      "Capt. Stern at Slateport's Oceanic Museum is waiting for Devon's parts.",
      None, prev("QUEST_MAIN_06_LETTER"), [
          S("Deliver the parts at the Oceanic Museum", "SlateportCity_OceanicMuseum_2F", F("FLAG_DELIVERED_DEVON_GOODS"),
            note="Team Aqua and Archie show up"),
          S("Battle your rival on Route 110", "Route110", V("VAR_ROUTE110_STATE", "≥", 1)),
      ], R(items=[("ITEM_DOWSING_MACHINE", 1)]))

quest("QUEST_MAIN_08_DYNAMO_BADGE", M, "The Dynamo Badge", "Challenge Wattson in Mauville City.",
      "Mauville City's Gym Leader Wattson is next.",
      None, prev("QUEST_MAIN_07_DEVON_PARTS"), [
          S("Battle Wally outside the Mauville Gym", "MauvilleCity", F("FLAG_DEFEATED_WALLY_MAUVILLE")),
          S("Beat Wattson at the Mauville Gym", "MauvilleCity_Gym", F("FLAG_BADGE03_GET")),
      ], R(items=[("ITEM_TM_SHOCK_WAVE", 1)], note="Dynamo Badge"))

quest("QUEST_MAIN_09_CHIMNEY", M, "Trouble at Mt. Chimney", "Stop Team Magma's plan for the volcano.",
      "Team Magma took Prof. Cozmo's meteorite. They're heading for Mt. Chimney.",
      None, prev("QUEST_MAIN_08_DYNAMO_BADGE"), [
          S("Follow Team Magma to Meteor Falls", "MeteorFalls_1F_1R", F("FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA")),
          S("Stop Maxie at the top of Mt. Chimney", "MtChimney", F("FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY")),
          S("Take the meteorite from the machine", "MtChimney", F("FLAG_RECEIVED_METEORITE")),
      ], R(items=[("ITEM_METEORITE", 1)], note="Return it to Prof. Cozmo: QUEST_SIDE_COZMO"))

quest("QUEST_MAIN_10_HEAT_BADGE", M, "The Heat Badge", "Challenge Flannery in Lavaridge Town.",
      "Down the mountain, Lavaridge Town's Gym is run by Flannery.",
      None, prev("QUEST_MAIN_09_CHIMNEY"), [
          S("Beat Flannery at the Lavaridge Gym", "LavaridgeTown_Gym_1F", F("FLAG_BADGE04_GET")),
          S("Get the Go-Goggles from your rival", "LavaridgeTown", F("FLAG_RECEIVED_GO_GOGGLES")),
      ], R(items=[("ITEM_TM_OVERHEAT", 1), ("ITEM_GO_GOGGLES", 1)], note="Heat Badge; the desert is open"))

quest("QUEST_MAIN_11_BALANCE_BADGE", M, "Dad's challenge", "Challenge Norman in Petalburg City.",
      "With four badges, Dad will accept your challenge.",
      None, prev("QUEST_MAIN_10_HEAT_BADGE"), [
          S("Beat Dad at the Petalburg Gym", "PetalburgCity_Gym", F("FLAG_BADGE05_GET")),
          S("Visit Wally's family", "PetalburgCity_WallysHouse", F("FLAG_RECEIVED_HM_SURF"),
            note="Jade: no HMs; Surf works by itself after this badge (goal 15)"),
      ], R(items=[("ITEM_TM_FACADE", 1)], note="Balance Badge; Surf"))

quest("QUEST_MAIN_12_WEATHER", M, "The Weather Institute", "Team Aqua has taken over the Weather Institute.",
      "North on Route 119, Team Aqua is after the Weather Institute's research.",
      None, prev("QUEST_MAIN_11_BALANCE_BADGE"), [
          S("Drive Team Aqua out of the Weather Institute", "Route119_WeatherInstitute_2F", F("FLAG_RECEIVED_CASTFORM")),
          S("Battle your rival on Route 119", "Route119", F("FLAG_RECEIVED_HM_FLY"),
            note="Jade: Fly works by itself after the 6th badge"),
      ], R(mons=[("SPECIES_CASTFORM", 25)], note="Castform; Fly"))

quest("QUEST_MAIN_13_FEATHER_BADGE", M, "The Feather Badge", "Get past the invisible Pokémon in Fortree.",
      "Something invisible blocks the way to Fortree's Gym. Steven may know what it is.",
      None, prev("QUEST_MAIN_12_WEATHER"), [
          S("Find Steven on Route 120", "Route120", F("FLAG_RECEIVED_DEVON_SCOPE")),
          S("Reveal the Kecleon in Fortree", "FortreeCity", F("FLAG_KECLEON_FLED_FORTREE")),
          S("Beat Winona at the Fortree Gym", "FortreeCity_Gym", F("FLAG_BADGE06_GET")),
      ], R(items=[("ITEM_TM_AERIAL_ACE", 1), ("ITEM_DEVON_SCOPE", 1)], note="Feather Badge"))

quest("QUEST_MAIN_14_ORBS", M, "The orbs of Mt. Pyre", "Team Aqua and Team Magma want Mt. Pyre's orbs.",
      "In Lilycove, Team Aqua blocks a cave. Both teams are heading for Mt. Pyre.",
      None, prev("QUEST_MAIN_13_FEATHER_BADGE"), [
          S("Meet your rival in Lilycove", "LilycoveCity", F("FLAG_MET_RIVAL_LILYCOVE")),
          S("Reach the summit of Mt. Pyre", "MtPyre_Summit", F("FLAG_RECEIVED_RED_OR_BLUE_ORB")),
      ], R(items=[("ITEM_MAGMA_EMBLEM", 1)]))

quest("QUEST_MAIN_15_MAGMA_HIDEOUT", M, "Team Magma's hideout", "Stop Maxie from waking Groudon.",
      "The Magma Emblem opens a hidden way on Jagged Pass.",
      None, prev("QUEST_MAIN_14_ORBS"), [
          S("Find the hideout on Jagged Pass", "JaggedPass", F("FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS")),
          S("Reach Groudon before Maxie does", "MagmaHideout_4F", F("FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT"),
            note="Jade: Zorua meeting 6 (QUEST_ZORUA_6) happens at Tabitha"),
      ], R())

quest("QUEST_MAIN_16_AQUA_HIDEOUT", M, "Team Aqua's hideout", "Raid Team Aqua's base in Lilycove.",
      "With the guards gone, Team Aqua's cave in Lilycove is open.",
      None, prev("QUEST_MAIN_15_MAGMA_HIDEOUT"), [
          S("Search the Aqua Hideout", "AquaHideout_B2F", F("FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE")),
      ], R(note="The Master Ball is hidden here"))

quest("QUEST_MAIN_17_MIND_BADGE", M, "The Mind Badge", "Challenge Tate and Liza in Mossdeep City.",
      "Mossdeep City's twin leaders, and trouble at the Space Center.",
      None, prev("QUEST_MAIN_16_AQUA_HIDEOUT"), [
          S("Beat Tate and Liza at the Mossdeep Gym", "MossdeepCity_Gym", F("FLAG_BADGE07_GET")),
          S("Stop Team Magma at the Space Center", "MossdeepCity_SpaceCenter_2F", F("FLAG_DEFEATED_MAGMA_SPACE_CENTER")),
          S("Visit Steven at home", "MossdeepCity_StevensHouse", F("FLAG_RECEIVED_HM_DIVE"),
            note="Jade: Dive works by itself after this badge"),
      ], R(items=[("ITEM_TM_CALM_MIND", 1)], note="Mind Badge; Dive"))

quest("QUEST_MAIN_18_SEAFLOOR", M, "The Seafloor Cavern", "Stop Archie from waking Kyogre.",
      "Team Aqua's submarine went down near Route 128.",
      None, prev("QUEST_MAIN_17_MIND_BADGE"), [
          S("Dive into the Seafloor Cavern", "SeafloorCavern_Room9", F("FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN")),
      ], R())

quest("QUEST_MAIN_19_SOOTOPOLIS", M, "Sootopolis in crisis", "Groudon and Kyogre are fighting in Sootopolis.",
      "The weather has gone wild. Steven and Wallace are in Sootopolis City.",
      None, prev("QUEST_MAIN_18_SEAFLOOR"), [
          S("Go to Sootopolis City", "SootopolisCity", F("FLAG_LEGENDARIES_IN_SOOTOPOLIS")),
          S("Climb Sky Pillar", "SkyPillar_Top", F("FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE"),
            note="Jade: Rayquaza lies wounded; Zorua stands in for it (Zorua meeting 7)"),
          S("Talk to Wallace in Sootopolis", "SootopolisCity", F("FLAG_RECEIVED_HM_WATERFALL"),
            note="Jade: Waterfall works by itself after the 8th badge"),
      ], R())

quest("QUEST_MAIN_20_RAIN_BADGE", M, "The Rain Badge", "Challenge Juan in Sootopolis City.",
      "The last Gym is open again.",
      None, prev("QUEST_MAIN_19_SOOTOPOLIS"), [
          S("Beat Juan at the Sootopolis Gym", "SootopolisCity_Gym_1F", F("FLAG_BADGE08_GET")),
      ], R(items=[("ITEM_TM_WATER_PULSE", 1)], note="Rain Badge"))

quest("QUEST_MAIN_21_LEAGUE", M, "The Pokémon League", "Cross Victory Road and challenge the League.",
      "Ever Grande City's Pokémon League is the last step.",
      None, prev("QUEST_MAIN_20_RAIN_BADGE"), [
          S("Battle Wally in Victory Road", "VictoryRoad_1F", F("FLAG_DEFEATED_WALLY_VICTORY_ROAD"),
            note="Jade: Zorua catches itself at the exit (Zorua meeting 8)"),
          S("Beat the Elite Four and the Champion", "EverGrandeCity_ChampionsRoom", CLEAR,
            note="Jade: the champion is picked at random (goal 11)"),
      ], R(note="Champion title; the post-game"))

# =====================================================================================================
# SIDE: one-off tasks
# =====================================================================================================
SD = "side"
quest("QUEST_SIDE_COZMO", SD, "Deliver the meteorite", "Take the meteorite back to Prof. Cozmo in Fallarbor Town.",
      "You took the meteorite out of Team Magma's machine on Mt. Chimney. It belongs to Prof. Cozmo, who lives in "
      "Fallarbor Town.",
      None, [F("FLAG_RECEIVED_METEORITE")], [
          S("Give the meteorite to Prof. Cozmo in Fallarbor Town", "FallarborTown_CozmosHouse", F("FLAG_RECEIVED_TM_RETURN")),
      ], R(items=[("ITEM_TM_RETURN", 1), ("ITEM_MOON_STONE", 1)], note="Moon Stone: Jade gift (G3-j)"),
      how="the player takes the meteorite from the machine on Mt. Chimney (FLAG_RECEIVED_METEORITE).")

quest("QUEST_SIDE_PEEKO_TUNNEL", SD, "Wanda's boyfriend", "Help clear Rusturf Tunnel.",
      "Wanda's boyfriend is digging Rusturf Tunnel through by hand to reach her in Verdanturf.",
      ("RusturfTunnel", "WandasBoyfriend"), [F("FLAG_RECOVERED_DEVON_GOODS")], [
          S("Smash the boulder in Rusturf Tunnel", "RusturfTunnel", F("FLAG_RUSTURF_TUNNEL_OPENED"),
            note="Needs Rock Smash (QUEST: Mauville's Rock Smash guy, a free gift) and the 3rd badge"),
          S("See Wanda and her boyfriend reunited", "RusturfTunnel", F("FLAG_RECEIVED_HM_STRENGTH")),
      ], R(items=[("ITEM_TM_STRENGTH", 1)]))

quest("QUEST_SIDE_NEW_MAUVILLE", SD, "The generator under Mauville", "Turn off New Mauville's generator.",
      "Wattson's old generator under the city is running wild. He gives you the key.",
      ("MauvilleCity", "Wattson"), [F("FLAG_BADGE05_GET")], [  # he hands over the Basement Key as he asks
          S("Switch off the generator in New Mauville", "NewMauville_Inside", V("VAR_NEW_MAUVILLE_STATE", "≥", 2)),
          S("Tell Wattson", "MauvilleCity", F("FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON")),
      ], R(items=[("ITEM_TM_THUNDERBOLT", 1), ("ITEM_ELECTIRIZER", 1)], note="Electirizer: Jade gift (G3-j)"))

quest("QUEST_SIDE_TRICK_HOUSE", SD, "The Trick House", "Solve the Trick Master's eight puzzles.",
      "The Trick Master on Route 110 hides a new puzzle every time you earn a badge.",
      ("Route110_TrickHouseEntrance", "TrickMaster"), [F("FLAG_LANDMARK_TRICK_HOUSE")],
      [S(f"Solve Trick House puzzle {n}", "Route110_TrickHouseEntrance", V("VAR_TRICK_HOUSE_LEVEL", "≥", n),
         note=f"Opens after badge {n}" + (". Jade gifts: Linking Cord after 1, King's Rock after 2, Dubious Disc after 3"
                                          if n == 1 else ""))
       for n in range(1, 9)],
      R(items=[("ITEM_RARE_CANDY", 1), ("ITEM_TIMER_BALL", 1), ("ITEM_HARD_STONE", 1), ("ITEM_SMOKE_BALL", 1),
               ("ITEM_TM_TAUNT", 1), ("ITEM_MAGNET", 1), ("ITEM_PP_MAX", 1)], note="Puzzle 8: a tent decoration"))

quest("QUEST_SIDE_SEASHORE_HOUSE", SD, "The Seashore House", "Beat the three trainers in the Seashore House.",
      "The owner of the Seashore House on Route 109 rewards anyone who beats his three regulars.",
      ("Route109_SeashoreHouse", "Owner"), [], [
          S("Beat the three trainers", "Route109_SeashoreHouse", F("FLAG_DEFEATED_SEASHORE_HOUSE")),
          S("Talk to the owner", "Route109_SeashoreHouse", F("FLAG_RECEIVED_6_SODA_POP")),
      ], R(items=[("ITEM_SODA_POP", 6)]),
      how="the owner tells the player about his three regulars, and they are not all beaten yet.")

quest("QUEST_SIDE_WINGULL_MAIL", SD, "Wingull's errand", "See whether the Wingull delivered its letter.",
      "A boy in Fortree sent his Wingull to Mossdeep with a letter.",
      ("FortreeCity_House4", "Boy"), [], [  # he sends it off in that talk: FLAG_WINGULL_SENT_ON_ERRAND
          S("Find the Wingull in Mossdeep", "MossdeepCity_House2", F("FLAG_WINGULL_DELIVERED_MAIL")),
          S("Tell the boy in Fortree", "FortreeCity_House4", F("FLAG_RECEIVED_MENTAL_HERB")),
      ], R(items=[("ITEM_MENTAL_HERB", 1)]))

quest("QUEST_SIDE_COIN_CASE", SD, "Harbor Mail for a Coin Case", "Bring a Harbor Mail to the woman in Mauville.",
      "A woman in Mauville wants a Harbor Mail and will trade her Coin Case for it.",
      ("MauvilleCity_House2", "Woman"), [], [
          S("Bring her a Harbor Mail", "MauvilleCity_House2", F("FLAG_RECEIVED_COIN_CASE"),
            note="A Harbor Mail is on the Abandoned Ship and in Trick House puzzle 2"),
      ], R(items=[("ITEM_COIN_CASE", 1)]),
      how="the woman asks for a Harbor Mail and the player has none to give.")

quest("QUEST_SIDE_GIGA_DRAIN", SD, "A Grass-type lover", "Show the girl on Route 123 a Grass-type Pokémon.",
      "A girl on Route 123 loves Grass-type Pokémon.",
      ("Route123", "GigaDrainGirl"), [], [
          S("Show her a Grass-type Pokémon in your party", "Route123", F("FLAG_RECEIVED_TM_GIGA_DRAIN")),
      ], R(items=[("ITEM_TM_GIGA_DRAIN", 1)]),
      how="the girl asks to see a Grass-type Pokémon and there is none in the party.")

quest("QUEST_SIDE_FAN_CLUB", SD, "The Fan Club chairman", "Impress the Pokémon Fan Club chairman.",
      "The chairman of Slateport's Pokémon Fan Club gives scarves to Pokémon in great condition, and a bell to a "
      "Pokémon that loves its trainer.",
      ("SlateportCity_PokemonFanClub", "Chairman"), [], [
          S("Show a Pokémon with high Cool condition", "SlateportCity_PokemonFanClub", F("FLAG_RECEIVED_RED_SCARF")),
          S("Show a Pokémon with high Beauty condition", "SlateportCity_PokemonFanClub", F("FLAG_RECEIVED_BLUE_SCARF")),
          S("Show a Pokémon with high Cute condition", "SlateportCity_PokemonFanClub", F("FLAG_RECEIVED_PINK_SCARF")),
          S("Show a Pokémon with high Smart condition", "SlateportCity_PokemonFanClub", F("FLAG_RECEIVED_GREEN_SCARF")),
          S("Show a Pokémon with high Tough condition", "SlateportCity_PokemonFanClub", F("FLAG_RECEIVED_YELLOW_SCARF")),
          S("Show the woman a Pokémon that loves you", "SlateportCity_PokemonFanClub", F("FLAG_RECEIVED_SOOTHE_BELL")),
      ], R(items=[("ITEM_RED_SCARF", 1), ("ITEM_BLUE_SCARF", 1), ("ITEM_PINK_SCARF", 1), ("ITEM_GREEN_SCARF", 1),
                  ("ITEM_YELLOW_SCARF", 1), ("ITEM_SOOTHE_BELL", 1)]),
      notes="The stages can be done in any order. Each stage that the lead Pokémon already meets is done in the talk "
            "that acquires the quest; the rest stay open.",
      how="the chairman (or the Soothe Bell woman) is shown a Pokémon that doesn't qualify yet.")

quest("QUEST_SIDE_SHELL_BELL", SD, "Salt and shells", "Bring 4 Shoal Salt and 4 Shoal Shells to the old man.",
      "An old man in Shoal Cave makes Shell Bells from the cave's salt and shells. The deep rooms only open at low tide.",
      ("ShoalCave_LowTideEntranceRoom", "ShellBellExpert"), [], [
          S("Collect 4 Shoal Salt", "ShoalCave_LowTideInnerRoom", ITEM("ITEM_SHOAL_SALT", 4)),
          S("Collect 4 Shoal Shells", "ShoalCave_LowTideInnerRoom", ITEM("ITEM_SHOAL_SHELL", 4)),
          S("Bring them to the old man", "ShoalCave_LowTideEntranceRoom", C("he makes a Shell Bell")),
      ], R(items=[("ITEM_SHELL_BELL", 1)]),
      how="the old man asks for 4 Shoal Salt and 4 Shoal Shells and the player doesn't have them.",
      notes="The salt and shells come back every day, so he can make more: after the first, it could become a request.")

quest("QUEST_SIDE_CONTESTS", SD, "Contest star", "Win the Master Rank in every contest category.",
      "Lilycove's Contest Hall runs contests in five categories, from Normal Rank up to Master Rank. Win a Master "
      "Rank contest and the museum asks for your Pokémon's portrait.",
      ("LilycoveCity_LilycoveMuseum_1F", "Curator"), [], [
          S("Win a Master Rank Cool contest", "LilycoveCity_ContestHall", F("FLAG_COOL_PAINTING_MADE")),
          S("Win a Master Rank Beauty contest", "LilycoveCity_ContestHall", F("FLAG_BEAUTY_PAINTING_MADE")),
          S("Win a Master Rank Cute contest", "LilycoveCity_ContestHall", F("FLAG_CUTE_PAINTING_MADE")),
          S("Win a Master Rank Smart contest", "LilycoveCity_ContestHall", F("FLAG_SMART_PAINTING_MADE")),
          S("Win a Master Rank Tough contest", "LilycoveCity_ContestHall", F("FLAG_TOUGH_PAINTING_MADE")),
          S("Visit the museum curator", "LilycoveCity_LilycoveMuseum_2F", F("FLAG_RECEIVED_GLASS_ORNAMENT")),
      ], R(items=[("ITEM_POKEBLOCK_CASE", 1)], note="Glass Ornament decoration"),
      notes="The painting stages can be done in any order. Jade: Lisia's introduction is its own quest.",
      how="the museum curator takes the player up to the empty 2F and asks for paintings to fill it.")

quest("QUEST_SIDE_ABANDONED_SHIP", SD, "The Scanner", "Bring the Abandoned Ship's Scanner to Capt. Stern.",
      "You found a Scanner in the Abandoned Ship's flooded rooms. Capt. Stern would like to see it.",
      OBJ("the Scanner in the Abandoned Ship's hidden rooms (picking it up)", "AbandonedShip_HiddenFloorRooms"), [], [
          S("Give it to Capt. Stern at Slateport Harbor", "SlateportCity_Harbor", F("FLAG_EXCHANGED_SCANNER")),
      ], R(note="Deep Sea Tooth or Deep Sea Scale (your choice)"),
      how="the player picks up the Scanner (FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_2_SCANNER). Nobody asks for "
          "it first: Capt. Stern only brings it up when the player already holds it.")

quest("QUEST_SIDE_HOENN_DEX", SD, "Complete the Hoenn Pokédex", "Catch every Pokémon of the Hoenn Pokédex.",
      "Prof. Birch rates your Pokédex. Someone in Lilycove has a prize for a complete one.",
      None, [F("FLAG_SYS_POKEDEX_GET")], [
          S("Catch all the Hoenn Pokémon", "", C("Hoenn Pokédex complete (HasAllHoennMons)")),
          S("Visit the game designer in Lilycove's Cove Lily Motel", "LilycoveCity_CoveLilyMotel_2F", C("the Diploma is shown")),
      ], R(note="Diploma"),
      how="Prof. Birch hands over the Pokédex and asks the player to fill it (FLAG_SYS_POKEDEX_GET).")

quest("QUEST_SIDE_REGIS", SD, "The Sealed Chamber", "Solve the braille puzzles and wake the three giants.",
      "Underwater off Route 134, the Sealed Chamber's walls are written in braille.",
      OBJ("the braille on the Sealed Chamber's walls (reading it)", "SealedChamber_OuterRoom"), [], [
          S("Open the doors in the Sealed Chamber", "SealedChamber_InnerRoom", F("FLAG_REGI_DOORS_OPENED")),
          S("Solve the Desert Ruins puzzle", "DesertRuins", F("FLAG_SYS_REGIROCK_PUZZLE_COMPLETED")),
          S("Solve the Island Cave puzzle", "IslandCave", F("FLAG_SYS_BRAILLE_REGICE_COMPLETED")),
          S("Solve the Ancient Tomb puzzle", "AncientTomb", F("FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED")),
      ], R(note="Regirock, Regice and Registeel can be met"),
      notes="Kept as a quest although nobody asks for it (user, 2026-12-22).",
      how="the player reads the braille in the Sealed Chamber's outer room.")

quest("QUEST_SIDE_WEATHER_LEGENDS", SD, "Abnormal weather", "Find Groudon and Kyogre again.",
      "After the League, the Weather Institute tracks strange weather around Hoenn: the sign of Groudon or Kyogre.",
      ("Route119_WeatherInstitute_2F", "Scientist"), [CLEAR], [
          S("Find Kyogre in the Marine Cave", "MarineCave_End", anyof(F("FLAG_DEFEATED_KYOGRE"), C("Kyogre caught"))),
          S("Find Groudon in the Terra Cave", "TerraCave_End", anyof(F("FLAG_DEFEATED_GROUDON"), C("Groudon caught"))),
      ], R(), notes="The caves move with the weather report (VAR_ABNORMAL_WEATHER_LOCATION).")

quest("QUEST_SIDE_FRONTIER", SD, "The Battle Frontier", "Earn the Frontier Brains' symbols.",
      "Scott invites you to the Battle Frontier. He rewards trainers who earn the Brains' symbols.",
      ("BattleFrontier_ScottsHouse", "Scott"), [CLEAR], [
          S("Visit Scott at the Battle Frontier", "BattleFrontier_ScottsHouse", C("met Scott at his house")),
          S("Earn all seven silver symbols", "BattleFrontier_ScottsHouse", F("FLAG_RECEIVED_SILVER_SHIELD")),
          S("Earn all seven gold symbols", "BattleFrontier_ScottsHouse", F("FLAG_RECEIVED_GOLD_SHIELD")),
      ], R(items=[("ITEM_LANSAT_BERRY", 1), ("ITEM_STARF_BERRY", 1)], note="Silver and Gold Shield decorations"))

for tid, title, who, want, get, folder, key, unl in [
    ("SEEDOT", "Ralts for Seedot", "a man in Rustboro", "SPECIES_RALTS", "Seedot (DOTS)", "RustboroCity_House1", "Trader", []),
    ("PLUSLE", "Volbeat for Plusle", "a girl in Fortree", "SPECIES_VOLBEAT", "Plusle (PLUSES)", "FortreeCity_House1", "Trader", []),
    ("HORSEA", "Bagon for Horsea", "a man in Pacifidlog", "SPECIES_BAGON", "Horsea (SEASOR)", "PacifidlogTown_House3", "Trader", []),
    ("MEOWTH", "Skitty for Meowth", "a woman at the Battle Frontier", "SPECIES_SKITTY", "Meowth (MEOWOW)", "BattleFrontier_Lounge6", "Trader", [CLEAR]),
]:
    quest(f"QUEST_SIDE_TRADE_{tid}", SD, title, f"Trade {want.replace('SPECIES_', '').title()} with {who}.",
          f"{who[0].upper() + who[1:]} would trade their {get} for a {want.replace('SPECIES_', '').title()}.",
          (folder, key), unl, [
              S(f"Catch a {want.replace('SPECIES_', '').title()}", "", MON(want)),
              S("Make the trade", folder, C(f"traded (the in-game trade INGAME_TRADE_{tid} is used up)")),
          ], R(note=get), how=f"{who} asks for a {want.replace('SPECIES_', '').title()}, the player agrees, and has "
                               "none to trade.")

# =====================================================================================================
# REQUESTS: repeatable
# =====================================================================================================
RQ = "request"
quest("QUEST_REQ_GLASS_WORKSHOP", RQ, "Ash for the glassblower", "Collect volcanic ash on Route 113 for glass.",
      "The glassblower on Route 113 turns volcanic ash into flutes and furniture. Collect ash in his Soot Sack by "
      "walking through the ashy grass.",
      ("Route113_GlassWorkshop", "GlassWorker"), [], [
          S("Collect ash and trade it for glass", "Route113", C("an item made (VAR_ASH_GATHER_COUNT spent)")),
      ], R(note="Blue/Yellow/Red/White/Black Flute, glass decorations"), repeat={"mode": "after_done", "cooldownDays": 0})

quest("QUEST_REQ_BIG_LOTAD", RQ, "The biggest Lotad", "Show the Sootopolis brothers a bigger Lotad or Seedot.",
      "Two brothers in Sootopolis keep records of the biggest Lotad and Seedot they've seen.",
      ("SootopolisCity_LotadAndSeedotHouse", "LotadBrother"), [], [
          S("Show a Lotad bigger than the record", "SootopolisCity_LotadAndSeedotHouse", C("new Lotad record")),
          S("Show a Seedot bigger than the record", "SootopolisCity_LotadAndSeedotHouse", C("new Seedot record")),
      ], R(items=[("ITEM_ELIXIR", 2)]), repeat={"mode": "after_done", "cooldownDays": 0},
      how="a brother asks to see a bigger one and the party has none that beats his record.")

quest("QUEST_REQ_LILYCOVE_LADY", RQ, "The favour lady", "Find the item the lady in Lilycove's Pokémon Center wants.",
      "When she is the favour lady, the lady in Lilycove's Pokémon Center asks for an item of a certain kind. Her wish "
      "changes after you help.",
      ("LilycoveCity_PokemonCenter_1F", "LilycoveLady"), [], [
          S("Bring her an item she likes", "LilycoveCity_PokemonCenter_1F", C("her favour is done (the favour lady's state)")),
      ], R(note="Depends on the wish"), repeat={"mode": "after_done", "cooldownDays": 0},
      how="she is the favour lady, the player agrees to help, and quits choosing without handing an item over. "
          "As the quiz lady or the contest lady she is always done in one talk (ONE_TALK).")

# =====================================================================================================
# JADE: already built
# =====================================================================================================
quest("QUEST_ROGUE_ZORUA", SD, "The fox who steals", "Get the TM case back from the thief.",
      "Something that looks like Mew stole your TM case on Route 102.",
      None, [V("VAR_JADE_ROGUE_ZORUA", "≥", 1)], [  # 1 = JADE_ROGUE_STOLEN: acquired at the theft
          S("Chase the thief from Route 102 to Petalburg Woods", "PetalburgWoods", V("VAR_JADE_ROGUE_ZORUA", "≥", 4)),
      ], R(note="the TM case"), origin="jade",
      notes="G10-a. The later Zorua meetings (ZORUA_ARC.md) are its next stages, or quests of their own.")

quest("QUEST_JADE_CHAMPION", M, "Champion duties", "Defend your title.",
      "As champion, the League calls you back to face challengers, and rogue reports come in.",
      None, [CLEAR], [
          S("Hold the champion title", "", {"mode": "all", "items": [{"type": "champion", "when": "now"}], "note": ""}),
      ], R(note="Champion perks (goal 11)"), origin="jade",
      notes="Goal 11. Rogue reports (G19-c) are their own quests.")

# =====================================================================================================
# Not quests: free hand-outs with no task. Listed so every vanilla chore is accounted for.
# =====================================================================================================
GIFTS = [
    ("Oldale Town", "Mart clerk", "Potion"), ("Littleroot Town", "Mom (later)", "Amulet Coin, S.S. Ticket"),
    ("Route 104", "Florist / boy / woman", "White Herb, TM Bullet Seed, Chesto Berry"),
    ("Route 104", "Pretty Petal shop", "Wailmer Pail (+ Jade Sun Stone)"),
    ("Petalburg Woods", "Girl", "Miracle Seed"), ("Rustboro City", "Cutter", "Cut (HM, now automatic)"),
    ("Rustboro City", "School teacher", "Quick Claw"), ("Rustboro City", "Ninja boy", "Premier Ball"),
    ("Rustboro City", "Mr. Stone (revisit)", "Exp. Share"), ("Route 116", "Devon employee", "Repeat Ball"),
    ("Dewford Town", "Fisherman", "Old Rod"), ("Dewford Town", "House man", "Silk Scarf"),
    ("Dewford Town", "Hall man", "TM Sludge Bomb"), ("Granite Cave", "Hiker", "Flash"),
    ("Route 109", "Girl", "Soft Sand"), ("Slateport City", "Clerk", "Powder Jar"),
    ("Slateport City", "Oceanic Museum grunt", "TM Thief"), ("Slateport Battle Tent", "Man", "TM Torment (Dark Pulse)"),
    ("Verdanturf Battle Tent", "Woman", "TM Attract"), ("Mauville City", "Rock Smash guy", "Rock Smash"),
    ("Mauville City", "Rydel", "Mach or Acro Bike"), ("Mauville Game Corner", "Clerk", "20 coins; starter dolls (coins)"),
    ("Route 111", "Aide", "TM Secret Power"), ("Route 113", "Gift (Jade)", "Cubone"),
    ("Route 114", "Gentleman", "TM Roar (Snarl)"), ("Route 114", "Fossil Maniac's brother", "TM Dig"),
    ("Route 114", "Lanette", "Lotad Doll"), ("Lavaridge Town", "Old woman", "Wynaut Egg"),
    ("Lavaridge Town", "Herb shop man", "Charcoal"), ("Route 118", "Fisherman", "Good Rod"),
    ("Fortree City", "Gym (Winona)", "TM Aerial Ace"), ("Mt. Pyre", "Woman", "Cleanse Tag"),
    ("Lilycove City", "Man", "TM Rest"), ("Mossdeep City", "Boy", "King's Rock"),
    ("Mossdeep City", "Fisherman", "Super Rod"), ("Mossdeep Space Center", "Man", "Sun Stone"),
    ("Mossdeep City", "Steven's house (post-game)", "Beldum"), ("Sootopolis City", "Black Belt", "TM Brick Break"),
    ("Sootopolis City", "Woman", "Wailmer Doll"), ("S.S. Tidal", "Man", "TM Snatch (Acrobatics)"),
    ("Shoal Cave", "Black Belt", "Focus Band"),
    ("Daily", "Route 111 girl, Route 114 man, Sootopolis Kiri, Contest Lobby, Berry Master", "a berry a day"),
    ("Post-game (Jade G3-i)", "Dad, Mr. Briney, Space Center, Mt. Pyre", "the four event tickets"),
]

# Not quests: tasks that start and finish in the same talk (user, 2026-12-22). (where, who, task, reward)
ONE_TALK = [
    ("Fortree City", "Woman (FortreeCity_House2)", "guess the hand with the coin three times running; a wrong guess "
     "ends the talk, and the next talk starts over", "TM Hidden Power"),
    ("Route 123", "Berry Master's wife", "say one of her five phrases (one a day)", "a rare berry per phrase"),
    ("Pacifidlog Town", "Fan Club brother (House2)", "he judges the lead Pokémon's friendship, once a week",
     "TM Return or TM Brutal Swing"),
    ("Route 111", "Victor Winstrate", "say yes and fight the four Winstrates back to back in one scene",
     "Macho Brace (from the family's house after)"),
    ("Lilycove Pokémon Center", "Quiz lady / contest lady", "answer her quiz, or give her Pokémon a Pokéblock",
     "her prize"),
    ("Route 118 to Southern Island (Jade)", "Latios and Latias, with Steven", "they carry the player to the island "
     "and one joins; nobody can leave before choosing (Steven stops them; no Fly or Teleport)", "Latios or Latias Lv30, "
     "Eon Flute"),
    ("Route 106 coast house (Jade)", "Black Belt Riki", "the 1v1 trial is fought in the talk; win or lose, there "
     "is no rematch", "his training (free if won)"),
]

# Not quests: optional exploration nobody asks for, and scenes that play by themselves (user, 2026-12-22).
EXPLORATION = [
    ("Mirage Tower", "take one of the two fossils; Devon in Rustboro revives it", "Lileep or Anorith"),
    ("Desert Underpass (post-game)", "dig up the fossil left behind; Devon revives it", "the other one"),
    ("Littleroot Town (post-game)", "Prof. Birch upgrades the Pokédex in a scene after the Hall of Fame",
     "National Pokédex"),
]

# Catalogue ids that were dropped: --update removes them from quests.json.
REMOVED = ["QUEST_SIDE_WINSTRATES", "QUEST_SIDE_FOSSIL", "QUEST_SIDE_SECOND_FOSSIL", "QUEST_SIDE_HIDDEN_POWER",
           "QUEST_SIDE_BERRY_WIFE", "QUEST_SIDE_NATIONAL_DEX", "QUEST_REQ_FANCLUB_TM", "QUEST_JADE_RIKI",
           "QUEST_JADE_LATI"]


def summary() -> str:
    by = {}
    for q in QUESTS_OUT:
        by.setdefault((q["origin"], q["category"]), []).append(q)
    return ", ".join(f"{o} {c}: {len(v)}" for (o, c), v in sorted(by.items()))


def write_md():
    lines = ["# The vanilla story as quests", "",
             "Generated by `py jade/tools/vanilla_quests.py --md` from the catalogue in that file (G19-g). Every chore in",
             "vanilla Emerald, and the ones Jade has already built, is a quest; each stage succeeds on a flag or var the game",
             "already sets, so no vanilla scene changes. `--write` adds them to `jade/input/quests.json` for the quest page.",
             "", "A quest shows in the PokéNav only once it is **acquired** (user, 2026-12-22): by talking to its NPC giver, by",
             "finding its object, or, for the Main chapters and deliveries, when its event happens. Nothing is listed as an",
             "unstarted task.", "",
             "Only a task **left open** counts (user, 2026-12-22). If the talk that would acquire a quest also finishes it",
             "(the player already has what is asked for), it is never listed: when that talk ends, the engine adds the quest",
             "only if its last stage is not done. Carrying something to someone is a quest from the moment the player holds",
             "it. Optional exploration nobody asks for is not a quest.", "",
             f"Counts: {summary()}; not quests: {len(ONE_TALK)} done in one talk, {len(EXPLORATION)} exploration or "
             f"scenes, {len(GIFTS)} free hand-outs.", ""]
    for cat, head in [("main", "Main"), ("side", "Side"), ("request", "Requests")]:
        lines += [f"## {head}", "", "| Id | Title | Appears when | Stages | Reward |", "|---|---|---|---|---|"]
        for q in QUESTS_OUT:
            if q["category"] != cat:
                continue
            st = "; ".join(s["objective"] for s in q["stages"])
            rw = ", ".join(i["item"].replace("ITEM_", "").replace("_", " ").title() for i in q["rewards"]["items"])
            rw = ", ".join(x for x in [rw, ", ".join(m["species"].replace("SPECIES_", "").title() for m in q["rewards"]["mons"]),
                                       q["rewards"]["note"]] if x)
            tag = " *(Jade)*" if q["origin"] == "jade" else ""
            rep = f" *({q['repeat']['mode']})*" if q["repeat"]["mode"] != "none" else ""
            g = q["giver"]
            if HOW.get(q["id"]):
                when = HOW[q["id"]]
            elif g["kind"] == "existing":
                o = next(m for m in _map_cache.values() if m["id"] == g["npc"]["map"])["object_events"][g["npc"]["obj"] - 1]
                when = "talk to " + o.get("script", "").split("EventScript_")[-1] + " (task left open)"
            elif g["kind"] == "item":
                when = g["what"]
            else:
                when = "the chapter before is done" if q["category"] == "main" and q["unlock"]["items"] and q["unlock"]["items"][0].get("type") == "quest" else ("the game starts" if not q["unlock"]["items"] else "its event happens")
            lines.append(f"| `{q['id']}` | {q['title']}{tag}{rep} | {when} | {st} | {rw} |")
        lines.append("")
    lines += ["## Not quests: done in one talk", "",
              "The task starts and finishes in the same conversation, so there is nothing to track.", "",
              "| Where | Who | Task | Reward |", "|---|---|---|---|"]
    lines += [f"| {a} | {b} | {c} | {d} |" for a, b, c, d in ONE_TALK]
    lines += ["", "## Not quests: exploration and scenes", "",
              "Optional, and nobody asks for it, or it plays by itself.", "",
              "| Where | What | Result |", "|---|---|---|"]
    lines += [f"| {a} | {b} | {c} |" for a, b, c in EXPLORATION]
    lines += ["", "## Not quests: free hand-outs", "",
              "Talk once, get it, no task. Listed so every vanilla chore is accounted for; they stay out of the log.", "",
              "| Where | Who | What |", "|---|---|---|"]
    lines += [f"| {a} | {b} | {c} |" for a, b, c in GIFTS]
    DOC.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


def main():
    args = sys.argv[1:]
    for p in PROBLEMS:
        print("PROBLEM:", p)
    print(f"{len(QUESTS_OUT)} quests ({summary()}); {len(GIFTS)} free gifts")
    if "--md" in args:
        write_md()
        print("wrote", DOC.relative_to(ROOT))
    if "--write" in args or "--update" in args:
        data = json.loads(QUESTS.read_text(encoding="utf-8")) if QUESTS.exists() else {"version": 1, "quests": [], "encounters": []}
        if "--update" in args:
            mine = {q["id"]: q for q in QUESTS_OUT}
            gone = [q.get("id") for q in data["quests"] if q.get("id") in REMOVED]
            data["quests"] = [mine.get(q.get("id"), q) for q in data["quests"] if q.get("id") not in REMOVED]
            if gone:
                print("removed", ", ".join(gone))
        have = {q.get("id") for q in data["quests"]}
        new = [q for q in QUESTS_OUT if q["id"] not in have]
        data["quests"].extend(new)
        QUESTS.write_text(json.dumps(data, indent=1, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
        print(f"added {len(new)} to {QUESTS.relative_to(ROOT)} ({len(QUESTS_OUT) - len(new)} already there)")
    return 1 if PROBLEMS else 0


if __name__ == "__main__":
    sys.exit(main())

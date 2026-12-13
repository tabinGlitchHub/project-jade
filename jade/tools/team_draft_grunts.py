"""Draft teams for the Team Aqua/Magma grunts and Wally (user request 2026-12-11). Rules: ROADMAP G5-j, G5-k.

Run: py jade/tools/team_draft_grunts.py [--write [--force]]
--write merges into jade/input/trainers.json, skipping trainers already there unless --force.

Grunts (every TRAINER_GRUNT_* an Emerald script uses):
- IVs and items (user, 2026-12-11; rules 4/5 are for gym leaders and the Elite Four only): grunts hold no
  items in any tier; IVs Easy 0 (automatic), Normal 15, Hard/Radical 20. Hard/Radical keep their EV spreads.
- Species (user, 2026-12-11): every Poochyena/Mightyena and Zubat/Golbat is replaced in all tiers, in turn, by
  Murkrow, Sneasel and Alolan Rattata, plus Qwilfish, Krabby and Carvanha for Aqua and Slugma, Houndour and Cacnea for Magma,
  evolved as far as the level allows (Normal too), never repeating a species in a team.
- Normal: the vanilla team with those swaps, no EVs.
- Hard: the vanilla Pokemon +10% (evolved where that level allows it) plus one of the team's own type;
  Radical: two. Ace = vanilla ace +10%, added Pokemon ace-1 and ace-2. At most 2 off-type (rule 8):
  Aqua is Water, Magma is Fire/Ground.
Wally:
- Mauville: Ralts; Hard/Radical use his manga Kirlia (Ruru) and Radical adds the Kecleon he catches.
- Victory Road (VR_1) is a first fight: ace +10%. VR_2 is post-game (after the Hall of Fame): Roxanne's
  Rematch 1 curve shifted by the vanilla gap, like the leaders' rematches, and Radical has Latios at ace+1
  (Claude's pick: no source gives Wally a legendary). VR_3-VR_5 are unreachable and get no teams.
- Hard/Radical: his manga (Kirlia, Kecleon, Roselia, Cacturne, Flygon) and Masters (Gallade, shiny
  Gardevoir, Delcatty, Altaria) Pokemon.
"""
from __future__ import annotations

import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade as J  # noqa: E402
from team_draft import S, N, OFF, SPOFF, up10, vanilla_blocks, TEAMS, PARTY, ROX, HARD_T, RAD_T  # noqa: E402
from team_draft_story import conv, EV, BULK, SBULK  # noqa: E402

SPEC = "252 0 0 252 4 0"
FAST_SP = "0 0 0 252 4 252"

# Species -> (stage, level it becomes the next stage); grunts in Hard/Radical evolve as far as the level allows.
EVO = {"POOCHYENA": ("MIGHTYENA", 18), "ZUBAT": ("GOLBAT", 22), "CARVANHA": ("SHARPEDO", 30),
       "WAILMER": ("WAILORD", 40), "TENTACOOL": ("TENTACRUEL", 30), "NUMEL": ("CAMERUPT", 33),
       "BALTOY": ("CLAYDOL", 36), "HOUNDOUR": ("HOUNDOOM", 24), "SLUGMA": ("MAGCARGO", 38),
       "CACNEA": ("CACTURNE", 32), "RATTATA_ALOLA": ("RATICATE_ALOLA", 20), "KRABBY": ("KINGLER", 28)}


def evolve(sp: str, lvl: int) -> str:
    while sp in EVO and lvl >= EVO[sp][1]:
        sp = EVO[sp][0]
    return sp


def band(lvl: int) -> str:
    return "A" if lvl < 18 else "B" if lvl < 30 else "C"


# G[species][band] = (Hard set, Radical set)
G = {
    "POOCHYENA": {"A": (S("POOCHYENA", "Oran Berry", "Quick Feet", "Jolly", OFF, "Bite/Tackle/Howl/Sand Attack"),
                        S("POOCHYENA", "Focus Sash", "Quick Feet", "Jolly", OFF, "Bite/Sucker Punch/Howl/Sand Attack"))},
    "MIGHTYENA": {"B": (S("MIGHTYENA", "Black Glasses", "Intimidate", "Jolly", OFF, "Bite/Take Down/Roar/Sand Attack"),
                        S("MIGHTYENA", "Life Orb", "Moxie", "Jolly", OFF, "Crunch/Sucker Punch/Play Rough/Swagger")),
                  "C": (S("MIGHTYENA", "Black Glasses", "Intimidate", "Jolly", OFF, "Crunch/Sucker Punch/Take Down/Roar"),
                        EV["mightyena_er"])},
    "ZUBAT": {"A": (S("ZUBAT", "Oran Berry", "Inner Focus", "Jolly", OFF, "Leech Life/Supersonic/Astonish/Bite"),
                    S("ZUBAT", "Eviolite", "Infiltrator", "Jolly", OFF, "Leech Life/Confuse Ray/Bite/Wing Attack")),
              "B": (S("ZUBAT", "Sharp Beak", "Inner Focus", "Jolly", OFF, "Wing Attack/Bite/Supersonic/Leech Life"),
                    S("ZUBAT", "Eviolite", "Infiltrator", "Jolly", OFF, "Wing Attack/Poison Fang/Confuse Ray/Super Fang"))},
    "GOLBAT": {"B": (S("GOLBAT", "Sharp Beak", "Inner Focus", "Jolly", OFF, "Wing Attack/Poison Fang/Bite/Confuse Ray"),
                     S("GOLBAT", "Eviolite", "Infiltrator", "Jolly", OFF, "Cross Poison/Wing Attack/Confuse Ray/Super Fang")),
               "C": (S("GOLBAT", "Sharp Beak", "Inner Focus", "Jolly", OFF, "Cross Poison/Wing Attack/Bite/Confuse Ray"),
                     S("GOLBAT", "Eviolite", "Infiltrator", "Jolly", OFF, "Cross Poison/Brave Bird/Super Fang/Taunt"))},
    "CARVANHA": {"A": (S("CARVANHA", "Mystic Water", "Rough Skin", "Adamant", OFF, "Bite/Aqua Jet/Leer/Focus Energy"),
                       S("CARVANHA", "Focus Sash", "Speed Boost", "Adamant", OFF, "Bite/Aqua Jet/Ice Fang/Protect")),
                 "B": (S("CARVANHA", "Mystic Water", "Rough Skin", "Adamant", OFF, "Bite/Aqua Jet/Ice Fang/Screech"),
                       S("CARVANHA", "Life Orb", "Speed Boost", "Adamant", OFF, "Crunch/Waterfall/Ice Fang/Protect"))},
    "SHARPEDO": {"C": (EV["sharpedo_e"], EV["sharpedo_er"])},
    "WAILMER": {"A": (S("WAILMER", "Oran Berry", "Water Veil", "Modest", SPEC, "Water Gun/Rollout/Growl/Astonish"),
                      S("WAILMER", "Sitrus Berry", "Pressure", "Modest", SPEC, "Water Pulse/Rollout/Astonish/Rest")),
                "B": (S("WAILMER", "Sitrus Berry", "Water Veil", "Modest", SPEC, "Water Pulse/Rollout/Astonish/Mist"),
                      S("WAILMER", "Leftovers", "Pressure", "Modest", SPEC, "Water Spout/Water Pulse/Rollout/Rest")),
                "C": (S("WAILMER", "Sitrus Berry", "Water Veil", "Modest", SPEC, "Water Pulse/Rollout/Rest/Amnesia"),
                      S("WAILMER", "Choice Specs", "Pressure", "Modest", SPEC, "Water Spout/Surf/Ice Beam/Hyper Voice"))},
    "TENTACOOL": {"A": (S("TENTACOOL", "Poison Barb", "Clear Body", "Timid", FAST_SP, "Poison Sting/Water Gun/Supersonic/Wrap"),
                        S("TENTACOOL", "Eviolite", "Liquid Ooze", "Timid", FAST_SP, "Acid/Bubble Beam/Toxic Spikes/Knock Off")),
                  "B": (S("TENTACOOL", "Poison Barb", "Clear Body", "Timid", FAST_SP, "Water Pulse/Acid/Supersonic/Wrap"),
                        S("TENTACOOL", "Eviolite", "Liquid Ooze", "Timid", FAST_SP, "Water Pulse/Sludge Bomb/Toxic Spikes/Knock Off"))},
    "TENTACRUEL": {"C": (EV["tentacruel_e"], EV["tentacruel_er"])},
    "NUMEL": {"B": (EV["numel_e"], S("NUMEL", "Sitrus Berry", "Simple", "Modest", SPEC, "Amnesia/Flamethrower/Earth Power/Protect")),
              "C": (S("NUMEL", "Charcoal", "Own Tempo", "Modest", SPEC, "Lava Plume/Earth Power/Yawn/Protect"),
                    S("NUMEL", "Sitrus Berry", "Simple", "Modest", SPEC, "Amnesia/Flamethrower/Earth Power/Protect"))},
    "CAMERUPT": {"C": (EV["camerupt_e"], EV["camerupt_er2"])},
    "BALTOY": {"B": (S("BALTOY", "Twisted Spoon", "Levitate", "Modest", SPEC, "Psybeam/Ancient Power/Mud-Slap/Rapid Spin"),
                     S("BALTOY", "Eviolite", "Levitate", "Bold", BULK, "Psychic/Earth Power/Reflect/Rapid Spin")),
               "C": (S("BALTOY", "Twisted Spoon", "Levitate", "Modest", SPEC, "Psybeam/Ancient Power/Earth Power/Rapid Spin"),
                     S("BALTOY", "Eviolite", "Levitate", "Bold", BULK, "Psychic/Earth Power/Reflect/Rapid Spin"))},
    "HOUNDOUR": {"B": (S("HOUNDOUR", "Charcoal", "Flash Fire", "Timid", SPOFF, "Ember/Snarl/Roar/Smog"),
                       S("HOUNDOUR", "Life Orb", "Flash Fire", "Timid", SPOFF, "Flamethrower/Snarl/Nasty Plot/Will-O-Wisp"))},
    "HOUNDOOM": {"B": (S("HOUNDOOM", "Charcoal", "Flash Fire", "Timid", SPOFF, "Flamethrower/Snarl/Will-O-Wisp/Roar"),
                       EV["houndoom_er"]),
                 "C": (EV["houndoom_e"], EV["houndoom_er"])},
    "SLUGMA": {"B": (S("SLUGMA", "Charcoal", "Flame Body", "Modest", SPEC, "Flame Burst/Ancient Power/Harden/Yawn"), EV["slugma_er"]),
               "C": (S("SLUGMA", "Charcoal", "Flame Body", "Modest", SPEC, "Flamethrower/Ancient Power/Harden/Yawn"), EV["slugma_er"])},
}
GRUNT_IVS = {"Normal": 15, "Hard": 20, "Radical": 20}
# Grunt species swaps (user, 2026-12-11)
REPLACE = {"POOCHYENA", "ZUBAT"}
POOL = {"Aqua": ["QWILFISH", "MURKROW", "KRABBY", "SNEASEL", "CARVANHA", "RATTATA_ALOLA"],
        "Magma": ["HOUNDOUR", "MURKROW", "SLUGMA", "SNEASEL", "CACNEA", "RATTATA_ALOLA"]}
# Normal moves by species and level band
NS = {
    "MURKROW": {"A": "Peck/Astonish/Pursuit/Haze", "B": "Wing Attack/Pursuit/Night Shade/Haze",
                "C": "Wing Attack/Feint Attack/Night Shade/Taunt"},
    "QWILFISH": {"A": "Poison Sting/Water Gun/Harden/Minimize", "B": "Pin Missile/Water Pulse/Poison Sting/Harden",
                 "C": "Poison Jab/Water Pulse/Pin Missile/Spikes"},
    "SNEASEL": {"A": "Scratch/Quick Attack/Leer/Icy Wind", "B": "Feint Attack/Icy Wind/Quick Attack/Fury Swipes",
                "C": "Feint Attack/Icy Wind/Slash/Quick Attack"},
    "CACNEA": {"A": "Absorb/Poison Sting/Leer/Growth", "B": "Needle Arm/Absorb/Sand Attack/Leech Seed",
               "C": "Needle Arm/Feint Attack/Leech Seed/Cotton Spore"},
    "CACTURNE": {"C": "Needle Arm/Feint Attack/Leech Seed/Cotton Spore"},
    "RATTATA_ALOLA": {"A": "Tackle/Quick Attack/Bite/Tail Whip", "B": "Bite/Quick Attack/Pursuit/Hyper Fang"},
    "RATICATE_ALOLA": {"B": "Bite/Quick Attack/Pursuit/Hyper Fang", "C": "Crunch/Hyper Fang/Quick Attack/Pursuit"},
    "HOUNDOUR": {"B": "Ember/Bite/Roar/Smog"},
    "KRABBY": {"A": "Bubble/Vice Grip/Leer/Harden", "B": "Bubble Beam/Mud Shot/Metal Claw/Stomp"},
    "KINGLER": {"B": "Bubble Beam/Mud Shot/Metal Claw/Stomp", "C": "Crabhammer/Metal Claw/Stomp/Protect"},
    "CARVANHA": {"A": "Bite/Aqua Jet/Leer/Focus Energy", "B": "Bite/Aqua Jet/Ice Fang/Screech"},
    "SHARPEDO": {"C": "Crunch/Aqua Jet/Ice Fang/Screech"},
    "HOUNDOOM": {"B": "Fire Fang/Bite/Roar/Smog", "C": "Fire Fang/Crunch/Roar/Will-O-Wisp"},
    "SLUGMA": {"B": "Ember/Rock Throw/Harden/Yawn", "C": "Flame Burst/Rock Slide/Harden/Yawn"},
}
G.update({
    "KRABBY": {"A": (S("KRABBY", "", "Hyper Cutter", "Adamant", OFF, "Vice Grip/Bubble/Leer/Harden"),
                     S("KRABBY", "", "Sheer Force", "Adamant", OFF, "Bubble Beam/Metal Claw/Mud Shot/Protect")),
               "B": (S("KRABBY", "", "Hyper Cutter", "Adamant", OFF, "Bubble Beam/Metal Claw/Mud Shot/Stomp"),
                     S("KRABBY", "", "Sheer Force", "Adamant", OFF, "Bubble Beam/Metal Claw/Rock Slide/Swords Dance"))},
    "KINGLER": {"B": (S("KINGLER", "", "Hyper Cutter", "Adamant", OFF, "Crabhammer/Metal Claw/Stomp/Protect"),
                      S("KINGLER", "", "Sheer Force", "Adamant", OFF, "Bubble Beam/Metal Claw/Rock Slide/Swords Dance")),
                "C": (S("KINGLER", "", "Hyper Cutter", "Adamant", OFF, "Crabhammer/Metal Claw/Stomp/Protect"),
                      S("KINGLER", "", "Sheer Force", "Adamant", OFF, "Liquidation/Rock Slide/Poison Jab/Swords Dance"))},
    "MURKROW": {"A": (S("MURKROW", "", "Super Luck", "Jolly", OFF, "Peck/Pursuit/Astonish/Haze"),
                      S("MURKROW", "", "Prankster", "Jolly", OFF, "Pursuit/Wing Attack/Taunt/Haze")),
                "B": (S("MURKROW", "", "Super Luck", "Jolly", OFF, "Wing Attack/Feint Attack/Pursuit/Night Shade"),
                      S("MURKROW", "", "Prankster", "Jolly", OFF, "Wing Attack/Sucker Punch/Taunt/Feather Dance")),
                "C": (S("MURKROW", "", "Super Luck", "Adamant", OFF, "Drill Peck/Night Slash/Sucker Punch/Taunt"),
                      S("MURKROW", "", "Prankster", "Adamant", OFF, "Brave Bird/Sucker Punch/Night Slash/Roost"))},
    "QWILFISH": {"A": (S("QWILFISH", "", "Poison Point", "Adamant", OFF, "Poison Sting/Water Gun/Harden/Rollout"),
                       S("QWILFISH", "", "Intimidate", "Adamant", OFF, "Pin Missile/Water Gun/Spikes/Aqua Jet")),
                 "B": (S("QWILFISH", "", "Poison Point", "Adamant", OFF, "Poison Jab/Aqua Tail/Pin Missile/Spikes"),
                       S("QWILFISH", "", "Intimidate", "Adamant", OFF, "Poison Jab/Aqua Tail/Spikes/Taunt")),
                 "C": (S("QWILFISH", "", "Swift Swim", "Adamant", OFF, "Poison Jab/Waterfall/Spikes/Toxic Spikes"),
                       S("QWILFISH", "", "Intimidate", "Adamant", OFF, "Gunk Shot/Liquidation/Spikes/Taunt"))},
    "SNEASEL": {"A": (S("SNEASEL", "", "Inner Focus", "Jolly", OFF, "Scratch/Quick Attack/Ice Shard/Feint Attack"),
                      S("SNEASEL", "", "Pickpocket", "Jolly", OFF, "Feint Attack/Ice Shard/Quick Attack/Fake Out")),
                "B": (S("SNEASEL", "", "Inner Focus", "Jolly", OFF, "Feint Attack/Ice Shard/Fury Swipes/Quick Attack"),
                      S("SNEASEL", "", "Pickpocket", "Jolly", OFF, "Feint Attack/Ice Punch/Ice Shard/Fake Out")),
                "C": (S("SNEASEL", "", "Inner Focus", "Jolly", OFF, "Night Slash/Ice Punch/Ice Shard/Fake Out"),
                      S("SNEASEL", "", "Pickpocket", "Jolly", OFF, "Knock Off/Triple Axel/Ice Shard/Low Kick"))},
    "CACNEA": {"A": (S("CACNEA", "", "Water Absorb", "Adamant", OFF, "Needle Arm/Poison Sting/Absorb/Sand Attack"),
                     S("CACNEA", "", "Water Absorb", "Adamant", OFF, "Needle Arm/Sucker Punch/Leech Seed/Spikes")),
               "B": (S("CACNEA", "", "Water Absorb", "Adamant", OFF, "Needle Arm/Feint Attack/Leech Seed/Sand Attack"),
                     S("CACNEA", "", "Water Absorb", "Adamant", OFF, "Seed Bomb/Sucker Punch/Leech Seed/Spikes")),
               "C": (S("CACNEA", "", "Water Absorb", "Adamant", OFF, "Seed Bomb/Feint Attack/Leech Seed/Spikes"),
                     S("CACNEA", "", "Water Absorb", "Adamant", OFF, "Seed Bomb/Sucker Punch/Spikes/Swords Dance"))},
    "CACTURNE": {"C": (S("CACTURNE", "", "Water Absorb", "Adamant", OFF, "Seed Bomb/Sucker Punch/Leech Seed/Spikes"),
                       S("CACTURNE", "", "Water Absorb", "Adamant", OFF, "Swords Dance/Seed Bomb/Sucker Punch/Spikes"))},
    "RATTATA_ALOLA": {"A": (S("RATTATA_ALOLA", "", "Hustle", "Jolly", OFF, "Quick Attack/Bite/Tackle/Focus Energy"),
                            S("RATTATA_ALOLA", "", "Hustle", "Jolly", OFF, "Quick Attack/Bite/Sucker Punch/Super Fang")),
                      "B": (S("RATTATA_ALOLA", "", "Hustle", "Jolly", OFF, "Bite/Quick Attack/Pursuit/Hyper Fang"),
                            S("RATTATA_ALOLA", "", "Hustle", "Jolly", OFF, "Crunch/Super Fang/Sucker Punch/Quick Attack"))},
    "RATICATE_ALOLA": {"B": (S("RATICATE_ALOLA", "", "Hustle", "Jolly", OFF, "Bite/Hyper Fang/Quick Attack/Pursuit"),
                             S("RATICATE_ALOLA", "", "Hustle", "Jolly", OFF, "Crunch/Super Fang/Sucker Punch/Swords Dance")),
                       "C": (S("RATICATE_ALOLA", "", "Thick Fat", "Adamant", OFF, "Crunch/Hyper Fang/Sucker Punch/Quick Attack"),
                             S("RATICATE_ALOLA", "", "Hustle", "Jolly", OFF, "Crunch/Double-Edge/Sucker Punch/Swords Dance"))},
})
ADD = {"Aqua": ["TENTACOOL", "WAILMER", "CARVANHA"], "Magma": ["HOUNDOUR", "SLUGMA", "NUMEL", "BALTOY"]}
ON_TYPE = {"Aqua": {"TYPE_WATER"}, "Magma": {"TYPE_FIRE", "TYPE_GROUND"}}
FAMILY = {k: k for k in EVO} | {v[0]: k for k, v in EVO.items()}

# ---------------------------------------------------------------- Wally
W = dict(
    kirlia_h=S("KIRLIA", "Eviolite", "Synchronize", "Modest", SPOFF, "Confusion/Draining Kiss/Magical Leaf/Double Team"),
    kirlia_r=S("KIRLIA", "Eviolite", "Trace", "Timid", SPOFF, "Psybeam/Draining Kiss/Magical Leaf/Calm Mind"),
    kecleon_r=S("KECLEON", "Sitrus Berry", "Protean", "Adamant", "252 252 4 0 0 0", "Shadow Sneak/Fury Swipes/Feint Attack/Ancient Power"),
    gardevoir_h=S("GARDEVOIR", "Twisted Spoon", "Trace", "Modest", SPOFF, "Psychic/Moonblast/Calm Mind/Shadow Ball", shiny=True),
    gardevoir_r=S("GARDEVOIR", "Choice Specs", "Trace", "Timid", SPOFF, "Psychic/Moonblast/Shadow Ball/Focus Blast", shiny=True),
    gallade_h=S("GALLADE", "Life Orb", "Sharpness", "Adamant", OFF, "Psycho Cut/Sacred Sword/Leaf Blade/Shadow Sneak"),
    gallade_r=S("GALLADE", "Life Orb", "Sharpness", "Adamant", OFF, "Swords Dance/Psycho Cut/Sacred Sword/Leaf Blade"),
    altaria_h=S("ALTARIA", "Leftovers", "Natural Cure", "Bold", BULK, "Dragon Pulse/Moonblast/Roost/Cotton Guard"),
    altaria_r=S("ALTARIA", "Lum Berry", "Cloud Nine", "Adamant", OFF, "Dragon Dance/Dragon Claw/Earthquake/Roost"),
    delcatty_h=S("DELCATTY", "Silk Scarf", "Normalize", "Jolly", OFF, "Fake Out/Double-Edge/Sucker Punch/Wish"),
    roserade_h=S("ROSERADE", "Black Sludge", "Natural Cure", "Timid", SPOFF, "Giga Drain/Sludge Bomb/Spikes/Synthesis"),
    roserade_r=S("ROSERADE", "Life Orb", "Technician", "Timid", SPOFF, "Leaf Storm/Sludge Bomb/Mega Drain/Spikes"),
    flygon_h=S("FLYGON", "Soft Sand", "Levitate", "Jolly", OFF, "Earthquake/Dragon Claw/U-turn/Rock Slide"),
    flygon_r=S("FLYGON", "Choice Scarf", "Levitate", "Jolly", OFF, "Earthquake/Outrage/U-turn/Stone Edge"),
    cacturne_r=S("CACTURNE", "Focus Sash", "Water Absorb", "Adamant", OFF, "Swords Dance/Seed Bomb/Sucker Punch/Spikes"),
    latios_r=S("LATIOS", "Soul Dew", "Levitate", "Timid", SPOFF, "Draco Meteor/Psychic/Luster Purge/Calm Mind"),
)
WALLY = {
    "TRAINER_WALLY_MAUVILLE": dict(normal_item="Oran Berry", ace=lambda t: up10(16),
                                   Hard=[("kirlia_h", 0)], Radical=[("kecleon_r", -1), ("kirlia_r", 0)]),
    "TRAINER_WALLY_VR_1": dict(normal_item="Sitrus Berry", ace=lambda t: up10(45),
                               Hard=[("altaria_h", -2), ("delcatty_h", -3), ("roserade_h", -2), ("flygon_h", -2), ("gallade_h", -1), ("gardevoir_h", 0)],
                               Radical=[("altaria_r", -1), ("roserade_r", -2), ("flygon_r", -2), ("cacturne_r", -2), ("gallade_r", -1), ("gardevoir_r", 0)]),
    # post-game: Roxanne's Rematch 1 template (Hard 55, Radical 58) + Wally's gap (48 - 37)
    "TRAINER_WALLY_VR_2": dict(normal_item="Sitrus Berry",
                               ace=lambda t: (HARD_T[2] if t == "Hard" else RAD_T[2]) + 48 - ROX[2],
                               Hard=[("altaria_h", -2), ("delcatty_h", -3), ("roserade_h", -2), ("flygon_h", -2), ("gallade_h", -1), ("gardevoir_h", 0)],
                               Radical=[("altaria_r", -1), ("roserade_r", -2), ("flygon_r", -2), ("gallade_r", -1), ("latios_r", 1), ("gardevoir_r", 0)]),
}


def vanilla_normal(gd, page, text, tid, item_for):
    m = re.search(rf"^=== {tid} ===\n.*?(?=^=== |\Z)", text, re.S | re.M)
    base = page.team_from_block(gd, m.group(0))
    cls = re.search(r"^Class: (.*)$", m.group(0), re.M).group(1)
    mons = base["mons"]
    for x in mons:
        x["ivs"], x["evs"], x["item"] = [20] * 6, None, ""
    ace_i = max(range(len(mons)), key=lambda k: (mons[k]["level"], k))
    mons[ace_i]["item"] = gd.item(item_for(mons[ace_i]["level"]))["const"]
    return base, cls, mons, ace_i


def grunt_teams(gd, van, errors, notes):
    import teams as page
    text = PARTY.read_text(encoding="utf-8")
    used = set()
    for f in list((J.ROOT / "data" / "maps").glob("*/scripts.inc")) + list((J.ROOT / "data" / "scripts").glob("*.inc")):
        used |= set(re.findall(r"\b(TRAINER_GRUNT_\w+)", f.read_text(encoding="utf-8")))
    out = {}
    cursor = {"Aqua": 0, "Magma": 0}
    for tid in sorted(used):
        if tid not in van:
            errors.append(f"{tid}: no vanilla block")
            continue
        base, cls, mons, ace_i = vanilla_normal(gd, page, text, tid, lambda l: "Oran Berry" if l < 20 else "Sitrus Berry")
        team = "Aqua" if "Aqua" in cls else "Magma" if "Magma" in cls else None
        if not team:
            errors.append(f"{tid}: class {cls}")
            continue
        for k, x in enumerate(mons):
            if FAMILY.get(x["species"][8:], x["species"][8:]) not in REPLACE:
                continue
            have = {FAMILY.get(y["species"][8:], y["species"][8:]) for j, y in enumerate(mons) if j != k}
            pool = POOL[team]
            for step in range(len(pool)):
                pick = pool[(cursor[team] + step) % len(pool)]
                if pick not in have:
                    cursor[team] = (cursor[team] + step + 1) % len(pool)
                    break
            new = evolve(pick, x["level"])
            x.update(species="SPECIES_" + new, ability="", nature="",
                     moves=[gd.move(v)["const"] for v in NS[new][band(x["level"])].split("/")])
        for x in mons:
            x["item"], x["ivs"] = "", [GRUNT_IVS["Normal"]] * 6
        out[tid] = {"Normal": {"items": base["items"], "double": base["double"], "mons": mons}}
        acelv = up10(mons[ace_i]["level"])
        for ti, tier in enumerate(("Hard", "Radical")):
            have = {FAMILY.get(x["species"][8:], x["species"][8:]) for x in mons}
            adds = [s for s in ADD[team] if s not in have][: ti + 1]
            rows = [(s, acelv - 1 - k) for k, s in enumerate(adds)] + \
                   [(x["species"][8:], acelv if k == ace_i else up10(x["level"])) for k, x in enumerate(mons)]
            ms, off = [], 0
            for sp, lv in rows:
                sp = evolve(sp, lv)
                sets = G.get(sp, {}).get(band(lv))
                if not sets:
                    errors.append(f"{tid} [{tier}]: no set for {sp} band {band(lv)} (Lv{lv})")
                    continue
                ms.append(conv(gd, sets[ti], tier, lv, "", f"{tid} [{tier}]", errors, notes))
                if not set(gd.species_by_const["SPECIES_" + sp]["types"]) & ON_TYPE[team]:
                    off += 1
            for x in ms:
                x["item"], x["ivs"] = "", [GRUNT_IVS[tier]] * 6
            if off > 2:
                errors.append(f"{tid} [{tier}]: {off} off-type")
            out[tid][tier] = {"items": base["items"], "double": base["double"], "mons": ms}
    return out


def wally_teams(gd, van, errors, notes):
    import teams as page
    text = PARTY.read_text(encoding="utf-8")
    out = {}
    for tid, plan in WALLY.items():
        base, cls, mons, ace_i = vanilla_normal(gd, page, text, tid, lambda l: plan["normal_item"])
        out[tid] = {"Normal": {"items": base["items"], "double": base["double"], "mons": mons}}
        for tier in ("Hard", "Radical"):
            a = plan["ace"](tier)
            ms = [conv(gd, W[k], tier, min(100, a + o), "", f"{tid} [{tier}]", errors, notes) for k, o in plan[tier]]
            out[tid][tier] = {"items": base["items"], "double": base["double"], "mons": ms}
    return out


def main():
    gd = J.GameData()
    van = vanilla_blocks()
    errors, notes = [], []
    teams = grunt_teams(gd, van, errors, notes)
    teams.update(wally_teams(gd, van, errors, notes))
    for tid, tiers in teams.items():
        for tier, t in tiers.items():
            names = [m.get("species") for m in t["mons"]]
            if len(set(names)) != len(names):
                errors.append(f"{tid} [{tier}]: repeated species {names}")
    print(f"{sum(len(t) for t in teams.values())} teams for {len(teams)} trainers")
    for e in errors:
        print("ERROR", e)
    print(f"\nMoves the Pokémon can't learn at that level ({len(notes)}; rule 1 allows them when they fit):")
    for n in notes:
        print("  " + n)
    if "--write" in sys.argv:
        if errors:
            sys.exit("not written: fix the errors first")
        import teams as page
        d = json.loads(TEAMS.read_text(encoding="utf-8"))
        skipped = [t for t in teams if t in d["teams"] and "--force" not in sys.argv]
        for tid, tiers in teams.items():
            if tid not in skipped:
                d["teams"][tid] = tiers
        tmp = TEAMS.with_suffix(".tmp")          # write then rename: a failed write never empties the file
        tmp.write_text(page.dump_edits(d), encoding="utf-8", newline="\n")
        os.replace(tmp, TEAMS)
        print(f"\nwrote {TEAMS}" + (f"; skipped (already there): {skipped}" if skipped else ""))


if __name__ == "__main__":
    main()

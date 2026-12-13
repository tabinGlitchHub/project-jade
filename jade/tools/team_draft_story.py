"""Draft teams for the rivals (May, Brendan) and the Team Aqua/Magma admins and leaders (user request 2026-12-11).

Run: py jade/tools/team_draft_story.py [--write]
Without --write it only prints the report. With --write it merges the drafts into jade/input/trainers.json,
and only for trainers that have no team there yet unless --force is given. Once the user edits these teams
on the page, don't rerun --write --force: it would overwrite their edits. Rules: ROADMAP decisions G5-j and G5-k.

- Rival IDs are named after the PLAYER's starter (TRAINER_MAY_ROUTE_103_TREECKO: the player picked Treecko,
  May has Torchic). Normal/Hard/Radical: the rival has the starter strong against the player's (vanilla).
  Easy: the rival has the starter WEAK to the player's (user). Easy is the Normal team at -10% levels and
  IVs 0 (the automatic Easy rule), with that swap.
- May's team comes from the anime (May) and Pokemon Adventures (Sapphire), Brendan's from Adventures (Ruby),
  with the manga nicknames (jade/docs/TEAM_REFERENCES.md). The starter takes the nickname when it is the
  manga's line: May's Torchic line is Chaka, Brendan's Mudkip line is Zuzu.
- Admins/leaders: Normal is the vanilla team (species, levels, moves) with rule 4 (IVs 20, ace item, no
  repeats). Hard/Radical use the manga/Masters Pokemon. Courtney isn't in Emerald. The Mossdeep fight is a
  2-vs-2 multi battle, so Maxie and Tabitha bring at most 3 there.
- Levels (rule 9, first fights): Hard and Radical ace = vanilla ace +10%, rounded half up.
- No legendaries: none of these fights is post-game.
"""
from __future__ import annotations

import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade as J  # noqa: E402
from team_draft import S, N, OFF, SPOFF, up10, vanilla_blocks, TEAMS, PARTY  # noqa: E402

MIXED = "0 252 0 4 0 252"
BULK = "252 0 252 4 0 0"
SBULK = "252 0 4 0 252 0"


def easy(l: int) -> int:
    c = (l * 10 + 50) // 100
    return l - c if l > c else 1


# ---------------------------------------------------------------- starters
# Player's starter -> the rival's line in Normal/Hard/Radical (strong) and in Easy (weak).
STRONG = {"TREECKO": "C", "TORCHIC": "M", "MUDKIP": "T"}
WEAK = {"TREECKO": "M", "TORCHIC": "T", "MUDKIP": "C"}
NICK = {"MAY": {"C": "Chaka"}, "BRENDAN": {"M": "Zuzu"}}

FIGHTS = ("ROUTE_103", "RUSTBORO", "ROUTE_110", "ROUTE_119", "LILYCOVE")
STARTER_LV = {"ROUTE_103": 5, "RUSTBORO": 15, "ROUTE_110": 20, "ROUTE_119": 31, "LILYCOVE": 34}

# STARTER[line][fight][tier] = set. Normal sets carry the ace item (rule 4: first fights, ace only).
STARTER = {
    "C": {
        "ROUTE_103": dict(
            Normal=S("TORCHIC", "Oran Berry", "", "", "", "Scratch/Growl/Ember"),
            Hard=S("TORCHIC", "Oran Berry", "Quick Feet", "Naive", MIXED, "Scratch/Ember/Growl/Sand Attack"),
            Radical=S("TORCHIC", "Oran Berry", "Speed Boost", "Naive", MIXED, "Ember/Scratch/Detect/Sand Attack")),
        "RUSTBORO": dict(
            Normal=S("TORCHIC", "Oran Berry", "", "", "", "Ember/Peck/Sand Attack/Scratch"),
            Hard=S("COMBUSKEN", "Charcoal", "Quick Feet", "Naive", MIXED, "Double Kick/Flame Charge/Peck/Sand Attack"),
            Radical=S("COMBUSKEN", "Life Orb", "Speed Boost", "Adamant", OFF, "Double Kick/Flame Charge/Peck/Detect")),
        "ROUTE_110": dict(
            Normal=S("COMBUSKEN", "Charcoal", "", "", "", "Double Kick/Flame Charge/Peck/Sand Attack"),
            Hard=S("COMBUSKEN", "Charcoal", "Quick Feet", "Adamant", OFF, "Double Kick/Flame Charge/Bulk Up/Peck"),
            Radical=S("COMBUSKEN", "Life Orb", "Speed Boost", "Adamant", OFF, "Double Kick/Flame Charge/Aerial Ace/Detect")),
        "ROUTE_119": dict(
            Normal=S("COMBUSKEN", "Charcoal", "", "", "", "Flame Charge/Double Kick/Peck/Bulk Up"),
            Hard=S("COMBUSKEN", "Charcoal", "Quick Feet", "Adamant", OFF, "Blaze Kick/Double Kick/Bulk Up/Quick Attack"),
            Radical=S("COMBUSKEN", "Life Orb", "Speed Boost", "Adamant", OFF, "Blaze Kick/Sky Uppercut/Swords Dance/Detect")),
        "LILYCOVE": dict(
            Normal=S("COMBUSKEN", "Charcoal", "", "", "", "Flame Charge/Double Kick/Bulk Up/Quick Attack"),
            Hard=S("BLAZIKEN", "Charcoal", "Quick Feet", "Adamant", OFF, "Blaze Kick/Sky Uppercut/Bulk Up/Quick Attack"),
            Radical=S("BLAZIKEN", "Life Orb", "Speed Boost", "Adamant", OFF, "Blaze Kick/High Jump Kick/Swords Dance/Protect")),
    },
    "T": {
        "ROUTE_103": dict(
            Normal=S("TREECKO", "Oran Berry", "", "", "", "Pound/Leer/Absorb"),
            Hard=S("TREECKO", "Oran Berry", "Shed Skin", "Hasty", MIXED, "Pound/Absorb/Leer/Quick Attack"),
            Radical=S("TREECKO", "Oran Berry", "Unburden", "Hasty", MIXED, "Absorb/Quick Attack/Pound/Leer")),
        "RUSTBORO": dict(
            Normal=S("TREECKO", "Oran Berry", "", "", "", "Mega Drain/Quick Attack/Pound/Leer"),
            Hard=S("GROVYLE", "Miracle Seed", "Shed Skin", "Jolly", OFF, "Bullet Seed/Fury Cutter/Quick Attack/Pursuit"),
            Radical=S("GROVYLE", "Sitrus Berry", "Unburden", "Jolly", OFF, "Bullet Seed/Quick Attack/Pursuit/Rock Tomb")),
        "ROUTE_110": dict(
            Normal=S("GROVYLE", "Miracle Seed", "", "", "", "Mega Drain/Fury Cutter/Quick Attack/Pursuit"),
            Hard=S("GROVYLE", "Miracle Seed", "Shed Skin", "Jolly", OFF, "Bullet Seed/Fury Cutter/Quick Attack/Pursuit"),
            Radical=S("GROVYLE", "Sitrus Berry", "Unburden", "Jolly", OFF, "Leaf Blade/Quick Attack/Pursuit/Rock Tomb")),
        "ROUTE_119": dict(
            Normal=S("GROVYLE", "Miracle Seed", "", "", "", "Leaf Blade/Quick Attack/Pursuit/Screech"),
            Hard=S("GROVYLE", "Miracle Seed", "Shed Skin", "Jolly", OFF, "Leaf Blade/X-Scissor/Quick Attack/Pursuit"),
            Radical=S("GROVYLE", "Sitrus Berry", "Unburden", "Jolly", OFF, "Leaf Blade/Swords Dance/X-Scissor/Quick Attack")),
        "LILYCOVE": dict(
            Normal=S("GROVYLE", "Miracle Seed", "", "", "", "Leaf Blade/Quick Attack/Pursuit/Agility"),
            Hard=S("SCEPTILE", "Miracle Seed", "Chlorophyll", "Jolly", OFF, "Leaf Blade/Dragon Claw/X-Scissor/Quick Attack"),
            Radical=S("SCEPTILE", "White Herb", "Unburden", "Timid", SPOFF, "Leaf Storm/Dragon Pulse/Focus Blast/Giga Drain")),
    },
    "M": {
        "ROUTE_103": dict(
            Normal=S("MUDKIP", "Oran Berry", "", "", "", "Tackle/Growl/Water Gun"),
            Hard=S("MUDKIP", "Oran Berry", "Unaware", "Relaxed", "252 0 252 4 0 0", "Tackle/Water Gun/Growl/Mud-Slap"),
            Radical=S("MUDKIP", "Oran Berry", "Unaware", "Relaxed", "252 0 252 4 0 0", "Water Gun/Mud-Slap/Tackle/Protect")),
        "RUSTBORO": dict(
            Normal=S("MUDKIP", "Oran Berry", "", "", "", "Water Gun/Mud-Slap/Tackle/Growl"),
            Hard=S("MARSHTOMP", "Mystic Water", "Unaware", "Adamant", "252 252 4 0 0 0", "Mud Shot/Water Gun/Mud-Slap/Protect"),
            Radical=S("MARSHTOMP", "Leftovers", "Unaware", "Adamant", "252 252 4 0 0 0", "Mud Shot/Water Pulse/Rock Tomb/Protect")),
        "ROUTE_110": dict(
            Normal=S("MARSHTOMP", "Mystic Water", "", "", "", "Mud Shot/Water Gun/Mud-Slap/Protect"),
            Hard=S("MARSHTOMP", "Mystic Water", "Unaware", "Adamant", "252 252 4 0 0 0", "Mud Shot/Water Pulse/Rock Tomb/Protect"),
            Radical=S("MARSHTOMP", "Leftovers", "Unaware", "Adamant", "252 252 4 0 0 0", "Water Pulse/Bulldoze/Rock Tomb/Protect")),
        "ROUTE_119": dict(
            Normal=S("MARSHTOMP", "Mystic Water", "", "", "", "Water Pulse/Mud Shot/Rock Slide/Protect"),
            Hard=S("MARSHTOMP", "Mystic Water", "Unaware", "Adamant", "252 252 4 0 0 0", "Muddy Water/Mud Shot/Rock Slide/Protect"),
            Radical=S("MARSHTOMP", "Leftovers", "Unaware", "Adamant", "252 252 4 0 0 0", "Waterfall/Earthquake/Rock Slide/Protect")),
        "LILYCOVE": dict(
            Normal=S("MARSHTOMP", "Mystic Water", "", "", "", "Muddy Water/Mud Shot/Rock Slide/Protect"),
            Hard=S("SWAMPERT", "Mystic Water", "Moxie", "Adamant", "252 252 4 0 0 0", "Waterfall/Earthquake/Rock Slide/Protect"),
            Radical=S("SWAMPERT", "Choice Band", "Moxie", "Adamant", "252 252 4 0 0 0", "Liquidation/Earthquake/Stone Edge/Ice Punch")),
    },
}

# ---------------------------------------------------------------- rival partners
# May: anime (Beautifly, Skitty, Munchlax, Glaceon) and Sapphire's manga team (nicknamed).
MAY = dict(
    n_beautifly=N("BEAUTIFLY", "", "", "Gust/Absorb/Stun Spore/String Shot"),
    n_beautifly2=N("BEAUTIFLY", "", "", "Gust/Mega Drain/Stun Spore/Protect"),
    n_aron=N("ARON", "", "", "Metal Claw/Headbutt/Rock Tomb/Harden"),
    n_lairon=N("LAIRON", "", "", "Iron Head/Rock Slide/Take Down/Protect"),
    n_donphan=N("DONPHAN", "", "", "Rollout/Bulldoze/Knock Off/Defense Curl"),
    n_tropius=N("TROPIUS", "", "", "Magical Leaf/Air Slash/Stomp/Sunny Day"),
    n_glaceon=N("GLACEON", "", "", "Icy Wind/Ice Fang/Quick Attack/Bite"),
    beautifly_h=S("BEAUTIFLY", "Silver Powder", "Swarm", "Modest", SPOFF, "Bug Bite/Gust/Stun Spore/Mega Drain"),
    beautifly_r=S("BEAUTIFLY", "Silver Powder", "Swarm", "Modest", SPOFF, "Quiver Dance/Bug Buzz/Air Cutter/Giga Drain"),
    skitty_h=S("SKITTY", "Silk Scarf", "Normalize", "Jolly", OFF, "Fake Out/Double Slap/Disarming Voice/Sing"),
    skitty_r=S("SKITTY", "Silk Scarf", "Normalize", "Jolly", OFF, "Fake Out/Double-Edge/Disarming Voice/Sing"),
    munchlax_h=S("MUNCHLAX", "Sitrus Berry", "Gluttony", "Careful", "252 4 0 0 252 0", "Body Slam/Lick/Rest/Sleep Talk"),
    munchlax_r=S("MUNCHLAX", "Eviolite", "Thick Fat", "Careful", "252 4 0 0 252 0", "Body Slam/Curse/Rest/Sleep Talk"),
    aron_h=S("ARON", "Hard Stone", "Rock Head", "Adamant", "252 252 4 0 0 0", "Headbutt/Metal Claw/Rock Tomb/Protect"),
    lairon_h=S("LAIRON", "Hard Stone", "Rock Head", "Adamant", "252 252 4 0 0 0", "Iron Head/Rock Slide/Take Down/Protect"),
    lairon_r=S("LAIRON", "Eviolite", "Rock Head", "Adamant", "252 252 4 0 0 0", "Iron Head/Rock Slide/Double-Edge/Protect"),
    aggron_h=S("AGGRON", "Sitrus Berry", "Rock Head", "Adamant", "252 252 4 0 0 0", "Iron Head/Rock Slide/Double-Edge/Protect"),
    aggron_r=S("AGGRON", "Choice Band", "Rock Head", "Adamant", "252 252 4 0 0 0", "Head Smash/Iron Head/Double-Edge/Earthquake"),
    donphan_h=S("DONPHAN", "Soft Sand", "Sturdy", "Adamant", "252 252 4 0 0 0", "Bulldoze/Rollout/Knock Off/Rapid Spin"),
    donphan_r=S("DONPHAN", "Leftovers", "Sturdy", "Adamant", "252 252 4 0 0 0", "Earthquake/Ice Shard/Knock Off/Rapid Spin"),
    tropius_h=S("TROPIUS", "Sitrus Berry", "Harvest", "Calm", SBULK, "Air Slash/Magical Leaf/Leech Seed/Protect"),
    tropius_r=S("TROPIUS", "Heat Rock", "Solar Power", "Modest", SPOFF, "Sunny Day/Solar Beam/Air Slash/Protect"),
    glaceon_h=S("GLACEON", "Never-Melt Ice", "Ice Body", "Modest", SPOFF, "Ice Beam/Shadow Ball/Water Pulse/Protect"),
    glaceon_r=S("GLACEON", "Choice Specs", "Ice Body", "Modest", SPOFF, "Ice Beam/Shadow Ball/Water Pulse/Icy Wind"),
    wailord_h=S("WAILORD", "Leftovers", "Water Veil", "Modest", "252 0 0 252 4 0", "Water Spout/Ice Beam/Rest/Amnesia"),
    wailord_r=S("WAILORD", "Choice Scarf", "Pressure", "Modest", "252 0 0 252 4 0", "Water Spout/Ice Beam/Surf/Hyper Voice"),
    relicanth_r=S("RELICANTH", "Choice Band", "Rock Head", "Adamant", "252 252 4 0 0 0", "Head Smash/Waterfall/Earthquake/Aqua Jet"),
)
MAY_NICK = {"ARON": "Ronono", "LAIRON": "Ronono", "AGGRON": "Ronono", "DONPHAN": "Phadodo",
            "TROPIUS": "Tororo", "WAILORD": "Wailulu", "RELICANTH": "Relili"}
# Brendan: Ruby's manga team (nicknamed).
BRENDAN = dict(
    n_poochyena=N("POOCHYENA", "", "", "Bite/Howl/Sand Attack/Tackle"),
    n_mightyena=N("MIGHTYENA", "", "", "Bite/Roar/Howl/Sand Attack"),
    n_mightyena2=N("MIGHTYENA", "", "", "Crunch/Take Down/Roar/Sand Attack"),
    n_skitty=N("SKITTY", "", "", "Double Slap/Disarming Voice/Sing/Fake Out"),
    n_delcatty=N("DELCATTY", "", "", "Double-Edge/Disarming Voice/Sing/Fake Out"),
    n_castform=N("CASTFORM_NORMAL", "", "", "Weather Ball/Sunny Day/Rain Dance/Tackle"),
    n_milotic=N("MILOTIC", "", "", "Water Pulse/Twister/Wrap/Recover"),
    poochyena_h=S("POOCHYENA", "Black Glasses", "Quick Feet", "Jolly", OFF, "Bite/Sucker Punch/Howl/Sand Attack"),
    mightyena_h=S("MIGHTYENA", "Black Glasses", "Intimidate", "Jolly", OFF, "Crunch/Sucker Punch/Play Rough/Roar"),
    mightyena_r=S("MIGHTYENA", "Life Orb", "Moxie", "Jolly", OFF, "Crunch/Sucker Punch/Play Rough/Fire Fang"),
    skitty_h=MAY["skitty_h"],
    delcatty_h=S("DELCATTY", "Silk Scarf", "Normalize", "Jolly", OFF, "Fake Out/Double-Edge/Disarming Voice/Sing"),
    delcatty_r=S("DELCATTY", "Silk Scarf", "Normalize", "Jolly", OFF, "Fake Out/Double-Edge/Thunderbolt/Sucker Punch"),
    kirlia_h=S("KIRLIA", "Eviolite", "Trace", "Modest", SPOFF, "Psychic/Draining Kiss/Calm Mind/Shadow Ball"),
    kirlia_r=S("KIRLIA", "Eviolite", "Trace", "Timid", SPOFF, "Psychic/Dazzling Gleam/Calm Mind/Shadow Ball"),
    gardevoir_h=S("GARDEVOIR", "Twisted Spoon", "Trace", "Modest", SPOFF, "Psychic/Moonblast/Calm Mind/Shadow Ball"),
    gardevoir_r=S("GARDEVOIR", "Choice Specs", "Trace", "Timid", SPOFF, "Psychic/Moonblast/Shadow Ball/Focus Blast"),
    castform_h=S("CASTFORM_NORMAL", "Heat Rock", "Forecast", "Modest", SPOFF, "Sunny Day/Weather Ball/Solar Beam/Thunderbolt"),
    castform_r=S("CASTFORM_NORMAL", "Damp Rock", "Forecast", "Timid", SPOFF, "Rain Dance/Weather Ball/Thunder/Ice Beam"),
    milotic_h=S("MILOTIC", "Leftovers", "Marvel Scale", "Bold", BULK, "Scald/Recover/Ice Beam/Haze"),
    milotic_r=S("MILOTIC", "Flame Orb", "Marvel Scale", "Bold", BULK, "Scald/Recover/Ice Beam/Dragon Tail"),
    plusle_r=S("PLUSLE", "Life Orb", "Lightning Rod", "Timid", SPOFF, "Nasty Plot/Thunderbolt/Psychic/Encore"),
)
BRENDAN_NICK = {"POOCHYENA": "Nana", "MIGHTYENA": "Nana", "SKITTY": "Coco", "DELCATTY": "Coco",
                "CASTFORM_NORMAL": "Popo", "MILOTIC": "Mimi", "KIRLIA": "Ruru", "GARDEVOIR": "Ruru"}   # Plusle: no nickname on Serebii

# RIVAL[who][fight][tier] = rows; ("STARTER", offset) is the rival's starter. Normal rows: (set, level).
# Hard/Radical rows: (set, offset from the ace).
RIVAL = {
    "MAY": {
        "ROUTE_103": dict(Normal=[], Hard=[], Radical=[]),
        "RUSTBORO": dict(Normal=[("n_beautifly", 13)],
                         Hard=[("beautifly_h", -2), ("skitty_h", -2)],
                         Radical=[("beautifly_r", -1), ("skitty_r", -2), ("munchlax_r", -1)]),
        "ROUTE_110": dict(Normal=[("n_beautifly2", 18), ("n_aron", 18)],
                          Hard=[("beautifly_h", -2), ("aron_h", -1), ("munchlax_h", -2)],
                          Radical=[("beautifly_r", -1), ("lairon_r", -1), ("munchlax_r", -1), ("skitty_r", -2)]),
        "ROUTE_119": dict(Normal=[("n_lairon", 29), ("n_donphan", 29)],
                          Hard=[("lairon_h", -1), ("donphan_h", -1), ("tropius_h", -2), ("glaceon_h", -2)],
                          Radical=[("aggron_r", -1), ("donphan_r", -1), ("tropius_r", -2), ("glaceon_r", -1), ("beautifly_r", -2)]),
        "LILYCOVE": dict(Normal=[("n_tropius", 31), ("n_glaceon", 32), ("n_lairon", 32)],
                         Hard=[("aggron_h", -1), ("donphan_h", -2), ("tropius_h", -2), ("wailord_h", -2), ("glaceon_h", -2)],
                         Radical=[("aggron_r", -1), ("donphan_r", -1), ("wailord_r", -2), ("relicanth_r", -2), ("glaceon_r", -2)]),
    },
    "BRENDAN": {
        "ROUTE_103": dict(Normal=[], Hard=[], Radical=[]),
        "RUSTBORO": dict(Normal=[("n_poochyena", 13)],
                         Hard=[("poochyena_h", -2), ("skitty_h", -2)],
                         Radical=[("mightyena_r", -1), ("skitty_h", -2), ("kirlia_r", -1)]),
        "ROUTE_110": dict(Normal=[("n_mightyena", 18), ("n_skitty", 18)],
                          Hard=[("mightyena_h", -1), ("delcatty_h", -2), ("kirlia_h", -2)],
                          Radical=[("mightyena_r", -1), ("delcatty_r", -1), ("kirlia_r", -1), ("plusle_r", -2)]),
        "ROUTE_119": dict(Normal=[("n_mightyena2", 29), ("n_castform", 29)],
                          Hard=[("mightyena_h", -1), ("castform_h", -2), ("kirlia_h", -2), ("milotic_h", -1)],
                          Radical=[("mightyena_r", -1), ("castform_r", -1), ("gardevoir_r", -1), ("milotic_r", -1), ("delcatty_r", -2)]),
        "LILYCOVE": dict(Normal=[("n_delcatty", 31), ("n_milotic", 32), ("n_mightyena2", 32)],
                         Hard=[("mightyena_h", -2), ("delcatty_h", -2), ("castform_h", -2), ("milotic_h", -1), ("gardevoir_h", -1)],
                         Radical=[("mightyena_r", -2), ("castform_r", -2), ("milotic_r", -1), ("gardevoir_r", -1), ("plusle_r", -2)]),
    },
}
# Radical Route 103: a second Pokemon next to the starter (May's anime Wurmple, Ruby's Nana).
R103_EXTRA = {"MAY": S("WURMPLE", "Focus Sash", "Shield Dust", "Jolly", OFF, "Tackle/Poison Sting/String Shot/Bug Bite"),
              "BRENDAN": S("POOCHYENA", "Oran Berry", "Quick Feet", "Jolly", OFF, "Tackle/Bite/Howl/Sand Attack")}

# ---------------------------------------------------------------- Aqua and Magma
# Magma's type is Fire/Ground, Aqua's Water; Mightyena/Golbat/Crobat/Swellow count as off-type (rule 8).
EV = dict(
    mightyena_e=S("MIGHTYENA", "Sitrus Berry", "Intimidate", "Jolly", OFF, "Crunch/Sucker Punch/Roar/Swagger"),
    mightyena_er=S("MIGHTYENA", "Life Orb", "Moxie", "Jolly", OFF, "Crunch/Sucker Punch/Play Rough/Fire Fang"),
    golbat_e=S("GOLBAT", "Sharp Beak", "Inner Focus", "Jolly", OFF, "Wing Attack/Poison Fang/Confuse Ray/Bite"),
    crobat_e=S("CROBAT", "Sitrus Berry", "Inner Focus", "Jolly", OFF, "Cross Poison/Brave Bird/Confuse Ray/Taunt"),
    crobat_er=S("CROBAT", "Life Orb", "Infiltrator", "Jolly", OFF, "Brave Bird/Cross Poison/U-turn/Super Fang"),
    swellow_e=S("SWELLOW", "Sharp Beak", "Guts", "Jolly", OFF, "Aerial Ace/Quick Attack/Double Team/Endeavor"),
    swellow_er=S("SWELLOW", "Flame Orb", "Guts", "Jolly", OFF, "Facade/Brave Bird/Quick Attack/U-turn"),
    # Magma
    numel_e=S("NUMEL", "Charcoal", "Own Tempo", "Modest", "252 0 0 252 4 0", "Ember/Magnitude/Take Down/Focus Energy"),
    torkoal_e=S("TORKOAL", "Charcoal", "White Smoke", "Quiet", "252 0 4 252 0 0", "Flamethrower/Smokescreen/Body Slam/Protect"),
    torkoal_e2=S("TORKOAL", "Sitrus Berry", "White Smoke", "Quiet", "252 0 4 252 0 0", "Flamethrower/Earth Power/Yawn/Protect"),
    torkoal_er=S("TORKOAL", "Heat Rock", "Drought", "Quiet", "252 0 4 252 0 0", "Heat Wave/Earth Power/Yawn/Stealth Rock"),
    slugma_er=S("SLUGMA", "Eviolite", "Flame Body", "Bold", BULK, "Flamethrower/Ancient Power/Recover/Yawn"),
    magcargo_e=S("MAGCARGO", "Sitrus Berry", "Flame Body", "Bold", BULK, "Lava Plume/Ancient Power/Recover/Yawn"),
    magcargo_er=S("MAGCARGO", "White Herb", "Flame Body", "Modest", SPOFF, "Shell Smash/Flamethrower/Earth Power/Power Gem"),
    houndoom_e=S("HOUNDOOM", "Black Glasses", "Flash Fire", "Timid", SPOFF, "Flamethrower/Dark Pulse/Will-O-Wisp/Nasty Plot"),
    houndoom_er=S("HOUNDOOM", "Life Orb", "Flash Fire", "Timid", SPOFF, "Nasty Plot/Fire Blast/Dark Pulse/Sludge Bomb"),
    ninetales_er=S("NINETALES", "Charcoal", "Flash Fire", "Timid", SPOFF, "Flamethrower/Solar Beam/Will-O-Wisp/Nasty Plot"),
    rhydon_e=S("RHYDON", "Soft Sand", "Lightning Rod", "Adamant", "252 252 4 0 0 0", "Earthquake/Rock Slide/Megahorn/Protect"),
    rhyperior_er=S("RHYPERIOR", "Weakness Policy", "Solid Rock", "Adamant", "252 252 4 0 0 0", "Earthquake/Rock Wrecker/Megahorn/Ice Punch"),
    camerupt_e1=S("CAMERUPT", "Sitrus Berry", "Solid Rock", "Quiet", "252 0 0 252 4 0", "Flamethrower/Earth Power/Rock Slide/Yawn"),
    camerupt_e=S("CAMERUPT", "Passho Berry", "Solid Rock", "Quiet", "252 0 0 252 4 0", "Flamethrower/Earth Power/Rock Slide/Yawn"),
    camerupt_er=S("CAMERUPT", "Choice Specs", "Solid Rock", "Modest", "252 0 0 252 4 0", "Eruption/Earth Power/Fire Blast/Ancient Power"),
    camerupt_er2=S("CAMERUPT", "Life Orb", "Solid Rock", "Quiet", "252 0 0 252 4 0", "Eruption/Earth Power/Solar Beam/Protect"),
    # Aqua
    sharpedo_e=S("SHARPEDO", "Scope Lens", "Rough Skin", "Adamant", OFF, "Crunch/Waterfall/Slash/Protect"),
    sharpedo_er=S("SHARPEDO", "Life Orb", "Speed Boost", "Adamant", OFF, "Protect/Crunch/Waterfall/Psychic Fangs"),
    azumarill_e=S("AZUMARILL", "Sitrus Berry", "Thick Fat", "Adamant", "252 252 4 0 0 0", "Aqua Tail/Play Rough/Rollout/Defense Curl"),
    azumarill_er=S("AZUMARILL", "Choice Band", "Huge Power", "Adamant", "252 252 4 0 0 0", "Aqua Jet/Play Rough/Liquidation/Superpower"),
    gyarados_er=S("GYARADOS", "Lum Berry", "Moxie", "Jolly", OFF, "Dragon Dance/Waterfall/Crunch/Earthquake"),
    lombre_e=S("LOMBRE", "Miracle Seed", "Swift Swim", "Modest", SPOFF, "Water Pulse/Mega Drain/Fake Out/Rain Dance"),
    ludicolo_e=S("LUDICOLO", "Leftovers", "Rain Dish", "Calm", SBULK, "Surf/Giga Drain/Leech Seed/Rain Dance"),
    ludicolo_er=S("LUDICOLO", "Life Orb", "Swift Swim", "Modest", SPOFF, "Hydro Pump/Giga Drain/Ice Beam/Fake Out"),
    vibrava_e=S("VIBRAVA", "Eviolite", "Levitate", "Jolly", OFF, "Bulldoze/Dragon Breath/Rock Slide/Bug Bite"),
    vibrava_er=S("VIBRAVA", "Eviolite", "Levitate", "Jolly", OFF, "Earthquake/Dragon Claw/U-turn/Rock Slide"),
    pelipper_e=S("PELIPPER", "Damp Rock", "Drizzle", "Bold", BULK, "Scald/Air Slash/Roost/Tailwind"),
    pelipper_er=S("PELIPPER", "Damp Rock", "Drizzle", "Modest", "252 0 0 252 4 0", "Hurricane/Scald/U-turn/Tailwind"),
    lanturn_er=S("LANTURN", "Leftovers", "Volt Absorb", "Modest", "252 0 0 252 4 0", "Thunder/Hydro Pump/Ice Beam/Volt Switch"),
    walrein_e=S("WALREIN", "Sitrus Berry", "Thick Fat", "Modest", "252 0 0 252 4 0", "Ice Beam/Surf/Body Slam/Protect"),
    walrein_er=S("WALREIN", "Leftovers", "Ice Body", "Calm", SBULK, "Blizzard/Surf/Protect/Substitute"),
    tentacruel_e=S("TENTACRUEL", "Black Sludge", "Clear Body", "Timid", "252 0 0 4 0 252", "Scald/Sludge Bomb/Toxic Spikes/Rapid Spin"),
    tentacruel_er=S("TENTACRUEL", "Black Sludge", "Rain Dish", "Timid", "252 0 0 4 0 252", "Hydro Pump/Sludge Bomb/Toxic Spikes/Knock Off"),
    kingdra_er=S("KINGDRA", "Choice Specs", "Swift Swim", "Modest", SPOFF, "Hydro Pump/Draco Meteor/Ice Beam/Surf"),
)
# Normal: vanilla team, ace item (rule 4). Hard/Radical rows: (set, offset from the ace).
ADMIN = {
    "TRAINER_TABITHA_MT_CHIMNEY": dict(
        normal_item="Charcoal", ace=2, swap={1: ("NUMEL", "TORKOAL")},   # two vanilla Numel: the 2nd becomes his manga Torkoal
        Hard=[("numel_e", -2), ("mightyena_e", -2), ("swellow_e", -2), ("torkoal_e", 0)],
        Radical=[("camerupt_e1", -1), ("slugma_er", -2), ("mightyena_er", -1), ("swellow_er", -2), ("torkoal_er", 0)]),
    "TRAINER_MAXIE_MT_CHIMNEY": dict(
        normal_item="Sitrus Berry",
        Hard=[("mightyena_e", -2), ("golbat_e", -2), ("houndoom_e", -1), ("camerupt_e1", 0)],
        Radical=[("torkoal_er", -2), ("houndoom_er", -1), ("mightyena_er", -1), ("crobat_er", -1), ("camerupt_er", 0)]),
    "TRAINER_TABITHA_MAGMA_HIDEOUT": dict(
        normal_item="Charcoal",
        Hard=[("mightyena_e", -2), ("swellow_e", -2), ("torkoal_e2", -1), ("magcargo_e", -2), ("camerupt_e", 0)],
        Radical=[("torkoal_er", -1), ("magcargo_er", -2), ("swellow_er", -1), ("mightyena_er", -1), ("ninetales_er", -2), ("camerupt_er2", 0)]),
    "TRAINER_MAXIE_MAGMA_HIDEOUT": dict(
        normal_item="Sitrus Berry",
        Hard=[("mightyena_e", -2), ("crobat_e", -1), ("houndoom_e", -1), ("rhydon_e", -2), ("camerupt_e", 0)],
        Radical=[("torkoal_er", -2), ("houndoom_er", -1), ("crobat_er", -1), ("mightyena_er", -1), ("rhyperior_er", -1), ("camerupt_er", 0)]),
    "TRAINER_TABITHA_MOSSDEEP": dict(   # multi battle with Maxie: 3 at most
        normal_item="Sharp Beak",
        Hard=[("swellow_e", -2), ("torkoal_e2", -1), ("camerupt_e", 0)],
        Radical=[("swellow_er", -1), ("torkoal_er", -1), ("camerupt_er2", 0)]),
    "TRAINER_MAXIE_MOSSDEEP": dict(     # multi battle with Tabitha: 3 at most
        normal_item="Sitrus Berry",
        Hard=[("crobat_e", -2), ("houndoom_e", -1), ("camerupt_e", 0)],
        Radical=[("houndoom_er", -1), ("crobat_er", -1), ("camerupt_er", 0)]),
    "TRAINER_MATT": dict(
        normal_item="Sharp Beak",
        Hard=[("mightyena_e", -2), ("golbat_e", -2), ("azumarill_e", -1), ("sharpedo_e", 0)],
        Radical=[("azumarill_er", -1), ("gyarados_er", -1), ("mightyena_er", -1), ("crobat_er", -1), ("sharpedo_er", 0)]),
    "TRAINER_SHELLY_WEATHER_INSTITUTE": dict(
        normal_item="Sitrus Berry", ace=0,
        Hard=[("lombre_e", -2), ("vibrava_e", -2), ("mightyena_e", -2), ("sharpedo_e", 0)],
        Radical=[("pelipper_er", -2), ("ludicolo_er", -1), ("vibrava_er", -1), ("mightyena_er", -1), ("sharpedo_er", 0)]),
    "TRAINER_SHELLY_SEAFLOOR_CAVERN": dict(
        normal_item="Sitrus Berry", ace=0,
        Hard=[("ludicolo_e", -2), ("vibrava_e", -2), ("pelipper_e", -2), ("mightyena_e", -2), ("sharpedo_e", 0)],
        Radical=[("pelipper_er", -1), ("ludicolo_er", -1), ("vibrava_er", -2), ("lanturn_er", -2), ("mightyena_er", -1), ("sharpedo_er", 0)]),
    "TRAINER_ARCHIE": dict(
        normal_item="Scope Lens",
        Hard=[("walrein_e", -2), ("tentacruel_e", -2), ("crobat_e", -2), ("mightyena_e", -2), ("sharpedo_e", 0)],
        Radical=[("pelipper_er", -2), ("kingdra_er", -2), ("walrein_er", -1), ("tentacruel_er", -1), ("crobat_er", -1), ("sharpedo_er", 0)]),
}
MULTI = {"TRAINER_TABITHA_MOSSDEEP", "TRAINER_MAXIE_MOSSDEEP"}


# ---------------------------------------------------------------- build
def conv(gd, m: dict, tier: str, lvl: int, nick: str, where: str, errors: list, notes: list) -> dict:
    sp = gd.species_by_const.get("SPECIES_" + m["species"])
    if not sp:
        errors.append(f"{where}: unknown species {m['species']}")
        return {}
    ab = ""
    if m["ability"]:
        ab = J.to_const("ABILITY", m["ability"])
        if ab not in sp["abilities"]:
            errors.append(f"{where} {m['species']}: ability {m['ability']} not in {sp['abilities']}")
    item = ""
    if m["item"]:
        it = gd.item(m["item"])
        if not it:
            errors.append(f"{where}: unknown item {m['item']}")
        else:
            item = it["const"]
    moves = []
    for mv in m["moves"]:
        md = gd.move(mv)
        if not md:
            errors.append(f"{where} {m['species']}: unknown move {mv}")
        else:
            moves.append(md["const"])
    evs = m["evs"]
    if evs and (sum(evs) > 510 or max(evs) > 252):
        errors.append(f"{where} {m['species']}: EVs {evs}")
    if len(nick) > 10:
        errors.append(f"{where}: nickname {nick} longer than 10")
    how = gd.legal_moves(sp, lvl)
    bad = [gd.moves[gd.move_by_const[c]["id"]]["name"] for c in moves if gd.move_by_const[c]["id"] not in how]
    if bad:
        notes.append(f"{where} {sp['name']} Lv{lvl}: {', '.join(bad)}")
    return {"species": sp["const"], "level": lvl, "item": item, "ability": ab, "nature": m["nature"],
            "ivs": {"Easy": [0] * 6, "Normal": [20] * 6}.get(tier, [31] * 6), "evs": evs if tier in ("Hard", "Radical") else None,
            "moves": moves, "gender": "", "nickname": nick, "shiny": bool(m.get("shiny"))}


def rival_teams(gd, van, errors, notes):
    out = {}
    for who, lib, nicks in (("MAY", MAY, MAY_NICK), ("BRENDAN", BRENDAN, BRENDAN_NICK)):
        for fight in FIGHTS:
            for player in ("TREECKO", "TORCHIC", "MUDKIP"):
                tid = f"TRAINER_{who}_{fight}_{player}"
                if tid not in van:
                    errors.append(f"{tid}: no vanilla block")
                    continue
                plan = RIVAL[who][fight]
                acelv = up10(STARTER_LV[fight])
                for tier in ("Easy", "Normal", "Hard", "Radical"):
                    line = WEAK[player] if tier == "Easy" else STRONG[player]
                    srow = STARTER[line][fight]["Normal" if tier == "Easy" else tier]
                    where = f"{tid} [{tier}]"
                    mons = []
                    rows = plan["Normal" if tier == "Easy" else tier]
                    for key, n in rows:
                        s = lib[key]
                        lv = n if tier == "Normal" else easy(n) if tier == "Easy" else acelv + n
                        mons.append(conv(gd, s, tier, lv, nicks.get(s["species"], ""), where, errors, notes))
                    if tier == "Radical" and fight == "ROUTE_103":
                        s = R103_EXTRA[who]
                        mons.append(conv(gd, s, tier, acelv - 1, nicks.get(s["species"], ""), where, errors, notes))
                    slv = STARTER_LV[fight] if tier == "Normal" else easy(STARTER_LV[fight]) if tier == "Easy" else acelv
                    mons.append(conv(gd, srow, tier, slv, NICK[who].get(line, ""), where, errors, notes))
                    if tier in ("Easy", "Normal") and len(mons) != van[tid]["count"]:
                        errors.append(f"{where}: {len(mons)} Pokémon, vanilla has {van[tid]['count']}")
                    out.setdefault(tid, {})[tier] = {"items": van[tid]["items"], "double": van[tid]["double"], "mons": mons}
    return out


def admin_teams(gd, van, errors, notes):
    import teams as page
    text = PARTY.read_text(encoding="utf-8")
    out = {}
    for tid, plan in ADMIN.items():
        m = re.search(rf"^=== {tid} ===\n.*?(?=^=== |\Z)", text, re.S | re.M)
        base = page.team_from_block(gd, m.group(0))
        mons = base["mons"]
        for i, (old, new) in plan.get("swap", {}).items():
            nth = [k for k, x in enumerate(mons) if x["species"] == "SPECIES_" + old][i]
            mons[nth]["species"] = "SPECIES_" + new
            mons[nth]["moves"] = [gd.move(x)["const"] for x in ("Flamethrower", "Smokescreen", "Body Slam", "Protect")]
        for x in mons:
            x["ivs"], x["evs"], x["item"] = [20] * 6, None, ""
        ace_i = plan.get("ace", max(range(len(mons)), key=lambda k: (mons[k]["level"], k)))
        mons[ace_i]["item"] = gd.item(plan["normal_item"])["const"]
        out.setdefault(tid, {})["Normal"] = {"items": base["items"], "double": base["double"], "mons": mons}
        acelv = up10(mons[ace_i]["level"])
        for tier in ("Hard", "Radical"):
            ms = [conv(gd, EV[k], tier, acelv + o, "", f"{tid} [{tier}]", errors, notes) for k, o in plan[tier]]
            if tid in MULTI and len(ms) > 3:
                errors.append(f"{tid} [{tier}]: multi battle, {len(ms)} Pokémon")
            out[tid][tier] = {"items": base["items"], "double": base["double"], "mons": ms}
    return out


def main():
    gd = J.GameData()
    van = vanilla_blocks()
    errors, notes = [], []
    teams = rival_teams(gd, van, errors, notes)
    teams.update(admin_teams(gd, van, errors, notes))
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

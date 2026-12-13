"""Draft Normal/Hard/Radical teams for the gym leaders, Elite Four, Champion and Steven (user request 2026-12-11).

Run: py jade/tools/team_draft.py [--write]
Without --write it only prints the report. With --write it merges the drafts into jade/input/trainers.json
(the team page's file). It never touches TRAINER_ROXANNE_* or TRAINER_BRAWLY_1's Normal team (the user's own
work). Rules are the user's, listed in ROADMAP decision G5-j. Easy is left automatic (the Normal team, -10%).
Hard gives Eviolite only to frail or defensive Pokemon (user, 2026-12-11); Radical may use it freely.
Once the user edits a drafted team on the page, don't rerun --write for it: it would overwrite the edit.

Level rules, taken from the user's Roxanne teams:
- First fight: Hard and Radical ace = vanilla ace +10%, rounded half up (also the Hard level cap).
- Rematches: Roxanne's aces, shifted by the leader's vanilla-ace gap to Roxanne at the same stage.
  Hard 55/61/77/81, Radical 58/66/87/91 (+1 legendary). The user confirmed 81 (2026-12-11).
- Ace 0; others -1..-4. Hard legendaries (Rematch 3 on) are at the ace's level; Radical ones ace+1.
- Radical aces stop at 99 so the legendary can be 100.
- Normal rematch teams: every Pokemon holds an item (REMATCH_ITEM). First fights: only the ace.
- Rematch 4 (a leader's last fight): the legendary joins Normal (and so the automatic Easy) at ace+1,
  replacing one Pokemon so the team keeps the vanilla size.
- Steven (post-game, one fight): Registeel (manga) on Hard at the ace's level and on Radical at ace+1.
"""
from __future__ import annotations

import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade as J  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
TEAMS = ROOT / "jade" / "input" / "trainers.json"
PARTY = ROOT / "src" / "data" / "trainers.party"

ROX = {1: 15, 2: 37, 3: 42, 4: 47, 5: 52}           # Roxanne's vanilla aces
HARD_T = {2: 55, 3: 61, 4: 77, 5: 81}
RAD_T = {2: 58, 3: 66, 4: 87, 5: 91}
VANILLA_ACE = {  # stage -> vanilla ace, from trainers.party
    "BRAWLY": {1: 19, 2: 37, 3: 42, 4: 47, 5: 52},
    "WATTSON": {1: 24, 2: 40, 3: 45, 4: 50, 5: 55},
    "FLANNERY": {1: 29, 2: 40, 3: 45, 4: 50, 5: 55},
    "NORMAN": {1: 31, 2: 45, 3: 50, 4: 55, 5: 60},
    "WINONA": {1: 33, 2: 45, 3: 50, 4: 55, 5: 60},
    "TATE_AND_LIZA": {1: 42, 2: 50, 3: 55, 4: 60, 5: 65},
    "JUAN": {1: 46, 2: 51, 3: 56, 4: 61, 5: 66},
}
SINGLE_ACE = {"SIDNEY": 49, "PHOEBE": 51, "GLACIA": 53, "DRAKE": 55, "WALLACE": 58, "STEVEN": 78}


def up10(v: int) -> int:
    return int(v * 1.1 + 0.5)


def ace(who: str, stage: int, tier: str) -> int:
    if who in SINGLE_ACE or stage == 1:
        return up10(SINGLE_ACE.get(who) or VANILLA_ACE[who][1])
    d = VANILLA_ACE[who][stage] - ROX[stage]
    return min(100, HARD_T[stage] + d) if tier == "Hard" else min(99, RAD_T[stage] + d)


# ---------------------------------------------------------------- sets
def S(sp, item, ab, nat, evs, moves, **kw):
    return dict(species=sp, item=item, ability=ab, nature=nat,
                evs=[int(x) for x in evs.split()] if evs else None, moves=moves.split("/"), **kw)


def N(sp, ab, nat, moves):      # Normal: IVs 20, no EVs; items come from the team line or REMATCH_ITEM
    return dict(species=sp, item="", ability=ab, nature=nat, evs=None, moves=moves.split("/"))


OFF = "0 252 0 0 4 252"         # physical sweeper
SPOFF = "0 0 0 252 4 252"       # special sweeper
# ---- Brawly (Fighting). Legendary: Zapdos-Galar. Media: Makuhita->Hariyama (anime), Machop->Machoke (manga).
BR = dict(
    hari_h1=S("HARIYAMA", "Sitrus Berry", "Guts", "Adamant", "252 252 4 0 0 0", "Fake Out/Force Palm/Protect/Knock Off"),
    machoke_h=S("MACHOKE", "Black Belt", "Guts", "Adamant", "252 252 0 0 4 0", "Karate Chop/Rock Tomb/Knock Off/Bulk Up"),
    meditite_h=S("MEDITITE", "Eviolite", "Pure Power", "Jolly", OFF, "Fake Out/Drain Punch/Zen Headbutt/Bullet Punch"),
    mankey_h=S("MANKEY", "Muscle Band", "Defiant", "Jolly", OFF, "Brick Break/U-turn/Rock Tomb/Bulk Up"),
    hari_r1=S("HARIYAMA", "Flame Orb", "Guts", "Adamant", "252 252 4 0 0 0", "Fake Out/Close Combat/Knock Off/Bullet Punch"),
    machoke_r=S("MACHOKE", "Eviolite", "No Guard", "Adamant", "252 252 4 0 0 0", "Dynamic Punch/Knock Off/Rock Slide/Bullet Punch"),
    meditite_r=S("MEDITITE", "Choice Band", "Pure Power", "Jolly", OFF, "High Jump Kick/Zen Headbutt/Bullet Punch/Ice Punch"),
    lee_r=S("HITMONLEE", "Life Orb", "Reckless", "Jolly", OFF, "High Jump Kick/Blaze Kick/Rock Slide/Fake Out"),
    tauros_r=S("TAUROS_PALDEA_COMBAT", "Choice Scarf", "Intimidate", "Jolly", OFF, "Close Combat/Raging Bull/Zen Headbutt/Rock Slide"),
    hera_r=S("HERACROSS", "Focus Sash", "Moxie", "Jolly", OFF, "Close Combat/Megahorn/Rock Slide/Knock Off"),
    hari_h=S("HARIYAMA", "Assault Vest", "Thick Fat", "Adamant", "252 252 0 0 4 0", "Fake Out/Close Combat/Knock Off/Bullet Punch"),
    hari_r=S("HARIYAMA", "Flame Orb", "Guts", "Adamant", "252 252 4 0 0 0", "Fake Out/Close Combat/Headlong Rush/Knock Off"),
    machamp_h=S("MACHAMP", "Assault Vest", "Guts", "Adamant", "252 252 0 0 4 0", "Close Combat/Knock Off/Rock Slide/Bullet Punch"),
    machamp_r=S("MACHAMP", "Expert Belt", "No Guard", "Adamant", "252 252 4 0 0 0", "Dynamic Punch/Stone Edge/Knock Off/Bullet Punch"),
    top_h=S("HITMONTOP", "Sitrus Berry", "Intimidate", "Careful", "252 4 0 0 252 0", "Fake Out/Close Combat/Wide Guard/Sucker Punch"),
    top_r=S("HITMONTOP", "Rocky Helmet", "Intimidate", "Impish", "252 4 252 0 0 0", "Fake Out/Close Combat/Wide Guard/Triple Axel"),
    medicham_h=S("MEDICHAM", "Life Orb", "Pure Power", "Jolly", OFF, "High Jump Kick/Zen Headbutt/Bullet Punch/Fake Out"),
    medicham_r=S("MEDICHAM", "Choice Band", "Pure Power", "Jolly", OFF, "High Jump Kick/Zen Headbutt/Ice Punch/Bullet Punch"),
    breloom_h=S("BRELOOM", "Toxic Orb", "Poison Heal", "Adamant", "252 252 4 0 0 0", "Spore/Drain Punch/Seed Bomb/Protect"),
    breloom_r=S("BRELOOM", "Focus Sash", "Technician", "Jolly", OFF, "Spore/Mach Punch/Bullet Seed/Rock Tomb"),
    poliwrath_h=S("POLIWRATH", "Sitrus Berry", "Water Absorb", "Adamant", "252 252 4 0 0 0", "Liquidation/Close Combat/Ice Punch/Bulk Up"),
    ape_h=S("ANNIHILAPE", "Leftovers", "Defiant", "Careful", "252 4 0 0 252 0", "Bulk Up/Rage Fist/Drain Punch/Protect"),
    ape_r=S("ANNIHILAPE", "Choice Band", "Defiant", "Jolly", OFF, "Rage Fist/Close Combat/U-turn/Gunk Shot"),
    zapg_h=S("ZAPDOS_GALAR", "Choice Scarf", "Defiant", "Jolly", OFF, "Thunderous Kick/Brave Bird/U-turn/Close Combat"),
    zapg_r=S("ZAPDOS_GALAR", "Choice Band", "Defiant", "Jolly", OFF, "Thunderous Kick/Brave Bird/Close Combat/U-turn"),
    # Normal
    n_machamp=N("MACHAMP", "", "Adamant", "Cross Chop/Rock Slide/Knock Off/Bulk Up"),
    n_meditite=N("MEDITITE", "", "Jolly", "Drain Punch/Zen Headbutt/Detect/Bulk Up"),
    n_medicham=N("MEDICHAM", "", "Jolly", "High Jump Kick/Zen Headbutt/Ice Punch/Detect"),
    n_top=N("HITMONTOP", "Intimidate", "Careful", "Fake Out/Triple Kick/Sucker Punch/Detect"),
    n_chan=N("HITMONCHAN", "", "Adamant", "Mach Punch/Fire Punch/Ice Punch/Thunder Punch"),
    n_lee=N("HITMONLEE", "", "Adamant", "High Jump Kick/Blaze Kick/Rock Slide/Fake Out"),
    n_hari=N("HARIYAMA", "Thick Fat", "Adamant", "Fake Out/Close Combat/Knock Off/Bulk Up"),
    n_zapg=N("ZAPDOS_GALAR", "Defiant", "Adamant", "Brave Bird/Low Kick/Bulk Up/Reversal"),
)
# ---- Wattson (Electric). Legendary: Raikou. Media: Electrike->Manectric (anime), Magneton, Voltorb/Electrode (manga).
# No Lightning Rod in his rematch doubles: it would pull in the partner's Electric moves.
WA = dict(
    manectric_h1=S("MANECTRIC", "Life Orb", "Lightning Rod", "Timid", SPOFF, "Thunderbolt/Flamethrower/Volt Switch/Snarl"),
    magneton_h1=S("MAGNETON", "Magnet", "Sturdy", "Modest", "252 0 0 252 4 0", "Thunderbolt/Flash Cannon/Thunder Wave/Volt Switch"),
    flaaffy_h=S("FLAAFFY", "Eviolite", "Static", "Bold", "252 0 252 4 0 0", "Discharge/Power Gem/Cotton Guard/Thunder Wave"),
    electrodeh_h1=S("ELECTRODE_HISUI", "Focus Sash", "Aftermath", "Timid", SPOFF, "Volt Switch/Giga Drain/Thunder Wave/Taunt"),
    pikachu_h=S("PIKACHU", "Light Ball", "Lightning Rod", "Hasty", "0 252 0 4 0 252", "Volt Tackle/Iron Tail/Quick Attack/Grass Knot"),
    manectric_r1=S("MANECTRIC", "Choice Specs", "Lightning Rod", "Timid", SPOFF, "Thunderbolt/Flamethrower/Volt Switch/Signal Beam"),
    magneton_r1=S("MAGNETON", "Choice Scarf", "Magnet Pull", "Timid", SPOFF, "Thunderbolt/Flash Cannon/Volt Switch/Tri Attack"),
    porygon2_r=S("PORYGON2", "Eviolite", "Download", "Bold", "252 0 252 4 0 0", "Tri Attack/Thunderbolt/Ice Beam/Recover"),
    manectric_h=S("MANECTRIC", "Life Orb", "Static", "Timid", SPOFF, "Thunderbolt/Overheat/Volt Switch/Snarl"),
    manectric_r=S("MANECTRIC", "Choice Specs", "Static", "Timid", SPOFF, "Thunderbolt/Overheat/Volt Switch/Electroweb"),
    magnezone_h=S("MAGNEZONE", "Assault Vest", "Analytic", "Modest", "252 0 0 252 4 0", "Thunderbolt/Flash Cannon/Volt Switch/Tri Attack"),
    magnezone_r=S("MAGNEZONE", "Choice Specs", "Analytic", "Modest", "252 0 0 252 4 0", "Thunderbolt/Flash Cannon/Volt Switch/Discharge"),
    ampharos_h=S("AMPHAROS", "Leftovers", "Static", "Modest", "252 0 0 252 4 0", "Thunderbolt/Dazzling Gleam/Dragon Pulse/Thunder Wave"),
    electrodeh_h=S("ELECTRODE_HISUI", "Focus Sash", "Aftermath", "Timid", SPOFF, "Electroweb/Leaf Storm/Taunt/Thunder Wave"),
    raichu_h=S("RAICHU", "Life Orb", "Static", "Timid", SPOFF, "Fake Out/Thunderbolt/Grass Knot/Nasty Plot"),
    lanturn_h=S("LANTURN", "Sitrus Berry", "Volt Absorb", "Bold", "252 0 252 4 0 0", "Scald/Volt Switch/Thunder Wave/Heal Bell"),
    vire_h=S("ELECTIVIRE", "Life Orb", "Motor Drive", "Adamant", OFF, "Wild Charge/Ice Punch/Cross Chop/Fire Punch"),
    vire_r=S("ELECTIVIRE", "Expert Belt", "Motor Drive", "Jolly", OFF, "Supercell Slam/Ice Punch/Earthquake/Cross Chop"),
    jolteon_h=S("JOLTEON", "Life Orb", "Volt Absorb", "Timid", SPOFF, "Thunderbolt/Shadow Ball/Volt Switch/Protect"),
    jolteon_r=S("JOLTEON", "Choice Specs", "Volt Absorb", "Timid", SPOFF, "Thunderbolt/Shadow Ball/Volt Switch/Hyper Voice"),
    pz_r=S("PORYGON_Z", "Life Orb", "Adaptability", "Timid", SPOFF, "Nasty Plot/Tri Attack/Thunderbolt/Protect"),
    raikou_h=S("RAIKOU", "Leftovers", "Beast Boost", "Timid", SPOFF, "Thunderbolt/Shadow Ball/Calm Mind/Protect"),
    raikou_r=S("RAIKOU", "Life Orb", "Electric Surge", "Timid", SPOFF, "Thunderbolt/Shadow Ball/Volt Switch/Extrasensory"),
    n_voltorb=N("VOLTORB", "", "", "Spark/Swift/Self-Destruct/Thunder Wave"),
    n_electrike=N("ELECTRIKE", "", "", "Spark/Quick Attack/Bite/Howl"),
    n_magneton=N("MAGNETON", "", "Modest", "Thunderbolt/Mirror Shot/Thunder Wave/Supersonic"),
    n_manectric=N("MANECTRIC", "", "Timid", "Shock Wave/Quick Attack/Thunder Wave/Bite"),
    n_manectric2=N("MANECTRIC", "", "Timid", "Thunderbolt/Flamethrower/Bite/Quick Attack"),
    n_mareep=N("MAREEP", "", "", "Discharge/Cotton Guard/Thunder Wave/Take Down"),
    n_electrode=N("ELECTRODE", "", "", "Discharge/Explosion/Light Screen/Thunder Wave"),
    n_pikachu=N("PIKACHU", "", "", "Thunderbolt/Quick Attack/Thunder Wave/Iron Tail"),
    n_flaaffy=N("FLAAFFY", "", "", "Thunder Punch/Power Gem/Cotton Guard/Thunder Wave"),
    n_raichu=N("RAICHU", "", "", "Fake Out/Thunderbolt/Brick Break/Thunder Wave"),
    n_ampharos=N("AMPHAROS", "", "Modest", "Thunderbolt/Power Gem/Thunder Wave/Dragon Pulse"),
    n_electabuzz=N("ELECTABUZZ", "", "", "Thunder Punch/Ice Punch/Fire Punch/Light Screen"),
    n_raikou=N("RAIKOU", "Electric Surge", "Timid", "Thunderbolt/Extrasensory/Calm Mind/Crunch"),
)
# ---- Flannery (Fire). Legendary: Entei (Strong Jaw in this build). Media: Torkoal, Slugma->Magcargo (anime), Vulpix (manga).
FL = dict(
    torkoal_h1=S("TORKOAL", "Charcoal", "Drought", "Quiet", "252 0 4 252 0 0", "Overheat/Earth Power/Stealth Rock/Yawn"),
    magcargo_h1=S("MAGCARGO", "Sitrus Berry", "Flame Body", "Bold", "252 0 252 4 0 0", "Lava Plume/Recover/Stealth Rock/Yawn"),
    camerupt_h1=S("CAMERUPT", "Passho Berry", "Solid Rock", "Quiet", "252 0 0 252 4 0", "Flamethrower/Earth Power/Rock Slide/Yawn"),
    ninetales_h1=S("NINETALES", "Charcoal", "Flash Fire", "Timid", SPOFF, "Flamethrower/Extrasensory/Will-O-Wisp/Nasty Plot"),
    houndoom_h1=S("HOUNDOOM", "Black Glasses", "Flash Fire", "Timid", SPOFF, "Flamethrower/Dark Pulse/Sludge Bomb/Nasty Plot"),
    torkoal_r1=S("TORKOAL", "Choice Specs", "Drought", "Quiet", "252 0 4 252 0 0", "Eruption/Earth Power/Solar Beam/Overheat"),
    magcargo_r=S("MAGCARGO", "White Herb", "Flame Body", "Modest", SPOFF, "Shell Smash/Flamethrower/Earth Power/Power Gem"),
    arcanineh_r=S("ARCANINE_HISUI", "Choice Band", "Rock Head", "Adamant", OFF, "Head Smash/Flare Blitz/Extreme Speed/Close Combat"),
    houndoom_r1=S("HOUNDOOM", "Life Orb", "Flash Fire", "Timid", SPOFF, "Nasty Plot/Flamethrower/Dark Pulse/Sludge Bomb"),
    ninetales_r1=S("NINETALES", "Focus Sash", "Flash Fire", "Timid", SPOFF, "Flamethrower/Solar Beam/Hypnosis/Nasty Plot"),
    torkoal_h=S("TORKOAL", "Heat Rock", "Drought", "Quiet", "252 0 4 252 0 0", "Heat Wave/Earth Power/Solar Beam/Protect"),
    torkoal_r=S("TORKOAL", "Choice Specs", "Drought", "Quiet", "252 0 4 252 0 0", "Eruption/Heat Wave/Earth Power/Solar Beam"),
    magcargo_h=S("MAGCARGO", "Sitrus Berry", "Flame Body", "Bold", "252 0 252 4 0 0", "Heat Wave/Recover/Stealth Rock/Yawn"),
    camerupt_h=S("CAMERUPT", "Passho Berry", "Solid Rock", "Quiet", "252 0 0 252 4 0", "Heat Wave/Earth Power/Yawn/Protect"),
    ninetales_h=S("NINETALES", "Charcoal", "Flash Fire", "Timid", SPOFF, "Heat Wave/Extrasensory/Will-O-Wisp/Nasty Plot"),
    ninetales_r=S("NINETALES", "Life Orb", "Flash Fire", "Timid", SPOFF, "Nasty Plot/Heat Wave/Solar Beam/Protect"),
    rapidash_h=S("RAPIDASH", "Life Orb", "Flash Fire", "Jolly", OFF, "Flare Blitz/Wild Charge/High Horsepower/Protect"),
    houndoom_h=S("HOUNDOOM", "Life Orb", "Flash Fire", "Timid", SPOFF, "Heat Wave/Dark Pulse/Sludge Bomb/Nasty Plot"),
    houndoom_r=S("HOUNDOOM", "Choice Specs", "Flash Fire", "Timid", SPOFF, "Heat Wave/Dark Pulse/Sludge Bomb/Overheat"),
    arcanine_h=S("ARCANINE", "Sitrus Berry", "Intimidate", "Adamant", "252 252 0 0 4 0", "Flare Blitz/Extreme Speed/Wild Charge/Protect"),
    typh_h=S("TYPHLOSION_HISUI", "Choice Scarf", "Frisk", "Timid", SPOFF, "Eruption/Shadow Ball/Heat Wave/Focus Blast"),
    typh_r=S("TYPHLOSION_HISUI", "Choice Specs", "Frisk", "Timid", SPOFF, "Eruption/Infernal Parade/Shadow Ball/Heat Wave"),
    entei_h=S("ENTEI", "Charcoal", "Strong Jaw", "Adamant", OFF, "Sacred Fire/Crunch/Thunder Fang/Extreme Speed"),
    entei_r=S("ENTEI", "Choice Band", "Strong Jaw", "Adamant", OFF, "Sacred Fire/Crunch/Thunder Fang/Psychic Fangs"),
    n_numel=N("NUMEL", "", "", "Flame Burst/Magnitude/Take Down/Focus Energy"),
    n_slugma=N("SLUGMA", "", "", "Flame Burst/Rock Throw/Harden/Yawn"),
    n_camerupt1=N("CAMERUPT", "", "", "Flame Burst/Magnitude/Rock Tomb/Take Down"),
    n_torkoal=N("TORKOAL", "", "", "Overheat/Body Slam/Sunny Day/Smokescreen"),
    n_magcargo=N("MAGCARGO", "", "", "Flamethrower/Ancient Power/Amnesia/Yawn"),
    n_ponyta=N("PONYTA", "", "", "Flame Charge/Stomp/Take Down/Agility"),
    n_rapidash=N("RAPIDASH", "", "", "Fire Blast/Bounce/Megahorn/Agility"),
    n_camerupt=N("CAMERUPT", "", "", "Flamethrower/Earth Power/Rock Slide/Yawn"),
    n_torkoal2=N("TORKOAL", "", "Quiet", "Overheat/Body Slam/Sunny Day/Curse"),
    n_growlithe=N("GROWLITHE", "", "", "Flamethrower/Crunch/Helping Hand/Take Down"),
    n_arcanine=N("ARCANINE", "", "", "Flare Blitz/Extreme Speed/Crunch/Helping Hand"),
    n_houndour=N("HOUNDOUR", "", "", "Flamethrower/Crunch/Will-O-Wisp/Roar"),
    n_houndoom=N("HOUNDOOM", "", "", "Flamethrower/Dark Pulse/Will-O-Wisp/Nasty Plot"),
    n_entei=N("ENTEI", "Strong Jaw", "Adamant", "Sacred Fire/Crunch/Thunder Fang/Stomp"),
)
# ---- Norman (Normal). Legendary: Mew (no Normal-type legendary in Gens 1-3). Media: Slaking, Vigoroth,
#      Spinda (anime/manga), Flygon (manga, caught by Norman).
NO = dict(
    slaking_h1=S("SLAKING", "Choice Band", "Truant", "Jolly", OFF, "Giga Impact/Double-Edge/Earthquake/Knock Off"),
    vigoroth_h=S("VIGOROTH", "Leftovers", "Vital Spirit", "Adamant", "252 252 4 0 0 0", "Bulk Up/Slack Off/Body Slam/Knock Off"),
    vigoroth_r=S("VIGOROTH", "Eviolite", "Vital Spirit", "Adamant", "252 252 4 0 0 0", "Bulk Up/Slack Off/Body Slam/Knock Off"),
    linoone_h=S("LINOONE", "Life Orb", "Quick Feet", "Jolly", OFF, "Extreme Speed/Facade/Shadow Claw/Seed Bomb"),
    linoone_r=S("LINOONE", "Sitrus Berry", "Gluttony", "Jolly", OFF, "Belly Drum/Extreme Speed/Seed Bomb/Shadow Claw"),
    spinda_h=S("SPINDA", "Sitrus Berry", "Contrary", "Adamant", "252 252 4 0 0 0", "Superpower/Sucker Punch/Fake Out/Teeter Dance"),
    kanga_h=S("KANGASKHAN", "Silk Scarf", "Scrappy", "Adamant", "252 252 0 0 4 0", "Fake Out/Double-Edge/Sucker Punch/Drain Punch"),
    ursaring_r=S("URSARING", "Flame Orb", "Guts", "Adamant", "252 252 0 0 4 0", "Facade/Close Combat/Crunch/Protect"),
    flygon_r=S("FLYGON", "Choice Scarf", "Levitate", "Jolly", OFF, "Earthquake/Dragon Claw/U-turn/Rock Slide"),
    slaking_h=S("SLAKING", "Life Orb", "Truant", "Adamant", OFF, "Giga Impact/Double-Edge/High Horsepower/Knock Off"),
    slaking_r=S("SLAKING", "Choice Band", "Truant", "Adamant", OFF, "Giga Impact/Double-Edge/High Horsepower/Knock Off"),
    blissey_h=S("BLISSEY", "Leftovers", "Natural Cure", "Bold", "252 0 252 0 4 0", "Soft-Boiled/Heal Pulse/Helping Hand/Seismic Toss"),
    ambipom_h=S("AMBIPOM", "Life Orb", "Technician", "Jolly", OFF, "Fake Out/Double Hit/U-turn/Low Kick"),
    ambipom_r=S("AMBIPOM", "Silk Scarf", "Technician", "Jolly", OFF, "Fake Out/Double Hit/U-turn/Low Kick"),
    ursaluna_h=S("URSALUNA", "Flame Orb", "Guts", "Brave", "252 252 0 0 4 0", "Facade/Headlong Rush/Crunch/Protect"),
    snorlax_h=S("SNORLAX", "Leftovers", "Thick Fat", "Careful", "252 4 0 0 252 0", "Body Slam/High Horsepower/Curse/Protect"),
    snorlax_r=S("SNORLAX", "Sitrus Berry", "Gluttony", "Adamant", "252 252 0 0 4 0", "Belly Drum/Double-Edge/High Horsepower/Protect"),
    mew_h=S("MEW", "Life Orb", "Synchronize", "Timid", SPOFF, "Nasty Plot/Hyper Voice/Aura Sphere/Psychic"),
    mew_r=S("MEW", "Expert Belt", "Synchronize", "Timid", SPOFF, "Nasty Plot/Hyper Voice/Aura Sphere/Protect"),
    n_spinda=N("SPINDA", "", "", "Facade/Psybeam/Teeter Dance/Encore"),
    n_vigoroth=N("VIGOROTH", "", "Adamant", "Slash/Facade/Encore/Bulk Up"),
    n_linoone=N("LINOONE", "", "", "Headbutt/Shadow Claw/Covet/Sand Attack"),
    n_slaking1=N("SLAKING", "", "", "Retaliate/Facade/Yawn/Feint Attack"),
    n_chansey=N("CHANSEY", "", "Bold", "Helping Hand/Soft-Boiled/Light Screen/Egg Bomb"),
    n_blissey=N("BLISSEY", "", "Bold", "Helping Hand/Soft-Boiled/Light Screen/Hyper Voice"),
    n_kanga=N("KANGASKHAN", "", "Adamant", "Fake Out/Double-Edge/Crunch/Protect"),
    n_tauros=N("TAUROS", "", "Adamant", "Double-Edge/Zen Headbutt/Rock Slide/Scary Face"),
    n_slaking=N("SLAKING", "", "Adamant", "Facade/Hammer Arm/Yawn/Slack Off"),
    n_mew=N("MEW", "", "Modest", "Psychic/Aura Sphere/Ancient Power/Nasty Plot"),
)
# ---- Winona (Flying). Legendary: Lugia. Media: Altaria, Skarmory, Pelipper, shiny Swellow (anime),
#      Masquerain, Beautifly, Swablu (manga).
WI = dict(
    altaria_h1=S("ALTARIA", "Lum Berry", "Natural Cure", "Adamant", OFF, "Dragon Dance/Dragon Claw/Earthquake/Roost"),
    skarm_h1=S("SKARMORY", "Rocky Helmet", "Sturdy", "Impish", "252 0 252 0 4 0", "Spikes/Drill Peck/Roost/Whirlwind"),
    pelipper_h1=S("PELIPPER", "Damp Rock", "Drizzle", "Modest", "252 0 0 252 4 0", "Scald/Hurricane/U-turn/Roost"),
    swellow_h=S("SWELLOW", "Flame Orb", "Guts", "Jolly", OFF, "Facade/Brave Bird/Quick Attack/U-turn", shiny=True),
    tropius_h=S("TROPIUS", "Sitrus Berry", "Harvest", "Calm", "252 0 4 0 252 0", "Air Slash/Giga Drain/Leech Seed/Protect"),
    masq_h=S("MASQUERAIN", "Focus Sash", "Water Bubble", "Timid", SPOFF, "Sticky Web/Air Slash/Scald/Bug Buzz"),
    masq_r=S("MASQUERAIN", "Focus Sash", "Water Bubble", "Timid", SPOFF, "Quiver Dance/Hurricane/Bug Buzz/Hydro Pump"),
    noctowl_r=S("NOCTOWL", "Wide Lens", "Tinted Lens", "Timid", SPOFF, "Hypnosis/Air Slash/Extrasensory/Nasty Plot"),
    altaria_r1=S("ALTARIA", "Life Orb", "Natural Cure", "Adamant", OFF, "Dragon Dance/Dragon Claw/Brave Bird/Earthquake"),
    altaria_h=S("ALTARIA", "Lum Berry", "Natural Cure", "Adamant", OFF, "Dragon Dance/Dragon Claw/Earthquake/Roost"),
    altaria_r=S("ALTARIA", "Lum Berry", "Cloud Nine", "Adamant", OFF, "Dragon Dance/Dragon Claw/Brave Bird/Earthquake"),
    skarm_h=S("SKARMORY", "Rocky Helmet", "Sturdy", "Impish", "252 0 252 0 4 0", "Tailwind/Brave Bird/Roost/Iron Defense"),
    skarm_r=S("SKARMORY", "Rocky Helmet", "Sturdy", "Impish", "252 0 252 0 4 0", "Tailwind/Body Press/Iron Defense/Roost"),
    pelipper_h=S("PELIPPER", "Damp Rock", "Drizzle", "Modest", "252 0 0 252 4 0", "Hurricane/Scald/Tailwind/Protect"),
    pelipper_r=S("PELIPPER", "Choice Specs", "Drizzle", "Modest", "252 0 0 252 4 0", "Hurricane/Hydro Pump/U-turn/Weather Ball"),
    dnite_h=S("DRAGONITE", "Lum Berry", "Multiscale", "Adamant", OFF, "Extreme Speed/Dragon Claw/Fire Punch/Protect"),
    dnite_r=S("DRAGONITE", "Choice Band", "Multiscale", "Adamant", OFF, "Extreme Speed/Outrage/Fire Punch/Earthquake"),
    swellow_rem=S("SWELLOW", "Flame Orb", "Guts", "Jolly", OFF, "Facade/Brave Bird/Protect/U-turn", shiny=True),
    togekiss_h=S("TOGEKISS", "Sitrus Berry", "Serene Grace", "Timid", SPOFF, "Air Slash/Dazzling Gleam/Follow Me/Protect"),
    togekiss_r=S("TOGEKISS", "Choice Scarf", "Serene Grace", "Timid", SPOFF, "Air Slash/Dazzling Gleam/Mystical Fire/Aura Sphere"),
    crobat_r=S("CROBAT", "Sitrus Berry", "Inner Focus", "Jolly", OFF, "Tailwind/Brave Bird/Super Fang/Taunt"),
    lugia_h=S("LUGIA", "Leftovers", "Multiscale", "Timid", "252 0 0 4 0 252", "Aeroblast/Psychic/Roost/Tailwind"),
    lugia_r=S("LUGIA", "Leftovers", "Multiscale", "Timid", "252 0 0 4 0 252", "Aeroblast/Calm Mind/Roost/Ice Beam"),
    n_swablu=N("SWABLU", "", "", "Aerial Ace/Round/Sing/Safeguard"),
    n_tropius=N("TROPIUS", "", "", "Razor Leaf/Aerial Ace/Sunny Day/Synthesis"),
    n_pelipper=N("PELIPPER", "", "", "Water Pulse/Wing Attack/Protect/Supersonic"),
    n_skarm=N("SKARMORY", "", "", "Steel Wing/Aerial Ace/Spikes/Agility"),
    n_altaria1=N("ALTARIA", "", "", "Dragon Breath/Aerial Ace/Earthquake/Dragon Dance"),
    n_dratini=N("DRATINI", "", "", "Dragon Tail/Thunder Wave/Slam/Agility"),
    n_dragonair=N("DRAGONAIR", "", "", "Dragon Tail/Aqua Tail/Thunder Wave/Dragon Dance"),
    n_dragonite=N("DRAGONITE", "", "", "Dragon Claw/Wing Attack/Fire Punch/Thunder Wave"),
    n_hoothoot=N("HOOTHOOT", "", "", "Hypnosis/Air Slash/Extrasensory/Reflect"),
    n_noctowl=N("NOCTOWL", "", "", "Hypnosis/Air Slash/Extrasensory/Roost"),
    n_tropius2=N("TROPIUS", "", "", "Magical Leaf/Air Slash/Synthesis/Sunny Day"),
    n_pelipper2=N("PELIPPER", "", "", "Water Pulse/Air Slash/Tailwind/Protect"),
    n_altaria=N("ALTARIA", "", "Adamant", "Dragon Claw/Aerial Ace/Dragon Dance/Earthquake"),
    n_lugia=N("LUGIA", "Multiscale", "Modest", "Aeroblast/Extrasensory/Roost/Ancient Power"),
)
# ---- Tate & Liza (Psychic, double battles). Legendary: Jirachi (Tate's Masters sync pair). Media: Solrock, Lunatone.
TL = dict(
    solrock_h1=S("SOLROCK", "Sitrus Berry", "Levitate", "Brave", "252 252 0 0 4 0", "Rock Slide/Zen Headbutt/Trick Room/Will-O-Wisp"),
    lunatone_h1=S("LUNATONE", "Leftovers", "Levitate", "Quiet", "252 0 0 252 4 0", "Psychic/Moonblast/Ice Beam/Protect"),
    claydol_h=S("CLAYDOL", "Mental Herb", "Levitate", "Sassy", "252 4 0 0 252 0", "Trick Room/Earth Power/Psychic/Reflect"),
    xatu_h=S("XATU", "Life Orb", "Magic Bounce", "Timid", SPOFF, "Psychic/Air Slash/Heat Wave/Protect"),
    slowbro_h=S("SLOWBRO", "Leftovers", "Regenerator", "Relaxed", "252 0 252 4 0 0", "Scald/Psychic/Slack Off/Trick Room"),
    exeggutor_r=S("EXEGGUTOR", "Life Orb", "Harvest", "Quiet", "252 0 0 252 4 0", "Psychic/Energy Ball/Sludge Bomb/Protect"),
    gardevoir_r=S("GARDEVOIR", "Choice Specs", "Trace", "Quiet", "252 0 0 252 4 0", "Psychic/Moonblast/Dazzling Gleam/Mystical Fire"),
    solrock_h=S("SOLROCK", "Sitrus Berry", "Levitate", "Brave", "252 252 0 0 4 0", "Rock Slide/Zen Headbutt/Trick Room/Protect"),
    solrock_r=S("SOLROCK", "Life Orb", "Levitate", "Brave", "252 252 0 0 4 0", "Rock Slide/Zen Headbutt/Flare Blitz/Protect"),
    lunatone_h=S("LUNATONE", "Leftovers", "Levitate", "Quiet", "252 0 0 252 4 0", "Psychic/Moonblast/Ice Beam/Protect"),
    lunatone_r=S("LUNATONE", "Life Orb", "Levitate", "Quiet", "252 0 0 252 4 0", "Psychic/Moonblast/Earth Power/Protect"),
    slowking_h=S("SLOWKING", "Sitrus Berry", "Regenerator", "Quiet", "252 0 0 252 4 0", "Scald/Psychic/Trick Room/Slack Off"),
    slowkingg_r=S("SLOWKING_GALAR", "Assault Vest", "Regenerator", "Quiet", "252 0 0 252 4 0", "Sludge Bomb/Psychic/Flamethrower/Ice Beam"),
    hypno_h=S("HYPNO", "Sitrus Berry", "Insomnia", "Calm", "252 0 4 0 252 0", "Psychic/Hypnosis/Thunder Wave/Protect"),
    gardevoir_h=S("GARDEVOIR", "Choice Specs", "Trace", "Modest", SPOFF, "Psychic/Moonblast/Dazzling Gleam/Shadow Ball"),
    gallade_r=S("GALLADE", "Life Orb", "Sharpness", "Brave", "252 252 0 0 4 0", "Sacred Sword/Psycho Cut/Leaf Blade/Trick Room"),
    jirachi_h=S("JIRACHI", "Sitrus Berry", "Serene Grace", "Adamant", "252 252 0 0 4 0", "Iron Head/Play Rough/Follow Me/Protect"),
    jirachi_r=S("JIRACHI", "Life Orb", "Serene Grace", "Brave", "252 252 0 0 4 0", "Iron Head/Play Rough/Zen Headbutt/Protect"),
    n_claydol=N("CLAYDOL", "", "", "Earth Power/Ancient Power/Psychic/Light Screen"),
    n_xatu=N("XATU", "", "", "Psychic/Air Slash/Confuse Ray/Calm Mind"),
    n_lunatone=N("LUNATONE", "", "", "Psychic/Ice Beam/Hypnosis/Calm Mind"),
    n_solrock=N("SOLROCK", "", "", "Rock Slide/Zen Headbutt/Sunny Day/Solar Beam"),
    n_slowpoke=N("SLOWPOKE", "", "", "Water Pulse/Zen Headbutt/Yawn/Slack Off"),
    n_slowking=N("SLOWKING", "", "", "Surf/Psychic/Yawn/Slack Off"),
    n_drowzee=N("DROWZEE", "", "", "Psychic/Hypnosis/Headbutt/Nasty Plot"),
    n_hypno=N("HYPNO", "", "", "Psychic/Hypnosis/Nasty Plot/Protect"),
    n_jirachi=N("JIRACHI", "", "Adamant", "Iron Head/Zen Headbutt/Wish/Protect"),
)
# ---- Juan (Water). Legendary: Suicune (Beast Boost: its Storm Drain would swallow the team's own Water moves).
#      Media: Luvdisc, Whiscash, Sealeo, Milotic (anime), Kingdra (manga).
JU = dict(
    kingdra_h1=S("KINGDRA", "Choice Specs", "Swift Swim", "Modest", SPOFF, "Hydro Pump/Dragon Pulse/Ice Beam/Surf"),
    milotic_h1=S("MILOTIC", "Leftovers", "Competitive", "Bold", "252 0 252 4 0 0", "Scald/Recover/Ice Beam/Haze"),
    crawdaunt_h1=S("CRAWDAUNT", "Life Orb", "Adaptability", "Adamant", OFF, "Crabhammer/Knock Off/Aqua Jet/Swords Dance"),
    whiscash_h=S("WHISCASH", "Sitrus Berry", "Hydration", "Adamant", "252 252 4 0 0 0", "Earthquake/Waterfall/Stone Edge/Dragon Dance"),
    sealeo_h=S("SEALEO", "Eviolite", "Thick Fat", "Bold", "252 0 252 4 0 0", "Surf/Ice Beam/Encore/Rest"),
    luvdisc_h=S("LUVDISC", "Focus Sash", "Swift Swim", "Timid", SPOFF, "Scald/Ice Beam/Charm/Attract"),
    politoed_r1=S("POLITOED", "Damp Rock", "Drizzle", "Bold", "252 0 252 4 0 0", "Scald/Ice Beam/Encore/Hypnosis"),
    ludicolo_r1=S("LUDICOLO", "Life Orb", "Swift Swim", "Modest", SPOFF, "Hydro Pump/Giga Drain/Ice Beam/Focus Blast"),
    cloyster_r=S("CLOYSTER", "White Herb", "Skill Link", "Jolly", OFF, "Shell Smash/Icicle Spear/Rock Blast/Ice Shard"),
    milotic_r1=S("MILOTIC", "Sitrus Berry", "Competitive", "Modest", "252 0 0 252 4 0", "Hydro Pump/Ice Beam/Recover/Dragon Pulse"),
    crawdaunt_r=S("CRAWDAUNT", "Focus Sash", "Adaptability", "Adamant", OFF, "Swords Dance/Crabhammer/Knock Off/Aqua Jet"),
    kingdra_h=S("KINGDRA", "Life Orb", "Swift Swim", "Modest", SPOFF, "Muddy Water/Draco Meteor/Ice Beam/Protect"),
    kingdra_r=S("KINGDRA", "Choice Specs", "Swift Swim", "Modest", SPOFF, "Muddy Water/Hydro Pump/Draco Meteor/Ice Beam"),
    milotic_h=S("MILOTIC", "Leftovers", "Competitive", "Bold", "252 0 252 4 0 0", "Scald/Recover/Ice Beam/Protect"),
    milotic_r=S("MILOTIC", "Sitrus Berry", "Competitive", "Modest", "252 0 0 252 4 0", "Muddy Water/Ice Beam/Recover/Protect"),
    politoed_h=S("POLITOED", "Damp Rock", "Drizzle", "Bold", "252 0 252 4 0 0", "Scald/Ice Beam/Helping Hand/Protect"),
    politoed_r=S("POLITOED", "Damp Rock", "Drizzle", "Calm", "252 0 4 0 252 0", "Scald/Hypnosis/Icy Wind/Helping Hand"),
    walrein_h=S("WALREIN", "Sitrus Berry", "Thick Fat", "Modest", "252 0 0 252 4 0", "Blizzard/Surf/Icy Wind/Protect"),
    crawdaunt_h=S("CRAWDAUNT", "Life Orb", "Adaptability", "Adamant", "252 252 0 0 4 0", "Crabhammer/Knock Off/Aqua Jet/Protect"),
    whiscash_rem=S("WHISCASH", "Sitrus Berry", "Hydration", "Adamant", "252 252 4 0 0 0", "Earthquake/Waterfall/Stone Edge/Dragon Dance"),
    lapras_h=S("LAPRAS", "Assault Vest", "Water Absorb", "Modest", "252 0 0 252 4 0", "Freeze-Dry/Surf/Thunderbolt/Ice Shard"),
    ludicolo_r=S("LUDICOLO", "Life Orb", "Swift Swim", "Modest", SPOFF, "Hydro Pump/Giga Drain/Ice Beam/Fake Out"),
    suicune_h=S("SUICUNE", "Leftovers", "Beast Boost", "Bold", "252 0 252 4 0 0", "Scald/Ice Beam/Tailwind/Protect"),
    suicune_r=S("SUICUNE", "Leftovers", "Beast Boost", "Bold", "252 0 252 4 0 0", "Calm Mind/Scald/Ice Beam/Life Dew"),
    n_luvdisc=N("LUVDISC", "", "", "Water Pulse/Draining Kiss/Attract/Sweet Kiss"),
    n_whiscash=N("WHISCASH", "", "", "Earthquake/Waterfall/Amnesia/Rest"),
    n_sealeo=N("SEALEO", "", "", "Aurora Beam/Surf/Body Slam/Encore"),
    n_crawdaunt=N("CRAWDAUNT", "", "Adamant", "Crabhammer/Night Slash/Swords Dance/Protect"),
    n_kingdra1=N("KINGDRA", "", "Modest", "Water Pulse/Dragon Pulse/Ice Beam/Rest"),
    n_poliwag=N("POLIWAG", "", "", "Bubble Beam/Hypnosis/Body Slam/Rain Dance"),
    n_poliwhirl=N("POLIWHIRL", "", "", "Water Pulse/Hypnosis/Body Slam/Rain Dance"),
    n_politoed=N("POLITOED", "", "", "Hydro Pump/Hypnosis/Ice Beam/Rain Dance"),
    n_walrein=N("WALREIN", "", "", "Surf/Ice Beam/Body Slam/Rest"),
    n_lapras=N("LAPRAS", "", "", "Surf/Ice Beam/Body Slam/Sing"),
    n_kingdra=N("KINGDRA", "", "Modest", "Surf/Dragon Pulse/Ice Beam/Rest"),
    n_suicune=N("SUICUNE", "Beast Boost", "Modest", "Surf/Ice Beam/Calm Mind/Tailwind"),
)
# ---- Elite Four, Champion and Steven (one team each; no legendary before the post-game).
E4 = dict(
    # Sidney (Dark). Media: Zangoose, Metang (manga), Absol (Masters). Absol and Zangoose have Sharpness in this build.
    absol_h=S("ABSOL", "Scope Lens", "Super Luck", "Jolly", OFF, "Night Slash/Psycho Cut/Sucker Punch/Swords Dance"),
    absol_r=S("ABSOL", "Life Orb", "Sharpness", "Adamant", OFF, "Swords Dance/Night Slash/Psycho Cut/Sucker Punch"),
    shiftry_h=S("SHIFTRY", "Focus Sash", "Pickpocket", "Jolly", OFF, "Leaf Blade/Knock Off/Sucker Punch/Swords Dance"),
    shiftry_r=S("SHIFTRY", "Life Orb", "Wind Rider", "Jolly", OFF, "Tailwind/Leaf Blade/Knock Off/Sucker Punch"),
    crawdaunt_s=S("CRAWDAUNT", "Choice Band", "Adaptability", "Adamant", "252 252 0 0 4 0", "Crabhammer/Knock Off/Aqua Jet/Crunch"),
    mightyena_h=S("MIGHTYENA", "Black Glasses", "Intimidate", "Jolly", OFF, "Crunch/Play Rough/Sucker Punch/Taunt"),
    cacturne_h=S("CACTURNE", "Focus Sash", "Water Absorb", "Adamant", OFF, "Swords Dance/Seed Bomb/Sucker Punch/Spikes"),
    zangoose_h=S("ZANGOOSE", "Toxic Orb", "Toxic Boost", "Jolly", OFF, "Facade/Close Combat/Night Slash/Quick Attack"),
    zangoose_r=S("ZANGOOSE", "Life Orb", "Sharpness", "Jolly", OFF, "Swords Dance/Night Slash/X-Scissor/Close Combat"),
    weavile_r=S("WEAVILE", "Choice Band", "Pickpocket", "Jolly", OFF, "Triple Axel/Knock Off/Ice Shard/Low Kick"),
    honchkrow_r=S("HONCHKROW", "Life Orb", "Moxie", "Adamant", OFF, "Brave Bird/Sucker Punch/Night Slash/Heat Wave"),
    n_mightyena=N("MIGHTYENA", "", "", "Crunch/Double-Edge/Sucker Punch/Roar"),
    n_shiftry=N("SHIFTRY", "", "", "Leaf Blade/Night Slash/Extrasensory/Fake Out"),
    n_cacturne=N("CACTURNE", "", "", "Needle Arm/Sucker Punch/Leech Seed/Cotton Spore"),
    n_crawdaunt_s=N("CRAWDAUNT", "", "Adamant", "Crabhammer/Crunch/Swords Dance/Protect"),
    n_absol=N("ABSOL", "", "Adamant", "Night Slash/Psycho Cut/Swords Dance/Aerial Ace"),
    # Phoebe (Ghost). Media: Dusclops/Dusknoir, Sableye (Masters), Metang (manga).
    dusknoir_h=S("DUSKNOIR", "Leftovers", "Frisk", "Impish", "252 0 252 0 4 0", "Poltergeist/Shadow Sneak/Will-O-Wisp/Pain Split"),
    dusknoir_r=S("DUSKNOIR", "Choice Band", "Frisk", "Adamant", "252 252 0 0 4 0", "Poltergeist/Shadow Sneak/Ice Punch/Earthquake"),
    gengar_h=S("GENGAR", "Life Orb", "Cursed Body", "Timid", SPOFF, "Shadow Ball/Sludge Bomb/Focus Blast/Thunderbolt"),
    gengar_r=S("GENGAR", "Focus Sash", "Cursed Body", "Timid", SPOFF, "Hypnosis/Shadow Ball/Sludge Bomb/Nasty Plot"),
    banette_h=S("BANETTE", "Life Orb", "Cursed Body", "Adamant", OFF, "Poltergeist/Shadow Sneak/Gunk Shot/Knock Off"),
    sableye_h=S("SABLEYE", "Leftovers", "Prankster", "Careful", "252 0 4 0 252 0", "Will-O-Wisp/Recover/Knock Off/Foul Play"),
    mismagius_h=S("MISMAGIUS", "Life Orb", "Levitate", "Timid", SPOFF, "Shadow Ball/Dazzling Gleam/Nasty Plot/Thunderbolt"),
    mismagius_r=S("MISMAGIUS", "Choice Specs", "Levitate", "Timid", SPOFF, "Shadow Ball/Dazzling Gleam/Thunderbolt/Mystical Fire"),
    marowaka_h=S("MAROWAK_ALOLA", "Thick Club", "Lightning Rod", "Adamant", "252 252 0 0 4 0", "Shadow Bone/Flare Blitz/Bonemerang/Will-O-Wisp"),
    marowaka_r=S("MAROWAK_ALOLA", "Thick Club", "Rock Head", "Adamant", "252 252 0 0 4 0", "Shadow Bone/Flare Blitz/Bonemerang/Swords Dance"),
    zoroarkh_r=S("ZOROARK_HISUI", "Life Orb", "Illusion", "Timid", SPOFF, "Shadow Ball/Hyper Voice/Focus Blast/Nasty Plot"),
    n_haunter=N("HAUNTER", "", "", "Shadow Ball/Hypnosis/Confuse Ray/Sucker Punch"),
    n_banette=N("BANETTE", "", "", "Shadow Ball/Psychic/Thunderbolt/Will-O-Wisp"),
    n_sableye=N("SABLEYE", "", "", "Shadow Ball/Feint Attack/Night Shade/Confuse Ray"),
    n_misdreavus=N("MISDREAVUS", "", "", "Shadow Ball/Psybeam/Confuse Ray/Pain Split"),
    n_dusclops=N("DUSCLOPS", "", "", "Shadow Ball/Ice Beam/Will-O-Wisp/Confuse Ray"),
    # Glacia (Ice). Media: Glalie (Masters), Snorunt, Spheal (manga). Glalie is Ice/Dark in this build.
    walrein_g=S("WALREIN", "Sitrus Berry", "Thick Fat", "Modest", "252 0 0 252 4 0", "Ice Beam/Surf/Roar/Protect"),
    walrein_gr=S("WALREIN", "Leftovers", "Ice Body", "Calm", "252 0 4 0 252 0", "Blizzard/Surf/Substitute/Protect"),
    glalie_h=S("GLALIE", "Never-Melt Ice", "Inner Focus", "Jolly", OFF, "Icicle Crash/Crunch/Ice Shard/Earthquake"),
    glalie_r=S("GLALIE", "Leftovers", "Moody", "Jolly", "252 4 0 0 0 252", "Protect/Substitute/Icicle Crash/Crunch"),
    froslass_h=S("FROSLASS", "Focus Sash", "Cursed Body", "Timid", SPOFF, "Spikes/Ice Beam/Shadow Ball/Will-O-Wisp"),
    froslass_r=S("FROSLASS", "Focus Sash", "Cursed Body", "Timid", SPOFF, "Spikes/Destiny Bond/Ice Beam/Shadow Ball"),
    mamo_h=S("MAMOSWINE", "Life Orb", "Thick Fat", "Adamant", OFF, "Earthquake/Icicle Crash/Ice Shard/Knock Off"),
    mamo_r=S("MAMOSWINE", "Choice Band", "Thick Fat", "Adamant", OFF, "Earthquake/Icicle Crash/Ice Shard/Stone Edge"),
    ninea_h=S("NINETALES_ALOLA", "Light Clay", "Snow Warning", "Timid", SPOFF, "Aurora Veil/Blizzard/Moonblast/Freeze-Dry"),
    sandslasha_h=S("SANDSLASH_ALOLA", "Life Orb", "Slush Rush", "Adamant", OFF, "Triple Axel/Iron Head/Earthquake/Rapid Spin"),
    sandslasha_r=S("SANDSLASH_ALOLA", "Life Orb", "Slush Rush", "Adamant", OFF, "Swords Dance/Triple Axel/Iron Head/Earthquake"),
    n_sealeo_g=N("SEALEO", "", "", "Blizzard/Body Slam/Encore/Hail"),
    n_glalie=N("GLALIE", "", "", "Ice Beam/Crunch/Light Screen/Hail"),
    n_froslass=N("FROSLASS", "", "", "Ice Beam/Shadow Ball/Confuse Ray/Hail"),
    n_dewgong=N("DEWGONG", "", "", "Ice Beam/Surf/Rest/Hail"),
    n_walrein_g=N("WALREIN", "", "", "Surf/Body Slam/Ice Beam/Sheer Cold"),
    # Drake (Dragon). Media: Salamence, Altaria, Shelgon (anime).
    mence_h=S("SALAMENCE", "Lum Berry", "Intimidate", "Adamant", OFF, "Dragon Dance/Outrage/Earthquake/Fire Fang"),
    mence_r=S("SALAMENCE", "Life Orb", "Moxie", "Jolly", OFF, "Dragon Dance/Dual Wingbeat/Outrage/Earthquake"),
    flygon_dh=S("FLYGON", "Life Orb", "Levitate", "Jolly", OFF, "Dragon Dance/Earthquake/Dragon Claw/Fire Punch"),
    flygon_dr=S("FLYGON", "Choice Scarf", "Levitate", "Jolly", OFF, "Earthquake/Outrage/U-turn/Stone Edge"),
    dnite_dh=S("DRAGONITE", "Lum Berry", "Multiscale", "Adamant", OFF, "Dragon Dance/Extreme Speed/Outrage/Earthquake"),
    dnite_dr=S("DRAGONITE", "Lum Berry", "Multiscale", "Adamant", OFF, "Dragon Dance/Extreme Speed/Outrage/Fire Punch"),
    kingdra_dh=S("KINGDRA", "Choice Specs", "Swift Swim", "Modest", SPOFF, "Draco Meteor/Hydro Pump/Ice Beam/Surf"),
    kingdra_dr=S("KINGDRA", "Scope Lens", "Sniper", "Modest", SPOFF, "Focus Energy/Draco Meteor/Hydro Pump/Ice Beam"),
    altaria_dh=S("ALTARIA", "Leftovers", "Natural Cure", "Bold", "252 0 252 4 0 0", "Dragon Pulse/Flamethrower/Roost/Cotton Guard"),
    shelgon_dh=S("SHELGON", "Eviolite", "Rock Head", "Impish", "252 4 252 0 0 0", "Double-Edge/Dragon Claw/Protect/Dragon Dance"),
    exeggutora_r=S("EXEGGUTOR_ALOLA", "Life Orb", "Frisk", "Brave", "252 252 0 0 4 0", "Trick Room/Dragon Hammer/Wood Hammer/Earthquake"),
    n_shelgon=N("SHELGON", "", "", "Dragon Claw/Rock Tomb/Protect/Double-Edge"),
    n_altaria_d=N("ALTARIA", "", "", "Dragon Claw/Dragon Dance/Aerial Ace/Earthquake"),
    n_kingdra_d=N("KINGDRA", "", "", "Surf/Dragon Pulse/Smokescreen/Dragon Dance"),
    n_flygon=N("FLYGON", "", "", "Earthquake/Dragon Claw/Flamethrower/Crunch"),
    n_mence=N("SALAMENCE", "", "", "Dragon Claw/Flamethrower/Rock Slide/Crunch"),
    # Wallace (Water). Media: Milotic, Swampert, Walrein (anime); Luvdisc, Sealeo, Seaking, Whiscash (manga).
    milotic_w=S("MILOTIC", "Leftovers", "Marvel Scale", "Bold", "252 0 252 4 0 0", "Scald/Recover/Ice Beam/Dragon Tail"),
    milotic_wr=S("MILOTIC", "Leftovers", "Competitive", "Modest", "252 0 0 252 4 0", "Hydro Pump/Ice Beam/Dragon Pulse/Recover"),
    swampert_w=S("SWAMPERT", "Leftovers", "Moxie", "Adamant", "252 252 4 0 0 0", "Earthquake/Liquidation/Stealth Rock/Ice Punch"),
    swampert_wr=S("SWAMPERT", "Choice Band", "Moxie", "Adamant", "252 252 4 0 0 0", "Earthquake/Liquidation/Ice Punch/Stone Edge"),
    gyarados_w=S("GYARADOS", "Lum Berry", "Intimidate", "Jolly", OFF, "Dragon Dance/Waterfall/Earthquake/Ice Fang"),
    gyarados_wr=S("GYARADOS", "Lum Berry", "Moxie", "Jolly", OFF, "Dragon Dance/Waterfall/Earthquake/Crunch"),
    ludicolo_w=S("LUDICOLO", "Life Orb", "Swift Swim", "Modest", SPOFF, "Rain Dance/Hydro Pump/Giga Drain/Ice Beam"),
    ludicolo_wr=S("LUDICOLO", "Life Orb", "Swift Swim", "Timid", SPOFF, "Hydro Pump/Giga Drain/Ice Beam/Focus Blast"),
    tentacruel_w=S("TENTACRUEL", "Black Sludge", "Clear Body", "Timid", "252 0 0 4 0 252", "Scald/Sludge Bomb/Toxic Spikes/Knock Off"),
    politoed_w=S("POLITOED", "Damp Rock", "Drizzle", "Bold", "252 0 252 4 0 0", "Scald/Ice Beam/Encore/Hypnosis"),
    n_wailord=N("WAILORD", "", "", "Rain Dance/Water Spout/Double-Edge/Blizzard"),
    n_tentacruel=N("TENTACRUEL", "", "", "Toxic/Hydro Pump/Sludge Bomb/Ice Beam"),
    n_ludicolo=N("LUDICOLO", "", "", "Giga Drain/Surf/Leech Seed/Ice Beam"),
    n_whiscash_w=N("WHISCASH", "", "", "Earthquake/Surf/Amnesia/Rest"),
    n_gyarados=N("GYARADOS", "", "", "Dragon Dance/Earthquake/Waterfall/Ice Fang"),
    n_milotic=N("MILOTIC", "", "", "Recover/Surf/Ice Beam/Toxic"),
    # Steven (Steel and stones; post-game). Media: shiny Metagross, Aggron, Cradily (anime); Registeel (manga,
    # shared with Wallace); Skarmory, Alolan Sandslash (Masters). Off type: Claydol (vanilla) only.
    metagross_h=S("METAGROSS", "Life Orb", "Clear Body", "Adamant", "252 252 0 0 4 0", "Meteor Mash/Zen Headbutt/Bullet Punch/Earthquake", shiny=True),
    metagross_r=S("METAGROSS", "Life Orb", "Clear Body", "Adamant", "4 252 0 0 0 252", "Agility/Meteor Mash/Zen Headbutt/Earthquake", shiny=True),
    registeel_h=S("REGISTEEL", "Leftovers", "Clear Body", "Careful", "252 0 4 0 252 0", "Iron Head/Body Press/Iron Defense/Toxic"),
    registeel_r=S("REGISTEEL", "Chesto Berry", "Clear Body", "Impish", "252 0 252 0 4 0", "Iron Defense/Amnesia/Body Press/Rest"),
    aggron_h=S("AGGRON", "Shuca Berry", "Sturdy", "Adamant", "252 252 0 0 4 0", "Stealth Rock/Heavy Slam/Stone Edge/Earthquake"),
    aggron_r=S("AGGRON", "Choice Band", "Rock Head", "Adamant", "252 252 0 0 4 0", "Head Smash/Heavy Slam/Earthquake/Ice Punch"),
    skarm_s=S("SKARMORY", "Rocky Helmet", "Sturdy", "Impish", "252 0 252 0 4 0", "Spikes/Brave Bird/Roost/Whirlwind"),
    cradily_s=S("CRADILY", "Leftovers", "Storm Drain", "Sassy", "252 0 4 0 252 0", "Recover/Toxic/Giga Drain/Stealth Rock"),
    claydol_s=S("CLAYDOL", "Light Clay", "Levitate", "Bold", "252 0 252 4 0 0", "Reflect/Light Screen/Earth Power/Rapid Spin"),
    scizor_r=S("SCIZOR", "Choice Band", "Technician", "Adamant", "252 252 0 0 4 0", "Bullet Punch/U-turn/Close Combat/Knock Off"),
    n_skarm_s=N("SKARMORY", "", "", "Steel Wing/Spikes/Air Cutter/Toxic"),
    n_claydol_s=N("CLAYDOL", "", "", "Reflect/Light Screen/Ancient Power/Earthquake"),
    n_aggron=N("AGGRON", "", "", "Thunder/Earthquake/Solar Beam/Dragon Claw"),
    n_cradily=N("CRADILY", "", "", "Giga Drain/Ancient Power/Ingrain/Confuse Ray"),
    n_armaldo=N("ARMALDO", "", "", "Water Pulse/Ancient Power/Aerial Ace/Slash"),
    n_metagross=N("METAGROSS", "", "", "Earthquake/Psychic/Meteor Mash/Shadow Ball"),
)

# Normal rematch teams: every Pokemon holds one (user, 2026-12-11). The ace's item comes from its team line.
REMATCH_ITEM = dict(
    n_machamp="Muscle Band", n_meditite="Eviolite", n_medicham="Black Belt", n_top="Rocky Helmet",
    n_chan="Expert Belt", n_lee="Life Orb", n_zapg="Sharp Beak",
    n_mareep="Eviolite", n_electrode="Light Clay", n_magneton="Eviolite", n_pikachu="Light Ball",
    n_flaaffy="Eviolite", n_raichu="Focus Sash", n_ampharos="Leftovers", n_electabuzz="Eviolite", n_raikou="Leftovers",
    n_magcargo="Sitrus Berry", n_ponyta="Quick Claw", n_rapidash="Life Orb", n_camerupt="Passho Berry",
    n_growlithe="Eviolite", n_arcanine="Sitrus Berry", n_houndour="Black Glasses", n_houndoom="Black Glasses", n_entei="Charcoal",
    n_chansey="Eviolite", n_vigoroth="Eviolite", n_spinda="Sitrus Berry", n_kanga="Leftovers", n_blissey="Leftovers",
    n_tauros="Muscle Band", n_mew="Leftovers",
    n_dratini="Eviolite", n_dragonair="Eviolite", n_dragonite="Lum Berry", n_hoothoot="Eviolite", n_noctowl="Sitrus Berry",
    n_tropius2="Leftovers", n_pelipper2="Mystic Water", n_skarm="Rocky Helmet", n_lugia="Leftovers",
    n_slowpoke="Eviolite", n_slowking="Leftovers", n_drowzee="Eviolite", n_hypno="Sitrus Berry", n_claydol="Light Clay",
    n_xatu="Twisted Spoon", n_jirachi="Leftovers",
    n_poliwag="Eviolite", n_poliwhirl="Eviolite", n_politoed="Mystic Water", n_whiscash="Sitrus Berry",
    n_walrein="Leftovers", n_crawdaunt="Quick Claw", n_lapras="Leftovers", n_suicune="Leftovers",
)


# ---------------------------------------------------------------- teams
# Normal lines: (set, level[, ace item]). Hard/Radical lines: (set, offset from the ace); a legendary's offset
# is 0 on Hard and +1 on Radical.
def lineup(L, who, stage, tier, rows):
    a = ace(who, stage, tier) if tier != "Normal" else None
    out = []
    for r in rows:
        s, n = L[r[0]], r[1]
        m = dict(s)
        m["level"] = n if tier == "Normal" else min(100, a + n)
        if tier == "Normal" and len(r) > 2:
            m["item"] = r[2]
        elif tier == "Normal" and stage > 1 and who not in SINGLE_ACE:
            m["item"] = REMATCH_ITEM[r[0]]
        out.append(m)
    return out


PLAN = {}   # trainer id -> tier -> (library, rows)


def plan(tid, tier, L, rows):
    PLAN.setdefault(tid, {})[tier] = (L, rows)


# Brawly (Normal 1 is the user's own and is kept)
plan("TRAINER_BRAWLY_1", "Hard", BR, [("machoke_h", -1), ("meditite_h", -2), ("mankey_h", -2), ("hari_h1", 0)])
plan("TRAINER_BRAWLY_1", "Radical", BR, [("machoke_r", -1), ("meditite_r", -1), ("lee_r", -1), ("tauros_r", -2), ("hera_r", -2), ("hari_r1", 0)])
plan("TRAINER_BRAWLY_2", "Normal", BR, [("n_machamp", 33), ("n_meditite", 33), ("n_top", 35), ("n_hari", 37, "Sitrus Berry")])
plan("TRAINER_BRAWLY_3", "Normal", BR, [("n_machamp", 38), ("n_medicham", 38), ("n_top", 40), ("n_hari", 42, "Sitrus Berry")])
plan("TRAINER_BRAWLY_4", "Normal", BR, [("n_chan", 40), ("n_machamp", 43), ("n_medicham", 43), ("n_top", 45), ("n_hari", 47, "Sitrus Berry")])
plan("TRAINER_BRAWLY_5", "Normal", BR, [("n_zapg", 53), ("n_chan", 46), ("n_machamp", 48), ("n_medicham", 48), ("n_top", 50), ("n_hari", 52, "Black Belt")])
plan("TRAINER_BRAWLY_2", "Hard", BR, [("machamp_h", -1), ("top_h", -2), ("medicham_h", -1), ("breloom_h", -2), ("poliwrath_h", -2), ("hari_h", 0)])
plan("TRAINER_BRAWLY_3", "Hard", BR, [("machamp_h", -2), ("top_h", -3), ("medicham_h", -2), ("ape_h", -1), ("breloom_h", -3), ("hari_h", 0)])
for st in (4, 5):
    plan(f"TRAINER_BRAWLY_{st}", "Hard", BR, [("machamp_h", -2), ("top_h", -3), ("ape_h", -1), ("medicham_h", -2), ("zapg_h", 0), ("hari_h", 0)])
plan("TRAINER_BRAWLY_2", "Radical", BR, [("machamp_r", -1), ("top_r", -2), ("medicham_r", -1), ("breloom_r", -2), ("zapg_r", 1), ("hari_r", 0)])
plan("TRAINER_BRAWLY_3", "Radical", BR, [("machamp_r", -2), ("ape_r", -1), ("medicham_r", -2), ("top_r", -3), ("zapg_r", 1), ("hari_r", 0)])
plan("TRAINER_BRAWLY_4", "Radical", BR, [("ape_r", -1), ("machamp_r", -2), ("breloom_r", -2), ("top_r", -2), ("zapg_r", 1), ("hari_r", 0)])
plan("TRAINER_BRAWLY_5", "Radical", BR, [("ape_r", -1), ("machamp_r", -2), ("breloom_r", -2), ("medicham_r", -2), ("zapg_r", 1), ("hari_r", 0)])

# Wattson
plan("TRAINER_WATTSON_1", "Normal", WA, [("n_voltorb", 20), ("n_electrike", 20), ("n_magneton", 22), ("n_manectric", 24, "Sitrus Berry")])
plan("TRAINER_WATTSON_1", "Hard", WA, [("pikachu_h", -2), ("electrodeh_h1", -2), ("flaaffy_h", -2), ("magneton_h1", -1), ("manectric_h1", 0)])
plan("TRAINER_WATTSON_1", "Radical", WA, [("pikachu_h", -1), ("electrodeh_h1", -2), ("flaaffy_h", -1), ("porygon2_r", -2), ("magneton_r1", -1), ("manectric_r1", 0)])
plan("TRAINER_WATTSON_2", "Normal", WA, [("n_mareep", 36), ("n_electrode", 36), ("n_magneton", 38), ("n_manectric2", 40, "Sitrus Berry")])
plan("TRAINER_WATTSON_3", "Normal", WA, [("n_pikachu", 39), ("n_flaaffy", 41), ("n_electrode", 41), ("n_magneton", 43), ("n_manectric2", 45, "Sitrus Berry")])
plan("TRAINER_WATTSON_4", "Normal", WA, [("n_raichu", 44), ("n_ampharos", 46), ("n_electrode", 46), ("n_magneton", 48), ("n_manectric2", 50, "Magnet")])
plan("TRAINER_WATTSON_5", "Normal", WA, [("n_raikou", 56), ("n_raichu", 51), ("n_ampharos", 51), ("n_electrode", 53), ("n_magneton", 53), ("n_manectric2", 55, "Magnet")])
plan("TRAINER_WATTSON_2", "Hard", WA, [("magnezone_h", -1), ("ampharos_h", -2), ("electrodeh_h", -2), ("raichu_h", -2), ("lanturn_h", -3), ("manectric_h", 0)])
plan("TRAINER_WATTSON_3", "Hard", WA, [("magnezone_h", -1), ("vire_h", -2), ("ampharos_h", -3), ("raichu_h", -3), ("lanturn_h", -3), ("manectric_h", 0)])
for st in (4, 5):
    plan(f"TRAINER_WATTSON_{st}", "Hard", WA, [("magnezone_h", -1), ("vire_h", -2), ("ampharos_h", -3), ("jolteon_h", -2), ("raikou_h", 0), ("manectric_h", 0)])
plan("TRAINER_WATTSON_2", "Radical", WA, [("magnezone_r", -1), ("vire_r", -2), ("electrodeh_h", -2), ("pz_r", -2), ("raikou_r", 1), ("manectric_r", 0)])
for st in (3, 4, 5):
    plan(f"TRAINER_WATTSON_{st}", "Radical", WA, [("magnezone_r", -1), ("vire_r", -2), ("jolteon_r", -2), ("pz_r", -2), ("raikou_r", 1), ("manectric_r", 0)])

# Flannery
plan("TRAINER_FLANNERY_1", "Normal", FL, [("n_numel", 24), ("n_slugma", 24), ("n_camerupt1", 26), ("n_torkoal", 29, "White Herb")])
plan("TRAINER_FLANNERY_1", "Hard", FL, [("magcargo_h1", -1), ("camerupt_h1", -2), ("ninetales_h1", -2), ("houndoom_h1", -2), ("torkoal_h1", 0)])
plan("TRAINER_FLANNERY_1", "Radical", FL, [("magcargo_r", -1), ("camerupt_h1", -2), ("ninetales_r1", -1), ("arcanineh_r", -2), ("houndoom_r1", -2), ("torkoal_r1", 0)])
plan("TRAINER_FLANNERY_2", "Normal", FL, [("n_magcargo", 38), ("n_ponyta", 36), ("n_camerupt", 38), ("n_torkoal2", 40, "White Herb")])
plan("TRAINER_FLANNERY_3", "Normal", FL, [("n_growlithe", 41), ("n_magcargo", 43), ("n_ponyta", 41), ("n_camerupt", 43), ("n_torkoal2", 45, "White Herb")])
plan("TRAINER_FLANNERY_4", "Normal", FL, [("n_houndour", 46), ("n_growlithe", 46), ("n_magcargo", 48), ("n_rapidash", 46), ("n_camerupt", 48), ("n_torkoal2", 50, "Charcoal")])
plan("TRAINER_FLANNERY_5", "Normal", FL, [("n_arcanine", 51), ("n_magcargo", 53), ("n_houndoom", 51), ("n_entei", 56), ("n_camerupt", 53), ("n_torkoal2", 55, "Charcoal")])
plan("TRAINER_FLANNERY_2", "Hard", FL, [("magcargo_h", -1), ("camerupt_h", -1), ("ninetales_h", -2), ("rapidash_h", -2), ("houndoom_h", -2), ("torkoal_h", 0)])
plan("TRAINER_FLANNERY_3", "Hard", FL, [("camerupt_h", -1), ("magcargo_h", -2), ("arcanine_h", -2), ("houndoom_h", -3), ("ninetales_h", -2), ("torkoal_h", 0)])
for st in (4, 5):
    plan(f"TRAINER_FLANNERY_{st}", "Hard", FL, [("camerupt_h", -2), ("arcanine_h", -1), ("typh_h", -2), ("ninetales_h", -3), ("entei_h", 0), ("torkoal_h", 0)])
plan("TRAINER_FLANNERY_2", "Radical", FL, [("magcargo_r", -1), ("arcanineh_r", -2), ("ninetales_r", -2), ("houndoom_r", -2), ("entei_r", 1), ("torkoal_r", 0)])
plan("TRAINER_FLANNERY_3", "Radical", FL, [("typh_r", -1), ("arcanineh_r", -2), ("magcargo_r", -2), ("camerupt_h", -3), ("entei_r", 1), ("torkoal_r", 0)])
for st in (4, 5):
    plan(f"TRAINER_FLANNERY_{st}", "Radical", FL, [("typh_r", -1), ("arcanineh_r", -2), ("magcargo_r", -2), ("ninetales_r", -3), ("entei_r", 1), ("torkoal_r", 0)])

# Norman (vanilla has two Slaking per rematch: the first becomes Vigoroth, the anime's)
plan("TRAINER_NORMAN_1", "Normal", NO, [("n_spinda", 27), ("n_vigoroth", 27), ("n_linoone", 29), ("n_slaking1", 31, "Sitrus Berry")])
plan("TRAINER_NORMAN_1", "Hard", NO, [("spinda_h", -2), ("vigoroth_h", -1), ("linoone_h", -2), ("kanga_h", -2), ("slaking_h1", 0)])
plan("TRAINER_NORMAN_1", "Radical", NO, [("spinda_h", -2), ("vigoroth_r", -1), ("linoone_r", -1), ("ursaring_r", -2), ("flygon_r", -2), ("slaking_h1", 0)])
plan("TRAINER_NORMAN_2", "Normal", NO, [("n_chansey", 42), ("n_vigoroth", 42), ("n_spinda", 43), ("n_slaking", 45, "Sitrus Berry")])
plan("TRAINER_NORMAN_3", "Normal", NO, [("n_vigoroth", 47), ("n_chansey", 47), ("n_kanga", 45), ("n_spinda", 48), ("n_slaking", 50, "Sitrus Berry")])
plan("TRAINER_NORMAN_4", "Normal", NO, [("n_vigoroth", 52), ("n_blissey", 52), ("n_kanga", 50), ("n_spinda", 53), ("n_slaking", 55, "Silk Scarf")])
plan("TRAINER_NORMAN_5", "Normal", NO, [("n_vigoroth", 57), ("n_blissey", 57), ("n_kanga", 55), ("n_mew", 61), ("n_spinda", 58), ("n_slaking", 60, "Silk Scarf")])
plan("TRAINER_NORMAN_2", "Hard", NO, [("blissey_h", -2), ("kanga_h", -2), ("ambipom_h", -3), ("ursaluna_h", -1), ("spinda_h", -3), ("slaking_h", 0)])
plan("TRAINER_NORMAN_3", "Hard", NO, [("blissey_h", -2), ("kanga_h", -2), ("ursaluna_h", -1), ("snorlax_h", -2), ("ambipom_h", -3), ("slaking_h", 0)])
for st in (4, 5):
    plan(f"TRAINER_NORMAN_{st}", "Hard", NO, [("blissey_h", -2), ("ursaluna_h", -1), ("snorlax_h", -2), ("kanga_h", -2), ("mew_h", 0), ("slaking_h", 0)])
plan("TRAINER_NORMAN_2", "Radical", NO, [("ursaluna_h", -1), ("ambipom_r", -2), ("blissey_h", -2), ("flygon_r", -2), ("mew_r", 1), ("slaking_r", 0)])
for st in (3, 4, 5):
    plan(f"TRAINER_NORMAN_{st}", "Radical", NO, [("ursaluna_h", -1), ("snorlax_r", -2), ("ambipom_r", -2), ("flygon_r", -2), ("mew_r", 1), ("slaking_r", 0)])

# Winona
plan("TRAINER_WINONA_1", "Normal", WI, [("n_swablu", 29), ("n_tropius", 29), ("n_pelipper", 30), ("n_skarm", 31), ("n_altaria1", 33, "Sitrus Berry")])
plan("TRAINER_WINONA_1", "Hard", WI, [("skarm_h1", -1), ("pelipper_h1", -2), ("swellow_h", -2), ("tropius_h", -3), ("masq_h", -3), ("altaria_h1", 0)])
plan("TRAINER_WINONA_1", "Radical", WI, [("skarm_h1", -1), ("pelipper_h1", -1), ("swellow_h", -1), ("masq_r", -2), ("noctowl_r", -2), ("altaria_r1", 0)])
plan("TRAINER_WINONA_2", "Normal", WI, [("n_dratini", 40), ("n_tropius2", 38), ("n_pelipper2", 41), ("n_skarm", 43), ("n_altaria", 45, "Sitrus Berry")])
plan("TRAINER_WINONA_3", "Normal", WI, [("n_hoothoot", 43), ("n_tropius2", 43), ("n_dragonair", 45), ("n_pelipper2", 46), ("n_skarm", 48), ("n_altaria", 50, "Sitrus Berry")])
plan("TRAINER_WINONA_4", "Normal", WI, [("n_noctowl", 48), ("n_tropius2", 49), ("n_dragonair", 50), ("n_pelipper2", 51), ("n_skarm", 53), ("n_altaria", 55, "Sitrus Berry")])
plan("TRAINER_WINONA_5", "Normal", WI, [("n_lugia", 61), ("n_tropius2", 54), ("n_pelipper2", 55), ("n_dragonite", 55), ("n_skarm", 58), ("n_altaria", 60, "Sharp Beak")])
plan("TRAINER_WINONA_2", "Hard", WI, [("skarm_h", -1), ("pelipper_h", -2), ("dnite_h", -1), ("swellow_rem", -2), ("togekiss_h", -2), ("altaria_h", 0)])
plan("TRAINER_WINONA_3", "Hard", WI, [("skarm_h", -1), ("dnite_h", -1), ("pelipper_h", -2), ("swellow_rem", -2), ("togekiss_h", -2), ("altaria_h", 0)])
for st in (4, 5):
    plan(f"TRAINER_WINONA_{st}", "Hard", WI, [("skarm_h", -2), ("dnite_h", -1), ("pelipper_h", -2), ("togekiss_h", -2), ("lugia_h", 0), ("altaria_h", 0)])
plan("TRAINER_WINONA_2", "Radical", WI, [("dnite_r", -1), ("skarm_r", -2), ("pelipper_r", -2), ("crobat_r", -2), ("lugia_r", 1), ("altaria_r", 0)])
plan("TRAINER_WINONA_3", "Radical", WI, [("dnite_r", -1), ("swellow_rem", -2), ("pelipper_r", -2), ("crobat_r", -2), ("lugia_r", 1), ("altaria_r", 0)])
for st in (4, 5):
    plan(f"TRAINER_WINONA_{st}", "Radical", WI, [("dnite_r", -1), ("togekiss_r", -2), ("pelipper_r", -2), ("crobat_r", -2), ("lugia_r", 1), ("altaria_r", 0)])

# Tate & Liza (Solrock and Lunatone are the twins' two aces)
plan("TRAINER_TATE_AND_LIZA_1", "Normal", TL, [("n_claydol", 41), ("n_xatu", 41), ("n_lunatone", 42, "Sitrus Berry"), ("n_solrock", 42, "Sitrus Berry")])
plan("TRAINER_TATE_AND_LIZA_1", "Hard", TL, [("claydol_h", -1), ("xatu_h", -2), ("slowbro_h", -2), ("lunatone_h1", 0), ("solrock_h1", 0)])
plan("TRAINER_TATE_AND_LIZA_1", "Radical", TL, [("claydol_h", -1), ("slowbro_h", -1), ("exeggutor_r", -1), ("gardevoir_r", -1), ("lunatone_h1", 0), ("solrock_h1", 0)])
plan("TRAINER_TATE_AND_LIZA_2", "Normal", TL, [("n_slowpoke", 48), ("n_claydol", 49), ("n_xatu", 49), ("n_lunatone", 50, "Sitrus Berry"), ("n_solrock", 50, "Sitrus Berry")])
plan("TRAINER_TATE_AND_LIZA_3", "Normal", TL, [("n_drowzee", 53), ("n_slowpoke", 53), ("n_claydol", 54), ("n_xatu", 54), ("n_lunatone", 55, "Sitrus Berry"), ("n_solrock", 55, "Sitrus Berry")])
plan("TRAINER_TATE_AND_LIZA_4", "Normal", TL, [("n_hypno", 58), ("n_claydol", 59), ("n_slowpoke", 58), ("n_xatu", 59), ("n_lunatone", 60, "Sitrus Berry"), ("n_solrock", 60, "Sitrus Berry")])
plan("TRAINER_TATE_AND_LIZA_5", "Normal", TL, [("n_jirachi", 66), ("n_claydol", 64), ("n_slowking", 63), ("n_xatu", 64), ("n_lunatone", 65, "Sitrus Berry"), ("n_solrock", 65, "Sitrus Berry")])
plan("TRAINER_TATE_AND_LIZA_2", "Hard", TL, [("claydol_h", -2), ("xatu_h", -2), ("slowking_h", -2), ("hypno_h", -2), ("lunatone_h", 0), ("solrock_h", 0)])
plan("TRAINER_TATE_AND_LIZA_3", "Hard", TL, [("claydol_h", -2), ("slowking_h", -2), ("gardevoir_h", -2), ("xatu_h", -2), ("lunatone_h", 0), ("solrock_h", 0)])
for st in (4, 5):
    plan(f"TRAINER_TATE_AND_LIZA_{st}", "Hard", TL, [("claydol_h", -2), ("slowking_h", -2), ("gardevoir_h", -2), ("jirachi_h", 0), ("lunatone_h", 0), ("solrock_h", 0)])
plan("TRAINER_TATE_AND_LIZA_2", "Radical", TL, [("claydol_h", -2), ("slowkingg_r", -2), ("exeggutor_r", -2), ("jirachi_r", 1), ("lunatone_r", 0), ("solrock_r", 0)])
plan("TRAINER_TATE_AND_LIZA_3", "Radical", TL, [("claydol_h", -2), ("slowkingg_r", -2), ("gardevoir_r", -2), ("jirachi_r", 1), ("lunatone_r", 0), ("solrock_r", 0)])
plan("TRAINER_TATE_AND_LIZA_4", "Radical", TL, [("claydol_h", -2), ("slowkingg_r", -2), ("gardevoir_r", -2), ("jirachi_r", 1), ("lunatone_r", 0), ("solrock_r", 0)])
plan("TRAINER_TATE_AND_LIZA_5", "Radical", TL, [("claydol_h", -2), ("slowkingg_r", -2), ("gallade_r", -2), ("jirachi_r", 1), ("lunatone_r", 0), ("solrock_r", 0)])

# Juan
plan("TRAINER_JUAN_1", "Normal", JU, [("n_luvdisc", 41), ("n_whiscash", 41), ("n_sealeo", 43), ("n_crawdaunt", 43), ("n_kingdra1", 46, "Chesto Berry")])
plan("TRAINER_JUAN_1", "Hard", JU, [("luvdisc_h", -3), ("whiscash_h", -2), ("sealeo_h", -3), ("crawdaunt_h1", -2), ("milotic_h1", -1), ("kingdra_h1", 0)])
plan("TRAINER_JUAN_1", "Radical", JU, [("politoed_r1", -1), ("milotic_r1", -1), ("crawdaunt_r", -1), ("ludicolo_r1", -2), ("cloyster_r", -2), ("kingdra_h1", 0)])
plan("TRAINER_JUAN_2", "Normal", JU, [("n_poliwag", 46), ("n_whiscash", 46), ("n_walrein", 48), ("n_crawdaunt", 48), ("n_kingdra", 51, "Chesto Berry")])
plan("TRAINER_JUAN_3", "Normal", JU, [("n_poliwhirl", 50), ("n_whiscash", 51), ("n_walrein", 53), ("n_crawdaunt", 53), ("n_kingdra", 56, "Chesto Berry")])
plan("TRAINER_JUAN_4", "Normal", JU, [("n_lapras", 56), ("n_whiscash", 58), ("n_poliwhirl", 56), ("n_walrein", 58), ("n_crawdaunt", 58), ("n_kingdra", 61, "Dragon Fang")])
plan("TRAINER_JUAN_5", "Normal", JU, [("n_suicune", 67), ("n_whiscash", 63), ("n_politoed", 61), ("n_walrein", 63), ("n_crawdaunt", 63), ("n_kingdra", 66, "Dragon Fang")])
plan("TRAINER_JUAN_2", "Hard", JU, [("milotic_h", -1), ("walrein_h", -2), ("crawdaunt_h", -2), ("whiscash_rem", -2), ("politoed_h", -2), ("kingdra_h", 0)])
plan("TRAINER_JUAN_3", "Hard", JU, [("milotic_h", -1), ("walrein_h", -2), ("crawdaunt_h", -2), ("lapras_h", -2), ("politoed_h", -2), ("kingdra_h", 0)])
for st in (4, 5):
    plan(f"TRAINER_JUAN_{st}", "Hard", JU, [("milotic_h", -1), ("lapras_h", -2), ("crawdaunt_h", -2), ("politoed_h", -2), ("suicune_h", 0), ("kingdra_h", 0)])
for st in (2, 3, 4):
    plan(f"TRAINER_JUAN_{st}", "Radical", JU, [("politoed_r", -1), ("milotic_r", -1), ("ludicolo_r", -2), ("cloyster_r", -2), ("suicune_r", 1), ("kingdra_r", 0)])
plan("TRAINER_JUAN_5", "Radical", JU, [("politoed_r", -1), ("milotic_r", -1), ("crawdaunt_r", -2), ("cloyster_r", -2), ("suicune_r", 1), ("kingdra_r", 0)])

# Elite Four, Champion and Steven
plan("TRAINER_SIDNEY", "Normal", E4, [("n_mightyena", 46), ("n_shiftry", 48), ("n_cacturne", 46), ("n_crawdaunt_s", 48), ("n_absol", 49, "Sitrus Berry")])
plan("TRAINER_SIDNEY", "Hard", E4, [("mightyena_h", -2), ("shiftry_h", -1), ("cacturne_h", -2), ("crawdaunt_s", -1), ("zangoose_h", -2), ("absol_h", 0)])
plan("TRAINER_SIDNEY", "Radical", E4, [("weavile_r", -1), ("shiftry_r", -1), ("honchkrow_r", -2), ("crawdaunt_s", -1), ("zangoose_r", -1), ("absol_r", 0)])
plan("TRAINER_PHOEBE", "Normal", E4, [("n_haunter", 48), ("n_banette", 49), ("n_sableye", 50), ("n_misdreavus", 49), ("n_dusclops", 51, "Sitrus Berry")])
plan("TRAINER_PHOEBE", "Hard", E4, [("gengar_h", -1), ("banette_h", -1), ("sableye_h", -2), ("mismagius_h", -2), ("marowaka_h", -2), ("dusknoir_h", 0)])
plan("TRAINER_PHOEBE", "Radical", E4, [("gengar_r", -1), ("sableye_h", -1), ("mismagius_r", -1), ("zoroarkh_r", -2), ("marowaka_r", -2), ("dusknoir_r", 0)])
plan("TRAINER_GLACIA", "Normal", E4, [("n_sealeo_g", 50), ("n_glalie", 50), ("n_froslass", 52), ("n_dewgong", 52), ("n_walrein_g", 53, "Sitrus Berry")])
plan("TRAINER_GLACIA", "Hard", E4, [("glalie_h", -1), ("froslass_h", -1), ("mamo_h", -2), ("ninea_h", -2), ("sandslasha_h", -2), ("walrein_g", 0)])
plan("TRAINER_GLACIA", "Radical", E4, [("ninea_h", -1), ("glalie_r", -1), ("sandslasha_r", -2), ("mamo_r", -2), ("froslass_r", -2), ("walrein_gr", 0)])
plan("TRAINER_DRAKE", "Normal", E4, [("n_shelgon", 52), ("n_altaria_d", 54), ("n_kingdra_d", 53), ("n_flygon", 53), ("n_mence", 55, "Sitrus Berry")])
plan("TRAINER_DRAKE", "Hard", E4, [("shelgon_dh", -2), ("altaria_dh", -2), ("kingdra_dh", -2), ("flygon_dh", -1), ("dnite_dh", -1), ("mence_h", 0)])
plan("TRAINER_DRAKE", "Radical", E4, [("exeggutora_r", -2), ("shelgon_dh", -2), ("kingdra_dr", -1), ("flygon_dr", -1), ("dnite_dr", -1), ("mence_r", 0)])
plan("TRAINER_WALLACE", "Normal", E4, [("n_wailord", 57), ("n_tentacruel", 55), ("n_ludicolo", 56), ("n_whiscash_w", 56), ("n_gyarados", 56), ("n_milotic", 58, "Sitrus Berry")])
plan("TRAINER_WALLACE", "Hard", E4, [("tentacruel_w", -2), ("ludicolo_w", -2), ("walrein_g", -2), ("gyarados_w", -1), ("swampert_w", -1), ("milotic_w", 0)])
plan("TRAINER_WALLACE", "Radical", E4, [("politoed_w", -1), ("ludicolo_wr", -1), ("walrein_g", -2), ("gyarados_wr", -1), ("swampert_wr", -1), ("milotic_wr", 0)])
plan("TRAINER_STEVEN", "Normal", E4, [("n_skarm_s", 77), ("n_claydol_s", 75), ("n_aggron", 76), ("n_cradily", 76), ("n_armaldo", 76), ("n_metagross", 78, "Sitrus Berry")])
plan("TRAINER_STEVEN", "Hard", E4, [("skarm_s", -2), ("claydol_s", -3), ("aggron_h", -1), ("cradily_s", -2), ("registeel_h", 0), ("metagross_h", 0)])
plan("TRAINER_STEVEN", "Radical", E4, [("skarm_s", -2), ("scizor_r", -1), ("aggron_r", -1), ("cradily_s", -2), ("registeel_r", 1), ("metagross_r", 0)])


# ---------------------------------------------------------------- build
def who_of(tid: str) -> tuple[str, int]:
    m = re.fullmatch(r"TRAINER_(.+?)(?:_(\d))?", tid)
    return m.group(1), int(m.group(2) or 1)


def vanilla_blocks() -> dict[str, dict]:
    text = PARTY.read_text(encoding="utf-8")
    out = {}
    for m in re.finditer(r"^=== (TRAINER_\w+) ===\n(.*?)(?=^=== |\Z)", text, re.S | re.M):
        body = m.group(2)
        if re.search(r"^Difficulty:", body, re.M):
            continue
        items = re.search(r"^Items: (.*)$", body, re.M)
        out[m.group(1)] = dict(
            double="Double Battle: Yes" in body,
            items=[J.to_const("ITEM", x.strip()) for x in items.group(1).split("/")] if items else [],
            count=len(re.findall(r"^Level:", body, re.M)))
    return out


def build(gd: J.GameData) -> tuple[dict, list[str], list[str]]:
    van = vanilla_blocks()
    teams, errors, notes = {}, [], []
    for tid, tiers in PLAN.items():
        who, stage = who_of(tid)
        for tier, (L, rows) in tiers.items():
            mons = []
            for m in lineup(L, who, stage, tier, rows):
                sp = gd.species_by_const.get("SPECIES_" + m["species"])
                where = f"{tid} [{tier}] {m['species']}"
                if not sp:
                    errors.append(f"{where}: unknown species")
                    continue
                ab = ""
                if m["ability"]:
                    ab = J.to_const("ABILITY", m["ability"])
                    if ab not in sp["abilities"]:
                        errors.append(f"{where}: ability {m['ability']} not in {sp['abilities']}")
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
                        errors.append(f"{where}: unknown move {mv}")
                    else:
                        moves.append(md["const"])
                evs = m["evs"]
                if evs and (sum(evs) > 510 or max(evs) > 252):
                    errors.append(f"{where}: EVs {evs}")
                lvl = m["level"]
                how = gd.legal_moves(sp, lvl)
                bad = [gd.moves[gd.move_by_const[c]["id"]]["name"] for c in moves if gd.move_by_const[c]["id"] not in how]
                if bad:
                    notes.append(f"{tid} [{tier}] {sp['name']} Lv{lvl}: {', '.join(bad)}")
                mons.append({"species": sp["const"], "level": lvl, "item": item, "ability": ab,
                             "nature": m["nature"], "ivs": [20] * 6 if tier == "Normal" else [31] * 6,
                             "evs": evs, "moves": moves, "gender": "", "nickname": "",
                             "shiny": bool(m.get("shiny"))})
            v = van.get(tid)
            if not v:
                errors.append(f"{tid}: no vanilla block")
                continue
            if tier == "Normal" and len(mons) != v["count"]:
                errors.append(f"{tid} [Normal]: {len(mons)} Pokémon, vanilla has {v['count']}")
            names = [m["species"] for m in mons]
            if len(set(names)) != len(names):
                errors.append(f"{tid} [{tier}]: repeated species")
            teams.setdefault(tid, {})[tier] = {"items": v["items"], "double": v["double"], "mons": mons}
    return teams, errors, notes


def main():
    gd = J.GameData()
    teams, errors, notes = build(gd)
    print(f"{sum(len(t) for t in teams.values())} teams for {len(teams)} trainers")
    for e in errors:
        print("ERROR", e)
    print(f"\nMoves the Pokémon can't learn at that level ({len(notes)} Pokémon; rule 1 allows them when they fit):")
    for n in notes:
        print("  " + n)
    if "--write" in sys.argv:
        if errors:
            sys.exit("not written: fix the errors first")
        import teams as page   # the team page's own file format
        d = json.loads(TEAMS.read_text(encoding="utf-8"))
        for tid, tiers in teams.items():
            keep = d["teams"].get(tid, {})
            if tid.startswith("TRAINER_ROXANNE_"):
                continue
            for tier, team in tiers.items():
                if tid == "TRAINER_BRAWLY_1" and tier == "Normal" and "Normal" in keep:
                    continue
                keep[tier] = team
            d["teams"][tid] = keep
        tmp = TEAMS.with_suffix(".tmp")          # write then rename: a failed write never empties the file
        tmp.write_text(page.dump_edits(d), encoding="utf-8", newline="\n")
        os.replace(tmp, TEAMS)
        print(f"\nwrote {TEAMS}")


if __name__ == "__main__":
    main()

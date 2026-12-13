"""Draft teams for the strong and special trainers (user request 2026-12-11). Rules: ROADMAP G5-j and G5-m.

Run: py jade/tools/team_draft_trainers.py [--write [--force]]
--write merges into jade/input/trainers.json, skipping trainers already there unless --force.

Who: the team page's "Strong trainers" (Cooltrainers, Experts, Dragon Tamers, the Winstrates) and "Special"
(Gabby & Ty). Steven is drafted in team_draft.py. The Frontier Brains are left out: their trainers.party
entries are Lv 5 Beldum placeholders, their real teams come from the Battle Frontier's own data.

Rules (same as gym leaders and rivals, user):
- Normal: the vanilla Pokemon and moves, IVs 20, no EVs, vanilla team size, no repeated species (a repeat
  becomes another Pokemon of the trainer's kind). First fights: the ace holds an item; rematch stages
  (and Gabby & Ty's later interviews) give every Pokemon one.
- Hard/Radical: every Pokemon a suitable item, IVs 31, EV spreads that match the moves; Hard adds 1 Pokemon,
  Radical 2 (at most 6), from a pool for the trainer's class. No references exist for these trainers, so
  Pokemon evolve only as far as the level allows (trade and stone evolutions from Lv 30).
- Levels: route rematches open with 5 badges (not post-game), so every stage uses the first-fight rule:
  ace = vanilla ace +10%, the others one or two below.
- No legendaries (user). At most 2 off-type for Experts (Fighting) and Dragon Tamers (Dragon).
"""
from __future__ import annotations

import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade as J  # noqa: E402
from team_draft import S, up10, vanilla_blocks, TEAMS, PARTY  # noqa: E402
from team_draft_story import conv  # noqa: E402

EVS = {"P": "0 252 0 0 4 252", "S": "0 0 0 252 4 252", "PB": "252 252 4 0 0 0", "SB": "252 0 0 252 4 0",
       "D": "252 0 252 4 0 0", "SD": "252 0 4 0 252 0", "MO": "252 4 0 0 0 252"}


def L(sp: str, spec: str) -> dict:
    item, ab, nat, ev, moves = spec.split("|")
    return S(sp, item, ab, nat, EVS[ev], moves)


# SETS[species] = (Hard, Radical). "SP@lo" is used below Lv 26 when it exists.
RAW = {
    "MAGNEMITE@lo": ("Magnet|Sturdy|Modest|SB|Thunder Shock/Sonic Boom/Thunder Wave/Supersonic",
                     "Eviolite|Sturdy|Modest|SB|Shock Wave/Sonic Boom/Thunder Wave/Flash Cannon"),
    "MAGNEMITE": ("Eviolite|Sturdy|Modest|SB|Thunderbolt/Flash Cannon/Thunder Wave/Supersonic",
                  "Eviolite|Sturdy|Modest|SB|Thunderbolt/Flash Cannon/Volt Switch/Thunder Wave"),
    "MAGNETON": ("Magnet|Sturdy|Modest|SB|Thunderbolt/Flash Cannon/Thunder Wave/Tri Attack",
                 "Choice Specs|Analytic|Modest|SB|Thunderbolt/Flash Cannon/Volt Switch/Tri Attack"),
    "MAGNEZONE": ("Assault Vest|Analytic|Modest|SB|Thunderbolt/Flash Cannon/Volt Switch/Tri Attack",
                  "Choice Specs|Magnet Pull|Modest|SB|Thunderbolt/Flash Cannon/Volt Switch/Tri Attack"),
    "MUK": ("Black Sludge|Sticky Hold|Adamant|PB|Poison Jab/Shadow Sneak/Fire Punch/Curse",
            "Assault Vest|Poison Touch|Adamant|PB|Gunk Shot/Knock Off/Drain Punch/Shadow Sneak"),
    "VILEPLUME": ("Black Sludge|Chlorophyll|Bold|D|Giga Drain/Sludge Bomb/Sleep Powder/Moonlight",
                  "Life Orb|Effect Spore|Modest|SB|Giga Drain/Sludge Bomb/Moonblast/Sleep Powder"),
    "AZUMARILL@lo": ("Mystic Water|Thick Fat|Adamant|PB|Aqua Jet/Rollout/Defense Curl/Bubble Beam",
                     "Choice Band|Huge Power|Adamant|PB|Aqua Jet/Rollout/Play Rough/Bubble Beam"),
    "AZUMARILL": ("Sitrus Berry|Thick Fat|Adamant|PB|Liquidation/Play Rough/Aqua Jet/Ice Punch",
                  "Choice Band|Huge Power|Adamant|PB|Aqua Jet/Play Rough/Liquidation/Superpower"),
    "MARILL": ("Mystic Water|Thick Fat|Adamant|PB|Aqua Jet/Rollout/Defense Curl/Bubble Beam",
               "Choice Band|Huge Power|Adamant|PB|Aqua Jet/Rollout/Play Rough/Defense Curl"),
    "WIGGLYTUFF": ("Leftovers|Competitive|Modest|SB|Hyper Voice/Dazzling Gleam/Sing/Protect",
                   "Life Orb|Competitive|Modest|SB|Hyper Voice/Dazzling Gleam/Fire Blast/Sing"),
    "MANECTRIC": ("Magnet|Static|Timid|S|Thunderbolt/Flamethrower/Volt Switch/Snarl",
                  "Life Orb|Lightning Rod|Timid|S|Thunderbolt/Overheat/Volt Switch/Signal Beam"),
    "ELECTRIKE@lo": ("Magnet|Static|Timid|S|Shock Wave/Quick Attack/Thunder Wave/Howl",
                     "Life Orb|Lightning Rod|Timid|S|Shock Wave/Flame Burst/Thunder Wave/Charge Beam"),
    "LINOONE@lo": ("Silk Scarf|Quick Feet|Jolly|P|Headbutt/Pin Missile/Fury Swipes/Sand Attack",
                   "Sitrus Berry|Gluttony|Jolly|P|Belly Drum/Extreme Speed/Headbutt/Covet"),
    "LINOONE": ("Silk Scarf|Quick Feet|Jolly|P|Extreme Speed/Slash/Shadow Claw/Seed Bomb",
                "Sitrus Berry|Gluttony|Jolly|P|Belly Drum/Extreme Speed/Shadow Claw/Seed Bomb"),
    "ZIGZAGOON": ("Silk Scarf|Pickup|Jolly|P|Headbutt/Pin Missile/Sand Attack/Baby-Doll Eyes",
                  "Sitrus Berry|Gluttony|Jolly|P|Belly Drum/Extreme Speed/Headbutt/Covet"),
    "VIGOROTH": ("Silk Scarf|Vital Spirit|Adamant|P|Slash/Body Slam/Knock Off/Bulk Up",
                 "Eviolite|Vital Spirit|Jolly|P|Double-Edge/Knock Off/Bulk Up/Slack Off"),
    "SLAKING": ("Life Orb|Truant|Adamant|P|Giga Impact/Double-Edge/Earthquake/Knock Off",
                "Choice Band|Truant|Adamant|P|Giga Impact/Double-Edge/High Horsepower/Knock Off"),
    "SWELLOW@lo": ("Sharp Beak|Guts|Jolly|P|Wing Attack/Quick Attack/Double Team/Endeavor",
                   "Flame Orb|Guts|Jolly|P|Facade/Aerial Ace/Quick Attack/Endeavor"),
    "SWELLOW": ("Sharp Beak|Guts|Jolly|P|Brave Bird/Facade/Quick Attack/U-turn",
                "Flame Orb|Guts|Jolly|P|Facade/Brave Bird/Quick Attack/U-turn"),
    "TAILLOW": ("Sharp Beak|Guts|Jolly|P|Wing Attack/Quick Attack/Double Team/Focus Energy",
                "Flame Orb|Guts|Jolly|P|Facade/Wing Attack/Quick Attack/Endeavor"),
    "TRAPINCH": ("Soft Sand|Hyper Cutter|Adamant|PB|Bulldoze/Bite/Rock Slide/Feint Attack",
                 "Life Orb|Arena Trap|Adamant|PB|Earthquake/Crunch/Rock Slide/Superpower"),
    "VIBRAVA": ("Eviolite|Levitate|Jolly|P|Earthquake/Dragon Claw/Rock Slide/U-turn",
                "Choice Band|Levitate|Jolly|P|Earthquake/Dragon Claw/U-turn/Rock Slide"),
    "FLYGON": ("Soft Sand|Levitate|Jolly|P|Earthquake/Dragon Claw/U-turn/Rock Slide",
               "Choice Scarf|Levitate|Jolly|P|Earthquake/Outrage/U-turn/Stone Edge"),
    "WAILMER@lo": ("Mystic Water|Water Veil|Modest|SB|Water Gun/Rollout/Astonish/Growl",
                   "Sitrus Berry|Pressure|Modest|SB|Water Pulse/Rollout/Astonish/Rest"),
    "WAILMER": ("Mystic Water|Water Veil|Modest|SB|Surf/Ice Beam/Rest/Amnesia",
                "Choice Specs|Pressure|Modest|SB|Water Spout/Surf/Ice Beam/Hyper Voice"),
    "WAILORD": ("Leftovers|Water Veil|Modest|SB|Surf/Ice Beam/Rest/Amnesia",
                "Choice Scarf|Pressure|Modest|SB|Water Spout/Ice Beam/Surf/Hyper Voice"),
    "SHIFTRY": ("Miracle Seed|Pickpocket|Adamant|P|Leaf Blade/Sucker Punch/Fake Out/Swords Dance",
                "Life Orb|Wind Rider|Jolly|P|Tailwind/Leaf Blade/Knock Off/Sucker Punch"),
    "WINGULL@lo": ("Sharp Beak|Hydration|Modest|S|Water Gun/Wing Attack/Supersonic/Mist",
                   "Sitrus Berry|Rain Dish|Modest|S|Water Pulse/Air Cutter/Rain Dance/Supersonic"),
    "PELIPPER": ("Damp Rock|Drizzle|Bold|D|Scald/Air Slash/Roost/Tailwind",
                 "Choice Specs|Drizzle|Modest|SB|Hurricane/Hydro Pump/U-turn/Weather Ball"),
    "NUMEL@lo": ("Charcoal|Own Tempo|Modest|SB|Ember/Magnitude/Growl/Take Down",
                 "Sitrus Berry|Simple|Modest|SB|Flame Burst/Earth Power/Amnesia/Protect"),
    "NUMEL": ("Charcoal|Own Tempo|Modest|SB|Flamethrower/Earth Power/Yawn/Protect",
              "Sitrus Berry|Simple|Modest|SB|Amnesia/Flamethrower/Earth Power/Protect"),
    "CAMERUPT": ("Passho Berry|Solid Rock|Quiet|SB|Flamethrower/Earth Power/Rock Slide/Yawn",
                 "Choice Specs|Solid Rock|Modest|SB|Eruption/Earth Power/Fire Blast/Ancient Power"),
    "ROSELIA@lo": ("Poison Barb|Natural Cure|Modest|S|Mega Drain/Poison Sting/Stun Spore/Growth",
                   "Focus Sash|Poison Point|Timid|S|Mega Drain/Venoshock/Stun Spore/Leech Seed"),
    "ROSELIA": ("Poison Barb|Natural Cure|Modest|S|Giga Drain/Sludge Bomb/Stun Spore/Leech Seed",
                "Life Orb|Poison Point|Timid|S|Giga Drain/Sludge Bomb/Spikes/Synthesis"),
    "ROSERADE": ("Black Sludge|Natural Cure|Timid|S|Giga Drain/Sludge Bomb/Spikes/Synthesis",
                 "Life Orb|Technician|Timid|S|Leaf Storm/Sludge Bomb/Extrasensory/Spikes"),
    "FLAAFFY": ("Eviolite|Static|Bold|D|Shock Wave/Cotton Guard/Thunder Wave/Power Gem",
                "Eviolite|Static|Bold|D|Discharge/Power Gem/Cotton Guard/Thunder Wave"),
    "SKARMORY": ("Rocky Helmet|Sturdy|Impish|D|Steel Wing/Drill Peck/Spikes/Roost",
                 "Rocky Helmet|Sturdy|Impish|D|Brave Bird/Body Press/Iron Defense/Roost"),
    "SABLEYE": ("Leftovers|Keen Eye|Careful|SD|Shadow Claw/Knock Off/Will-O-Wisp/Recover",
                "Leftovers|Prankster|Careful|SD|Will-O-Wisp/Recover/Foul Play/Taunt"),
    "WHISMUR": ("Silk Scarf|Soundproof|Modest|SB|Echoed Voice/Astonish/Howl/Supersonic",
                "Sitrus Berry|Soundproof|Modest|SB|Uproar/Astonish/Supersonic/Rest"),
    "LOUDRED": ("Silk Scarf|Scrappy|Modest|SB|Hyper Voice/Flamethrower/Ice Beam/Supersonic",
                "Throat Spray|Scrappy|Modest|SB|Boomburst/Flamethrower/Ice Beam/Focus Blast"),
    "EXPLOUD": ("Choice Specs|Scrappy|Modest|SB|Hyper Voice/Flamethrower/Ice Beam/Focus Blast",
                "Choice Specs|Scrappy|Timid|S|Boomburst/Flamethrower/Ice Beam/Focus Blast"),
    "SPINDA": ("Sitrus Berry|Contrary|Adamant|PB|Superpower/Sucker Punch/Fake Out/Teeter Dance",
               "Life Orb|Contrary|Jolly|P|Superpower/Double-Edge/Sucker Punch/Fake Out"),
    "CLAYDOL": ("Light Clay|Levitate|Bold|D|Earth Power/Psychic/Reflect/Light Screen",
                "Mental Herb|Levitate|Quiet|SB|Trick Room/Earth Power/Psychic/Explosion"),
    "LANTURN": ("Leftovers|Volt Absorb|Modest|SB|Scald/Thunderbolt/Ice Beam/Thunder Wave",
                "Assault Vest|Volt Absorb|Modest|SB|Scald/Thunderbolt/Ice Beam/Volt Switch"),
    "CACTURNE": ("Miracle Seed|Water Absorb|Adamant|P|Seed Bomb/Sucker Punch/Spikes/Leech Seed",
                 "Focus Sash|Water Absorb|Adamant|P|Swords Dance/Seed Bomb/Sucker Punch/Spikes"),
    "MEDICHAM": ("Life Orb|Pure Power|Jolly|P|High Jump Kick/Zen Headbutt/Bullet Punch/Fake Out",
                 "Choice Band|Pure Power|Jolly|P|High Jump Kick/Zen Headbutt/Ice Punch/Bullet Punch"),
    "MEDITITE@lo": ("Black Belt|Pure Power|Jolly|P|Force Palm/Zen Headbutt/Detect/Bulk Up",
                    "Eviolite|Pure Power|Jolly|P|Drain Punch/Zen Headbutt/Bullet Punch/Fake Out"),
    "MEDITITE": ("Eviolite|Pure Power|Jolly|P|Drain Punch/Zen Headbutt/Bullet Punch/Fake Out",
                 "Choice Band|Pure Power|Jolly|P|High Jump Kick/Zen Headbutt/Bullet Punch/Ice Punch"),
    "KECLEON@lo": ("Silk Scarf|Color Change|Adamant|PB|Shadow Sneak/Feint Attack/Fury Swipes/Ancient Power",
                   "Sitrus Berry|Protean|Adamant|PB|Shadow Sneak/Feint Attack/Fake Out/Rock Tomb"),
    "KECLEON": ("Sitrus Berry|Color Change|Adamant|PB|Shadow Claw/Sucker Punch/Drain Punch/Knock Off",
                "Life Orb|Protean|Adamant|PB|Shadow Sneak/Sucker Punch/Drain Punch/Gunk Shot"),
    "ABSOL": ("Scope Lens|Super Luck|Jolly|P|Night Slash/Psycho Cut/Sucker Punch/Swords Dance",
              "Life Orb|Sharpness|Adamant|P|Swords Dance/Night Slash/Psycho Cut/Sucker Punch"),
    "ZANGOOSE": ("Toxic Orb|Toxic Boost|Jolly|P|Facade/Crush Claw/Shadow Claw/Quick Attack",
                 "Life Orb|Sharpness|Jolly|P|Swords Dance/Night Slash/X-Scissor/Close Combat"),
    "SANDSLASH": ("Soft Sand|Sand Veil|Adamant|P|Earthquake/Rock Slide/Crush Claw/Rapid Spin",
                  "Life Orb|Sand Rush|Jolly|P|Swords Dance/Earthquake/Stone Edge/Knock Off"),
    "NINETALES": ("Charcoal|Flash Fire|Timid|S|Flamethrower/Extrasensory/Will-O-Wisp/Nasty Plot",
                  "Heat Rock|Drought|Timid|S|Fire Blast/Solar Beam/Extrasensory/Nasty Plot"),
    "TROPIUS": ("Sitrus Berry|Harvest|Calm|SD|Air Slash/Giga Drain/Leech Seed/Protect",
                "Life Orb|Chlorophyll|Modest|S|Sunny Day/Solar Beam/Air Slash/Growth"),
    "KIRLIA": ("Eviolite|Trace|Modest|S|Psychic/Draining Kiss/Calm Mind/Shadow Ball",
               "Eviolite|Trace|Timid|S|Psychic/Dazzling Gleam/Calm Mind/Shadow Ball"),
    "GARDEVOIR": ("Twisted Spoon|Trace|Modest|S|Psychic/Moonblast/Calm Mind/Shadow Ball",
                  "Choice Specs|Trace|Timid|S|Psychic/Moonblast/Shadow Ball/Focus Blast"),
    "ARON": ("Hard Stone|Rock Head|Adamant|PB|Headbutt/Metal Claw/Rock Tomb/Harden",
             "Eviolite|Sturdy|Adamant|PB|Headbutt/Metal Claw/Rock Tomb/Endeavor"),
    "LAIRON": ("Hard Stone|Rock Head|Adamant|PB|Iron Head/Rock Slide/Take Down/Protect",
               "Eviolite|Rock Head|Adamant|PB|Head Smash/Iron Head/Earthquake/Protect"),
    "AGGRON": ("Sitrus Berry|Rock Head|Adamant|PB|Iron Head/Rock Slide/Earthquake/Protect",
               "Choice Band|Rock Head|Adamant|PB|Head Smash/Iron Head/Earthquake/Ice Punch"),
    "MAWILE": ("Sitrus Berry|Intimidate|Adamant|PB|Iron Head/Play Rough/Sucker Punch/Swords Dance",
               "Life Orb|Sheer Force|Adamant|PB|Iron Head/Play Rough/Sucker Punch/Fire Fang"),
    "STARMIE": ("Leftovers|Natural Cure|Timid|S|Surf/Psychic/Thunderbolt/Recover",
                "Life Orb|Analytic|Timid|S|Hydro Pump/Psychic/Thunderbolt/Ice Beam"),
    "DELCATTY": ("Silk Scarf|Normalize|Jolly|P|Fake Out/Double-Edge/Sucker Punch/Wish",
                 "Life Orb|Normalize|Jolly|P|Fake Out/Double-Edge/Sucker Punch/Play Rough"),
    "TORKOAL": ("Charcoal|White Smoke|Quiet|SB|Flamethrower/Earth Power/Yawn/Protect",
                "Heat Rock|Drought|Quiet|SB|Heat Wave/Earth Power/Solar Beam/Yawn"),
    "LUDICOLO": ("Leftovers|Rain Dish|Calm|SD|Surf/Giga Drain/Leech Seed/Rain Dance",
                 "Life Orb|Swift Swim|Modest|S|Hydro Pump/Giga Drain/Ice Beam/Rain Dance"),
    "LOMBRE": ("Miracle Seed|Swift Swim|Modest|S|Mega Drain/Water Pulse/Fake Out/Rain Dance",
               "Life Orb|Swift Swim|Modest|S|Water Pulse/Giga Drain/Fake Out/Rain Dance"),
    "LUNATONE": ("Leftovers|Levitate|Modest|SB|Psychic/Moonblast/Ice Beam/Calm Mind",
                 "Life Orb|Levitate|Modest|SB|Psychic/Moonblast/Earth Power/Nasty Plot"),
    "SOLROCK": ("Sitrus Berry|Levitate|Adamant|PB|Rock Slide/Zen Headbutt/Earthquake/Will-O-Wisp",
                "Life Orb|Levitate|Adamant|PB|Stone Edge/Zen Headbutt/Flare Blitz/Trick Room"),
    "GOLEM": ("Hard Stone|Sturdy|Adamant|PB|Earthquake/Rock Slide/Stealth Rock/Explosion",
              "Choice Band|Rock Head|Adamant|PB|Head Smash/Earthquake/Fire Punch/Sucker Punch"),
    "DUSKNOIR": ("Leftovers|Frisk|Impish|D|Shadow Punch/Shadow Sneak/Will-O-Wisp/Pain Split",
                 "Choice Band|Frisk|Adamant|PB|Poltergeist/Shadow Sneak/Ice Punch/Earthquake"),
    "PROBOPASS": ("Leftovers|Sturdy|Modest|SB|Power Gem/Flash Cannon/Earth Power/Thunder Wave",
                  "Air Balloon|Magnet Pull|Modest|SB|Power Gem/Flash Cannon/Earth Power/Volt Switch"),
    "ALAKAZAM": ("Twisted Spoon|Inner Focus|Timid|S|Psychic/Shadow Ball/Focus Blast/Calm Mind",
                 "Life Orb|Magic Guard|Timid|S|Psychic/Shadow Ball/Focus Blast/Nasty Plot"),
    "SHARPEDO": ("Scope Lens|Rough Skin|Adamant|P|Crunch/Waterfall/Ice Fang/Protect",
                 "Life Orb|Speed Boost|Adamant|P|Protect/Crunch/Waterfall/Psychic Fangs"),
    "DODRIO": ("Sharp Beak|Early Bird|Jolly|P|Drill Peck/Body Slam/Quick Attack/Agility",
               "Choice Band|Early Bird|Jolly|P|Brave Bird/Double-Edge/Drill Run/Quick Attack"),
    "ELECTRODE": ("Magnet|Static|Timid|S|Thunderbolt/Volt Switch/Thunder Wave/Light Screen",
                  "Focus Sash|Aftermath|Timid|S|Thunderbolt/Volt Switch/Taunt/Explosion"),
    "VOLTORB": ("Magnet|Static|Timid|S|Shock Wave/Sonic Boom/Thunder Wave/Screech",
                "Focus Sash|Aftermath|Timid|S|Charge Beam/Swift/Thunder Wave/Self-Destruct"),
    "MAKUHITA@lo": ("Black Belt|Guts|Adamant|PB|Arm Thrust/Fake Out/Vital Throw/Bulk Up",
                    "Flame Orb|Guts|Adamant|PB|Arm Thrust/Fake Out/Knock Off/Bullet Punch"),
    "HARIYAMA": ("Assault Vest|Thick Fat|Adamant|PB|Fake Out/Close Combat/Knock Off/Bullet Punch",
                 "Flame Orb|Guts|Adamant|PB|Fake Out/Close Combat/Headlong Rush/Knock Off"),
    "SHELGON": ("Eviolite|Rock Head|Impish|D|Double-Edge/Dragon Claw/Protect/Dragon Dance",
                "Eviolite|Rock Head|Adamant|PB|Dragon Dance/Double-Edge/Dragon Claw/Earthquake"),
    "SALAMENCE": ("Lum Berry|Intimidate|Adamant|P|Dragon Dance/Dragon Claw/Earthquake/Fire Fang",
                  "Life Orb|Moxie|Jolly|P|Dragon Dance/Dual Wingbeat/Outrage/Earthquake"),
    "ALTARIA": ("Leftovers|Natural Cure|Bold|D|Dragon Pulse/Flamethrower/Roost/Cotton Guard",
                "Lum Berry|Cloud Nine|Adamant|P|Dragon Dance/Dragon Claw/Earthquake/Roost"),
    "DRAGONAIR": ("Eviolite|Marvel Scale|Adamant|PB|Dragon Dance/Dragon Tail/Aqua Tail/Thunder Wave",
                  "Eviolite|Marvel Scale|Adamant|PB|Dragon Dance/Outrage/Extreme Speed/Aqua Tail"),
    "SEADRA": ("Mystic Water|Sniper|Modest|S|Surf/Dragon Pulse/Ice Beam/Smokescreen",
               "Scope Lens|Sniper|Modest|S|Focus Energy/Hydro Pump/Dragon Pulse/Ice Beam"),
    "KINGDRA": ("Life Orb|Swift Swim|Modest|S|Surf/Dragon Pulse/Ice Beam/Protect",
                "Scope Lens|Sniper|Modest|S|Focus Energy/Draco Meteor/Hydro Pump/Ice Beam"),
    "MACHOP": ("Black Belt|Guts|Adamant|PB|Karate Chop/Low Kick/Rock Tomb/Bulk Up",
               "Eviolite|No Guard|Adamant|PB|Dynamic Punch/Bullet Punch/Rock Tomb/Knock Off"),
    "MACHOKE": ("Black Belt|Guts|Adamant|PB|Brick Break/Rock Slide/Knock Off/Bulk Up",
                "Eviolite|No Guard|Adamant|PB|Dynamic Punch/Knock Off/Rock Slide/Bullet Punch"),
    "MACHAMP": ("Assault Vest|Guts|Adamant|PB|Close Combat/Knock Off/Rock Slide/Bullet Punch",
                "Expert Belt|No Guard|Adamant|PB|Dynamic Punch/Stone Edge/Knock Off/Bullet Punch"),
    "WHISCASH": ("Sitrus Berry|Hydration|Adamant|PB|Earthquake/Waterfall/Stone Edge/Dragon Dance",
                 "Life Orb|Oblivious|Adamant|PB|Dragon Dance/Waterfall/Earthquake/Stone Edge"),
    "SHROOMISH": ("Miracle Seed|Effect Spore|Modest|SB|Mega Drain/Headbutt/Stun Spore/Leech Seed",
                  "Toxic Orb|Poison Heal|Bold|D|Leech Seed/Stun Spore/Mega Drain/Protect"),
    "BRELOOM": ("Toxic Orb|Poison Heal|Adamant|PB|Leech Seed/Drain Punch/Seed Bomb/Protect",
                "Focus Sash|Technician|Jolly|P|Spore/Mach Punch/Bullet Seed/Rock Tomb"),
    "HITMONTOP": ("Sitrus Berry|Intimidate|Careful|SD|Fake Out/Close Combat/Sucker Punch/Rapid Spin",
                  "Rocky Helmet|Technician|Jolly|P|Fake Out/Triple Kick/Mach Punch/Bullet Punch"),
    "HITMONLEE": ("Life Orb|Limber|Jolly|P|High Jump Kick/Blaze Kick/Rock Slide/Fake Out",
                  "Life Orb|Reckless|Jolly|P|High Jump Kick/Blaze Kick/Knock Off/Fake Out"),
    "HITMONCHAN": ("Expert Belt|Iron Fist|Adamant|PB|Mach Punch/Fire Punch/Ice Punch/Thunder Punch",
                   "Life Orb|Iron Fist|Jolly|P|Drain Punch/Mach Punch/Ice Punch/Thunder Punch"),
    "HERACROSS": ("Flame Orb|Guts|Jolly|P|Megahorn/Close Combat/Rock Slide/Knock Off",
                  "Choice Scarf|Moxie|Jolly|P|Close Combat/Megahorn/Stone Edge/Knock Off"),
    "POLIWRATH": ("Sitrus Berry|Water Absorb|Adamant|PB|Liquidation/Close Combat/Ice Punch/Bulk Up",
                  "Sitrus Berry|Water Absorb|Adamant|PB|Belly Drum/Waterfall/Close Combat/Ice Punch"),
    "PRIMEAPE": ("Black Belt|Vital Spirit|Jolly|P|Cross Chop/U-turn/Rock Slide/Bulk Up",
                 "Eviolite|Defiant|Jolly|P|Bulk Up/Rage Fist/Drain Punch/U-turn"),
    "SEVIPER": ("Black Sludge|Quick Draw|Adamant|P|Poison Jab/Crunch/Earthquake/Glare",
                "Life Orb|Toxic Chain|Adamant|P|Gunk Shot/Crunch/Earthquake/Sucker Punch"),
    "MILOTIC": ("Leftovers|Marvel Scale|Bold|D|Scald/Recover/Ice Beam/Haze",
                "Flame Orb|Marvel Scale|Bold|D|Scald/Recover/Ice Beam/Dragon Tail"),
    "SEALEO": ("Eviolite|Thick Fat|Bold|D|Surf/Ice Beam/Encore/Rest",
               "Eviolite|Ice Body|Calm|SD|Ice Beam/Surf/Protect/Substitute"),
    "WALREIN": ("Sitrus Berry|Thick Fat|Modest|SB|Ice Beam/Surf/Roar/Protect",
                "Leftovers|Ice Body|Calm|SD|Blizzard/Surf/Protect/Substitute"),
    "GLALIE": ("Never-Melt Ice|Inner Focus|Jolly|P|Icicle Crash/Crunch/Ice Shard/Earthquake",
               "Leftovers|Moody|Jolly|MO|Protect/Substitute/Icicle Crash/Crunch"),
    "PORYGON": ("Silk Scarf|Trace|Modest|SB|Psybeam/Signal Beam/Thunder Wave/Recover",
                "Eviolite|Download|Modest|SB|Psybeam/Charge Beam/Tri Attack/Recover"),
    "PORYGON2": ("Eviolite|Trace|Bold|D|Tri Attack/Ice Beam/Thunderbolt/Recover",
                 "Eviolite|Download|Modest|SB|Tri Attack/Ice Beam/Thunderbolt/Recover"),
    "PLUSLE@lo": ("Magnet|Plus|Timid|S|Shock Wave/Confusion/Helping Hand/Encore",
                  "Life Orb|Plus|Timid|S|Nasty Plot/Shock Wave/Psybeam/Encore"),
    "PLUSLE": ("Magnet|Plus|Timid|S|Thunderbolt/Psychic/Helping Hand/Encore",
               "Life Orb|Plus|Timid|S|Nasty Plot/Thunderbolt/Psychic/Encore"),
    "MINUN@lo": ("Magnet|Minus|Timid|S|Shock Wave/Quick Attack/Helping Hand/Encore",
                 "Life Orb|Volt Absorb|Timid|S|Nasty Plot/Shock Wave/Snarl/Encore"),
    "MINUN": ("Magnet|Minus|Timid|S|Thunderbolt/Dark Pulse/Helping Hand/Encore",
              "Life Orb|Volt Absorb|Timid|S|Nasty Plot/Thunderbolt/Dark Pulse/Encore"),
}
SETS = {k: (L(k.split("@")[0], h), L(k.split("@")[0], r)) for k, (h, r) in RAW.items()}

# Gabby & Ty (one double-battle trainer): Hard and Radical are built from pairs that work together, so the
# team size stays even (user, 2026-12-11). Party order = the order the pairs come out; the ace pair is last.
#   Discharge pair: Magnemite line spreads Discharge, Minun's Volt Absorb heals from it.
#   Lightning Rod pair (Radical): Porygon line spreads Discharge, Plusle's Lightning Rod raises its Sp. Atk.
#   Sound pair (the ace): Whismur line uses spread sound moves; Electrode's Soundproof makes it immune to
#   Boomburst, and its Electroweb slows the foes.
GT_PAIRS = {"Hard": [("MAGNEMITE", "MINUN"), ("VOLTORB", "WHISMUR")],
            "Radical": [("MAGNEMITE", "MINUN"), ("PORYGON", "PLUSLE"), ("VOLTORB", "WHISMUR")]}
GT_RAW = {
    "MAGNEMITE@lo": ("Eviolite|Sturdy|Modest|SB|Thunder Shock/Sonic Boom/Supersonic/Protect",
                     "Eviolite|Sturdy|Modest|SB|Discharge/Flash Cannon/Sonic Boom/Protect"),
    "MAGNEMITE": ("Eviolite|Sturdy|Modest|SB|Discharge/Flash Cannon/Supersonic/Protect",
                  "Eviolite|Sturdy|Modest|SB|Discharge/Flash Cannon/Tri Attack/Protect"),
    "MAGNEZONE": ("Assault Vest|Sturdy|Modest|SB|Discharge/Flash Cannon/Tri Attack/Volt Switch",
                  "Air Balloon|Magnet Pull|Modest|SB|Discharge/Flash Cannon/Volt Switch/Protect"),
    "MINUN@lo": ("Sitrus Berry|Volt Absorb|Timid|S|Shock Wave/Helping Hand/Encore/Protect",
                 "Leftovers|Volt Absorb|Timid|S|Nasty Plot/Shock Wave/Helping Hand/Protect"),
    "MINUN": ("Sitrus Berry|Volt Absorb|Timid|S|Thunderbolt/Helping Hand/Encore/Protect",
              "Leftovers|Volt Absorb|Timid|S|Nasty Plot/Thunderbolt/Helping Hand/Protect"),
    "PORYGON@lo": ("", "Eviolite|Download|Modest|SB|Discharge/Psybeam/Tri Attack/Recover"),
    "PORYGON": ("", "Eviolite|Download|Modest|SB|Discharge/Psybeam/Tri Attack/Recover"),
    "PORYGON2": ("", "Eviolite|Download|Modest|SB|Discharge/Tri Attack/Ice Beam/Recover"),
    "PLUSLE@lo": ("", "Life Orb|Lightning Rod|Timid|S|Nasty Plot/Shock Wave/Grass Knot/Protect"),
    "PLUSLE": ("", "Life Orb|Lightning Rod|Timid|S|Nasty Plot/Thunderbolt/Grass Knot/Protect"),
    "VOLTORB@lo": ("Magnet|Soundproof|Timid|S|Shock Wave/Electroweb/Thunder Wave/Protect",
                   "Focus Sash|Soundproof|Timid|S|Electroweb/Shock Wave/Taunt/Thunder Wave"),
    "VOLTORB": ("Magnet|Soundproof|Timid|S|Electroweb/Shock Wave/Thunder Wave/Protect",
                "Focus Sash|Soundproof|Timid|S|Electroweb/Thunderbolt/Taunt/Thunder Wave"),
    "ELECTRODE": ("Magnet|Soundproof|Timid|S|Electroweb/Thunderbolt/Thunder Wave/Protect",
                  "Focus Sash|Soundproof|Timid|S|Electroweb/Thunderbolt/Taunt/Volt Switch"),
    "WHISMUR@lo": ("Silk Scarf|Soundproof|Modest|SB|Uproar/Astonish/Supersonic/Protect",
                   "Throat Spray|Rattled|Modest|SB|Hyper Voice/Astonish/Supersonic/Protect"),
    "LOUDRED": ("Throat Spray|Scrappy|Modest|SB|Hyper Voice/Flamethrower/Ice Beam/Protect",
                "Throat Spray|Scrappy|Modest|SB|Boomburst/Flamethrower/Ice Beam/Protect"),
    "EXPLOUD": ("Throat Spray|Scrappy|Modest|SB|Hyper Voice/Flamethrower/Ice Beam/Protect",
                "Choice Specs|Scrappy|Modest|SB|Boomburst/Flamethrower/Ice Beam/Focus Blast"),
}
GT_SETS = {k: tuple(L(k.split("@")[0], s) if s else None for s in v) for k, v in GT_RAW.items()}


def gabby_ty(gd, cx, tid, tier, acelv, errors, notes):
    """Gabby & Ty's Hard/Radical team: whole pairs, levels by the first-fight rule, evolved by level."""
    ms = []
    for pair in GT_PAIRS[tier]:
        for sp in pair:
            lv = acelv if sp == "WHISMUR" else acelv - 1
            name = cx.level_evolve(sp, lv)
            if lv >= 30:
                name = {"MAGNETON": "MAGNEZONE", "PORYGON": "PORYGON2"}.get(name, name)
            key = f"{name}@lo" if lv < 26 and f"{name}@lo" in GT_SETS else name
            s = GT_SETS.get(key, (None, None))[0 if tier == "Hard" else 1]
            if not s:
                errors.append(f"{tid} [{tier}]: no Gabby & Ty set for {name} (Lv{lv})")
                continue
            ms.append(conv(gd, s, tier, lv, "", f"{tid} [{tier}]", errors, notes))
    return ms

# Normal moves for the Pokemon that replace a vanilla repeat
NORMAL_MOVES = {"VIBRAVA": "Bulldoze/Dragon Breath/Sand Tomb/Screech",
                "FLYGON": "Earthquake/Dragon Claw/Crunch/Sand Tomb",
                "FLAAFFY": "Thunder Shock/Cotton Spore/Thunder Wave/Take Down"}
REPEAT_SWAP = {"Cooltrainer": "FLAAFFY", "Dragon Tamer": "TRAPINCH"}

# Trade and stone evolutions a Hard/Radical Pokemon takes from Lv 30 (only from its vanilla species).
LATE_EVO = {"GLOOM": "VILEPLUME", "MAGNETON": "MAGNEZONE", "NOSEPASS": "PROBOPASS", "MACHOKE": "MACHAMP",
            "KADABRA": "ALAKAZAM", "GRAVELER": "GOLEM", "DUSCLOPS": "DUSKNOIR", "ROSELIA": "ROSERADE",
            "SEADRA": "KINGDRA", "LOMBRE": "LUDICOLO", "PORYGON": "PORYGON2"}

# Pools of added Pokemon per class: (family, [(stage, from level)...]); the highest stage the level allows.
POOLS = {
    "Cooltrainer": [("SHROOMISH", [("SHROOMISH", 0), ("BRELOOM", 23)]), ("ARON", [("ARON", 0), ("LAIRON", 32), ("AGGRON", 42)]),
                    ("RALTS", [("KIRLIA", 20), ("GARDEVOIR", 30)]), ("CHINCHOU", [("LANTURN", 27)]),
                    ("SKARMORY", [("SKARMORY", 26)]), ("ABSOL", [("ABSOL", 26)]), ("MAWILE", [("MAWILE", 26)]),
                    ("TORKOAL", [("TORKOAL", 26)]), ("ZANGOOSE", [("ZANGOOSE", 26)]), ("SEVIPER", [("SEVIPER", 26)]),
                    ("CARVANHA", [("SHARPEDO", 30)]), ("STARYU", [("STARMIE", 30)]), ("FEEBAS", [("MILOTIC", 30)]),
                    ("TRAPINCH", [("VIBRAVA", 35), ("FLYGON", 45)]), ("SPHEAL", [("SEALEO", 32), ("WALREIN", 44)]),
                    ("SNORUNT", [("GLALIE", 42)]), ("MEDITITE", [("MEDICHAM", 37)])],
    "Expert": [("MACHOP", [("MACHOP", 0), ("MACHOKE", 28), ("MACHAMP", 30)]), ("SHROOMISH", [("SHROOMISH", 0), ("BRELOOM", 23)]),
               ("MAKUHITA", [("HARIYAMA", 24)]), ("MEDITITE", [("MEDITITE", 0), ("MEDICHAM", 37)]),
               ("HITMONTOP", [("HITMONTOP", 26)]), ("HITMONLEE", [("HITMONLEE", 26)]), ("HITMONCHAN", [("HITMONCHAN", 26)]),
               ("HERACROSS", [("HERACROSS", 26)]), ("POLIWAG", [("POLIWRATH", 30)]), ("MANKEY", [("PRIMEAPE", 28)])],
    "Dragon Tamer": [("BAGON", [("SHELGON", 30), ("SALAMENCE", 50)]), ("DRATINI", [("DRAGONAIR", 30)]),
                     ("HORSEA", [("SEADRA", 32), ("KINGDRA", 40)]), ("TRAPINCH", [("VIBRAVA", 35), ("FLYGON", 45)]),
                     ("SWABLU", [("ALTARIA", 35)])],
    "Winstrate": [("ZIGZAGOON", [("ZIGZAGOON", 0), ("LINOONE", 20)]), ("MARILL", [("MARILL", 0), ("AZUMARILL", 18)]),
                  ("SHROOMISH", [("SHROOMISH", 0)]), ("TAILLOW", [("TAILLOW", 0)]), ("LOTAD", [("LOMBRE", 14)]),
                  ("MAKUHITA", [("MAKUHITA", 0)]), ("ELECTRIKE", [("ELECTRIKE", 0)]), ("WINGULL", [("WINGULL", 0)])],
    "Interviewer": [("PORYGON", [("PORYGON", 0), ("PORYGON2", 30)]), ("VOLTORB", [("VOLTORB", 0), ("ELECTRODE", 30)]),
                    ("PLUSLE", [("PLUSLE", 0)]), ("MINUN", [("MINUN", 0)])],
}
POOLS["Cooltrainer 2"] = POOLS["Cooltrainer"]
SPECIALTY = {"Expert": "TYPE_FIGHTING", "Dragon Tamer": "TYPE_DRAGON"}
TYPE_ITEM = {"NORMAL": "Silk Scarf", "FIRE": "Charcoal", "WATER": "Mystic Water", "GRASS": "Miracle Seed",
             "ELECTRIC": "Magnet", "ICE": "Never-Melt Ice", "FIGHTING": "Black Belt", "POISON": "Poison Barb",
             "GROUND": "Soft Sand", "FLYING": "Sharp Beak", "PSYCHIC": "Twisted Spoon", "BUG": "Silver Powder",
             "ROCK": "Hard Stone", "GHOST": "Spell Tag", "DRAGON": "Dragon Fang", "DARK": "Black Glasses",
             "STEEL": "Metal Coat", "FAIRY": "Fairy Feather"}


class Ctx:
    def __init__(self, gd):
        self.gd = gd

    def sp(self, name):
        return self.gd.species_by_const["SPECIES_" + name]

    def family(self, name):
        return self.gd.base_form_chain(self.sp(name))[-1]["const"][8:]

    def level_evolve(self, name, lvl):
        while True:
            nxt = [e["target"][8:] for e in self.sp(name)["evolutions"]
                   if e.get("method") == "EVO_LEVEL" and e.get("param", 0) > 0 and lvl >= e["param"]]
            if not nxt:
                return name
            name = nxt[0]

    def hard_evolve(self, name, lvl):
        new = self.level_evolve(name, lvl)
        if new == name and lvl >= 30 and name in LATE_EVO:
            new = LATE_EVO[name]
        return new


def pick_set(name, lvl, tier):
    key = f"{name}@lo" if lvl < 26 and f"{name}@lo" in SETS else name
    s = SETS.get(key)
    return None if not s else s[0 if tier == "Hard" else 1]


def targets(gd):
    import teams as page
    text = PARTY.read_text(encoding="utf-8")
    stage = {}
    for ids, _ in page.rematch_families():
        for k, t in enumerate(ids):
            stage.setdefault(t, k)
    out = []
    for m in re.finditer(r"^=== (TRAINER_\w+) ===\n(.*?)(?=^=== |\Z)", text, re.S | re.M):
        tid, body = m.group(1), m.group(2)
        if re.search(r"^Difficulty:", body, re.M) or tid == "TRAINER_STEVEN":
            continue
        cls = re.search(r"^Class: (.*)$", body, re.M).group(1).strip()
        if page.group_of(tid, cls) not in ("strong", "special") or cls not in POOLS:
            continue
        rematch = stage.get(tid, 0) > 0 or (cls == "Interviewer" and not tid.endswith("_1"))
        out.append((tid, cls, rematch, m.group(0)))
    return out


def build(gd, errors, notes):
    import teams as page
    cx = Ctx(gd)
    cursor = {k: 0 for k in POOLS}
    family_adds: dict[str, list[str]] = {}
    out = {}
    for tid, cls, rematch, block in targets(gd):
        base = page.team_from_block(gd, block)
        mons = base["mons"]
        # Normal: no repeats. The earlier copy is swapped, so the vanilla ace (last) stays.
        for k, x in enumerate(mons):
            if any(y["species"] == x["species"] for y in mons[k + 1:]):
                new = cx.level_evolve(REPEAT_SWAP[cls], x["level"])
                x.update(species="SPECIES_" + new, ability="", nature="",
                         moves=[gd.move(v)["const"] for v in NORMAL_MOVES[new].split("/")])
        ace_i = max(range(len(mons)), key=lambda k: (mons[k]["level"], k))
        for k, x in enumerate(mons):
            x["ivs"], x["evs"] = [20] * 6, None
            if k == ace_i:
                x["item"] = gd.item("Sitrus Berry")["const"]
            elif rematch:
                t1 = cx.sp(x["species"][8:])["types"][0][5:]
                x["item"] = gd.item(TYPE_ITEM[t1])["const"]
            else:
                x["item"] = ""
        out[tid] = {"Normal": {"items": base["items"], "double": base["double"], "mons": mons}}
        acelv = up10(mons[ace_i]["level"])
        if cls == "Interviewer":
            for tier in ("Hard", "Radical"):
                out[tid][tier] = {"items": base["items"], "double": base["double"],
                                  "mons": gabby_ty(gd, cx, tid, tier, acelv, errors, notes)}
            continue
        have ={cx.family(x["species"][8:]) for x in mons}
        pool = POOLS[cls]
        stages_of = dict(pool)
        root = re.sub(r"_\d+$", "", tid)          # a rematch family keeps its added Pokemon, evolved by level
        adds = []
        for fam in family_adds.get(root, []):
            lv = acelv - 1 - len(adds)
            ok = [s for s, mn in stages_of[fam] if lv >= mn]
            if fam not in have and ok:
                adds.append((fam, ok[-1], lv))
        start = cursor[cls]
        for step in range(len(pool)):
            if len(adds) == 2:
                break
            idx = (start + step) % len(pool)
            fam, stages = pool[idx]
            lv = acelv - 1 - len(adds)
            ok = [s for s, mn in stages if lv >= mn]
            if fam in have or not ok or fam in [a[0] for a in adds]:
                continue
            adds.append((fam, ok[-1], lv))
            cursor[cls] = (idx + 1) % len(pool)  # the next trainer starts after the last pick
        family_adds[root] = [a[0] for a in adds]
        for ti, tier in enumerate(("Hard", "Radical")):
            room = max(0, 6 - len(mons))
            extra = adds[: min(ti + 1, room)]
            rows = [(sp, lv) for _, sp, lv in extra]
            for k, x in enumerate(mons):
                lv = acelv if k == ace_i else min(up10(x["level"]), acelv - 1)
                rows.append((cx.hard_evolve(x["species"][8:], lv), lv))
            ms, off = [], 0
            for sp, lv in rows:
                s = pick_set(sp, lv, tier)
                if not s:
                    errors.append(f"{tid} [{tier}]: no set for {sp} (Lv{lv})")
                    continue
                ms.append(conv(gd, s, tier, lv, "", f"{tid} [{tier}]", errors, notes))
                if cls in SPECIALTY and SPECIALTY[cls] not in cx.sp(sp)["types"]:
                    off += 1
            if off > 2:
                errors.append(f"{tid} [{tier}]: {off} off-type")
            out[tid][tier] = {"items": base["items"], "double": base["double"], "mons": ms}
    return out


def main():
    gd = J.GameData()
    errors, notes = [], []
    teams = build(gd, errors, notes)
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

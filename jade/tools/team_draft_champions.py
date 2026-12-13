"""Champion teams (goal 11; reworked to the user's notes, ROADMAP G11-a, 2026-12-13).

Run: py jade/tools/team_draft_champions.py [--write [--champions | --force]]
--write merges into jade/input/trainers.json, skipping trainers already there; --champions overwrites the champion
teams only (not the leader stand-ins); --force overwrites everything this script makes.

Rules (G11-a):
- Hand-written Hard and Radical teams for Red, Leaf, Blue, Vito, Wally, Lisia, Scott, Steven and Wallace (Wallace's
  Radical stays as drafted for goal 5). No type shared within a team on Hard/Radical, except the specialists
  (Wallace, the Elite Four, Steven: Steel). One weather each: rain Wallace, sun Leaf, snow Glacia, sand Steven.
  Some teams lead with a setup or defensive Pokemon. Sources: jade/docs/TEAM_REFERENCES.md.
- Normal for every champion (Wallace included, an exception to goal 2): the Hard team with IVs 20, items and EVs
  kept, at Normal levels.
- The Elite Four as champion: their Elite Four Hard/Radical teams (Glacia's and Phoebe's Hard lead reordered);
  Normal from their Hard team as above.
- The eight gym leaders as Elite Four (unchanged): Normal Rematch 4, Hard/Radical Rematch 2, legendaries swapped
  for one of the leader's other Pokemon.
Levels: champions' aces Normal 58, Hard 64, Radical 64, the others 1-3 below; a Radical legendary at ace+1
(never Kyogre, Groudon or Rayquaza). Leader stand-ins: Elite Four aces (Normal 52, Hard 58, Radical 58).
"""
from __future__ import annotations

import copy
import json
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade as J  # noqa: E402
from team_draft import S, vanilla_blocks, TEAMS  # noqa: E402
from team_draft_story import conv  # noqa: E402

EVS = {"P": "0 252 0 0 4 252", "S": "0 0 0 252 4 252", "PB": "252 252 4 0 0 0", "SB": "252 0 0 252 4 0",
       "D": "252 0 252 4 0 0", "SD": "252 0 4 0 252 0", "MO": "252 4 0 0 0 252"}
ACE = {"Normal": 58, "Hard": 64, "Radical": 64}
E4_ACE = {"Normal": 52, "Hard": 58, "Radical": 58}
OFFS = [-3, -2, -2, -1, -1, 0]          # the last Pokemon is the ace
LEGEND_FLAGS = {"isLegendary", "isSubLegendary", "isMythical", "isUltraBeast", "isParadox", "isRestrictedLegendary"}


def L(sp: str, spec: str, **kw) -> dict:
    item, ab, nat, ev, moves = spec.split("|")
    return S(sp, item, ab, nat, EVS[ev], moves, **kw)


# HAND[tid][tier] = sets in battle order, the ace last; dict(..., legend=1) marks a Radical legendary (ace+1).
HAND: dict = {}


def T(tid: str, tier: str, *mons) -> None:
    HAND.setdefault(tid, {})[tier] = list(mons)


# ---------------- Red: HGSS team (Espeon back in for Lapras). Radical: Mewtwo (Pokemon Origins) for Espeon.
T("TRAINER_RED", "Hard",
  L("SNORLAX", "Chesto Berry|Thick Fat|Careful|D|Curse/Body Slam/Earthquake/Rest"),
  L("ESPEON", "Leftovers|Magic Bounce|Timid|S|Psychic/Dazzling Gleam/Calm Mind/Morning Sun"),
  L("VENUSAUR", "Toxic Orb|Poison Heal|Calm|SD|Giga Drain/Sludge Bomb/Leech Seed/Protect"),
  L("CHARIZARD", "Life Orb|Tough Claws|Jolly|P|Flare Blitz/Dragon Claw/Earthquake/Dragon Dance"),
  L("BLASTOISE", "Sitrus Berry|Dauntless Shield|Modest|SB|Hydro Pump/Ice Beam/Flash Cannon/Rapid Spin"),
  L("PIKACHU", "Light Ball|Static|Timid|S|Thunderbolt/Surf/Grass Knot/Volt Tackle"))
T("TRAINER_RED", "Radical",
  L("SNORLAX", "Chesto Berry|Thick Fat|Careful|D|Curse/Body Slam/Heavy Slam/Rest"),
  L("VENUSAUR", "Toxic Orb|Poison Heal|Calm|SD|Giga Drain/Sludge Bomb/Leech Seed/Sleep Powder"),
  L("CHARIZARD", "Lum Berry|Tough Claws|Jolly|P|Dragon Dance/Flare Blitz/Dragon Claw/Earthquake"),
  L("BLASTOISE", "White Herb|Dauntless Shield|Modest|SB|Shell Smash/Hydro Pump/Ice Beam/Aura Sphere"),
  dict(L("MEWTWO", "Life Orb|Unnerve|Timid|S|Psychic/Ice Beam/Flamethrower/Calm Mind"), legend=1),
  L("PIKACHU", "Light Ball|Lightning Rod|Timid|S|Thunderbolt/Surf/Grass Knot/Volt Tackle"))

# ---------------- Leaf: sun. Arcanine out for Hitmonlee (FRLG Fighting Dojo gift). Radical: Moltres (Drought) sets sun.
T("TRAINER_LEAF", "Hard",
  L("NINETALES", "Heat Rock|Drought|Timid|S|Flamethrower/Solar Beam/Nasty Plot/Will-O-Wisp"),
  L("EEVEE", "Eviolite|Adaptability|Jolly|P|Last Resort/Double-Edge/Quick Attack/Swift"),
  L("CLEFABLE", "Leftovers|Magic Guard|Calm|SD|Moonblast/Flamethrower/Moonlight/Calm Mind"),
  L("HITMONLEE", "Life Orb|Reckless|Jolly|P|High Jump Kick/Blaze Kick/Rock Slide/Mach Punch"),
  L("BLASTOISE", "Leftovers|Dauntless Shield|Bold|D|Flash Cannon/Ice Beam/Rapid Spin/Protect"),
  L("VENUSAUR", "Life Orb|Chlorophyll|Modest|S|Growth/Solar Beam/Sludge Bomb/Sleep Powder"))
T("TRAINER_LEAF", "Radical",
  dict(L("MOLTRES", "Heat Rock|Drought|Timid|S|Flamethrower/Hurricane/Solar Beam/Roost"), legend=1),
  L("EEVEE", "Eviolite|Adaptability|Jolly|P|Last Resort/Double-Edge/Quick Attack/Swift"),
  L("CLEFABLE", "Life Orb|Magic Guard|Modest|SB|Moonblast/Flamethrower/Thunderbolt/Calm Mind"),
  L("HITMONLEE", "White Herb|Unburden|Jolly|P|Close Combat/Blaze Kick/Rock Slide/Mach Punch"),
  L("BLASTOISE", "White Herb|Dauntless Shield|Modest|SB|Shell Smash/Flash Cannon/Ice Beam/Aura Sphere"),
  L("VENUSAUR", "Life Orb|Chlorophyll|Modest|S|Growth/Solar Beam/Sludge Bomb/Sleep Powder"))

# ---------------- Blue: HGSS team kept (no overlap in this build: Gyarados is Water/Dragon). Radical: Raikou for Exeggutor.
T("TRAINER_JADE_CHAMP_BLUE", "Hard",
  L("EXEGGUTOR", "Sitrus Berry|Harvest|Quiet|SB|Giga Drain/Psychic/Sleep Powder/Leech Seed"),
  L("RHYDON", "Eviolite|Lightning Rod|Adamant|PB|Earthquake/Stone Edge/Megahorn/Swords Dance"),
  L("MACHAMP", "Assault Vest|No Guard|Adamant|PB|Dynamic Punch/Stone Edge/Knock Off/Bullet Punch"),
  L("GYARADOS", "Lum Berry|Intimidate|Jolly|P|Dragon Dance/Waterfall/Earthquake/Ice Fang"),
  L("PIDGEOT", "Life Orb|Gale Wings|Jolly|P|Brave Bird/Double-Edge/U-turn/Roost"),
  L("ARCANINE", "Leftovers|Intimidate|Adamant|P|Flare Blitz/Extreme Speed/Wild Charge/Morning Sun"))
T("TRAINER_JADE_CHAMP_BLUE", "Radical",
  dict(L("RAIKOU", "Leftovers|Electric Surge|Timid|S|Calm Mind/Thunderbolt/Extrasensory/Substitute"), legend=1),
  L("RHYDON", "Eviolite|Lightning Rod|Adamant|PB|Earthquake/Stone Edge/Megahorn/Swords Dance"),
  L("MACHAMP", "Choice Band|No Guard|Adamant|PB|Dynamic Punch/Stone Edge/Knock Off/Bullet Punch"),
  L("GYARADOS", "Lum Berry|Moxie|Jolly|P|Dragon Dance/Waterfall/Earthquake/Ice Fang"),
  L("PIDGEOT", "Choice Band|Gale Wings|Jolly|P|Brave Bird/Double-Edge/U-turn/Quick Attack"),
  L("ARCANINE", "Choice Band|Intimidate|Adamant|P|Flare Blitz/Extreme Speed/Wild Charge/Close Combat"))

# ---------------- Vito: Swellow (overlaps Dodrio) and Medicham (overlaps Alakazam) out; the Winstrate family's
# Camerupt and Azumarill (Vivi's Numel and Marill, Route 111) in.
T("TRAINER_JADE_CHAMP_VITO", "Hard",
  L("ELECTRODE", "Light Clay|Aftermath|Timid|S|Thunderbolt/Reflect/Light Screen/Explosion"),
  L("DODRIO", "Choice Band|Early Bird|Jolly|P|Brave Bird/Double-Edge/Quick Attack/Pursuit"),
  L("SHIFTRY", "Life Orb|Wind Rider|Modest|S|Nasty Plot/Leaf Storm/Dark Pulse/Extrasensory"),
  L("CAMERUPT", "Sitrus Berry|Solid Rock|Modest|SB|Earth Power/Flamethrower/Yawn/Ancient Power"),
  L("AZUMARILL", "Choice Band|Huge Power|Adamant|PB|Aqua Jet/Play Rough/Waterfall/Superpower"),
  L("ALAKAZAM", "Focus Sash|Magic Guard|Timid|S|Psychic/Shadow Ball/Dazzling Gleam/Encore"))
T("TRAINER_JADE_CHAMP_VITO", "Radical",
  L("ELECTRODE", "Light Clay|Aftermath|Timid|S|Taunt/Reflect/Light Screen/Thunderbolt"),
  L("DODRIO", "Choice Scarf|Early Bird|Jolly|P|Brave Bird/Double-Edge/Quick Attack/Pursuit"),
  L("SHIFTRY", "Focus Sash|Wind Rider|Modest|S|Tailwind/Leaf Storm/Dark Pulse/Explosion"),
  L("CAMERUPT", "Choice Specs|Solid Rock|Modest|SB|Eruption/Earth Power/Fire Blast/Ancient Power"),
  L("AZUMARILL", "Sitrus Berry|Huge Power|Adamant|PB|Belly Drum/Aqua Jet/Play Rough/Waterfall"),
  L("ALAKAZAM", "Life Orb|Magic Guard|Timid|S|Calm Mind/Psychic/Shadow Ball/Dazzling Gleam"))

# ---------------- Wally: Flygon (Dragon with Altaria) and Gallade (Psychic with Gardevoir) out; Magnezone (his
# Emerald Magneton) and Whiscash in.
T("TRAINER_JADE_CHAMP_WALLY", "Hard",
  L("ALTARIA", "Leftovers|Natural Cure|Calm|SD|Dragon Pulse/Moonblast/Roost/Cotton Guard"),
  L("DELCATTY", "Silk Scarf|Normalize|Jolly|P|Fake Out/Double-Edge/Sucker Punch/Wish"),
  L("ROSERADE", "Black Sludge|Natural Cure|Timid|S|Giga Drain/Sludge Bomb/Spikes/Synthesis"),
  L("WHISCASH", "Lum Berry|Oblivious|Adamant|PB|Dragon Dance/Earthquake/Waterfall/Rock Slide"),
  L("MAGNEZONE", "Assault Vest|Analytic|Modest|SB|Thunderbolt/Flash Cannon/Tri Attack/Hidden Power"),
  L("GARDEVOIR", "Twisted Spoon|Trace|Timid|S|Psychic/Moonblast/Calm Mind/Shadow Ball"))
T("TRAINER_JADE_CHAMP_WALLY", "Radical",
  L("ALTARIA", "Lum Berry|Cloud Nine|Adamant|P|Dragon Dance/Dragon Claw/Earthquake/Roost"),
  L("ROSERADE", "Life Orb|Technician|Timid|S|Leaf Storm/Sludge Bomb/Mega Drain/Spikes"),
  L("DELCATTY", "Silk Scarf|Normalize|Jolly|P|Fake Out/Double-Edge/Sucker Punch/Wish"),
  L("WHISCASH", "Lum Berry|Oblivious|Adamant|PB|Dragon Dance/Earthquake/Waterfall/Rock Slide"),
  L("MAGNEZONE", "Choice Scarf|Analytic|Timid|S|Thunderbolt/Flash Cannon/Tri Attack/Hidden Power"),
  L("GARDEVOIR", "Choice Specs|Trace|Timid|S|Psychic/Moonblast/Shadow Ball/Mystical Fire"))

# ---------------- Lisia: Altaria and shiny Galarian Rapidash (Masters) kept; four Fairies cut to one type each:
# Milotic (her uncle Wallace's), Pikachu Pop Star (ORAS Cosplay Pikachu), Bellossom, Glaceon.
T("TRAINER_JADE_CHAMP_LISIA", "Hard",
  L("MILOTIC", "Leftovers|Marvel Scale|Bold|D|Surf/Ice Beam/Recover/Haze"),
  L("PIKACHU_POP_STAR", "Light Ball|Lightning Rod|Timid|S|Thunderbolt/Draining Kiss/Surf/Thunder Wave"),
  L("BELLOSSOM", "Leftovers|Healer|Bold|SD|Strength Sap/Giga Drain/Moonblast/Sleep Powder"),
  L("GLACEON", "Choice Specs|Ice Body|Modest|S|Ice Beam/Shadow Ball/Water Pulse/Hidden Power"),
  dict(L("RAPIDASH_GALAR", "Lum Berry|Pastel Veil|Jolly|P|Play Rough/Psycho Cut/Megahorn/Swords Dance"), shiny=True),
  L("ALTARIA", "Sitrus Berry|Natural Cure|Calm|SD|Dragon Pulse/Moonblast/Roost/Cotton Guard"))
T("TRAINER_JADE_CHAMP_LISIA", "Radical",
  L("BELLOSSOM", "Focus Sash|Healer|Timid|S|Sleep Powder/Stun Spore/Leaf Storm/Moonblast"),
  L("MILOTIC", "Leftovers|Competitive|Modest|SB|Hydro Pump/Ice Beam/Dragon Pulse/Recover"),
  L("PIKACHU_POP_STAR", "Light Ball|Lightning Rod|Timid|S|Calm Mind/Thunderbolt/Draining Kiss/Surf"),
  L("GLACEON", "Choice Specs|Ice Body|Modest|S|Blizzard/Ice Beam/Shadow Ball/Water Pulse"),
  dict(L("RAPIDASH_GALAR", "Choice Scarf|Pastel Veil|Jolly|P|Play Rough/Psycho Cut/Megahorn/Iron Tail"), shiny=True),
  L("ALTARIA", "Lum Berry|Natural Cure|Adamant|P|Dragon Dance/Dragon Claw/Earthquake/Roost"))

# ---------------- Scott: the user's six, unchanged except Articuno: Snow Cloak, so snow stays Glacia's.
T("TRAINER_JADE_CHAMP_SCOTT", "Hard",
  L("UMBREON", "Leftovers|Synchronize|Calm|SD|Foul Play/Moonlight/Toxic/Protect"),
  L("SEVIPER", "Life Orb|Toxic Chain|Hasty|P|Gunk Shot/Flamethrower/Earthquake/Sucker Punch"),
  L("ARTICUNO", "Leftovers|Snow Cloak|Timid|S|Ice Beam/Hurricane/Freeze-Dry/Roost"),
  L("REGISTEEL", "Chesto Berry|Clear Body|Impish|D|Iron Defense/Body Press/Iron Head/Rest"),
  L("SWAMPERT", "Assault Vest|Moxie|Adamant|PB|Waterfall/Earthquake/Ice Punch/Rock Slide"),
  L("SLAKING", "Silk Scarf|Truant|Adamant|P|Giga Impact/Earthquake/Knock Off/Double-Edge"))
T("TRAINER_JADE_CHAMP_SCOTT", "Radical",
  L("UMBREON", "Leftovers|Synchronize|Calm|SD|Foul Play/Wish/Protect/Toxic"),
  L("SEVIPER", "Focus Sash|Toxic Chain|Hasty|P|Gunk Shot/Flamethrower/Earthquake/Glare"),
  L("ARTICUNO", "Heavy-Duty Boots|Snow Cloak|Timid|S|Ice Beam/Freeze-Dry/Hurricane/Roost"),
  L("REGISTEEL", "Chesto Berry|Clear Body|Careful|SD|Curse/Rest/Iron Head/Body Press"),
  L("SWAMPERT", "Life Orb|Moxie|Adamant|PB|Waterfall/Earthquake/Ice Punch/Stone Edge"),
  L("SLAKING", "Choice Band|Truant|Adamant|P|Giga Impact/Earthquake/Knock Off/Double-Edge"))

# ---------------- Steven (Steel specialist, user 2026-12-13): sand (Tyranitar sets it; his Rock types get +50% Sp. Def).
# Blastoise (Water/Steel here) stays as the Fire answer (user): its Water STAB hits every Fire type, Blaziken included.
# Hard: Armaldo out (no defensive role; Cradily's Storm Drain covers the team's Water weakness). Radical: Scizor out (4x Fire).
T("TRAINER_JADE_CHAMP_STEVEN", "Hard",
  L("TYRANITAR", "Smooth Rock|Sand Stream|Careful|PB|Stealth Rock/Stone Edge/Crunch/Earthquake"),
  L("SKARMORY", "Rocky Helmet|Sturdy|Impish|D|Spikes/Brave Bird/Roost/Whirlwind"),
  L("CRADILY", "Leftovers|Storm Drain|Calm|SD|Recover/Toxic/Giga Drain/Rock Slide"),
  L("BLASTOISE", "Assault Vest|Dauntless Shield|Adamant|PB|Waterfall/Headlong Rush/Ice Spinner/Hard Press"),
  L("AGGRON", "Shuca Berry|Sturdy|Adamant|PB|Heavy Slam/Stone Edge/Earthquake/Ice Punch"),
  L("METAGROSS", "Life Orb|Clear Body|Jolly|P|Meteor Mash/Zen Headbutt/Bullet Punch/Earthquake"))
T("TRAINER_JADE_CHAMP_STEVEN", "Radical",
  L("TYRANITAR", "Smooth Rock|Sand Stream|Careful|PB|Stealth Rock/Stone Edge/Crunch/Earthquake"),
  L("SKARMORY", "Rocky Helmet|Sturdy|Impish|D|Spikes/Brave Bird/Roost/Whirlwind"),
  L("BLASTOISE", "Assault Vest|Dauntless Shield|Adamant|PB|Waterfall/Headlong Rush/Ice Spinner/Hard Press"),
  L("AGGRON", "Choice Band|Rock Head|Adamant|P|Head Smash/Heavy Slam/Earthquake/Ice Punch"),
  dict(L("REGISTEEL", "Chesto Berry|Clear Body|Careful|SD|Iron Defense/Amnesia/Body Press/Rest"), legend=1),
  L("METAGROSS", "Life Orb|Clear Body|Jolly|P|Agility/Meteor Mash/Zen Headbutt/Earthquake"))

# ---------------- Wallace: rain on Hard too (Pelipper leads; Swampert Dry Skin heals in it). Walrein out.
T("TRAINER_WALLACE", "Hard",
  L("PELIPPER", "Damp Rock|Drizzle|Bold|D|Hurricane/Surf/Roost/Knock Off"),
  L("TENTACRUEL", "Black Sludge|Clear Body|Calm|SD|Surf/Sludge Bomb/Toxic Spikes/Knock Off"),
  L("LUDICOLO", "Life Orb|Swift Swim|Modest|S|Fake Out/Hydro Pump/Giga Drain/Ice Beam"),
  L("GYARADOS", "Lum Berry|Intimidate|Jolly|P|Dragon Dance/Waterfall/Earthquake/Ice Fang"),
  L("SWAMPERT", "Leftovers|Dry Skin|Adamant|PB|Earthquake/Waterfall/Ice Punch/Yawn"),
  L("MILOTIC", "Leftovers|Marvel Scale|Bold|D|Surf/Recover/Ice Beam/Dragon Tail"))


LEADERS = ["ROXANNE", "BRAWLY", "WATTSON", "FLANNERY", "NORMAN", "WINONA", "TATE_AND_LIZA", "JUAN"]


def is_legend(gd, const: str) -> bool:
    return bool(LEGEND_FLAGS & set(gd.species_by_const[const].get("flags", [])))


def to_normal(m: dict, ace: bool) -> dict:
    m = copy.deepcopy(m)
    m["ivs"], m["evs"] = [20] * 6, None
    m["item"] = (m["item"] or "ITEM_SITRUS_BERRY") if ace else ""
    return m


def relevel(gd, mons: list, ace_lv: int, where: str, notes: list, legend_up: bool = True) -> list:
    """Puts the ace (the highest level, last on a tie) at ace_lv and shifts the others with it; a legendary in
    a Radical team sits at ace+1 when legend_up."""
    top = max(m["level"] for m in mons)
    ace_i = max(i for i, m in enumerate(mons) if m["level"] == top and not is_legend(gd, m["species"])) \
        if any(not is_legend(gd, m["species"]) and m["level"] == top for m in mons) else len(mons) - 1
    shift = ace_lv - mons[ace_i]["level"]
    out = []
    for i, m in enumerate(mons):
        m = copy.deepcopy(m)
        m["level"] = max(1, min(100, m["level"] + shift))
        if i != ace_i and m["level"] > ace_lv and not (legend_up and is_legend(gd, m["species"])):
            m["level"] = ace_lv
        if i != ace_i and m["level"] == ace_lv and not is_legend(gd, m["species"]):
            m["level"] = ace_lv - 1
        out.append(m)
    check_moves(gd, out, where, notes)
    return out


def check_moves(gd, mons, where, notes):
    for m in mons:
        sp = gd.species_by_const[m["species"]]
        how = gd.legal_moves(sp, m["level"])
        bad = [gd.moves[gd.move_by_const[c]["id"]]["name"] for c in m["moves"] if gd.move_by_const[c]["id"] not in how]
        if bad:
            notes.append(f"{where} {sp['name']} Lv{m['level']}: {', '.join(bad)}")


def champ_normal(m: dict) -> dict:
    """A champion's Normal set (G11-a): the Hard set with IVs 20, its item and EVs kept."""
    m = copy.deepcopy(m)
    m["ivs"] = [20] * 6
    return m


def hand_teams(gd, van, have, errors, notes):
    out = {}
    for tid, spec in HAND.items():
        tiers = {}
        for tier in ("Hard", "Radical"):
            if tier not in spec:          # Wallace's Radical: kept as it is in trainers.json
                tiers[tier] = copy.deepcopy(have[tid][tier]["mons"])
                continue
            rows = spec[tier]
            plain = [m for m in rows if not m.get("legend")]
            mons, k = [], 0
            for m in rows:
                if m.get("legend"):
                    lv = ACE[tier] + 1
                else:
                    lv = ACE[tier] + OFFS[6 - len(plain) + k]
                    k += 1
                mons.append(conv(gd, m, tier, lv, m.get("nickname", ""), f"{tid} [{tier}]", errors, notes))
            tiers[tier] = mons
        hard = tiers["Hard"]
        normal = []
        for i, m in enumerate(hard):
            nm = champ_normal(m)
            nm["level"] = ACE["Normal"] + OFFS[6 - len(hard) + i]
            normal.append(nm)
        check_moves(gd, normal, f"{tid} [Normal]", notes)
        tiers["Normal"] = normal
        out[tid] = {t: {"items": van[tid]["items"], "double": van[tid]["double"], "mons": tiers[t]}
                    for t in ("Normal", "Hard", "Radical")}
    return out


def derived(gd, van, have, errors, notes):
    out = {}

    def team(tid, tier):
        return copy.deepcopy(have[tid][tier]["mons"])

    def put(tid, tier, mons):
        out.setdefault(tid, {})[tier] = {"items": van[tid]["items"], "double": van[tid]["double"], "mons": mons}

    # The Elite Four as champion: their Hard/Radical teams; Normal = the Hard team at IVs 20 (G11-a). A defensive or
    # setup lead on Hard for Glacia (Alolan Ninetales, Aurora Veil in snow) and Phoebe (Sableye).
    lead = {"GLACIA": "SPECIES_NINETALES_ALOLA", "PHOEBE": "SPECIES_SABLEYE"}
    for who in ("SIDNEY", "PHOEBE", "GLACIA", "DRAKE"):
        src, dst = f"TRAINER_{who}", f"TRAINER_JADE_CHAMP_{who}"
        hard = team(src, "Hard")
        if who in lead:
            hard.sort(key=lambda m: m["species"] != lead[who])
        put(dst, "Hard", relevel(gd, hard, ACE["Hard"], f"{who} champion [Hard]", notes))
        put(dst, "Radical", relevel(gd, team(src, "Radical"), ACE["Radical"], f"{who} champion [Radical]", notes))
        normal = [champ_normal(m) for m in out[dst]["Hard"]["mons"]]
        put(dst, "Normal", relevel(gd, normal, ACE["Normal"], f"{who} champion [Normal]", notes))
    # Gym leaders standing in for the Elite Four.
    for who in LEADERS:
        dst = f"TRAINER_JADE_E4_{who}"
        pool = []          # the leader's other Pokemon, to replace a legendary
        for st in (2, 3, 4, 5):
            for tier in ("Hard", "Radical", "Normal"):
                for m in have.get(f"TRAINER_{who}_{st}", {}).get(tier, {}).get("mons", []):
                    if not is_legend(gd, m["species"]):
                        pool.append((tier, m))
        for tier, src in (("Normal", f"TRAINER_{who}_4"), ("Hard", f"TRAINER_{who}_2"), ("Radical", f"TRAINER_{who}_2")):
            mons = team(src, tier)
            for i, m in enumerate(mons):
                if is_legend(gd, m["species"]):
                    names = {x["species"] for x in mons}
                    alt = next((copy.deepcopy(p) for t, p in pool if p["species"] not in names
                                and (t == tier or tier == "Normal")), None)
                    if not alt:
                        errors.append(f"{dst} [{tier}]: no replacement for {m['species']}")
                        continue
                    alt["level"] = m["level"] - 2   # a legendary sits at ace+1; its stand-in goes below the ace
                    mons[i] = alt if tier != "Normal" else to_normal(alt, False)
            if tier == "Normal":   # an Elite Four first fight: only the ace holds an item
                top = max(range(len(mons)), key=lambda i: (mons[i]["level"], i))
                mons = [to_normal(m, i == top) for i, m in enumerate(mons)]
            put(dst, tier, relevel(gd, mons, E4_ACE[tier], f"{who} as Elite Four [{tier}]", notes, legend_up=False))
    return out


def main():
    gd = J.GameData()
    van = vanilla_blocks()
    have = json.loads(TEAMS.read_text(encoding="utf-8"))["teams"]
    errors, notes = [], []
    teams = hand_teams(gd, van, have, errors, notes)
    teams.update(derived(gd, van, have, errors, notes))
    for tid, tiers in teams.items():
        for tier, t in tiers.items():
            names = [m.get("species") for m in t["mons"]]
            if len(set(names)) != len(names):
                errors.append(f"{tid} [{tier}]: repeated species {names}")
            if not 1 <= len(names) <= 6:
                errors.append(f"{tid} [{tier}]: {len(names)} Pokemon")
            for m in t["mons"]:
                if m["species"] in ("SPECIES_KYOGRE", "SPECIES_GROUDON", "SPECIES_RAYQUAZA"):
                    errors.append(f"{tid} [{tier}]: {m['species']}")
    print(f"{sum(len(t) for t in teams.values())} teams for {len(teams)} trainers")
    if "--list" in sys.argv or True:
        for tid, tiers in teams.items():
            for tier in ("Normal", "Hard", "Radical"):
                t = tiers[tier]
                print(f"  {tid[8:]:24} {tier:8} " + ", ".join(
                    f"{m['species'][8:].title()} {m['level']}" + (f" @{m['item'][5:].title()}" if m["item"] else "")
                    for m in t["mons"]))
    for e in errors:
        print("ERROR", e)
    print(f"\nMoves the Pokemon can't learn at that level ({len(notes)}):")
    for n in notes:
        print("  " + n)
    if "--write" in sys.argv:
        if errors:
            sys.exit("not written: fix the errors first")
        import teams as page
        d = json.loads(TEAMS.read_text(encoding="utf-8"))
        champs = set(HAND) | {f"TRAINER_JADE_CHAMP_{w}" for w in ("SIDNEY", "PHOEBE", "GLACIA", "DRAKE")}
        if "--champions" in sys.argv:
            teams = {t: v for t, v in teams.items() if t in champs}
        skipped = [t for t in teams if t in d["teams"] and "--force" not in sys.argv and "--champions" not in sys.argv]
        for tid, tiers in teams.items():
            if tid not in skipped:
                d["teams"][tid] = tiers
        tmp = TEAMS.with_suffix(".tmp")
        tmp.write_text(page.dump_edits(d), encoding="utf-8", newline="\n")
        os.replace(tmp, TEAMS)
        print(f"\nwrote {TEAMS}" + (f"; skipped (already there): {skipped}" if skipped else ""))


if __name__ == "__main__":
    main()

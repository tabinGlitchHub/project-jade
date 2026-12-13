"""Scratch draft of the champion roster rework (user notes 2026-12-11/13). Validates only; writes nothing."""
import sys
sys.path.insert(0, "jade/tools")
import jade as J  # noqa: E402
from team_draft_champions import L  # noqa: E402
from team_draft_story import conv  # noqa: E402

LV = {"Hard": [61, 62, 62, 63, 63, 64], "Radical": [61, 62, 62, 63, 63, 64]}
MONO = {"WALLACE", "SIDNEY", "PHOEBE", "GLACIA", "DRAKE", "STEVEN"}

# (team, tier): list of (set, level or None); level None = position level; legend = 65
D = {}
def T(who, tier, *mons):
    D[(who, tier)] = mons

# ---------------- Red: HGSS team (Espeon back in for Lapras). Radical: Mewtwo (Pokemon Origins) for Espeon.
T("RED", "Hard",
  L("SNORLAX", "Chesto Berry|Thick Fat|Careful|D|Curse/Body Slam/Earthquake/Rest"),
  L("ESPEON", "Leftovers|Magic Bounce|Timid|S|Psychic/Dazzling Gleam/Calm Mind/Morning Sun"),
  L("VENUSAUR", "Toxic Orb|Poison Heal|Calm|SD|Giga Drain/Sludge Bomb/Leech Seed/Protect"),
  L("CHARIZARD", "Life Orb|Tough Claws|Jolly|P|Flare Blitz/Dragon Claw/Earthquake/Dragon Dance"),
  L("BLASTOISE", "Sitrus Berry|Dauntless Shield|Modest|SB|Hydro Pump/Ice Beam/Flash Cannon/Rapid Spin"),
  L("PIKACHU", "Light Ball|Static|Timid|S|Thunderbolt/Surf/Grass Knot/Volt Tackle"))
T("RED", "Radical",
  L("SNORLAX", "Chesto Berry|Thick Fat|Careful|D|Curse/Body Slam/Heavy Slam/Rest"),
  L("VENUSAUR", "Toxic Orb|Poison Heal|Calm|SD|Giga Drain/Sludge Bomb/Leech Seed/Sleep Powder"),
  L("CHARIZARD", "Lum Berry|Tough Claws|Jolly|P|Dragon Dance/Flare Blitz/Dragon Claw/Earthquake"),
  L("BLASTOISE", "White Herb|Dauntless Shield|Modest|SB|Shell Smash/Hydro Pump/Ice Beam/Aura Sphere"),
  dict(L("MEWTWO", "Life Orb|Unnerve|Timid|S|Psychic/Ice Beam/Flamethrower/Calm Mind"), legend=1),
  L("PIKACHU", "Light Ball|Lightning Rod|Timid|S|Thunderbolt/Surf/Grass Knot/Volt Tackle"))

# ---------------- Leaf: sun. Arcanine out for Hitmonlee (FRLG Fighting Dojo gift). Radical: Moltres (Drought) sets sun.
T("LEAF", "Hard",
  L("NINETALES", "Heat Rock|Drought|Timid|S|Flamethrower/Solar Beam/Nasty Plot/Will-O-Wisp"),
  L("EEVEE", "Eviolite|Adaptability|Jolly|P|Last Resort/Double-Edge/Quick Attack/Swift"),
  L("CLEFABLE", "Leftovers|Magic Guard|Calm|SD|Moonblast/Flamethrower/Moonlight/Calm Mind"),
  L("HITMONLEE", "Life Orb|Reckless|Jolly|P|High Jump Kick/Blaze Kick/Rock Slide/Mach Punch"),
  L("BLASTOISE", "Leftovers|Dauntless Shield|Bold|D|Flash Cannon/Ice Beam/Rapid Spin/Protect"),
  L("VENUSAUR", "Life Orb|Chlorophyll|Modest|S|Growth/Solar Beam/Sludge Bomb/Sleep Powder"))
T("LEAF", "Radical",
  dict(L("MOLTRES", "Heat Rock|Drought|Timid|S|Flamethrower/Hurricane/Solar Beam/Roost"), legend=1),
  L("EEVEE", "Eviolite|Adaptability|Jolly|P|Last Resort/Double-Edge/Quick Attack/Swift"),
  L("CLEFABLE", "Life Orb|Magic Guard|Modest|SB|Moonblast/Flamethrower/Thunderbolt/Calm Mind"),
  L("HITMONLEE", "White Herb|Unburden|Jolly|P|Close Combat/Blaze Kick/Rock Slide/Mach Punch"),
  L("BLASTOISE", "White Herb|Dauntless Shield|Modest|SB|Shell Smash/Flash Cannon/Ice Beam/Aura Sphere"),
  L("VENUSAUR", "Life Orb|Chlorophyll|Modest|S|Growth/Solar Beam/Sludge Bomb/Sleep Powder"))

# ---------------- Blue: HGSS team kept (no overlap in this build: Gyarados is Water/Dragon). Radical: Raikou for Exeggutor.
T("BLUE", "Hard",
  L("EXEGGUTOR", "Sitrus Berry|Harvest|Quiet|SB|Giga Drain/Psychic/Sleep Powder/Leech Seed"),
  L("RHYDON", "Eviolite|Lightning Rod|Adamant|PB|Earthquake/Stone Edge/Megahorn/Swords Dance"),
  L("MACHAMP", "Assault Vest|No Guard|Adamant|PB|Dynamic Punch/Stone Edge/Knock Off/Bullet Punch"),
  L("GYARADOS", "Lum Berry|Intimidate|Jolly|P|Dragon Dance/Waterfall/Earthquake/Ice Fang"),
  L("PIDGEOT", "Life Orb|Gale Wings|Jolly|P|Brave Bird/Double-Edge/U-turn/Roost"),
  L("ARCANINE", "Leftovers|Intimidate|Adamant|P|Flare Blitz/Extreme Speed/Wild Charge/Morning Sun"))
T("BLUE", "Radical",
  dict(L("RAIKOU", "Leftovers|Electric Surge|Timid|S|Calm Mind/Thunderbolt/Extrasensory/Substitute"), legend=1),
  L("RHYDON", "Eviolite|Lightning Rod|Adamant|PB|Earthquake/Stone Edge/Megahorn/Swords Dance"),
  L("MACHAMP", "Choice Band|No Guard|Adamant|PB|Dynamic Punch/Stone Edge/Knock Off/Bullet Punch"),
  L("GYARADOS", "Lum Berry|Moxie|Jolly|P|Dragon Dance/Waterfall/Earthquake/Ice Fang"),
  L("PIDGEOT", "Choice Band|Gale Wings|Jolly|P|Brave Bird/Double-Edge/U-turn/Quick Attack"),
  L("ARCANINE", "Choice Band|Intimidate|Adamant|P|Flare Blitz/Extreme Speed/Wild Charge/Close Combat"))

# ---------------- Vito: Swellow (overlaps Dodrio) and Medicham (overlaps Alakazam) out; the Winstrate family's
# Camerupt and Azumarill (Vivi's Numel and Marill, Route 111) in.
T("VITO", "Hard",
  L("ELECTRODE", "Light Clay|Aftermath|Timid|S|Thunderbolt/Reflect/Light Screen/Explosion"),
  L("DODRIO", "Choice Band|Early Bird|Jolly|P|Brave Bird/Double-Edge/Quick Attack/Pursuit"),
  L("SHIFTRY", "Life Orb|Wind Rider|Modest|S|Nasty Plot/Leaf Storm/Dark Pulse/Extrasensory"),
  L("CAMERUPT", "Sitrus Berry|Solid Rock|Modest|SB|Earth Power/Flamethrower/Yawn/Ancient Power"),
  L("AZUMARILL", "Choice Band|Huge Power|Adamant|PB|Aqua Jet/Play Rough/Waterfall/Superpower"),
  L("ALAKAZAM", "Focus Sash|Magic Guard|Timid|S|Psychic/Shadow Ball/Dazzling Gleam/Encore"))
T("VITO", "Radical",
  L("ELECTRODE", "Light Clay|Aftermath|Timid|S|Taunt/Reflect/Light Screen/Thunderbolt"),
  L("DODRIO", "Choice Scarf|Early Bird|Jolly|P|Brave Bird/Double-Edge/Quick Attack/Pursuit"),
  L("SHIFTRY", "Focus Sash|Wind Rider|Modest|S|Tailwind/Leaf Storm/Dark Pulse/Explosion"),
  L("CAMERUPT", "Choice Specs|Solid Rock|Modest|SB|Eruption/Earth Power/Fire Blast/Ancient Power"),
  L("AZUMARILL", "Sitrus Berry|Huge Power|Adamant|PB|Belly Drum/Aqua Jet/Play Rough/Waterfall"),
  L("ALAKAZAM", "Life Orb|Magic Guard|Timid|S|Calm Mind/Psychic/Shadow Ball/Dazzling Gleam"))

# ---------------- Wally: Flygon (Dragon with Altaria) and Gallade (Psychic with Gardevoir) out; Magnezone (his
# Emerald Magneton) and Whiscash in.
T("WALLY", "Hard",
  L("ALTARIA", "Leftovers|Natural Cure|Calm|SD|Dragon Pulse/Moonblast/Roost/Cotton Guard"),
  L("DELCATTY", "Silk Scarf|Normalize|Jolly|P|Fake Out/Double-Edge/Sucker Punch/Wish"),
  L("ROSERADE", "Black Sludge|Natural Cure|Timid|S|Giga Drain/Sludge Bomb/Spikes/Synthesis"),
  L("WHISCASH", "Lum Berry|Oblivious|Adamant|PB|Dragon Dance/Earthquake/Waterfall/Rock Slide"),
  L("MAGNEZONE", "Assault Vest|Analytic|Modest|SB|Thunderbolt/Flash Cannon/Tri Attack/Hidden Power"),
  L("GARDEVOIR", "Twisted Spoon|Trace|Timid|S|Psychic/Moonblast/Calm Mind/Shadow Ball"))
T("WALLY", "Radical",
  L("ALTARIA", "Lum Berry|Cloud Nine|Adamant|P|Dragon Dance/Dragon Claw/Earthquake/Roost"),
  L("ROSERADE", "Life Orb|Technician|Timid|S|Leaf Storm/Sludge Bomb/Mega Drain/Spikes"),
  L("DELCATTY", "Silk Scarf|Normalize|Jolly|P|Fake Out/Double-Edge/Sucker Punch/Wish"),
  L("WHISCASH", "Lum Berry|Oblivious|Adamant|PB|Dragon Dance/Earthquake/Waterfall/Rock Slide"),
  L("MAGNEZONE", "Choice Scarf|Analytic|Timid|S|Thunderbolt/Flash Cannon/Tri Attack/Hidden Power"),
  L("GARDEVOIR", "Choice Specs|Trace|Timid|S|Psychic/Moonblast/Shadow Ball/Mystical Fire"))

# ---------------- Lisia: Altaria and shiny Galarian Rapidash (Masters) kept; four Fairies cut to one type each:
# Milotic (her uncle Wallace's), Pikachu Pop Star (ORAS Cosplay Pikachu), Bellossom, Glaceon.
T("LISIA", "Hard",
  L("MILOTIC", "Leftovers|Marvel Scale|Bold|D|Surf/Ice Beam/Recover/Haze"),
  L("PIKACHU_POP_STAR", "Light Ball|Lightning Rod|Timid|S|Thunderbolt/Draining Kiss/Surf/Thunder Wave"),
  L("BELLOSSOM", "Leftovers|Healer|Bold|SD|Strength Sap/Giga Drain/Moonblast/Sleep Powder"),
  L("GLACEON", "Choice Specs|Ice Body|Modest|S|Ice Beam/Shadow Ball/Water Pulse/Hidden Power"),
  dict(L("RAPIDASH_GALAR", "Lum Berry|Pastel Veil|Jolly|P|Play Rough/Psycho Cut/Megahorn/Swords Dance"), shiny=True),
  L("ALTARIA", "Sitrus Berry|Natural Cure|Calm|SD|Dragon Pulse/Moonblast/Roost/Cotton Guard"))
T("LISIA", "Radical",
  L("BELLOSSOM", "Focus Sash|Healer|Timid|S|Sleep Powder/Stun Spore/Leaf Storm/Moonblast"),
  L("MILOTIC", "Leftovers|Competitive|Modest|SB|Hydro Pump/Ice Beam/Dragon Pulse/Recover"),
  L("PIKACHU_POP_STAR", "Light Ball|Lightning Rod|Timid|S|Calm Mind/Thunderbolt/Draining Kiss/Surf"),
  L("GLACEON", "Choice Specs|Ice Body|Modest|S|Blizzard/Ice Beam/Shadow Ball/Water Pulse"),
  dict(L("RAPIDASH_GALAR", "Choice Scarf|Pastel Veil|Jolly|P|Play Rough/Psycho Cut/Megahorn/Iron Tail"), shiny=True),
  L("ALTARIA", "Lum Berry|Natural Cure|Adamant|P|Dragon Dance/Dragon Claw/Earthquake/Roost"))

# ---------------- Scott: the user's six, unchanged except Articuno: Snow Cloak, so snow stays Glacia's.
T("SCOTT", "Hard",
  L("UMBREON", "Leftovers|Synchronize|Calm|SD|Foul Play/Moonlight/Toxic/Protect"),
  L("SEVIPER", "Life Orb|Toxic Chain|Hasty|P|Gunk Shot/Flamethrower/Earthquake/Sucker Punch"),
  L("ARTICUNO", "Leftovers|Snow Cloak|Timid|S|Ice Beam/Hurricane/Freeze-Dry/Roost"),
  L("REGISTEEL", "Chesto Berry|Clear Body|Impish|D|Iron Defense/Body Press/Iron Head/Rest"),
  L("SWAMPERT", "Assault Vest|Moxie|Adamant|PB|Waterfall/Earthquake/Ice Punch/Rock Slide"),
  L("SLAKING", "Silk Scarf|Truant|Adamant|P|Giga Impact/Earthquake/Knock Off/Double-Edge"))
T("SCOTT", "Radical",
  L("UMBREON", "Leftovers|Synchronize|Calm|SD|Foul Play/Wish/Protect/Toxic"),
  L("SEVIPER", "Focus Sash|Toxic Chain|Hasty|P|Gunk Shot/Flamethrower/Earthquake/Glare"),
  L("ARTICUNO", "Heavy-Duty Boots|Snow Cloak|Timid|S|Ice Beam/Freeze-Dry/Hurricane/Roost"),
  L("REGISTEEL", "Chesto Berry|Clear Body|Careful|SD|Curse/Rest/Iron Head/Body Press"),
  L("SWAMPERT", "Life Orb|Moxie|Adamant|PB|Waterfall/Earthquake/Ice Punch/Stone Edge"),
  L("SLAKING", "Choice Band|Truant|Adamant|P|Giga Impact/Earthquake/Knock Off/Double-Edge"))

# ---------------- Steven (Steel specialist, user 2026-12-13): sand (Tyranitar sets it; his Rock types get +50% Sp. Def).
# Blastoise (Water/Steel here) stays as the Fire answer (user): its Water STAB hits every Fire type, Blaziken included.
# Hard: Armaldo out (no defensive role; Cradily's Storm Drain covers the team's Water weakness). Radical: Scizor out (4x Fire).
T("STEVEN", "Hard",
  L("TYRANITAR", "Smooth Rock|Sand Stream|Careful|PB|Stealth Rock/Stone Edge/Crunch/Earthquake"),
  L("SKARMORY", "Rocky Helmet|Sturdy|Impish|D|Spikes/Brave Bird/Roost/Whirlwind"),
  L("CRADILY", "Leftovers|Storm Drain|Calm|SD|Recover/Toxic/Giga Drain/Rock Slide"),
  L("BLASTOISE", "Assault Vest|Dauntless Shield|Adamant|PB|Waterfall/Headlong Rush/Ice Spinner/Hard Press"),
  L("AGGRON", "Shuca Berry|Sturdy|Adamant|PB|Heavy Slam/Stone Edge/Earthquake/Ice Punch"),
  L("METAGROSS", "Life Orb|Clear Body|Jolly|P|Meteor Mash/Zen Headbutt/Bullet Punch/Earthquake"))
T("STEVEN", "Radical",
  L("TYRANITAR", "Smooth Rock|Sand Stream|Careful|PB|Stealth Rock/Stone Edge/Crunch/Earthquake"),
  L("SKARMORY", "Rocky Helmet|Sturdy|Impish|D|Spikes/Brave Bird/Roost/Whirlwind"),
  L("BLASTOISE", "Assault Vest|Dauntless Shield|Adamant|PB|Waterfall/Headlong Rush/Ice Spinner/Hard Press"),
  L("AGGRON", "Choice Band|Rock Head|Adamant|P|Head Smash/Heavy Slam/Earthquake/Ice Punch"),
  dict(L("REGISTEEL", "Chesto Berry|Clear Body|Careful|SD|Iron Defense/Amnesia/Body Press/Rest"), legend=1),
  L("METAGROSS", "Life Orb|Clear Body|Jolly|P|Agility/Meteor Mash/Zen Headbutt/Earthquake"))

# ---------------- Wallace: rain on Hard too (Pelipper leads; Swampert Dry Skin heals in it). Walrein out.
T("WALLACE", "Hard",
  L("PELIPPER", "Damp Rock|Drizzle|Bold|D|Hurricane/Surf/Roost/Knock Off"),
  L("TENTACRUEL", "Black Sludge|Clear Body|Calm|SD|Surf/Sludge Bomb/Toxic Spikes/Knock Off"),
  L("LUDICOLO", "Life Orb|Swift Swim|Modest|S|Fake Out/Hydro Pump/Giga Drain/Ice Beam"),
  L("GYARADOS", "Lum Berry|Intimidate|Jolly|P|Dragon Dance/Waterfall/Earthquake/Ice Fang"),
  L("SWAMPERT", "Leftovers|Dry Skin|Adamant|PB|Earthquake/Waterfall/Ice Punch/Yawn"),
  L("MILOTIC", "Leftovers|Marvel Scale|Bold|D|Surf/Recover/Ice Beam/Dragon Tail"))

def types(gd, const):
    return set(gd.species_by_const[const]["types"])

def main():
    gd = J.GameData()
    errors, notes = [], []
    for (who, tier), mons in D.items():
        out = []
        for i, m in enumerate(mons):
            lv = 65 if m.get("legend") else LV[tier][i]
            out.append(conv(gd, m, tier, lv, "", f"{who} [{tier}]", errors, notes))
        seen = {}
        for m in out:
            if not m:
                continue
            for t in types(gd, m["species"]):
                seen.setdefault(t, []).append(m["species"][8:])
        over = {t[5:]: v for t, v in seen.items() if len(v) > 1}
        tag = "" if not over else ("  (specialist)" if who in MONO else "  OVERLAP")
        print(f"{who:8} {tier:8} " + ", ".join(m["species"][8:] for m in out if m) + (f"  {over}{tag}" if over else ""))
    for e in errors:
        print("ERROR", e)
    print(f"illegal moves ({len(notes)}):")
    for n in notes:
        print("  ", n)

main()

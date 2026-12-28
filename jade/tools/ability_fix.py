"""Trainer Pokémon whose ability their species no longer has get the legal ability that fits their set best.

An abilities edit (the `abilities` key of jade/input/movepools.json, `jade.py movepools apply`) can strand
trainer sets: a team that names an ability the species lost would be refused by the game. Rule (user,
2026-12-24): those teams are updated automatically, with a fitting ability or, where the set was built
around the old ability, a team change.

Runs from `jade.py build` (after the dump, so the species' abilities are the built ones; when it changes a
team the build runs make again) and from `jade.py trainers apply`. It fixes every place a trainer team lives:

  * jade/input/trainers.json, the trainers page's teams (rewritten in place; an open page must be reloaded),
  * the other blocks of src/data/trainers.party (the `Ability:` line, and the held item of a team change).

How it picks: every legal ability gets a score for this set, from a base value (how good the ability is on its
own) plus what the set does with it: contact, punching, biting, slicing, pulse, multi-hit, low-power, recoil
and secondary-effect moves, STAB, the held item, set-up and self-lowering moves, the physical/special lean,
the team's weather, and in a double battle the partners' spread moves. The best score wins; a tie keeps the
earlier slot.

Team changes it makes by itself: a Flame/Toxic Orb holder whose new ability doesn't use the status gets
Leftovers. Everything else that leans on the old ability (the old one scores 1.5 or more above the best legal
one: a weather team, an immunity a partner's spread move needed, Rest without the cure ability...) is listed
as `review:` in the output and in jade/reports/ability_fixes.md, for a person (or Claude) to rework the team.
"""
from __future__ import annotations

import datetime
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade as J  # noqa: E402

ROOT = J.ROOT
TEAMS = ROOT / "jade" / "input" / "trainers.json"
PARTY = ROOT / "src" / "data" / "trainers.party"
REPORT = ROOT / "jade" / "reports" / "ability_fixes.md"
MOVES_INFO = ROOT / "src" / "data" / "moves_info.h"

REVIEW_DROP = 1.5

# ------------------------------------------------------------------ tables
# How good an ability is on its own (unlisted: 1.0). Context rules below add to this.
BASE = {
    "HUGE_POWER": 1.0, "PURE_POWER": 1.0, "PARENTAL_BOND": 4.0, "WONDER_GUARD": 3.0, "SPEED_BOOST": 3.5,
    "REGENERATOR": 3.0, "INTIMIDATE": 3.0, "MULTISCALE": 3.0, "MAGIC_BOUNCE": 3.0, "PROTEAN": 3.0,
    "BEAST_BOOST": 3.0, "FUR_COAT": 3.0, "SHADOW_TAG": 3.0, "MOXIE": 2.2, "LEVITATE": 2.5, "FAIRY_AURA": 2.5,
    "DAUNTLESS_SHIELD": 2.5, "THICK_FAT": 2.2, "TINTED_LENS": 2.2, "UNAWARE": 2.0, "NATURAL_CURE": 2.0,
    "FILTER": 2.0, "SOLID_ROCK": 2.0, "FLUFFY": 2.0, "DOWNLOAD": 2.0, "ARENA_TRAP": 2.0, "MOODY": 2.0,
    "IMPOSTER": 2.0, "ELECTRIC_SURGE": 2.0, "MISTY_SURGE": 2.0, "EARTH_EATER": 1.4, "TOXIC_CHAIN": 2.0,
    "COSMIC_REVERSION": 2.0, "STURDY": 1.8, "LIGHTNING_ROD": 1.8, "STORM_DRAIN": 1.8, "VOLT_ABSORB": 1.8,
    "WATER_ABSORB": 1.8, "FLASH_FIRE": 1.8, "SAP_SIPPER": 1.8, "MOTOR_DRIVE": 1.7, "ROUGH_SKIN": 1.6,
    "STATIC": 1.5, "FLAME_BODY": 1.5, "EFFECT_SPORE": 1.5, "CURSED_BODY": 1.4, "POISON_POINT": 1.3,
    "GOOEY": 1.3, "COTTON_DOWN": 1.2, "TANGLING_HAIR": 1.2, "MAGIC_GUARD": 2.0, "MOLD_BREAKER": 1.5,
    "TRACE": 1.5, "ILLUSION": 1.5, "NEUTRALIZING_GAS": 1.5, "MINDS_EYE": 1.5, "WONDER_SKIN": 1.5,
    "ANALYTIC": 1.4, "QUICK_DRAW": 1.5, "ARMOR_TAIL": 1.5, "WIND_RIDER": 1.5, "MEGA_SOL": 1.5,
    "PROTOSYNTHESIS": 1.2, "EELEVATE": 1.5, "CLEAR_BODY": 1.3, "WHITE_SMOKE": 1.3, "INFILTRATOR": 1.3,
    "IMMUNITY": 1.2, "WATER_VEIL": 1.0, "SCRAPPY": 1.2, "JUSTIFIED": 1.2, "SHIELD_DUST": 1.1,
    "INNER_FOCUS": 1.0, "INSOMNIA": 1.0, "VITAL_SPIRIT": 1.0, "LIMBER": 1.0, "OVERCOAT": 1.0, "PRESSURE": 1.1,
    "BATTLE_ARMOR": 1.0, "SHELL_ARMOR": 1.0, "INNARDS_OUT": 1.0, "AFTERMATH": 1.0, "PASTEL_VEIL": 1.0,
    "WATER_COMPACTION": 1.0, "MAGNET_PULL": 1.0, "DEFIANT": 1.5, "COMPETITIVE": 1.5, "BERSERK": 1.3,
    "SUPER_LUCK": 0.8, "SNIPER": 0.8, "UNNERVE": 0.8, "STEADFAST": 0.8, "ANGER_POINT": 0.8, "WEAK_ARMOR": 0.8,
    "STICKY_HOLD": 0.8, "SUCTION_CUPS": 0.8, "MAGMA_ARMOR": 0.8, "HYPER_CUTTER": 0.8, "COLOR_CHANGE": 0.8,
    "SYNCHRONIZE": 0.8, "LIQUID_OOZE": 0.8, "STENCH": 0.8, "ROCK_HEAD": 0.8, "OWN_TEMPO": 0.6,
    "PICKPOCKET": 0.6, "RIVALRY": 0.6, "CUTE_CHARM": 0.6, "RATTLED": 0.6, "STALWART": 0.6, "DAMP": 0.6,
    "EARLY_BIRD": 0.6, "KEEN_EYE": 0.5, "OBLIVIOUS": 0.5, "FRISK": 0.6, "HEALER": 0.5, "PERISH_BODY": 0.5,
    "COSTAR": 0.5, "SCREEN_CLEANER": 0.5, "HEAVY_METAL": 0.5, "ANTICIPATION": 0.4, "FOREWARN": 0.4,
    "TANGLED_FEET": 0.4, "LIGHT_METAL": 0.3, "PLUS": 0.3, "MINUS": 0.3, "TELEPATHY": 0.3, "FRIEND_GUARD": 0.3,
    "POWER_OF_ALCHEMY": 0.3, "SYMBIOSIS": 0.3, "CURIOUS_MEDICINE": 0.3, "RUN_AWAY": 0.2, "PICKUP": 0.2,
    "ILLUMINATE": 0.2, "HONEY_GATHER": 0.0, "BALL_FETCH": 0.0, "NORMALIZE": -1.0, "KLUTZ": -1.0,
    "DEFEATIST": -2.0, "STALL": -2.0, "TRUANT": -5.0, "SLOW_START": -5.0,
    "PRIMORDIAL_SEA": 4.0, "DESOLATE_LAND": 4.0, "DELTA_STREAM": 4.0,
    # Context-only (their value comes from the rules)
    "TOUGH_CLAWS": 0.5, "IRON_FIST": 0.3, "STRONG_JAW": 0.3, "SHARPNESS": 0.3, "MEGA_LAUNCHER": 0.3,
    "TECHNICIAN": 0.3, "SKILL_LINK": 0.0, "RECKLESS": 0.2, "SHEER_FORCE": 0.5, "SERENE_GRACE": 0.3,
    "ADAPTABILITY": 0.5, "HUSTLE": 0.0, "GUTS": 0.5, "TOXIC_BOOST": 0.2, "FLARE_BOOST": 0.2,
    "POISON_HEAL": 0.5, "QUICK_FEET": 0.6, "MARVEL_SCALE": 0.8, "UNBURDEN": 0.5, "GLUTTONY": 0.4,
    "HARVEST": 0.4, "CUD_CHEW": 0.4, "SIMPLE": 1.0, "CONTRARY": 0.8, "PRANKSTER": 1.0, "NO_GUARD": 1.0,
    "COMPOUND_EYES": 0.8, "SHED_SKIN": 1.3, "HYDRATION": 0.5, "BLAZE": 1.0, "TORRENT": 1.0, "OVERGROW": 1.0,
    "SWARM": 1.0, "MERCILESS": 0.8, "CORROSION": 0.6, "POISON_TOUCH": 1.0, "GALE_WINGS": 0.5,
    "SURGE_SURFER": 0.4, "WATER_BUBBLE": 1.5, "STEELY_SPIRIT": 0.5, "TRANSISTOR": 0.5,
    "AERILATE": 0.5, "PIXILATE": 0.5, "REFRIGERATE": 0.5, "GALVANIZE": 0.5, "DRAGONIZE": 0.5,
    "AIR_LOCK": 1.0, "CLOUD_NINE": 1.0, "FORECAST": 0.5,
    # Weather users: little on their own, their value is the team's weather (WEATHER_USER).
    **{k: 0.3 for k in ("SWIFT_SWIM", "RAIN_DISH", "HYDRATION", "CHLOROPHYLL", "SOLAR_POWER", "LEAF_GUARD",
                        "SAND_RUSH", "SAND_FORCE", "SAND_VEIL", "SLUSH_RUSH", "ICE_BODY", "SNOW_CLOAK")},
    "DRY_SKIN": 1.2,
}

WEATHER_SETTER = {"DRIZZLE": "rain", "DROUGHT": "sun", "SAND_STREAM": "sand", "SNOW_WARNING": "snow",
                  "PRIMORDIAL_SEA": "rain", "DESOLATE_LAND": "sun"}
WEATHER_MOVE = {"RAIN_DANCE": "rain", "SUNNY_DAY": "sun", "SANDSTORM": "sand", "HAIL": "snow", "SNOWSCAPE": "snow"}
WEATHER_USER = {  # ability -> (weather, value in that weather)
    "SWIFT_SWIM": ("rain", 3.5), "RAIN_DISH": ("rain", 2.0), "DRY_SKIN": ("rain", 2.5), "HYDRATION": ("rain", 2.0),
    "CHLOROPHYLL": ("sun", 3.5), "SOLAR_POWER": ("sun", 3.0), "LEAF_GUARD": ("sun", 1.5),
    "PROTOSYNTHESIS": ("sun", 2.5), "HARVEST": ("sun", 2.0),
    "SAND_RUSH": ("sand", 3.5), "SAND_FORCE": ("sand", 2.5), "SAND_VEIL": ("sand", 1.0),
    "SLUSH_RUSH": ("snow", 3.5), "ICE_BODY": ("snow", 2.0), "SNOW_CLOAK": ("snow", 1.0),
}
WEATHER_ABUSE_MOVE = {"rain": {"THUNDER", "HURRICANE", "WEATHER_BALL"},
                      "sun": {"SOLAR_BEAM", "SOLAR_BLADE", "WEATHER_BALL", "GROWTH", "MORNING_SUN", "SYNTHESIS", "MOONLIGHT"},
                      "sand": {"SHORE_UP", "WEATHER_BALL"}, "snow": {"BLIZZARD", "AURORA_VEIL", "WEATHER_BALL"}}
WEATHER_TYPE = {"rain": "TYPE_WATER", "sun": "TYPE_FIRE", "snow": "TYPE_ICE", "sand": "TYPE_ROCK"}
WEATHER_FOE_TYPE = {"rain": "TYPE_FIRE", "sun": "TYPE_WATER"}
WEATHER_IMMUNE = {"sand": {"TYPE_ROCK", "TYPE_GROUND", "TYPE_STEEL"}, "snow": {"TYPE_ICE"}}

SETUP = {"SWORDS_DANCE", "DRAGON_DANCE", "BULK_UP", "CALM_MIND", "NASTY_PLOT", "AGILITY", "ROCK_POLISH",
         "CURSE", "IRON_DEFENSE", "COTTON_GUARD", "QUIVER_DANCE", "SHELL_SMASH", "GROWTH", "AMNESIA",
         "ACID_ARMOR", "BARRIER", "COSMIC_POWER", "DEFENSE_CURL", "HOWL", "MEDITATE", "SHARPEN", "WORK_UP",
         "COIL", "HONE_CLAWS", "SHIFT_GEAR", "TAIL_GLOW", "GEOMANCY", "MINIMIZE", "DOUBLE_TEAM", "STOCKPILE",
         "CHARGE", "AUTOTOMIZE"}
SELF_DROP = {"OVERHEAT", "LEAF_STORM", "DRACO_METEOR", "PSYCHO_BOOST", "SUPERPOWER", "CLOSE_COMBAT",
             "V_CREATE", "HAMMER_ARM", "ICE_HAMMER", "FLEUR_CANNON", "MAKE_IT_RAIN", "ARMOR_CANNON",
             "HEADLONG_RUSH", "DRAGON_ASCENT", "SPIN_OUT"}
REST = {"REST"}
ORBS = {"ITEM_FLAME_ORB", "ITEM_TOXIC_ORB"}
ORB_USERS = {"GUTS", "POISON_HEAL", "TOXIC_BOOST", "FLARE_BOOST", "QUICK_FEET", "MARVEL_SCALE", "MAGIC_GUARD"}
CRIT_ITEMS = {"ITEM_SCOPE_LENS", "ITEM_RAZOR_CLAW", "ITEM_LEEK", "ITEM_LUCKY_PUNCH"}
CONSUMABLE = re.compile(r"_BERRY$|_GEM$|ITEM_WHITE_HERB|ITEM_POWER_HERB|ITEM_FOCUS_SASH|ITEM_AIR_BALLOON|"
                        r"ITEM_.*_SEED$|ITEM_WEAKNESS_POLICY|ITEM_MENTAL_HERB")
PINCH_BERRY = re.compile(r"ITEM_(SITRUS|FIGY|WIKI|MAGO|AGUAJE|IAPAPA|LIECHI|GANLON|SALAC|PETAYA|APICOT|STARF|LANSAT)_BERRY")
# Moves that hit the partner in a double battle, by what makes a Pokémon immune to them.
PARTNER_HIT = {"EARTHQUAKE", "MAGNITUDE", "BULLDOZE", "SURF", "DISCHARGE", "LAVA_PLUME", "SLUDGE_WAVE",
               "BOOMBURST", "EXPLOSION", "SELF_DESTRUCT", "PARABOLIC_CHARGE", "PETAL_BLIZZARD", "MIND_BLOWN"}
ABSORB = {"TYPE_GROUND": {"LEVITATE", "EARTH_EATER"}, "TYPE_WATER": {"WATER_ABSORB", "STORM_DRAIN", "DRY_SKIN"},
          "TYPE_ELECTRIC": {"VOLT_ABSORB", "LIGHTNING_ROD", "MOTOR_DRIVE"}, "TYPE_FIRE": {"FLASH_FIRE"},
          "TYPE_GRASS": {"SAP_SIPPER"}}
ATE = {"AERILATE": "TYPE_FLYING", "PIXILATE": "TYPE_FAIRY", "REFRIGERATE": "TYPE_ICE", "GALVANIZE": "TYPE_ELECTRIC",
       "DRAGONIZE": "TYPE_DRAGON"}
TYPE_BOOST = {"WATER_BUBBLE": "TYPE_WATER", "STEELY_SPIRIT": "TYPE_STEEL", "TRANSISTOR": "TYPE_ELECTRIC",
              "GALE_WINGS": "TYPE_FLYING", "BLAZE": "TYPE_FIRE", "TORRENT": "TYPE_WATER", "OVERGROW": "TYPE_GRASS",
              "SWARM": "TYPE_BUG"}


def _s(c: str, prefix: str) -> str:
    return c[len(prefix):] if c.startswith(prefix) else c


# ------------------------------------------------------------------ move flags
_FLAGS: dict[str, dict] | None = None


def move_flags() -> dict[str, dict]:
    """MOVE_X -> the flags the dump doesn't carry, read from moves_info.h."""
    global _FLAGS
    if _FLAGS is None:
        text = MOVES_INFO.read_text(encoding="utf-8")
        out = {}
        for m in re.finditer(r"^    \[(MOVE_\w+)\] =\n    \{\n(.*?)\n    \},", text, re.S | re.M):
            body = m.group(2)
            f = {k: bool(re.search(rf"\.{k}\s*=\s*TRUE", body))
                 for k in ("punchingMove", "bitingMove", "slicingMove", "soundMove", "pulseMove", "windMove")}
            sc = re.search(r"\.strikeCount\s*=\s*(\d+)", body)
            f["multi"] = bool(sc and int(sc.group(1)) > 1) or "EFFECT_MULTI_HIT" in body or ".multiHit = TRUE" in body
            f["crit"] = bool(re.search(r"\.criticalHitStage\s*=\s*[1-9]", body)) or ".alwaysCriticalHit = TRUE" in body
            f["secondary"] = any(int(c) > 0 for c in re.findall(r"\.chance\s*=\s*(\d+)", body))
            f["recoil"] = bool(re.search(r"recoilPercentage|EFFECT_RECOIL|EFFECT_RECOIL_IF_MISS", body))
            out[m.group(1)] = f
        _FLAGS = out
    return _FLAGS


# ------------------------------------------------------------------ scoring
class SetInfo:
    """What a set does, for scoring abilities against it."""

    def __init__(self, gd: J.GameData, mon: dict, team: list[dict], double: bool, me: int):
        self.gd, self.mon, self.double = gd, mon, double
        self.sp = gd.species_by_const[mon["species"]]
        self.types = set(self.sp["types"])
        fl = move_flags()
        self.moves = [gd.move_by_const[m] for m in mon["moves"] if m in gd.move_by_const]
        self.names = {_s(m["const"], "MOVE_") for m in self.moves}
        self.dmg = [m for m in self.moves if m["category"] != "DAMAGE_CATEGORY_STATUS"]
        self.status = [m for m in self.moves if m["category"] == "DAMAGE_CATEGORY_STATUS"]
        self.fl = {m["const"]: fl.get(m["const"], {}) for m in self.moves}
        phys = sum(m["category"] == "DAMAGE_CATEGORY_PHYSICAL" for m in self.dmg)
        spec = sum(m["category"] == "DAMAGE_CATEGORY_SPECIAL" for m in self.dmg)
        b = self.sp["base"]
        self.physical = phys > spec or (phys == spec and b["atk"] >= b["spa"])
        self.item = mon.get("item") or ""
        self.mates = [t for i, t in enumerate(team) if i != me]
        # The team's weather, from teammates' abilities and anyone's moves (this Pokémon's ability is the
        # candidate, so it doesn't count here).
        self.weather: set[str] = set()
        for t in self.mates:
            w = WEATHER_SETTER.get(_s(t.get("ability") or "", "ABILITY_"))
            if w:
                self.weather.add(w)
        for t in team:
            for mv in t["moves"]:
                w = WEATHER_MOVE.get(_s(mv, "MOVE_"))
                if w:
                    self.weather.add(w)

    def frac(self, pred) -> float:
        return sum(1 for m in self.dmg if pred(m)) / max(1, len(self.dmg))

    def count(self, pred) -> int:
        return sum(1 for m in self.dmg if pred(m))

    def flag(self, m, k) -> bool:
        return bool(self.fl.get(m["const"], {}).get(k))


def score(si: SetInfo, ability: str) -> tuple[float, str]:
    """(score, why) of an ability on this set."""
    a = _s(ability, "ABILITY_")
    s = BASE.get(a, 1.0)
    why = ""
    n = len(si.dmg)

    def add(v: float, reason: str):
        nonlocal s, why
        s += v
        if v > 0.5 and not why:
            why = reason

    flag_rule = {"TOUGH_CLAWS": ("makesContact", 3.0, "contact"), "IRON_FIST": ("punchingMove", 3.0, "punching"),
                 "STRONG_JAW": ("bitingMove", 3.0, "biting"), "SHARPNESS": ("slicingMove", 3.2, "slicing"),
                 "MEGA_LAUNCHER": ("pulseMove", 3.2, "pulse")}
    if a in flag_rule:
        k, v, word = flag_rule[a]
        c = si.count(lambda m: m.get(k) if k == "makesContact" else si.flag(m, k))
        add(v * c / max(1, n), f"{c} of {n} damaging moves are {word} moves")
    elif a == "TECHNICIAN":
        c = si.count(lambda m: 0 < (m["power"] or 0) <= 60 or si.flag(m, "multi"))
        add(3.0 * c / max(1, n), f"{c} of {n} damaging moves have 60 power or less")
    elif a == "SKILL_LINK":
        c = si.count(lambda m: si.flag(m, "multi"))
        add(4.0 * c / max(1, n), f"{c} multi-hit move(s)")
    elif a in ("RECKLESS", "ROCK_HEAD"):
        c = si.count(lambda m: si.flag(m, "recoil"))
        add((2.5 if a == "RECKLESS" else 2.2) * min(1, c / max(1, n) * 2), f"{c} recoil move(s)")
    elif a in ("SHEER_FORCE", "SERENE_GRACE"):
        c = si.count(lambda m: si.flag(m, "secondary"))
        add((2.5 if a == "SHEER_FORCE" else 3.0) * c / max(1, n), f"{c} move(s) with a secondary effect")
        if a == "SHEER_FORCE" and si.item == "ITEM_LIFE_ORB" and c:
            add(1.0, "Life Orb without recoil on boosted moves")
    elif a == "ADAPTABILITY":
        c = si.count(lambda m: m["type"] in si.types)
        add(3.0 * c / max(1, n), f"{c} STAB move(s)")
    elif a in ATE:
        c = si.count(lambda m: m["type"] == "TYPE_NORMAL")
        add(3.0 * c / max(1, n), f"{c} Normal move(s) it turns {ATE[a][5:].title()}")
    elif a == "NORMALIZE":
        if n and si.count(lambda m: m["type"] == "TYPE_NORMAL") == n:
            add(2.5, "all its damaging moves are Normal already")
    elif a in TYPE_BOOST:
        c = si.count(lambda m: m["type"] == TYPE_BOOST[a])
        add((2.5 if a in ("WATER_BUBBLE", "GALE_WINGS") else 1.5) * c / max(1, n), f"{c} {TYPE_BOOST[a][5:].title()} move(s)")
    elif a in ("HUGE_POWER", "PURE_POWER"):
        add(4.5 if si.physical else -0.5, "a physical attacker")
    elif a == "HUSTLE":
        add(2.0 if si.physical else -0.5, "a physical attacker")
    elif a in ("MOXIE", "DEFIANT"):
        add(0.6 if si.physical else -0.3, "a physical attacker")
    elif a in ("COMPETITIVE", "BERSERK"):
        add(0.6 if not si.physical else -0.3, "a special attacker")
    elif a in ("SNIPER", "SUPER_LUCK"):
        c = si.count(lambda m: si.flag(m, "crit"))
        boost = (2.0 if si.item in CRIT_ITEMS or "FOCUS_ENERGY" in si.names else 0) + 1.5 * c / max(1, n)
        add(boost * (1.0 if a == "SNIPER" else 0.7), "a critical-hit set")
    elif a in ORB_USERS:
        orb = si.item in ORBS
        if a == "GUTS":
            add((3.5 if orb else 0) + (1.0 if "FACADE" in si.names else 0) + (1.0 if si.physical else 0), "a status orb")
        elif a == "POISON_HEAL":
            add(4.5 if si.item == "ITEM_TOXIC_ORB" else 0, "the Toxic Orb")
        elif a in ("TOXIC_BOOST", "FLARE_BOOST"):
            want = "ITEM_TOXIC_ORB" if a == "TOXIC_BOOST" else "ITEM_FLAME_ORB"
            add(3.8 if si.item == want else 0, "its orb")
        elif a in ("QUICK_FEET", "MARVEL_SCALE"):
            add(2.5 if orb else 0, "a status orb")
        elif a == "MAGIC_GUARD":
            add(2.0 if si.item == "ITEM_LIFE_ORB" else (1.0 if orb else 0), "Life Orb without recoil")
    elif a == "UNBURDEN":
        add(2.5 if CONSUMABLE.search(si.item) else 0, "a one-use item")
    elif a in ("GLUTTONY", "HARVEST", "CUD_CHEW"):
        add(1.8 if PINCH_BERRY.search(si.item) or si.item.endswith("_BERRY") else 0, "its berry")
    elif a == "SIMPLE":
        c = len(si.names & SETUP)
        add(2.5 if c else 0, "a set-up move")
    elif a == "CONTRARY":
        good, bad = len(si.names & SELF_DROP), len(si.names & SETUP)
        add(3.2 * min(1, good) - 1.0 * bad, "a move that lowers its own stats")
    elif a == "PRANKSTER":
        add(3.0 * len(si.status) / 4, f"{len(si.status)} status move(s)")
    elif a in ("NO_GUARD", "COMPOUND_EYES"):
        c = sum(1 for m in si.moves if m["accuracy"] and m["accuracy"] < 85)
        add((2.0 if a == "NO_GUARD" else 1.7) * min(1, c), "an inaccurate move")
    elif a in ("SHED_SKIN", "EARLY_BIRD", "NATURAL_CURE"):
        if si.names & REST:
            add(1.8, "Rest")
    elif a in ("MERCILESS", "CORROSION"):
        toxic = any("TOXIC" in mv or "POISON_GAS" in mv or "TOXIC_SPIKES" in mv
                    for t in [si.mon] + si.mates for mv in t["moves"])
        add(1.8 if toxic else 0, "the team poisons")
    elif a == "POISON_TOUCH":
        add(1.0 * si.frac(lambda m: m.get("makesContact")), "contact moves")
    elif a == "SURGE_SURFER":
        terr = any(_s(t.get("ability") or "", "ABILITY_") == "ELECTRIC_SURGE" or "MOVE_ELECTRIC_TERRAIN" in t["moves"]
                   for t in si.mates + [si.mon])
        add(3.0 if terr else 0, "Electric Terrain on the team")
    elif a == "INFILTRATOR":
        if si.names & {"TAUNT", "SUPER_FANG", "TOXIC", "WILL_O_WISP", "THUNDER_WAVE", "SPORE", "HYPNOSIS", "SLEEP_POWDER"}:
            add(1.0, "status through screens and Substitute")
    elif a == "SCRAPPY":
        add(0.8 * si.frac(lambda m: m["type"] in ("TYPE_NORMAL", "TYPE_FIGHTING")), "Normal/Fighting moves")

    # Weather: users, setters, and the ones that cancel it.
    if a in WEATHER_USER:
        w, v = WEATHER_USER[a]
        if w in si.weather:
            add(v, f"the team sets {w}")
        elif a == "DRY_SKIN":
            pass
        else:
            s -= 0.3
    if a in WEATHER_SETTER:
        w = WEATHER_SETTER[a]
        users = sum(1 for t in si.mates if WEATHER_USER.get(_s(t.get("ability") or "", "ABILITY_"), ("",))[0] == w)
        abuse = sum(1 for t in [si.mon] + si.mates for mv in t["moves"] if _s(mv, "MOVE_") in WEATHER_ABUSE_MOVE[w])
        own = si.count(lambda m: m["type"] == WEATHER_TYPE[w])
        add(1.2 * users + 0.6 * abuse + 0.4 * own, f"{users + abuse} teammate(s)/move(s) that want {w}")
        if si.weather - {w}:
            s -= 2.0
        if w in WEATHER_IMMUNE:
            s -= 0.4 * sum(1 for t in si.mates if not (set(si.gd.species_by_const[t["species"]]["types"]) & WEATHER_IMMUNE[w]))
        foe = WEATHER_FOE_TYPE.get(w)
        if foe:
            s -= 0.3 * sum(1 for t in [si.mon] + si.mates for mv in t["moves"]
                           if mv in si.gd.move_by_const and si.gd.move_by_const[mv]["type"] == foe)
    if a in ("AIR_LOCK", "CLOUD_NINE") and si.weather:
        s -= 3.0

    # Doubles: the partners' spread moves, and abilities that only help a partner.
    if si.double:
        hits = [si.gd.move_by_const[mv] for t in si.mates for mv in t["moves"]
                if _s(mv, "MOVE_") in PARTNER_HIT and mv in si.gd.move_by_const]
        for typ, abs_ in ABSORB.items():
            if a in abs_ and any(m["type"] == typ for m in hits):
                add(1.5, f"a partner's spread {typ[5:].title()} move")
        if a == "SOUNDPROOF" and any(m["const"] == "MOVE_BOOMBURST" for m in hits):
            add(2.0, "a partner's Boomburst")
        if a == "TELEPATHY" and hits:
            add(2.0, "a partner's spread moves")
        if a == "DAMP" and any(m["const"] in ("MOVE_EXPLOSION", "MOVE_SELF_DESTRUCT", "MOVE_MIND_BLOWN") for m in hits):
            s -= 2.0
        if a in ("FRIEND_GUARD", "HEALER"):
            add(0.8, "a double battle")
        if a in ("PLUS", "MINUS") and any(_s(t.get("ability") or "", "ABILITY_") in ("PLUS", "MINUS") for t in si.mates):
            add(1.5, "a Plus/Minus partner")
        if a in ("LIGHTNING_ROD", "STORM_DRAIN"):
            add(0.5, "redirects in a double battle")
    if a == "KLUTZ" and not si.item:
        s += 1.0
    return s, why


def reliance(si: SetInfo, ability: str) -> str:
    """What the team needs this ability for, beyond its score: losing it always asks for a review."""
    a = _s(ability, "ABILITY_")
    if a in WEATHER_SETTER:
        w = WEATHER_SETTER[a]
        if any(WEATHER_USER.get(_s(t.get("ability") or "", "ABILITY_"), ("",))[0] == w for t in si.mates) or \
                any(_s(mv, "MOVE_") in WEATHER_ABUSE_MOVE[w] for t in [si.mon] + si.mates for mv in t["moves"]):
            return f"it set the {w} its team uses"
    if a in WEATHER_USER and WEATHER_USER[a][0] in si.weather:
        return f"it was the team's {WEATHER_USER[a][0]} user"
    if si.double:
        hits = [si.gd.move_by_const[mv] for t in si.mates for mv in t["moves"]
                if _s(mv, "MOVE_") in PARTNER_HIT and mv in si.gd.move_by_const]
        for typ, abs_ in ABSORB.items():
            immune_type = {"TYPE_GROUND": "TYPE_FLYING", "TYPE_ELECTRIC": "TYPE_GROUND"}.get(typ)
            if a in abs_ and any(m["type"] == typ for m in hits) and immune_type not in si.types:
                return f"it was immune to a partner's spread {typ[5:].title()} move"
        if a == "SOUNDPROOF" and any(m["const"] == "MOVE_BOOMBURST" for m in hits):
            return "it was immune to a partner's Boomburst"
        if a == "TELEPATHY" and hits:
            return "it was immune to a partner's spread moves"
    return ""


def pick(gd: J.GameData, mon: dict, team: list[dict], double: bool, me: int) -> dict:
    """The legal ability that fits best, the old one's score, and any team change."""
    si = SetInfo(gd, mon, team, double, me)
    legal = list(dict.fromkeys(a for a in si.sp["abilities"] if a and a != "ABILITY_NONE"))
    scored = [(score(si, a), i, a) for i, a in enumerate(legal)]
    scored.sort(key=lambda x: (-round(x[0][0], 3), x[1]))
    (best_s, why), _, best = scored[0]
    old_s, _ = score(si, mon["ability"])
    out = {"new": best, "why": why or "the best of its abilities on its own", "score": best_s, "old_score": old_s,
           "others": [(a, round(sc, 1)) for (sc, _), _, a in scored[1:]], "item": None, "review": None}
    if si.item in ORBS and _s(best, "ABILITY_") not in ORB_USERS and "MOVE_FACADE" not in mon["moves"] \
            and "MOVE_PSYCHO_SHIFT" not in mon["moves"]:
        out["item"] = "ITEM_LEFTOVERS"
    need = reliance(si, mon["ability"])
    if need and need != reliance(si, best):
        out["review"] = f"{need} ({_s(mon['ability'], 'ABILITY_').replace('_', ' ').title()}): rework the team"
    elif not out["item"] and old_s - best_s >= REVIEW_DROP:
        out["review"] = (f"the set was built around {_s(mon['ability'], 'ABILITY_').replace('_', ' ').title()} "
                         f"(fit {old_s:.1f}, best legal {best_s:.1f}): rework the team")
    return out


# ------------------------------------------------------------------ sources
def _mon_from_party(gd: J.GameData, m: J.Mon) -> dict | None:
    sp = gd.spec(m.species)
    if not sp:
        return None
    ab = m.attrs.get("Ability")
    item = gd.item(m.item) if m.item else None
    moves = []
    for x in m.moves:
        mv = gd.move(x)
        if mv:
            moves.append(mv["const"])
    return {"species": sp["const"], "ability": gd.resolve(J.to_const("ABILITY", ab)) if ab else "",
            "item": item["const"] if item else "", "moves": moves}


def _bad(gd: J.GameData, mon: dict) -> bool:
    sp = gd.species_by_const.get(mon.get("species", ""))
    return bool(sp and mon.get("ability") and mon["ability"] not in sp["abilities"])


def fix_edits(gd: J.GameData, edits: dict) -> list[dict]:
    """Fixes trainers.json's teams in memory. Returns what it changed."""
    changes = []
    for tid, tiers in sorted(edits.get("teams", {}).items()):
        for tier, team in tiers.items():
            mons = team.get("mons", [])
            for i, m in enumerate(mons):
                if not _bad(gd, m):
                    continue
                p = pick(gd, m, mons, bool(team.get("double") or team.get("triple")), i)
                changes.append(_change(gd, f"{tid} [{tier}] #{i + 1}", m, p, "trainers.json"))
                m["ability"] = p["new"]
                if p["item"]:
                    m["item"] = p["item"]
    return changes


def fix_party_text(gd: J.GameData, text: str) -> tuple[str, list[dict]]:
    """Fixes the blocks of trainers.party that trainers.json doesn't write (those are re-rendered from it)."""
    import teams
    marked = {(b.tid, b.tier) for b in teams.party_blocks(text) if b.marked}
    lines = text.split("\n")
    changes = []
    for t in J.parse_party(text):
        tier = t.difficulty
        if (t.tid, tier) in marked:
            continue
        team = [_mon_from_party(gd, m) for m in t.mons]
        double = t.header.get("Double Battle", "No").strip().lower() == "yes" or \
            t.header.get("Battle Type", "").strip().lower() in ("double", "doubles", "triple", "triples")
        valid = [x for x in team if x]
        for i, (pm, m) in enumerate(zip(t.mons, team)):
            if not m or not _bad(gd, m):
                continue
            p = pick(gd, m, valid, double, next(n for n, x in enumerate(valid) if x is m))
            changes.append(_change(gd, f"{t.tid} [{tier}] #{i + 1}", m, p, "trainers.party"))
            j = pm.line - 1
            k = j + 1
            while k < len(lines) and lines[k].strip():
                if lines[k].startswith("Ability:"):
                    lines[k] = f"Ability: {gd.abilities[p['new']]['name']}"
                k += 1
            if p["item"]:
                lines[j] = re.sub(r"@\s*.+$", f"@ {gd.items[p['item']]['name']}", lines[j])
    return "\n".join(lines), changes


def _change(gd: J.GameData, where: str, m: dict, p: dict, src: str) -> dict:
    name = lambda c: gd.abilities[c]["name"] if c in gd.abilities else _s(c, "ABILITY_").replace("_", " ").title()
    return {"where": where, "src": src, "species": gd.species_by_const[m["species"]]["name"],
            "old": name(m["ability"]), "new": name(p["new"]), "why": p["why"],
            "others": ", ".join(f"{name(a)} {s}" for a, s in p["others"]),
            "item": (f"{gd.items[m['item']]['name']} -> {gd.items[p['item']]['name']}" if p["item"] else ""),
            "review": p["review"] or ""}


# ------------------------------------------------------------------ run
def run(write: bool = True) -> list[dict]:
    """Fixes trainers.json and trainers.party (the marked blocks follow on the next `trainers apply`)."""
    import teams
    gd = J.GameData()
    changes = []
    if TEAMS.exists():
        edits = teams.load_edits()
        ch = fix_edits(gd, edits)
        if ch and write:
            TEAMS.write_text(teams.dump_edits(edits), encoding="utf-8", newline="\n")
        changes += ch
    text = PARTY.read_text(encoding="utf-8")
    new, ch = fix_party_text(gd, text)
    if ch and write:
        PARTY.write_text(new, encoding="utf-8", newline="\n")
    changes += ch
    if changes and write:
        write_report(changes)
    return changes


def describe(c: dict) -> str:
    s = f"{c['where']} {c['species']}: {c['old']} -> {c['new']} ({c['why']})"
    if c["item"]:
        s += f"; item {c['item']}"
    return s


def write_report(changes: list[dict]) -> None:
    REPORT.parent.mkdir(parents=True, exist_ok=True)
    head = ("# Ability fixes\n\nWritten by `jade/tools/ability_fix.py` whenever trainer Pokémon named an ability their "
            "species no longer has. Newest run first. `review` rows lean on the old ability: rework those teams.\n")
    old = REPORT.read_text(encoding="utf-8").split("\n## ", 1)[1] if REPORT.exists() and "\n## " in REPORT.read_text(encoding="utf-8") else ""
    rows = ["| Where | Species | Was | Now | Why | Runners-up | Team change / review |", "|---|---|---|---|---|---|---|"]
    for c in changes:
        rows.append(f"| {c['where']} ({c['src']}) | {c['species']} | {c['old']} | {c['new']} | {c['why']} | "
                    f"{c['others']} | {('item ' + c['item']) if c['item'] else ''}{('review: ' + c['review']) if c['review'] else ''} |")
    stamp = datetime.date.today().isoformat()
    body = f"{head}\n## {stamp}\n\n" + "\n".join(rows) + "\n" + (("\n## " + old) if old else "")
    REPORT.write_text(body, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    ch = run(write="--dry-run" not in sys.argv)
    for c in ch:
        print(describe(c))
        if c["review"]:
            print(f"    review: {c['review']}")
    print(f"{len(ch)} fix(es)")

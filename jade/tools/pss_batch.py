"""Goal 2 batch analysis: moves the split moved onto a trainer mon's weaker attack stat.

Usage (from the repo root): py jade/tools/pss_batch.py "<trainer regex>"
Rule (ROADMAP goal 2, G2-a): flag a move only if its category changed under the split and it now
uses the weaker stat. Keep it if it keeps >= 80% of vanilla damage. Otherwise list the moves the
species can learn in any modern game, same side as vanilla, ranked by closeness to vanilla damage.
Damage = effective base stat x power x STAB x accuracy.
"""
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade  # noqa: E402

gd = jade.GameData()
learn = json.load(open("src/data/pokemon/all_learnables.json", encoding="utf-8"))
trainers = jade.parse_party(open("src/data/trainers.party", encoding="utf-8").read())
pat = sys.argv[1]
SKIP_EFFECTS = jade.STAT_INDEPENDENT_EFFECTS | {"EFFECT_RECHARGE", "EFFECT_SOLAR_BEAM", "EFFECT_TWO_TURNS_ATTACK",
                                               "EFFECT_SKY_ATTACK", "EFFECT_SEMI_INVULNERABLE", "EFFECT_EXPLOSION",
                                               "EFFECT_MISTY_EXPLOSION", "EFFECT_FUTURE_SIGHT", "EFFECT_DREAM_EATER",
                                               "EFFECT_FOCUS_PUNCH", "EFFECT_SNORE", "EFFECT_SLEEP_TALK",
                                               "EFFECT_LAST_RESORT", "EFFECT_SYNCHRONOISE", "EFFECT_FLING",
                                               "EFFECT_NATURAL_GIFT", "EFFECT_HIDDEN_POWER", "EFFECT_FIRST_TURN_ONLY"}


def stats(sp, mon):
    atk, spa = float(sp["base"]["atk"]), float(sp["base"]["spa"])
    nat = mon.attrs.get("Nature")
    if nat and nat.upper() in jade.NATURE_MODS:
        up, down = jade.NATURE_MODS[nat.upper()]
        atk *= 1.1 if up == "atk" else 0.9 if down == "atk" else 1.0
        spa *= 1.1 if up == "spa" else 0.9 if down == "spa" else 1.0
    evs = mon.evs()
    atk += evs.get("atk", 0) / 8
    spa += evs.get("spa", 0) / 8
    return {"atk": atk, "spa": spa}


def dmg(st, sp, mv, side):
    stab = 1.5 if mv["type"] in sp["types"] else 1.0
    return st[side] * (mv["power"] or 0) * stab * ((mv["accuracy"] or 100) / 100)


def species_key(sp):
    return sp["const"].replace("SPECIES_", "")


def learnable(sp):
    ids = {m for _, m in sp["levelUp"]} | set(sp["teachable"]) | set(sp["eggMoves"])
    names = set(learn.get(species_key(sp), []))
    for mid, mv in gd.moves.items() if isinstance(gd.moves, dict) else enumerate(gd.moves):
        if mv and mv.get("const") in names:
            ids.add(mv["id"])
    return ids


fixes = keeps = 0
for t in trainers:
    if not re.fullmatch(pat, t.tid):
        continue
    for slot, mon in enumerate(t.mons, 1):
        sp = gd.spec(mon.species)
        side, ratio = jade.offense_profile(sp, mon.attrs.get("Nature"), mon.evs())
        if side == "mixed":
            continue
        st = stats(sp, mon)
        names = [gd.move(m)["name"] for m in mon.moves]
        for mname in names:
            mv = gd.move(mname)
            ms, g3 = jade.move_side(mv), jade.gen3_side(mv)
            if not ms or mv["effect"] in jade.STAT_INDEPENDENT_EFFECTS or g3 == ms or ms == side:
                continue
            van = dmg(st, sp, mv, g3)
            now = dmg(st, sp, mv, ms)
            r = now / van if van else 1
            head = f"{t.tid} #{slot} {sp['name']} Lv{mon.level} [{side} x{ratio:.2f}] {mname} ({mv['type'][5:]} {mv['power']}): {r:.0%} of vanilla"
            if r >= 0.8:
                keeps += 1
                print("KEEP ", head)
                continue
            fixes += 1
            cands = []
            for mid in learnable(sp):
                c = gd.moves[mid]
                if jade.move_side(c) != g3 or c["effect"] in SKIP_EFFECTS or c["name"] in names or not c["power"] or c["power"] <= 1:
                    continue
                d = dmg(st, sp, c, g3)
                cands.append((abs(d - van) / van, d / van, c))
            cands.sort(key=lambda x: (x[0], x[2]["type"] != mv["type"]))
            same = [c for c in cands if c[2]["type"] == mv["type"]][:3]
            other = [c for c in cands if c[2]["type"] != mv["type"]][:3]
            fmt = lambda c: f"{c[2]['name']} ({c[2]['type'][5:]} {c[2]['power']}/{c[2]['accuracy'] or '-'}) {c[1]:.0%}"
            print("FIX  ", head)
            print("       moves:", ", ".join(names))
            print("       same type:", "; ".join(map(fmt, same)) or "-")
            print("       other:    ", "; ".join(map(fmt, other)) or "-")
print(f"\n{fixes} to fix, {keeps} kept")

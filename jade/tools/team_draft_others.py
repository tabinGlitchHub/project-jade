"""Draft Normal teams for the team page's "Everyone else" group (user request 2026-12-11). Rules: ROADMAP G5-n.

Run: py jade/tools/team_draft_others.py [--write [--force]] [--list]
--write merges into jade/input/trainers.json, skipping trainers already there unless --force.
--list prints every trainer's team, changed or not.

Rules (user): these trainers are weaklings. No items, no EVs, IVs 0. Their Pokémon come from the wild Pokémon
of the map they stand on (src/data/wild_encounters.json, written from the placer page), so the world fits
together.
- A vanilla Pokémon whose family lives on that map stays as it is (moves included).
- Any other is replaced by a family from that map: first one that fits the trainer's class (Bird Keeper:
  Flying, Fisherman: fished, Swimmer: surfed or fished...), preferring one that shares a type with the
  Pokémon it replaces. It evolves as far as the level allows (level evolutions only) and has no moves listed,
  so it gets its level-up moves, like most vanilla trainers.
- A class with a theme keeps its vanilla Pokémon when the map has nothing that fits (listed in the report).
- Rematch stages use the map of their first fight (REMATCH in battle_setup.c). Trainers in gyms, the
  S.S. Tidal, the Abandoned Ship, the Trick House and other maps without wild Pokémon keep their species.
  The Seashore House uses Route 109.
- No repeats while the map has another Pokémon that fits: first the class's theme, then one sharing a type
  with the replaced Pokémon, then any other from the map; only then a repeat.
- Only Normal is written: Easy, Hard and Radical stay the automatic boost of this team.
"""
from __future__ import annotations

import json
import os
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade as J  # noqa: E402
import teams as page  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
PARTY = ROOT / "src" / "data" / "trainers.party"
TEAMS = ROOT / "jade" / "input" / "trainers.json"
ENC = ROOT / "src" / "data" / "wild_encounters.json"

ALL = ("land_mons", "water_mons", "rock_smash_mons", "fishing_mons")
LAND = ("land_mons", "rock_smash_mons")
WATER = ("water_mons", "fishing_mons")
# class -> (methods the Pokémon may come from, types it should have; None = any)
CLASS_PREF = {
    "Bird Keeper": (ALL, {"FLYING"}), "Bug Catcher": (ALL, {"BUG"}), "Bug Maniac": (ALL, {"BUG"}),
    "Hiker": (ALL, {"ROCK", "GROUND"}), "Ruin Maniac": (ALL, {"GROUND", "ROCK"}), "Kindler": (ALL, {"FIRE"}),
    "Psychic": (ALL, {"PSYCHIC"}), "Hex Maniac": (ALL, {"GHOST", "PSYCHIC"}),
    "Black Belt": (ALL, {"FIGHTING"}), "Battle Girl": (ALL, {"FIGHTING"}), "Guitarist": (ALL, {"ELECTRIC", "NORMAL"}),
    "Aroma Lady": (ALL, {"GRASS"}), "Ninja Boy": (ALL, {"POISON", "BUG", "DARK"}),
    "Fisherman": (("fishing_mons",), None), "Swimmer M": (WATER, None), "Swimmer F": (WATER, None),
    "Tuber M": (WATER, None), "Tuber F": (WATER, None), "Sailor": (ALL, {"WATER", "FIGHTING"}),
    "Parasol Lady": (ALL, {"WATER", "GRASS"}),
}
PIC_PREF = {"Swimming Triathlete M": (WATER, None), "Swimming Triathlete F": (WATER, None)}
MAP_ALIAS = {"Route109_SeashoreHouse": "MAP_ROUTE109"}


class World:
    def __init__(self, gd):
        self.gd = gd
        self.pool = defaultdict(lambda: defaultdict(dict))   # map const -> method -> base family -> share
        enc = json.loads(ENC.read_text(encoding="utf-8"))["wild_encounter_groups"][0]["encounters"]
        for e in enc:
            for meth in ALL:
                for m in (e.get(meth) or {}).get("mons", []):
                    fam = self.family(m["species"])
                    d = self.pool[e["map"]][meth]
                    d[fam] = d.get(fam, 0) + 1
        self.folder_map = {}
        for f in (ROOT / "data" / "maps").glob("*/map.json"):
            self.folder_map[f.parent.name] = json.loads(f.read_text(encoding="utf-8"))["id"]

    def sp(self, const):
        return self.gd.species_by_const[const]

    def family(self, const):
        return self.gd.base_form_chain(self.sp(const))[-1]["const"]

    def types(self, const):
        return {t[5:] for t in self.sp(const)["types"]}

    def evolve(self, const, lvl):
        while True:
            nxt = [e["target"] for e in self.sp(const)["evolutions"]
                   if e.get("method") == "EVO_LEVEL" and 0 < e.get("param", 0) <= lvl]
            if not nxt:
                return const
            const = nxt[0]

    def map_const(self, folder):
        for k, v in MAP_ALIAS.items():
            if folder.startswith(k):
                return v
        return self.folder_map.get(folder)


def targets(world):
    text = PARTY.read_text(encoding="utf-8")
    tmaps = defaultdict(list)
    for f in sorted((ROOT / "data" / "maps").glob("*/scripts.inc")):
        for tid in dict.fromkeys(re.findall(r"\b(TRAINER_\w+)\b", f.read_text(encoding="utf-8", errors="replace"))):
            mc = world.map_const(f.parent.name)
            if mc:
                tmaps[tid].append(mc)
    for ids, mp in page.rematch_families():
        first = tmaps.get(ids[0]) or [mp]
        for t in ids[1:]:
            tmaps.setdefault(t, list(first))
    for m in re.finditer(r"^=== (TRAINER_\w+) ===\n(.*?)(?=^=== |\Z)", text, re.S | re.M):
        tid, body = m.group(1), m.group(2)
        if re.search(r"^Difficulty:", body, re.M) or tid == "TRAINER_NONE":
            continue
        cls = re.search(r"^Class: (.*)$", body, re.M).group(1).strip()
        if page.group_of(tid, cls) != "other" or tid not in tmaps:
            continue                                  # not fought anywhere: leave it alone
        pic = (re.search(r"^Pic: (.*)$", body, re.M) or [None, ""])[1].strip()
        yield tid, cls, pic, list(dict.fromkeys(tmaps[tid])), m.group(0)


def build(gd, report, keep_note):
    world = World(gd)
    turn = defaultdict(int)
    out = {}
    for tid, cls, pic, maps, block in targets(world):
        base = page.team_from_block(gd, block)
        methods, want = PIC_PREF.get(pic) or CLASS_PREF.get(cls, (ALL, None))
        pool_all, pool = {}, {}
        for mc in maps:
            for meth, fams in world.pool.get(mc, {}).items():
                for f, n in fams.items():
                    pool_all[f] = pool_all.get(f, 0) + n
                    if meth in methods:
                        pool[f] = pool.get(f, 0) + n
        loose = dict(pool)
        if want:
            pool = {f: n for f, n in pool.items() if world.types(f) & want or
                    world.types(world.evolve(f, 100)) & want}
        used = set()
        changes = []
        swap = []
        for x in base["mons"]:                    # vanilla Pokémon that live on the map stay (first come)
            x["item"], x["ivs"], x["evs"] = "", [0] * 6, None
            fam = world.family(x["species"])
            if not pool_all or fam in pool_all and fam not in used:
                used.add(fam)
            else:
                swap.append(x)
        for x in swap:
            vt = world.types(x["species"])
            if not pool and want and vt & want:      # theme first: nothing on the map fits the class
                keep_note.append(f"{tid} ({cls}, {', '.join(maps)}): kept {x['species'][8:]} (nothing on the map fits)")
                continue
            if not loose:
                continue

            def rank(fams):
                return sorted(fams, key=lambda f: (-len(world.types(world.evolve(f, x["level"])) & vt), -fams[f], f))
            cands = rank(pool or loose)
            fresh = [f for f in cands if f not in used]
            if not fresh:
                fresh = [f for f in rank(loose) if f not in used and world.types(world.evolve(f, x["level"])) & vt]
            if not fresh:
                fresh = [f for f in rank(loose) if f not in used]
            fresh = fresh or cands
            best = [f for f in fresh if len(world.types(world.evolve(f, x["level"])) & vt) ==
                    len(world.types(world.evolve(fresh[0], x["level"])) & vt)]
            key = maps[0] + cls
            pick = best[turn[key] % len(best)]
            turn[key] += 1
            used.add(pick)
            new = world.evolve(pick, x["level"])
            changes.append(f"{x['species'][8:].title()} {x['level']} -> {new[8:].title()}")
            x.update(species=new, ability="", nature="", moves=[], nickname="", gender="")
        out[tid] = {"Normal": {"items": [], "double": base["double"], "mons": base["mons"]}}
        report.append((tid, cls, maps, changes, base["mons"]))
    return out


def main():
    gd = J.GameData()
    report, keep = [], []
    teams = build(gd, report, keep)
    changed = [r for r in report if r[3]]
    print(f"{len(teams)} trainers; species changed for {len(changed)}")
    for tid, cls, maps, changes, mons in report:
        if changes or "--list" in sys.argv:
            team = ", ".join(f"{m['species'][8:].title()} {m['level']}" for m in mons)
            print(f"{tid} ({cls}, {'/'.join(x[4:] for x in maps)}): {team}" + (f"   [{'; '.join(changes)}]" if changes else ""))
    print(f"\nKept for the class theme ({len(keep)}):")
    for k in keep:
        print("  " + k)
    if "--write" in sys.argv:
        d = json.loads(TEAMS.read_text(encoding="utf-8"))
        skipped = [t for t in teams if t in d["teams"] and "--force" not in sys.argv]
        for tid, tiers in teams.items():
            if tid not in skipped:
                d["teams"][tid] = tiers
        tmp = TEAMS.with_suffix(".tmp")          # write then rename: a failed write never empties the file
        tmp.write_text(page.dump_edits(d), encoding="utf-8", newline="\n")
        os.replace(tmp, TEAMS)
        print(f"\nwrote {TEAMS}" + (f"; skipped (already there): {len(skipped)}" if skipped else ""))


if __name__ == "__main__":
    main()

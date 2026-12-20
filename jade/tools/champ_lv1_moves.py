"""Goal 11 follow-up (user, 2026-12-17): every move in a champion team that its Pokémon can't learn (not by level-up up to
its level, nor by TM/tutor, nor as an egg move, nor from an earlier stage) is added to that species' level-1 moves.

`py jade/tools/champ_lv1_moves.py` lists them; `--apply` writes them into jade/input/movepools.json (whole level-up lists, like
the movepool page does). Then `py jade/tools/jade.py movepool apply`... (that is `jade.py movepools apply`) and a build.
A move the species already learns at a higher level is moved to level 1 (no duplicate entry).
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jade as J
import movepools as mp

ROOT = Path(__file__).resolve().parents[2]
TEAMS = ROOT / "jade" / "input" / "trainers.json"


def missing(gd) -> dict[str, dict[str, int]]:
    """species const -> {move const: lowest level it is used at}"""
    teams = json.loads(TEAMS.read_text(encoding="utf-8"))["teams"]
    out: dict[str, dict[str, int]] = {}
    for tid, tiers in teams.items():
        if not (tid.startswith("TRAINER_JADE_CHAMP_") or tid.startswith("TRAINER_JADE_E4_")):
            continue
        for tier, t in tiers.items():
            for m in t["mons"]:
                sp = gd.species_by_const[m["species"]]
                how = gd.legal_moves(sp, m["level"])
                for c in m["moves"]:
                    if c == "MOVE_NONE":
                        continue
                    if gd.move_by_const[c]["id"] not in how:
                        out.setdefault(m["species"], {})[c] = min(out.get(m["species"], {}).get(c, 999), m["level"])
    return out


def main():
    gd = J.GameData()
    need = missing(gd)
    syms = mp.species_symbols()
    const_of = {mv["id"]: mv["const"] for mv in gd.moves.values()}
    edits = mp.load_edits()
    added = 0
    for sp, moves in sorted(need.items()):
        sym = syms.get(sp, {}).get("levelUp")
        if not sym:
            print("no level-up learnset for", sp)
            continue
        cur = edits["levelUp"].get(sym)
        if cur is None:
            cur = [[lv, const_of[mv]] for lv, mv in gd.species_by_const[sp]["levelUp"]]
        cur = [list(e) for e in cur]
        for mv in sorted(moves):
            cur = [e for e in cur if e[1] != mv]                    # drop a later entry of the same move
            at = max([i + 1 for i, e in enumerate(cur) if e[0] <= 1] + [0])
            cur.insert(at, [1, mv])
            added += 1
        edits["levelUp"][sym] = cur
        print(f"{sp[8:]:24} {', '.join(m[5:] for m in sorted(moves))}")
    print(f"{added} moves for {len(need)} species")
    if "--apply" in sys.argv:
        path = mp.EDITS if hasattr(mp, "EDITS") else ROOT / "jade" / "input" / "movepools.json"
        Path(path).write_text(mp.dump_edits(edits), encoding="utf-8", newline="\n")
        print("wrote", path)


if __name__ == "__main__":
    main()

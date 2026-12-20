"""Writes src/data/jade_follower_drop.h: how many pixels each following Pokémon's picture is moved down so it stands on the
player's ground line, not a few pixels above it (Lapras floated ~2 px). `py jade/tools/follower_drop.py`.

The player's feet end on row 30 of a 32-row picture (bbox bottom 31). A Pokémon whose picture ends at row 26 or higher
(bbox bottom <= 26) is left alone: it is a flier or a floater on purpose. Between 27 and 30 it is moved down by 31 - bottom,
at most 4. 64x64 pictures are left alone. The bottom is taken over the first six frames (standing and walking, 3 directions),
the mean of them, rounded down.
"""
from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import surf_mounts as sm

OUT = sm.ROOT / "src" / "data" / "jade_follower_drop.h"
PLAYER_BOTTOM = 31


def main():
    drops: dict[str, int] = {}
    for sp, e in sorted(sm.species_sprites().items()):
        if e["size"] != 32:
            continue
        frames, _, _ = sm.load_frames(e["png"], e["pal"], e["size"])
        bottoms = [b[3] for b in (f.getchannel("A").getbbox() for f in frames[:6]) if b]
        if not bottoms:
            continue
        bottom = sum(bottoms) // len(bottoms)          # the typical bottom: the mean of the six frames, rounded down
        if 27 <= bottom < PLAYER_BOTTOM:
            drops[sp] = min(4, PLAYER_BOTTOM - bottom)
    lines = ["// Project Jade: written by `py jade/tools/follower_drop.py`. Do not edit by hand.",
             "// Pixels each following Pokémon's picture is moved down, so it stands on the player's ground line.", "",
             "static const u8 sJadeFollowerDrop[] =", "{"]
    lines += [f"    [{sp}] = {d}," for sp, d in drops.items()] + ["};", ""]
    OUT.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    by = {}
    for d in drops.values():
        by[d] = by.get(d, 0) + 1
    print(f"{len(drops)} species moved down: {by}; Lapras {drops.get('SPECIES_LAPRAS')}")


if __name__ == "__main__":
    main()

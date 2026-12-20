"""Writes src/data/jade_weak_trainers.h: the trainers of the team page's "Everyone else" group (ROADMAP G5-n), the
weaklings. The difficulty boost treats them apart (user, 2026-12-20): Hard gives IVs 10 and no EVs, Radical keeps its
31 IVs and EVs. `jade.py trainers apply` runs this; `py jade/tools/weak_trainers.py` alone works too.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import teams as page  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
PARTY = ROOT / "src" / "data" / "trainers.party"
OUT = ROOT / "src" / "data" / "jade_weak_trainers.h"


def weak_ids() -> list[str]:
    text = PARTY.read_text(encoding="utf-8")
    out = []
    for m in re.finditer(r"^=== (TRAINER_\w+) ===\n(.*?)(?=^=== |\Z)", text, re.S | re.M):
        tid, body = m.group(1), m.group(2)
        if tid == "TRAINER_NONE" or re.search(r"^Difficulty:", body, re.M):
            continue
        cls = re.search(r"^Class: (.*)$", body, re.M)
        if cls and page.group_of(tid, cls.group(1).strip()) == "other" and tid not in out:
            out.append(tid)
    return out


def write() -> bool:
    ids = weak_ids()
    text = "\n".join(["// Project Jade (G5-n): written by jade/tools/weak_trainers.py (run by `jade.py trainers apply`). Do not edit.",
                      "// The weak trainers (the team page's \"Everyone else\"): Hard gives them IVs 10 and no EVs, Radical IVs 31.",
                      "", "static const u16 sJadeWeakTrainers[] =", "{"] + [f"    {t}," for t in ids] + ["};", ""])
    old = OUT.read_text(encoding="utf-8") if OUT.exists() else ""
    if old != text:
        OUT.write_text(text, encoding="utf-8", newline="\n")
        return True
    return False


if __name__ == "__main__":
    print("changed" if write() else "unchanged", len(weak_ids()), "weak trainers")

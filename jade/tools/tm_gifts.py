"""Goal 15 (G17-d): write the NPC TM gifts into the game from jade/input/tutor.json ("gifts", set on the page's Gifts tab).

`py jade/tools/jade.py tmgifts apply` writes
  * data/scripts/jade_tm_gifts.inc   one gift per slot (the jade_gift macro of jade_gifts.inc: message, item, flag),
  * include/constants/flags.h        FLAG_JADE_GIFT_TM_<MOVE> in place of the next free FLAG_UNUSED_0x4xx (ids kept in
                                     jade/tools/tm_gift_flags.json so a move keeps its flag),
  * the NPC's own script            one `call JadeTmGift_<slot>` after their lock/faceplayer, added once; the Trick Master's
                                     are added to JadeGifts_EventScript_TrickMaster (jade_gifts.inc).
A gift comes on top of what the NPC gives now. The decided gifts (the old HM givers, Natural Gift) are plain edits of their
own scripts and not generated here. `tmgifts check` says what would change.
"""

from __future__ import annotations

import json
import re
from pathlib import Path

import tutors

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "data" / "scripts" / "jade_tm_gifts.inc"
FLAGS_H = ROOT / "include" / "constants" / "flags.h"
REGISTRY = Path(__file__).resolve().parent / "tm_gift_flags.json"
GIFTS_INC = ROOT / "data" / "scripts" / "jade_gifts.inc"

# slot id -> (map, the NPC script label to hook, or ("trick", puzzle number)), and what the NPC says
HOOKS = {
    "briney": ("Route104_MrBrineysHouse", "Route104_MrBrineysHouse_EventScript_Briney",
               "MR. BRINEY: Ahoy, {PLAYER}!\\nA sailor learns a thing or two about\\lthe salt in the sea.\\pHere, take this TM!"),
    "glass": ("Route113_GlassWorkshop", "Route113_GlassWorkshop_EventScript_GlassWorker",
              "Glass starts out as scorching hot\\nsand, you know.\\pHere, take this TM. It does the same."),
    "tunneler": ("Route116_TunnelersRestHouse", "Route116_TunnelersRestHouse_EventScript_Tunneler1",
                 "We tunnelers move earth for a living.\\pTake this TM. It shakes the ground\\nthe same way."),
    "berrymaster": ("Route123_BerryMastersHouse", "Route123_BerryMastersHouse_EventScript_BerryMaster",
                    "BERRY MASTER: A healthy field of grass\\nstarts with good care.\\pTake this TM, and look after\\nyour fields."),
    "lotad": ("SootopolisCity_LotadAndSeedotHouse", "SootopolisCity_LotadAndSeedotHouse_EventScript_LotadBrother",
              "Our LOTAD and SEEDOT keep draining each\\nother's energy…\\pHere, take this TM. It does the same!"),
    "pyre": ("MtPyre_1F", "MtPyre_1F_EventScript_CleanseTagWoman",
             "I have prayed for the departed for\\nmany years.\\pTake this TM, child. It is a curse that\\nonly ghosts should use…"),
    "herbshop": ("LavaridgeTown_HerbShop", "LavaridgeTown_HerbShop_EventScript_OldMan",
                 "I burn herbs here every day.\\nFire is a good servant.\\pTake this TM."),
    "winstrate": ("Route111_WinstrateFamilysHouse", "Route111_WinstrateFamilysHouse_EventScript_Victor",
                  "Our whole family trains hard!\\nA good kick is where it starts.\\pTake this TM."),
    "space": ("MossdeepCity_SpaceCenter_1F", "MossdeepCity_SpaceCenter_1F_EventScript_Scientist",
              "The cosmos is full of power.\\pThis TM puts it to use.\\nPlease, take it."),
    "cozmo": ("FallarborTown_CozmosHouse", "FallarborTown_CozmosHouse_EventScript_ProfCozmo",
              "PROF. COZMO: Meteorites hold gems of\\nincredible power.\\pA TM about them… Please accept it!"),
    "school": ("RustboroCity_PokemonSchool", "RustboroCity_PokemonSchool_EventScript_Teacher",
               "TEACHER: Claws, blades, fangs…\\nthe basics of fighting.\\pHere, this TM is a good lesson."),
    "devon": ("RustboroCity_DevonCorp_3F", "RustboroCity_DevonCorp_3F_EventScript_Employee",
              "Our newest steel-beam technology!\\nPlease, try it out.\\pTake this TM."),
    "lanette": ("Route114_LanettesHouse", "Route114_LanettesHouse_EventScript_Lanette",
                "LANETTE: I built a PC system with\\nswitching built right in.\\pHere, take this TM. It switches\\nthe same way."),
    "bikeshop": ("MauvilleCity_BikeShop", "MauvilleCity_BikeShop_EventScript_Rydel",
                 "RYDEL: A good rider knows how to\\ntake a turn!\\pHere, take this TM."),
    "fanclub": ("SlateportCity_PokemonFanClub", "SlateportCity_PokemonFanClub_EventScript_Chairman",
                "CHAIRMAN: POKéMON are so cute!\\nJust look at those eyes…\\pPlease, take this TM."),
    "mental": ("FortreeCity_House4", "FortreeCity_House4_EventScript_Woman",
               "A MENTAL HERB clears the mind.\\nSo does forgetting your worries!\\pTake this TM."),
    "soda": ("Route109_SeashoreHouse", "Route109_SeashoreHouse_EventScript_Owner",
             "A cold drink on a hot day, that's\\nthe best!\\pTake this TM, too."),
    "fisher": ("MossdeepCity_House3", "MossdeepCity_House3_EventScript_SuperRodFisherman",
               "Water cuts like a blade when it's\\npressurized, you know?\\pTake this TM."),
    "trick4": ("Route110_TrickHouseEntrance", ("trick", 4),
               "TRICK MASTER: You made it through!\\nA trick that pays back, this one.\\pTake this TM."),
    "trick6": ("Route110_TrickHouseEntrance", ("trick", 6),
               "TRICK MASTER: Hahaha! You beat my best\\ntrap!\\pTake this TM and throw it around."),
    "trick8": ("Route110_TrickHouseEntrance", ("trick", 8),
               "TRICK MASTER: My greatest scheme yet…\\nand you solved it!\\pTake this. You've earned it."),
}


def gifts() -> dict[str, str]:
    """slot id -> move, for the suggested (not decided) gift slots that have a move in the TM list."""
    ch = tutors.load_choice()
    tms = {m for m in ch["tms"] if m}
    decided = {g["id"] for g in tutors.GIFT_SLOTS if g.get("decided")}
    return {k: v for k, v in ch["gifts"].items() if v and v in tms and k not in decided and k in HOOKS}


def allocate(moves: list[str]) -> dict[str, int]:
    reg = json.loads(REGISTRY.read_text(encoding="utf-8")) if REGISTRY.exists() else {}
    text = FLAGS_H.read_text(encoding="utf-8")
    taken = set(reg.values())
    free = [int(m.group(1), 16) for m in re.finditer(r"#define FLAG_UNUSED_0x([0-9A-F]+)\s", text)]
    free = [f for f in free if f >= 0x497 and f not in taken]
    for mv in moves:
        if mv not in reg:
            reg[mv] = free.pop(0)
    REGISTRY.write_text(json.dumps(dict(sorted(reg.items())), indent=1) + "\n", encoding="utf-8", newline="\n")
    return reg


def flag_name(mv: str) -> str:
    return "FLAG_JADE_GIFT_TM_" + mv.removeprefix("MOVE_")


def render(g: dict[str, str], reg: dict[str, int]) -> str:
    out = ["@ Project Jade (goal 15, G17-d): TMs that thematic NPCs give, on top of their usual reward. Written by",
           "@ `py jade/tools/jade.py tmgifts apply` from jade/input/tutor.json (the page's Gifts tab). Do not edit by hand.",
           "@ Each gift has its own FLAG_JADE_GIFT_TM_* flag; jade_gift (jade_gifts.inc) returns at once when it is set and",
           "@ after a 'bag is full' message when the TM doesn't fit, so the NPC's own script always carries on.", ""]
    for slot, mv in g.items():
        out += [f"\tjade_gift JadeTmGift_{slot}, {flag_name(mv)}, ITEM_TM_{mv.removeprefix('MOVE_')}, JadeTmGift_Text_{slot}", "",
                f"JadeTmGift_Text_{slot}:", f'\t.string "{HOOKS[slot][2]}$"', ""]
    return "\n".join(out)


def sync_flags(reg: dict[str, int], write: bool) -> bool:
    text = FLAGS_H.read_text(encoding="utf-8")
    new = text
    for mv, n in reg.items():
        old_line = re.search(rf"^#define FLAG_UNUSED_0x{n:X}\s+0x{n:X} // Unused Flag$", new, re.M)
        want = f"#define {flag_name(mv)} 0x{n:X} // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc"
        if old_line:
            new = new.replace(old_line.group(0), want)
    if write and new != text:
        FLAGS_H.write_text(new, encoding="utf-8", newline="\n")
    return new != text


def hook(map_name: str, label: str, slot: str, add: bool, write: bool) -> str | None:
    p = ROOT / "data" / "maps" / map_name / "scripts.inc"
    text = p.read_text(encoding="utf-8")
    call = f"\tcall JadeTmGift_{slot}"
    has = call + "\n" in text
    if add == has:
        return None
    lines = text.split("\n")
    if not add:
        lines = [l for l in lines if l != call]
    else:
        i = next((k for k, l in enumerate(lines) if l == f"{label}::"), None)
        if i is None:
            return f"{map_name}: label {label} not found"
        j = i + 1
        while lines[j].strip() in ("lock", "lockall", "faceplayer"):
            j += 1
        lines.insert(j, call)
        if j == i + 1:   # the script doesn't lock itself (it starts with an NPC-style msgbox): lock for the gift only
            lines[j:j + 1] = ["\tlock", "\tfaceplayer", call, "\trelease"]
    if write:
        p.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    return f"{map_name}: {'hook added' if add else 'hook removed'} ({slot})"


def hook_trick(g: dict[str, str], write: bool) -> list[str]:
    text = GIFTS_INC.read_text(encoding="utf-8")
    log, new = [], text
    for slot, (m, h, _t) in HOOKS.items():
        if not (isinstance(h, tuple) and h[0] == "trick"):
            continue
        line = f"\tcall_if_ge VAR_TRICK_HOUSE_LEVEL, {h[1]}, JadeTmGift_{slot}\n"
        has = line in new
        want = slot in g
        if want and not has:
            anchor = "\tcall_if_ge VAR_TRICK_HOUSE_LEVEL, 3, JadeGifts_EventScript_TrickMasterDubiousDisc\n"
            assert anchor in new
            new = new.replace(anchor, anchor + line)
            log.append(f"Trick Master: gift {slot} added")
        elif has and not want:
            new = new.replace(line, "")
            log.append(f"Trick Master: gift {slot} removed")
    if write and new != text:
        GIFTS_INC.write_text(new, encoding="utf-8", newline="\n")
    return log


def run(apply: bool) -> list[str]:
    g = gifts()
    reg = allocate(sorted(set(g.values()))) if apply else json.loads(REGISTRY.read_text(encoding="utf-8")) if REGISTRY.exists() else {}
    if not apply:
        free = [f for f in range(0x497, 0x4C0)]
        for mv in sorted(set(g.values())):
            reg.setdefault(mv, free[len(reg)])
    log = []
    text = render(g, reg)
    old = OUT.read_text(encoding="utf-8") if OUT.exists() else ""
    if old != text:
        log.append(str(OUT.relative_to(ROOT)))
        if apply:
            OUT.write_text(text, encoding="utf-8", newline="\n")
    if apply and sync_flags(reg, True):
        log.append("include/constants/flags.h")
    header = ("// Project Jade (G17-d): the flags of the generated TM gifts. Written by `py jade/tools/jade.py tmgifts apply`; included by\n"
              "// test/jade_gifts.c so the \"already gave theirs\" test knows every gift.\n"
              "static const u16 sJadeTmGiftFlags[] =\n{\n"
              + "".join(f"    {flag_name(mv)},\n" for mv in sorted(set(g.values()))) + "    0,\n};\n")
    hp = ROOT / "test" / "jade_tm_gift_flags.h"
    if (hp.read_text(encoding="utf-8") if hp.exists() else "") != header:
        log.append("test/jade_tm_gift_flags.h")
        if apply:
            hp.write_text(header, encoding="utf-8", newline="\n")
    for slot, (m, h, _t) in HOOKS.items():
        if isinstance(h, tuple):
            continue
        r = hook(m, h, slot, slot in g, apply)
        if r:
            log.append(r)
    log += hook_trick(g, apply)
    return log


if __name__ == "__main__":
    import sys
    for line in run("--check" not in sys.argv) or ["nothing to change"]:
        print(line)

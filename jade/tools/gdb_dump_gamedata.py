# Runs INSIDE gdb-multiarch (gdb's embedded Python), never standalone.
#
#   gdb-multiarch -batch -ex "set pagination off" \
#       -ex "python OUT='/path/gamedata.json'; CHARMAP='/path/charmap.txt'" \
#       -x gdb_dump_gamedata.py pokeemerald.elf
#
# Reads the compiled game data (species, moves, abilities, items, types,
# learnsets) straight out of the ELF built with DINFO=1, so every value is
# exactly what ships in the ROM after all config #ifs have been applied.
# Use jade/tools/jade.py dump rather than calling this directly.

import json
import re

import gdb  # noqa: F401  (provided by gdb)

LEVEL_UP_MOVE_END = 0xFFFF
MOVE_UNAVAILABLE = 0xFFFF


def load_charmap(path):
    """Map single game-charset bytes to text, for decoding names."""
    table = {}
    pat = re.compile(r"^'(.+?)'\s*=\s*([0-9A-Fa-f]{2})\s*$")
    with open(path, encoding="utf-8") as fh:
        for line in fh:
            m = pat.match(line.strip())
            if not m:
                continue
            ch, byte = m.group(1), int(m.group(2), 16)
            if ch.startswith("\\"):
                ch = {"\\'": "'", "\\\\": "\\", "\\n": " "}.get(ch, "")
            table.setdefault(byte, ch)
    # A few names use the "PK"/"MN" glyphs and the narrow apostrophe/quotes.
    table.setdefault(0x53, "Pk")
    table.setdefault(0x54, "Mn")
    table[0xB4] = "'"
    return table


CHARMAP = load_charmap(globals().get("CHARMAP", "charmap.txt"))
INF = gdb.selected_inferior()


def ev(expr):
    return gdb.parse_and_eval(expr)


def count_of(array_symbol):
    """Element count. Arrays declared `extern T x[];` have no length in DWARF, so the
    byte size comes from the ELF symbol table (SIZES, passed in by jade.py dump)."""
    elem = int(ev(f"sizeof({array_symbol}[0])"))
    sizes = globals().get("SIZES", {})
    if array_symbol in sizes:
        return sizes[array_symbol] // elem
    return int(ev(f"sizeof({array_symbol})")) // elem


def decode_bytes(raw):
    out = []
    for b in raw:
        if b == 0xFF:
            break
        out.append(CHARMAP.get(b, ""))
    return "".join(out).strip()


def read_str_at(addr, maxlen=64):
    if addr == 0:
        return ""
    raw = bytes(INF.read_memory(addr, maxlen))
    return decode_bytes(raw)


def read_inline_str(value):
    """Decode a u8[] member such as speciesName."""
    addr = int(value.address)
    size = int(value.type.sizeof)
    return decode_bytes(bytes(INF.read_memory(addr, size)))


def enum_name(value):
    s = str(value)
    # gdb prints unknown values as plain ints, and packed enum fields fine.
    return s


_CONST_NAMES = {}


def const_name(enum_type, prefix, value):
    """The enumerator for value that starts with prefix (MOVE_, SPECIES_...).

    gdb prints the first enumerator with a value, and some are markers that share it:
    MOVES_COUNT_GEN2 = MOVE_FAKE_OUT, so (enum Move)252 prints as MOVES_COUNT_GEN2."""
    table = _CONST_NAMES.get(enum_type)
    if table is None:
        table = {}
        for f in gdb.lookup_type(enum_type).fields():
            if f.name.startswith(prefix) and not f.name.endswith("_COUNT"):
                table.setdefault(int(f.enumval), f.name)
        _CONST_NAMES[enum_type] = table
    return table.get(value) or enum_name(ev(f"({enum_type}){value}"))


def read_u16_list(ptr, terminator, limit=600):
    out = []
    addr = int(ptr)
    if addr == 0:
        return out
    raw = bytes(INF.read_memory(addr, limit * 2))
    for i in range(limit):
        v = raw[i * 2] | (raw[i * 2 + 1] << 8)
        if v == terminator:
            break
        out.append(v)
    return out


EVOLUTIONS_END = 0xFFFF


def read_evolutions(ptr):
    """[{method, param, target, conditions: [[condition, arg1, arg2, arg3], ...]}] as constant names."""
    out = []
    if int(ptr) == 0:
        return out
    cond_end = int(ev("CONDITIONS_END"))
    for k in range(32):
        e = ptr[k]
        method = int(e["method"])
        if method == EVOLUTIONS_END:
            break
        conds = []
        cp = e["params"]
        if int(cp) != 0:
            for j in range(16):
                c = cp[j]
                cond = int(c["condition"])
                if cond == cond_end:
                    break
                conds.append([str(ev(f"(enum EvolutionConditions){cond}")),
                              int(c["arg1"]), int(c["arg2"]), int(c["arg3"])])
        out.append({"method": str(ev(f"(enum EvolutionMethods){method}")),
                    "param": int(e["param"]),
                    "target": const_name("enum Species", "SPECIES_", int(e["targetSpecies"])),
                    "conditions": conds})
    return out


def main():
    data = {"species": [], "moves": [], "abilities": [], "items": [], "types": []}

    # ---- types
    for i in range(count_of("gTypesInfo")):
        t = ev(f"gTypesInfo[{i}]")
        data["types"].append({"id": i, "const": const_name("enum Type", "TYPE_", i),
                              "name": read_inline_str(t["name"])})

    # ---- moves
    n_moves = count_of("gMovesInfo")
    for i in range(n_moves):
        m = ev(f"gMovesInfo[{i}]")
        name = read_str_at(int(m["name"]))
        data["moves"].append({
            "id": i,
            "const": const_name("enum Move", "MOVE_", i),
            "name": name,
            "type": enum_name(m["type"]),
            "category": enum_name(m["category"]),
            "power": int(m["power"]),
            "accuracy": int(m["accuracy"]),
            "pp": int(m["pp"]),
            "priority": int(m["priority"]),
            "effect": enum_name(m["effect"]),
            "makesContact": bool(int(m["makesContact"])),
        })

    # ---- abilities
    for i in range(count_of("gAbilitiesInfo")):
        a = ev(f"gAbilitiesInfo[{i}]")
        data["abilities"].append({"id": i, "const": const_name("enum Ability", "ABILITY_", i),
                                  "name": read_inline_str(a["name"])})

    # ---- items
    for i in range(count_of("gItemsInfo")):
        it = ev(f"gItemsInfo[{i}]")
        data["items"].append({"id": i, "const": const_name("enum Item", "ITEM_", i),
                              "name": read_str_at(int(it["name"]))})

    # ---- species
    n_species = count_of("gSpeciesInfo")
    for i in range(n_species):
        s = ev(f"gSpeciesInfo[{i}]")
        base = [int(s[k]) for k in ("baseHP", "baseAttack", "baseDefense",
                                    "baseSpAttack", "baseSpDefense", "baseSpeed")]
        if sum(base) == 0:
            continue  # disabled / placeholder slot
        lvl = []
        p = int(s["levelUpLearnset"])
        if p:
            raw = bytes(INF.read_memory(p, 4 * 200))
            for k in range(200):
                mv = raw[k * 4] | (raw[k * 4 + 1] << 8)
                lv = raw[k * 4 + 2] | (raw[k * 4 + 3] << 8)
                if mv == LEVEL_UP_MOVE_END:
                    break
                lvl.append([lv, mv])
        flags = [f for f in ("isLegendary", "isRestrictedLegendary", "isSubLegendary", "isMythical", "isUltraBeast", "isMegaEvolution",
                             "isPrimalReversion", "isGigantamax", "isTeraForm",
                             "isAlolanForm", "isGalarianForm", "isHisuianForm",
                             "isPaldeanForm", "isTotem")
                 if f in [fld.name for fld in s.type.fields()] and int(s[f])]
        data["species"].append({
            "id": i,
            "const": const_name("enum Species", "SPECIES_", i),
            "name": read_inline_str(s["speciesName"]),
            "natDex": int(s["natDexNum"]),
            "types": [enum_name(s["types"][0]), enum_name(s["types"][1])],
            "base": dict(zip(["hp", "atk", "def", "spa", "spd", "spe"], base)),
            # const_name, not enum_name: ABILITY_TANGLED_FEET shares its value with ABILITIES_COUNT_GEN3.
            "abilities": [const_name("enum Ability", "ABILITY_", int(s["abilities"][k])) for k in range(3)],
            "levelUp": lvl,
            "teachable": read_u16_list(s["teachableLearnset"], MOVE_UNAVAILABLE),
            "eggMoves": read_u16_list(s["eggMoveLearnset"], MOVE_UNAVAILABLE),
            "flags": flags,
            "eggGroups": [enum_name(s["eggGroups"][k]) for k in range(2)],
            "genderRatio": int(s["genderRatio"]),
            "heldItems": [int(s["itemCommon"]), int(s["itemRare"])],
            "evolutions": read_evolutions(s["evolutions"]),
        })

    with open(globals().get("OUT", "gamedata.json"), "w", encoding="utf-8") as fh:
        json.dump(data, fh, ensure_ascii=False, indent=0)
    print(f"dumped {len(data['species'])} species, {len(data['moves'])} moves, "
          f"{len(data['abilities'])} abilities, {len(data['items'])} items")


main()

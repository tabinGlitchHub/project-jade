#!/usr/bin/env python3
"""Project Jade command-line toolkit.

Run from anywhere with the Windows Python (stdlib only):

    py jade/tools/jade.py <command> [options]

Commands
    build      Build the ROM inside WSL (incremental) and copy it to out/.
    sync       Copy changed files into the WSL build copy (build/check do this).
    check      Run the expansion's headless test suite (make check).
    dump       Regenerate jade/data/gamedata.json from the built ELF.
    learnset   Show what a species can learn, sorted for its better attack stat.
    validate   Check a .party / Showdown file: names, levels, move legality.
    pss-audit  Report trainer moves that no longer suit the mon after the
               physical/special split (Gen 3 type-based -> per-move category).
    apply      Insert/replace one trainer variant in trainers.party from a
               Showdown paste (header fields are copied from the Normal team).
    where      List every wild encounter slot for a species.
    route      List the encounter table of one map.
    placements Write jade/input/placements.json into the game (goal 3): wild and
               time-of-day tables, placed statics and gifts (`apply`, or `check`).
    soarpaint  Local page to redraw the soaring map's gap fill by hand (goal 13),
               with recommended tiles and patches; jade/input/soar_paint.json.
    mapedit    Local page to redraw, lengthen and add overworld maps (goal 25); drafts in jade/input/maps/.
    flows      Render the Mermaid flowcharts in jade/docs/flows/ to out/flows.html.
    quests     Local page to write quests (main, side, requests) and world encounters; `quests apply` puts them in the game.
    surfedit   Local page to fine-tune each Surf mount sprite (player position, erase/draw pixels, preview);
               --battle opens its battle sprite editor (front/back/icon pixels in the sprite's palette);
               --sky the Sky Trainers' rides on the soaring map (G13-o).
    play       Launch the built ROM in mGBA (--build, --battle, --rogue, --dexnav, --riki, --granite, --net, --meteor, --shelly, --hideout, --pillar, --sooto, --lisia, --soar, --lati, --deoxys, --bag, --evolve, --cozmo, --spacecenter, --briefing, --zinnia, --roar, --meteorrun, --ride, --space, --theta, --home, --fresh, --state FILE).
    shot       Headless screen captures: a boot ROM follows a steps file and each dump becomes a PNG in
               out/shots/<name>/ (e.g. `shot bag jade/tools/shot/bag_tm.txt`).

All game facts come from gamedata.json, which is dumped from the compiled ELF,
so they always match the build (configs, learnsets and move data included).
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]          # project-jade/ (repo root = decomp root)
JADE = ROOT / "jade"
SRC = ROOT                                          # decomp source (Windows view)
DATA_JSON = JADE / "data" / "gamedata.json"
PARTY_FILE = SRC / "src" / "data" / "trainers.party"
ENCOUNTERS = SRC / "src" / "data" / "wild_encounters.json"
OUT_DIR = ROOT / "out"
WSL_DISTRO = os.environ.get("JADE_WSL_DISTRO", "Ubuntu-24.04")
WSL_SRC = os.environ.get("JADE_WSL_SRC", "/root/jade-build/pokeemerald")  # Linux-fs build copy

# Gen 1-3: the TYPE decided physical vs special.
GEN3_PHYSICAL_TYPES = {"NORMAL", "FIGHTING", "FLYING", "POISON", "GROUND",
                       "ROCK", "BUG", "GHOST", "STEEL"}
# Damaging moves whose damage does not depend on the user's Atk/SpA, or that
# use a different stat on purpose. They are never "mismatched".
STAT_INDEPENDENT_EFFECTS = {
    "EFFECT_FIXED_HP_DAMAGE", "EFFECT_LEVEL_DAMAGE", "EFFECT_PSYWAVE",
    "EFFECT_SUPER_FANG", "EFFECT_ENDEAVOR", "EFFECT_COUNTER", "EFFECT_MIRROR_COAT",
    "EFFECT_METAL_BURST", "EFFECT_OHKO", "EFFECT_SHEER_COLD", "EFFECT_FINAL_GAMBIT",
    "EFFECT_FOUL_PLAY", "EFFECT_BODY_PRESS", "EFFECT_BIDE", "EFFECT_PSYSHOCK",
    "EFFECT_PAIN_SPLIT", "EFFECT_GUARDIAN_OF_ALOLA", "EFFECT_RUINATION",
    "EFFECT_FIXED_PERCENT_DAMAGE", "EFFECT_SEISMIC_TOSS", "EFFECT_DRAGON_RAGE",
    "EFFECT_SONICBOOM", "EFFECT_PRESENT", "EFFECT_BEAT_UP", "EFFECT_SPIT_UP",
    "EFFECT_PHOTON_GEYSER", "EFFECT_SHELL_SIDE_ARM", "EFFECT_TERA_BLAST",
}
STAT_LABEL = {"hp": "HP", "atk": "Atk", "def": "Def", "spa": "SpA", "spd": "SpD", "spe": "Spe"}
NATURE_MODS = {  # nature: (boosted, lowered)
    "LONELY": ("atk", "def"), "BRAVE": ("atk", "spe"), "ADAMANT": ("atk", "spa"),
    "NAUGHTY": ("atk", "spd"), "BOLD": ("def", "atk"), "RELAXED": ("def", "spe"),
    "IMPISH": ("def", "spa"), "LAX": ("def", "spd"), "TIMID": ("spe", "atk"),
    "HASTY": ("spe", "def"), "JOLLY": ("spe", "spa"), "NAIVE": ("spe", "spd"),
    "MODEST": ("spa", "atk"), "MILD": ("spa", "def"), "QUIET": ("spa", "spe"),
    "RASH": ("spa", "spd"), "CALM": ("spd", "atk"), "GENTLE": ("spd", "def"),
    "SASSY": ("spd", "spe"), "CAREFUL": ("spd", "spa"),
}


# ----------------------------------------------------------------- name rules
def to_const(prefix: str, s: str) -> str:
    """Mirror of trainerproc's fprint_constant (moves, items, abilities...)."""
    s = s.strip()
    if s.startswith(prefix + "_"):
        return s
    out = []
    for c in s:
        if c.isascii() and c.isalnum():
            out.append(c.upper())
        elif c in "'’":
            continue
        else:
            out.append("_")
    return f"{prefix}_{''.join(out) or 'NONE'}"


def species_const(s: str) -> str:
    """Mirror of trainerproc's fprint_species."""
    s = s.strip()
    if s.startswith("SPECIES_"):
        return s
    out, underscore = [], False
    for c in s:
        if c.isascii() and c.isalnum():
            if underscore:
                out.append("_")
            underscore = False
            out.append(c.upper())
        elif c in "'%’":
            continue
        elif c == "♂":
            underscore = False
            out.append("_M")
        elif c == "♀":
            underscore = False
            out.append("_F")
        elif c == "é":
            if underscore:
                out.append("_")
            underscore = False
            out.append("E")
        else:
            underscore = True
    return "SPECIES_" + ("".join(out) or "NONE")


# ------------------------------------------------------------------ game data
class GameData:
    def __init__(self, path: Path = DATA_JSON):
        if not path.exists():
            sys.exit(f"{path} is missing: run `py jade/tools/jade.py dump` after a build.")
        raw = json.loads(path.read_text(encoding="utf-8"))
        self.moves = {m["id"]: m for m in raw["moves"]}
        self.move_by_const = {m["const"]: m for m in raw["moves"]}
        self.species = {s["id"]: s for s in raw["species"]}
        self.species_by_const = {s["const"]: s for s in raw["species"]}
        self.prevos: dict[str, list[str]] = {}          # species const -> the species that evolve into it
        for s in raw["species"]:
            for e in s.get("evolutions") or []:
                if s["const"] not in self.prevos.setdefault(e["target"], []):
                    self.prevos[e["target"]].append(s["const"])
        self.abilities = {a["const"]: a for a in raw["abilities"]}
        self.ability_by_id = {a["id"]: a for a in raw["abilities"]}
        self.items = {i["const"]: i for i in raw["items"]}
        # Aliases (e.g. MOVE_THUNDERPUNCH) resolve through the constant headers.
        self.aliases = self._load_aliases()

    def _load_aliases(self) -> dict[str, str]:
        aliases: dict[str, str] = {}
        pat = re.compile(r"^\s*((?:MOVE|SPECIES|ITEM|ABILITY)_\w+)\s*=\s*((?:MOVE|SPECIES|ITEM|ABILITY)_\w+)\s*,")
        for hdr in ("moves.h", "species.h", "items.h", "abilities.h"):
            p = SRC / "include" / "constants" / hdr
            if p.exists():
                for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
                    m = pat.match(line)
                    if m:
                        aliases[m.group(1)] = m.group(2)
        return aliases

    def resolve(self, const: str) -> str:
        seen = 0
        while const in self.aliases and seen < 5:
            const, seen = self.aliases[const], seen + 1
        return const

    def move(self, name: str) -> dict | None:
        return self.move_by_const.get(self.resolve(to_const("MOVE", name)))

    def spec(self, name: str) -> dict | None:
        return self.species_by_const.get(self.resolve(species_const(name)))

    def ability_ok(self, sp: dict, name: str) -> bool:
        c = self.resolve(to_const("ABILITY", name))
        return c in sp["abilities"]

    def item(self, name: str) -> dict | None:
        return self.items.get(self.resolve(to_const("ITEM", name)))

    # ---- learnsets
    def base_form_chain(self, sp: dict) -> list[dict]:
        """The species itself, then every earlier stage. Egg moves live on the base of the family
        (Dragon Dance is in Larvitar's list, not Tyranitar's), so they must come from the chain."""
        chain, stack = [sp], list(self.prevos.get(sp["const"], []))
        seen = {sp["const"]}
        while stack:
            c = stack.pop()
            if c in seen or c not in self.species_by_const:
                continue
            seen.add(c)
            chain.append(self.species_by_const[c])
            stack.extend(self.prevos.get(c, []))
        return chain

    def legal_moves(self, sp: dict, level: int) -> dict[int, str]:
        """move id -> how it is learned (level-up <= level, TM/tutor, egg), earlier stages included.
        Same rules as the team page's learnMap (jade/tools/teams/index.html)."""
        how: dict[int, str] = {}
        chain = self.base_form_chain(sp)
        for lv, mv in sp["levelUp"]:
            if lv <= level and mv not in how:
                how[mv] = f"Lv{lv}" if lv else "Evo"
        for mv in sp["teachable"]:
            how.setdefault(mv, "TM/Tutor")
        for pre in chain[1:]:
            for lv, mv in pre["levelUp"]:
                if 0 < lv <= level:
                    how.setdefault(mv, f"{pre['name']} Lv{lv}")
            for mv in pre["teachable"]:
                how.setdefault(mv, f"{pre['name']} TM/Tutor")
        for s in chain:
            for mv in s["eggMoves"]:
                how.setdefault(mv, "Egg" if s is sp else f"{s['name']} egg")
        return how

    def default_moves(self, sp: dict, level: int) -> list[int]:
        """Replicates GiveBoxMonInitialMoveset (no moves listed in .party)."""
        moves: list[int] = []
        for lv, mv in sp["levelUp"]:
            if lv > level:
                break
            if lv == 0 or mv in moves:
                continue
            if len(moves) < 4:
                moves.append(mv)
            else:
                moves = moves[1:] + [mv]
        return moves


def offense_profile(sp: dict, nature: str | None = None, evs: dict | None = None) -> tuple[str, float]:
    """Return ('atk'|'spa'|'mixed', ratio of better to worse)."""
    atk, spa = float(sp["base"]["atk"]), float(sp["base"]["spa"])
    if nature and nature.upper() in NATURE_MODS:
        up, down = NATURE_MODS[nature.upper()]
        atk *= 1.1 if up == "atk" else 0.9 if down == "atk" else 1.0
        spa *= 1.1 if up == "spa" else 0.9 if down == "spa" else 1.0
    if evs:
        atk += evs.get("atk", 0) / 8
        spa += evs.get("spa", 0) / 8
    hi, lo = max(atk, spa), max(1.0, min(atk, spa))
    ratio = hi / lo
    if ratio < 1.15:
        return "mixed", ratio
    return ("atk" if atk > spa else "spa"), ratio


def move_side(mv: dict) -> str | None:
    cat = mv["category"]
    if cat.endswith("PHYSICAL"):
        return "atk"
    if cat.endswith("SPECIAL"):
        return "spa"
    return None


def gen3_side(mv: dict) -> str | None:
    if move_side(mv) is None:
        return None
    t = mv["type"].replace("TYPE_", "")
    return "atk" if t in GEN3_PHYSICAL_TYPES else "spa"


# --------------------------------------------------------------- party parser
@dataclass
class Mon:
    species: str
    nickname: str | None = None
    gender: str | None = None
    item: str | None = None
    attrs: dict[str, str] = field(default_factory=dict)
    moves: list[str] = field(default_factory=list)
    line: int = 0

    @property
    def level(self) -> int | None:
        v = self.attrs.get("Level")
        return int(v) if v and v.strip().isdigit() else None

    def evs(self) -> dict[str, int]:
        return parse_stat_spread(self.attrs.get("EVs", ""))


@dataclass
class Trainer:
    tid: str
    header: dict[str, str]
    mons: list[Mon]
    line: int
    header_lines: list[str] = field(default_factory=list)

    @property
    def difficulty(self) -> str:
        return self.header.get("Difficulty", "Normal").strip()


STAT_KEYS = {"hp": "hp", "atk": "atk", "def": "def", "spa": "spa", "spd": "spd", "spe": "spe"}


def parse_stat_spread(s: str) -> dict[str, int]:
    out = {}
    for part in s.split("/"):
        m = re.match(r"\s*(\d+)\s+(\w+)", part)
        if m and m.group(2).lower() in STAT_KEYS:
            out[STAT_KEYS[m.group(2).lower()]] = int(m.group(1))
    return out


SPECIES_LINE = re.compile(
    r"^(?P<a>[^@()]+?)\s*(?:\((?P<b>[^()]+)\))?\s*(?:\((?P<g>[MF])\))?\s*(?:@\s*(?P<item>.+))?\s*$")


def parse_species_line(line: str) -> tuple[str, str | None, str | None, str | None]:
    m = SPECIES_LINE.match(line.strip())
    if not m:
        return line.strip(), None, None, None
    a, b, g, item = m.group("a"), m.group("b"), m.group("g"), m.group("item")
    if b and b not in ("M", "F"):
        species, nick = b.strip(), a.strip()
    else:
        species, nick = a.strip(), None
        if b in ("M", "F"):
            g = b
    return species, nick, g, (item.strip() if item else None)


def strip_comments(text: str) -> str:
    # Keep line numbers stable: replace comment bodies with equal newlines.
    return re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)


def parse_party(text: str, default_tid: str | None = None) -> list[Trainer]:
    """Parse .party text. A bare Showdown paste becomes one Trainer(default_tid)."""
    lines = strip_comments(text).splitlines()
    trainers: list[Trainer] = []
    cur: Trainer | None = None
    block: list[tuple[int, str]] = []

    def flush_block():
        nonlocal block
        if not block or cur is None:
            block = []
            return
        first_no, first = block[0]
        is_header = cur.mons == [] and not cur.header_lines_done  # type: ignore[attr-defined]
        if is_header and all(":" in l and not l.startswith("- ") for _, l in block) \
                and not SPECIES_LINE_HINT.search(first):
            for _, l in block:
                k, v = l.split(":", 1)
                cur.header[k.strip()] = v.strip()
                cur.header_lines.append(l)
        else:
            sp, nick, g, item = parse_species_line(first)
            mon = Mon(sp, nick, g, item, line=first_no)
            for no, l in block[1:]:
                if l.startswith("-"):
                    mon.moves.append(l[1:].strip())
                elif re.match(r"^\w+\s+Nature\s*$", l):
                    mon.attrs["Nature"] = l.split()[0]
                elif ":" in l:
                    k, v = l.split(":", 1)
                    mon.attrs[k.strip()] = v.strip()
            cur.mons.append(mon)
        cur.header_lines_done = True  # type: ignore[attr-defined]
        block = []

    for no, raw in enumerate(lines, 1):
        line = raw.strip()
        m = re.match(r"^===\s*(\S+)\s*===\s*$", line)
        if m:
            flush_block()
            cur = Trainer(m.group(1), {}, [], no)
            cur.header_lines_done = False  # type: ignore[attr-defined]
            trainers.append(cur)
            continue
        if not line:
            flush_block()
            continue
        if cur is None:
            cur = Trainer(default_tid or "TRAINER_PASTE", {}, [], no)
            cur.header_lines_done = True  # type: ignore[attr-defined]
            trainers.append(cur)
        block.append((no, line))
    flush_block()
    return trainers


# A header block never has these; a species line can ("Abra @ Twisted Spoon").
SPECIES_LINE_HINT = re.compile(r"@|\((?:M|F)\)")


# ------------------------------------------------------------------- checking
@dataclass
class Issue:
    level: str  # ERROR / WARN / INFO
    where: str
    msg: str

    def __str__(self):
        return f"[{self.level}] {self.where}: {self.msg}"


def check_mon(gd: GameData, mon: Mon, where: str) -> list[Issue]:
    issues: list[Issue] = []
    sp = gd.spec(mon.species)
    if not sp:
        return [Issue("ERROR", where, f"unknown species '{mon.species}' -> {species_const(mon.species)}")]
    lvl = mon.level
    if lvl is None:
        issues.append(Issue("ERROR", where, "no 'Level:' line (trainerproc would default to 100)"))
        lvl = 100
    if mon.item and not gd.item(mon.item):
        issues.append(Issue("ERROR", where, f"unknown item '{mon.item}'"))
    ab = mon.attrs.get("Ability")
    if ab and not gd.ability_ok(sp, ab):
        names = ", ".join(sorted({a for a in sp["abilities"] if a != "ABILITY_NONE"}))
        issues.append(Issue("WARN", where, f"{sp['name']} cannot normally have '{ab}' (has: {names})"))
    nat = mon.attrs.get("Nature")
    if nat and nat.upper() not in NATURE_MODS and nat.upper() not in (
            "HARDY", "DOCILE", "SERIOUS", "BASHFUL", "QUIRKY"):
        issues.append(Issue("ERROR", where, f"unknown nature '{nat}'"))
    if "Tera Type" in mon.attrs:
        issues.append(Issue("WARN", where, "has 'Tera Type' (makes the trainer Terastallize)"))
    if len(mon.moves) > 4:
        issues.append(Issue("ERROR", where, f"{len(mon.moves)} moves (max 4)"))
    legal = gd.legal_moves(sp, lvl)
    for mname in mon.moves:
        if "[" in mname:
            issues.append(Issue("ERROR", where, f"'{mname}': drop the [Type]; Hidden Power type comes from IVs"))
            continue
        mv = gd.move(mname)
        if not mv:
            issues.append(Issue("ERROR", where, f"unknown move '{mname}' -> {to_const('MOVE', mname)}"))
            continue
        if mv["id"] not in legal:
            later = [lv for lv, m in sp["levelUp"] if m == mv["id"]]
            hint = f" (learns it at Lv{later[0]})" if later else ""
            issues.append(Issue("WARN", where, f"{sp['name']} Lv{lvl} can't learn {mv['name']} legally{hint}"))
    return issues


# ------------------------------------------------------------------- commands
def wsl(cmd: str, check=True) -> int:
    full = ["wsl", "-d", WSL_DISTRO, "-u", "root", "--", "bash", "-lc", cmd]
    print(f"$ {cmd}", flush=True)
    rc = subprocess.call(full)
    if check and rc != 0:
        sys.exit(rc)
    return rc


def win_to_wsl(p: Path) -> str:
    s = str(p.resolve()).replace("\\", "/")
    return f"/mnt/{s[0].lower()}{s[2:]}"


def wsl_out(cmd: str, data: bytes | None = None) -> tuple[int, bytes]:
    full = ["wsl", "-d", WSL_DISTRO, "-u", "root", "--", "bash", "-c", cmd]
    r = subprocess.run(full, input=data, capture_output=True)
    if r.returncode != 0 and r.stderr:
        return r.returncode, r.stdout + r.stderr
    return r.returncode, r.stdout


def git_win(*args: str) -> bytes:
    return subprocess.check_output(["git", "-C", str(SRC), *args])


SYNC_STATE = JADE / "data" / "sync_state.json"


def dirty_paths() -> set[str]:
    """Paths that differ from HEAD on Windows (modified, staged, untracked, deleted)."""
    out = git_win("status", "--porcelain=v1", "-z", "-uall").decode("utf-8", "replace")
    parts = out.split("\0")
    paths: set[str] = set()
    i = 0
    while i < len(parts):
        entry = parts[i]
        i += 1
        if len(entry) < 4:
            continue
        status, path = entry[:2], entry[3:]
        paths.add(path)
        if "R" in status or "C" in status:  # rename/copy: next field is the old path
            if i < len(parts):
                paths.add(parts[i])
            i += 1
    return paths


def sync() -> None:
    """Make the Linux-fs build copy match the Windows tree, touching only changed files.

    The WSL copy is a git clone. HEAD is moved to the Windows HEAD, then every path that is
    (or was, at the last sync) dirty on Windows is compared by SHA-1 and copied only if its
    content differs. Unchanged files keep their mtimes, so make stays incremental.
    """
    import hashlib
    import io
    import tarfile

    win_src = win_to_wsl(SRC)
    head = git_win("rev-parse", "HEAD").decode().strip()
    rc, _ = wsl_out(f"test -d {WSL_SRC}/.git")
    if rc != 0:
        print(f"creating build copy at {WSL_DISTRO}:{WSL_SRC} (one-time git clone)...", flush=True)
        rc, out = wsl_out(f"mkdir -p $(dirname {WSL_SRC}) && git clone -q --no-checkout {win_src} {WSL_SRC} "
                          f"&& cd {WSL_SRC} && git config core.autocrlf false && git checkout -q --detach {head}")
        if rc != 0:
            sys.exit(f"clone failed: {out.decode(errors='replace')}")
    state = json.loads(SYNC_STATE.read_text()) if SYNC_STATE.exists() else {}

    rc, out = wsl_out(f"git -C {WSL_SRC} rev-parse HEAD")
    rc_files, _ = wsl_out(f"test -f {WSL_SRC}/Makefile")
    if out.decode().strip() != head or rc_files != 0:
        print(f"moving build copy to {head[:10]}...", flush=True)
        rc, out = wsl_out(f"cd {WSL_SRC} && git fetch -q {win_src} {head} && git checkout -q -f --detach {head}")
        if rc != 0:
            sys.exit(f"git fetch/checkout in WSL failed: {out.decode(errors='replace')}")

    now_dirty = dirty_paths()
    candidates = sorted(now_dirty | set(state.get("dirty", [])))
    to_check, to_delete = [], []
    local_hash = {}
    for rel in candidates:
        p = SRC / rel
        if p.is_file():
            local_hash[rel] = hashlib.sha1(p.read_bytes()).hexdigest()
            to_check.append(rel)
        elif not p.exists():
            to_delete.append(rel)

    remote_hash: dict[str, str] = {}
    if to_check:
        listing = "\0".join(to_check).encode()
        _, out = wsl_out(f"cd {WSL_SRC} && xargs -0 sha1sum -- 2>/dev/null", listing)
        for line in out.decode("utf-8", "replace").splitlines():
            h, _, rel = line.partition("  ")
            remote_hash[rel] = h
    to_copy = [r for r in to_check if remote_hash.get(r) != local_hash[r]]

    if to_copy:
        buf = io.BytesIO()
        with tarfile.open(fileobj=buf, mode="w") as tar:
            for rel in to_copy:
                tar.add(str(SRC / rel), arcname=rel)
        rc, out = wsl_out(f"tar -x -m -C {WSL_SRC} -f -", buf.getvalue())
        if rc != 0:
            sys.exit(f"copy into WSL failed: {out.decode(errors='replace')}")
    if to_delete:
        wsl_out(f"cd {WSL_SRC} && xargs -0 rm -f --", "\0".join(to_delete).encode())

    SYNC_STATE.parent.mkdir(parents=True, exist_ok=True)
    SYNC_STATE.write_text(json.dumps({"head": head, "dirty": sorted(now_dirty)}, indent=1))
    print(f"synced: {len(to_copy)} file(s) copied, {len(to_delete)} deleted "
          f"({len(candidates)} dirty path(s) checked)", flush=True)


def cmd_sync(a):
    sync()


def report_ability_fixes() -> bool:
    """Trainer Pokémon naming an ability their species lost get the best legal one (ability_fix.py).
    Writes trainers.json and trainers.party; True when it changed anything."""
    sys.path.insert(0, str(JADE / "tools"))
    import ability_fix
    fixes = ability_fix.run(write=True)
    for c in fixes:
        print(f"ability fix: {ability_fix.describe(c)}")
        if c["review"]:
            print(f"    review: {c['review']}")
    if fixes:
        print(f"{len(fixes)} trainer ability fix(es), listed in jade/reports/ability_fixes.md"
              + ("; reload the trainers page if it is open" if any(c["src"] == "trainers.json" for c in fixes) else ""))
    return bool(fixes)


def cmd_build(a):
    jobs = a.jobs or os.cpu_count() or 4
    flags = "DINFO=1" + (" RELEASE=1" if a.release else "")
    for attempt in (1, 2):
        sync()
        if a.clean and attempt == 1:
            wsl(f"cd {WSL_SRC} && make clean", check=False)
        # Project Jade: the options screen shows the build's commit (src/option_menu.c); rewritten only when it changes.
        bid = subprocess.run(["git", "rev-parse", "--short", "HEAD"], capture_output=True, text=True, cwd=ROOT).stdout.strip() or "dev"
        line = f'#define JADE_BUILD_ID "{bid}"'
        wsl(f"cd {WSL_SRC} && (grep -qxF '{line}' include/jade_build_id.h 2>/dev/null || echo '{line}' > include/jade_build_id.h)")
        wsl(f"cd {WSL_SRC} && make -j{jobs} {flags}")
        OUT_DIR.mkdir(exist_ok=True)
        out_win = win_to_wsl(OUT_DIR)
        if a.release:
            # Project Jade (user 2026-12-31): the ROM to play has no debug menus (DISABLED_ON_RELEASE in
            # include/config/debug.h); out/project-jade.gba stays the dev build that the play/shot boots use.
            wsl(f"cp {WSL_SRC}/pokeemerald-release.gba {out_win}/project-jade-release.gba")
            print(f"ROM: {OUT_DIR / 'project-jade-release.gba'} (release: no debug menus)")
            return
        wsl(f"cp {WSL_SRC}/pokeemerald.gba {out_win}/project-jade.gba && "
            f"cp {WSL_SRC}/pokeemerald.elf {out_win}/project-jade.elf && "
            f"(cp {WSL_SRC}/pokeemerald.map {out_win}/project-jade.map 2>/dev/null || true)")
        print(f"ROM: {OUT_DIR / 'project-jade.gba'}")
        if a.no_dump:
            return
        cmd_dump(a)
        # The species' abilities are now the built ones: teams left with one their species lost are fixed,
        # and the ROM is built again with them (user, 2026-12-24).
        if attempt == 2 or not report_ability_fixes():
            return
        import teams
        try:
            teams.run(apply=True)
        except teams.ApplyError as e:
            sys.exit(f"trainers: {e}")
        print("rebuilding with the fixed teams")


def cmd_check(a):
    jobs = a.jobs or os.cpu_count() or 4
    filt = f" TESTS='{a.filter}'" if a.filter else ""
    sync()
    wsl(f"cd {WSL_SRC} && make check -j{jobs}{filt}")


def cmd_dump(a):
    DATA_JSON.parent.mkdir(parents=True, exist_ok=True)
    script = win_to_wsl(JADE / "tools" / "gdb_dump_gamedata.py")
    out = win_to_wsl(DATA_JSON)
    elf = f"{WSL_SRC}/pokeemerald.elf"
    charmap = f"{WSL_SRC}/charmap.txt"
    # Symbol byte sizes (for arrays whose DWARF type has no length).
    syms = ("gSpeciesInfo", "gMovesInfo", "gAbilitiesInfo", "gItemsInfo", "gTypesInfo")
    rc, out_nm = wsl_out(f"arm-none-eabi-nm -S {elf}")
    sizes = {}
    for line in out_nm.decode(errors="replace").splitlines():
        parts = line.split()
        if len(parts) == 4 and parts[3] in syms:
            sizes[parts[3]] = int(parts[1], 16)
    missing = [s for s in syms if s not in sizes]
    if missing:
        sys.exit(f"symbols not found in {elf}: {missing} (build first)")
    rc, res = wsl_out(f"gdb-multiarch -nx -batch -ex 'set pagination off' "
                      f"-ex \"python OUT='/tmp/gamedata.json'; CHARMAP='{charmap}'; SIZES={sizes!r}\" "
                      f"-x {script} {elf} && cp /tmp/gamedata.json {out}")
    text = res.decode(errors="replace").strip()
    print(text)
    if rc != 0 or "Error occurred" in text:
        sys.exit("dump failed")


def fmt_move(mv: dict, how: str = "", side: str | None = None) -> str:
    s = move_side(mv)
    cat = {"atk": "Phys", "spa": "Spec", None: "Status"}[s]
    mark = ""
    if side in ("atk", "spa") and s:
        mark = "  <- fits" if s == side else ""
    pw = mv["power"] or "-"
    return f"  {mv['name']:<16} {mv['type'][5:]:<9} {cat:<6} pow {pw!s:<4} acc {mv['accuracy'] or '-'!s:<4} {how}{mark}"


def cmd_learnset(a):
    gd = GameData()
    sp = gd.spec(a.species)
    if not sp:
        sys.exit(f"unknown species {a.species}")
    side, ratio = offense_profile(sp)
    b = sp["base"]
    print(f"{sp['name']} ({sp['const']})  {'/'.join(t[5:] for t in dict.fromkeys(sp['types']))}")
    print("  " + "  ".join(f"{STAT_LABEL[k]} {v}" for k, v in b.items()) + f"   -> {side} attacker (x{ratio:.2f})")
    print("  abilities: " + ", ".join(dict.fromkeys(x for x in sp["abilities"] if x != "ABILITY_NONE")))
    lvl = a.level or 100
    legal = gd.legal_moves(sp, lvl)
    groups = {"Level-up": [], "TM/Tutor": [], "Egg": []}
    for mid, how in legal.items():
        mv = gd.moves[mid]
        key = "TM/Tutor" if how == "TM/Tutor" else "Egg" if how == "Egg" else "Level-up"
        groups[key].append((mv, how))
    for g, lst in groups.items():
        if not lst:
            continue
        if g != "Level-up":
            lst.sort(key=lambda t: (move_side(t[0]) != side, -(t[0]["power"] or 0)))
        print(f"\n{g}{' (<= Lv%d)' % lvl if g == 'Level-up' and a.level else ''}:")
        for mv, how in lst:
            if a.damaging and not move_side(mv):
                continue
            print(fmt_move(mv, how if g == "Level-up" else "", side))
    if a.level:
        print("\nDefault trainer moveset at Lv%d: %s" % (lvl, ", ".join(gd.moves[m]["name"] for m in gd.default_moves(sp, lvl))))


def load_party_text(path: str) -> str:
    return Path(path).read_text(encoding="utf-8")


def cmd_validate(a):
    gd = GameData()
    trainers = parse_party(load_party_text(a.file), default_tid=a.trainer)
    issues: list[Issue] = []
    if a.trainer:  # an exact id, or a pattern like pss-audit's: 'TRAINER_(ROXANNE|BRAWLY)_1'
        trainers = [t for t in trainers if re.fullmatch(a.trainer, t.tid)]
    for t in trainers:
        if len(t.mons) > 6:
            issues.append(Issue("ERROR", t.tid, f"{len(t.mons)} Pokemon (max 6)"))
        for i, mon in enumerate(t.mons, 1):
            issues += check_mon(gd, mon, f"{t.tid}[{t.difficulty}] #{i} {mon.species} (line {mon.line})")
    shown = [x for x in issues if a.all or x.level != "INFO"]
    for x in shown:
        print(x)
    errs = sum(x.level == "ERROR" for x in issues)
    warns = sum(x.level == "WARN" for x in issues)
    print(f"\n{len(trainers)} trainer block(s); {errs} error(s), {warns} warning(s).")
    sys.exit(1 if errs else 0)


def audit_trainers(gd: GameData, trainers: list[Trainer], difficulty: str | None,
                   explicit_only: bool = False):
    rows = []
    for t in trainers:
        if difficulty and t.difficulty.lower() != difficulty.lower():
            continue
        for i, mon in enumerate(t.mons, 1):
            sp = gd.spec(mon.species)
            if not sp:
                continue
            lvl = mon.level or 100
            explicit = bool(mon.moves)
            if explicit_only and not explicit:
                continue
            mids = [gd.move(m)["id"] for m in mon.moves if gd.move(m)] if explicit else gd.default_moves(sp, lvl)
            side, ratio = offense_profile(sp, mon.attrs.get("Nature"), mon.evs())
            flipped, mismatched = [], []
            for mid in mids:
                mv = gd.moves[mid]
                ms = move_side(mv)
                if not ms or mv["effect"] in STAT_INDEPENDENT_EFFECTS:
                    continue
                if gen3_side(mv) != ms:
                    flipped.append(mv["name"])
                if side != "mixed" and ms != side:
                    mismatched.append(mv["name"])
            if flipped or mismatched:
                rows.append(dict(trainer=t.tid, diff=t.difficulty, slot=i, mon=sp["name"], level=lvl,
                                 side=side, ratio=ratio, explicit=explicit,
                                 moves=[gd.moves[m]["name"] for m in mids],
                                 flipped=flipped, mismatched=mismatched, sp=sp))
    return rows


def suggest(gd: GameData, sp: dict, level: int, side: str, current: list[str], n=3) -> list[str]:
    """Strongest same-side damaging moves it knows by level-up at this level."""
    stab = set(sp["types"])
    cands = []
    for lv, mid in sp["levelUp"]:
        if lv > level:
            continue
        mv = gd.moves[mid]
        if move_side(mv) != side or mv["name"] in current or mv["effect"] in STAT_INDEPENDENT_EFFECTS:
            continue
        score = (mv["power"] or 0) * (1.5 if mv["type"] in stab else 1.0) * ((mv["accuracy"] or 100) / 100)
        cands.append((score, mv["name"]))
    seen, out = set(), []
    for _, name in sorted(cands, reverse=True):
        if name not in seen:
            seen.add(name)
            out.append(name)
    return out[:n]


def cmd_pss_audit(a):
    gd = GameData()
    path = a.file or str(PARTY_FILE)
    trainers = parse_party(load_party_text(path))
    if a.trainer:
        trainers = [t for t in trainers if re.search(a.trainer, t.tid)]
    rows = audit_trainers(gd, trainers, a.difficulty, a.explicit_only)
    n_mismatch = sum(bool(r["mismatched"]) for r in rows)
    n_flip = sum(bool(r["flipped"]) for r in rows)
    lines = [f"# PSS audit of {Path(path).name}",
             "",
             f"Trainer Pokemon checked: {sum(len(t.mons) for t in trainers)}. "
             f"With moves whose category changed under the split: {n_flip}. "
             f"With a damaging move on their weaker attack stat: {n_mismatch}.",
             "",
             "Side = the stronger of base Atk/SpA (nature/EVs applied); 'mixed' when within 15%.",
             "'Default' = no moves listed, so the game picks the last 4 level-up moves.",
             "Suggestions are strongest same-side level-up moves at that level (STAB x1.5, accuracy weighted).",
             "",
             "| Trainer | Diff | # | Pokemon | Lv | Side | Moves | Changed by split | On weaker stat | Level-up options |",
             "|---|---|---|---|---|---|---|---|---|---|"]
    for r in rows:
        if a.mismatch_only and not r["mismatched"]:
            continue
        opts = suggest(gd, r["sp"], r["level"], r["side"], r["moves"]) if r["mismatched"] and r["side"] != "mixed" else []
        lines.append("| {trainer} | {diff} | {slot} | {mon} | {level} | {side} x{ratio:.2f} | {mv} | {fl} | {mm} | {op} |".format(
            mv=("" if r["explicit"] else "Default: ") + ", ".join(r["moves"]),
            fl=", ".join(r["flipped"]) or "-", mm=", ".join(r["mismatched"]) or "-",
            op=", ".join(opts) or "-", **r))
    text = "\n".join(lines) + "\n"
    if a.out:
        Path(a.out).parent.mkdir(parents=True, exist_ok=True)
        Path(a.out).write_text(text, encoding="utf-8", newline="\n")
        print(f"wrote {a.out}: {len(rows)} flagged Pokemon ({n_mismatch} mismatched)")
    else:
        sys.stdout.write(text)


def render_trainer(tid: str, header: dict[str, str], mons_text: str) -> str:
    order = ["Name", "Class", "Pic", "Gender", "Music", "Items", "Double Battle", "Battle Type",
             "AI", "Mugshot", "Starting Status", "Difficulty", "Party Size"]
    keys = [k for k in order if k in header] + [k for k in header if k not in order]
    head = "\n".join(f"{k}: {header[k]}" for k in keys)
    return f"=== {tid} ===\n{head}\n\n{mons_text.strip()}\n"


def cmd_apply(a):
    """Put a Showdown team into trainers.party as TRAINER x DIFFICULTY."""
    gd = GameData()
    paste = load_party_text(a.paste)
    blocks = parse_party(paste, default_tid=a.trainer)
    if len(blocks) != 1:
        sys.exit("the paste must hold exactly one team")
    team = blocks[0]
    tid = a.trainer or team.tid
    diff = a.difficulty or team.header.get("Difficulty", "Normal")
    issues = []
    for i, mon in enumerate(team.mons, 1):
        issues += check_mon(gd, mon, f"#{i} {mon.species}")
    for x in issues:
        print(x)
    if any(x.level == "ERROR" for x in issues) and not a.force:
        sys.exit("errors found: fix the paste (or use --force)")

    text = PARTY_FILE.read_text(encoding="utf-8")
    all_t = parse_party(text)
    normal = next((t for t in all_t if t.tid == tid and t.difficulty.lower() == "normal"), None)
    if not normal:
        sys.exit(f"{tid} has no Normal entry in trainers.party")
    header = dict(normal.header)
    header.update(team.header)
    if diff.lower() == "normal":
        header.pop("Difficulty", None)
    else:
        header["Difficulty"] = diff
    # Mon text: drop any "=== ... ===" / header lines from the paste.
    mon_lines = []
    started = False
    for line in strip_comments(paste).splitlines():
        if re.match(r"^\s*===", line):
            continue
        if not started:
            if not line.strip():
                continue
            if ":" in line and not SPECIES_LINE_HINT.search(line) and not team.mons:
                continue
            k = line.split(":", 1)[0].strip()
            if k in team.header:
                continue
            started = True
        mon_lines.append(line.rstrip())
    block = render_trainer(tid, header, "\n".join(mon_lines))

    # Replace an existing block for (tid, diff) or insert after the last variant of tid.
    pat = re.compile(r"^=== (\S+) ===\s*$", re.M)
    spans = []
    marks = list(pat.finditer(text))
    for i, m in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
        body = text[m.start():end]
        dm = re.search(r"^Difficulty:\s*(\S+)", body, re.M)
        spans.append((m.group(1), (dm.group(1) if dm else "Normal"), m.start(), end))
    target = next((s for s in spans if s[0] == tid and s[1].lower() == diff.lower()), None)
    if target:
        new = text[:target[2]] + block + "\n" + text[target[3]:].lstrip("\n")
        action = "replaced"
    else:
        last = [s for s in spans if s[0] == tid][-1]
        new = text[:last[3]].rstrip("\n") + "\n\n" + block + "\n" + text[last[3]:].lstrip("\n")
        action = "added"
    if a.dry_run:
        print(block)
        return
    PARTY_FILE.write_text(new, encoding="utf-8", newline="\n")
    print(f"{action} {tid} [{diff}] in {PARTY_FILE.relative_to(ROOT)}")


def load_encounters():
    return json.loads(ENCOUNTERS.read_text(encoding="utf-8"))


METHOD_LABEL = {"land_mons": "grass", "water_mons": "surf", "rock_smash_mons": "rock smash",
                "old_rod": "old rod", "good_rod": "good rod", "super_rod": "super rod"}


def encounter_tables():
    """Yield (map or label, method, [(species, pct, min_lv, max_lv)]) for every table.

    Fishing is split per rod (each rod's slots sum to 100%). Groups without their own
    'fields' (Battle Pyramid / Pike) use the main group's slot rates.
    """
    enc = load_encounters()
    groups = enc["wild_encounter_groups"]
    default_fields = next((g["fields"] for g in groups if "fields" in g), [])
    for g in groups:
        for e in g["encounters"]:
            where = e.get("map") or e["base_label"]
            time = next((t for t in ("Day", "Evening", "Night") if e["base_label"].endswith("_" + t)), None)
            if time:  # time-of-day table (G3-e); the plain table is morning and the fallback
                where = f"{where} ({time.lower()})"
            for f in g.get("fields", default_fields):
                tbl = e.get(f["type"])
                if not tbl:
                    continue
                rates, mons = f["encounter_rates"], tbl["mons"]
                parts = f.get("groups") or {f["type"]: list(range(len(rates)))}
                for method, slots in parts.items():
                    agg: dict[str, list] = {}
                    for i in slots:
                        if i >= len(mons):
                            continue
                        m = mons[i]
                        row = agg.setdefault(m["species"], [0, m["min_level"], m["max_level"]])
                        row[0] += rates[i]
                        row[1] = min(row[1], m["min_level"])
                        row[2] = max(row[2], m["max_level"])
                    rows = sorted(((sp, *v) for sp, v in agg.items()), key=lambda r: -r[1])
                    yield where, METHOD_LABEL.get(method, method), rows


def cmd_where(a):
    const = species_const(a.species)
    hits = []
    for where, method, rows in encounter_tables():
        for sp, pct, lo, hi in rows:
            if sp == const:
                hits.append(f"  {where:<40} {method:<11} {pct:>3}%  Lv{lo}-{hi}")
    print(f"{const}: found in {len(hits)} table(s)")
    print("\n".join(hits) if hits else "  (not in any wild encounter table; may still be a gift/static/evolution)")


def cmd_route(a):
    key = a.map.upper()
    if not key.startswith("MAP_"):
        key = "MAP_" + key
    found = False
    for where, method, rows in encounter_tables():
        if where.split(" (")[0] != key:
            continue
        found = True
        print(f"{key}  {method}:")
        for sp, pct, lo, hi in rows:
            print(f"    {sp:<26} {pct:>3}%  Lv{lo}-{hi}")
    if not found:
        sys.exit(f"no encounter table for {key}")
    pl = ROOT / "jade" / "input" / "placements.json"  # goal 27 stage 5: the seasons' swaps (G27-g)
    seasons = json.loads(pl.read_text(encoding="utf-8")).get("wild_seasons", {}) if pl.exists() else {}
    for season, maps in seasons.items():
        for method, swaps in maps.get(key, {}).items():
            for a, b in swaps.items():
                print(f"  {season}: {a} -> {b} ({METHOD_LABEL.get(method, method)}, every time of day)")


def cmd_avail(a):
    sys.path.insert(0, str(JADE / "tools"))
    import availability as av
    import placements_apply as pa
    w = av.World(DATA_JSON)
    # Wild tables are vanilla plus the placements (what `placements apply` writes into the game).
    res = av.analyse(w, pa.load_placements())
    if not pa.is_applied():
        print("note: jade/input/placements.json has changes the game doesn't have yet: run `jade.py placements apply`")
    out = JADE / "reports" / "availability.md"
    out.write_text(av.report(w, res), encoding="utf-8", newline="\n")
    base, _ = av.pool(w)
    have = sum(1 for s in base if s["const"] in res["how"])
    print(f"{have} of {len(base)} species obtainable; sheet: {out.relative_to(ROOT)}")


def cmd_placements(a):
    sys.path.insert(0, str(JADE / "tools"))
    import placements_apply as pa
    try:
        for line in pa.run(apply=a.action == "apply", placements_path=Path(a.file) if a.file else pa.PLACEMENTS):
            print(line)
    except pa.ApplyError as e:
        sys.exit(f"placements: {e}")
    if a.action == "apply":
        print("next: py jade/tools/jade.py build (and check)")


def cmd_placer(a):
    sys.path.insert(0, str(JADE / "tools"))
    import placer
    placer.serve(a.port, not a.no_open, a.file)


def cmd_soarpaint(a):
    sys.path.insert(0, str(JADE / "tools"))
    import soarpaint
    soarpaint.serve(a.port, not a.no_open, a.file)


def cmd_mapedit(a):
    sys.path.insert(0, str(JADE / "tools"))
    import mapedit
    mapedit.serve(a.port, not a.no_open)


def cmd_movepool(a):
    sys.path.insert(0, str(JADE / "tools"))
    import movepools
    movepools.serve(a.port, not a.no_open, a.file)


def cmd_tmgifts(a):
    sys.path.insert(0, str(JADE / "tools"))
    import tm_gifts
    for line in tm_gifts.run(a.action == "apply") or ["nothing to change"]:
        print(line)
    if a.action == "apply":
        print("next: py jade/tools/jade.py build (and check)")


def cmd_tutors(a):
    sys.path.insert(0, str(JADE / "tools"))
    import tutor_apply
    for line in tutor_apply.run(a.action == "apply") or ["nothing to change"]:
        print(line)
    if a.action == "apply":
        print("next: py jade/tools/jade.py build (and check)")


def cmd_tms(a):
    sys.path.insert(0, str(JADE / "tools"))
    import tm_list
    changed = tm_list.run(a.action == "apply")
    print(("changed: " if a.action == "apply" else "would change: ") + (", ".join(changed) or "nothing"))
    if changed and a.action == "apply":
        print("next: py jade/tools/jade.py build (and check)")


def cmd_tutor(a):
    sys.path.insert(0, str(JADE / "tools"))
    import tutors
    tutors.serve(a.port, not a.no_open, a.file)


def cmd_mail(a):
    sys.path.insert(0, str(JADE / "tools"))
    import mail
    if a.action:
        sys.exit(mail.run(a.action == "apply"))
    mail.serve(a.port, not a.no_open, a.file)


def cmd_quests(a):
    sys.path.insert(0, str(JADE / "tools"))
    if a.action:
        import quest_apply
        sys.exit(quest_apply.run(a.action == "apply"))
    import quests
    quests.serve(a.port, not a.no_open)


def cmd_surfedit(a):
    sys.path.insert(0, str(JADE / "tools"))
    import surfedit
    surfedit.serve(a.port, not a.no_open, "battle" if a.battle else "sky" if a.sky else "")


def cmd_movepools(a):
    sys.path.insert(0, str(JADE / "tools"))
    import movepools as mp
    try:
        changed = mp.run(apply=a.action == "apply", path=Path(a.file) if a.file else None)
    except mp.ApplyError as e:
        sys.exit(f"movepools: {e}")
    verb = "changed" if a.action == "apply" else "would change"
    print(f"{verb} {len(changed)} file(s)")
    for c in changed:
        print(f"    {c}")
    for w in mp.evo_warnings(Path(a.file) if a.file else None):
        print(f"warning: {w}")
    if a.action == "apply" and changed:
        print("next: py jade/tools/jade.py build (and check)")


def cmd_trainers(a):
    sys.path.insert(0, str(JADE / "tools"))
    import teams
    if a.action == "page":
        teams.serve(a.port, not a.no_open, a.file)
        return
    if a.action == "apply" and not a.file:
        report_ability_fixes()
    try:
        changed = teams.run(apply=a.action == "apply", path=Path(a.file) if a.file else None)
    except teams.ApplyError as e:
        sys.exit(f"trainers: {e}")
    verb = "changed" if a.action == "apply" else "would change"
    print(f"{verb} {len(changed)} team(s) in src/data/trainers.party")
    for c in changed:
        print(f"    {c}")
    if a.action == "apply":
        import weak_trainers
        if weak_trainers.write():
            print("    src/data/jade_weak_trainers.h (the weak trainers, G5-n)")
            changed = True
    if a.action == "apply" and changed:
        print("next: py jade/tools/jade.py build (and check)")


# --- flows -----------------------------------------------------------------------------

FLOWS_DIR = ROOT / "jade" / "docs" / "flows"


def _md_inline(text: str) -> str:
    import html
    parts = re.split(r"(`[^`]+`)", text)
    out = []
    for part in parts:
        if part.startswith("`") and part.endswith("`") and len(part) > 1:
            out.append(f"<code>{html.escape(part[1:-1])}</code>")
            continue
        s = html.escape(part, quote=False)
        s = re.sub(r"\*\*(.+?)\*\*", r"<b>\1</b>", s)
        # Links to other flow files jump to their section on the same page.
        s = re.sub(r"\[([^\]]+)\]\(([0-9][^)]*?)\.md\)", r'<a href="#\2">\1</a>', s)
        s = re.sub(r"\[([^\]]+)\]\(([^)]+)\)", r'<a href="\2">\1</a>', s)
        out.append(s)
    return "".join(out)


def _md_to_html(md: str) -> str:
    """Just enough Markdown for the flow files: headings, paragraphs, lists, tables, fences."""
    import html
    lines = md.split("\n")
    out, para, i = [], [], 0

    def flush():
        if para:
            out.append("<p>" + _md_inline(" ".join(para)) + "</p>")
            para.clear()

    while i < len(lines):
        line = lines[i]
        if line.startswith("```"):
            flush()
            lang = line[3:].strip()
            body = []
            i += 1
            while i < len(lines) and not lines[i].startswith("```"):
                body.append(lines[i])
                i += 1
            i += 1
            text = "\n".join(body)
            if lang == "mermaid":
                out.append(f'<pre class="mermaid">{html.escape(text)}</pre>')
            else:
                out.append(f"<pre><code>{html.escape(text)}</code></pre>")
            continue
        m = re.match(r"(#{1,6})\s+(.*)", line)
        if m:
            flush()
            n = len(m.group(1)) + 1  # the file title becomes h2 under the page's h1
            out.append(f"<h{min(n, 6)}>{_md_inline(m.group(2))}</h{min(n, 6)}>")
            i += 1
            continue
        if line.startswith("|"):
            flush()
            rows = []
            while i < len(lines) and lines[i].startswith("|"):
                cells = [c.strip() for c in lines[i].strip().strip("|").split("|")]
                if not all(re.fullmatch(r":?-+:?", c) for c in cells):
                    rows.append(cells)
                i += 1
            out.append("<table>")
            for r, cells in enumerate(rows):
                tag = "th" if r == 0 else "td"
                out.append("<tr>" + "".join(f"<{tag}>{_md_inline(c)}</{tag}>" for c in cells) + "</tr>")
            out.append("</table>")
            continue
        if re.match(r"\s*[-*]\s+", line):
            flush()
            out.append("<ul>")
            while i < len(lines) and lines[i].strip():
                item = re.match(r"\s*[-*]\s+(.*)", lines[i])
                if item:
                    out.append(f"<li>{_md_inline(item.group(1))}")
                else:  # continuation of the previous bullet
                    out[-1] += " " + _md_inline(lines[i].strip())
                i += 1
            out.append("</ul>")
            continue
        if not line.strip():
            flush()
        else:
            para.append(line.strip())
        i += 1
    flush()
    return "\n".join(out)


def cmd_flows(a):
    files = sorted(FLOWS_DIR.glob("*.md"), key=lambda p: (p.name != "README.md", p.name))
    if not files:
        sys.exit(f"no flow files in {FLOWS_DIR}")
    sections, toc = [], []
    for f in files:
        anchor = f.stem
        title = next((l.lstrip("# ").strip() for l in f.read_text(encoding="utf-8").splitlines()
                      if l.startswith("# ")), f.stem)
        toc.append(f'<a href="#{anchor}">{_md_inline(title)}</a>')
        sections.append(f'<section id="{anchor}">{_md_to_html(f.read_text(encoding="utf-8"))}</section>')
    page = f"""<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<title>Project Jade flows</title>
<style>
body{{font:15px/1.5 system-ui,sans-serif;margin:0;color:#212529}}
nav{{position:sticky;top:0;background:#f8f9fa;border-bottom:1px solid #dee2e6;padding:8px 24px}}
nav a{{margin-right:18px;color:#1971c2;text-decoration:none}}
main{{max-width:1200px;margin:0 auto;padding:0 24px 60px}}
section{{border-bottom:2px solid #dee2e6;padding-bottom:24px}}
table{{border-collapse:collapse;margin:12px 0}}
td,th{{border:1px solid #dee2e6;padding:4px 10px;text-align:left;vertical-align:top}}
th{{background:#f1f3f5}}
code{{background:#f1f3f5;padding:1px 4px;border-radius:3px;font-size:90%}}
pre code{{display:block;padding:10px;overflow-x:auto}}
pre.mermaid{{background:#fff;text-align:center}}
</style></head><body>
<nav>{''.join(toc)}</nav>
<main><h1>Project Jade flows</h1>
{''.join(sections)}
</main>
<script type="module">
import mermaid from "https://cdn.jsdelivr.net/npm/mermaid@11/dist/mermaid.esm.min.mjs";
// deterministicIds: the default ids come from Date.now(), so diagrams rendered within the
// same millisecond share ids and draw on top of each other.
mermaid.initialize({{startOnLoad:true, deterministicIds:true, flowchart:{{htmlLabels:true}}, securityLevel:"loose"}});
</script>
</body></html>
"""
    OUT_DIR.mkdir(exist_ok=True)
    target = OUT_DIR / "flows.html"
    target.write_text(page, encoding="utf-8", newline="\n")
    print(f"wrote {target.relative_to(ROOT)} ({len(files)} files)")
    if not a.no_open and hasattr(os, "startfile"):
        os.startfile(target)


# --- play ------------------------------------------------------------------------------

MGBA_DEFAULT = Path(r"C:\Program Files\mGBA\mGBA.exe")


def find_mgba() -> Path:
    for cand in (os.environ.get("MGBA"), shutil.which("mGBA"), str(MGBA_DEFAULT)):
        if cand and Path(cand).exists():
            return Path(cand)
    sys.exit("mGBA not found: install it, or set MGBA=<path to mGBA.exe>")


BOOT_MODE_SYMBOL = "gJadeDevBootMode"
BOOT_MODES = {"battle": 1, "rogue": 2, "dexnav": 3, "riki": 4, "soar": 5, "lati": 6, "surf": 7, "surf-blob": 9, "lisia": 10,
              "granite": 11, "net": 12, "meteor": 13, "shelly": 14,
              "hideout": 15, "pillar": 16, "lair": 45, "storm": 46, "birds": 47, "lugia": 48, "clouds": 49, "sky": 54, "mirage": 51, "deoxys": 17, "sooto": 8, "bag": 18, "evolve": 19, "cozmo": 20, "spacecenter": 21, "briefing": 22, "zinnia": 23, "roar": 24, "meteorrun": 25, "ride": 26, "space": 27, "theta": 28, "home": 29, "mail": 30, "holiday": 31, "sizes": 32, "newgame": 33, "quests": 34, "karp": 35, "daycare": 36, "megastones": 37, "rogues": 38, "woods": 39, "tree": 40, "omen": 41, "weathertail": 43, "givers": 44, "rainbow": 50, "surfrace": 52, "bushes": 55, "hooh": 53, "triple": 42}  # include/jade_dev.h JADE_DEV_BOOT_*
GBA_ROM_BASE = 0x08000000


def make_boot_rom(rom: Path, mode: str) -> Path:
    """Copy the ROM to project-jade-<mode>.gba with gJadeDevBootMode set (src/jade_dev.c).

    battle: boots straight into the debug menu's "Jade battle test". rogue: a new game at Oldale's west
    exit, set up for the rogue Zorua scenes (G10-a). dexnav: Route 102's tall grass with every species seen and
    DexNav ready (G14). soar and lati: the cleared game holding the champion title (G11, G13). riki: Route 106 at Riki's door (G12), the story
    just after the first sail to Dewford. granite: Route 106 below Granite Cave, rogue Zorua meeting 2 ahead (G10-d).
    lisia: Slateport below the north exit, Lisia's show ahead (goal 7). net: Slateport at the museum door, rogue Zorua
    meeting 3 ahead (G10-e). meteor: Meteor Falls 1F before the Magma scene, rogue Zorua meeting 4 after it (G10-f).
    shelly: the Weather Institute 1F below the stairs, Team Aqua inside, rogue Zorua meeting 5 upstairs (G10-g).
    hideout: the Magma Hideout 4F a few steps from Tabitha, rogue Zorua meeting 6 ahead (G10-h).
    pillar: Sky Pillar's summit one step below Rayquaza, rogue Zorua meeting 7 ahead (G10-i).
    clouds: Ever Grande as champion with the Eon Flute; soaring, the first rustling cloud comes at once, just ahead (G13-j).
    sky: Ever Grande as champion with the Eon Flute; soaring, the day's two Sky Trainers just ahead; the boot asks whether to leave the flyers in the PC (G13-o).
    mirage: Ever Grande as champion with the Eon Flute; the boot asks which type's Mirage spot is out today (G13-f).
    lugia: underwater on Route 126 with the three soaring birds caught: Lugia's shadow, then the trench north of Sootopolis (G19-s).
    birds: Route 125 in winter as champion with the Eon Flute; the boot asks for Articuno, Zapdos or Moltres, each soaring in its season (G19-r).
    hooh: Route 120 in the rain as champion with the Eon Flute and the Rainbow Wing; a step in the rain, then soar: Ho-Oh over Mt. Pyre (G13-m).
    storm: Route 134 below the storm cave's rock, always a thunderstorm: the lightning scene, the cave and its two Regis (G19-k).
    lair: Atlas' Lair below the braille wall, the party it asks for: the wall, then Regigigas (G19-k).
    sooto: Sootopolis as vanilla's Rayquaza scene ends, rogue Zorua meeting 8 starts (G10-j).
    deoxys: Route 101's grass, straight into a double battle to try Deoxys's Cosmic Reversion (G6-f).
    bag: Route 101 with a varied party, an egg, TMs and berries, to try the bag's party panel (G21).
    mail: Route 101 with the Mail Box, a Delibird delivery every 10 steps (G22).
    holiday: Oldale's Pokémon Center below the nurse, each talk the next holiday's gift (G22-e).
    sizes: Route 101, a party of fixed sizes, straight into a double battle against an XL Aggron and an S Natu (goal 23).
    newgame: the new-game settings steps, then Route 101 with the bag boot's party to try them (G24-c).
    evolve: Route 101, straight into a weak wild battle that takes Bulbasaur and Charmander to Lv16 (G21-d).
    cozmo: Route 114 below Meteor Falls, the game cleared, Prof. Cozmo's call one step away (G10-k, Theta chapter T1).
    spacecenter / briefing: the Space Center 1F below the stairs, with the sample to hand over (T2) / the briefing ahead (T3).
    zinnia: Sky Pillar 5F below the stairs, Zinnia waiting on the summit for her scene and battle (T4).
    roar: the same place, the chapter over, Kyogre and Groudon caught: the roar, then quest 4's Rayquaza (T9).
    meteorrun: Route 101 on Hard, straight into the meteor run; afterwards the damage taken, restarts and Nuggets, and another go (T5b).
    ride: Sky Pillar's summit below Zinnia, her battle won (PROVEN), a full party: talk to her for the PC choice, Rayquaza and the take-off (T5).
    space: Route 101, straight into the space cutscene (Mega Evolution, Dragon Ascent, Theta-Deoxys), then another go (T6).
    theta: Sky Pillar 5F, Rayquaza lent; the space cutscene and the Theta-Deoxys battle (optionally with no balls), then another go (T7).
    home: Sky Pillar's summit as after the catch: the way home on black, then the home scene (Zinnia, Rayquaza flies off, the Master Ball) (T8).
    Patching a copy, instead of a second compile, keeps it
    identical to the build it came from."""
    mapfile = rom.with_suffix(".map")
    if not mapfile.exists():
        sys.exit(f"no {mapfile.name}: run `jade build`")
    m = re.search(rf"^\s+0x([0-9a-fA-F]+)\s+{BOOT_MODE_SYMBOL}\s*$", mapfile.read_text(encoding="utf-8", errors="replace"), re.M)
    if not m:
        sys.exit(f"{BOOT_MODE_SYMBOL} is not in {mapfile.name}: rebuild with `jade build`")
    offset = int(m.group(1), 16) - GBA_ROM_BASE
    data = bytearray(rom.read_bytes())
    if not 0 <= offset < len(data) or data[offset] != 0:
        sys.exit(f"{BOOT_MODE_SYMBOL} at ROM offset {offset:#x} doesn't hold 0: {mapfile.name} and the ROM don't match")
    data[offset] = BOOT_MODES[mode]
    out = rom.with_name(f"{rom.stem}-{mode}.gba")
    out.write_bytes(data)
    return out


SHOT_TREE = os.environ.get("JADE_SHOT_TREE", "/root/jade-shot")  # another session shooting at once needs its own


def cmd_shot(a):
    """Headless screen captures: a patched copy of the WSL build tree boots in a test mode, follows a steps file
    (frame offsets from when the player first has control: key, dump, bag, exit) and prints VRAM, palettes and OAM
    to the mGBA log; jade/tools/shot/render_shot.py turns each dump into a PNG in out/shots/<name>/."""
    steps = Path(a.steps).resolve()
    if not steps.exists():
        sys.exit(f"no steps file {steps}")
    if a.boot not in BOOT_MODES:
        sys.exit("boot must be one of " + ", ".join(BOOT_MODES))
    name = a.name or steps.stem
    outdir = OUT_DIR / "shots" / name
    outdir.mkdir(parents=True, exist_ok=True)
    tools = win_to_wsl(ROOT / "jade" / "tools" / "shot")
    log = win_to_wsl(outdir) + "/shot.log"
    sync()
    rc = wsl(f"rm -f {SHOT_TREE}.log; rm -rf {SHOT_TREE} && cp -a {WSL_SRC} {SHOT_TREE} && cd {SHOT_TREE} && "
             f"python3 {tools}/patch_shot.py {SHOT_TREE} {BOOT_MODES[a.boot]} {win_to_wsl(steps)} && "
             f"make -j{os.cpu_count() or 4} DINFO=1 > /dev/null && "
             f"timeout 600 script -q -c './tools/mgba/mgba-rom-test -S 3 -R r0 -l 127 pokeemerald.gba' {SHOT_TREE}.log "
             f"> /dev/null 2>&1; cp {SHOT_TREE}.log {log}; grep -a JSHOT {SHOT_TREE}.log | tail -1", check=False)
    subprocess.call([sys.executable, str(ROOT / "jade" / "tools" / "shot" / "render_shot.py"),
                     str(outdir / "shot.log"), str(outdir), str(a.scale)])


def cmd_play(a):
    if a.build:
        cmd_build(argparse.Namespace(clean=False, release=False, no_dump=False, jobs=None))
    rom = OUT_DIR / "project-jade.gba"
    if not rom.exists():
        sys.exit("no ROM yet: run `jade build` (or `jade play --build`)")
    modes = [m for m in BOOT_MODES if getattr(a, m.replace("-", "_"))]
    if len(modes) > 1:
        sys.exit("pick one of " + ", ".join("--" + m for m in BOOT_MODES))
    if modes:
        rom = make_boot_rom(rom, modes[0])
    # mGBA loads the battery save next to the ROM: out/project-jade.sav (or project-jade-battle.sav, -rogue.sav,
    # -dexnav.sav, -riki.sav).
    sav = rom.with_suffix(".sav")
    if a.fresh and sav.exists():
        bak = sav.with_name(sav.name + ".bak")
        shutil.move(str(sav), str(bak))
        print(f"save moved to {bak.relative_to(ROOT)} (title screen will offer New Game only)")
    args = [str(find_mgba())]
    if a.state:
        state = Path(a.state).resolve()
        if not state.exists():
            sys.exit(f"no save state {state}")
        args += ["-t", str(state)]
    args.append(str(rom))
    subprocess.Popen(args, close_fds=True)
    print(f"mGBA: {rom.relative_to(ROOT)}" + (f" + state {a.state}" if a.state else ""))


def main():
    # Windows consoles default to cp1252, which can't print ♀/♂/é in species names.
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("build", help="build the ROM in WSL")
    p.add_argument("--clean", action="store_true")
    p.add_argument("--release", action="store_true", help="release build (LTO) -> out/project-jade-release.gba. Froze at every battle start (2026-12-31): do not send it; the plain build has no debug menus outside test boots")
    p.add_argument("--no-dump", action="store_true", help="skip refreshing gamedata.json")
    p.add_argument("-j", "--jobs", type=int)
    p.set_defaults(fn=cmd_build)

    p = sub.add_parser("check", help="run the test suite in WSL")
    p.add_argument("--filter", help="one test file (exact path ending in .c, e.g. test/save.c) or the start of a test name; a folder matches nothing")
    p.add_argument("-j", "--jobs", type=int)
    p.set_defaults(fn=cmd_check)

    p = sub.add_parser("sync", help="copy changed source files into the WSL build copy")
    p.set_defaults(fn=cmd_sync)

    p = sub.add_parser("dump", help="refresh jade/data/gamedata.json from the ELF")
    p.set_defaults(fn=cmd_dump)

    p = sub.add_parser("learnset", help="moves a species can learn")
    p.add_argument("species")
    p.add_argument("--level", type=int)
    p.add_argument("--damaging", action="store_true", help="hide status moves")
    p.set_defaults(fn=cmd_learnset)

    p = sub.add_parser("validate", help="check a .party or Showdown file")
    p.add_argument("file")
    p.add_argument("--trainer", help="trainer id for a bare Showdown paste / filter")
    p.add_argument("--all", action="store_true")
    p.set_defaults(fn=cmd_validate)

    p = sub.add_parser("pss-audit", help="trainer moves vs. physical/special split")
    p.add_argument("--file", help="party file (default: trainers.party)")
    p.add_argument("--trainer", help="regex on trainer id, e.g. 'ROXANNE|BRAWLY'")
    p.add_argument("--difficulty", default="Normal")
    p.add_argument("--mismatch-only", action="store_true")
    p.add_argument("--explicit-only", action="store_true",
                   help="skip mons with no moves listed (their moves depend on P_LVL_UP_LEARNSETS)")
    p.add_argument("--out", help="write a Markdown report here")
    p.set_defaults(fn=cmd_pss_audit)

    p = sub.add_parser("apply", help="insert a Showdown team as a trainer variant")
    p.add_argument("paste", help="text file with the Showdown team")
    p.add_argument("--trainer", help="TRAINER_XXX (or put '=== TRAINER_XXX ===' in the paste)")
    p.add_argument("--difficulty", help="Easy / Normal / Hard / ... (default: from paste or Normal)")
    p.add_argument("--dry-run", action="store_true")
    p.add_argument("--force", action="store_true")
    p.set_defaults(fn=cmd_apply)

    p = sub.add_parser("where", help="where a species appears in the wild")
    p.add_argument("species")
    p.set_defaults(fn=cmd_where)

    p = sub.add_parser("route", help="show one map's encounter table")
    p.add_argument("map", help="e.g. ROUTE101 or MAP_ROUTE101")
    p.set_defaults(fn=cmd_route)

    p = sub.add_parser("avail", help="goal 3: which species can be obtained, and how (jade/reports/availability.md)")
    p.set_defaults(fn=cmd_avail)
    p = sub.add_parser("placements", help="goal 3: write jade/input/placements.json into the game (wild tables, statics)")
    p.add_argument("action", choices=["apply", "check"], help="apply: write the files; check: only report")
    p.add_argument("--file", help="placements file to use instead of jade/input/placements.json")
    p.set_defaults(fn=cmd_placements)
    p = sub.add_parser("placer", help="goal 3: local web page to place Pokémon on the Hoenn map (jade/input/placements.json)")
    p.add_argument("--port", type=int, default=8765)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.add_argument("--file", help="placements file to use instead of jade/input/placements.json")
    p.set_defaults(fn=cmd_placer)
    p = sub.add_parser("movepool", help="goal 6: local web page to edit level-up, TM/tutor and egg moves (jade/input/movepools.json)")
    p.add_argument("--port", type=int, default=8766)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.add_argument("--file", help="movepools file to use instead of jade/input/movepools.json")
    p.set_defaults(fn=cmd_movepool)
    p = sub.add_parser("tms", help="goal 15: write the TM list (include/constants/tms_hms.h, src/data/jade_tm_items.h) from jade/input/tutor.json")
    p.add_argument("action", nargs="?", choices=["apply", "check"], default="check")
    p.set_defaults(fn=cmd_tms)
    p = sub.add_parser("tmgifts", help="goal 15: write the NPC TM gifts (data/scripts/jade_tm_gifts.inc and the NPC hooks) from jade/input/tutor.json")
    p.add_argument("action", nargs="?", choices=["apply", "check"], default="check")
    p.set_defaults(fn=cmd_tmgifts)
    p = sub.add_parser("tutors", help="goal 15: write the move tutors (data/scripts/jade_tutors.inc and their map objects) from jade/input/tutor.json")
    p.add_argument("action", nargs="?", choices=["apply", "check"], default="check")
    p.set_defaults(fn=cmd_tutors)
    p = sub.add_parser("mail", help="goal 22: local web page for Delibird's mail gifts (jade/input/mail.json); mail apply writes them into the game")
    p.add_argument("action", nargs="?", choices=["apply", "check"], help="without one: open the page")
    p.add_argument("--port", type=int, default=8773)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.add_argument("--file", help="gift file to use instead of jade/input/mail.json")
    p.set_defaults(fn=cmd_mail)
    p = sub.add_parser("quests", help="G19: local web page to write quests and world encounters (jade/input/quests.json); quests apply writes them into the game")
    p.add_argument("action", nargs="?", choices=["apply", "check"], help="without one: open the page")
    p.add_argument("--port", type=int, default=8772)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.set_defaults(fn=cmd_quests)
    p = sub.add_parser("surfedit", help="goal 16: local web page to move the player and touch up pixels on each Surf mount sprite (jade/input/surf_edits.json); /battle edits battle sprites; /sky the Sky Trainers' rides (G13-o)")
    p.add_argument("--port", type=int, default=8771)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.add_argument("--battle", action="store_true", help="open the battle sprite editor (front/back/icon pixels, G6-f: Theta Deoxys)")
    p.add_argument("--sky", action="store_true", help="open the Sky Trainer rides editor (G13-o: the trainer on their ace, per direction)")
    p.set_defaults(fn=cmd_surfedit)
    p = sub.add_parser("tutor", help="goal 15: local web page to choose the move tutor's extra moves (jade/input/tutor.json)")
    p.add_argument("--port", type=int, default=8769)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.add_argument("--file", help="tutor file to use instead of jade/input/tutor.json")
    p.set_defaults(fn=cmd_tutor)
    p = sub.add_parser("movepools", help="goal 6: write jade/input/movepools.json into gen_6.h, egg_moves.h, all_learnables.json")
    p.add_argument("action", choices=["apply", "check"], help="apply: write the files; check: only report")
    p.add_argument("--file", help="movepools file to use instead of jade/input/movepools.json")
    p.set_defaults(fn=cmd_movepools)
    p = sub.add_parser("trainers", help="goal 5: local web page to build trainer teams per tier (jade/input/trainers.json); "
                                        "'apply' writes them into trainers.party")
    p.add_argument("action", nargs="?", default="page", choices=["page", "apply", "check"],
                   help="page (default): open the editor; apply: write trainers.party; check: only report")
    p.add_argument("--port", type=int, default=8767)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.add_argument("--file", help="teams file to use instead of jade/input/trainers.json")
    p.set_defaults(fn=cmd_trainers)
    p = sub.add_parser("soarpaint", help="goal 13: local web page to redraw the soaring map's gap fill by hand "
                                         "(jade/input/soar_paint.json)")
    p.add_argument("--port", type=int, default=8768)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.add_argument("--file", help="paint file to use instead of jade/input/soar_paint.json")
    p.set_defaults(fn=cmd_soarpaint)
    p = sub.add_parser("mapedit", help="goal 25: local web page to redraw, lengthen and add overworld maps (drafts in jade/input/maps/)")
    p.add_argument("--port", type=int, default=8774)
    p.add_argument("--no-open", action="store_true", help="don't open a browser")
    p.set_defaults(fn=cmd_mapedit)
    p = sub.add_parser("play", help="launch the built ROM in mGBA (quick test: KNOWLEDGE.md)")
    p.add_argument("--build", action="store_true", help="build first")
    p.add_argument("--battle", action="store_true",
                   help="boot straight into the test battle (out/project-jade-battle.gba, made from the built ROM)")
    p.add_argument("--rogue", action="store_true",
                   help="new game at Oldale's west exit for the rogue Zorua scenes (out/project-jade-rogue.gba)")
    p.add_argument("--dexnav", action="store_true",
                   help="new game in Route 102's tall grass, every species seen, DexNav ready (out/project-jade-dexnav.gba)")
    p.add_argument("--soar", action="store_true",
                   help="new game outside the League, game cleared, every place visited, the Eon Flute (goal 13)")
    p.add_argument("--lati", action="store_true",
                   help="new game on Route 118 below Steven's ledge, game cleared, the Lati scene ahead (goal 13)")
    p.add_argument("--surf-blob", action="store_true", help="as --surf with the old blue blob (halo hunt)")
    p.add_argument("--surf", action="store_true",
                   help="new game on Route 119's pool below a waterfall, all badges, six Pokémon to try as Surf mounts (goal 16)")
    p.add_argument("--riki", action="store_true",
                   help="new game on Route 106 at Riki's door, just after the first sail to Dewford (out/project-jade-riki.gba)")
    p.add_argument("--granite", action="store_true",
                   help="new game on Route 106 below Granite Cave, rogue Zorua meeting 2 ahead (out/project-jade-granite.gba)")
    p.add_argument("--net", action="store_true",
                   help="new game in Slateport at the museum door, the Devon Parts delivered, rogue Zorua meeting 3 ahead (G10-e)")
    p.add_argument("--meteor", action="store_true",
                   help="new game in Meteor Falls before the Magma scene, rogue Zorua meeting 4 after it (G10-f)")
    p.add_argument("--shelly", action="store_true",
                   help="new game in the Weather Institute 1F, Team Aqua inside, rogue Zorua meeting 5 upstairs (G10-g)")
    p.add_argument("--hideout", action="store_true",
                   help="new game in the Magma Hideout 4F near Tabitha, rogue Zorua meeting 6 ahead (G10-h)")
    p.add_argument("--clouds", action="store_true",
                   help="new game as champion with the Eon Flute; soaring, the first rustling cloud comes at once, just ahead (G13-j)")
    p.add_argument("--sky", action="store_true",
                   help="new game as champion with the Eon Flute; soaring, the day's two Sky Trainers just ahead (G13-o)")
    p.add_argument("--mirage", action="store_true",
                   help="new game as champion with the Eon Flute; the boot asks which type's Mirage spot is out today (G13-f)")
    p.add_argument("--lugia", action="store_true",
                   help="new game underwater on Route 126 with the three soaring birds caught, for Lugia's shadow and its trench (G19-s)")
    p.add_argument("--birds", action="store_true",
                   help="new game as champion with the Eon Flute below the soaring Articuno (winter), Zapdos (autumn) or Moltres (summer), as the boot asks (G19-r)")
    p.add_argument("--storm", action="store_true",
                   help="new game on Route 134 by the storm cave's rock in a thunderstorm: the lightning scene, the cave, Regieleki and Regidrago (G19-k)")
    p.add_argument("--lair", action="store_true",
                   help="new game in Atlas' Lair below the braille wall with the three Regis and three fainted Pokémon, for Regigigas (G19-k)")
    p.add_argument("--pillar", action="store_true",
                   help="new game on Sky Pillar's summit below Rayquaza, rogue Zorua meeting 7 ahead (G10-i)")
    p.add_argument("--sooto", action="store_true",
                   help="new game in Sootopolis as vanilla's Rayquaza scene ends, rogue Zorua meeting 8 starts (G10-j)")
    p.add_argument("--deoxys", action="store_true",
                   help="boot into a double battle to try Deoxys's Cosmic Reversion with partners that take its ability (G6-f)")
    p.add_argument("--bag", action="store_true",
                   help="new game on Route 101 with a varied party, an egg, TMs and berries: the bag's party panel (G21)")
    p.add_argument("--mail", action="store_true",
                   help="new game on Route 101 with the Mail Box: Delibird brings a present every 10 steps (G22)")
    p.add_argument("--quests", action="store_true",
                   help="new game on Route 101 with the PokéNav, quests in the log and three quest pop-ups on the way (G19-a)")
    p.add_argument("--karp", action="store_true",
                   help="new game in Dewford below the Magikarp fisherman, with Magikarp M, XL and shiny XL (G19-i)")
    p.add_argument("--megastones", action="store_true",
                   help="new game on Route 120 below a Mega Stone's twinkle: champion, Mega Ring, the stones and their quests (G19-j)")
    p.add_argument("--triple", action="store_true",
                   help="new game on Route 121 one step right of the dark triple grass, four Pokémon at 32 (goal 28)")
    p.add_argument("--woods", action="store_true",
                   help="new game on Route 104 by Petalburg Woods with 4 badges: Birch's Sleepless Woods call 3 steps away, then the Rogue Vigoroth (G19-f)")
    p.add_argument("--weathertail", action="store_true",
                   help="new game in Treecko Village below its square, 5 badges, the Weather Institute freed: The Weather Tail (G25-j)")
    p.add_argument("--givers", action="store_true",
                   help="new game on Route 101 by the hiding boy, 6 badges, Fly to every town: the quest givers' quests (G25-d/e)")
    p.add_argument("--surfrace", action="store_true",
                   help="Route 109's beach above the surf race organiser, 5 badges, money, Starmie/Sharpedo/Lapras to ride (G30)")
    p.add_argument("--bushes", action="store_true",
                   help="Route 117 below the thicket hollow's Secret Power bush, 2 badges, a Linoone for Secret Power (G3-p)")
    p.add_argument("--hooh", action="store_true",
                   help="Route 120 in the rain as champion with the Eon Flute and the Rainbow Wing: step, soar, Ho-Oh over Mt. Pyre (G13-m)")
    p.add_argument("--rainbow", action="store_true",
                   help="Lavaridge below the Pokefan, 8 badges, Entei, Raikou and Suicune caught: The Rainbow Wing (G19-t)")
    p.add_argument("--omen", action="store_true",
                   help="new game in Fortree below the treehouse couple, 5 badges: The Bad Omen, the storm on Route 120 and the Absol (G19-e)")
    p.add_argument("--tree", action="store_true",
                   help="new game in Fortree below the Pokemon Center: champion with a Zorua, Birch's Thousand-Year Tree call 3 steps away, then the Rogue Shiftry (G19-b)")
    p.add_argument("--rogues", action="store_true",
                   help="new game on Route 119 below a rogue Scizor (tier II): champion, a report open, Birch's next call 3 steps away (G19-l)")
    p.add_argument("--daycare", action="store_true",
                   help="new game on Route 117 below the Day-Care man with A Hot Delivery's request, a Flame Body Slugma and an egg (G19-i)")
    p.add_argument("--holiday", action="store_true",
                   help="new game in Oldale's Pokémon Center: each talk with the nurse gives the next holiday's gift (G22-e)")
    p.add_argument("--newgame", action="store_true",
                   help="open on the new-game settings steps, then Route 101 with the bag boot's party to try them (G24-c)")
    p.add_argument("--sizes", action="store_true",
                   help="boot into a double battle with a party of fixed sizes against XL and S foes: Pokémon sizes (goal 23)")
    p.add_argument("--evolve", action="store_true",
                   help="boot into a weak wild battle that takes Bulbasaur and Charmander to Lv16: the evolve banner and EVOLVE (G21-d)")
    p.add_argument("--cozmo", action="store_true",
                   help="cleared game on Route 114 below Meteor Falls, Prof. Cozmo's call one step away: the Theta chapter's quest 1 (G10-k)")
    p.add_argument("--spacecenter", action="store_true",
                   help="cleared game in the Space Center 1F, holding Cozmo's sample: the hand-over upstairs (G10-k, T2)")
    p.add_argument("--briefing", action="store_true",
                   help="cleared game in the Space Center 1F, the urgent call just over: the briefing and Zinnia's reveal upstairs (G10-k, T3)")
    p.add_argument("--zinnia", action="store_true",
                   help="cleared game on Sky Pillar 5F below the stairs: Zinnia's scene and battle on the summit (G10-k, T4)")
    p.add_argument("--roar", action="store_true",
                   help="cleared game on Sky Pillar 5F, the Theta chapter over, Kyogre and Groudon caught: the distant roar and Rayquaza (G10-k, T9)")
    p.add_argument("--meteorrun", action="store_true",
                   help="boot straight into the meteor run (Rayquaza through space, dodge or Dragon Rush with A), then offer another (G10-k, T5b)")
    p.add_argument("--theta", action="store_true",
                   help="Rayquaza lent, then the space cutscene and the Theta-Deoxys battle; a loss replays both (G10-k, T7)")
    p.add_argument("--home", action="store_true",
                   help="Sky Pillar's summit as after the Theta-Deoxys catch: the way home on black, then the home scene (G10-k, T8)")
    p.add_argument("--space", action="store_true",
                   help="boot straight into the space cutscene: Mega Evolution, Dragon Ascent through the meteor, the face-off with Theta-Deoxys (G10-k, T6)")
    p.add_argument("--ride", action="store_true",
                   help="cleared game on Sky Pillar's summit below Zinnia, her battle won, a full party: Rayquaza joins and takes off into the meteor run (G10-k, T5)")
    p.add_argument("--lisia", action="store_true",
                   help="new game in Slateport below the north exit, the Devon Parts delivered, Lisia's show ahead (goal 7)")
    p.add_argument("--fresh", action="store_true", help="move out/project-jade.sav aside to start a new game")
    p.add_argument("--state", help="save state to load at start (only valid for the build it was made with)")
    p.set_defaults(fn=cmd_play)

    p = sub.add_parser("shot", help="headless screen captures of a boot ROM following a steps file (out/shots/<name>/*.png)")
    p.add_argument("boot", help="boot mode, as for play (e.g. bag)")
    p.add_argument("steps", help="steps file, e.g. jade/tools/shot/bag_tm.txt")
    p.add_argument("--name", help="output folder name (default: the steps file's name)")
    p.add_argument("--scale", type=int, default=2)
    p.set_defaults(fn=cmd_shot)

    p = sub.add_parser("flows", help="render jade/docs/flows/*.md to out/flows.html and open it")
    p.add_argument("--no-open", action="store_true", help="write the page but don't open it")
    p.set_defaults(fn=cmd_flows)

    a = ap.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()

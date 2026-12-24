# Quest and plot brainstorming: handoff

For a Claude session that brainstorms quests, side stories and plots for Project Jade with the user. You don't need
to write code: your output is quest ideas written so they can be typed straight into the quest page (section
"What to hand back"). Read this page, then ask the user what they want to explore.

## The project in one minute

Project Jade is the user's personal ROM hack of **Pokémon Emerald**, built from source (pokeemerald-expansion
1.18.0, a C decompilation). It keeps Hoenn and Emerald's story and adds systems on top. What exists today:

- **Story and world:** vanilla Emerald's story, maps and towns. New maps are possible but costly; prefer existing
  places (every route, town, cave, house, gym and the Battle Frontier area exist).
- **Pokémon:** Gen 1-3 plus some later relatives (430 obtainable), Gen 6 movesets, physical/special split,
  all modern moves and abilities. Megas and Dynamax are off; Tera comes last.
- **Difficulty tiers:** Easy, Normal (vanilla), Hard, Radical, plus an optional Nuzlocke mode.
- **Following Pokémon** (your lead Pokémon walks behind you), **visible wild encounters** on the map, **DexNav**.
- **Champion system (goal 11):** after the Elite Four the player fights a random champion (Lisia, Wallace, Scott,
  Vito, Wally; later also Red, Leaf, Blue, Steven, Elite Four members). Holding the title gives perks and
  PokéNav calls to defend it; ignoring a call for 1,000 steps loses the title. **Champion-only side quests are
  planned** and pause while the player doesn't hold the title.
- **Riki** (Route 106 coast house): EV/IV training with a trial.
- **Soaring** over Hoenn after the League with the Eon Flute; the Lati story (the Latis carry the player to
  Southern Island; the player chooses Latios or Latias; Steven gets the other one).
- **Inherent HMs:** no HM items; a party Pokémon that can learn Surf, Cut... uses it once the badge is earned.
- **Surf mounts:** the Pokémon you surf on is drawn under you.
- **150 TMs**, three move tutors (Rustboro, Mauville, Fortree), NPC TM gifts, a move relearner.

## Story threads already decided (build on these)

1. **Zorua (G10-a, G10-b; full plan in `jade/docs/design/ZORUA_ARC.md`):** a Zorua from a foreign region,
   brought to Hoenn by Zinnia (never named before her post-game Deoxys story), escaped her, noticed the player
   helping Prof. Birch and steals to get their attention. It knows **Theta-Deoxys** is coming and is looking for a
   trainer it can trust. Arc: suspicious → interesting → trustworthy → friend, over 8 meetings: (1) the TM case,
   Route 102 to Petalburg Woods (**built**: max IVs, Naughty, the only one in Hoenn); (2) Granite Cave, the raging
   Kadabra and the Twisted Spoon (**built** 2026-12-22, G10-d); (3) Slateport's pier, an Aqua grunt's Tentacool has Zorua wrapped up (**built** 2026-12-22, G10-e); (4) Meteor Falls, the second Cozmo (**built** 2026-12-22, G10-f); (5) Weather
   Institute, the wrong Shelly (**built** 2026-12-22, G10-g; 3-5 kept by the user); (6) Magma Hideout: Zorua joins the party for Tabitha's fair
   double battle, then Zinnia appears as "???" (QUEST_ZORUA_6; **built** 2026-12-22, G10-h); (7) Sky Pillar:
   Rayquaza lies injured by an "invader", and Zorua poses as Rayquaza to drive off Groudon and Kyogre, its WILL
   strengthened by the real one (**built** 2026-12-23, G10-i; Rayquaza sleeps until the Theta-Deoxys story); (8) it
   catches itself for the player at **Victory Road's exit** (guaranteed, also in Nuzlocke, where it uses no area),
   at Lv40, holding the **Condensed Will** (G10-c: a new item, ×1.5 to Atk/Def/SpA/SpD, no evolving).
2. **Zorua after the capture:** it's the player's own. It turns into a Nuzleaf to lead the player to the first
   rogue Pokémon (QUEST_ROGUE_SHIFTRY, the first rogue report) and leads the player to **Mew** (replaces the
   Faraway Island event). Scenes that use it need a fallback for when it isn't in the party.
3. **Rogue Pokémon (G19-c, G19-d):** what the user once called totems are **rogue Pokémon** in the game: big,
   boosted, with the totem aura (stat boosts at the start of battle, the expansion's totem animation). Rogue quests
   appear **only while the player holds the champion title**, each **starting with a PokéNav report**: a report
   arrives when its conditions hold and a step count has passed, in random or fixed order; **at most 2 are open at
   once**, and a new one can come as soon as a slot is free (no waves). Hard and Radical boost their levels. Battle
   music: MUS_C_VS_LEGEND_BEAST.
4. **One rogue before the title (G19-f):** at least one rogue report comes before the League, to set the
   precedent, in a quiet stretch with a long walk (the user's example: between the 4th and 5th gyms). Drafted:
   The Sleepless Woods (QUEST_ROGUE_VIGOROTH, Petalburg Woods, passed on by Prof. Birch). The Cycling Road Ursaring
   was only an example.
5. **Lisia** (Contest idol from ORAS): her introduction as in ORAS (the interviewers and cutscenes), ending with
   her giving TM Dazzling Gleam; she is also a possible champion. Built 2026-12-21 (G7-a): after the Devon Parts are
   delivered, leaving Slateport north plays her show, a filmed fan meet-up outside the POKéMON FAN CLUB; she scouts the player for contests
   and leaves. Later Lisia scenes (Lilycove contests, her rival Chaz) are open for ideas.
6. **Champion responsibilities:** rogue Pokémon battles and champion-only quests (pausable).

The user's priority order: Zorua part 2, Lisia, rogue Pokémon battles, then Tera at the end.

**Nuzlocke (N-11, 2026-12-21):** every static encounter, quest ones included (rogue, event, the raging Kadabra), is a
wild battle under the area rule: catchable only as the area's first encounter (dupes clause as usual), and it uses
up the area. Zorua joining in Sootopolis (meeting 8, G10-j) isn't an encounter.

**The vanilla story (G19-g):** every vanilla chore is already in the quest page as a Main, Side or Request
quest (`jade/tools/vanilla_quests.py`, overview `jade/docs/design/VANILLA_QUESTS.md`). New quests shouldn't duplicate
them; a new quest can unlock from one of them (condition "Quest state"). Rule for every quest (user, 2026-12-22): it
appears in the PokéNav only once **acquired** (talking to its giver, finding its object, or its event happening), so
set "In the log" to "hidden until it starts". And only a task **left open** counts: if the acquiring talk
also finishes it, it never shows; a delivery starts when the player gets the thing to deliver; optional
exploration nobody asks for isn't a quest (overview, "Not quests").

**The Theta chapter (G10-k, post-game):** the user's storyboard (2026-12-24), the Zinnia research, the open
questions O1–O15, build chunks T0–T11 and the art register are in `jade/docs/design/THETA_CHAPTER.md`; its four quest
blocks are QUEST_DRAFTS.md §5; the flow is `jade/docs/flows/97-theta-chapter.md`. Waiting on the user's O1–O15.

**Drafts so far:** `jade/docs/design/QUEST_DRAFTS.md` (The Bad Omen: agreed, art approved; The Thousand-Year Tree,
the first champion rogue report; The Sleepless Woods, the pre-title rogue: agreed, Vigoroth Lv30). Ideas from the anime: `jade/docs/design/ANIME_QUEST_IDEAS.md`.

## The quest log the player will see

On the **PokéNav** (the player gets it in Rustboro; quests are recorded from the start and appear in the log once
they have it). Sections:

- **Current objective:** the one tracked quest's current stage line. Also shown on the Start menu.
- **Main quest:** the story chain: gyms, Aqua/Magma, the League, then champion duties.
- **Side quests:** multi-step stories (Zorua, Lisia, Riki...).
- **Requests:** short NPC jobs (bring an item, show a Pokémon, win a battle). They can repeat (daily or weekly),
  fail (time limits) and be redone.

Pop-ups announce a new quest, a stage reached and a quest completed.

## The quest maker (`py jade/tools/jade.py quests`)

A local web page that saves `jade/input/quests.json`. Everything you design must fit these fields.

### A quest

| Field | What it holds |
|---|---|
| Id, title | `QUEST_...`, the title in the log |
| Section | Main quest, Side quest, Request |
| Log line, description | short line for the list; longer text for the details page |
| In the log | hidden until it starts; shown as "???" before it starts; shown once unlocked |
| Quest giver | an NPC already on a map (picked on the map), a new NPC (sprite, tile, facing, how it moves), nobody, or an object (notice board, letter, PokéNav call) + what they say when offering it |
| When it unlocks | conditions (below) |
| Pausable | and the condition it's paused under (e.g. not holding the champion title) |
| Can fail | on fail: restart the stage, restart the quest, or end failed; whether it can be redone |
| Repeat | once, again after done, daily, weekly; cooldown in days |
| Fetch / request form | optional, below |
| Stages | as many as needed, below |
| Rewards | items, money, Pokémon (with notes), follow-up quests, other (features, titles, totem access) |
| Notes | anything else: tone, references, things to avoid |

### A stage

- **Objective:** the line shown in the log and as the current objective ("Follow the strange Mew into Petalburg Woods").
- **Map pointers:** labelled places on maps (one tile, an area, or a path), shown on the PokéNav map.
- **Succeeds when** / **fails when:** conditions (below).
- **Cutscenes:** a name, when it plays (stage start, stepping on a tile, talking to an NPC, after a battle, on success,
  on fail, entering the map), a trigger tile or NPC, and a list of **beats**.
- **World encounters** the stage uses (by id), and a note.

### Cutscene beats

Each beat is **actor + action + parameters + note**.

- **Actors:** player, quest giver, a map object (by its number on the map), a new NPC (sprite), a Pokémon
  (overworld sprite), the following Pokémon, the camera, the screen.
- **Actions:**
  - **Movement and staging:** walks a path (drawn on the map; normal, slow, fast, run, jump), faces, shows an
    emote (! ? heart, music note, anger, sweat, ..., x, !!), appears (fade in, white flash, from off-screen, poof),
    disappears.
  - **Sound and camera:** Pokémon cry, camera pans to a tile, screen shakes, screen fades, music (play, fade to,
    restore), sound effect, waits.
  - **Dialogue and choices:** says text, asks yes/no (with what happens on each), something else (free text).
  - **Story effects:** battle (a trainer, a world encounter, or a wild Pokémon), gives or takes an item, gives a
    Pokémon, warps to a tile, moves the quest to a stage.

Write beats in order. A note per beat says how it should feel ("Zorua looks back twice before running").

### Conditions

Each condition block is "all of these" or "any of these", plus a free note for anything else. The available
conditions:

- **Progress:** badge count, champion (ever / now / never), game clear, a quest's state (active, done, failed,
  not started, paused) and stage.
- **Places:** map visited, first visit to a map, player on a map, player reaches tiles, player leaves an area.
- **Actions:** talk to an NPC, defeat a trainer, defeat or catch a Pokémon (or a world encounter) N times.
- **Possessions:** has an item (×qty), has a Pokémon (in party, party or PC, as the lead), party size, money.
- **World and timing:** time of day, day of week, weather, steps or days since the stage started, random chance.
- **Setbacks:** lost a battle, whited out, a party Pokémon fainted.
- **Settings:** difficulty, Nuzlocke on or off.
- **Escape hatches:** story flag, story var, other (described).

### Fetch / request form

- **What they want:** items (each with qty; consumed or not); a Pokémon to show; or a Pokémon to give away.
- **Pokémon criteria:** species (or any), level, nature, ability, held item, a move it knows, shiny, type, caught
  by the player, where it was caught, other.
- **Delivery:** to the giver or to another NPC.
- **Validity:** no limit, N steps, N days, or until the player leaves the map. When it runs out: it fails
  (redo if allowed), a new request replaces it, or nothing happens.
- **Variants:** for repeatable requests, one is picked at random each time, each with its own reward.
- **Dialogue:** asking, reminder, wrong item, delivered, ran out of time, already done today.

### World encounters (rogue, totem and event Pokémon)

- **Placement:** kind (rogue, totem, event), species, level, map tile and facing, and the text shown before the battle.
- **Appearance:** when it appears (conditions), and after that: once, until beaten, until caught, daily, always.
- **Set:** moves, ability, item, nature, IVs, shiny.
- **Totem:** stat boosts (Atk, Def, Speed, Sp. Atk, Sp. Def, accuracy, evasion; +0 to +6), the aura flare, and a
  note on how it should look in the overworld (bigger, glowing, tinted...).
- **Battle rules:** catchable, can run, HP floor % and fleeing at it (like Zorua), music, double battle.
- **After the battle:** gone, returns, flees and shows up elsewhere, joins the player; can advance a quest stage.

## Limits to design within

- **New trainers are scarce.** The game's trainer flag space is full, so a quest that needs new trainer battles
  costs extra work. Reuse existing trainers, use wild or world-encounter battles, or ask before adding many.
- **New maps are costly.** Existing maps, with new objects and cutscenes on them, are cheap.
- **Sprites:** every Pokémon has an overworld sprite; there are about 400 people/object sprites. New art is
  possible (the user supplies it or approves drafts) but slower.
- **Story state:** quests track their own progress, so quest count isn't a problem (about 128 planned). Vanilla
  story flags can be read as conditions.
- **Text:** dialogue boxes are short (two lines of about 36 characters per box). Write dialogue as short boxes
  separated by blank lines.
- **No voice, no real-time action:** everything is turn-based battles, walking, talking and items.

## What to hand back

For each idea, one block in this shape (Markdown is fine; the user or a coding session types it into the page):

```
QUEST: <title>   [Main | Side | Request]   id: QUEST_<NAME>
Log line: ...
Description: ...
Giver: <existing NPC on <map> | new NPC (<sprite>, <map>, near <place>) | nobody | object>
Offer: "<what they say>"
Unlocks when: <conditions> (note: ...)
Pausable: <no | yes, while ...>   Can fail: <no | yes, on fail: ...>   Repeat: <once | daily | ...>
Fetch form: <none | wants ..., criteria ..., valid for ..., variants ...>
Stage 1: <objective>
  Where: <map, place>
  Succeeds when: <conditions>   Fails when: <conditions or none>
  Cutscene "<name>" (plays when ...):
    1. <actor> <action> <details>   note: ...
    2. ...
  Encounter: <ENC_... if any>
Stage 2: ...
Rewards: <items, money, Pokémon, follow-ups, other>
Notes: <tone, references>

ENCOUNTER: <name>   [rogue | totem | event]   id: ENC_<NAME>
<species> Lv<n> at <map, place>, facing <dir>
Appears when: <conditions>; after: <once | until beaten | ...>
Set: <moves, ability, item, nature, IVs>   Totem boosts: <stats +n>, aura <yes/no>, look: <...>
Battle: catchable <y/n>, can run <y/n>, HP floor <n%>, flees <y/n>; after: <...>
Text: "<...>"
```

Name places by what they are ("the pond north of Fortree, by the berry trees"). The user picks the exact tiles
on the map in the page.

## Where things are (for a session with the repository)

- This page: `jade/docs/QUEST_HANDOFF.md`. The decisions: `jade/docs/ROADMAP.md` (G19-a for the quest system,
  goals 10 and 11 for Zorua and the champion system).
- The page: `jade/tools/quests.py` and `jade/tools/quests/index.html`. The data: `jade/input/quests.json`.
- Nothing in the game reads `quests.json` yet: the quest engine (save data, script commands, PokéNav screens,
  pop-ups) is the next build.

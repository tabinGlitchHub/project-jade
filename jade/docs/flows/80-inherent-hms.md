# 80 Inherent HMs, move relearner, move tutor, newer TMs

Goal 15, built 2026-12-15 (Lisia's TM since 2026-12-21, goal 7) (decisions G16-a, G17-a to G17-d in [ROADMAP.md](../ROADMAP.md)); **not playtested**.

## Built (2026-12-15)

| Piece | What and where |
|---|---|
| TM list | `py jade/tools/jade.py tms apply` writes `include/constants/tms_hms.h` (FOREACH_TM, 150 TMs in slot order, FOREACH_HM empty) and `src/data/jade_tm_items.h` (item "TMnnn", price, 3-line description) from `jade/input/tutor.json` and `jade/tools/tm_data.json`. TM101-150 are `ITEM_TM101..150` (ids 875-924, `ITEMS_COUNT` follows). |
| TM pocket | `BAG_TMHM_COUNT` 150. The save keeps **one bit per TM** (`bag.tmBits`, 19 bytes, was 256); the bag works on an ordinary pocket in EWRAM, rebuilt after a load (`JadeBag_UnpackTms`, `save.c: LoadGameSave`) and packed before a save (`JadeBag_PackTms`, `TrySavingData`). TMs show in TM order. |
| Inherent HMs | `src/jade_hm.c`: `JadeHm_MonCanUseFieldMove` (knows it, or can learn it: the TM compatibility), `JadeHm_FindFieldMoveUser` (first in party order), the party menu entry (`party_menu.c`), `checkfieldmove` (`scrcmd.c`), the Surf check (`field_player_avatar.c`), and `JadeHm_TryAutoFlash` (`fldeff_flash.c`, called from `TryStartStepBasedScript`). Secret Power is inherent too (secret bases need it; it also opens the eight Jade bushes, `src/jade_bush.c` through `ToggleSecretBaseEntranceMetatile`, G3-p). Flash has no TM: `data/scripts/jade_hm.inc` makes it "teachable" for the build. |
| HM gifters | The seven givers and the Granite Cave Hiker give TMs (Cut, Rock Smash, Strength, Surf, Fly, Dive, Waterfall, Natural Gift); texts reworded; the gym leaders' badge speeches explain the auto-use. TMs dropped from your list got other TMs (ROADMAP G17-c). |
| Tutors | `py jade/tools/jade.py tutors apply` writes `data/scripts/jade_tutors.inc` and puts each tutor NPC in its house (`map.json`). A scrolling menu with prices, `move_tutor` per move, payment. |
| NPC gifts | `py jade/tools/jade.py tmgifts apply` writes `data/scripts/jade_tm_gifts.inc`, `FLAG_JADE_GIFT_TM_*` flags (ids in `jade/tools/tm_gift_flags.json`) and the `call` hooks in the NPCs' scripts. |
| Relearner | `P_FLAG_EGG_MOVES = FLAG_SYS_POKEDEX_GET`: egg moves can be relearned once the Pokédex is received. Tutor moves are **not** in the relearner (tutors sell them), and no TM relearner. |
| Placer | Items mode lists TMs as "TM053 Natural Gift", with filters "TMs" and "TMs, no source", and warns before a second source of a TM (a second copy adds nothing). |
| Duplicate TMs | A TM the player already has, from a gift, an item ball or a hidden item, becomes a Rare Candy (`JadeBag_ConvertOwnedTm`, called by `data/scripts/obtain_item.inc`; user, 2026-12-15). |
| Tests | `test/jade_hm.c` (TM pocket round trip, HM user and listing rules), `test/save.c` (size). |

The rest of this page is the original plan and the code map.

## A. The idea

```mermaid
flowchart TD
    BADGE["Badge for the move earned<br/>(the field-move table already has one per move)"] --> LEADER["The gym leader explains auto-use<br/>after the battle (new line)"]
    LEADER --> CAN{"Party has a Pokémon that can learn the move?<br/>(species is in the move's TM compatibility)"}
    CAN -->|"no"| NOPE["Nothing happens, as without the HM today"]
    CAN -->|"yes"| USE["Auto-use"]
    USE --> S["Surf: A facing water"]
    USE --> W["Waterfall: surfing north into a fall"]
    USE --> D["Dive: A on a dive tile, nothing in front"]
    USE --> C["Cut / Strength / Rock Smash: A facing the object"]
    USE --> F["Flash: lights the cave"]
    CAN -->|"yes"| MENU["Party menu: the move is listed for that Pokémon<br/>as if it knew it (SetPartyMonFieldSelectionActions)"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class BADGE,LEADER,CAN,USE,S,W,D,C,F,MENU done
```

## B. Where the code changes (found 2026-12-15)

| Piece | Today | Change |
|---|---|---|
| Field-move table | `src/field_move.c: gFieldMoveInfo` (one badge per move, `IsFieldMoveUnlocked`) | Keep the badge rule. Add `JadeHm_MonCanUse(mon, fieldMove)`: unlocked and the species can learn the move. |
| Does the party have a user | `PartyHasMonWithSurf()` and the `checkfieldmove` script command (`src/scrcmd.c:2310`) look for a known move | Make them also accept an eligible Pokémon (first one in party order). |
| Overworld triggers | `src/field_control_avatar.c` (Surf `:644`, Waterfall `:653`, Dive `:666`, `:679`), scripts for Cut, Strength, Rock Smash | Run on A press without the "known move" test; keep the animation of the Pokémon that uses it. |
| Party menu list | `src/party_menu.c:2965 SetPartyMonFieldSelectionActions` loops the mon's 4 moves | Also append every HM field move the Pokémon is eligible for. `CursorCb_FieldMove` (`:4108`) already handles the rest. |
| HM items | 8 items `ITEM_HM_*`, `FOREACH_HM` in `include/constants/tms_hms.h`, in `src/item.c`, `include/item.h` | Remove; the TM pocket then has 54 TMs, 10 slots free of 64. |
| Move compatibility | `src/data/pokemon/all_learnables.json` (HM moves keyed today) | The seven new TMs take over the HM moves' compatibility, so "can learn it" stays one lookup. |
| Battle use | HM moves are normal moves (Surf, Cut…) | A Pokémon that knows the move from a TM or level-up keeps it. Cut, Surf, Strength, Rock Smash, Waterfall, Fly and Dive become TM55-TM61. |
| Gifters (vanilla Emerald) | Rustboro Cutter's House (Cut), Mauville House 1 (Rock Smash), Petalburg Wally's House (Surf), Route 119 (Fly), Rusturf Tunnel (Strength), Steven's House and Mossdeep item (Dive), Sootopolis (Waterfall), Granite Cave 1F (Flash) | Same scripts, same flags, `giveitem ITEM_TM_…` in place of `ITEM_HM_…`. Their message text says TM. Flash is the open question below. |
| Gym leaders | Each leader's post-battle script | One added page of dialogue saying the party now uses the move by itself. |
| Soaring | The Eon Flute works wherever Fly works | Fly stays in the party menu and on the Eon Flute for an eligible Pokémon. |

## C. Move relearner and tutor

```mermaid
flowchart TD
    R["Relearner screen<br/>(P_ENABLE_MOVE_RELEARNERS family)"] --> LV["Level-up moves: the summary-screen relearner is already on"]
    R --> EG["Egg moves: P_FLAG_EGG_MOVES"]
    R --> TU["Tutor moves: P_FLAG_TUTOR_MOVES<br/>set when the Wailmer Pail girl has given the pail"]
    R -.->|"no"| TM["TM relearner stays off"]
    TU --> LIST["The tutor's move list: the extra moves, for example the elemental punches.<br/>Edited on a page, like the movepool page"]

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class R,LV,EG,TU,LIST,TM done
```

**Tutors (user, 2026-12-15):** at most 3, spread across the region, each teaching moves for money, the moves split evenly
between Physical, Special and Status. The Wailmer Pail girl is the mulch seller, not a tutor (teaching elemental punches does
not fit her soft nature). Where they live is chosen on the page from 12 houses I checked (Rustboro House1: Camper and Hiker;
Petalburg House1; Dewford House2; Verdanturf House; Lavaridge House; Fortree House3 and House2; Mauville House2; Mossdeep House1:
Black Belt; Sootopolis House1: Black Belt; Lilycove House1; Pacifidlog House2), grouped west / middle / east with the gym after
which the town is reached. Each house holds one tutor.

**The page** (`py jade/tools/jade.py tutor`, `jade/tools/tutors.py`, `jade/tools/tutor/index.html`, 127.0.0.1:8769, saves
`jade/input/tutor.json`; built and tested headless 2026-12-15, nothing reads the file yet):
- Summary on top: for everything, the TM list and each tutor: moves, Physical / Special / Status counts with an "even split"
  check, the type spread, and how many Pokémon can learn each move (red under 8% of the pool, amber under 25%).
- Left, tab **TMs**: 150 fixed slots TM001-TM150. The page starts with the 54 current TMs, the HMs' damaging moves
  (Cut, Fly, Surf, Strength, Rock Smash, Waterfall, Dive) in TM055-TM061, **Natural Gift in TM026** (Granite Cave's old Flash
  gifter gives it, tentative) and Earthquake pushed from TM026 to TM062. Drag a row onto another to swap, type a number 1-150,
  click an empty slot to choose where the next "+" goes, Ctrl+Z undoes. An orange number marks a TM whose number is not vanilla.
- Left, tabs **Tutor 1-3**: name, house, the moves with an editable price (default 2,500 for status, 2,000 / 3,000 / 4,000 for
  damaging moves by power under 60 / 60-89 / 90+).
- Left, tab **Gifts**: 29 NPC gift slots, each a dropdown of the 150 TMs (a TM can be given once). The first 8 are decided
  (the seven HM replacements and Natural Gift), the other 21 are suggestions with a one-line reason; gifts come on top of what
  the NPC gives now. Above them, "No source yet" lists the TMs that no gift, item ball, shop or placement hands out
  (found by scanning `ITEM_TM_<MOVE>` in `data/maps`, `data/scripts` and `jade/input/placements.json`): those go to the placer.
  Saved as `gifts` in `jade/input/tutor.json` (a file without it starts from my suggestions).
- Middle: suggested moves (tutor moves in 22 games, data in `tools/learnset_helpers/porymoves_files`, games named). Right: every move up to Gen 9.
  A move that is already a TM or on a tutor is left out of both lists, so it can't be picked twice.
- The relearner reads the generated `gTutorMoves` list, which `make_teachables.py` builds from tutor scripts
  (`ChooseMonForMoveTutor` with `VAR_0x8005` set to the move).

Mulch: the Wailmer Pail girl sells it (to do: add the 8 mulches to her shop; Emerald has none).

## D. Decided (user, 2026-12-15)

1. **Auto-use feel:** the vanilla way. The existing "Do you want to Surf?" style prompts stay, so the player chooses on purpose.
2. **Which Pokémon uses it:** the first eligible one in party order.
3. **Flash:** with an eligible Pokémon in the party, a dark cave lights on the first step into it, with the Flash animation.
   Without one nothing happens. No Flash TM; Granite Cave's Hiker gives **Natural Gift** instead, as TM026 (tentative).
4. **TM capacity:** 150 TMs, stored as 2-byte entries in SaveBlock1. The user also said to drop mail and TV shows; see section F.
5. **Tutors:** at most 3, across the region, for money, an even Physical / Special / Status split. Not the Wailmer Pail girl.

## E. Open

1. **Which houses** the three tutors use (the page offers 12).
2. **Mail and TV shows:** dropped as asked? Section F says they are no longer needed for space. Not done until confirmed.
3. **The TM list and the tutor moves:** being laid out on the page.

## F. TM capacity and SaveBlock1 (measured 2026-12-15)

| | Slots | Bytes |
|---|---|---|
| Now (`BAG_TMHM_COUNT`) | 64, 4-byte `ItemSlot`s | 256 |
| SaveBlock1 limit (4 sectors of 3,968 B) | | 15,872 |
| SaveBlock1 used (`test/save.c T_SAVEBLOCK1_SIZE`) | | 15,564 |
| Free | | 308 |
| **Chosen: 150 TMs as 2-byte entries** (TMs are reusable: no quantity) | 150 | 300: **44 more than now, 264 B still free** |
| Dropping mail (16 x 36 B) and TV shows (25 x 36 B), if still wanted | | about +1,476 B free |

150 two-byte TMs fit without dropping anything. Mail and TV shows are used all over (`gSaveBlock1Ptr->mail`, `tv.c`,
mail items, the Easy Chat and write-mail screens), so removing them is a large code change; it is held until the user
confirms it is still wanted now that the space is not needed. The bag's biggest pocket also sets `MAX_POCKET_ITEMS` in
`src/item_menu.c`, which sizes the menu's EWRAM arrays (EWRAM is 87.75% used, 31 KB free); the ROM header field
`bagCountTMHMs` follows `BAG_TMHM_COUNT`. The 2-byte pocket needs code in the bag's pocket functions (`src/item.c`,
`InitializeBagPocket`, the TM pocket's listing in `src/item_menu.c`) and the save-size test.

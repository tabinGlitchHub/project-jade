# 95 Menu and UI quality of life

Goal 21 (decisions G21-a to G21-h in [ROADMAP.md](../ROADMAP.md)). Four features, built one at a time after the user
approves each, in the order 1 → 2 → 4 → 3 (3's renders are shown before any code). No save-layout change.

```mermaid
flowchart LR
    F1["1. TM pocket party panel (G21-a)<br/>built and playtested OK 2026-12-24"]
    F2["2. Berries pocket party panel (G21-b)<br/>built and playtested OK 2026-12-24"]
    F4["4. Evolve from the party menu (G21-d)<br/>+ 'X can evolve!' banner after battle<br/>built and playtested OK 2026-12-24"]
    F3["3. Start menu icon grid (G21-c)<br/>teal jade, see-through 31%; R saves, L DexNav<br/>built and playtested OK 2026-12-24"]
    F5["Battle info menu (G21-g)<br/>overview + panel, ??? reveals, icons<br/>built and playtested OK 2026-12-25"]
    F6["Move info panel (G21-h)<br/>70% see-through, damage estimate per foe, follows the target<br/>built and playtested OK 2026-12-25"]
    F1 -->|"same panel, new rules"| F2 --> F4 --> F3 --> F5 --> F6
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    class F1,F2,F4,F3,F5,F6 done
```

## 1-2. The bag's party panel (G21-a TMs, G21-b berries; built 2026-12-24)

Code: `src/jade_bag_party.c`, `include/jade_bag_party.h`; hooks in `src/item_menu.c` (bag init state 15, the list's
cursor callback, `SwitchBagPocket`, `FreeBagMenu`) and `src/item_use.c` (`ItemUseOutOfBattle_TMHM`). Tests:
`test/jade_bag_party.c`. Try it: `py jade/tools/jade.py play --bag`, then START > BAG > TMs & HMs or BERRIES. Captures: `jade.py shot bag jade/tools/shot/bag_tm.txt` / `bag_berries.txt`.

```mermaid
flowchart TD
    OPEN["bag opens (init state 15)<br/>JadeBagParty_Create: icons for the party,<br/>grey copies of their tiles, the item box saved"] --> P{"pocket is TM & HMs or Berries?"}
    P -->|"no"| BAG["bag picture and item box as vanilla"]
    P -->|"yes"| PANEL["bag picture hidden, item box cleared,<br/>3x2 party icons where the bag was"]
    PANEL --> CUR["cursor moves (BagMenu_MoveCursorCallback)<br/>JadeBagParty_Update(pocket, item)"]
    CUR --> R{"not an egg, and<br/>TM: can learn the move, doesn't know it<br/>berry: the berry helps it (rules below)"}
    R -->|"yes"| COL["colour, wiggles (party menu anim 1)"]
    R -->|"no"| GREY["grey, still on frame 0"]
    SW["L/R switches pocket (SwitchBagPocket)"] --> P
    USE["choose a TM > USE"] --> ASK["boot-up sound, then 'Teach X to a POKéMON?'<br/>(no 'Booted up a TM.' / 'It contained X.')"] --> PM["party menu, as vanilla"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class OPEN,P,BAG,PANEL,CUR,R,COL,GREY,SW,USE,ASK,PM done
```

- **Grey without extra palettes:** each icon's two frames are decompressed into RAM once and every pixel is remapped to
  one shared 15-step grey ramp (values 10-25 of 31) by the brightness of its colour. A grey icon points its sprite at
  that copy and the grey palette; a colour icon gets its own frames and palette back. So the panel costs the 6 icon
  palettes + 1, whatever the party.
- **The item box:** six icons need the whole left side, so in the panel pocket the item picture box (graphics/bag/
  menu.bin, columns 0-4, rows 8-12) is overwritten with the stripe tile and the description box's top edge, and
  the item icon sprite is hidden. Leaving the pocket puts the saved tiles back.
- **Close Bag row:** every icon grey.
- **Berry rules** (G21-b, `IsBerryRelevant`, approved by the user): Oran, Sitrus, Leppa, Lum, Enigma, Jaboca, Rowap, Kee, Maranga, Ganlon, Apicot, Salac, Lansat, Starf, Micle and Custap: everyone. Type-resist berries (Occa…Roseli): the type is super effective on the Pokémon's types, an absorbing ability counting as immune (Flash Fire, Well-Baked Body; Water Absorb, Storm Drain, Dry Skin; Volt Absorb, Lightning Rod, Motor Drive; Sap Sipper; Levitate, Earth Eater). Chilan: anyone a Normal hit touches (not Ghosts). Cheri/Chesto/Pecha/Rawst/Aspear/Persim: grey if the type or ability blocks the status (Electric, Limber; Insomnia, Vital Spirit, Sweet Veil; Poison/Steel, Immunity, Pastel Veil, Poison Heal; Fire, Water Veil, Water Bubble, Thermal Exchange; Ice, Magma Armor; Own Tempo; Comatose and Purifying Salt for all five statuses). Figy/Wiki/Mago/Aguav/Iapapa: grey if the nature dislikes the flavour. Liechi/Petaya: knows a damaging physical/special move. Pomeg…Tamato: has EVs in that stat. Pokéblock-only berries (no hold effect): never.

## 4. Evolving is the player's choice (G21-d, built 2026-12-24)

Code: `src/jade_evolve.c`, `include/jade_evolve.h`; hooks in `src/battle_main.c` (`TryEvolvePokemon`), `src/overworld.c`
(`CB2_Overworld`), `src/party_menu.c` (`MENU_EVOLVE`, `CursorCb_Evolve`, `PartyMenuTryEvolution`, the Rare Candy at the
level cap). Tests: `test/jade_evolve.c`. Try it: `py jade/tools/jade.py play --evolve` (a weak wild battle takes
Bulbasaur and Charmander to Lv16). Captures: `jade.py shot evolve jade/tools/shot/evolve.txt`.

```mermaid
flowchart TD
    LV["a party Pokémon levels up in battle<br/>(gLeveledUpInBattle)"] --> END["battle ends: TryEvolvePokemon<br/>(screen already faded out)"]
    END --> Q{"JadeEvolve_CanEvolve?<br/>EVO_MODE_NORMAL, not an egg,<br/>no Everstone / Condensed Will"}
    Q -->|"yes"| QUEUE["JadeEvolve_QueueNotice<br/>(personality, at most 6, no repeats)"]
    Q -->|"no"| NONE["nothing"]
    QUEUE --> OW["overworld, fade-in done: JadeEvolve_FieldUpdate<br/>(CB2_Overworld, every frame)"]
    OW --> BAN["the battle's level-up banner as 3 sprites (64+32 px + icon),<br/>blend-immune palettes: slides in from the left 8 px/frame,<br/>stays 2 s, slides out 16 px/frame; then the next one"]
    BAN -.->|"another screen takes over"| DROP["the queue is dropped"]
    PM["party menu > a Pokémon"] --> EV{"can evolve now?"}
    EV -->|"yes"| OPT["EVOLVE under SUMMARY"] --> SCENE["evolution scene (B still cancels)"] --> BACK["back to the party menu"]
    PM --> RL{"a move to relearn? (G21-k)"}
    RL -->|"yes"| RLO["RELEARN after SUMMARY / EVOLVE"] --> RLS["the relearner (SELECT: level-up, egg, TM, tutor;<br/>L/R: previous/next party member with moves, G21-l)"] --> BACK
    RC["Rare Candy level-up"] --> MSG["'X can evolve!' in the party menu, no evolution"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class LV,END,Q,QUEUE,NONE,OW,BAN,DROP,PM,EV,OPT,SCENE,BACK,RC,MSG,RL,RLO,RLS done
```

- The banner text is drawn into a window's RAM buffer that is never shown on a BG, then copied into the sprite sheets;
  so it never disturbs the field's windows and a script can talk under it.
- The queue holds personalities and is checked again when shown, so a Pokémon released by a Nuzlocke death (after
  the battle) gets no banner.
- The party menu's action list grew from 8 to 16 entries: with every badge, inherent HMs (goal 15) already fill it
  (Bulbasaur in the `--evolve` boot lists SUMMARY, EVOLVE, Cut, Flash, Rock Smash, Strength, SWITCH, ITEM, CANCEL).
  The window fits 9 rows on screen, so **a list longer than 7 entries puts the field moves in a FIELD MOVES sub-list**
  (user, 2026-12-24: "handle long list menu with sub-menus"): SUMMARY, EVOLVE, FIELD MOVES, SWITCH, ITEM, CANCEL;
  FIELD MOVES (in the field-move colour) opens the moves plus CANCEL in the same window, and CANCEL or B goes back
  to the main list. Shorter lists keep the moves inline as in vanilla. Captures:
  `jade.py shot evolve jade/tools/shot/party_field_moves.txt`.
- **RELEARN** (G21-k, 2026-12-31): moved here from the summary screen's START prompt (now off). `CursorCb_Relearn` sets
  `RELEARN_MODE_PARTY_MENU`; `Task_MoveRelearner_Quit` then goes to `CB2_JadeReturnToPartyMenu` (also EVOLVE's way back).
  Capture `party_relearn.txt` (boot `bag`).
  **L/R** (G21-l, 2026-12-31) move to the previous / next party member with a move to relearn (`JadeRelearner_SwitchMon`,
  skipping eggs and ones with none; same list if it has moves, else its first), and the party cursor returns on the last one
  shown. Not for a script's relearner (one given Pokémon); with the L=A button mode only R works. Left/right still swap
  the battle/contest details (they shared L/R before).

```mermaid
flowchart LR
    SEL["party menu > a Pokémon"] --> CNT{"SUMMARY + EVOLVE? + RELEARN? + field moves<br/>+ SWITCH + ITEM + CANCEL > 7?"}
    CNT -->|"no"| INL["field moves inline (vanilla)"]
    CNT -->|"yes"| SUB["one FIELD MOVES entry"] --> LIST["sub-list: the moves + CANCEL"]
    LIST -->|"CANCEL / B"| SEL
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class SEL,CNT,INL,SUB,LIST done
```

## 3. The start menu as an icon grid (G21-c, built 2026-12-24)

User's picks: layout B (full screen, Sword/Shield-like), teal jade, the stripes see-through at 31% over the field, R
saves, L opens DexNav, every start menu. `src/jade_start_menu.c` draws it; `src/start_menu.c` builds the entries
(`OpenStartMenuGrid`) and handles input. Graphics come from `py jade/tools/startmenu_mock.py export` (graphics/jade/
start_menu/, `src/data/jade_start_menu_icons.h`); the plain run of the script draws the approval renders. Tests:
`test/jade_start_menu.c` (layout, D-pad). Captures: `jade.py shot bag jade/tools/shot/start_menu.txt`,
`jade.py shot dexnav jade/tools/shot/start_menu_shortcuts.txt` (render_shot.py now emulates windows and blending).

```mermaid
flowchart TD
    START["START in the field"] --> BUILD["BuildStartMenuActions (vanilla lists:<br/>normal, Safari, link, Union Room, Pike, Pyramid, multi room)"]
    BUILD --> OPEN["JadeStartMenu_Open: BG0 full screen, scrolled 4 px so rows centre;<br/>top bar: name + money / Safari steps and balls / Pyramid floor;<br/>cards 5x6 tiles, 5 per row; bottom bar: L DEXNAV, R SAVE/REST, B CLOSE<br/>(a hint only when that entry is in the menu)"]
    OPEN --> DARK{"dark map?<br/>Flash level or Battle Pyramid"}
    DARK -->|"no"| SEE["see-through: BG0 blended over the field at 5/16;<br/>cards in the OBJ window (card-shaped invisible sprites),<br/>bars in WIN0/WIN1: no colour effects there, so only the stripes blend"]
    DARK -->|"yes (WIN0 is the Flash circle)"| SOLID["solid menu, windows untouched"]
    SEE --> IN["input"]
    SOLID --> IN
    IN -->|"D-pad"| MOVE["JadeStartMenu_Move: left/right in reading order with wrap;<br/>up/down to the nearest card of the other row"]
    IN -->|"R / L"| SC["jump to SAVE (REST) / DEXNAV and select it<br/>(no L when the L=A button option is on)"]
    IN -->|"A"| SEL["vanilla callbacks; the grid closes when the screen is black<br/>(RemoveExtraStartMenuWindows), or before the save / retire dialogs"]
    IN -->|"B / START"| CLOSE["JadeStartMenu_Close: registers, BG0, window palettes restored"]
    SEL -->|"back from a screen"| OPEN
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class START,BUILD,OPEN,DARK,SEE,SOLID,IN,MOVE,SC,SEL,CLOSE done
```

- BG0 tiles while open: shared chrome 0x001-0x018, top bar window 0x020, bottom bar 0x07A, label windows 0x0B6,
  icon tiles 0x11A-0x17B (below the message box's 0x194). BG palette 13 = chrome; 14/15 = the two icon palettes
  (the window palettes, reloaded by `LoadMessageBoxAndBorderGfx` on close). None of them get the weather or
  time-of-day tint.
- Icons: 24x24, 13 kinds fitted into two shared 13-colour palettes (index 1 = card fill, 2 = the selected card's
  cream, swapped in when a card is selected). POKéMON/DEXNAV come from the Poké Ball/Poké Radar item icons.
  The OPTION gear was redrawn after the playtest (user: "a bit rough"): drawn at 16x with straight teeth every 45°
  and reduced by pixel coverage, so all eight teeth are symmetric.
- A task rewrites the blend registers every frame while the menu is open (weather may touch them).

## Open

## 5. Every Jade item has its own icon (G21-f, 2026-12-24)

No Jade item borrows another item's picture. The user asked for this once; it is done for every new item unasked.

```mermaid
flowchart LR
    NEW["New Jade item,<br/>or audit lists a borrower"] --> Q{"Is it in a<br/>later game?"}
    Q -->|yes| DL["Serebii itemdex sprites/pgl or PokeAPI<br/>into a new scratchpad folder"] --> AD["item_icon.py adapt<br/>drop outline, fit 22x22,<br/>14 colours + new outline"]
    Q -->|no| RC["recipe in item_icon_recipes.py<br/>(pixel_icon shapes + ramps)"] --> DR["item_icon.py draw"]
    AD & DR --> PV["look at out/item_icons/&lt;name&gt;.png"] --> WI["item_icon.py wire ITEM_X name<br/>INCGFX + externs + iconPic"] --> AU["audit: 0 borrowers"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class NEW,Q,DL,AD,RC,DR,PV,WI,AU done
```

- Done: Eon Flute (adapted from the ORAS bag sprite; was the Poké Flute's), Cosmic Rune (drawn: a cratered meteorite
  with a psychic-pink theta; was the Meteorite's), Red and Blue Orbs (re-adapted from the later 80x80 art).
- `audit` knows the families that share one picture on purpose (potions, mints, plates, gems, tera shards…), each
  item recolouring it with its own palette; those are fine.

## 6. Battle info menu (G21-g, built 2026-12-25)

The L-button Battle Status menu in battle (`src/battle_info.c`, the expansion's, reworked). Mock and icons first:
`py jade/tools/battleinfo_mock.py` (approval renders, out/battleinfo_mock/), `py jade/tools/battleinfo_icons.py`
(the icon sheet) and `... battleinfo_icons.py export` (writes `graphics/jade/battle_info/` and
`src/data/jade_battle_info_gfx.h`; never hand-edit those). Test: `test/battle/jade_battle_info.c`. Try it:
`play --deoxys`, L in the action menu.

```mermaid
flowchart TD
    L["L in the action menu"] --> OV["Overview<br/>field bar: weather, terrain, rooms (icon + turns; names when they fit)<br/>foe strip / your strip: screens, hazards, once per side<br/>cards: name, Lv, HP bar, HP (yours: 72/120, foes: 49%), status,<br/>up to 4 own-condition icons (3 + '+N' when more)"]
    OV --> CUR["D-pad: the highlighted card (lighter fill, white rim) is the cursor;<br/>fainted cards are skipped"]
    CUR --> PAN["panel follows the cursor: owner, Ability, Item,<br/>7 stat rows: arrows + multiplier only (×1.5, ×0.67; acc/eva ×1.33...)"]
    PAN --> REV{"foe?"}
    REV -->|"yes"| HID["Ability ??? until shown (pop-up, message);<br/>Item ??? until shown, 'None' once it is lost;<br/>a consumed item struck through in red"]
    REV -->|"no"| ALL["everything shown"]
    OV -->|"A"| DET["Detail page (L/R cycle Pokémon)<br/>Ability/Item with the same ??? rules, multipliers beside the pips,<br/>effects grouped: This Pokémon / Your side or Foe's side / Field,<br/>16 px rows with icons, '3 left' / '2 layers' (bare numbers when a name is long),<br/>outlined row = cursor, gold group headers the cursor skips"]
    DET -->|"B"| OV
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class L,OV,CUR,PAN,REV,HID,ALL,DET done
```

- **Reveal tracking:** `struct PartyState` (battle memory in `gBattleStruct`, not the save) gained `abilityShown` and
  `itemShown`, set in `RecordAbilityBattle` / `RecordItemEffectBattle` (`src/battle_ai_record.c`). `gBattleHistory`
  alone can't be used: with omniscient AI flags `Ai_UpdateSwitchInData` fills it from the AI's party data on switch-in.
  `BattleInfo_IsAbilityKnown` / `BattleInfo_GetShownItem` (`include/battle_info.h`) apply the rules; a consumed item
  comes from `usedHeldItem`. `B_INFO_OPPOSING_INFORMATION` (config) still shows everything when TRUE.
- **Layers:** BG0 text (palette 15; spare slots 13/14 = gold, dim), BG2 icons (charblock 2, map 29, priority 1),
  BG1 backdrop (priority 2): the stock 80 tiles + 10 chrome tiles at 0x50 (a rounded box inset 1 px and the ink).
  BG palettes 1-6: chrome (player, player selected, foe, foe selected, panel player, panel foe), 7-14: icons. The
  cursor highlight is the card redrawn with the selected palette.
- **Icons:** 93, 16x16 (14x14 glyph + 1 px dark stroke, no tile behind), cut from the battle-animation sprites
  (Spikes' caltrops one per layer, Perish Song's note, Leech Seed's sprout, the confusion duck...), a few drawn.
  The export splits them into 8 groups of similar colours (k-means) and gives each group one 14-colour palette.
  States with no picture use the generic one. A foe's Illusion shows the imitated Pokémon on the cards.

## 7. Move info panel (G21-h, built 2026-12-25)

L in the FIGHT menu (`src/jade_move_info.c`; it replaces the expansion's move description box in
`MoveSelectionDisplayMoveDescription`, `src/battle_controller_player.c`). Mock: `py jade/tools/moveinfo_mock.py`
(out/moveinfo_mock/). Test: `test/battle/jade_move_info.c`. Try it: `play --deoxys`, FIGHT, L.

```mermaid
flowchart TD
    L["L in the FIGHT menu"] --> P["panel: screen width, y 56..111 (under the foes' HP boxes, above the move list),<br/>background 70% over the battle; your HP boxes stay on top at the right"]
    P --> H["header band in the move type's colour: name, Contact / target / Priority +N, category icon"]
    H --> N["Power base → after your boosts (base power modifiers × STAB/Tera × weather, vs the first foe), Acc."]
    N --> K{"category"}
    K -->|"damaging"| D["a row per foe: name (dim + ? = its ability or item not shown yet, left out),<br/>HP bar with the hit taken off (red certain, yellow the roll, green left),<br/>min-max % of its max HP under the bar (G29-i), KO / KO? / N hits at its HP now; Immune / No effect"]
    K -->|"stat-change status"| S["stat multipliers now → after (×0.4 → ×0.5), Contrary/Simple when known;<br/>foes: a row each with the first stat"]
    K -->|"Skill Swap"| W["the ability each foe would give, ??? until shown"]
    K -->|"other status"| X["the description's first two lines, rewrapped"]
    D --> C["L or B closes: the screen as it was"]
    S --> C
    W --> C
    X --> C
    P --> A{"A with the panel open: picks the move"}
    A -->|"one target to choose (doubles)"| T["target selection: the panel stays and follows the blinking target:<br/>power line against it, its row gold-marked (the ally's row when the cursor is on it);<br/>B: back to the panel; A: the move is used, panel closed"]
    A -->|"spread, self or singles"| U["panel closed, the move used as usual"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class L,P,H,N,K,D,S,W,X,C,A,T,U done
```

- **Estimate:** `AI_CalcDamage` (the AI's dry run, `updateFlags` off, rolls 85-100%) with `gAiLogicData`'s ability and
  hold-effect arrays swapped for what the player knows (`BattleInfo_IsAbilityKnown` / `BattleInfo_GetShownItem`, flow
  §6) and put back after. Real stats (user, 2026-12-25). Off in link battles. The power line: `GetMoveInfoPower`
  (`src/battle_util.c`), computed against the focused target in target selection, else the first foe.
  `JadeMoveInfo_EstimateDamage` is what the test checks. The battle's random state (`gRngValue`, `gRng2Value`) is
  saved and put back around every estimate: some moves roll during a dry run (Present), and drawing the panel must
  not change the next real roll.
- **Accuracy** (G29-k, user 2026-12-31): `JadeMoveInfo_GetAccuracy` runs the hit check's own `GetTotalAccuracy` against the
  focused foe with the known abilities and items (`CanMoveSkipAccuracyCalc` first): the number is white at 100, yellow
  under, green over; "-" green for a sure hit now (No Guard, Lock-On), white for moves that never check. The closed
  bar's text is unchanged. Capture `move_info_acc.txt` (boot `holiday`).
- **Hint tabs** (G21-j, user 2026-12-31): the Battle Info, last-used Ball and Move Info tabs at the left slide 1.5 px a
  frame (`JadeHintSlide`, `src/battle_interface.c`; Emerald's were 1 px).
- **Target selection** (user, 2026-12-25): moves whose numbers depend on the target (Brine, Hex, Low Kick…) update as
  the cursor moves. `JadeMoveInfo_ShowTarget(battler, target)` redraws with that focus; the hooks are in
  `HandleInputChooseMove` (A, entering target selection) and `HandleInputChooseTarget` (D-pad, A, B).
- **Layers:** BG2 (priority 1, charBase 1, map 30) holds the panel's 9-slice background: tiles built at run time at
  charBase-1 tile 0x1F0 (VRAM 0x7E00, past every battle window's tiles), palette 12 (free in battle). Alpha blend
  BG2 over BG1/BG3/OBJ/backdrop at 11/16 : 5/16; WININ/WINOUT opened so the blend applies everywhere. The text is a
  BG0 window (16x7 tiles at the old description box's tiles 0x350, palette 12), solid. Battler sprites (priority 2)
  sit under the panel, HP boxes (priority 1) over it. Opening saves BLDCNT, BLDALPHA, WININ, WINOUT, BG2CNT, BG2's
  visibility and scroll, and the 7 BG2 map rows; closing puts them back. The "L Move info" prompt is hidden meanwhile.

## 8. Running Shoes from the start and AUTO RUN (G21-i, built 2026-12-26)

```mermaid
flowchart TD
    NG["New game (also the run after a lost one)<br/>NewGameInitData sets FLAG_SYS_B_DASH"] --> M{"Options > AUTO RUN"}
    M -->|"OFF (default)"| V["walk; hold B to run"]
    M -->|"ON"| D{"DexNav search running?<br/>(its target flees from a runner)"}
    D -->|"yes"| V
    D -->|"no"| R["run; hold B to walk"]
    MOM["Mom in Littleroot after the Pokédex:<br/>sees the player off, no shoes"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class NG,M,V,D,R,MOM done
```

Code: `JadeAutoRun_WantsToRun` (`src/field_player_avatar.c`), the AUTO RUN entry in `src/option_menu.c`,
`optionsAutoRun` (a former padding bit in SaveBlock2: no layout change, old saves load OFF). Tests: `test/jade_auto_run.c`.
Capture: `jade.py shot bag jade/tools/shot/auto_run.txt`. Wild Pokémon in the overworld notice a running player from any
side, so sneaking up on one with AUTO RUN on needs B held.

## Open

- Nothing open for goal 21.

## 9. Grouped Options menu (goal 24, G24-a to k; design approved 2026-12-27)

**Built 2026-12-27:** the tabbed menu with the settings that existed, the new-game steps with the five run settings, and the GAME,
BATTLE, CONTROLS, DISPLAY and SOUND pages: every approved setting; not playtested by the user.

Code: `src/option_menu.c` (rewritten), `include/option_menu.h`; tab icons from `py jade/tools/options_mock.py export`
(`graphics/jade/options/`). Tests: `test/jade_options.c`. Captures: `jade.py shot bag jade/tools/shot/options.txt`.
A setting is one entry in its page's table (label, choices, help per choice, get/set on the save); changes are saved at
once and B leaves (no CANCEL row). The help box shows the chosen FRAME as a sample. Up from the first row (or Down from the
last) goes to the tabs, in every button mode. RUN rows and a Hard/Radical BATTLE STYLE are locked.

New-game steps: `src/jade_run_settings.c` (rewritten; same JadeOption entries, on a copy of the choices until the game starts).
The look of both screens (rows, boxes, stripes) is `src/jade_settings_ui.c`. Hard/Radical lock LEVEL CAP and BATTLE ITEMS and
the cursor skips them. Try: `jade.py play --newgame` (steps, then Route 101 with a party). Tests: `test/jade_run_settings.c`.
Captures: `jade.py shot newgame jade/tools/shot/new_game.txt`.

| Run setting | Flag | Read by |
|---|---|---|
| LEVEL CAP | `FLAG_JADE_LEVEL_CAP` | `JadeTier_HasLevelCap` → `GetCurrentLevelCap` |
| PARTY EXP. | `FLAG_JADE_PARTY_EXP` (`I_EXP_SHARE_FLAG`) | `IsGen6ExpShareEnabled` |
| BATTLE ITEMS (set = off) | `FLAG_JADE_NO_BATTLE_ITEMS` | `JadeTier_BlocksBagVsTrainers` → `IsAllowedToUseBag` |
| SLEEP CLAUSE | `FLAG_JADE_SLEEP_CLAUSE` (`B_FLAG_SLEEP_CLAUSE`) | `IsSleepClauseEnabled` |
| INVERSE TYPES | `FLAG_JADE_INVERSE_RUN` | `IsInverseBattle` in `battle_util.c` (with the one-battle flag `B_FLAG_INVERSE_BATTLE`) |

GAME page (G24-f): `src/jade_game_options.c`; SaveBlock2 bits, 0 = as before. Captures in play:
`jade.py shot holiday jade/tools/shot/options_game.txt` (and `options_nickname.txt` for a catch with SKIP and with ASK).

| Setting | Bit | Read by |
|---|---|---|
| FOLLOWER ON/OFF | `optionsFollowerOff` | `UpdateFollowingPokemon`; walking steps for evolutions still count |
| NICKNAMES ASK/SKIP | `optionsNicknamesSkip` | `BattleScript_TryNicknameCaughtMon`; catches only (gifts still ask), Nuzlocke still names |
| REPEL ASK/AUTO | `optionsRepelAuto` | `EventScript_SprayWoreOff`; the weakest one in the Bag, Lures too, a short message without a button |
| EVOLVE NOTICE ON/OFF | `optionsEvolveNoticeOff` | `JadeEvolve_QueueNotice`; the party menu's EVOLVE stays |
| AUTOSAVE OFF/ON | `optionsAutosave` | below |

```mermaid
flowchart LR
    H["nurse, or a heal outside a Center<br/>(Mom, rest stops)"] --> Q["JadeAutosave_Request"]
    BA["badge fanfare"] --> Q
    Q --> W{"script over, controls free,<br/>player standing still?"}
    W -->|"no: wait"| W
    W -->|"yes"| C{"saved by hand once in this game,<br/>and START has SAVE here?"}
    C -->|"no"| X["dropped"]
    C -->|"yes"| SV["message, save, chime<br/>jade_autosave.inc"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class H,BA,Q,W,C,X,SV done
```

BATTLE page (G24-g): `src/jade_game_options.c`; captures `jade.py shot holiday jade/tools/shot/options_battle.txt`.
"Seen" and "caught" are the Pokédex's; a species counts as seen from the battle after its first one.

| Setting | Bits | Read by |
|---|---|---|
| BATTLE TEXT NORMAL/FAST | `optionsFastBattleText` | `Cmd_waitmessage`, `Cmd_pause`: half the wait; not in link battles |
| EFFECTIVENESS OFF/SEEN/ALWAYS | `optionsEffectiveness` (0 = SEEN) | `ShouldShowTypeEffectiveness`, the mark beside PP; the move info panel (L) isn't affected |
| TYPE ICONS OFF/CAUGHT/SEEN/ALWAYS | `optionsTypeIcons` | `src/type_icons.c`: in the corner of the HP box (§10), "?" for a foe the setting hides; an Illusion shows its disguise |
| FOE HP BAR/PERCENT | `optionsFoeHpPercent` | `battle_interface.c`: a taller box with bar and percentage in single battles; START swaps to it in doubles |

Type analysis is unlocked after the first badge (G24-h): `FLAG_JADE_TYPE_ANALYSIS`, `JadeTypeAnalysis_GetStepScript`,
`data/scripts/jade_type_analysis.inc`; captures `jade.py shot holiday jade/tools/shot/type_analysis.txt`. The test boots that set the
badge also set the flag.

```mermaid
flowchart LR
    S0["new run<br/>EFFECTIVENESS and TYPE ICONS: OFF, locked<br/>foes' types in the battle info menu: ?"] --> B1["Roxanne beaten:<br/>FLAG_BADGE01_GET"]
    B1 --> O{"third step in a town,<br/>city or route?"}
    O -->|"no"| O
    O -->|"yes"| CALL["the POKéDEX rings: PROF. BIRCH<br/>has updated it"]
    CALL --> U["FLAG_JADE_TYPE_ANALYSIS<br/>both rows unlocked<br/>(TYPE ICONS OFF becomes ALWAYS, 2026-12-30)"]
    OLD["older save with the badge"] --> O
    U -->|"a lost run starts over"| S0
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class S0,B1,O,CALL,U,OLD done
```

CONTROLS page (G24-i): captures `jade.py shot holiday jade/tools/shot/options_controls.txt`.

| Setting | Saved as | Read by |
|---|---|---|
| BUTTON MODE, AUTO RUN | as before | |
| BIKE MACH/ACRO | the bike in the Bag itself (`JadeBike_Change`), also the registered one | nothing else: Rydel's shop and this row always agree. Locked without a bike in the Bag and while riding |
| B IN BATTLE NOTHING/RUN | `optionsBMovesToRun` | `HandleInputChooseAction` in the player and Safari controllers; wild battles only |
| R IN BATTLE BALL/OFF | `optionsLastBallOff` | `CanThrowLastUsedBall`: no window and no throw |

DISPLAY page (G24-j): captures `jade.py shot holiday jade/tools/shot/options_display.txt`.

| Setting | Bits | Read by |
|---|---|---|
| TEXT SPEED, FRAME, POKéMON SIZES | as before | |
| AUTO TEXT OFF/ON | `optionsAutoText` | A finished page goes on after 150 frames (2.5 s); A and B still work. Pages: `TextPrinterWait*` in `src/text.c`; the last page: `waitbuttonpress` and phone calls. Questions, menus and braille still wait |
| DAY TINT FULL/SOFT/OFF | `optionsDayTint` | `UpdateTimeOfDay` → `JadeDayTint_Apply`: SOFT halves the tint, OFF draws the day (no lit windows, no lamps). `gTimeOfDay` is unchanged, so encounters, evolutions and night music follow the clock |

SOUND page (G24-k): captures `jade.py shot holiday jade/tools/shot/options_sound.txt`. Two bytes of SaveBlock2's old `filler_90`; 6 are left.
The volumes are drawn as ten bars and stop at both ends (`isVolume` in the row's entry).

| Setting | Saved as | Read by |
|---|---|---|
| OUTPUT | as before | |
| MUSIC, SOUND EFFECTS 0-10 | `optionsMusicDown`, `optionsEffectsDown` (steps below full) | `TrkVolPitSet` in `src/m4a.c` → `JadeSound_ScaleVolume`: the BGM player, and every other one (effects, cries, short tunes) |
| LOW HP ALARM ON/ONCE/OFF | `optionsLowHpAlarm` | `HandleLowHpMusicChange` → `JadeSound_StartLowHpAlarm`; ONCE stops it after 150 frames (`JadeSound_Update`, main loop) |

Renders: `py jade/tools/options_mock.py`. Layout A: icon tabs on top, L/R changes page
(with L=A on, Up from the first row reaches the tabs).
The stripes slide on both screens (G24-d): their own BG layer, scrolled 1 px every 12 frames and reset after 12 px (one
period), so the loop is seamless. Preview: `out/options_mock/stripes.gif`.

```mermaid
flowchart LR
    OPT["OPTION"] --> G["GAME<br/>built: follower, nicknames, Repel,<br/>evolve notice, autosave"]
    OPT --> B["BATTLE<br/>built: animations, style, text,<br/>effectiveness, type icons, foe HP"]
    OPT --> C["CONTROLS<br/>built: button mode, auto run, bike,<br/>B in battle, R in battle"]
    OPT --> D["DISPLAY<br/>built: text speed, auto text, frame,<br/>Pokémon sizes, day tint"]
    OPT --> S["SOUND<br/>built: output, music, sound effects,<br/>low HP alarm"]
    OPT --> R["RUN (read-only)<br/>difficulty, Nuzlocke, DexNav, level cap,<br/>party EXP., battle items, sleep clause, inverse types"]
    READY -->|"locked for the run"| R
    S5 -->|"set at the start"| D
    NEW["new-game settings (also after a lost run)"] --> S1["1 Difficulty"] -->|"A"| S2["2 Nuzlocke<br/>+ DexNav only when it is on"] -->|"A"| S3["3 Leveling<br/>level cap, party EXP."] -->|"A"| S4["4 Battle rules<br/>battle items, sleep clause, inverse types"] -->|"A"| S5["5 Speed (G24-m)<br/>text speed, animations:<br/>DISPLAY's and BATTLE's Options, changeable later"] -->|"A"| READY["6 Ready? summary"]
    S1 -.->|"START skips; B goes back a step"| READY
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class OPT,G,B,C,D,S,R,NEW,S1,S2,S3,S4,S5,READY done
```

## 10. HP boxes (goal 26, G26-a to d; built 2026-12-27, not playtested)

```mermaid
flowchart LR
    ENG["battle_interface.c<br/>sprites, bar timing"] -->|"SetBar, SetHp, DrawHeader, DrawLowerRow"| BOX["jade_healthbox.c<br/>draws inside the card"]
    ART["jade/tools/hpbox_art.py"] -->|"cards, colours, signs"| BOX
    BAR["the bar's sprite callback"] -->|"every 8 frames: types, stat stages, Trainer's party"| BOX
    BAR -->|"24 frames after a hit"| DRAIN["pale lost HP drains"]
```

An index card with the types merged into its top right corner, inside the card's outline.

| Part | Single battles | Double battles |
|---|---|---|
| Header | name, gender, level (the Mega sign replaces "Lv"), types | the same |
| Bar | 100 px, marks at 1/2 and 1/4, lost HP pale and then draining | the same, shorter beside a status |
| Lower row | caught ball, status, stat changes (three dots when more), HP (foe: FOE HP PERCENT) | caught ball and status left of the bar; START swaps bar and number |
| Below the foe's card | the Trainer's Pokémon, gray once fainted | - |

- Types follow TYPE ICONS and Birch's call (`GetBattlerPublicType` in `src/type_icons.c`); unknown ones show "?". They stay on the
  card, no longer only while choosing a move. With TYPE ICONS OFF the card is plain.
- The types are a sprite of their own with one shared palette (`TAG_JADE_BOX_TYPES_PAL`). To make room, the Mega/Tera/Primal palettes
  now load when first shown instead of in every battle.
- That sprite is one more per battler, so `MAX_SPRITES` is 68 instead of 64: Gen 3's animations in double battles come close to the
  limit, and passing it is a crash screen. `JadeBox_Create` raises `gOamLimit` with it.
- Stat changes are not drawn in link battles. Predicted damage was left out (user); the move info panel (L) has it.
- Captures (boot `holiday`): `hpbox.txt`, `hpbox_doubles.txt`, `hpbox_trainer.txt`, `hpbox_special.txt`, `hpbox_safari.txt`.
  Tests: `test/jade_healthbox.c`. New look: edit `hpbox_art.py` and run it; the mock-ups are `hpbar_mock.py`, `hpbox_concepts.py`, `hpbox_dex.py`.

## 11. Weather on screen in battle (G26-e, built 2026-12-27, not playtested)

```mermaid
flowchart TD
    W["gBattleWeather, read every frame<br/>(JadeBattleWeather_Update in BattleMainCB2)"] --> K{kind}
    K -->|rain, heavy rain| R["Emerald's raindrops fall and splash on the field, background a little darker"]
    K -->|snow, hail| S["flakes or hailstones drift down to the text box"]
    K -->|sandstorm, strong winds| D["sand grains or wind streaks blow from the right"]
    K -->|sun, harsh sun, fog| T["the background is tinted; sunlight pulses slowly<br/>(not in space battles: user, 2026-12-31)"]
    R & S & D --> L{"more than 12 sprite slots free?"}
    L -->|yes| N["a new particle"]
    L -->|no| X["none until slots free up"]
    FULL["a move's animation finds the table full"] -->|"takes a particle's slot"| OK["no crash screen"]
```

- The user, 2026-12-27: the weather plays all battle long, so the weather icon is gone (`B_SHOW_WEATHER_INDICATOR` FALSE) and
  the one-off "rain continues" animations of every turn are left out. The turn's message ("Rain continues to fall.") stays.
- `src/jade_battle_weather.c`. Particles: Emerald's raindrops (`graphics/weather/rain.png`) and `graphics/jade/battle_weather/particles.png`
  (Emerald's two snowflakes, hail, sand, a wind streak; one palette: the rain's, with sand colours in 9 to 11).
- Particles stay during move animations. Blizzard in heavy rain peaked at 54 of 68 sprites. When the table is full, `CreateSprite`
  takes a particle's slot (`JadeBattleWeather_TakeSpriteSlot`, `src/sprite.c`). Checked by filling the table in rain: every slot
  a particle held was given up, and the game did not crash.
- The tint changes palettes 2 to 4 (the battle background) only while no fade or animation runs. A redrawn background (after the Bag,
  or a move that restores it) gets the tint again.
- At x2-x8 the particles keep their pace: the extra passes skip `JadeBattleWeather_Update` and the particles' callbacks, and pause
  their sprite animation (2026-12-30).
- They use their own random numbers, so battles play out as before. Off in the test runner (`TESTING`), which still checks the old animations.
- Captures (boot `holiday`): `battle_weather.txt` (every kind), `battle_weather2.txt` (Blizzard in heavy rain), `battle_weather3.txt`
  (a full sprite table, the Bag and back).

## 12. Sword/Shield-style battle menus (goal 29, G29-a to j; steps 1-5 and the move info bar built 2026-12-29/30, not playtested)

```mermaid
flowchart TD
    MSG["messages: the short bar<br/>(32 px teal under the old box's frame, BG0 rows 15-19)"]
    ACT["CHOOSEACTION"] --> CMD["command stack on the right:<br/>Fight, Pokémon, Bag, Run<br/>(Safari: Ball, Pokéblock, Go Near, Run; the park: Ball, Run)"]
    CMD -->|"up/down, round from the end"| CMD
    CMD -->|"A on Fight"| MOV["move stack: the moves in their types' colours (muted), name and PP"]
    MOV -->|"up/down, round"| MOV
    MOV --> INFO["the bar shows category · power, then how well it works<br/>on the foe (or the accuracy), with a tail to the chosen move"]
    INFO -->|"L"| OPEN["the bar slides up (BG2) with the move info panel's details (§7);<br/>the tail comes back when it is up"]
    OPEN -->|"L or B"| INFO
    MOV -->|B| ACT
    TODO["todo: Z-move view"]:::todo
    classDef todo fill:#553,stroke:#aa6
```

- `src/jade_battle_ui.c`, `include/jade_battle_ui.h`. On in every battle but the Battle Arena (its referee boxes keep the old layout).
- BG0's three pages keep their roles (rows 0-19 messages, 20-39 actions, 40-59 moves); `jade/tools/battleui_gfx.py` writes the
  bar's 4 tiles (`textbox.png` tiles 48-51), the map `jade_textbox_map.bin` and `jade_move_bar.png` (the move page's bar with a tail
  to each of the four rows, 136x56 each).
- The player's side is 12 px lower (G29-c): `GetBattlerCoords` and the trainer's back sprite; BG3's rows 11-13 move down a tile,
  row 15 is row 13 flipped and rows 16-19 are ground (`JadeBattleUi_LowerPlayerPlatform`).
- Move and terrain backgrounds (`LoadMoveBg`, G29-l) were drawn for the old box too: rows 0-13 only. The four terrains get
  the foe's whole platform (rows 4-9, cols 14-29) copied under the player at rows 11-16, cols 0-15, and plain rows below
  (`JadeBattleUi_FillMoveBg`). The 31 other affected backgrounds (21 pictures) got their bottom rows from the user's
  AI-backfilled pictures: `jade/tools/move_bg_kit.py pack` (out/move_bg_kit.zip, the part to fill in magenta), `fix RAW_DIR`
  (fits each returned picture to the original's top, removes the generator's sparkle, keeps the top's colours; writes
  `jade/art/move_bg_fill/*.png`, the source to touch up), `apply` (new tiles into the art's unused slots and new rows,
  rows 14-19 into the tilemap, at most 512 tiles: BG0's map starts at 0xC000). Spacial Rend has its own tilemaps and both
  player sides their own art copies. The filled pictures are `.4bpp.lz` in `src/graphics.c`, not `.4bpp.smol`: smol allocates
  its symbol buffer on the heap (Spacial Rend player's ~14.7 KB failed in battle: crash screen); LZ77 needs none. All 21 are in (v0.6.5). Inferno Overdrive is in `STITCH`: the returned fire was redrawn, not continued, so the strip's first
  16 rows are rebuilt block by block from the picture's own texture (`stitch_seam`).
  Captures: `battle_anim_bgs.txt` (all of them), `battle_anim_bgs_fill.txt` (the filled ones), `battle_terrain_bg.txt`.
- The stacks are drawn into windows, so they show and hide with their pages: the command stack in `B_WIN_ACTION_MENU`
  (cols 21-29 of rows 33-39, BG palette 13), the moves in `B_WIN_JADE_MOVES` (cols 17-29 of rows 53-59, palette 14), the move page's
  bar in `B_WIN_JADE_MOVE_BAR` (cols 0-16, palette 0; "Super effective" uses palette 0's unused colour 8, yellow).
- Colours in Emerald's tones (G29-f): a command button is the HP boxes' cream with their dark outline and dark text, a 4 px
  muted colour tab at its left (Fight red, Pokémon green, Bag yellow, Run blue), the chosen one 6 px left with the bar frame's red
  rim (`DrawCommandPill`). A move button keeps its type's colour, 40% greyer and 88% as bright: frame-dark outline, light top
  row, fill, dark bottom rows; the chosen one brighter, 6 px left, white rim.
  `gActionSelectionCursor` keeps Emerald's 2x2 numbers (0 Fight, 1 Bag, 2 Pokémon, 3 Run). Fewer buttons sit at the bottom.
- Emerald's move name, PP and type windows are never printed (their tiles are the move stack's). Z-move view: not shown yet.
- Slides (step 5): a stack's buttons slide in from the right one after another when it appears (`Task_SlideStack`: the finished
  stack is kept in a heap buffer and its bands copied back further left each frame).
- The move info (G29-e): with these menus `jade_move_info.c` draws its details on the bar's teal in its frame, x 0-123 from y 98,
  in a BG2 window (map rows 20-27, tiles 0xF0-0x16F, palette 12 in the frame's colours) and slides it by BG2's scroll from the
  closed bar's place (y 124). While it moves the BG0 bar is empty; once up it shows only the tail (`jade_move_bar.png` 4-7).
  `JadeMoveInfo_Close` slides it down (L or B); `JadeMoveInfo_Hide` closes it at once (a move picked). Arena: the old panel.
  BG2 comes on only once the bar's first picture is in VRAM (`EnableBar`, G29-h): drawing it takes about 4 frames.
  Closing ends with a fade (`closeStep`, `CLOSE_FADE_STEPS` 6): at the bottom the closed bar comes back on BG0 and fades
  in over the details (BLDCNT BG0 onto BG2 only), the icon goes halfway, the L chip returns at the end; then BG2 goes off,
  and a frame later its map, BG2CNT and scroll go back and it comes on again if the battle had it on.
- BG2's map is only ever written while BG2 is off (`BAR_WAIT_*`, G29-h fourth look): trainer battles keep BG2 on (the VS and
  level-up banners, 512 px wide), and a map written straight to VRAM while it showed was drawn for a frame with the old
  BG2CNT (a pink band on opening, the background dotted with teal on closing). Opening: BG2 off, next frame the bar's map,
  BG2CNT and scroll (and the icon, which as a task's sprite shows a frame later), next frame BG2 on. L again during the fade
  turns the fade back and the bar rises from there. Capture: `ui_trainer.txt`, boot `holiday` (a trainer battle).
- BG0 tile 0xFF stays blank (G29-h): a move animation's monbg fills BG1's empty cells with it. The message window is
  0x8F-0xFE for that. While a move shows its own background the live weather's particles hide (`gJadeMoveBgShown`).
- Gimmicks: the expansion's trigger icon (Mega etc.) stays left of the player's HP box, START toggles it (G29-g); capture `ui_mega.txt`.
- Doubles: the player's HP boxes are 4 px higher (y 71 and 97), clear of the stack's top button. Triples (step 4, G29-j, built 2026-12-30): the player's three cards
  stand in a column at the right above the stacks (left Pokémon on top, y 48-108), the foes and their platform a tile higher
  (`sTripleBattlerCoords`, `WidenTriplePlatform`), and the top move's tail is shorter (`jade_move_bar.png` picture 8,
  `MOVE_BAR_TRIPLE_TOP`). Captures `ui_triple.txt`; the three mock-ups `ui_triple_cards_mock.txt`.
- Captures (boot `holiday`): `ui_bar.txt`, `ui_stack.txt`, `ui_moves.txt`, `ui_slide.txt`, `ui_info.txt`, `ui_triple.txt`,
  `ui_triple_mock.txt`. Mock-ups: `jade/tools/battleui_mock.py`, `battleui_info_mock.py`, `battleui_cmd_mock.py`. Tests: `test/jade_battle_ui.c`.

## 13. Friendship heart (goal 32, G32-a; built 2026-12-31, not playtested)

```mermaid
flowchart LR
    SUM["summary screen"] --> PAGE{"POKéMON INFO page,<br/>not an egg?"}
    PAGE -->|"no"| HIDE["heart hidden"]
    PAGE -->|"yes"| FILL["9x8 heart at the nickname row's end:<br/>friendship x 6 / 255 rows filled red from the bottom"]
    FILL -->|"255"| GOLD["all yellow"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class SUM,PAGE,HIDE,FILL,GOLD done
```

- `CreateJadeHeartSprite` (`src/pokemon_summary_screen.c`, made with the status sprite): its callback hides it off the INFO
  page and redraws its 4 tiles in VRAM whenever the shown Pokémon's friendship differs from what it drew, so switching
  Pokémon needs no hook. The level row's end holds the gender symbol, so the heart is on the nickname row (the 9 px the
  nickname leaves free). Capture `summary_heart.txt` (boot `bag`: 128, 255, 0, then SKILLS).
- **Size** (G23-h, 2026-12-31): "SIZE/XL" right-aligned at the end of the TYPE row (`PrintJadeSize`, redrawn with each
  Pokémon in `PrintMonInfo`), the font narrowed to fit the 36 px after two type icons; hidden for eggs and with sizes off.

## 14. Hall of Fame journey record (goal 33, G33-a; built 2026-12-31, not playtested)

```mermaid
flowchart TD
    HOF["Hall of Fame: the team record kept (no save here now)"] --> TEAM["each Pokémon, welcome, confetti, the trainer"]
    TEAM -->|"A"| REC["JOURNEY RECORD: JOURNEY / BATTLES / POKéMON / FUN FACTS<br/>L/R or D-pad: page, A: next, B: back"]
    REC -->|"A on FUN FACTS"| SAVE["SAVING… then THE RECORD IS SAVED. (SAVE_HALL_OF_FAME)"]
    SAVE --> CRED["credits"]
    CONT["continue after that save"] --> HOF2["Hall of Fame replayed, then the record, no save"] --> CRED
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class HOF,TEAM,REC,SAVE,CRED,CONT,HOF2 done
```

- `src/jade_journey.c`: counters + screen. BG3 the background (`journey_gfx.py`: 15 colours, 38 tiles, from the mock), BG0 three
  text windows (header 30x4, card 28x14, footer 30x2; 572 tiles at charblock 0, the BG reads past 512). Text palette 15:
  colours 1-3 are the key icons' (white, dark, light).
- Hooks (one call each): `HandleEndTurn_FinishBattle` (wins, losses, streaks, rematches, close calls, shinies),
  `SetValuesOnFaint` (knockouts, own fainted, Nuzlocke deaths), the move damage step (one-hit KOs: full HP to 0),
  `FinalizeCapture` (first ball), `AddMoney` (money earned), `GiveEggFromDaycare`, Rare Candy, Repel, `ActivateMegaEvolution`,
  item balls and hidden items (`special JadeJourney_ItemFound`), soaring, surf race wins, Delibird mail, map entry (town
  visits, longest session), the season shown. Link, recorded, Frontier and e-Reader battles don't count.
- Two-column pages: 12 rows at 16 px, POKéMON's 15-16 at 13 px (FALLEN only in Nuzlocke). A value too wide takes the narrow font;
  MOST VISITED shows the town's name without CITY/TOWN.

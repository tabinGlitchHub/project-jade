# 95 Menu and UI quality of life

Goal 21 (decisions G21-a to G21-f in [ROADMAP.md](../ROADMAP.md)). Four features, built one at a time after the user
approves each, in the order 1 → 2 → 4 → 3 (3's renders are shown before any code). No save-layout change.

```mermaid
flowchart LR
    F1["1. TM pocket party panel (G21-a)<br/>built and playtested OK 2026-12-24"]
    F2["2. Berries pocket party panel (G21-b)<br/>built and playtested OK 2026-12-24"]
    F4["4. Evolve from the party menu (G21-d)<br/>+ 'X can evolve!' banner after battle<br/>built and playtested OK 2026-12-24"]
    F3["3. Start menu icon grid (G21-c)<br/>teal jade, see-through 31%; R saves, L DexNav<br/>built and playtested OK 2026-12-24"]
    F1 -->|"same panel, new rules"| F2 --> F4 --> F3
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    class F1,F2,F4,F3 done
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
    RC["Rare Candy level-up"] --> MSG["'X can evolve!' in the party menu, no evolution"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class LV,END,Q,QUEUE,NONE,OW,BAN,DROP,PM,EV,OPT,SCENE,BACK,RC,MSG done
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

```mermaid
flowchart LR
    SEL["party menu > a Pokémon"] --> CNT{"SUMMARY + EVOLVE? + field moves<br/>+ SWITCH + ITEM + CANCEL > 7?"}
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

## Open

- Nothing open for goal 21.

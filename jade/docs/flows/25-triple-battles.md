# Triple battles (goal 28)

Black & White triple battles: three Pokémon a side, for a handful of trainers and a few grass patches (ROADMAP G28-a to d).
Upstream (pokeemerald-expansion) has none, so this is engine work. It was built on the branch `triple-battles` in a second
folder with its own WSL copy and merged into `main` on 2026-12-28 (6906c284c6); the folder, the WSL copy and the local branch
were removed on 2026-12-29, when the project went back to one session.

## 1. Positions

```mermaid
flowchart TB
  subgraph Foe["foe side (top of the screen), left to right on screen"]
    OR["OPPONENT_RIGHT (3)"] --- OM["OPPONENT_MIDDLE (5)"] --- OL["OPPONENT_LEFT (1)"]
  end
  subgraph Player["player side (bottom), left to right on screen"]
    PL["PLAYER_LEFT (0)"] --- PM["PLAYER_MIDDLE (4)"] --- PR["PLAYER_RIGHT (2)"]
  end
  PL -.->|"far: not neighbours"| OL
  PR -.->|"far: not neighbours"| OR
```

- The two new positions are 4 and 5, so `position & BIT_SIDE` still gives the side; singles and doubles never use them.
- Neighbours (B/W): every pair is a neighbour except the two edges of one side (left and right allies) and the two far
  corners across (player left with foe left, player right with foe right). The middle Pokémon is a neighbour of all five.
- In a triple battle `IsDoubleBattle()` stays TRUE (spread moves, allies), and `IsTripleBattle()` is the new check.
  There, "the partner" (`GetPartnerBattler`, about 600 uses) means nothing on its own: each use becomes "an ally",
  "each ally" or "the neighbouring ally".

## 2. Rules (G28-a, G28-b)

```mermaid
flowchart TD
  M[a move is chosen] --> T{its target}
  T -->|one Pokémon| A{"long-range move? (mostly Flying moves)"}
  A -->|yes| ANY[any other Pokémon]
  A -->|no| ADJ[a neighbour only]
  T -->|all foes / all others| SP[only the neighbours, spread damage]
  T -->|an ally| AL[a neighbouring ally]
  C[an edge Pokémon's command] --> NS["no Shift (G28-e)"]
  W[wild triple] --> B{"one wild Pokémon left?"}
  B -->|no| NB[no Poké Ball]
  B -->|yes| YB[throw as usual]
```

## 3. Steps

| Step | What | Status |
|---|---|---|
| 1 | engine core: six battlers, positions 4 and 5, neighbours, allies; singles and doubles unchanged | built (§4, §5); a test triple battle plays a turn |
| 2 | moves and abilities: reach, spread moves, ally moves, abilities that touch neighbours; no Shift (G28-e) | built (§6) |
| 3 | the screen: six sprites and HP boxes, target selection (mock-up to the user first; rails G28-f, dim only G28-g) | built (§7) |
| 4 | AI in triple battles | built (§8) |
| 5 | content: the trainers (G28-h), a Triple switch on the trainers page, the grass patches (G28-i), `play --triple` | built (§9) |

Not planned: triple battles over link, with a partner, in the Battle Frontier, or recorded.

## 4. Step 1a: six slots, nothing else changes (done 2026-12-28; full suite as on main)

- `MAX_BATTLERS_COUNT` is 6 (array sizes, "no battler"); `DOUBLE_BATTLERS_COUNT` is 4; `BATTLER_SLOTS_COUNT` is 6 in a triple
  battle and 4 otherwise, for loops that act on battlers. Loops and masks that only clear data keep `MAX_BATTLERS_COUNT`.
- `BATTLE_TYPE_TRIPLE` is the old unused bit 14, always with `BATTLE_TYPE_DOUBLE`; `IsTripleBattle()`.
- Battlers 4 and 5: `HITMARKER_FAINTED` bits 26 and 27 (`GetFaintedHitMarkerBits()`), controller bits 20 and 21
  (`GetLocalControllerBit`; never over link), `ANIM_PLAYER_MIDDLE`/`ANIM_OPPONENT_MIDDLE`.
- Speed ties: 720 orders in a triple battle, decoded from the index (`GetSpeedTieOrder`); the 24-order table otherwise.
- Kept at four: recorded battles in the save (`RECORDED_BATTLERS_COUNT`; six only in the test build, whose
  `sBackupMapData` is 4 KB larger), link, palace flags, the target cursor (until step 3).
- Lesson: any loop over `MAX_POSITION_COUNT` or `MAX_BATTLERS_COUNT` that talks to controllers hangs a battle on an
  absent battler (the intro's party summary did, in multi battles).

## 5. Step 1b: a triple battle plays a turn (2026-12-28)

`test/jade_triple.c`: each side sends out three, the middle Pokémon's move hits the foe's middle, and the neighbours are
as in §1. What it took:

- Per-battler tables that had four entries: the gimmick indicator beside each HP box (`src/data/graphics/gimmicks.h`,
  `sIndicatorPositions`), now sized `MAX_BATTLERS_COUNT` / `MAX_POSITION_COUNT` so a short one no longer compiles.
- **`gBattleCommunication`**: during action selection entries 0 to 5 hold each battler's state, but 4 and 5 were also
  `ACTIONS_CONFIRMED_COUNT` and `MULTISTRING_CHOOSER`. Those (and `MISS_TYPE`, `MSG_DISPLAY`) moved to 6 to 9; the array
  is 10 long.
- Choosing order: left, middle, right on each side (`GetChooserNextTo`); B goes back to the one before. "Only one Mega
  Evolution" looks at both allies.
- `GetPartnerPosition` of a middle is its side's left until step 2 decides each use; `GetTargetBySlot` has slots 4 (the
  second ally) and 5 (the foes' middle).
- Test runner: `TRIPLE_BATTLE_TEST`, with `playerMiddle` and `opponentMiddle`.

## 6. Step 2: moves and abilities (2026-12-28)

```mermaid
flowchart TD
  S[a move starts] --> R{"can it reach the chosen target?"}
  R -->|"neighbour, or a long-range move"| HIT[hits the target]
  R -->|no| RT["retarget: the foe in front, then the foes' middle, then the other foe in reach"]
  S --> SP{spread move}
  SP --> N["the neighbours only: an edge hits 2 foes, the middle hits 3"]
  N --> D{"more than one target in reach?"}
  D -->|yes| X[x0.75 damage]
  D -->|no| F[full damage]
  F2[a Pokémon faints] --> P["each side picks its replacements left, middle, right; nobody left: the spot stays empty"]
```

- Reach (`CanMoveTargetReachBattler`, `IsLongRangeMove` in `battle_util.c`): one-target moves reach neighbours; the 24
  long-range moves (Showdown's `target: "any"`, mostly Flying moves plus Aura Sphere, Dark Pulse, Dragon Pulse, Water
  Pulse, Heal Pulse) reach anyone. Spread moves, random targets and ally moves stay among neighbours; field, side and
  self moves are unchanged. `SetTripleBattleTarget` (`battle_move_resolution.c`) picks a new target when the chosen one
  is out of reach or gone (`GetTripleReachableFoe`). Follow Me, Lightning Rod and Storm Drain only pull moves that reach them.
- Allies: a middle has two (`FOR_EACH_ALLY`, `FOR_EACH_ADJACENT_ALLY`, `GetTripleAdjacentAlly` in `battle.h`). Every use
  of "the partner" was decided: whole-side checks (Wide Guard style protections, Queenly Majesty, Telepathy, Plus/Minus,
  Receiver, the "is an ally on the field" checks, switching and Roar not picking a Pokémon already out, Illusion) look at
  both allies; boosts that every ally gives (Battery, Power Spot, Steely Spirit, Flower Gift, Victory Star) stack;
  Friend Guard gives x0.75 per living ally; Healer, Curious Medicine, Hospitality, Costar act on neighbours; Symbiosis
  gives to the first ally that can take the item; items used on a Pokémon in battle find it by party slot.
- Off in triples: Commander, Ally Switch from the middle, redirection to the partner in Dragon Darts (it hits its target
  twice), Shift (G28-e).
- Fainting: `openpartyscreen BS_FAINTED_MULTIPLE_3` is a third pass (`OpenTriplePartyScreenPass`), and the party screen
  refuses a Pokémon an ally already chose. Each middle is sent out in the intro (`BATTLE_INTRO_STATE_TRIPLE_SEND_OUT_MIDDLES`).
- Lesson: per-battler `switch`es with no `default` that moves the script on hang a battle on battlers 4 and 5
  (`trytrainerslidemsglaston`).
- Not done yet: Pledge combos pair with the left/right partner only; an additional effect "on the ally" reaches one
  ally; messages that say "the two foes" and trainer slides for middles; controller and animation partner uses (step 3).

## 7. Step 3: the screen (2026-12-28)

```mermaid
flowchart TD
  subgraph TOP["foes' rail, y 0: one card per third of the screen"]
    OR[OR] --- OM[OM] --- OL[OL]
  end
  subgraph BOT["player's rail, y 91, above the text box"]
    PL[PL] --- PM[PM] --- PR[PR]
  end
  MV[a one-target move] --> DIM["foes out of reach are dimmed (G28-g)"]
  DIM --> CUR["left/right skip the dimmed; order PL, PM, PR, OR, OM, OL"]
  CUR --> AB["A or B: colours back"]
```

- Positions (`battle_anim_mons.c` `sTripleBattlerCoords`): PL 36,82, PM 84,84, PR 132,82, OR 112,42, OM 160,44, OL 208,42.
  `GetBattlerCoordsIndex` gives the double battle layout in triples; `GetBattlerCoords` reads the triple table.
- Layout after the first test (G28-j): the middles stand on their side's line and are drawn in front of the edges
  (`GetBattlerSpriteSubpriority`: player middle 15, foes' middle 35); the three foes are 4% smaller (`JadeSize_GetBattlerScale`,
  scale × 96/100 on the foes' side in triples; the player's three keep their size); the foes' platform is 4 tiles wider (`battle_bg.c` `WidenTriplePlatform`: its flat middle
  columns repeat, only when the background has the usual layout; VRAM is written 16 bits at a time).
- Cards (G28-f, `battle_interface.c` `sTripleHealthboxCoords`, `jade_healthbox.c` `sTripleLayout`): 78 wide, 19 high:
  name, level, gender, types in the notch, bar, status plate. A long name drops "Lv", then the gender sign. Art:
  `hpbox_art.py` writes `healthbox_triple.png` (64x40: a 64x32 sprite, then the 16x32 sprite's 8 tiles in the last row).
  Status plates use their own colours in triples (`sTripleStatusColor`); battlers 4 and 5 ran past the palette.
- Since goal 29 step 4 (G29-j, flow 95 §12) the player's cards stand in a column at the right, above the stacks, and the
  foes and their platform a tile higher.
- Targets (G28-g, `battle_controller_player.c`): `DimTripleOutOfReach` blends a Pokémon's palette toward grey; the
  cursor starts on the default target and skips the dimmed. Spread moves show each target they hit.
- Sprite memory: object tiles are 1024. Six Pokémon (64 each), six cards, six bars, type sprites and the hints left
  no room, and the Intimidate pop-up drew over the player's left card. Cards are 40 tiles (64x32 + 16x32, not two
  64x32) and bars 12 (`JADE_TRIPLE_BOX_TILES`, `JADE_TRIPLE_BAR_TILES`): about 170 tiles freed. A pop-up whose tiles
  can't load is skipped (`CreateAbilityPopUp`, `CreateItemPopUp`), never drawn over another sprite.
- Pop-ups (`sAbilityPopUpCoordsTriples`): the player's from the left at y 44/61/78, the foes' from the right at y 37/54/71.
- Texts: "Go! X, Y and Z!" (screen order), "A wild X, Y and Z appeared!", "<trainer> sent out X, Y and Z!"
  (placeholders `B_PLAYER_MON3_NAME`, `B_OPPONENT_MON3_NAME`, FD 48/49).
- Hints: the L battle-status hint sits at y 78 in triples, the last-used ball at y 54.
- Check it: `jade.py shot holiday jade/tools/shot/triple.txt` (the `dexnav` boot never gives control in this tree).
- Lesson: when a sprite sheet fails to load, `LoadSpriteSheet` returns 0 and the sprite still points at tile 0+, on
  someone else's tiles. Count the tiles of a busy screen before adding sprites.

## 8. Step 4: the AI (2026-12-28)

```mermaid
flowchart TD
  T[an AI Pokémon picks a move and target] --> R{"can the move reach that Pokémon?"}
  R -->|no| SKIP["not a choice; its damage guess is 0"]
  R -->|yes| SC[scored as in doubles]
  SC --> P["its partner = the ally next to it: an edge plans with the middle, the middle with its left (the right if the left is gone)"]
  P --> O["thinks in battler order 1, 3, 5: a middle never re-plans a partner that already chose"]
```

- Reach (`battle_ai_main.c`): `CalcBattlerAiMovesData` leaves moves that can't reach a Pokémon at 0 damage, so "can it
  faint me" counts only real threats; `ChooseMoveOrAction_Doubles` skips targets no move reaches and moves that don't
  reach the target; any ally scoring under 100 is no target. `AI_IsDoubleSpreadMove` counts only the neighbours hit.
- Partner (`GetAIPartnerBattler`, `battle_ai_util.h`): every `GetPartnerBattler` in the AI files goes through it, so
  spread moves mind the ally they hit and Helping Hand plans with the ally it helps. `IsTargetingPartner` sees a
  middle's allies. Ally moves from an AI Pokémon land on a neighbouring ally (`SetFinalChosenTarget`).
- Switching: a Pokémon already out (any of the three) or chosen by either ally is never sent in
  (`IsPartyMonOnFieldOrChosenToSwitch`, `IsSwitchinValid`, `IsPartyMonPlannedToBeSwitchedInByPartner`); the foe it
  weighs a switch against is the nearest one in reach (`GetAITripleFoe`); a middle has no flank to turn to.
- Ally Switch scores -20 from the middle (it fails there).
- Tests: `AI_TRIPLE_BATTLE_TEST` (`BATTLE_TEST_AI_TRIPLES`); four in `test/jade_triple.c`.
- Speed: the AI is timed (`ai_thinking_time.c`, frames per decision). Every triple check sits behind `IsTripleBattle()`,
  and outside triples `GetAIPartnerBattler` is `battler ^ BIT_FLANK`: a frame over the limit came back otherwise.
- Lesson: `IsThinkingBeforePartner` follows `reverseBattlerLogicOrder`, but triples always decide in battler order.
  The middle then re-ran its left ally's thinking, and `BattleAI_SetupAIData` reset that ally's chosen target to a
  random one. Found by printing the chosen target at each step (`AI_LOG` overflows with six battlers).
- Not done: checks written for "both foes" (`GetBattlerLeftFoe`/`RightFoe`: Perish Song, Future Sight, Tailwind
  and speed checks, recovery) ignore the foes' middle; a middle plans with one ally, not both.

## 9. Step 5: trainers and grass (2026-12-28)

```mermaid
flowchart TD
  TR["trainer marked Battle Type: Triples"] --> U{"player's usable Pokémon<br/>(not fainted, not eggs)"}
  U -->|3 or more, and the trainer has 3| T3[triple battle]
  U -->|2| T2[double battle]
  U -->|1| T1[single battle]
  G["step in dark grass<br/>(metatile 0x1B6 / 0x1E3)"] --> E{"encounter fires,<br/>3 usable Pokémon, not Safari?"}
  E -->|yes| W3["three wild Pokémon from the same list"]
  E -->|no 3 usable| N[the normal single or double check]
  W3 --> B{"throw a ball?"}
  B -->|more than one foe standing| NO["Cannot throw a ball! There are several Pokémon out there!"]
  B -->|only one left| OK[thrown at the one left]
```

- Trainers (G28-h): Triathlete Jacob (Route 110), Rangers Jenna and Lorenzo (Route 120) and Sailor Leonard (S.S. Tidal)
  on Normal; Cooltrainer Braxton (Route 123) on Normal, Hard and Radical; Winona only on Radical. The rule for fewer
  than 3 usable Pokémon is `GetBattleTypeFlagsFor` (`battle_setup.c`); `trainer_see.c` gives such a trainer the
  doubles script when the player has 2. `trainers.party` says `Battle Type: Triples` (trainerproc writes
  `TRAINER_BATTLE_TYPE_TRIPLES`); the trainers page has a "Triple battle" box, apart from Double, and flags a triple
  team with fewer than 3 Pokémon; `teams.py check` does the same.
- Grass (G28-i): shade B, a darker green, made by re-colouring only the blades inside palette 2 (tall: 15 to 3;
  long: 1 to 2, 2 to 3, 3 to 4). The ground between them (12, 13, 14) stays, or a patch reads as a dark square
  (user, 2026-12-28). The seasons re-colour palette 2, so the patches follow them. General tileset tiles 502-505 (tall) and 506, 507, 494, 495 (long); metatiles
  `METATILE_General_TripleGrass` 0x1B6 (tall, behaviour MB_TALL_GRASS) and `METATILE_General_TripleLongGrass` 0x1E3
  (long, MB_LONG_GRASS). A patch is found by the metatile id under the player (`IsPlayerOnTripleGrass`,
  `wild_encounter.c`), so everything else about grass (rustle, Repel, abilities) works as before.
- Patches: Route 110 south clump (9-14, 93-97), Route 121 the fenced clump (21-27, 5-8; Aqua grunts' trigger runs
  first in the story), Route 119 part of the long grass at 8-13, 43-47.
- Catching: balls are refused while more than one foe stands (`item_use.c`); the ball goes to the one left.
- `play --triple`: Route 121 one step right of the patch, four Pokémon at 32, ten Poké Balls. Shot:
  `jade/tools/shot/triple_wild.txt` (boot `triple`). `JADE_SHOT_TREE` gives a session its own shot folder.
- Tests: two in `test/jade_triple.c` for the fewer-than-3 rule and what counts as usable.

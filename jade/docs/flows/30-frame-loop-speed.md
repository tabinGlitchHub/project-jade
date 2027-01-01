# 30 Frame loop and battle animation speed (goal 1)

How one frame runs, and where the Battle Scene speed option (x1/x2/x4/x8) adds passes. Code:
`src/main.c: AgbMainLoop / RunExtraBattleAnimFrames`, `src/battle_anim_speed.c`.

```mermaid
flowchart TD
    VB["VBlank interrupt<br/>main.c: VBlankIntr<br/>music m4aSoundMain, OAM/palette upload,<br/>battle BG scroll, DMA queue"] --> TOP["Loop top: note VBlank count<br/>+ scanlines left"]
    TOP --> KEYS["ReadKeys"]
    KEYS --> PASS["Normal pass: callback1 + callback2<br/>battle: BattleMainCB1 (logic, controllers,<br/>anim script) + BattleMainCB2 (sprites,<br/>text, palette fade, tasks, OAM)"]
    PASS --> GATE{"Extra passes?<br/>battle_anim_speed.c:<br/>BattleAnimSpeed_GetExtraFrames"}
    GATE -->|"option x1, not on the battle screen,<br/>link battle, or no animation playing"| WAIT
    GATE -->|"x2/x4/x8 (OFF = x8) and something plays:<br/>anim script, gDoingBattleAnim, send-out,<br/>battle intro, a faint, or the field<br/>encounter transition"| CLR["Clear newKeys:<br/>a press counts once"]
    CLR --> BUD{"Time left before VBlank<br/>> cost of one pass + 8 lines?"}
    BUD -->|"yes"| XP["Extra pass: callback1 + callback2<br/>(BattleMainCB2 skips text printers)"]
    XP --> MORE{"passes < N-1 and<br/>still animating?"}
    MORE -->|"yes"| BUD
    MORE -->|"no"| WAIT
    BUD -->|"no"| WAIT["PlayTime, MapMusicMain,<br/>WaitForVBlank"]
    WAIT --> VB

    FADE["palette.c: UpdateHardwarePaletteFade<br/>waits for VBlank once finishing<br/>(fixed: 1-bit flag flipped on extra passes)"]
    XP -.-> FADE
    SFX["sound.c: PlaySE* → BattleAnimSpeed_MuteSfx<br/>x2-x8 + animation playing: sound effect skipped (D7)<br/>music, cries, low-HP alarm keep playing"]
    PASS -.-> SFX
    XP -.-> SFX

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class VB,TOP,KEYS,PASS,GATE,CLR,BUD,XP,MORE,WAIT,FADE,SFX done
```

At x2/x4/x8 (Battle Scene OFF skips move animations and runs the rest at x8):
- **Faster (x N):** anim scripts, sprite movement, anim tasks, hit flash, ball throw, send-out, the
  encounter transition on the field (`battle_transition.c: IsFieldBattleTransitionRunning`), the battle
  intro (`battle_main.c: IsBattleIntroRunning`), a faint from its cry to the "fainted!" message
  (`DoFaintedEffectsBlock` states FAINT_ANIMATION/FAINT_MESSAGE).
- **Normal pace:** the battle weather's particles (flow 95 §11), music (mixed in VBlank), Pokémon cries (since the 2026-12-11 playtest a send-out at x2-x8 no longer waits for its cry to end: `BattleAnimSpeed_IsCryHolding`; x1, link and recorded battles still wait), the
  low-HP alarm, palette fades (one step per VBlank by design), text printing (extra passes skip the
  printers), message pauses and menus (no animation is playing then). The transition is limited by
  the frame budget: about 2.6x at x8.
- **Muted:** sound effects started in battle while a sped-up animation plays (D7). They play again
  once it ends. The transition is on the field, so its sounds are not muted.

Rules for future engine changes:
- Code that runs during a battle animation may run several times per frame. Anything that assumes
  "once per VBlank" (counters toggled per update, VBlank-only flags) needs a guard like the fade fix.
- Battle tests run as recorded battles, so the speed-up is active in tests when the option is set.
  `test/battle/jade_anim_speed.c` covers it.

## Walking over a map's edge (S-9)

The next map loads inside the frame the camera crosses (`fieldmap.c: CameraMove → overworld.c:
LoadMapFromCameraTransition`), and the frame runs over into the next ones. Measured 2026-12-31 with
`jade/tools/shot/map_cross_lag.txt` (VBlank count printed every frame; boot `givers`):

| Crossing | Before | After |
|---|---|---|
| Petalburg → Route 104 (Petalburg's tileset → Rustboro's) | 6 frames dropped | 4 |
| Petalburg → Route 102 (the same tilesets) | 5 | 1 |

- **Screen held:** from the crossing until the redrawn map is queued, no palettes (`bufferTransferDisabled`) and no queued
  VRAM copies (`SetDma3ManagerHeld`) go out; `JadeCrossing_Release` at the end of `OverworldBasic` sends all of them in one
  VBlank. Before, VBlanks in the long frame showed the new palettes over the old map: trees in the third tree colour went
  brown for a few frames ("for a split second something flashes").
- **Same tilesets:** 192 of the 262 connections; the secondary tileset, its palettes and animations are not loaded again.
- **Next frame:** the ambient cry's species and the map name pop-up (`JadeCrossing_RunDeferred`).
- **Trees:** when the third tree colour moves to another palette (Petalburg's 11 → Rustboro's 6), only the metatiles in view
  with a tree changing colour are drawn again (`RedrawTreesInView`, `JadeSeason_TreeColourMovesAt`), not the whole view
  (~1M cycles). A tree's colour pick uses `Mod10` (no library division in Thumb), equal to `% 10` for all 2^32 values.
- **Left:** the base game's `InitMap` (~157k cycles) and tileset copy (~121k), the tree redraw (~435k on Petalburg's west
  edge, mostly trees), the walking-spawn update in the same frame (~145k). The map name pop-up drawing its text costs
  ~350k in one frame about half a second later, and each walking spawn ~150-265k (one dropped frame each, also standing).


## Finding slow-downs elsewhere (S-10)

Shot steps for measuring (`jade/tools/shot/patch_shot.py`): `lag F2 label` prints each frame that ran into the next
VBlank (and map changes), `load F2 label` the average/peak share of the frame the game was busy, `prof F2 label`
samples the running function every 8192 cycles (timer 2 interrupt), `hitch F2 label` keeps only the samples of frames
that overran. `jade/tools/shot/prof_report.py <log lines> out/shot-<steps>.nm` turns samples into functions (the
caller too for BIOS calls and leaf functions); shot builds save their symbols as `out/shot-<steps>.nm`. Samples in
`AgbMainLoop`, `AgbRFU_checkID` or `BIOS <- 0xa4` are waiting, not work.

Survey 2026-12-31 (`lag_survey.txt`, boot `givers`: standing, the Start menu twice, Oldale's Pokémon Center door,
ten map crossings), dropped frames:

| Where | Before | After (v0.7.0) | What it was |
|---|---|---|---|
| Entering a Pokémon Center | 36 | 5 | asking the wireless adapter for Union Room trainers (S-11) |
| Opening the Start menu (each) | 7 | 5 | card labels filled pixel by pixel; the rest is text |
| Each crossing into a new area | +1 | 0 | the pop-up's background copied pixel by pixel |
| Whole survey | 146 | 70 | |

A normal route keeps the CPU 32–56% busy per frame (`lag_load.txt`); a hitch is a spike on top. Left: the fade-in
after a door at night (time-of-day mix of all palettes each frame, ~15 frames at half speed), walking spawns (about
one frame each), the Start menu's text.

### Battles (S-12)

`battle_lag.txt` / `battle_hitch.txt` (boot `givers`: a wild Zigzagoon, then Roxanne, A every 20 frames): the wild
battle dropped 79 frames before, 27 after (v0.7.1). Fixed: the menu stacks' slide-in and button drawing
(`jade_battle_ui.c`, word at a time), `WriteSequenceToBgTilemapBuffer` (the layer clears before a move animation),
`TimeMixPalettes` remembering unchanged palettes (the fade back to the field at night in rain ran at half speed). Left:
the battle's load on the transition's last frame (5-6, mostly the save-block move), the menus' text (2-4).

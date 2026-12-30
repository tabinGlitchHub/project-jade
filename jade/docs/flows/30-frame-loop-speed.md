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

# 99 Pokémon sizes

Goal 23. **Built 2026-12-27, playtested by the user in two rounds.** Every Pokémon is S, M, L or XL, and its normal sprite is
drawn scaled: no extra sprites, nothing else changes (purely visual, G23-d). Decisions G23-a to G23-e in ROADMAP.md.
Code: `src/jade_size.c` (the rules), `src/sprite.c` (`SetSpriteJadeScale`, `AddScaledSpriteToOamBuffer`: the
drawing), `include/constants/jade_size.h` (the numbers); tests `test/jade_size.c`.
The summary screen's INFO page shows it: "SIZE/XL" at the end of the TYPE row (G23-h, flow 95 §13).
Try it: `jade.py play --sizes` (a party of fixed sizes, a double battle against an XL Aggron and an S Natu, then the
XL Aggron follows). Captures: `jade.py shot sizes jade/tools/shot/sizes_battle.txt` and `sizes_field.txt`.
Approval mocks: `out/shots/size_mock2/` (scripts outside the repo).

```mermaid
flowchart TD
    NEW["a Pokémon is made: CreateBoxMon"] --> ROLL["MON_DATA_JADE_SIZE = JadeSize_FromPersonality<br/>15% S, 55% M, 20% L, 10% XL (G23-b)<br/>2 bits in PokemonSubstruct0, 0 = M (old saves)"]
    OWE["a visible wild Pokémon spawns"] --> HASH["its size: a hash of species, level, object id,<br/>spawn tile and map (no room on the object)"]
    HASH -->|"its battle starts"| SETW["the battle's Pokémon gets the same size<br/>(StartWildBattleWithOWE, DexNav, the park)"]
    ROLL --> SHOWN{"drawn size<br/>JadeSize_Shown"}
    SETW --> SHOWN
    SHOWN -->|"Options > POKéMON SIZES OFF,<br/>or Theta Deoxys and its formes (G23-c)"| M["M"]
    SHOWN -->|"legendary or mythical, BST 600+ (G23-c)"| L["L"]
    SHOWN -->|"other legendary or mythical stored S (G23-g)"| M2["M"]
    SHOWN -->|"otherwise"| OWN["its own size"]
    M & L & M2 & OWN --> BATTLE["battle, each frame (BattleMainCB2):<br/>the battlers' marked sprites at S 0.8, L 1.1, XL 1.15;<br/>feet kept in place; Substitute's doll M;<br/>Illusion: the disguise's size;<br/>a move animation's copies of a Pokémon (stat-change shine,<br/>Double Team, Iron Defense) at its size;<br/>monbg (the Pokémon drawn on BG1/BG2, Dragon Pulse and hundreds more):<br/>the picture drawn there scaled, Transform/form changes redrawn"]
    M & L & M2 & OWN --> FIELD["field, each frame (OverworldBasic):<br/>follower, visible wild Pokémon, other Pokémon objects (M or L)<br/>at S 0.8, L 1.1, XL 1.15; feet on the tile;<br/>drawn in front of or behind the player as any size is"]
    BATTLE --> SHADOWB["the foe's Gen 4 shadow scaled with it,<br/>its two halves kept joined (SpriteCB_EnemyShadow)"]
    FIELD --> SHADOWF["the object's shadow copies its scale<br/>(UpdateShadowFieldEffect)"]
    BATTLE & FIELD & SHADOWB & SHADOWF --> DRAW["BuildOamBuffer: a spare OAM matrix per scaled sprite<br/>(its own matrix / the scale, or the scale with its flips),<br/>double-size when it grows; the sprite itself untouched,<br/>so every animation still runs, scaled"]
    DRAW --> EDGE["a big sprite past the screen's top is cut by the edge (G23-c)"]
    BATTLE --> BAKE{"its picture baked at the size? (G23-f)"}
    BAKE -->|"it shrinks, or grows and still fits 64x64"| BAKED["Scale2x (twice if it grows) sampled at the size,<br/>a row at a time in the frame's spare time (main.c);<br/>then the buffer holds it and the sprite has no matrix"]
    BAKE -->|"grows past the box, or not done yet"| DRAW

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class NEW,ROLL,OWE,HASH,SETW,SHOWN,M,L,OWN,BATTLE,FIELD,SHADOWB,SHADOWF,DRAW,EDGE,BAKE,BAKED,M2 done
```

- **Baked pictures** (G23-f): `JadeSize_OnBattlerPicLoaded` (battle_gfx_sfx_util.c, after each load into
  `gMonSpritesGfxPtr->spritesGfx[position]`) records the picture; the sync starts a bake job, `JadeSize_BakeStep` runs it
  from `AgbMainLoop` while scanlines are left (an unpack about 40 lines, a row about 12), into `sBakeOut`; the next sync
  copies it into the buffer, asks for the sprite's tiles again and stops scaling the sprite, all in one frame. A
  trainer's picture, the Substitute doll and the ghost call `JadeSize_OnBattlerPicOther` and are left alone. A size
  change without a reload (a Substitute) reloads the picture as it was (`HandleLoadSpecialPokePic`). Measured: a bake
  is done 10 frames after a load; done all at once it would freeze the game for about 4 frames (shrink) to 8 (grow).
  The filter runs from ROM: IWRAM has about 1.9 KB to spare over the deepest stack measured in a battle, too little
  to give it. EWRAM: about 9 KB of buffers.
- **Not scaled:** party and PC icons, the Pokédex, the summary screen, contests, the evolution and hatching
  scenes, reflections in water, the Surf mount.
  Any of them can get a scale later with `SetSpriteJadeScale`.
- **Overworld objects on a high elevation** (4, 6, 8, 10, 12) are normally cut into strips so their lower part can
  go under a bridge; a scaled one is drawn whole with the top strip's priority.
- **No spare matrix** (32 in all; a battle uses a handful): the sprite is drawn at its own size that frame.
- **Weight moves** (Low Kick, Grass Knot, Heavy Slam, Heat Crash, Sky Drop's 200 kg limit) read the species'
  weight as before (G23-d); `battle_util.c: GetBattlerWeight` is where a size would go if that changes.

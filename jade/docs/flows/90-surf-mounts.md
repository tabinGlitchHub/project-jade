# 90 Surf mounts

Goal 16, built 2026-12-16 (decision G18-a in [ROADMAP.md](../ROADMAP.md)); **not seen in game yet**. The blue Surf blob is
replaced by the Pokémon that used Surf, half submerged, with the player on its back. Code: `src/jade_surf.c`,
`include/jade_surf.h`, hooks in `src/field_effect.c` and `src/field_effect_helpers.c`. Sprites and table: made by
`py jade/tools/surf_mounts.py --apply` into `graphics/jade_surf/` and `src/data/jade_surf_mounts.h`. Tests: `test/jade_surf.c`.
Try it: `py jade/tools/jade.py play --surf` (starts on Route 119 at the pool below the first waterfall, all badges; swim north and use Waterfall).

## A. What the player sees

- The Pokémon that used Surf (the first party Pokémon that can learn it when the player presses A at the water, or the one picked
  in the party menu) carries the player. Facing down, its head is in front of the player; in the other three views the player
  sits in front, on its back. A ring of foam hides the waterline and animates.
- A Pokémon with no mount sprite, and the underwater maps (Dive), keep the old blue blob.

## B. How it works

```mermaid
flowchart TD
    USE["Surf used (FldEff_UseSurf)<br/>JadeSurf_RememberMount: species + shiny -> VAR_JADE_SURF_MON"] --> JUMP["the player jumps on: FldEff_SurfBlob"]
    LOAD["a map loads while surfing: PlayerAvatarTransition_Surfing -> FldEff_SurfBlob"] --> JUMP
    JUMP --> Q{"JadeSurf_CreateMount:<br/>species has a mount sprite,<br/>not an underwater map?"}
    Q -->|"no"| OLD["the old blue blob"]
    Q -->|"yes"| MS["a blob sprite with the Pokémon's pictures:<br/>its own overworld palette, 32x32 or 64x64,<br/>animations down / up / left / right<br/>foam baked into the pictures"]
    MS --> UPD["every frame, UpdateSurfBlobFieldEffect -> JadeSurf_UpdateMount:<br/>the mount sits lower than the blob did, the player's sprite moves by this Pokémon's rider offset,<br/>facing down the mount is in front of the player (lower subpriority), otherwise behind"]
    UPD --> FOAM["the foam is in the picture: 2 phases per direction, 16 ticks each,<br/>as wide as the body at the waterline in that direction (G18-c)"]
    UPD --> CLIMB{"climbing a waterfall?<br/>(FLDEFF_USE_WATERFALL active, facing up)"}
    CLIMB -->|"yes"| FX["foam phases every 4 ticks, 1 px shudder,<br/>big splash at alternating ends of the foam every 10 frames"]
    FX -->|"the climb ends"| TOP["the top: splash at both ends at once, a wider pair 8 frames later,<br/>the mount dips and settles (sTopDip, 16 frames)"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class USE,LOAD,JUMP,Q,OLD,MS,UPD,FOAM,CLIMB,FX,TOP done
```

Numbers (from `jade/tools/surf_mounts.py`, as the review sheets draw it): the mount hangs `size / 5` pixels below the player's
frame (6 for 32x32, 12 for 64x64, plus half the extra size of a 64x64 frame); the blob's own centre is 8 below the player's, so the
mount's adjustment is `size/5 + (size - 32)/2 - 8`. The rider offset per direction is in the table (`riderDy`), the waterline row
(`waterline`) and the foam's centre (`foamDx`) too.

## B2. Surf speed (G18-d, 2026-12-29)

The player swims as fast as the surfing Pokémon's real Speed stat (level, IVs, EVs and nature included, read live from the party,
so it follows level-ups and vitamins): 1x, the vanilla surf speed of 8 frames a tile, at Speed 80; 0.8x at 40 or less, 2x at
280 or more, a straight line between. Not built into a save: nothing new is stored.

```mermaid
flowchart TD
    IN["the player holds a direction on water<br/>(PlayerWalkFast -> MovementAction_WalkFast*_Step0)"] --> Q{"GetWalkFastSpeed:<br/>surfing, and no script holds the controls?"}
    Q -->|"no: cutscenes, currents (FAST_2), DexNav creeping (WalkSlow), Waterfall"| VAN["MOVE_SPEED_FAST_1: 8 frames of 2 px"]
    Q -->|"yes"| MON["JadeSurf_GetSurferSpeed:<br/>the first party Pokémon of VAR_JADE_SURF_MON's species and shininess,<br/>its MON_DATA_SPEED (none: 8 frames)"]
    MON --> F["JadeSurf_FramesPerTile:<br/>mult = clamp(0.8 + (Speed - 40) x 0.005, 0.8, 2.0)<br/>frames = round(8 / mult): 10, 9, 8, 7, 6, 5, 4"]
    F --> STEP["MOVE_SPEED_JADE_SURF: NpcTakeStep -> JadeSurfTakeStep<br/>the tile's 16 px spread over those frames (JadeSurf_StepPixels)"]
    STEP --> FOL["a follower walking fast during that step uses the same speed"]
    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    class IN,Q,VAN,MON,F,STEP,FOL done
```

Frames a tile by Speed: up to 48 10 (0.8x), 49-68 9, 69-93 8 (1x), 94-126 7, 127-170 6, 171-235 5, 236 and more 4 (2x). The steps are whole
frames, so the speed goes in these 7 stages. Code: `GetWalkFastSpeed` and `JadeSurfTakeStep` in `src/event_object_movement.c`,
the numbers in `src/jade_surf.c`. Tests: `test/jade_surf.c` ("Surf speed: ..."). Capture: `jade/tools/shot/surf_speed.txt`
(boot `surf`, logs the player's tile and sprite position every frame of three swims; measured 2026-12-29: Speed 40 10 frames a
tile in 1-2 px steps, 280 4 frames of 4 px, 80 8 frames of 2 px, as before). Swimming up into the waterfall's foot without
Waterfall still pushes the player back down at the current's speed, as in vanilla.

## C. The sprites (`jade/tools/surf_mounts.py`)

- **Which Pokémon:** every species of the pool that can use Surf (its TM compatibility, or Surf in its level-up or egg moves): 129.
- **Frames:** a Pokémon's overworld sheet is down, down, up, up, left, left (and, in 8-frame sheets, right, right). The mount
  uses the first of each; right is the left frame flipped unless the sheet has its own.
- **The cut:** each frame is cut at a waterline (a fraction of its visible height, by size class: tiny, small, medium, large).
- **Per-species fixes** (the user's notes, all in the tables at the top of the tool): the rider sits lower (`RIDER_LOWER`,
  `DIR_LOWER`, `PIN_RIDER`), the tail that rises behind the head in the front view is erased (`TAIL_ERASE`, `TAIL_RECTS`), another
  frame is used (`FRAME_USE`: the crabs), and a minimum overlap of rider and Pokémon (`MIN_OVERLAP`).
- **Review sheets:** `out/surf_mounts/sheet_*.png` (git-ignored). After a change to the tables or the species pool:
  `py jade/tools/surf_mounts.py --apply`, then build.

## D. Open

- Followers: while the player surfs the follower is hidden (the mount is the Pokémon) and reappears on land. Before this the follower made its own blob and a second mount, which showed as a blue blob and a second, out-of-phase bobbing sprite.
- Not seen in game. To check with `play --surf`: the rider and mount in all four directions, the bobbing, the foam, starting and
  leaving Surf (the player jumps from the raised seat to the shore), fishing from the mount, Waterfall and Dive, a save and reload
  while surfing, a shiny mount, the 64x64 ones (Wailord, Kyogre, Lugia, Rayquaza).
- Females with their own overworld sprite (the `overworldf.png` ones) use the male's mount.
- When the player dismounts, the sprite drops from the raised seat to the ground in one step.

## Editing the sprites by hand

`py jade/tools/jade.py surfedit` opens a page (port 8771): drag the player per direction, draw or erase pixels in the species'
own palette, preview with the direction pad. Edits go to `jade/input/surf_edits.json`, which `surf_mounts.py` applies on top of
what it computes (pixels after the cut, player offset replacing the computed one; the sideways offset `riderDx` is new and is
done by shifting the mount the other way). "Save and apply" runs `surf_mounts.py --apply`; then build.

The same server has a **battle sprite editor** at `/battle` (`jade.py surfedit --battle`, `battle_sprites.py`, G6-f): front
(both animation frames), back and party icon of the species in `battle_sprites.SPRITES` (Theta Deoxys and its three
shifted formes, all with the user's markings; Normal Deoxys for reference), drawn only in the
palette the game uses for them. A 4×4 "Restore to vanilla" brush puts only changed pixels back. It saves straight into the PNGs
under `graphics/`; "Revert to vanilla" restores the picture from the `expansion/1.18.0` tag. Then build.

**Waterfall climb (G18-c, 2026-12-27):** `JadeSurf_UpdateMount` sees the climb (`IsClimbingWaterfall`: the Waterfall field
effect is active and its Pokémon picture is gone) and, facing up, caps the animation delay at 3 (the foam's phases every 4
frames), lifts mount and rider 1 px every other 4 frames (on `y`, which the blob's update resets each frame; `y2` holds the
bob), and every 10 frames makes a spray sprite from `FLDEFFOBJ_JUMP_BIG_SPLASH` at one end of the foam (`foamW`, `foamDx`),
which follows the mount and frees itself when its animation ends. When the climb ends (the first frame facing up with the
effect gone and the climb timer still running) both ends burst at once, a pair 4 px wider follows 8 frames later, and the
mount and rider dip by `sTopDip` (up to 3 px, 16 frames). Captures: `jade/tools/shot/surf_waterfall.txt` (stills),
`surf_waterfall_gif.txt` (every 2 frames of the climb) and `surf_waterfall_top.txt` (the top), boot `surf`.

The foam is part of the mount's picture (two pictures per direction, the foam's two phases, 16 ticks each), baked in by
`surf_mounts.py` (`bake_foam`) in two palette indices the mount never uses (`pick_foam_indices`; written into the palette at load,
or borrowed from the nearest colour). Separate foam sprites cost 2 of the 64 sprite slots and 8 tiles, which starved the shadows
on a crowded map (Route 119) and showed as bright halos under every object; their own palette slot was not the cause.
The editor shows `out/surf_mounts/mounts_base` (no foam) and draws its own.

Two fixes from the first playtest: the foam is now placed from the mount's update (it used to trail by a frame, because later
sprites update first), and `UpdateShadowFieldEffect` points every shadow at the real weather palette (shadows made at map load
had no valid palette and borrowed whichever slot was free, which the mount's palette took on a crowded map like Route 119).

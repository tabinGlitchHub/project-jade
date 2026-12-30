# Flows: the compact map of Project Jade

Each file holds Mermaid flowcharts of one system: how it works or will work, what is built,
and what is undecided. **Read these first** in a new session. They are the short version of
ROADMAP.md and the design docs, and they stay in sync with them.

View them rendered: `jade flows` (writes and opens `out/flows.html`), or on GitHub, which
renders Mermaid in Markdown.

| File | System |
|---|---|
| [00-project-map.md](00-project-map.md) | All goals, their status and what depends on what |
| [10-dev-pipeline.md](10-dev-pipeline.md) | Edit → build → data dump → tools → test; how user data goes in |
| [20-run-lifecycle.md](20-run-lifecycle.md) | New game, settings, losing a Nuzlocke run, run reset, the Littleroot park |
| [21-nuzlocke-battle.md](21-nuzlocke-battle.md) | Encounter, catch and faint rules during a Nuzlocke run |
| [25-triple-battles.md](25-triple-battles.md) | Goal 28: Black & White triple battles: positions, neighbours, reach, spread moves, allies, fainting, catching; no Shift (G28-e); the build steps ; the screen: rails of short cards (G28-f), out-of-reach targets dimmed (G28-g) ; the AI aims only within reach and plans with the ally next to it; five trainers plus Winona on Radical (G28-h), dark grass patches on Routes 110, 121, 119 (G28-i); a wider platform, the middle in front, 7% smaller (G28-j) (steps 1 to 5 built, merged into main 2026-12-28; the Nuzleaf gang stays a double, G28-k) |
| [30-frame-loop-speed.md](30-frame-loop-speed.md) | One frame of the main loop; where the battle animation speed adds passes |
| [40-difficulty-tiers.md](40-difficulty-tiers.md) | What each difficulty tier changes: trainer teams, AI, battle rules, level cap |
| [50-riki-training.md](50-riki-training.md) | Black Belt Riki on Route 106: the 1v1 trial, IV and EV services, sparring Pokémon |
| [60-soaring.md](60-soaring.md) | Goal 13: ORAS-style soaring: making the 1/4 map, the soar kit for Claude Design, the soaring screen and landing, the Lati story, Mirage spots, clouds, the birds, Lugia, Ho-Oh after the rain (G13-m); the hidden places and their wild Pokémon (G25-m) |
| [70-dexnav.md](70-dexnav.md) | Goal 14: DexNav with the overworld encounters: the search, fleeing, the battle, saved search levels, the Nuzlocke switch |
| [85-quests.md](85-quests.md) | G19: the quest engine, pop-ups and the PokéNav quest log; the user's first quests (the Dewford Magikarp fisherman, A Hot Delivery's Incubator and egg service); the log as a jade PokéNav page (G19-o); the tracked quest's flag on the region maps (G19-p); the 14 Mega Stone quests (G19-j); the legendary quests (G19-k): Atlas' Lair, The Forgotten Regis, Wings of the Seasons and The Guardian of the Seas; rogue reports that repeat, 9 spots (G19-l); the rogue story trio: The Sleepless Woods, The Thousand-Year Tree, The Bad Omen (G19-f/b/e); The Weather Tail in Treecko Village, with forecasts (G19-n); Zorua's meetings 2-8 and the Theta chapter in the log, from their story vars (G19-g); the five quest givers' quests: Still hiding, The pond sketchbook, The ball that wouldn't close, Letters in bottles, The wave that went back (G25-d/e); The Rainbow Wing, Ho-Oh on Mt. Pyre, and the Celebi and Jirachi hints (G19-t) |
| [90-surf-mounts.md](90-surf-mounts.md) | Goal 16: the Pokémon that used Surf carries the player, half submerged, instead of the blue blob |
| [95-menu-ui.md](95-menu-ui.md) | Goal 21: menu and UI quality of life: party icons in the TM and Berries pockets, start menu grid, evolving from the party menu, item icons, the battle info menu, the move info panel; the Options menu (goal 24); the HP boxes (goal 26); weather on screen in battle; the Sword/Shield-style battle menus (goal 29, triples G29-j) |
| [45-seasons.md](45-seasons.md) | Goal 27: seasons: when they change, colours, tiles, frozen ponds, weather, wild Pokémon, Berries (built) |
| [100-surf-race.md](100-surf-race.md) | Goal 30: the surf race from Slateport's beach: the organiser, the course and buoys, the five rivals and their mistakes, prizes and the win quests |
| [96-map-editor.md](96-map-editor.md) | Goal 25: the map editor page: redraw, lengthen and add overworld maps, what moves along, what to check by hand |
| [98-mail-delivery.md](98-mail-delivery.md) | Goal 22: the Mail Box, Delibird's deliveries and the gift page (built), holiday gifts from the nurse (built) |
| [99-pokemon-sizes.md](99-pokemon-sizes.md) | Goal 23: Pokémon sizes S/M/L/XL, drawn by scaling the normal sprite in battle and on the map; the L lock for big legendaries; the Options switch; battle pictures baked clean at their size (G23-f) |
| [97-theta-chapter.md](97-theta-chapter.md) | G10-k (built, T0-T12): the post-game Theta chapter: Cozmo, the Space Center, Zinnia, Rayquaza and Theta-Deoxys in space |
| [80-inherent-hms.md](80-inherent-hms.md) | Goal 15 (built 2026-12-15): inherent HMs, move relearner, move tutor, newer TMs |

## Conventions

- Node colours: **done** (green), **todo** (grey), **proposed** (yellow: designed, waiting on the
  user's OK), **question** (red: open question, ID in the label), **risk** (blue: needs verifying in code
  or in game).
- Code references are short, like `battle_setup.c: CB2_GiveStarter`, so they can be grepped.
- When behaviour changes, update the flow in the same change. A flow that disagrees with the code is a bug.
- Copy this block into each file so it renders on its own:

```
classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
```

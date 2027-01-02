# 00 Project map

Goals by status. Arrows mean "depends on / builds on". Details: [ROADMAP.md](../ROADMAP.md).
Priority: G8 followers first, then the rest, with G9 at medium.

```mermaid
flowchart LR
    G0["G0 Setup<br/>WSL build, jade.py, tests"]
    D["Decisions D1–D6, Q1–Q3<br/>Gen 1–3 pool, ORAS learnsets,<br/>modern moves + Fairy"]
    G8["G8 Following Pokémon<br/>OW_FOLLOWERS_ENABLED"]
    G9["G9 Visible encounters only<br/>WE_OW_ENCOUNTERS, no random<br/>shinies 1/2048, sparkle, stay (S-1–S-3)<br/>reachable tiles only, cutscenes clear (S-4, S-5)"]
    G4["G4 Reusable TMs<br/>I_REUSABLE_TMS"]
    G6a["G6 ORAS level-up learnsets<br/>GEN_6, trainer moves frozen"]
    G6b["G6 Movepool changes<br/>user pass applied 2026-12-10"]
    G1["G1 Instant text +<br/>anim speed x1/x2/x4/x8"]
    G5["G5 Difficulty tiers<br/>Easy/Normal/Hard/Radical<br/>+ new-game settings screen"]
    G5b["G5b Nuzlocke + lost runs<br/>+ Littleroot park"]
    G2["G2 PSS move rework<br/>batch 1 applied; closed 2026-12-15<br/>(nothing left to fix, G15-b)"]
    G3["G3 Availability<br/>all 430 species obtainable"]
    G7["G7 Custom trainers<br/>Lisia, Drake (Orange Islands), Zinnia built;<br/>more when the user brings them"]
    G10["G10 Side stories<br/>rogue Zorua meetings 1-8,<br/>Theta chapter T0-T12 (flow 97) built"]
    G11["G11 Champion title<br/>random Champion, League calls,<br/>perks, 1000-step penalty<br/>built"]
    G12["G12 Riki's training<br/>Route 106 coast house: 1v1 trial,<br/>IV/EV services, sparring Pokémon<br/>built"]
    G13["G13 Soaring<br/>flight on Latios/Latias, Lati story,<br/>Mirage spots, clouds, birds,<br/>Ho-Oh built"]
    G14["G14 DexNav<br/>search spawns the Pokémon as a visible<br/>encounter; walk, don't run; search levels<br/>built"]
    G15["G15 Move system<br/>inherent HMs, relearner, tutors,<br/>150 TMs (flow 80) built"]
    G16["G16 Surf mounts + waterfall<br/>climb (flow 90) built"]
    G19["G19 Quests<br/>engine, pop-ups, PokéNav QUESTS log,<br/>101 quests (44 vanilla, 57 Jade) built<br/>(flow 85)"]
    G20["G20 32 more trainer IDs<br/>built"]
    G21["G21 Menu and UI QoL<br/>TM + Berries panels, EVOLVE + banner,<br/>start grid, battle info, move info<br/>built and playtested"]
    G22["G22 Mail delivery + holiday gifts<br/>built (flow 98)"]
    G23["G23 Pokémon sizes<br/>S/M/L/XL by scaling the sprite,<br/>battle + field, shadows, L lock, Options<br/>built, playtested (flow 99)"]
    G24["G24 Settings + grouped Options<br/>built (flow 95 §9)"]
    G25["G25 Map editor + hidden places<br/>hidden maps built (flow 96);<br/>their wild Pokémon (G25-m), items (G25-n)<br/>and longer-route trainers (G25-o) built"]
    G26["G26 HP box D2<br/>calmed type colours, built<br/>(flow 95 §10)"]
    G27["G27 Seasons<br/>all 6 stages built (flow 45)"]
    G28["G28 Triple battles<br/>engine, screen, AI, content built<br/>(flow 25); nothing open (G28-k)"]
    G29["G29 Sword/Shield battle menus<br/>steps 1-5 built, triples too<br/>(flow 95 §12)"]
    G30["G30 Surf race<br/>Slateport beach, 5 rivals<br/>built (flow 100)"]
    G32["G32 Friendship heart<br/>summary screen<br/>built (flow 95 §13)"]
    G33["G33 Hall of Fame journey record<br/>4 pages, then the save<br/>built (flow 95 §14)"]
    G34["G34 Space simulation chamber<br/>3 of 5 candidates, Lv50, in space<br/>built (flow 97 §C)"]
    TS["TS Title screen<br/>JADE VERSION banner, Rayquaza on<br/>a globe, gradient, halo, stars, sparkles"]
    CHK["In-game check<br/>by the user in mGBA<br/>(most goals since G11 still wait for it)"]

    G0 --> D
    D --> G8 & G9 & G4 & G6a
    D --> G6b
    G6a --> G2
    G6b --> G2
    G0 --> G1
    G0 --> G5 --> G5b
    G2 -->|"Hard/Radical teams<br/>start from fixed Normal"| G5
    D --> G3
    G9 --> G3
    G0 --> G7
    G3 --> G10
    G5 & G7 --> G11
    G5 & G11 --> G12
    G0 --> G13
    G9 & G5b --> G14
    G4 --> G15
    G0 --> G16
    G0 --> G21 --> G24 --> G26
    G21 --> G29
    G28 --> G29
    G0 --> G22
    G0 --> G23
    G0 --> G19 --> G30
    G21 --> G32
    G21 --> G33
    G10 --> G34
    G0 --> G20 --> G7
    G13 --> G25
    G0 --> G27
    G0 --> G28
    G0 --> TS
    G11 & G13 & G19 & G22 & G24 & G25 & G26 & G27 & G28 & G30 & TS --> CHK

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class G0,D,G8,G9,G4,G6a,G6b,G1,G5,G5b,G2,G3,G7,G10,G11,G12,G14,G15,G16,G19,G20,G21,G22,G23,G24,G26,G27,G28,G30,TS,G13,G25,G29,G32,G33,G34 done
    class CHK risk
```

| Node | Status (rows were written as each goal moved; the chart above is current as of 2026-12-30) |
|---|---|
| G8 | Done, checked in game 2026-12-08 (following works). |
| G3 | Built (in-game checks pending): `jade.py avail` reaches 430 of 430. Decisions G3-a to G3-j. Built: placement page (`jade.py placer` → `jade/input/placements.json`; refuses saves from a stale tab), apply step (`jade.py placements apply` generates wild_encounters.json, the placed statics and their flags; static rules G3-h), the Magnezone at New Mauville's generator, the Route 113 Cubone, post-game NPCs giving the four island tickets, evolution items in Slateport market and the Lilycove Department Store, Twin Beam for Girafarig, the placer's item mode (item balls and hidden items), and every evolution item twice in the world (39 item balls, 12 NPC gifts in `jade_gifts.inc`, G3-j). Mints in every PokéMart but Oldale's, 3 each, all 21 in the Lilycove Department Store, at a Full Restore's price (G3-k, 2026-12-24). Hidden areas (G3-n/o/p): the Woodcutter's Hollow, the buried dig site and Fiery Path's vent (0.12.0); thirteen Secret Power bushes on Routes 110, 114, 115, 117, 118, 119, 120, 121 and 123, six into groves with one static each, seven into a Kecleon's room (the next gym's cap, Fling and the item it leaves behind, `src/jade_bush.c`, 0.13.0); H2 dropped (G3-q); the frozen vault, an ice-sliding puzzle below Shoal Cave with an Amaura, built (G3-s, 0.14.0). Next: in-game check of the gifts; Prism Scale side quest; the user's own items, statics and story. |
| G10 | Rogue Zorua arc part 1 (G10-a) built 2026-12-09, awaiting a playtest: a Zorua posing as Mew takes the TM case on Route 102 (the TM pocket is hidden), shows up in Petalburg after Scott and at the Woods' west door, battles at 38,35 (no catch or run; HP stops at 10%, then it flees; the area's Nuzlocke encounter stays) and gives the case back. Meeting 2 (G10-d) built and playtested 2026-12-22: Granite Cave, Zorua leaves a Twisted Spoon at the entrance and the spoon's Kadabra attacks in B1F's corridor (`jade.py play --granite`). Meeting 3 (G10-e) built and playtested 2026-12-22: Slateport's pier after the museum, the player beats an Aqua grunt's Tentacool that has Zorua wrapped up (`jade.py play --net`). Meeting 4 (G10-f) built and playtested 2026-12-22: Meteor Falls, the real Cozmo walks out after the Magma/Aqua scene, a second Cozmo under a light shaft is Zorua; a vision at Sky Pillar shows a dark shadowy orb (Deoxys, unnamed) dodging Rayquaza's beam and striking it; it leaves a Star Piece (`jade.py play --meteor`). Meeting 5 (G10-g) built and playtested 2026-12-22: in the Weather Institute a fake Shelly sends the two grunts by the stairs to Mt. Pyre, the real one can't find them, and the fake was Zorua (`jade.py play --shelly`). Meeting 6 (G10-h) built and playtested 2026-12-22: in the Magma Hideout Tabitha wants a fair double battle, a grunt beside him is Zorua and joins the party for it (the player picks one fewer than Tabitha's team; Zorua's faint is no Nuzlocke death), then "???" (Zinnia) drops her grunt disguise and leaves (`jade.py play --hideout`). Meeting 7 (G10-i) built and playtested 2026-12-23: on Sky Pillar's summit the real Rayquaza, hurt by the invader, can't wake; Zorua takes its shape, the real one roars and lends it its power (the fake turns into a green-outlined Rayquaza that pulses green: its WILL grows), the real Rayquaza goes back to sleep and the player follows the fake to Sootopolis, where vanilla's scene plays unchanged; it can't be battled or caught until the Theta-Deoxys story (`jade.py play --pillar`). Meeting 8 (G10-j) built and playtested 2026-12-24: in Sootopolis, as soon as vanilla's Rayquaza scene ends, Zorua drops out of the sky beside the player, its green glow hardens into the Condensed Will, and it hops into one of the player's balls (a Moon Ball; the ball wobbles and clicks, also when it goes to the PC) (Lv40, male, Naughty, IVs 31; Dark Pulse, Dragon Pulse, Taunt, Mimic; not a Nuzlocke catch) (`jade.py play --sooto`). **The Theta chapter (G10-k), planned 2026-12-24:** Prof. Cozmo's call, Meteor Falls and a Shelgon's den, the Mossdeep Space Center, Zinnia's reveal, her battle at Sky Pillar, Rayquaza as the lead into space, Mega Rayquaza and a mandatory Theta-Deoxys catch, a Master Ball; Rayquaza returns once Kyogre and Groudon are caught (flow 97, `jade/docs/design/THETA_CHAPTER.md`). Capacity: about 21 more arcs (one story var each). |
| G9, G4 | Built and tests pass. Waiting on the user's in-game check. G9 shinies (2026-12-08, S-1 to S-3): 1 in 2,048, sparkle and sound on appearing, never despawn while the player stays on their map, gone after their battle or when leaving the map. 2026-12-23 (S-4, S-5, playtested OK): spawns only on tiles the player can reach in their current mode (land or surf), and a trigger-tile or map cutscene clears every spawn but shinies. |
| G5 | Done, checked in game 2026-12-08: settings screen, tier boosts, AI, Set style, no bag, level caps (G5-a to G5-g). Tier teams are built on the team editor page (G5-i, 2026-12-10): `jade.py trainers` → `jade/input/trainers.json` → `jade.py trainers apply`; teams drafted for every gym leader, the Elite Four, Wallace and Steven (G5-j, 2026-12-11; Roxanne and Brawly 1 Normal are the user's), for May, Brendan and the Aqua/Magma admins and leaders (G5-k: on Easy the rival has the starter weak to the player's), for Wally and every grunt (G5-l), for the strong trainers and Gabby & Ty (G5-m, no legendaries), and for everyone else (G5-n: no items, IVs 0, Pokémon from their map's wild table), applied and built 2026-12-11. Options shows the run's tier and Nuzlocke read-only; A explains them in a dialogue box (to check). Flow: [40-difficulty-tiers.md](40-difficulty-tiers.md). Wally's extra battle at Mossdeep's beach stairs (G5-s) built 2026-12-30, not playtested. |
| G5b | Built 2026-12-08: battle rules (deaths, release, catch log, nicknames, area rule, dupes, shinies), losing a run (park list, saves, next run's settings, run reset; the next run starts in Littleroot, intro done; playtested), the starter slot fix and the Littleroot park (placeholder map behind a gatehouse in Littleroot, its Pokémon appearing in the grass like overworld encounters from the whole park list, Safari battle with Ball / Run, Park Ball; park Pokémon keep the nature, IVs and shininess they had, N-10). Next: the user's park playtest, then the user redraws the map ([PARK_MAP.md](../PARK_MAP.md)). Design: [design/NUZLOCKE.md](../design/NUZLOCKE.md). Flows: [20-run-lifecycle.md](20-run-lifecycle.md), [21-nuzlocke-battle.md](21-nuzlocke-battle.md). |
| G11 | Built 2026-12-11 (not playtested): a random Champion seated after the last Elite Four member (first time Wallace, Lisia, Scott, Vito, Wally; challengers also Red, Leaf, Blue, Steven, Drake of the Orange Islands (G20-b), the Elite Four), the title on the trainer card, perks (Mart half price, double prize money, x1.15 exp, x1.1 catch), League calls (500 steps, 10%), title defences (after a League call, or a random challenger after running the Elite Four while champion: user, 2026-12-11), the 1,000-step absence penalty, promoted Elite Four with gym-leader stand-ins levelled to the member they replace. `jade.py play --soar` boots outside the League holding the title. `src/jade_champion.c`, `data/scripts/jade_champion.inc`, `test/jade_champion.c`. No save-layout change. Trainer flag space was then full; G20-a (2026-12-22) added 32 trainer ids (864-895, flags in SaveBlock3, old saves unaffected). |
| G12 | Built 2026-12-14 (not playtested): Black Belt Riki in a new coast house on Route 106 (door 66,16, north of Dewford). A 1v1 trial against his Imposter Ditto at the fighter's level, no whiteout; then IVs to 31/0 per stat or all (¥2,000/¥10,000 after a lost trial until champion once), a free EV reset, and six free Lv1 Memento sparring Pokémon for EVs. Trainer id 853 reused (was an unused placeholder), flags 0x27E-0x283: no save-layout change. [50-riki-training.md](50-riki-training.md) |
| G13 | Map and soaring screen built 2026-12-14, not playtested: `jade/tools/soarmap.py --export` (1/4 zoom, GBA data in `graphics/jade_soar/`), `src/jade_soar.c`, the Eon Flute, landing on visited places, `play --soar`. To do: Steven's cutscene and the Lati choice, the roaming Lati, the Mirage spots. [60-soaring.md](60-soaring.md) |
| G14 | Built 2026-12-15 (not playtested): the expansion's DexNav, rewired. A search sends every wild Pokémon but shinies away and spawns the searched one as a visible encounter 3-9 steps away; running or biking makes it flee; walking into it starts its battle with the DexNav rolls. Comes with the Pokédex; a Nuzlocke run may switch it off at new game (read-only in Options); a DexNav battle uses the area like any wild battle. Search levels saved 4 bits per wild species (SaveBlock3 +224 B, 1464 of 1624). [70-dexnav.md](70-dexnav.md) |
| G16 | Built 2026-12-16 (not seen in game): Surf mounts. The Pokémon that used Surf, half submerged with foam, carries the player (behind its head facing down, on its back otherwise); 129 species, made by `jade/tools/surf_mounts.py`; the old blob for the rest and for Dive. `play --surf`. [90-surf-mounts.md](90-surf-mounts.md) |
| G15 | Planned 2026-12-15, nothing built (priority 1): the HM items go and a party Pokémon that can learn an HM move uses it by itself after the badge (listed in the party menu too); damaging HMs become TMs; a move relearner screen (level-up, egg, tutor; no TM relearner); a tutor (the Wailmer Pail girl); newer TMs. [80-inherent-hms.md](80-inherent-hms.md) |
| G7 | Lisia's introduction (G7-a) built 2026-12-21, playtested and approved by the user: ORAS's Slateport show restaged as a filmed fan meet-up outside the POKéMON FAN CLUB, on leaving by the north exit after the Devon Parts are delivered; she gives TM Dazzling Gleam. `data/scripts/jade_lisia.inc`, `jade.py play --lisia`. Her battle/champion sprites and teams are done (G11, ART-1). She also enters Master Rank Beauty contests (G7-b, `CONTEST_OPPONENT_LISIA`). New trainers on the G20-a ids: Drake of the Orange Islands first (G20-b); his battle sprite (`TRAINER_PIC_DRAKE_ORANGE`) and overworld sprite (`OBJ_EVENT_GFX_DRAKE_ORANGE`) are in, his team, id and place are next. |
| G21 | Menu and UI quality of life (flow 95). TM pocket party panel (G21-a) built and playtested OK 2026-12-24; Berries pocket (G21-b), EVOLVE in the party menu and the after-battle banner (G21-d), the start menu grid (G21-c) and the FIELD MOVES sub-menu (G21-e) built and playtested OK 2026-12-24. Every Jade item has its own icon (G21-f, `jade/tools/item_icon.py`). |
| G19 | Quests (flow 85), built 2026-12-27, not playtested: the engine reading `jade/input/quests.json` (`jade.py quests apply`), pop-ups, PokéNav > QUESTS with MAIN/SIDE/REQUESTS, details and tracking, the tracked objective in the start menu; the 48 quests (the vanilla chores of G19-g plus the user's first two, G19-i: the Dewford Magikarp fisherman and A Hot Delivery with the Incubator). Next: the user's playtest (`play --quests`, `--karp`, `--daycare`), more of the user's quests, the anime quests (G19-b, e, f) and rogue reports (G19-c). |
| G23 | Pokémon sizes (flow 99), built 2026-12-27, playtested in two rounds: S/M/L/XL stored in 2 free bits of each Pokémon (old saves read M), the normal sprite drawn at 0.8/1/1.1/1.15 in battle and on the map through an OAM matrix (and on the background when a move animation puts it there), the feet and shadows kept in place, big legendaries locked at L, Options > POKéMON SIZES. `jade.py play --sizes`. |
| G30 | Surf race (flow 100), built 2026-12-29, not playtested: an organiser on Slateport's beach (Route 109), ¥500 to enter, the player's chosen surfer against five rivals (1.6x with 2 mistakes, 1.33x with 3, three at 1x with 3 each) there and back along Route 108 through 7 buoys; no objects, wild Pokémon or landing while it runs; prizes for 1st-3rd and quests for 1, 3 and 10 wins. `play --surfrace`. |
| G1 | Done. Instant text, Battle Scene x1/x2/x4/x8 (OFF = x8); checked in game 2026-12-07. |
| G6b | Fairy TMs TM51-54 (G6-b; TM51 from Lisia's Slateport show, goal 7, built 2026-12-21). Movepool page built (G6-a): `jade.py movepool` → `jade/input/movepools.json` → `jade.py movepools apply`. Types of 24 species hardcoded; abilities and base stats edited on the same page (G6-c). Dunsparce can't evolve (Hyper Drill is Gen 9 only); fix offered. **Theta Deoxys** (new forme, reverts with the new held item Cosmic Rune like Primal Kyogre; rune given on catching Deoxys) and its ability **Cosmic Reversion**, which shifts it into its own marked Attack/Defense/Speed Forme (new species Theta-Attack/-Defense/-Speed) with each move (G6-f, built 2026-12-23, not playtested; KNOWLEDGE "Theta Deoxys and Cosmic Reversion"). Theta's stats are placeholders; its front/back/icon files and those of its three shifted formes (all with the user's Theta markings) are edited with `jade.py surfedit --battle` (battle sprite editor, 2026-12-23). |
| G6a | ORAS (`GEN_6`) level-up learnsets replace Emerald's and the Fairy pass (D6). Trainers that used default moves now list their Emerald moves, so Normal is unchanged. |
| G2 | Batch 1 (first gyms, Elite Four, Wallace) applied: 4 moves changed. Batch 2 analysed; paused until the mechanics are in place (G2-b). |
| G2 | Closed 2026-12-15: nothing left to fix (G15-b). |
| G13 (2026-12-30) | Mirage spots (G13-f), the rustling clouds (G13-j), the soaring birds (G19-r) and the starter island (G13-l) are built. Ho-Oh after the rain, opened by the Rainbow Wing (G19-t), built 2026-12-30 (G13-m, not playtested). Nothing left to build. |
| G15 (2026-12-30) | Built 2026-12-15 (flow 80): inherent HMs, the move relearner and tutors, 150 TMs; every TM has a source (content audit 2026-12-30). |
| G25 | Map editor page built 2026-12-27; hidden places areas A-F (16 maps, reached by soaring) built 2026-12-28. Their wild Pokémon built 2026-12-30 (G25-m: rare families and 10 new ones, levels by the Badges), not playtested; no people or items yet. |
| G26 | D2 (the page, types in the notch, calmed type colours) built 2026-12-27; only the user's playtest is left. |
| G28 | Built and merged 2026-12-28 (flow 25). The Nuzleaf gang stays a double (G28-k), so nothing is open. |
| G34 | Space simulation chamber (flow 97 §C), built 2026-12-31, not playtested: after the Theta chapter, Space Center 1F's door; a gauntlet of 3 of 5 space-suited candidates at Lv50 in space; prize money and a space item. |
| G33 | Hall of Fame journey record (flow 95 §14), built 2026-12-31, not playtested: 4 pages after the team and the trainer, then the save; 11 game-stat counters + 44 B in SaveBlock1. |
| G32 | Friendship heart (flow 95 §13), built 2026-12-31, not playtested: summary screen INFO page, fills with friendship, yellow at 255 (G32-a). |
| G29 | Steps 1-3 and 5 built 2026-12-29; step 4, the triples layout, built 2026-12-30 (G29-j), not playtested. Z-move view still open. |
| TS | Title screen (TS-a, TS-b) built 2026-12-30, checked in a headless capture. |

# Quest plan 2: earned items, side quests per badge, 12 requests (drafts, 2027-01-01)

Claude's drafts from the user's asks of 2027-01-01: "suggest fix for other items ... prioritise adding new hidden
areas where these items can be added if they are added early on so at least players have earned them", "draft a list
of 12 more requests spread evenly through the game", "side quests (short to long and spanning 1 to 3 sub chapters),
at least 7 per badge", "heavily consider adding new NPCs and spacing them enough such that not all NPCs end up having
the yellow box". **§2-§4 are built (0.15.0, G19-w)**: the user, 2027-01-02: "Go ahead with the quests and requests, if
there needs to be a new map or npc, get them approved by me"; the new people and spots were approved from a page of map
pictures the same day. What was built, and where it differs from the drafts below, is in §6.

Already built the same day (v0.10.0): the Linking Cord moved to New Mauville, the Dusk Stone to the Abandoned Ship,
the Rustboro engineer's stone to the 5th Badge, and the bubble fixes (hidden during scenes, shown only when the gift
or quest can be given now).

## 0. Ground rules for these drafts

**The stretches.** "Per badge" means the part of the game before that badge. What is reachable in each:

| Stretch | Before | Places | Field move it adds |
|---|---|---|---|
| S1 | Roxanne | Littleroot to Rustboro, Routes 101-104, 116 (west), Petalburg Woods | - |
| S2 | Brawly | Rusturf Tunnel, Dewford, Route 106, Granite Cave | Cut (badge 1) |
| S3 | Wattson | Slateport, Routes 109, 110, 117, Mauville, Verdanturf | Flash (badge 2) |
| S4 | Flannery | Routes 111-115, Fiery Path, Fallarbor, Meteor Falls, Mt. Chimney, Jagged Pass, Lavaridge | Rock Smash (badge 3), Mach/Acro Bike |
| S5 | Norman | Petalburg again, the desert (Go-Goggles), Mirage Tower | Strength (badge 4) |
| S6 | Winona | Routes 105-108 and 118-119 by water, Abandoned Ship, Weather Institute, Fortree | Surf (badge 5) |
| S7 | Tate & Liza | Routes 120-125, Lilycove, Mt. Pyre, Safari Zone, the hideouts, Mossdeep, Shoal Cave | Fly (badge 6) |
| S8 | Juan, then the League | Dive routes, Sootopolis, Pacifidlog, Routes 126-134, Sky Pillar, Victory Road | Dive (badge 7), Waterfall (badge 8) |

**Bubble budget** (the user's "not all NPCs with the yellow box"):
- At most **one quest bubble on a map at a time**. Where two givers share a map, the second one's quest unlocks
  only after the first is taken.
- **About half of the new side quests start without a bubble**: a found object (a torn page, a logbook), a scene that
  plays when the player walks by (an argument, a complaint), a poster, or a PokéNav call. Later chapters always
  continue by a call or at the same person, whose bubble shows only once the chapter unlocks (the path rule built today).
- New people stand **at least a screen apart** from other givers, and never in a Pokémon Center's main room, where
  the nurse and the PC already draw the eye.
- **Repeatable requests show the bubble only for their first offer.** After that the log says when a new one is
  waiting, so the same ten people don't light up again every day (needs a small engine change, see §5).

**Rewards.** Nothing stronger than what vanilla gives in that stretch, unless it sits in a hidden area the player
has to work for (§1).

## 1. Strong items: fixes

| # | Item, where now | Fix | When it comes now |
|---|---|---|---|
| A1 | Linking Cord, Granite Cave B1F | **Done:** New Mauville (4,16) | S6 (Surf) |
| A2 | Dusk Stone, Granite Cave B2F | **Done:** Abandoned Ship B1F, second room (11,5) | S6 (Surf) |
| A3 | Engineer's Fire, Water or Thunder Stone | **Done:** the quest still starts at badge 1; a fourth stage gives the polished stone from the 5th Badge | S6 |
| A4 | Black Augurite and the **Kleavor Lv20 static**, Petalburg Woods, from the start | **Lv22 built 0.11.0 (G3-n); the move waits for H1's approval.** Both move into **H1, the Woodcutter's Hollow** (Cut). Kleavor becomes its guardian, with the totem aura (+1 Attack) | S2, earned |
| A5 | Razor Fang: Slateport market; balls on Routes 111 and 112 | The market sells it from the 5th Badge. Route 111's ball goes into **H3, the buried dig site**; Route 112's ball moves to Route 120 | S5 (earned) / S7 |
| A6a | TM Gunk Shot, Route 109 beach | Route 118, the east bank (Surf) | S6 |
| A6b | TM Heavy Slam (Granite B2F), TM Iron Head (Steven's room) | Both go into **H2, the Sableye's den** (Rock Smash + Mach Bike). Steven's room gets a milder TM (Metal Claw, if it's in the 150) | S4, earned |
| A6c | TM Stone Edge (Route 111), TM High Horsepower (Route 113) | Into **H3, the buried dig site** | S5, earned |
| A6d | TM Scald, Fiery Path (open) | Behind Fiery Path's existing Strength boulders, beside the Fire Stone | S5 |
| A7 | Surf race: a random Rare Candy or Exp. Candy XL for **every** win; Choice Scarf at 3 wins, 3 Lucky Eggs at 10 | **Built 0.11.0 (G3-n).** The candy prize **once a day** (later wins that day: money). The milestone prizes wait at the organiser until the player has 6 Badges (Scarf) and 8 Badges (Lucky Eggs); the win count still counts | S7 / S8 |
| A8 | Leftovers, The Sleepless Woods (badge 4) | **Keep**: it is already earned (a Lv30 rogue with the aura). Optional: the Vigoroth also gets +1 Speed | S5 |
| A9 | Delibird mail "from the start": Leftovers, Choice Band/Specs/Scarf, Life Orb, Focus Sash, Assault Vest, Eviolite, Weakness Policy, Expert Belt, Ability Capsule, Linking Cord, Dusk Stone | Move them to "after badge 5" on the mail page; Ability Capsule to "champion". Rare Candies, stones and balls stay | S6 / post-game |
| A10 | Snorlax Lv30 static, Route 115 north (through Meteor Falls, badge 3) | Keep (a Lv30 battle is its own toll). Optional: the totem aura | S4 |

### The new hidden areas

Small places off the beaten path, each behind the field move the player has just got, and each with a guardian or a
little puzzle. They use existing tilesets, so no new art.

- **H1, the Woodcutter's Hollow** (S2, Cut). A clearing behind a small tree on Petalburg Woods' west side; the
  mycologist of *Spores in the woods* mentions it. Kleavor (Lv22; its +1 Attack aura was removed 2027-01-02, G3-r) stands guard; behind it, the Black
  Augurite and a Big Mushroom. Either a new 20x15 map or a `mapedit` extension of Petalburg Woods.
- **H2, the Sableye's den** (S4, Rock Smash + Mach Bike). Below Granite Cave B2F, through a smashed rock and across a
  cracked floor. The end of *The Sableye's stash*: a Sableye Lv24, TMs Heavy Slam and Iron
  Head, and two Star Pieces. New map in Granite Cave's tileset.
- **H3, the buried dig site** (S5, Go-Goggles + Rock Smash). A doorway half buried in Route 111's sand, found by the
  boy in *Lost in the sandstorm*. Three small rooms in the Desert Ruins tileset, with a Sandslash pair on guard.
  Holds TMs Stone Edge and High Horsepower, a Razor Fang, and the fossil of *The other fossil*.
- **H4, Fiery Path's east vent** (S5, Strength). No new map: Scald moves behind the existing boulders.

The soaring hidden places (post-game) keep their items as they are.

**Approved and built (0.12.0, G3-o): H1, H3, H4.** H2 was sent back: "make it more like an elaborate labyrinth and
puzzle where reaching the last room feels like solving a puzzle" (the new draft is below the list).

**Mocks for approval (user, 2027-01-01: "get every single one of them approved by me first by showing a mock").** Drawn
with the game's own tiles and sprites, each new map passing `layout_check.py` (H3a keeps one odd 2x2: flat sand above
the ruin's top, a combination the original maps never use). Pictures in `out/mocks/hidden_areas/` (git-ignored):
- H1: Petalburg Woods gets 16 columns on its east side (nothing in the old part moves). Two Cut trees at (48,14-15)
  open a path into a clearing; a log fence across it leaves one gap, where Kleavor (44,12 → 54,12) stands. Behind it
  the Black Augurite (45,11 → 56,9) and a Big Mushroom (51,10).
- H2: in Granite Cave B2F's north-west room (reached only by falling through B1F's cracked floor, so the Mach Bike),
  a ladder at (2,2) ringed by four Rock Smash rocks leads down to the den: a new map in Steven's room's shape. A
  Sableye Lv24 leaps out at the first row; TMs Heavy Slam and Iron Head, two hidden Star Pieces.
- H3: a second ruin mound on Route 111 at (24-28, 58-61), beside the Mirage Tower, its door behind a Rock Smash rock;
  a small sand patch below it (22-25, 61-63) is filled in. The TM Body Press ball there (26,60) moves to (31,63). The
  dig site is a new map of three rooms in the Desert Ruins' tiles: two Sandslash on the first room's inner door (a
  double battle), a Strength boulder on the second's (TM Stone Edge, Razor Fang), the other fossil and TM High
  Horsepower in the third.
- H4: no map change; TM Scald moves from (19,2) to (9,33), beside the Fire Stone behind the Strength boulders.

**H2 sent back again (user, 2027-01-02):** "too convoluted and the reward doesn't seem fitting. It is also too early in
the game." Then dropped (user, same day: "drop H2 and draft a medium difficulty puzzle, don't use Braille as that is
only limited for regi quests"). TMs Heavy Slam and Iron Head stay where they are.

**The frozen vault (G3-s): approved and built (0.14.0, user: "Yes I approve, build it in"); the prize is Amaura Lv38, not Frigibax (#996 is past the build's Pokédex; the user chose Amaura).** A medium puzzle late in the game (S7: Shoal Cave, by Mossdeep, at low
tide). In the corner of the ice room's lower ice field (2,24) a ladder goes down; sliding left along that row already
ends there, so the way in is found by exploring the ice room. Below, a 15x14 field of ice in Shoal Cave's own tiles,
with rocks and a few patches of rough ice. One rule, the one Shoal Cave already teaches: the player slides until a rock
stops them or they reach rough ice. The Frigibax (Lv40, no aura) waits on a rough platform in the far corner: 7 slides
from the ladder; a Never-Melt Ice lies on a rough patch 3 slides in. Checked by a solver (out/mocks/hidden_areas/src):
68 places to stop, every one of them leads back to the ladder (no way to get stuck), and the route is 7 slides whether
or not the ball has been picked up (it stops slides too). Fitting reward: an ice dragon found in the ice. Mocks:
V0_iceroom.png, V1_vault.png, V2_solution.png. The layout check lists 32 pairs the original room never uses (rocks one
above another, the rough platform, the ladder's corner); they look right in the picture.

**H2, second draft: the Sableye's den as a puzzle** (mocks `H2v2_1_tunnels.png`, `H2v2_2_hall.png`, `H2v2_3_pit.png`).
The way in stays: a ladder in Granite Cave B2F's north-west room (reached only by falling through B1F's cracked floor,
so the Mach Bike) ringed by four Rock Smash rocks. Then three new maps in Granite Cave's tiles:
1. **The tunnels:** nine chambers that look alike, joined by 26 holes (13 tunnels). Every hole leads to another
   chamber; a Sableye's glint (a gem sprite) sits beside the one that leads on: 1, 5, 3, 7, 9. Chamber 9 has the way
   down to the hall.
2. **The glittering hall:** a sea of cracked floor (Mach Bike) with rocks to steer around and three platforms of solid
   floor, each with one crack in its middle. A braille plate by the entrance reads THE GEMS GAZE / FALL WHERE / THEIR
   GAZES / MEET; four gems in the walls look across the hall, two along a row and two along a column, and their lines
   cross at platform B's crack. Stopping on a crack drops the player to the floor below at the same spot.
3. **The pit and the vault:** every wrong fall lands in the pit, a big empty room whose only way out is a passage
   of Rock Smash rocks to a ladder back to the hall's start. Under platform B is the vault: the Sableye (Lv24, +1
   Defense) leaps out, with TMs Heavy Slam and Iron Head, two hidden Star Pieces and a ladder straight up to B2F.
Layout check: the framed cave rooms use a few pairs the original maps never happen to use (cracked floor below plain
floor, a ladder up on the dark floor, the chambers' lower right corner); they look right in the pictures.

### The hidden groves and the Secret Power bushes

First draft (user, 2027-01-01: "areas that are well hidden on the routes with tree that has a sneaky entrance hidden in
plain sight"): trees the player walks into. Second look (user, 2027-01-01): those are found only by bumping into every
wall; the entrances become **Secret Power bushes** like the ones on the way to Fortree ("If this clump of grass can be
moved, it might be possible to go inside."), and **not every bush leads to a hidden zone: some open into an empty room
with an ambushing Kecleon**, so the player has to bet. **G1 stays as drawn** (the walk-in tree on Route 102).

**The bush.** Fortree's 3x2 shrub: a row of leaves the player walks behind, and a solid row with the Secret Power spot in
its middle. Its leaves use palette 2, the General tileset's tree palette, so its tiles copy into any route's tileset
(about 13 tiles and 7 metatiles: the leaves over plain grass, the solid row, the opened middle). Mauville's tileset is
full, but 110 of its metatiles are on no map, so they make room. Secret Power is always unlocked in Jade, and any
Pokémon that can learn it can use it (src/jade_hm.c), so bushes work from the start; the first ones stand in S3.
Talking to a bush gives the vanilla prompt, the vanilla Secret Power animation opens it, and it stays open (a flag
per bush). These bushes are not secret base spots: no base can be built in them. On Routes 119 and 120 they stand near
the vanilla bushes, which still make bases.

**Built (0.13.0, G3-p; user, 2027-01-02: "I like the bush spots, the groves/spots should however only hold a single
static encounter and not 2").** One static per grove. The Kecleon (user, same day): "it's level scales to be the next
gym's cap, always has a fling with a toxic orb, flame orb, kings rock, light ball, mental herb, razor fang and posion
barb. And other moves to support the effect these items inflict on the opponent. After a successful defeat or catch,
player finds the thrown item where kecleon stood." Each room has its own item (table below); its level is
`JadeTier_GetNextBadgeCap()` at the moment of the ambush; it thinks like a trainer's Pokémon (the smart wild AI, only
for these battles); caught before it threw, it gives the item up so only the floor's copy remains. Mental Herb and Razor
Fang need two more rooms (K6, K7: spots to be mocked). A Mental Herb thrown at the target only cures it of Attract,
Taunt, Encore and the like, so that Kecleon's set would lean on the herb in its hand (it blocks the player's first
Taunt or Encore) rather than on the throw.

**The bet.** Every bush looks the same. A grove bush leads into a small forest map with a static and an item; its way
back is the same bush, opened, on the grove's bottom edge. A Kecleon bush leads into an empty shrub room (a vanilla
shrub base layout, its PC taken out, so it looks like any unused base). Two steps in, a Kecleon fades into view in
front of the player: a wild battle the player can't run from (the FLAG_JADE_NO_RUNNING of New Mauville's Magnezone),
the Kecleon with no aura (user, 2027-01-02: only rogues, Riki's Ditto and Theta-Deoxys have one). Afterwards the room stays empty. Every grove and room keeps its route's map
section, so under the Nuzlocke rules (N-11) a Kecleon or a grove static **uses up that route's encounter**: the bet
costs the route's catch too.

| # | Route, stretch | Bush at | Leads to | Statics | Item |
|---|---|---|---|---|---|
| G1 | 102, S1 | the south tree line at x 24, behind a lone flower (24,16): **a walk-in tree, kept** | The fairy ring | Morelull Lv12, Cutiefly Lv12 | Miracle Seed |
| G2 | 117, S3 | (61,7), in the tall grass at the foot of the pines between the two houses | The thicket hollow | Eevee Lv20 | Soothe Bell |
| K1 | 117, S3 | (19,2), by the north tree line above the west pond | Kecleon's room (Shrub 1) | Kecleon, the cap; Fling, Protect, Substitute, Feint Attack | Poison Barb |
| K2 | 114, S4 | (24,48), the fenced nook below the Lanettes' house | Kecleon's room (Shrub 3's shape) | Kecleon, the cap; Fling, Substitute, Body Slam, Shadow Claw | Light Ball |
| G3 | 119, S6 | (6,53), at the top of the west stairs | The sun glade | Larvesta Lv30 | TM Gunk Shot (A6a, was on Route 109's beach) |
| K3 | 119, S6 | (27,92), by the east cliff below the bridge | Kecleon's room (Shrub 3) | Kecleon, the cap; Fake Out, Fling, Fury Swipes, Shadow Claw | King's Rock |
| K4 | 120, S7 | (12,57), among the rocks by the Ancient Tomb | Kecleon's room (Shrub 4) | Kecleon, the cap; Fling, Protect, Recover, Knock Off | Flame Orb |
| G4 | 123, S8 | (7,8), the west end by the forest | The old orchard | Sneasel Lv40 | Razor Fang (A5, was on Route 112), Razor Claw |
| K5 | 123, S8 | (64,11), in the east among the ledges | Kecleon's room (Shrub 1) | Kecleon, the cap; Fling, Protect, Substitute, Recover | Toxic Orb |

The groves' levels sit a few under the stretch's cap. Riolu, Heracross and Goomy (dropped to one static a grove) wait for new spots.

**More spots (2027-01-02, user: "if you want, add more spots"; approved the same day: "approve all five new spots"; built 0.13.0, the groves' items Black Belt, Silver Powder and Damp Rock).** Two more Kecleon rooms, so all
seven of the user's items are thrown, and three groves for the Pokémon that one static a grove left out. Mocks:
out/mocks/hidden_areas/B2_route110/115/118/121.png and G5/G6/G7_bush.png (the grove drafts pass the layout check).

| # | Route, stretch | Bush at | Leads to | Static or set | Item |
|---|---|---|---|---|---|
| K6 | 110, S3 | (24,40), the grass strip between the two bridges | Kecleon's room | Kecleon, the cap; Disable, Fling, Substitute, Shadow Claw (the herb in its hand blocks the player's first Taunt or Encore) | Mental Herb |
| G5 | 115, S3 | (18,44), the fenced paddock below the cliffs | The paddock den | Riolu Lv20 | an item to choose |
| G6 | 118, S6 | (82,6), the east bank below the pines (Surf) | The honey clearing | Heracross Lv31 | an item to choose |
| K7 | 121, S7 | (4,7), under the west cliff | Kecleon's room | Kecleon, the cap; Fake Out, Fling, Sucker Punch, Slash (two flinches, then the fast hits) | Razor Fang |
| G7 | 121, S7 | (48,13), in the grass below the fences | The wet hollow | Goomy Lv38 | an item to choose | The groves' drafts pass the layout check
(0 odd places). Mocks: out/mocks/hidden_areas/B_route117/114/119/120/123.png, G2_bush.png, G3_bush.png, G4_bush.png,
K_room.png (the first walk-in G2 mock, G2a/G2b, is replaced).

What building it needs: the bush's tiles in the Mauville (117), Fallarbor (114) and Lilycove (123) tilesets, plus a
plain-grass leaf row in Fortree's; a bush script (the vanilla texts and animation, then the open tile and a warp; a
map script reopens it on later visits); 3 grove maps with their statics through the placer; 5 room maps that reuse
the 4 vanilla shrub layouts (no new layouts); a flag per bush and per Kecleon.

## 2. Side quests per badge

Existing side stories (Side in the log, plus the Sleepless Woods, which is filed under Main), the new ones, and later
chapters that happen in that stretch:

| Stretch | Existing | New | Later chapters here | Total |
|---|---|---|---|---|
| S1 | Still hiding, Zorua 1, Seedot trade | Field notes, Spores in the woods, The wind took my homework, Which way will it grow? | - | **7** |
| S2 | Peeko, The ball that wouldn't close, Letters in bottles, Zorua 2 | The Sableye's stash, The tunnel's echo, Fan mail for STEVEN | - | **7** |
| S3 | Zorua 3, Fan Club, Seashore House, Trick House, Coin Case | Rydel's rush, A first ribbon | - | **7** |
| S4 | Cozmo's meteorite, Zorua 4 | Lost in the ash, The Torkoal's smoke, The summit photo, Lost in the sandstorm | Field notes II, The Sableye's stash II | **8** |
| S5 | A Hot Delivery, The Sleepless Woods | The other fossil, The pond derby, Noise after dark, Dad's old rival | The Torkoal's smoke II | **7** |
| S6 | New Mauville, The wave that went back, Zorua 5, The Bad Omen, Plusle trade, Surf race | The ship's log | Rydel's rush II | **8** |
| S7 | Giga Drain, Contests, Hoenn Dex, Wingull mail, Zorua 6, Shell Bell | - | Field notes III, A first ribbon II | **8** |
| S8 | Zorua 7, Zorua 8, Horsea trade, Abandoned Ship scanner, Regis | The raft that drifted | The ship's log II, Dad's old rival II, Fan mail for STEVEN II | **9** |

19 new side quests. 11 are one chapter; 8 run over 2 or 3 stretches. Length: **S** a few minutes, **M** one visit
with some travel, **L** several visits. *No bubble* marks a quest that starts without one.

### S1: before Roxanne

**Field notes** (3 chapters, L). Prof. Birch's new aide (a Scientist in the lab, bubble) is filling the professor's
notebook.
- I (S1): see 6 species on Routes 101-103 (the DexNav counts). Reward: 5 Poké Balls, 3 Repels.
- II (S4, by PokéNav call, no bubble): see 4 species in the desert and the ash grass. Reward: 2 Exp. Candy M.
- III (S7, by call): see 5 species in the Safari Zone. Reward: 2 Exp. Candy L.

**Spores in the woods** (1 chapter, S). A mycologist (new, Petalburg Woods' west path, bubble) needs 3 Tiny Mushrooms
that show as hidden items only while the quest is open, and to see a Shroomish. She mentions the small tree hiding a
hollow to the west (H1). Reward: a Big Mushroom, 3 Chesto Berries.

**The wind took my homework** (1 chapter, M, *no bubble*). On the first walk into Rustboro after the Pokédex, a page
blows to the player's feet. Two more pages: one with the Cutter's family, one with a Wingull on Route 104's north
shore (a wild battle). Bring all three to the student outside the Pokémon School. Reward: 3 Exp. Candy S.

**Which way will it grow?** (1 chapter, M, *no bubble*). Two kids on Route 104 south argue as the player passes: one
says his Wurmple becomes Beautifly, the other Dustox. Show either one; show both for a second prize. Reward: Silver
Powder; with both, 3 Honey as well.

### S2: before Brawly

**The Sableye's stash** (2 chapters, M/L, *no bubble*). A glint on Granite Cave 1F; touching it, a Sableye snatches
it and runs.
- I (S2): follow 3 glints on B1F to a wild Sableye Lv14 (catchable), which drops a Star Piece. The gem collector in
  Dewford (new, outside the Hall) explains it has a den deeper down. Reward: a Nugget.
- II (S4, Rock Smash + Mach Bike): H2, the Sableye's den (see §1).

**The tunnel's echo** (1 chapter, S). A young musician records echoes in Route 116's Tunneler's Rest House (new,
bubble). Show a Whismur, a Wingull and a Zubat in the party; he plays the song back. Reward: 3 Exp. Candy S.

**Fan mail for STEVEN** (2 chapters, M). The Devon Corp 1F receptionist (new, bubble from badge 1) asks the player to
take her fan letter along with Mr. Stone's.
- I (S2): give it to Steven in Granite Cave with the letter. Reward: 5 Great Balls.
- II (S8, by call): Steven visits Devon; she gets a signed picture. Reward: a Rare Candy, a Hard Stone.

### S3: before Wattson

**Rydel's rush** (2 chapters, M). Rydel (the bike shop, bubble once the bike is given) needs parcels delivered fast.
- I (S3): 3 parcels in 600 steps: the Route 117 Day-Care, Verdanturf's Mart, Slateport's market. Reward: ¥3,000 and
  2 Exp. Candy M.
- II (S6, by call): one parcel to Fortree in 900 steps. Reward: ¥6,000, a Quick Claw.

**A first ribbon** (2 chapters, M). A shy girl by Verdanturf's contest hall (new, bubble) dreams of contests.
- I (S3): win any Normal Rank contest while she watches. Reward: 5 Pecha Berries, a Lace Poster decoration.
- II (S7, Lilycove): she enters her first contest; the player watches (a cutscene). Reward: a Glitter Mat
  decoration and 2 Heart Scales.

### S4: before Flannery

**Lost in the ash** (1 chapter, S). A girl on Route 113 (new, bubble) lost her Spinda in the ash grass. Three Spinda
walk there; each one's spots are described when talked to, and only one matches hers. Reward: 2 Exp. Candy M,
3 Persim Berries.

**The Torkoal's smoke** (2 chapters, M). The old woman by Lavaridge's hot springs (existing, bubble) has a Torkoal
that can't make smoke.
- I (S4): bring a Charcoal. It coughs once. Reward: 3 Lava Cookies.
- II (S5, Strength, by her bubble again): ember coal from behind Fiery Path's boulders (H4). Reward: a Heat Rock, and
  a Torkoal Egg.

**The summit photo** (1 chapter, S). A hiker on Jagged Pass (new, bubble) wants a picture with a Numel at the
crater's edge on Mt. Chimney. Bring a Numel and stand on the spot: flash, photo. Reward: 3 Exp. Candy M.

**Lost in the sandstorm** (1 chapter, M, Go-Goggles). The Winstrates' mother (existing, bubble) says her youngest
went into the desert after a Trapinch. Find him by a half-buried doorway (H3's entrance; it opens with Rock Smash),
after a wild Trapinch battle. Reward: Soft Sand, 3 Cheri Berries; the doorway is now marked on the map.

### S5: before Norman

**The other fossil** (1 chapter, M). A palaeontologist camping at the desert's edge (new, bubble, after *Lost in the
sandstorm*) digs at H3. At the back of the dig site, the fossil the player didn't pick at Mirage Tower (Claw or Root),
revived at Devon as usual. Reward: the other fossil; H3's TMs lie on the way.

**The pond derby** (1 chapter, S, *no bubble*). A poster in Petalburg's Pokémon Center: the derby at Petalburg's pond
wants an XL Corphish (Pokémon sizes, goal 23; the Good Rod from Route 118). Show it at the poster's organiser by the
pond. Reward: a Big Pearl, 5 Dive Balls.

**Noise after dark** (1 chapter, S, *no bubble*). In Verdanturf at night, a mother complains of the roar from Rusturf
Tunnel as the player passes. At night inside, a wild Loudred Lv28 (catchable). Reward: a Silk Scarf, 3 Chesto
Berries.

**Dad's old rival** (2 chapters, M, *no bubble*). Leaving Petalburg's Gym with the 5th Badge, an old Ace Trainer
(new) stops the player: he lost to Norman years ago.
- I (S5): a battle at the next badge's level cap. Reward: a Black Belt.
- II (S8, by call): a rematch at Sootopolis' gym entrance. Reward: an Expert Belt.

### S6: before Winona

**The ship's log** (2 chapters, M/L, *no bubble*). A torn logbook page on the Abandoned Ship (a hidden item) becomes
the key item "Captain's log".
- I (S6): 3 more pages in the ship's rooms; the log speaks of the captain's cabin below the water. Reward: a Spell Tag.
- II (S8, Dive): the flooded cabin; a Banette Lv40 waits there (no aura: G3-r). Reward: 2 Rare Candies, a
  Cleanse Tag.

### S8: before Juan and the League

**The raft that drifted** (1 chapter, M, *no bubble*). Surfing Route 133, the player sees a Pacifidlog fisherman
stranded on a raft in the current. Ride the currents to him, battle his Sharpedo, then tow him home. Reward: a Damp
Rock, a Big Pearl.

## 3. Twelve requests

Requests repeat (a new one after a cooldown) or are fetch tasks. With the five existing ones there are two in each
stretch and one after the League.

| Stretch | Existing | New |
|---|---|---|
| S1 | The pond sketchbook | R1 |
| S2 | There's always a bigger Magikarp | R2 |
| S3 | - | R3, R4 |
| S4 | Glass workshop | R5 |
| S5 | - | R6, R7 |
| S6 | - | R8, R9 |
| S7 | Lilycove lady | R10 |
| S8 | Big Lotad | R11 |
| Post-game | - | R12 |

- **R1 Berries for the cart** (S1, Oldale; daily). An old man with a berry cart by Oldale's Mart (new) wants one berry
  kind each day. Reward: Poké Balls or Potions.
- **R2 The apprentice's spar** (S2, Route 106; daily). Riki's apprentice (new, outside the coast house) names a type;
  beat his Pokémon with one of that type. Reward: 3 EV feathers of the day's stat.
- **R3 This week's wanted** (S3, Slateport market; weekly). A stall keeper (new) wants one item a week (Heart Scale,
  Big Mushroom, Pearl, Shoal Salt, Stardust...). Reward: twice its price, plus a Slateport-only item.
- **R4 Eggs on order** (S3, Verdanturf Pokémon Center's back room; weekly). A breeder (new) wants a Pokémon hatched
  from an Egg, of a species from a short list. Reward: Exp. Candy S or M; now and then an Everstone.
- **R5 Show me that move** (S4, Fallarbor; weekly). The move relearner's granddaughter (new) wants a Pokémon that
  knows a named level-up move. Reward: 2 Heart Scales.
- **R6 Bigger and smaller** (S5, Route 111's rest house; weekly). A size collector (new) wants an XS or XL of a named
  species (goal 23). Reward: a Big Pearl, Stardust or Star Piece.
- **R7 Gym sparring** (S5, Petalburg Gym; daily, from the 5th Badge). A gym trainee (new, at the entrance) battles
  under a rule: one Pokémon, one type, or a level cap. Reward: money, sometimes an Exp. Candy M.
- **R8 Weather watch** (S6, Weather Institute 1F; daily). A scientist (new) names a route and a weather; visit it while
  that weather holds (seasons, G27). Reward: one of the Damp, Heat, Smooth or Icy Rocks in turn, then Honey.
- **R9 Treehouse supplies** (S6, Fortree; weekly; unlocks once The Bad Omen has been taken, so Fortree shows one bubble
  at a time). A carpenter (new) wants materials (Tiny Mushrooms, Silver Powder, Honey, a Leek...). Reward: Fortree-made
  decorations, money.
- **R10 Pokéblock tasting** (S7, Lilycove Contest Hall; weekly). The judges' assistant (new) wants a Pokéblock of a
  named colour and level. Reward: a Heart Scale, a scarf, a contest poster.
- **R11 Deep-sea salvage** (S8, Pacifidlog; daily). A salvager on the rafts (new) marks one of five underwater spots;
  dive for the crate. Reward: Pearl, Big Pearl, Heart Scale or Nugget; rarely a Deep Sea Tooth or Scale.
- **R12 Sky courier** (post-game, Slateport shipyard; daily). Capt. Stern's intern (new) has a parcel for a hidden place;
  soar there within a time limit (Eon Flute). Reward: Feathers, a Gem; rarely a Bottle Cap or Ability Patch.

## 4. Where the new people stand

New quest and request people: 23. Maps with a bubble at the same time as another giver on that map: none, by the rules
in §0 (Verdanturf's girl stands outside, the breeder inside the Pokémon Center's back room; Petalburg's derby is a
poster; Fortree's carpenter waits for The Bad Omen).

| Town or area | New people (bubble) | No bubble |
|---|---|---|
| Littleroot | Birch's aide | - |
| Oldale | berry cart (R1) | - |
| Petalburg / Woods | mycologist; gym trainee (R7) | derby poster, Dad's old rival |
| Rustboro | Devon receptionist | homework page and student |
| Route 104 | - | the Wurmple kids |
| Route 116 | musician (Rest House) | - |
| Dewford / Granite | gem collector (the end of chapter I only) | the Sableye's glint |
| Route 106 | Riki's apprentice (R2) | - |
| Slateport | market stall (R3); shipyard intern (R12, post-game) | - |
| Verdanturf | contest girl; breeder (R4, back room) | the noise complaint |
| Route 113 / Jagged Pass | Spinda girl; hiker | - |
| Fallarbor | relearner's granddaughter (R5) | - |
| Route 111 | palaeontologist; size collector (R6, rest house) | - |
| Weather Institute / Fortree | scientist (R8); carpenter (R9) | - |
| Abandoned Ship | - | the logbook page |
| Lilycove | contest assistant (R10) | - |
| Pacifidlog / Route 133 | salvager (R11) | the stranded raft |

## 5. What building it needs

- **Maps:** H1, H2 and H3 are new small maps (or `mapedit` extensions), each checked with `layout_check.py`. H4 and
  every other quest use existing maps.
- **Engine:** a "seen N species from this list" condition for *Field notes* (the Pokédex seen flags); repeatable
  requests showing the bubble only for their first offer (`JadeQuests_IsOffered` with the repeat count); the
  derby's XL check and R6 reuse the size code (goal 23). The rest is scripts and quest-page entries.
- **Save:** flags only, from the G3-l block (about 60); each quest's progress is its stage, as today.
- **Statics moving (A4):** the Kleavor static and its flags keep their numbers and only change place.

### Open questions for the user

1. ~~A4: Kleavor's level~~: **Lv22** (user, 2027-01-01).
2. ~~A7: gate or lower~~: **gate by Badges** (user, 2027-01-01).
3. A8: keep the Sleepless Woods' Leftovers as is, or give the Vigoroth +1 Speed too?
4. Which of the 19 side quests and 12 requests to write in full first?

## 6. Built (0.15.0, G19-w)

Code `src/jade_plan2.c`, scripts `data/scripts/jade_plan2.inc` (texts in `jade_plan2_text.inc`), quests 103-139 in
`jade/input/quests.json`, trainers 882-887, flags `FLAG_JADE_P2_*` (0xB06 down to 0xACC) and seven daily flags. No vars,
no save-layout change. Flow 85 has the chart. Tests `test/jade_plan2.c`.

**People and spots** (approved 2027-01-02): Petalburg Woods' mycologist (9,24); Rustboro's student (26,36); Route 104's
two boys (31,61)/(32,61) and the page Wingull (22,8); Dewford's gem collector (6,4); the glints on Granite Cave 1F
(20,7) and B1F (15,2), (23,5), (9,12), its Sableye (12,13); the Tunneler's Rest House musician (5,3); Verdanturf's shy
girl (5,9), later in Lilycove's Contest Lobby (11,6); Route 113's Spinda girl (15,10) and three Spinda; Fiery Path's
ember (8,33); Jagged Pass' photographer (11,5), the photo spot on Mt. Chimney (12,11); Route 111's Vivi (24,62),
Trapinch (25,64) and palaeontologist (12,64); Petalburg's derby organiser (10,21), its Pokémon Center's poster (1,1) and
Holt (15,12), later Sootopolis (32,34); Rusturf Tunnel's Loudred (29,8, at night); the Abandoned Ship's four log pages
and the cabin's Banette (Underwater 2, 17,4); Route 133's fisherman (26,6), home in Pacifidlog (9,17). Requests: Oldale
(11,6), Route 106 (69,16), Slateport market (11,51), Verdanturf's house (1,5), Fallarbor's relearner's house (8,4), Route
111's rest house (2,4), Petalburg Gym (6,108), the Weather Institute (17,11), Fortree (26,14), the Contest Lobby (21,4),
Pacifidlog (14,26), the shipyard (5,8); salvage crates under Routes 124 (two), 126, 127 and 128.

**Changes from the drafts** (Claude's, shown on the approval page): six quests use existing people (Birch's lab aide,
Devon's greeter, the hot-springs woman, Victoria and Vivi, Rydel, Verdanturf's camper); The Sableye's stash is one
chapter (H2 was dropped); A first ribbon I asks for a Pokémon with friendship 200 or more (no contest hall in
Verdanturf); The ship's log has no key item; the photo quest's giver is a cameraman; the breeder is in Verdanturf's house;
The Torkoal's smoke is one quest with three stages. Claude's details, open to change: the chapters that come "by call"
ring on the next outdoor step once their unlock holds; Rydel's first rush fails after 600 steps and is taken again from
him, the Fortree run restarts at the pickup; Weather watch names one of ten sunny routes and the season's weather
(rain, harsh sun in summer, snow in winter), which the season rolls one half hour in three, then a report; the weekly
requests remember the week in five flags each (the same week 16 weeks later reads as done); the Sky courier's "in
time" is the same day; the quests' trainers (Holt, Roland, Koji, Derek) fight with their ace at the next Gym's cap.

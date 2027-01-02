# Changelog

Project Jade's versions (`include/jade_version.h`, shown in the main menu's bottom-left corner with the build's commit).
Semantic versioning (ROADMAP V-a): PATCH for a fix, MINOR for a new feature or gameplay change, MAJOR 0 until the first
full release. Every change raises the version and gets a line here.

## 0.15.0 (2027-01-02)

- Quest plan 2 (G19-w, user: "Go ahead with the quests and requests"; the new people approved from a page of map
  pictures). 19 side quests (25 log entries, their later chapters counted) and 12 requests, spread so each Badge has
  at least seven side stories:
  - Before Roxanne: Field notes (Birch's aide, three chapters up to the Safari Zone), Spores in the woods (a
    mycologist in Petalburg Woods), The wind took my homework (a page blows to your feet in Rustboro), Which way will
    it grow? (two boys on Route 104 argue about Wurmple).
  - Before Brawly: The Sableye's stash (a glint in Granite Cave), The tunnel's echo (a musician in the Tunneler's Rest
    House), Fan mail for STEVEN (Devon's receptionist; a second chapter near the end).
  - Before Wattson: Rydel's rush (three parcels in 600 steps; a Fortree run later), A first ribbon (a shy girl in
    Verdanturf; her first contest in Lilycove later).
  - Before Flannery: Lost in the ash (a Spinda with the right spots), The Torkoal's smoke (Lavaridge's hot-springs
    woman; an ember behind Fiery Path's boulders, a Torkoal Egg), The summit photo (a Numel at Mt. Chimney's crater),
    Lost in the sandstorm (Vivi Winstrate by the dig site's door).
  - Before Norman: The other fossil (a palaeontologist at the desert's edge), The pond derby (a poster in Petalburg's
    Pokémon Center), Noise after dark (a roar in Rusturf Tunnel at night), Dad's old rival (Holt stops you leaving
    Petalburg's Gym; a rematch at Sootopolis).
  - Before Winona: The ship's log (four pages on the Abandoned Ship, then the flooded cabin).
  - Before Juan: The raft that drifted (a fisherman stranded on Route 133).
  - Requests: Berries for the cart (Oldale), The apprentice's spar (Route 106), This week's wanted (Slateport market),
    Eggs on order (Verdanturf), Show me that move (Fallarbor), Bigger and smaller (Route 111's rest house), Gym sparring
    (Petalburg Gym), Weather watch (the Weather Institute), Treehouse supplies (Fortree), Pokéblock tasting (Lilycove),
    Deep-sea salvage (Pacifidlog) and Sky courier (Slateport's shipyard, after the League). Daily ones give a new task
    each day, weekly ones each week; their person shows a bubble only for the first offer.
- About half the new side quests start without a bubble: by a scene as you walk by, a found page or glint, a poster, or
  a PokéNav call for a later chapter.
- Quest bubbles: a person who gives both a quest and gifts (Rydel, Victoria) shows the gift's bubble again once the quest
  isn't on offer, and a few bubbles that sat on the wrong person (the flower shop's owner, the Trick Master's Upgrade)
  are gone.

## 0.14.0 (2027-01-02)

- The frozen vault (G3-s, user: "Yes I approve, build it in"). In the corner of Shoal Cave's low-tide ice room, at the
  end of the lower ice field, a new ladder leads down into a field of ice with rocks and patches of rough ice. You slide
  until a rock stops you or you reach rough ice. An Amaura (Lv38) waits in the far corner, seven slides from the
  ladder, and a Never-Melt Ice lies three slides in. You can't get stuck: every place a slide ends leads back to the
  ladder. It replaces the Sableye's den (H2), which was dropped.
- Amaura and Aurorus, and Goomy, Sliggoo and Goodra, are now in the game (they were switched off with the rest of their
  generation).

## 0.13.0 (2027-01-02)

- Secret Power bushes (G3-p, user: "I like the bush spots", then "approve all five new spots"). Thirteen bushes like the
  ones on the way to Fortree stand on Routes 110, 114, 115, 117, 118, 119, 120, 121 and 123, with the usual "If this
  clump of grass can be moved..." prompt. Secret Power opens one for good (no base can be made in them). Six lead into
  a small grove, each with one Pokémon and an item:
  - Route 115, in the fenced paddock: the paddock den, Riolu (Lv20) and a Black Belt.
  - Route 117, between the two houses: the thicket hollow, Eevee (Lv20) and a Soothe Bell.
  - Route 118's east bank, below the pines: the honey clearing, Heracross (Lv31) and Silver Powder.
  - Route 119, at the top of the west stairs: the sun glade, Larvesta (Lv30) and TM Gunk Shot (it left Route 109's
    beach).
  - Route 121, in the grass below the fences: the wet hollow, Goomy (Lv38) and a Damp Rock.
  - Route 123, the west end: the old orchard, Sneasel (Lv40), the Razor Fang that lay on Route 112, and a Razor Claw.
- The other seven open into an empty room, and two steps in a Kecleon fades into view. It can't be fled. It is at the
  next gym's level cap, thinks like a trainer's Pokémon, and always knows Fling, holding the item it throws: Mental Herb
  (Route 110), Poison Barb (117), Light Ball (114), King's Rock (119), Flame Orb (120), Razor Fang (121) and Toxic Orb
  (123). Its other moves back up what the item does. Beaten or caught, it leaves the item where it stood. The groves
  and rooms count as their route, so under the Nuzlocke rules the bet costs the route's encounter.
- A grove shares its route's weather.
- Only rogues, Riki's Ditto and Theta-Deoxys start a battle with an aura (G3-r, user). The Woodcutter's Hollow's
  Kleavor no longer gets +1 Attack.
- `jade.py play --bushes` starts below Route 117's grove bush.

## 0.12.0 (2027-01-01)

- Three hidden areas, so strong early items are earned (G3-n, user: "approve H1, H3, H4"):
  - The Woodcutter's Hollow: Petalburg Woods is 16 columns wider on its east side. Two Cut trees open a path into a
    clearing where the Kleavor (Lv22, now with the totem aura: +1 Attack) guards a gap in a log fence; behind it the
    Black Augurite and a Big Mushroom.
  - The buried dig site: a second ruin mound beside the Mirage Tower on Route 111, its door behind a Rock Smash rock.
    Three rooms in the Desert Ruins' tiles: two Sandslash (Lv29, a double battle) guard the first room's inner door, a
    Strength boulder the second's (TM Stone Edge, the Razor Fang that lay on Route 111), and the third holds TM High
    Horsepower (from Route 113) and the fossil you didn't take at the Mirage Tower. Route 111's TM Body Press moved a
    few steps east, off the new door.
  - Fiery Path: TM Scald lies beside the Fire Stone, behind the Strength boulders.
- Placed statics can have the totem aura (placements.json "aura").

## 0.11.0 (2027-01-01)

- The surf race's prizes are earned later (A7, user: "gate by badges"). The Choice Scarf (3 wins) and the 3 Lucky Eggs
  (10 wins) still count from your wins, but the organiser hands them over only once you hold 6 and 8 Badges; he tells
  you so on the win that earns them, and gives them the next time you talk to him with the Badges. Their quests get a
  second stage for it. The 1st-place item (PP Up, Rare Candy or Exp. Candy XL) comes once a day; later wins that day
  pay ¥5,000.
- The Kleavor in Petalburg Woods is Lv22 (A4, user). It stays where it is until the Woodcutter's Hollow is approved.

## 0.10.0 (2027-01-01)

- Strong evolution items come after Surf (G3-m, user: "move them after Surf"). The Linking Cord moved from Granite
  Cave B1F to New Mauville, the Dusk Stone from Granite Cave B2F to the Abandoned Ship (B1F, the second room). The
  Rustboro engineer's quest ("The ball that wouldn't close") still starts after the 1st Badge, but the stones the
  Nosepass left are rough: he polishes one and gives it from the 5th Badge on (a fourth stage in the log).
- Quest and gift bubbles (G19-v, user: Mr. Stone and his assistant showed theirs all through the scene that brings
  you in). Every bubble hides while a scene plays, someone talks or you can't move. A person shows a bubble only
  when their script would give the quest or gift now: Mr. Stone's Exp. Share waits for Steven's letter, Mom's Amulet
  Coin for the 5th Badge, the engineer's quest for the 1st Badge.
- On the Mac: `jade-docker.sh dump` refreshes jade/data/gamedata.json (the image now has gdb-multiarch).

## 0.9.0 (2027-01-01)

- Riki's trial is harder (G12-b, user: "increase the difficulty of the imposter ditto ... give it a speed bonus at the
  start of the fight"). Once his Ditto has transformed into your Pokémon, its totem aura flares and its Speed rises
  by one stage, so the copy moves first. Only in Riki's trial; other Imposter Pokémon are unchanged.
- Theta-Deoxys is harder (G10-l, user: "give it all stats single stage bonus like a totem"). It starts the battle
  with the totem aura: +1 Attack, Defense, Speed, Sp. Atk and Sp. Def, on every tier.

## 0.8.0 (2027-01-01)

- Sky Trainers while soaring (G13-o, user: "draft sky trainers as soaring encounters"). Two of the five Sky Trainers
  are out each day, each hovering by a route's marker; fly into one to battle (they never come to you). Their battles are Sky Battles: only your Flying-type and Levitate Pokémon take part (the
  rest wait and come back after, whatever happens), and a trainer won't battle you at all without one. Their teams grow
  with your Badges (2 Pokémon at Lv30-32 up to 5 Badges, then 3, 3, 4, and 5 at Lv58-60 after the Hall of Fame), each
  Pokémon evolved as far as its level allows. Each gives Feathers and a Gem once a day. In battle they use the user's
  new male and female Sky Trainer sprites. On the soaring screen each stands on their ace (as it is at your Badge
  count), flapping, in Emerald's Cooltrainer sprites recoloured to their battle outfits; facing down the ace is in
  front of them, otherwise they are (as on the Surf mounts).
- `jade.py surfedit --sky` (or the editor's /sky page): place each trainer on their ace per direction and touch up the
  ace's pixels (two wing frames per direction); "Save and apply" writes the sprites, then build.
- Every battle begun while soaring (the rustling clouds, the legendary birds, Ho-Oh, the Sky Trainers) follows the Sky
  Battle move rules: moves that need the ground (Earthquake, Dig, Spikes...) fail, and terrains can't be set. Any
  Pokémon may still battle in the wild ones.
- `jade.py play --sky`: soaring with the day's two Sky Trainers just ahead.

## 0.7.1 (2026-12-31)

- Smoother battles (S-12, user: "look for lag and performance improvements on battle screen both wild and
  trainer"). The battle menu's buttons slide in at full speed (the slide redrew them pixel by pixel and ran at a third
  of its speed, about 25 frames of stutter each time a menu appeared), and the buttons are drawn 8 pixels at a time.
  The screen clears before a move animation write their tilemaps without two calls per tile (3 dropped frames before
  a move, now 1-2), which also speeds up every window and menu. The fade back to the field after a battle (and after
  a door) no longer runs at half speed at night in the rain: each palette's time-of-day mix is remembered while its
  colours stay the same. A test wild battle drops 27 frames instead of 79.

## 0.7.0 (2026-12-31)

- Multiplayer is switched off (user: "We do not need union room, or anything multiplayer related"): the Pokémon
  Centers' upstairs attendants, the link contest counter, the link Berry Blender and the Battle Tower's link multi
  battles say they are closed, the first upstairs visit no longer walks you to the Wireless Club, and the main menu
  never offers MYSTERY GIFT. The game no longer asks for a wireless adapter: that froze it for about half a second
  when entering a Pokémon Center and three times on the main menu. (S-11)
- Fixed a crash after some warps (a failed heap check, then garbage): a text printer still listed when a warp
  started the heap again was freed later from the new one. (S-10)
- Less slow-down elsewhere (S-10): the area name pop-up no longer drops a frame each time it appears (its background
  was copied pixel by pixel); the Start menu opens in 5 frames instead of 7 (its card labels are filled 8 pixels at a
  time); the clock chip is read once a frame instead of by every system that asks; the quest/gift bubbles and the
  follower's size cost less each frame. Measured over a test walk (idle, Start menu, a Pokémon Center door, ten map
  crossings): 146 dropped frames before, 70 after.

## 0.6.6 (2026-12-31)

- Walking over a map's edge no longer flashes: trees in the third season colour turned brown for a moment (out of
  Petalburg to the west). The screen keeps its last frame until the next map is drawn, then shows it whole. (S-9)
- Less slow-down there: maps sharing their tilesets (most neighbours) don't load them again, the map name pop-up and
  the ambient cry wait a frame, and only the trees that change colour are drawn again. Petalburg → Route 104 drops
  4 frames instead of 6, Petalburg → Route 102 1 instead of 5. (S-9)

## 0.6.5 (2026-12-31)

- Inferno Overdrive's background reaches the bottom of the screen: all 21 backfilled move backgrounds are in. The
  returned fire was redrawn rather than continued and broke at the old line, so its first 16 rows are stitched from
  the picture's own texture. (G29-l)

## 0.6.4 (2026-12-31)

- Shattered Psyche's background reaches the bottom of the screen too (the user's backfilled picture, watermark
  removed). Inferno Overdrive is the last one still to come. (G29-l)

## 0.6.3 (2026-12-31)

- 31 move backgrounds no longer turn black below the old text box line: their bottoms are the user's backfilled
  pictures (19 of 21; Inferno Overdrive and Shattered Psyche are still to come), watermark removed, fitted to the
  original art and reduced to each picture's colours. Hydro Cannon / Hyper Beam's second screen continues its own
  stripes. Spacial Rend and the player's side of Giga Impact got their own copies of the art so every fill fits in
  the 512 tiles; Soulstealing 7-Star Strike's fill reuses its closest tiles for about a fifth of its pixels. The filled
  pictures are stored LZ77-compressed: smol's heap buffer for Spacial Rend's 512 tiles (~14.7 KB) froze the battle. (G29-l)

## 0.6.2 (2026-12-31)

- Electric, Grassy, Misty and Psychic Terrain's backgrounds no longer turn black below the old text box line: the
  player's Pokémon stands on a copy of the foe's platform, as low as on the normal backgrounds. (G29-l)
- `jade/tools/move_bg_kit.py` packs the 21 other move backgrounds that end at the old line, for their bottoms to be
  drawn. (G29-l)

## 0.6.1 (2026-12-31)

- No more crash when a route has many people in view (Route 116 by Rusturf Tunnel: "TOO MANY OBJECT EVENTS EXIST"):
  a wild Pokémon only appears when an object slot is left over, and the DexNav's Pokémon makes room for itself.
  People still take a wild Pokémon's place when they walk into view. (S-8)

## 0.6.0 (2026-12-31)

- In the move relearner (party menu > RELEARN), L and R move to the previous / next party member with a move to
  relearn; back in the party menu the cursor is on the last one shown. Left/right still swap the battle and contest
  details. (G21-l)

## 0.5.3 (2026-12-31)

- The simulation chamber candidates' battle picture keeps more of the user's art: the chest panel, suit folds and the
  Poké Ball's band and button now show (the whole 64 px height, colours measured by exact area, small contrasting
  details kept). (G34)

## 0.5.2 (2026-12-31)

- The quest and gift bubbles sit just above people's heads (they floated about 13 px too high). (G19-u)

## 0.5.1 (2026-12-31)

- The title screen no longer has the debug shortcut (SELECT started a quick new game, with a small marker in the
  corner): the expansion's Quickstart is off. (TS-c)

## 0.5.0 (2026-12-31)

- The Space Center's SIMULATION CHAMBER after the Theta chapter: a scientist thanks the player on their first visit and
  tells of it; at the door, choose three Pokémon (Lv50 for the run) and face three of five space-suited candidates in a
  row in space (Space Terrain), no healing between; prize money each win and a space item for clearing it. The party
  comes back as it was. New map, tileset, trainer class, battle sprite (the user's astronaut) and overworld sprite. (G34)
- Fixed: the space battle background showed stretched streaks above the battle menu; replaced with the user's new image
  with more of the Earth, and no sunlight tint in space battles (Space Terrain's sun washed it out yellow). (G34)

## 0.4.0 (2026-12-31)

- The Hall of Fame JOURNEY RECORD: after the team and the trainer, four pages (journey, battles, Pokémon, fun facts),
  then A saves the game and the credits start. The Hall of Fame no longer saves before showing the team. New counters
  in the 11 free game-stat slots and 44 bytes at the end of SaveBlock1; older saves start them at 0. (goal 33)

## 0.3.0 (2026-12-31)

- RELEARN is in the party menu's list, beside SUMMARY and EVOLVE; the summary screen's START RELEARN prompt is gone. The
  relearner returns to the party menu. (G21-k)
- The summary screen's INFO page shows the Pokémon's size (SIZE/S, M, L, XL) at the end of the TYPE row. (G23-h)

## 0.2.0 (2026-12-31)

The 2026-12-31 feedback batch.

- Fixed: the plain build stopped with "TRYING TO APPLY MOVEMENT FOR LOCAL ID 0" when the Aqua grunt in Petalburg Woods
  started his battle (any battle started from a step trigger did the same). (BF-a)
- The version text reads "v0.2.0 (commit)": "PROJECT JADE" was dropped so it fits. (V-a)
- Petalburg's pond stays water in winter until the player has met Dad at the gym. (G27-j)
- Move info: the accuracy is the real one (stages, abilities, items, weather), yellow under 100, green over 100. (G29-k)
- Wally's catching tutorial is two lines. (G5-t)
- The Battle Info, Ball and Move Info tabs slide 50% faster. (G21-j)
- Speech bubbles over people with a quest ("!") or a gift (a Poké Ball) for the player. (G19-u)
- The friendship heart on the summary screen's first page. (goal 32, G32-a)

## 0.1 (2026-12-31)

The first version shown on the main menu.

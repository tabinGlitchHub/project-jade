# Quest ideas from the anime: Advanced, Advanced Challenge, Advanced Battle (AG001-AG145)

Brainstorm, 2026-12-20. Nothing here is decided. The user picks ideas, and those get written up in the
QUEST_HANDOFF.md block format and typed into `jade.py quests`.

**Filter used:** dropped Ash's own arc (gym battles, his catches and evolutions), contests and contest
rivals (Lisia's thread covers that ground), Team Rocket-only gags, anything Emerald's story already
tells (Devon Goods, Briney, the meteorite, the Weather Institute, the Orbs, Mirage Tower), the League
episodes, and Kanto episodes that don't move to Hoenn. What's left is the **problem of the episode**,
moved to an Emerald place and to Jade's systems (rogue / totem / event encounters, requests, the
following Pokémon, soaring, champion duties).

Species checks come from `jade.py where` (2026-12-20): each Pokémon named below is obtainable in
Jade; where it lives today is noted when it matters.

Since G19-c (2026-12-21): **[Totem] means a rogue Pokémon** (the game doesn't say "totem"), and rogue quests only
come as PokéNav reports while the player holds the champion title.

Tags: **[Side]** multi-step story, **[Req]** short request (can repeat/fail), **[Rogue]**, **[Totem]**,
**[Champ]** champion-only (pauses without the title), **[Engine]** needs something the quest page
can't express yet.

---

## A. Strong picks

### A1. Zorua frames the player (Zorua part 2, middle beat) [Side]
*AG038 "A Different Kind of Misty": a village's stone is stolen and the heroes are blamed for it.*
A town's treasure goes missing and witnesses swear they saw **the player** take it: Zorua stole it
wearing the player's face. The townspeople turn cold (a shop refuses to sell, an NPC blocks a door)
until the player follows Zorua's trail and gets the treasure back. Zorua shows its real face, laughs,
flees. It fits between the Woods and the Victory Road capture, and the trail can end at the first
totem, which settles decision 2 (Zorua leads the player to the first totem).
- Where: Fortree (the trail runs into Route 119/120, near the A2 tree) or Fallarbor.
- Cheap: existing NPCs get "angry" dialogue gated on a quest stage; no new trainers.

### A2. The thousand-year tree and the missing Nurse Joy [Side → Totem]
**Drafted** (user's version: Zorua turns into a Nuzleaf and leads the player): QUEST_DRAFTS.md §2.
*AG037 "Jump for Joy!": a Shiftry carries off Nurse Joy; Shiftry only live in trees over 1,000 years
old. AG007 "Tree's a Crowd": Treecko defend a dying giant tree.*
The Fortree (or Route 119 weather-station-side) Pokémon Center is empty and Nurse Joy is gone. Nuzleaf
in the grass drop leaves on a trail; the player follows it into Route 120's deep forest to an
ancient tree where a **Totem Shiftry** has taken Joy to "heal" the dying tree. Beat it, and Joy is
returned; later, bringing a Grass Pokémon that knows a healing move (or a Miracle Seed) revives the tree.
- Natural first totem if A1 leads here, or a post-champion totem otherwise.
- Treecko are already wild on Route 120 (5%): the tree can be their home in the story.

### A3. The Absol everyone blames [Side]
**Drafted** (user's version: the thunderstorm, the roar and the lightning): QUEST_DRAFTS.md §1.
*AG107 "Absol-ute Disaster": a village blames Absol for disasters it was really warning them about.*
Fortree folk want the Absol on Route 120 driven off ("it showed up, then the bridge washed out").
The player finds it and battles it (HP floor, it flees), then finds it waiting near a weak spot (a
cracked cliff, a flood-prone bank). Talking to it plays a cutscene: the ground gives way where an NPC
was about to stand. The town changes its mind. Reward: the Absol, catchable on a later visit, or a gift
(Scope Lens, Razor Claw).
- Absol lives on Route 120 (5%). Pure walking, talking and one world encounter.

### A4. The old man of the Abandoned Ship [Side]
*AG032 "Abandon Ship!": Tommy, a former passenger, looks for the Marshtomp he lost in the wreck.
AG029 / AG081: a Sableye and a Shuppet pranking people in the dark.*
An old sailor in Slateport or Lilycove was a passenger on the S.S. Cactus and lost his Mudkip in the
wreck decades ago. Inside the Abandoned Ship things move on their own (Shuppet pranks: an item ball
that relocates, doors that lock). Deep in the flooded rooms (Dive) waits the Mudkip, now a
**Swampert** that guards the ship. The old man meets it again; it won't leave its home, and he gives
the player a **Mudkip** from its eggs.
- One way to give the **unpicked Hoenn starter** (G3-d: "post-game gifts"). See A5.
- The Swampert can be a totem if this is post-champion.

### A5. The three starter refuges [Side ×3, or one chain]
*AG007 (Treecko tree), AG025 "A Mudkip Mission" (a secret Mudkip pond guarded by an old man), AG034
(Nurse Joy babysits a new trainer's three starters), AG071 (Birch's starters stolen).*
G3-d already wants the unpicked starters as post-game gifts. Give each one a small story instead of a
handout: Treecko at the ancient tree (A2), Mudkip at a hidden pond with a stern old guardian (Route
117's pond or Route 119's waterfall basin; he tests the player with a "show a Water Pokémon you raised
yourself" request), Torchic from a breeder on Jagged Pass (Torchic is wild there at 1% already).
Or one chain: **Birch's lab is burgled** after the League; the three starters he keeps for new trainers
have run off; finding each one in its refuge gets the player the one they didn't pick.

### A6. The Whiscash that broke the fisherman's rod [Rogue → Totem]
*AG075 "Whiscash and Ash": a huge Whiscash, Nero, steals a badge case; fisherman Sullivan has hunted
it for years. Unaired "Shaking Island Battle!": Barboach and Whiscash cause tremors on an island.*
A fisherman by the Route 114 lake (Whiscash is on its Super Rod table) has chased one giant Whiscash
for 30 years. Small tremors shake Route 114 and Fallarbor; NPCs blame Groudon. Fishing at one spot
hooks a **Totem Whiscash** (Earthquake, Rain Dish/Oblivious, +1 Def/+1 SpD). Beat it: the old man
retires happy. Catch it: he asks to see it, laughs, and gives his Super Rod-era lure (a held item).
- Uses "fish at a tile" as the trigger; note on the engine side if the world-encounter page can't
  start a battle from fishing yet.

### A7. The underground lake under the desert [Side → Totem]
*AG106 "Beg, Burrow and Steal": scientist Hal tries to prove an underground lake exists, where as a
child he saw a Trapinch evolve.*
An old man on Route 111 swears there is water under the desert; nobody believes him. Emerald already
has the **Desert Underpass** (post-game, off Route 114 / Fossil Maniac's tunnel). The quest takes him
there; the player finds the lake, and a **Totem Flygon** guards it. Flygon isn't wild in Jade, so the
totem (catchable) is its showcase.
- Post-champion: fits "totems after the title" with no extra rule.

### A8. Seviper and Zangoose, the feud on Route 114 [Rogue, double battle]
*AG008: a bully Seviper. AG048 "ZigZag Zangoose!": Zangoose vs Seviper, natural enemies.*
A Seviper and a Zangoose fight in the middle of Route 114 and anything that comes close gets hit.
The player fights **both at once** (a wild double battle). A hiker explains the feud. Optional:
which one the player knocks out last decides which one stays on the route (and becomes catchable).
- Both are already on Route 114 (Seviper at night). Cheap, early-to-mid game, fun.

### A9. The Lunatone that fell from the sky [Side]
*AG087 "Crazy as a Lunatone": a crashed Lunatone needs to get back to space; a mystery club wants it
as proof of alien Pokémon. AG134: returning a Cleffa to Mt. Moon. AG099: the Mossdeep space shuttle.*
A meteor lands on Route 114 by Meteor Falls (sound, flash, crater cutscene). Inside: a dazed Lunatone
(or Solrock, by version flavour). Prof. Cozmo wants to study it; a pair of "UFO hunters" want to cage
it. The player escorts it to **Mossdeep Space Center**, which sends it home on the next launch.
Bonus beat at Meteor Falls: the Clefairy who live there "dance" at night when the player shows them
the Lunatone (Cleffa and Clefairy are already on Meteor Falls' tables).
- Escort part is [Engine] if it means a temporary follower; it can also be "the Lunatone rides in a
  case" (key item) with no engine work.

### A10. The toughest Jigglypuff [Rogue, comedy]
*AG138 "Rough, Tough Jigglypuff": a dad tries to catch a Jigglypuff for his daughter's birthday,
but it's the toughest one alive.*
A dad on Route 115 (Jigglypuff is on its table) asks for help: the Jigglypuff his daughter wants keeps
beating him. It's a Lv-normal Jigglypuff with **+6 everything** and Sing, Rest, Body Slam, Thick Fat
(or Competitive). Lose and it sings you to sleep (white out is soft: the dad carries you back).
Win, catch it, give it to the girl (fetch form: a Jigglypuff, caught by the player, the one from
there), or keep it and give her a different one.
- A totem in all but name; it can come before the champion because it's a joke, not a real totem.

### A11. Delivery against the clock [Req, repeatable]
*AG086 "Lights, Camerupt, Action!": Elijah and his Camerupt deliver a film reel to children.*
A projectionist in Lavaridge (or the Slateport market) has a film reel for the kids of a distant
town and his Camerupt is too slow. Deliver it within **N steps**; fail and the show is cancelled
(redo next day). Variants pick the destination town each day, each with its own step limit and prize.
- Uses the fetch form's validity "N steps" exactly as the page has it. Good daily filler.

### A12. The Numel roundup [Req, daily]
*AG053 "Game Winning Assist": a Numel farm by Mt. Chimney.*
A Numel rancher near Route 112 / Fiery Path has stray Numel wandering off. Find the N strays (Numel map
objects on Route 112, Fiery Path and Jagged Pass) and talk to each to send it home. Each day a
different set wanders. Reward: Rawst/Cheri berries, money, and on the 7th day a Charcoal or a Numel
with Curse/Howl egg moves.
- Numel already lives on Route 112 and Fiery Path.

---

## B. Good ideas

### B1. The berry thief [Req → catch]
*AG041: Natasha accuses the heroes of stealing her watermelons. AG117 "Berry, Berry Interesting":
trainers blame a Munchlax for eating their PokéBlock.*
The Berry Master's garden (Route 123) is losing berries at night and his wife blames the player.
Stake out the plot at night: the culprit is a Munchlax (Route 113 has them; it walked a long way).
Catch it or chase it off. A **Snorlax** follow-up: a later rogue Snorlax sleeping across a road that
only wakes for the berries the player gave the Munchlax.

### B2. The Clamperl feud [Req]
*AG095 "The Evolutionary War": Clamperl evolve into Huntail on one island and Gorebyss on the other,
and the islands fall out over it.*
Two fishing families (Pacifidlog and a Route 124/126 islet) each say their Clamperl evolution is the
"real" one. Show the Pacifidlog elder a Gorebyss and the islet's elder a Huntail (fetch form: show a
Pokémon), or one Pokémon to each that it has never seen. They make peace. Reward: the other of Deep Sea
Tooth / Scale (Capt. Stern already gives the Tooth).

### B3. Spinda's spots [Req]
*AG057 "Going for a Spinda": a girl's lucky Spinda keeps running off.*
On Route 113, in the ash, a girl's Spinda ran away. She describes its spots; three or four Spinda
objects hop around the route, each with a different pattern (map objects; the battle sprite shows the
pattern). Talk to the right one. Wrong ones start a wild battle. Spinda's pattern is unique to each
individual, so this is the one quest only Spinda can carry.
- [Engine] only if the pattern has to match a real Pokémon's personality; as staged map objects it's free.

### B4. The forbidden grove [Side]
*AG073 "Grass Hysteria!": a forest of Grass Pokémon that humans may not enter; May catches a
Bulbasaur there.*
A corner of Route 119's jungle where the Grass Pokémon turn people away. The guardian (a Tropius, or a
Ludicolo) lets the player in only if the **following Pokémon is a Grass type** ("has a Pokémon as the
lead" + type in the note). Inside: rare grass encounters and a Bulbasaur (already on Route 119 at 4%;
this gives it a home).

### B5. Swablu that lost its flock / Ralts with a fever [Side, escort]
*AG064 "True Blue Swablu": a sick Swablu needs to get back to its flock. AG109 "Do I Hear a Ralts?":
a sick Ralts goes back to its Kirlia and Gardevoir.*
An injured wild Pokémon walks behind the player for a while (Jade already draws a follower) and has to
be taken home: Swablu to its Altaria flock on Route 115's cliffs, or Ralts to the Gardevoir on Route
102 (a nod to Wally). The reward is a cutscene and a gift: Swablu's flock leaves a Sharp Beak/ a
Swablu egg, the Gardevoir teaches a move or gives a Ralts with a special move.
- [Engine]: a temporary second follower, or swap the player's follower out for the quest.

### B6. The castaway [Side]
*AG124 "Island Time": a castaway, Robin, stranded on an island with his Wailmer.*
Soaring or surfing past a tiny islet in the Route 131-134 sea, the player finds a man who's been
stranded for months with a Wailmer. He needs food (bring 5 berries), then asks the player to take a
letter to his family in Pacifidlog. The family's reply sends the player back; he returns home riding
the Wailmer (it's now a Wailord). Reward: his Wailmer's egg, or a Big Pearl.

### B7. The treasure hunter's map [Side]
*AG094 "The Relicanth Really Can": treasure hunter Adam and buried treasure in a sea cave.*
A treasure hunter in Slateport sells/gives an old map. Each stage is a riddle pointing at a Dive spot
or a seafloor cavern corner (Routes 124-128); each spot hides a map fragment; the last spot holds the
treasure, guarded by a Relicanth (event encounter). Relicanth is on Route 126's underwater table.

### B8. The disobedient Exploud [Rogue]
*AG066 "Exploud and Clear": a Loudred evolves into a rampaging Exploud that won't obey its trainer.
AG026: a Loudred woken in Granite Cave.*
A young trainer's Exploud has stopped listening and is wrecking Rusturf Tunnel / Granite Cave
(Uproar shakes the screen). Beat it as a world encounter (HP floor, then it calms down) and it goes
back to its trainer. Exploud isn't wild in Jade; the trainer can give a Whismur afterwards.

### B9. The giant Gulpin [Totem]
*AG065 "Gulpin it Down": an accident makes a Gulpin giant. AG142: giant Caterpie.*
A scientist's "growth formula" (Mossdeep or the Weather Institute) made a Gulpin huge and it's
swallowing Route 110's trash cans. A **Totem Swalot**. Doubles as a way the world can explain totems
("some Pokémon just get this big"), if the user wants an explanation at all.

### B10. The Steelix gang [Rogue → Totem]
*AG058 "All Torkoal, No Play": Steel types led by a Steelix bully a Torkoal. AG137: a King Onix
imprisons trainers.*
In Granite Cave's lower floor (or Victory Road), a Steelix leads Aron and Lairon that chase off other
Pokémon. A small Torkoal hides by the Fiery Path entrance and the Torkoal-loving kid of Fallarbor asks
the player to help it. Totem Steelix (Sturdy, +2 Def). Steelix isn't wild in Jade: this is its home.

### B11. The breloom who rules the forest [Rogue, weekly]
*AG082 "A Shroomish Skirmish": an aggressive Breloom with Mach Punch, "king of the forest".*
Petalburg Woods' Shroomish have a king: a Breloom that challenges any trainer who walks through. It's
beatable early (low level, then returns each week a bit stronger, up to a totem-strength rematch after
the title). Breloom isn't wild in Jade except the Battle Pike.

### B12. Mirage Island on schedule [Side]
*AG113 "Who, What, When, Where, Wynaut?": Mirage Island, Wynaut and rare berries.*
Vanilla shows Mirage Island by a hidden-number check almost nobody meets. A sailor in Pacifidlog or the
Route 130 swimmer tells the player when it appears ("the sea's calm on Sundays at dawn"); the player
goes, finds Wynaut (no wild slot in Jade yet) and the Liechi berry. Ties into soaring (see it from the
air).

---

## C. Small requests (fast to write, good for repeatable filler)

| Idea | Episode | What the player does |
|---|---|---|
| The love letter | AG042 "Love at First Flight" | Route 117 at night: carry a letter from a Volbeat trainer to an Illumise trainer and bring the answer back. Volbeat/Illumise live on Route 117 at night. |
| The drought shrine | AG063 "Take the Lombre Home" | A dry Route 111/113 farmhouse: show a Lombre or Ludicolo that knows Rain Dance (fetch form: move known). |
| Spoink's lost pearl | AG079, AG093 | A Jagged Pass hiker's Spoink lost its pearl: bring a Pearl (item, consumed). Repeatable variant: Big Pearl for a bigger prize. |
| Which Wurmple? | AG021 "Which Wurmple's Which?" | A Bug Catcher wants a Wurmple that will become a Beautifly, not a Dustox: show him a Beautifly or Silcoon. |
| The cook-off | AG141 "Hail to the Chef!" | Two chefs in Lilycove/Slateport argue; bring the berries each asks for, the player judges. Daily, random berries. |
| The aromatherapist | AG047 "I Feel Skitty!" | A herbalist in Verdanturf heals sick Pokémon with scents; bring flowers/berries from the Pretty Petal shop. Reward: Heal Powder, Lum Berry. |
| The masked coordinator | AG061-AG062 | A Verdanturf kid hides his Duskull from a mother who hates Pokémon; convince her (show her a calm Pokémon). Could feed into Lisia's story. |
| The fossil fan | AG102 "Where's Armaldo?" | The Route 111 fossil researcher wants to see the fossil the player didn't pick, evolved. Needs a trade, so maybe skip. |
| The Linoone thief | AG112 "Showdown at Linoone" | A trainer's Linoone stopped trusting him and steals from bags on Route 118 (Pickup). Beat it, he reconciles. Gives a Galarian Zigzagoon (only 2 placed today). |
| The Bagon that wants to fly | AG043 "Let Bagons Be Bagons" | A Meteor Falls girl's Bagon keeps jumping off ledges. After the Eon Flute: take her Bagon for a flight (soaring) and it gives her its Dragon Fang. |

---

## D. Champion-only fits [Champ]

The decision says champion quests pause without the title. These episodes read as "the region asks
its champion":
- **The poacher** (AG006 "A Poached Ego!", a poacher hunting Poison types): Koffing/Grimer traps on
  Route 110 and Fiery Path; free the caged Pokémon (each trap a map object), then confront him.
  A grunt trainer can be reused for him, or he only has wild-encounter Pokémon.
- **The Sharpedo gang** (AG019 "Sharpedo Attack!"): fishermen on Route 118/124 report a Sharpedo pack
  cutting their nets; a wild double battle at sea. A second visit shows why: the poacher's nets hurt one.
- **Drake's voyage** (AG101 "Vanity Affair"): Drake invites the champion onto his ship (Lilycove
  harbour) for a battle at sea. Reuses Drake's trainer. Could be a once-a-week rematch.
- **Flannery's test** (AG055 "Poetry Commotion!"): Mr. Moore, her grandfather, comes back and asks the
  champion to judge whether Flannery is ready. Reuses her rematch trainer.
- **Secret base squatters** (AG027 "A Three Team Scheme!"): Aqua and Magma leftovers fight over a
  trainer's secret base. Needs trainers: reuse two grunt IDs or make them wild-Pokémon fights.
- **The stolen Ribbon Cup** (AG119 "The Ribbon Cup Caper!"): a disguise master steals Lilycove's contest
  trophy. Could belong to Lisia instead (her disguised rival), or be Zorua again.

## E. Engine gaps these ideas found

1. **Temporary follower / escort** (A9, B5): a quest Pokémon walking behind the player. Jade already
   draws one follower; the cheap version swaps it out for the quest.
2. **Battle from fishing a tile** (A6): a world encounter that starts when the player fishes at a spot.
3. **"Following Pokémon is type X" condition** (B4): the page has "has a Pokémon as the lead"; type is in
   the fetch criteria but not in conditions yet.
4. **Item theft by a world encounter** (the Linoone request in C, A1): the Zorua work found wild Pokémon can't steal
   with Thief in this engine; theft stays a cutscene effect.

## Not used (why)

Ash's gyms and rematches (AG016, 020, 031, 040, 056, 070, 085, 100, 110-111); his catches and evolutions
(AG004, 008, 023-024, 066, 080, 108); contests and rivals (AG013-014, 035, 039, 050-051, 060, 077-078,
090-091, 103, 115-116, 121-123, 143-144; Lisia's thread); vanilla story (AG017-018, 036, 046, 054, 083,
097-098); League (AG118, 125-131); Team Rocket/character comedy (AG010, 028, 049, 052, 067-069, 072, 074,
089, 105, 114); Kanto-only and Misty's Togepi (AG044-045, 132-136, 139-140, 145); recap (AG120).

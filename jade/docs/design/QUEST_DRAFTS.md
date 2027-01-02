# Quest drafts, ready to type into the quest page

More drafts (2027-01-01): 19 side quests spread over the badges, 12 requests, and the early items' fixes with new
hidden areas: [QUEST_PLAN_2.md](QUEST_PLAN_2.md). Not decided.

Written 2026-12-21 for `py jade/tools/jade.py quests`, in the QUEST_HANDOFF.md block format. The user
picks exact tiles and paths on the page; places here are described in words. Dialogue is cut into boxes
of two lines (at most 36 characters each; `{PLAYER}` counted as 7). A blank line separates boxes.

Order in the game: **The Sleepless Woods** (§3) is the one rogue report before the title, between the 4th and 5th
badges (G19-f). **The Bad Omen** happens on the first trip onto Route 120 (between arriving in Fortree and Winona,
while fetching the Devon Scope). **The Thousand-Year Tree** is a **rogue report** that only comes while the player
holds the champion title (G19-c), with Zorua already in the party.

Nuzlocke (N-11, user 2026-12-21): every static and quest encounter is a wild battle under the area rule. It can be
caught only if it's the first encounter in its area (dupes clause as usual), and it uses up the area. So a rogue
met in an area the player has already used can be fought but not caught.

Source episodes: AG107 "Absol-ute Disaster"; AG037 "Jump for Joy!" and AG007 "Tree's a Crowd"
(ANIME_QUEST_IDEAS.md, A2 and A3). The story changes are the user's, 2026-12-20.

---

## 1. The Bad Omen

**Built 2026-12-28** (`play --omen`; what changed from this draft: ROADMAP G19-e, flow 85).

```
QUEST: The Bad Omen   [Side]   id: QUEST_ABSOL_OMEN
Log line: A couple in Fortree want to drive off an Absol.
Description: The people of Fortree say an Absol brings disaster wherever it goes. A couple from the
  treehouses set out onto Route 120 to chase it away, just as a storm rolls in.
In the log: hidden until it starts
Giver: new NPC pair on Fortree City: the woman and man of FortreeCity_House5 (sprites POKEFAN_F and
  MAN_1), standing on the walkway outside their treehouse. While stages 1-3 run, their objects inside
  House5 are hidden; they come back for stage 4.
Offer (either of them, cutscene "Bad omen" below)
Unlocks when: all of: first visit to Fortree City done; QUEST_ROGUE_SHIFTRY not active
  (note: in practice they wait outside from the first visit until the player talks to them)
Pausable: no   Can fail: no   Repeat: once
Fetch form: none

Stage 1: Hear what the treehouse couple are worried about
  Where: Fortree City, the walkway outside FortreeCity_House5
  Succeeds when: talk to either of the couple
  Cutscene "Bad omen" (plays when the player talks to either of them):
    1. quest giver (woman) faces player
    2. woman says: "Oh! A traveler. You came in from
                    ROUTE 119, didn't you?

                    Don't go east to ROUTE 120.
                    An ABSOL was seen there."
    3. man faces player, shows emote "anger"   note: angry at the Absol, not at the player
    4. man says: "Where ABSOL goes, disaster follows.
                  It's been that way for generations."
    5. woman says: "Last time it came, the bridge washed
                    away the very next day."
    6. man says: "Not this time. We'll drive it off
                  before it brings ruin on FORTREE."
    7. woman says: "Stay in town, dear. Leave this
                    to us."
    8. woman and man walk a path east, out of Fortree toward Route 120 (normal speed), disappear
       note: they leave side by side; the man walks a step ahead, determined
  Then: moves the quest to stage 2

Stage 2: Follow the couple onto Route 120
  Where: Route 120, the path south of the long bridge
  Succeeds when: player reaches the trigger line across the path just south of the bridge
  Fails when: none
  Cutscene "Storm rolls in" (plays every time the player enters Route 120 while stages 2-3 run):
    1. screen: weather set to thunderstorm (WEATHER_RAIN_THUNDERSTORM) for the whole map
       note: must override Route 120's own rain/sun trigger tiles while this stage runs. Steven's
       bridge scene plays as normal, just in the rain. The bridge Kecleon keeps the player north of
       the bridge until the Devon Scope, so the Absol scenes below can't run before Steven's.
    2. sound effect SE_THUNDER, screen white flash   note: only the first time
  Cutscene "Crossing paths" (plays when the player steps on the trigger line, once):
    1. screen white flash, sound effect SE_THUNDER2
    2. Pokémon (Absol) appears from off-screen east and runs west across the path, 2 tiles in front
       of the player, then stops in the middle (fast)
    3. Absol faces player, shows emote "..."
    4. following Pokémon shows emote "!"
    5. Absol: Pokémon cry (normal, not loud)
    6. Absol walks a path south, the way the couple went (fast), disappears off-screen
       note: it looks back once before it goes, like it wants to be followed
    7. screen says: "The ABSOL ran off to the south...
                     The way that couple went!"
  Then: moves the quest to stage 3

Stage 3: Catch up with the couple in the storm
  Where: Route 120, further south on the main path: the couple shelter side by side under a lone tree
    or cliff overhang, facing south, with one free tile beside them for the player. Pick a spot with
    a ledge 2 tiles in front of them (for the Absol) and away from trainers' sight lines.
  Succeeds when: player reaches the tiles just north of the couple
  Cutscene "The warning" (plays when the player reaches those tiles):
    1. woman faces player, shows emote "!"
    2. woman says: "You followed us? In this storm?!"
    3. man says: "We lost sight of it. Then the sky
                  opened up out of nowhere.

                  This storm is its doing. I knew it!"
    4. player walks a path to the free tile beside the couple, faces south
       note: the three now stand in a row, all facing south
    5. screen white flash, sound effect SE_THUNDER2
    6. Absol appears, jumping down off the ledge 2 tiles in front of the row
    7. woman shows emote "!!"; man shows emote "anger"
    8. man says: "There it is! Get away from us!"
    9. Absol: Pokémon cry (loud, encounter cry), screen shakes (small)   note: this is its roar
   10. player, woman and man each jump 1 tile back north, all at once, still facing south
       note: they're pushed by the roar; nobody turns around
   11. wait (a short beat, about 1/3 second)
   12. screen white flash, sound effect SE_THUNDER, screen shakes (strong): lightning strikes the
       tile where the player stood: the bolt (3 frames) and the ground flash (2 frames) play on it
       note: art in jade/art/drafts/absol_storm/ (see "Art" below). The bolt is drawn behind the three
       people, so it reads as landing just in front of them, not on the player.
   13. the tile turns into the scorch metatile (fresh, glowing embers); after about 2 seconds it
       turns into the cooled one
       note: setmetatile, so it's gone when the player leaves the map
   14. player, woman and man show emote "..."
   15. Absol faces the three for a moment, then turns and walks a path south (fast), disappears
   16. woman says: "...That bolt landed right where you
                    were standing."
   17. man says: "It didn't bring the lightning.
                  It warned us. It pushed us back!"
   18. woman says: "All these years we've chased it off
                    for every flood and landslide..."
   19. man says: "It was never the cause. It came to
                  tell us what was coming."
   20. woman says: "Come, let's get out of this storm.
                    Our house isn't far."
   21. screen fades to black, sound effect SE_THUNDERSTORM_STOP
   22. warps to FortreeCity_House5, inside the door; the couple's House5 objects show again
       note: Route 120's weather goes back to normal from here on
   23. moves the quest to stage 4

Stage 4: Thank-yous at the treehouse
  Where: FortreeCity_House5
  Succeeds when: the cutscene below ends
  Cutscene "A messenger, not a curse" (plays on entering the map at stage 4, right after the warp):
    1. screen fades in
    2. map object (the House5 Zigzagoon) walks a path to the woman, shows emote "heart"
    3. woman says: "Our ZIGZAGOON never once growled at
                    that ABSOL. Maybe it knew all along."
    4. man faces player
    5. man says: "We owe you our lives, {PLAYER}.
                  And we owe that ABSOL an apology.

                  Take this. It belonged to my father,
                  a lens to see what others miss."
    6. man gives item SCOPE_LENS ×1
    7. woman says: "We'll tell all of FORTREE the truth.
                    No one will chase ABSOL away again.

                    If you see it on ROUTE 120 again,
                    be kind to it, won't you?"
  Encounter: ENC_ABSOL_MESSENGER becomes possible (below)

Rewards: Scope Lens ×1 (from the man). Follow-up: ENC_ABSOL_MESSENGER (the same Absol, catchable
  later). Other: the couple's House5 lines change for good (below).
Notes: Mood: eerie and tense on the route, warm at the end. Absol never fights in this quest: it's a
  messenger. AG107 is the source. Afterwards the man's House5 line becomes:
    "ABSOL was at the forest's edge
     this morning. Nobody chased it off."
  and the woman's stays her vanilla "tree houses are great" line.
```

**Art (drafts, approved by the user 2026-12-21).** In `jade/art/drafts/absol_storm/`, drawn by script from the
game's own assets (no outside image model):
- `lightning_bolt_32x96_3frames.png`: strike, flash, fade. A new overworld bolt in the palette of the battle
  Thunder animation (`graphics/battle_anims/sprites/lightning.png`): white core, pale-yellow and lavender glow.
  32×96, three stacked 32×32 pieces (as the battle animation stacks them), so it fits OAM sizes. Its own object
  palette.
- `lightning_impact_32x32_2frames.png`: the flash where it hits the ground, same palette.
- `scorch_on_001_palette2.png` (fresh, with embers) and `scorch_on_001_cooled_palette2.png`: the scorched grass,
  painted over Route 120's own plain-grass metatile (General 0x001) using only colours from its BG palette 2 (the
  dark browns and ember oranges are already in that palette). Needs 8 of the Fortree tileset's 16 free tile slots
  (4 per metatile). `scorch_on_291_palette2.png` is the same scorch on the pale ground by the ponds, in case the
  strike tile is there instead. The user left the ground open: build only the plain-grass pair unless the strike tile
  ends up on pale ground.
- `storyboard_2x.png`: the three moments on the real Route 120 map with the real sprites: the roar, the strike,
  the scorch.
- Smoke, optional: the existing ash-puff field effect (`graphics/field_effects/pics/ash_puff.png`) can rise from
  the scorch for a second.
- Generator: `jade/art/drafts/absol_storm/make_storm_art.py` (run with the repo root and an output folder).

**Reward options** (the user agreed to the first, 2026-12-21):
1. **Scope Lens + the Absol later.** The lens is a good mid-game prize: vanilla only has it at the
   Battle Frontier exchange. It matches Absol's Super Luck, and "a lens to see what others miss" fits
   the story. The Absol itself comes afterwards as a separate catch (below), so the quest reward and
   the Pokémon aren't the same thing.
2. **The Absol joins on the spot**, given in the house ("it followed you here"), with the Scope Lens
   held. Simpler, but the Absol is then a gift handed over in a cutscene rather than something the
   player chooses to befriend.
3. **Money and a Razor Claw.** Fine but flat. Razor Claw already has two copies placed.

```
ENCOUNTER: The messenger Absol   [event]   id: ENC_ABSOL_MESSENGER
Absol Lv30 at Route 120, on the ledge where it appeared in "The warning", facing south
Appears when: QUEST_ABSOL_OMEN done, and the player has left Route 120 at least once since;
  after: until caught (knocked out: it's back the next day)
Set: Night Slash, Future Sight, Swords Dance, Quick Attack; ability Justified; no item; nature Adamant;
  IVs 31 in Atk and Speed, the rest random
  note: Future Sight is the point: it sees what's coming
Battle: catchable y (Nuzlocke: area rule, N-11), can run y, HP floor none, flees n; music: normal wild battle;
  after: gone if caught
Text: "The ABSOL looks at you calmly.
       It doesn't run away this time."
```

---

## 2. The Thousand-Year Tree (rogue report)

**Built 2026-12-28** (`play --tree`). It differs from this draft: the Shiftry is Lv60 because it is the champion's first report, and the scene has a single lead. After the user's first look the fight moved into a den inside the great tree, entered through a bush the Nuzleaf slips into, with a Nuzleaf double battle first (ROADMAP G19-m). Details in ROADMAP G19-b, G19-m and flow 85.

The first rogue report the champion gets. In the game's words the Shiftry is a **rogue Pokémon**: it has the totem
aura and boosts, but the word "totem" never appears (G19-c). Zorua, now the player's own (ZORUA_ARC.md, meeting 8),
turns into a Nuzleaf to get the player past the forest's sentries.

```
QUEST: The Thousand-Year Tree   [Main (champion duties)]   id: QUEST_ROGUE_SHIFTRY
Log line: Fortree's Nurse Joy never came back from the forest.
Description: A rogue report from Fortree: Nurse Joy went into Route 120's old forest for herbs and hasn't
  returned. Hikers saw a huge, glowing Shiftry near the oldest trees.
In the log: hidden until it starts
Giver: object: PokéNav rogue report
Offer (the report, shown when it arrives):
  "ROGUE REPORT: FORTREE CITY

   FORTREE's NURSE JOY went into the
   ROUTE 120 forest for herbs at dawn

   and never came back. Hikers saw a
   huge, glowing SHIFTRY nearby.

   CHAMPION, please look into it!"
Unlocks when (the report arrives): all of: champion now; fewer than 2 rogue reports open (G19-c); first of
  the champion reports (fixed order; QUEST_ROGUE_VIGOROTH came before the title); 300 steps after those hold
  (note: it doesn't wait for Zorua. If the player's Zorua or Zoroark is in the party when stage 2 starts, the
  Zorua scenes play; if not, the fallback below. The Gentleman hints at bringing it.)
Pausable: yes, while not holding the champion title (Joy stays missing; Chansey keeps healing)
Can fail: yes, on fail (white out at the tree): restart stage 3   Repeat: once
Fetch form: none

While stages 1-3 run, Fortree's Pokémon Center has no Nurse Joy: her object is hidden and a CHANSEY
(overworld sprite) stands at the counter and heals as usual ("Chaa-nsey!"). A white-out heals through
Chansey too. Engine note: the counter's heal script and the white-out heal scene both have to work
with Chansey in Joy's place.

Stage 1: Find out where Nurse Joy went
  Where: FortreeCity_PokemonCenter_1F
  Succeeds when: any of: talk to the Gentleman; player reaches the forest-edge tiles on Route 120
  Cutscene "Missing nurse" (plays when the player talks to the Gentleman (4,7)):
    1. Gentleman faces player, shows emote "!"
    2. Gentleman says: "CHAMPION! You got the report?
                        Thank goodness.

                        NURSE JOY went to gather herbs in
                        the ROUTE 120 forest at dawn.

                        CHANSEY has been minding the
                        counter alone ever since.

                        The NUZLEAF in that forest are
                        tricksters. Only another trickster

                        could get past them, I'd say."
    3. map object (Chansey) shows emote "sweat"
  Then: moves the quest to stage 2

Stage 2: Get past the Nuzleaf into the old forest
  Where: Route 120, where the path meets the thick woods in the route's southern half (west side)
  Succeeds when: the lead's last leg ends (stage 3 starts)
  Cutscene "The sentries" (plays when the player steps on the forest-edge trigger tiles, once):
    1. map objects: two Nuzleaf stand side by side across the forest path, facing the player
    2. Nuzleaf: Pokémon cry; both show emote "anger"
    3. screen says: "The NUZLEAF won't let anyone into
                     their forest!"
    4. Pokémon (the player's Zorua) comes out of its ball beside the player (poof; if it's the following
       Pokémon, it just walks up)   note: Zoroark if it has evolved; same beats
    5. Zorua faces player, shows emote "music note"
    6. screen says: "ZORUA: Zoru!"
    7. Zorua faces left, right, up, down quickly (a spin); Zorua disappears (poof); Pokémon (Nuzleaf)
       appears on the same tile (poof)
       note: the transformation happens right in front of the player
    8. the Zorua-Nuzleaf walks a path up to the sentries and faces them
    9. both sentries show emote "?", then "..."; both walk a path off the trail, one to each side
   10. the Zorua-Nuzleaf faces player
   11. screen says: "The NUZLEAF... er, ZORUA looks back
                     at you, as if to say "this way"."
   12. the Zorua-Nuzleaf walks a path 3 tiles into the forest, faces player
  The lead (one leg per trigger, like the part 1 Mew chase):
    - Leg 1: when the player comes within 2 tiles, the Nuzleaf walks to the next stop and looks back.
    - Leg 2: same, deeper in, through the tall grass.
    - Leg 3 (the trick): it leads into a dead end, poofs away, shows up again (poof) behind the
      player with emote "music note", and runs ahead the right way.
      note: a friend now, still a trickster
    - Leg 4: it stops at the edge of a clearing.
    Note: decide whether wild encounters are on during the lead.
  Fallback, no Zorua or Zoroark in the party: after beat 3, the younger sentry looks at the other, then
    at the player (emote "..."), and leads the way itself: the same legs without the trick and without
    the transformations. Its leader's strange glow has it worried.
  Then: moves the quest to stage 3

Stage 3: The tree at the heart of the forest
  Where: Route 120, a clearing in the forest around one tree much bigger than the rest
    note: the Fortree tileset (Route 120 already uses it) has the big treehouse trunks: a 3-4 tile
    wide trunk with a heavy crown, no new art. Joy lies at its foot.
  Succeeds when: defeat or catch ENC_ROGUE_SHIFTRY
  Fails when: whited out (restart: the Shiftry is back in the tree, Joy still asleep; the sentries
    let the player straight through)
  Cutscene "The guardian" (plays when the Nuzleaf reaches the clearing):
    1. Nuzleaf faces player; disappears (poof); Zorua appears on the same tile (poof)
    2. Zorua shows emote "sweat", walks a path to the tile behind the player and hides there
       note: even Zorua is scared of that aura, which sells how strong a rogue Pokémon is
    3. camera pans to the foot of the great tree: a new NPC (sprite NURSE) lying there, asleep
    4. Nurse Joy shows emote "..."
    5. camera pans back; player shows emote "!" and walks a path to 2 tiles from Joy
    6. sound effect (leaves rustling / wind), screen shakes (small)
    7. Pokémon (Shiftry, rogue look) appears, jumping down from the tree onto the tile between the
       player and Joy
    8. Shiftry: Pokémon cry (loud), shows emote "anger"
    9. battle: world encounter ENC_ROGUE_SHIFTRY
  Encounter: ENC_ROGUE_SHIFTRY
  Cutscene "Joy wakes" (plays after the battle, if the player won or caught it):
    1. if the Shiftry wasn't caught: Shiftry faces the tree and jumps back up into it (disappears)
       note: beaten, not broken: it goes back to guarding
    2. Nurse Joy shows emote "!", stands, faces player
    3. Joy says: "Oh! {PLAYER}? Where... The tree!
                  That SHIFTRY carried me here.

                  This tree is over a thousand years
                  old, and it's getting sick.

                  I think SHIFTRY wanted me to heal
                  it. It meant no harm."
    4. Joy says: "So that was a rogue POKéMON... I'd
                  only ever heard of them.

                  Guarding one place for ages can fill
                  a POKéMON with wild power."
    5. Zorua walks a path to the hollow at the tree's foot, disappears into it for a moment, comes back
       out and walks to the player
    6. screen says: "ZORUA pulled something shiny out
                     of the tree's hollow!

                     ZORUA brought it to you, very proud
                     of itself."
    7. gives item LEAF_STONE ×1
    8. Joy says: "Your ZORUA found the hidden path
                  for you? What a clever partner!

                  Let's go back to FORTREE. I'll come
                  and tend to this tree again soon."
    9. Zorua goes back into its ball (or falls in behind as the following Pokémon)
   10. screen fades to black; warps to FortreeCity_PokemonCenter_1F in front of the counter;
       Joy's object shows again, the Chansey goes back to normal
   11. moves the quest to stage 4
  Fallback, no Zorua: beat 2 is the sentry hiding behind the player; beats 5-6 are the sentry
    bringing the Leaf Stone ("The NUZLEAF pulled something shiny out of the tree's hollow!"); beat 8's
    first box becomes "That NUZLEAF led you here? / It must have been so worried."

Stage 4: Back at the Pokémon Center
  Where: FortreeCity_PokemonCenter_1F
  Succeeds when: the cutscene below ends
  Cutscene "Thank you" (plays on entering the map at stage 4, right after the warp):
    1. screen fades in; Joy behind the counter faces player
    2. Joy says: "Thank you, CHAMPION. Please take
                  these. They cure all kinds of ills."
    3. Joy gives item LUM_BERRY ×3
    4. map object (Chansey) shows emote "heart"

Rewards: Leaf Stone ×1 (from the tree's hollow), Lum Berry ×3 (from Joy). Other: the rogue report closes, which
  frees a report slot (G19-c). Follow-up idea (not written): "Heal the thousand-year tree", a
  request: bring a Grass Pokémon that knows a healing move (Synthesis, Giga Drain...) to the tree.
Notes: Mood: playful at the forest edge (Zorua), hushed and old in the clearing, warm at the end. The player
  always knows the Nuzleaf is Zorua: the fun is watching your own partner fool them. Sources: AG037, AG007.
```

```
ENCOUNTER: Rogue Shiftry   [rogue]   id: ENC_ROGUE_SHIFTRY
Shiftry Lv60 at Route 120, at the foot of the great tree in the forest clearing, facing north
  (Hard and Radical: boosted level, G19-d)
Appears when: QUEST_ROGUE_SHIFTRY at stage 3; after: until beaten or caught (if the player whites out, it's
  back for the retry)
Set: Leaf Storm, Hurricane, Dark Pulse, Fake Out; ability Chlorophyll; item Miracle Seed (a prize for catching
  it); nature Modest; IVs 31 all
  note: Pickpocket would suit the theft theme, but wild Pokémon can't keep stolen items in this engine
Totem features: Sp. Atk +1, Sp. Def +1; aura yes; look: drawn larger than a normal Shiftry with a soft pulsing
  glow, the leaves on its arms tinted gold
Battle: catchable y (Nuzlocke: area rule, N-11; Route 120 is usually used by then), can run n, HP floor none,
  flees n; music MUS_C_VS_LEGEND_BEAST;
  double battle n; after: caught → gone; beaten → goes back into the tree; either way the quest moves on
Text: "The SHIFTRY guarding the tree
       blocks your way!"
```

---

## 3. The Sleepless Woods (the first rogue, before the title)

**Built 2026-12-28** (`play --woods`; ROADMAP G19-f, flow 85).

The precedent the user asked for (G19-f): one rogue report before the League, in the quiet stretch between the 4th
badge (Lavaridge) and the 5th (Petalburg), when the player has a long walk back west and no story event on the way.
It looks exactly like a champion's rogue report, except that Prof. Birch passes it on, because the champion is
away. That way the player learns what a rogue report is, and what a rogue Pokémon is, long before they get their own.

Why Petalburg Woods and a Vigoroth: the woods are on the way to the 5th gym (on the Rusturf path, and one screen off
Mr. Briney's landing), Slakoth already live there (4%), and Norman is the Slaking gym, so the rogue foreshadows the
next leader. A Vigoroth can't sit still or sleep (Vital Spirit); a rogue one keeps the whole sleepy forest awake.

```
QUEST: The Sleepless Woods   [Main]   id: QUEST_ROGUE_VIGOROTH
Log line: Something is keeping Petalburg Woods awake.
Description: Prof. Birch passed on a rogue report: the Slakoth of Petalburg Woods are fleeing onto Route 104,
  and hikers have seen a huge, glowing Vigoroth rampaging in the woods day and night.
In the log: hidden until it starts
Giver: object: PokéNav call from Prof. Birch (the report)
  note: engine: Birch is a PokéNav contact from the start in Emerald; confirm in the match call code. The call
  should look like a rogue report (same header), so the later champion reports feel familiar.
Offer (Birch's call):
  "ROGUE REPORT: PETALBURG WOODS

   BIRCH: {PLAYER}! It's PROF. BIRCH.
   Listen, a report came to my lab.

   The SLAKOTH of PETALBURG WOODS are
   pouring out onto ROUTE 104.

   Hikers saw a huge, glowing VIGOROTH
   tearing through the woods.

   A rogue POKéMON... The CHAMPION
   handles those, but he's away.

   You're heading to PETALBURG for
   your next BADGE anyway, right?

   Please take a look on the way!"
Unlocks when (the call comes): all of: 4th badge (FLAG_BADGE04_GET); 5th badge not yet; 500 steps after the 4th
  badge
  (note: the only rogue report before the title; G19-c's champion-only rule applies to all the others)
Pausable: no   Can fail: yes, on fail (white out in the clearing): restart stage 3   Repeat: once
Fetch form: none
Stays open after the 5th badge if the player skips it; the Slakoth stay on Route 104 until it's done.

While stages 1-3 run: three Slakoth (map objects, overworld Pokémon sprites, lying down) sleep on the grass by
Route 104's woods entrance (south side), and Petalburg Woods has a screen shake (small) with a crash sound every
so often (about every 200 steps) while the player is inside.

Stage 1: Go to Petalburg Woods
  Where: Route 104, by the south entrance of Petalburg Woods
  Succeeds when: any of: talk to the Slakoth keeper; player enters Petalburg Woods
  Cutscene "Refugees" (plays when the player talks to the Slakoth keeper, a new NPC beside the Slakoth, sprite
  EXPERT_F):
    1. Slakoth keeper faces player
    2. Slakoth keeper says: "Shh! They finally fell asleep.

                             My SLAKOTH live in those woods.
                             They sleep twenty hours a day.

                             Then something started SCREAMING
                             in there, day and night.

                             They crawled out here, poor dears.
                             Three days without a nap!"
    3. map object (one Slakoth) shows emote "..." (sleeping: "Zzz" if there is one)
  Then: moves the quest to stage 2

Stage 2: Follow the noise
  Where: Petalburg Woods, the main path north from the south entrance
  Succeeds when: player reaches the trigger tiles where the path turns toward the clearing
  Cutscene "Uproar" (plays when the player steps on those tiles, once):
    1. sound effect (a crash; SE_M_STRENGTH or similar), screen shakes (strong)
    2. map object (a wild Wurmple or Shroomish, overworld sprite) runs past the player toward the exit (fast),
       disappears
    3. following Pokémon shows emote "!"
    4. screen says: "A terrible racket echoes through
                     the trees...

                     It's coming from the clearing!"
  Then: moves the quest to stage 3

Stage 3: The rogue in the clearing
  Where: Petalburg Woods, a clearing off the main path (the user picks it; the open grass on the woods' west side
    fits). Pick a spot that's off the Devon researcher's scene tiles.
  Succeeds when: defeat or catch ENC_ROGUE_VIGOROTH
  Fails when: whited out (restart: the Vigoroth is back in the clearing)
  Cutscene "Rampage" (plays when the player reaches the clearing's edge):
    1. Pokémon (Vigoroth, rogue look) stands in the middle of the clearing with its back to the player; it jumps in
       place twice, screen shakes (small) each time
    2. Vigoroth: Pokémon cry (loud)
    3. sound effect (a crash), screen shakes (strong); a tree's top drops leaves (or a cut-tree object near it
       disappears with the Cut animation)
    4. Vigoroth faces player, shows emote "anger"
    5. player shows emote "!"
    6. screen says: "The VIGOROTH is glowing with a
                     strange, wild power!

                     It won't stop moving for a second!"
    7. Vigoroth walks a path straight at the player (fast) until it's in front of them
    8. battle: world encounter ENC_ROGUE_VIGOROTH
  Encounter: ENC_ROGUE_VIGOROTH
  Cutscene "Finally, quiet" (plays after the battle, if the player won or caught it):
    1. if the Vigoroth wasn't caught: Vigoroth wobbles (faces left, right, left), then lies down; its glow fades
       (the normal sprite replaces the rogue look)
    2. screen says: "The VIGOROTH yawned a huge yawn...

                     ...and fell fast asleep!"
       (if caught: "The woods are quiet at last.")
    3. wait (a long beat, about 1 second): no sound at all
    4. sound effect (birdsong, or a soft wild cry), screen says: "Peace returns to PETALBURG WOODS."
  Then: moves the quest to stage 4

Stage 4: Tell the Slakoth keeper
  Where: Route 104, by the south entrance of Petalburg Woods
  Succeeds when: the cutscene below ends
  Cutscene "Naptime" (plays when the player talks to the Slakoth keeper at stage 4):
    1. the three Slakoth are gone (back into the woods)
    2. Slakoth keeper faces player
    3. Slakoth keeper says: "They got up and wandered home all
                             by themselves. Thank you, dear!

                             Here. My SLAKOTH always nap
                             holding one of these."
    4. Slakoth keeper gives item LEFTOVERS ×1
    5. Slakoth keeper says: "A rogue POKéMON, here of all places.
                             I thought those were just stories."
  Then: a PokéNav call from Prof. Birch, the first time the player next walks 50 steps:
    "BIRCH: You calmed that rogue?
     Splendid work, {PLAYER}!

     Do you know, rogue reports are the
     CHAMPION's job? Ha ha! Who knows...

     Maybe one day they'll come to you!"

Rewards: Leftovers ×1 (from the Slakoth keeper). Other: the Slakoth leave Route 104; Petalburg Woods' shakes stop;
  Birch's call plants the champion's rogue duty (G19-c).
Notes: Mood: comic at first (sleepless Slakoth), tense in the clearing, then the silence after. It must feel like
  a small version of every champion rogue report: a report, a place, a rogue with the aura and the beast music,
  a reward. Leftovers: Hoenn's only other copy is hidden on the S.S. Tidal, so this one is early on purpose.
```

```
ENCOUNTER: Rogue Vigoroth   [rogue]   id: ENC_ROGUE_VIGOROTH
Vigoroth Lv30 at Petalburg Woods, in the clearing, facing away from the path
  (user, 2026-12-21: Lv30, so a player who catches it can raise it a while before it evolves at Lv36; Hard and
  Radical: boosted level, G19-d)
Appears when: QUEST_ROGUE_VIGOROTH at stage 3; after: until beaten or caught (back for the retry after a white-out)
Set: Uproar, Slash, Bulk Up, Counter; ability Vital Spirit; item Silk Scarf (a prize for catching it); nature
  Jolly; IVs 31 all
  note: Uproar is the story: the noise that keeps the woods awake. Counter is three levels early (Lv33).
Totem features: Atk +1, Speed +1; aura yes; look: drawn larger than a normal Vigoroth with a soft pulsing glow,
  its fur tinted gold at the edges (the same look as the Shiftry, so the player learns to recognise a rogue)
Battle: catchable y (Nuzlocke: area rule, N-11; Petalburg Woods is usually used by then), can run n, HP floor none,
  flees n; music MUS_C_VS_LEGEND_BEAST; double battle n; after: caught → gone; beaten → asleep in the clearing
  (normal look, can't be talked to) until the player leaves the map, then gone
Text: "The rogue VIGOROTH attacks!"
```

---

## 4. Zorua, meeting 6: Side by side (Magma Hideout)

The user's story (2026-12-21): at the Magma Hideout, Tabitha challenges the player to a fair fight, a double battle
with as many Pokémon on each side; Zorua offers to fight alongside and joins the party for that one battle, then
leaves and runs away. Afterwards Zinnia, as "???", drops her grunt disguise, talks to herself about chasing Zorua
and why it took an interest in the player, and walks away. Claude's details: Zorua hides in the hideout disguised
as a Magma grunt, so both it and Zinnia are in disguise in the same room; Illusion opens the battle with a joke;
Zinnia's lines.

Where it sits: the Magma Hideout (Jagged Pass), after Mt. Pyre and before the Aqua Hideout, between meeting 5
(Weather Institute) and meeting 7 (Sky Pillar). Arc stage: *friend*. It's the first time Zorua fights *with* the
player, and the first time the player sees the traveller it ran from.

```
QUEST: Side by side   [Side]   id: QUEST_ZORUA_6
(In the quest log since 2026-12-28 with meetings 2-8, logged once the scene is over: ROADMAP G19-g, flow 85.)
Log line: Tabitha wants a fair fight. Someone offers to even it.
Description: Deep in Team Magma's hideout, Tabitha challenges you to a fair double battle, and one of his grunts
  isn't what it seems.
In the log: hidden until it starts
  (note: if the Zorua meetings become one side quest, "The Fox Who Steals", this is its stage 6 instead)
Giver: existing NPC Tabitha on MagmaHideout_4F (his trainer sight starts it, in place of his vanilla battle)
Offer: (cutscene "A fair fight" below)
Unlocks when: all of: Zorua meeting 5 done; Tabitha not yet beaten (TRAINER_TABITHA_MAGMA_HIDEOUT)
Pausable: no   Can fail: yes, on fail (white out): restart stage 1   Repeat: once
Fetch form: none

While stage 1 runs, two new objects stand on 4F, near Tabitha:
  - the disguised Zorua: a Magma grunt (sprite MAGMA_MEMBER_M) beside Tabitha, facing the player's approach.
    Talking to it before the scene: "GRUNT: ...Zoru-- er. Move along."
  - the disguised traveller: a Magma grunt (sprite MAGMA_MEMBER_F) on the path the player comes up, a few tiles
    before Tabitha's sight line, so she ends up **behind the player** when the scene starts. Talking to her:
    "GRUNT: ...Don't mind me. Just guarding."
    note: neither battles, and the traveller is never in the party: only Zorua joins. A player who talks to both
    gets the joke later.

Stage 1: Beat Tabitha in a fair fight
  Where: Magma Hideout 4F, Tabitha's spot on the way to Maxie
  Succeeds when: beat TRAINER_TABITHA_MAGMA_HIDEOUT (the double battle below)
  Fails when: whited out (restart: everyone back in place, the scene plays again)
  Cutscene "A fair fight" (plays when Tabitha sees the player, as his trainer sight did):
    1. Tabitha shows emote "!", walks a path to the player
    2. Tabitha says: "Hehehe! You made it this far!
                      MAXIE is waking GROUDON as we speak.

                      You want past me? Fine. But nobody
                      calls TEAM MAGMA cheats.

                      A fair fight. A double battle.
                      I'll use {VAR}, and so will you."
       note: {VAR} = the size of his team for the difficulty: 4 on Normal, 5 on Hard, 6 on Radical
    3. the disguised Zorua (the male grunt) walks a path to the player's side and faces Tabitha
    4. the grunt says: "Make it fair, then.
                        I'll stand with the kid."
    5. Tabitha shows emote "?"
    6. Tabitha says: "Hah? Who are you? You're not one
                      of mine!"
    7. the grunt faces left, right, up, down quickly (a spin); disappears (poof); Pokémon (Zorua) appears on
       the same tile (poof)
    8. Zorua faces player, shows emote "music note"
    9. player shows emote "!"
   10. screen says: "ZORUA wants to battle alongside you!

                     Choose {VAR} more POKéMON to battle
                     with ZORUA."
       note: {VAR} = Tabitha's team size minus 1 (3, 4 or 5)
   11. behind the player, the disguised traveller (the female grunt) shows emote "!"   note: she saw it; the
       player doesn't turn round
   12. screen: choose party members (as for Steven's multi battle at the Space Center): the player picks
       {VAR} of their own; Zorua joins as the lead
       note: a player with fewer Pokémon than that takes all of them
   13. Tabitha says: "A ZORUA? ...Heh. Fair is fair.
                      Let's go!"
   14. battle: trainer TRAINER_TABITHA_MAGMA_HIDEOUT, as a double battle, with the temporary party
  Then: moves the quest to stage 2

Stage 2: Watch them go
  Where: Magma Hideout 4F, the same spot
  Succeeds when: the cutscene below ends
  Cutscene "Gone again" (plays right after the battle, if the player won):
    1. Tabitha says: "Taken down again... and by a FOX.
                      Hehe..."
    2. Pokémon (Zorua) appears beside the player (poof)   note: the party is already the player's own again
    3. Zorua faces player; shows emote "heart"
    4. Zorua walks a path back the way the player came, right past the disguised traveller behind them (fast),
       disappears
       note: it runs past her without knowing, or pretending not to
    5. the disguised traveller turns, watching where it went
    6. wait (a beat); player faces her (turns round for the first time)
    7. the disguised traveller walks a path up to two tiles from the player
    8. screen white flash; the female grunt disappears and a new NPC (sprite ZINNIA) appears on the same tile
       note: she takes off the uniform, as Zorua took off its illusion: the player sees the two disguises are a pair
    9. player shows emote "!"
   10. ??? says: "...Hah. There you go again.

                  Months I've chased that little fox,
                  and it just slips away.

                  It hides from me... but it fights
                  for a kid it barely knows?"
   11. ??? faces player
   12. ??? says: "Hm. What did it see in you,
                  I wonder?"
   13. ??? faces up, shows emote "..."   note: the sky beat; she's watching for the same thing as Zorua
   14. ??? says: "Keep your eyes on the sky, kid.

                  It knows something's coming.
                  So do I."
   15. ??? walks a path toward the exit (normal speed), disappears
   16. Tabitha says his vanilla post-battle line ("…And while you wasted time with me, / MAXIE should have
       awakened GROUDON…")
  Then: quest done; Zorua meeting 6 done

Rewards: none (the reward is the story). Other: Zorua meeting 6 done (unlocks meeting 7 at Sky Pillar).
Notes: Mood: tense, then a cheer for the fight, then quiet and a little eerie for "???". Zinnia stays "???" (no
  name, G10-b). Her sprite is OBJ_EVENT_GFX_ZINNIA (already in the build). Her speech is easygoing and a bit
  wistful, never menacing: she's not a villain, just someone who knows what's coming.
```

**The temporary Zorua** (not a world encounter: it's in the player's party for one battle):
- Zorua Lv30 on Normal (Tabitha's ace is Lv33), Lv34 on Hard, Lv35 on Radical. Dark Pulse, Fake Tears, Taunt,
  Mimic; Illusion; nature Naughty, IVs 31 (the same Zorua as meeting 1, G10-a). No held item.
- It leads, in the first slot, so Illusion disguises it as the player's **last chosen** Pokémon: the battle opens
  with two of the same Pokémon on the player's side, until Zorua takes a hit. That's the joke.
- The player controls it. Whatever it gains in the battle (EXP, EVs) is lost: it's gone afterwards.

**Engine notes (to build):**
- Party: `special SavePlayerParty`, `choosepartyforbattle N-1` (the Space Center's way), then a new special that puts
  the Zorua at the front of the party; after the battle `special LoadPlayerParty`.
- The battle: TRAINER_TABITHA_MAGMA_HIDEOUT becomes `Double Battle: Yes` on all three difficulties. The teams stay as
  they are, but on Normal the format changes from vanilla (the user's call).
- Nuzlocke: the player's own Pokémon that faint here die as usual (flow 21-B already handles `LoadPlayerParty` after
  a partner battle). Zorua fainting must not print "is dead" or count toward "nobody left alive": it needs a mark
  (for example its OT ID) that the Nuzlocke code skips.
- Tabitha's trainer script is replaced by the scene; his vanilla intro is dropped, his defeat and post-battle lines
  are kept (beats 1 and 16 of stage 2).

---

## 5. The Theta chapter (post-game): Zinnia, Rayquaza and Theta-Deoxys

The user's storyboard (2026-12-24, G10-k); the plan, open questions (O1–O15) and build chunks are in
[THETA_CHAPTER.md](THETA_CHAPTER.md). Claude's details, open to change: the draft lines below, the quest titles,
the Director NPC, Zinnia's recognition line and the Aster lines (§4 there). Places assume the recommended answers:
the Space Center in **Mossdeep** (O1), Cozmo on Meteor Falls 1F (O12), the den in B1F 2R (O3).

Four quests, all Main. Story var `VAR_JADE_THETA` (THETA_CHAPTER §6).

**In the quest log since 2026-12-28** (ROADMAP G19-g, flow 85): the entries read only `VAR_JADE_THETA`; "The Dragon Lord" has 2 stages (Zinnia; the ride and the meteor), since the game has no stage between the ride and home.

```
QUEST: Falling stars   [Main]   id: QUEST_JADE_THETA_1
Log line: Prof. Cozmo needs a guard in Meteor Falls.
Description: Meteorites keep falling all over Hoenn. Prof. Cozmo wants samples from Meteor Falls, and its deep
  caves are no place for a scientist.
In the log: hidden until it starts
Giver: object (a PokéNav call from Prof. Cozmo)
Offer: "COZMO: H-hello? {PLAYER}? It's
        COZMO, from FALLARBOR!

        Meteorites are falling all over
        HOENN. Far too many of them!

        My wife and I are collecting
        samples in METEOR FALLS.

        But the POKéMON deep inside are
        so strong... Could you come?"
Unlocks when: all of: game clear; about 300 steps after becoming champion (the Hall of Fame; user, 2026-12-24)
Pausable: no   Can fail: no   Repeat: once
Fetch form: none

Stage 1: Meet Prof. Cozmo in Meteor Falls
  Where: Meteor Falls 1F 1R, under the shaft of light (meeting 4's spot)
  Succeeds when: talk to Cozmo
  Cutscene "Sample hunting" (talking to Cozmo):
    1. Cozmo faces player, shows emote "!"
    2. Cozmo says: "{PLAYER}! You came!

                    Look at these. Every rock here
                    is fresh from the sky.

                    Something up there is breaking
                    apart, and it's coming our way.

                    We need one last sample, from
                    deep in the caves below.

                    But a SHELGON has made its den
                    right on top of it!

                    Could you fetch it for me? We'll
                    wait here, where it's safe."
    3. Cozmo's wife says: "Do be careful. That SHELGON
                           won't give up its den lightly."
  Then: moves the quest to stage 2

Stage 2: Find the last sample
  Where: Meteor Falls B1F 2R (behind the waterfall), the Shelgon's den, away from the Jirachi
  Succeeds when: pick up the METEOR SAMPLE
  Fails when: whited out (restart the stage: the Shelgon is back)
  Cutscene "The den" (talking to the Shelgon):
    1. Pokémon (Shelgon) cry, shows emote "!"
    2. screen says: "The SHELGON is guarding a
                     glowing rock!"
    3. battle: ENC_THETA_SHELGON
    4. (won or caught) screen says: "The den is clear."   note: the item ball behind it appears
  Then, on the item ball: "{PLAYER} found the METEOR SAMPLE!" (key item); moves the quest to stage 3
  Encounter: ENC_THETA_SHELGON

Stage 3: Bring the sample to Cozmo
  Where: Meteor Falls 1F 1R
  Succeeds when: talk to Cozmo holding the METEOR SAMPLE
  Cutscene "Not from here" (talking to Cozmo):
    1. Cozmo says: "That's it! May I...?

                    ...This is no ordinary rock.
                    It's warm. Almost alive.

                    My instruments can't read it.
                    But the SPACE CENTER's can!

                    Please take it to the SPACE
                    CENTER in MOSSDEEP.

                    Tell them COZMO sent you. I'll
                    call ahead!"
Rewards: follow-up QUEST_JADE_THETA_2 (acquired as this talk ends: the player holds the sample)
Notes: Cozmo stays polite and flustered, as in vanilla. His wife is the woman from his house in Fallarbor.

ENCOUNTER: The den's Shelgon   [event]   id: ENC_THETA_SHELGON
Shelgon Lv55 at Meteor Falls B1F 2R, its den, facing down
Appears when: QUEST_JADE_THETA_1 at stage 2; after: gone once beaten or caught
Set: Dragon Claw, Zen Headbutt, Iron Defense, Protect; Rock Head; holding an Eviolite; IVs 31
  (suggested; Hard/Radical boost its level as G19-d does for rogues)
Battle: catchable y, can run y, HP floor none, flees n; defeating or catching it both clear the den (user,
  2026-12-24); a normal static under N-11 (Nuzlocke)
Text: "Gruuh!"
```

```
QUEST: Written in the stars   [Main]   id: QUEST_JADE_THETA_2
Log line: Take Cozmo's sample to the Space Center.
Description: Prof. Cozmo's meteorite sample is like nothing he's seen. The Mossdeep Space Center can analyse it.
In the log: hidden until it starts
Giver: existing NPC Prof. Cozmo (Meteor Falls 1F 1R, the end of QUEST_JADE_THETA_1)
Offer: (quest 1, stage 3's lines)
Unlocks when: QUEST_JADE_THETA_1 done
Pausable: no   Can fail: no   Repeat: once
Fetch form: none (a delivery: the METEOR SAMPLE to the Director)

Stage 1: Take the sample to the Space Center
  Where: Mossdeep Space Center 2F, the Director (new NPC, an existing sprite, O4)
  Succeeds when: talk to the Director
  Cutscene "Hand-over" (talking to the Director):
    1. Director says: "Ah, you must be {PLAYER}.
                       PROF. COZMO called ahead.

                       So this is the sample... Hmm!
                       Hmm, hmm. Fascinating.

                       The analysis will take a while.
                       We'll call you when we know more."
    2. takes the METEOR SAMPLE
  Then: moves the quest to stage 2

Stage 2: Wait for the Space Center's call
  Where: anywhere
  Succeeds when: 500 steps since the stage started (the PokéNav call below)
  Cutscene "The call" (a PokéNav call when the steps run out, as vanilla's Wally call):
    1. Director says: "{PLAYER}! It's the SPACE
                       CENTER! Come back at once.

                       It's about your sample. This
                       can't wait!"
  Then: moves the quest to stage 3

Stage 3: Hurry back to the Space Center
  Where: Mossdeep Space Center 2F
  Succeeds when: the cutscene below ends
  Cutscene "The briefing" (entering 2F):
    Objects: the Director, two scientists, Cozmo, and a third scientist at the back (Zinnia in disguise).
    1. Cozmo says: "{PLAYER}! Thank goodness."
    2. Director says: "Your sample carries a virus. One
                       that isn't from this world.

                       And there's worse. A huge meteor
                       with the same signature...

                       ...is heading for HOENN. Fast."
    3. a scientist says: "If we launch rockets in time,
                          we might push it off course!"
    4. the third scientist says: "Rockets won't touch it."
    5. everyone faces the third scientist; shows emote "!"
    6. the third scientist says: "That's no ordinary meteor.
                                  Something's riding it."
    7. the third scientist spins (faces left, right, up, down quickly), disappears (poof); Zinnia appears on the
       same tile (poof), Whismur beside her   note: meeting 6's disguise drop
    8. Zinnia says: "Hey there, kid. Remember the
                     MAGMA HIDEOUT?

                     I'm ZINNIA. Of the DRACONIDS,
                     keeper of the dragon guardians.

                     Only one POKéMON can stop what's
                     coming. RAYQUAZA, lord of the sky.

                     Meet me at the top of SKY PILLAR.
                     Don't keep the Dragon Lord waiting."
    9. Zinnia walks a path out (fast), disappears   note: she storms off; Whismur hurries after her
   10. Director says: "...Rockets would take days we
                       don't have.

                       If she's right, it's in your
                       hands now, {PLAYER}.

                       The best we can give you is
                       this. Our SPACE SUIT."
   11. gives the SPACE SUIT (key item)
   12. Cozmo says: "Good luck, {PLAYER}. All of
                    HOENN is counting on you."
Rewards: SPACE SUIT; follow-up QUEST_JADE_THETA_3 (acquired as Zinnia storms off)
Notes: the first time her name is said in the game (G10-b).
```

```
QUEST: The Dragon Lord   [Main]   id: QUEST_JADE_THETA_3
Log line: Zinnia waits at the top of Sky Pillar.
Description: A meteor carrying something alive is falling toward Hoenn. Zinnia of the Draconids says only
  Rayquaza can stop it.
In the log: hidden until it starts
Giver: Zinnia (Space Center 2F, the end of QUEST_JADE_THETA_2)
Offer: (quest 2, stage 3's lines)
Unlocks when: QUEST_JADE_THETA_2 done
Pausable: no   Can fail: yes, on fail (white out): restart the current stage (stage 2 and 3: see O9)   Repeat: once
Fetch form: none

Stage 1: Meet Zinnia at the top of Sky Pillar
  Where: Sky Pillar's summit
  Succeeds when: the cutscene below ends
  Cutscene "The keeper's duty" (stepping onto the summit):
    Objects: Rayquaza (vanilla's big sprite, awake), Zinnia facing it, Whismur beside her.
    1. Zinnia faces player; says: "There you are, kid.

                                   My people, the DRACONIDS, have
                                   watched over this tower forever.

                                   Over RAYQUAZA. Over all the
                                   dragon guardians."
    2. (only if the player has their Lati partner) Zinnia says: "Even your LATI... The EON
                                                                 guardians chose you before I did."
    3. Zinnia says: "Long ago, something fell from
                     the stars. Our keeper, ASTER,

                     rode the Dragon Lord up to meet
                     it. RAYQUAZA came back.

                     ...She didn't."
    4. Zinnia faces Whismur; says: "Right, ASTER? ...I named this
                                    one after her."
    5. Zinnia faces player; says: "Now it's back. Stronger. We call
                                   it THETA.

                                   It hurt the Dragon Lord before
                                   you ever got here.

                                   My turn now. Ride up, hit it
                                   with everything, don't come back.

                                   That's what keepers do. And I'm
                                   ready for it."
    6. Rayquaza cry, screen shakes; Rayquaza faces player; player shows emote "!"
    7. Zinnia shows emote "!"; says: "...You're choosing the KID?"
    8. Zinnia shows emote "..."; says: "That ZORUA chose you too, didn't
                                        it? Ran right past me, to you.

                                        ...Fine. But I won't send you
                                        up there on faith.

                                        Show me you can come back down.
                                        Battle me!"
       note: if Zorua is in the party it cries and shows a heart before her last box
    9. battle: TRAINER_JADE_ZINNIA (all Dragon types: Normal 5 Pokémon with Mega Salamence; Hard and Radical 6,
       the sixth a Mega Dragonite, Salamence plain; user, 2026-12-24)
  Fails when: whited out (restart the stage: the whole scene plays again; user, 2026-12-24)
  Then: moves the quest to stage 2

Stage 2: Ride with Rayquaza
  Where: Sky Pillar's summit
  Succeeds when: the cutscene below ends
  Cutscene "Approval" (right after the win):
    1. Zinnia says: "Hahaha! Okay, okay. You win.

                     Go on. The Dragon Lord's waiting.

                     And kid... come back down.
                     Promise me."
    2. Zinnia says: "Here. You'll need this up there.
                     My spare MEGA RING."
       gives the MEGA RING (ITEM_MEGA_RING; user, 2026-12-24); screen says: "{PLAYER} can now use MEGA
                                                                               EVOLUTION!"
       note: Mega Evolution is open for the player from here on (user, 2026-12-24); Mega Stones get placed later
    3. Zinnia says: "Rest up first. The Dragon Lord
                     won't wait long."
       the party is healed (Claude's, O9)
    4. (party full) screen says: "Your party is full. Send one
                                  POKéMON to the PC for RAYQUAZA."
       screen: choose a party member; "{STR_VAR_1} was sent to the PC."
       note: it stays in the PC afterwards (user, 2026-12-24)
    5. screen says: "RAYQUAZA joined your party!"   note: as the lead, for this battle only; Lv70, Dragon Ascent,
       Dragon Dance, Dragon Rush, Tailwind (user)
    6. Rayquaza lowers its head; player walks onto it (the riding sprite); they rise; screen fades to white
    7. the meteor run (THETA_CHAPTER §8b): Rayquaza flies north through space; the player dodges meteors or boosts
       through them with A; it ends at the great meteor
    8. warps to the space map
  Then: moves the quest to stage 3

Stage 3: Stop the meteor
  Where: space (new map)
  Succeeds when: catch ENC_THETA_DEOXYS
  Fails when: lost the battle: no white-out; the party is healed and the cutscene "Above the sky" plays again
    (user, 2026-12-24: back to the start of the space scene; the meteor run isn't replayed)
  Cutscene "Above the sky" (entering the map):
    1. screen fades in: stars, the Earth below; the player on Rayquaza
    2. camera pans to the great meteor coming in; screen shakes   note: shorter after the meteor run
    3. camera pans back; the player floats free in the space suit; Rayquaza cry
       note: Rayquaza goes alone (the user's beat); this is what the suit is for
    4. Rayquaza flies at the meteor and off the screen (fast), a green streak behind it: Dragon Ascent
    5. the meteor shatters: white flash, screen shakes, fragments fly
    6. Rayquaza flies back into view, glowing; its palette pulses (meeting 7's) and it becomes Mega Rayquaza
    7. from the fragments, the dark orb from meeting 4's vision; Pokémon (Theta-Deoxys) appears (poof); cry
    8. player shows emote "!"
    9. battle: ENC_THETA_DEOXYS
  Cutscene "Home" (after the catch):
    1. screen flashes black; warps to Sky Pillar's summit; Rayquaza (normal form) beside the player
    2. Zinnia walks a path to the player (fast); shows the happy-tears emote
    3. Zinnia says: "You came back! You actually
                     came back...

                     Hah. Look at me. Don't you dare
                     tell anyone, kid.

                     The Dragon Lord's taken a liking
                     to you. Challenge it someday."
    4. Rayquaza cry; flies away (vanilla's fly-off)
    5. screen says: "RAYQUAZA flew off to clear the
                     sky of the meteor's debris."
       note: the borrowed Rayquaza leaves the party; the Pokémon sent to the PC stays there (user)
    6. a PokéNav call: Director says: "{PLAYER}! The meteor is gone from
                                       every screen we have!

                                       On behalf of the SPACE CENTER,
                                       and all of HOENN: thank you!"
    7. Zinnia says: "Here. My people would want you
                     to have this."
    8. gives a MASTER BALL
    9. Zinnia shows the wink emote; says: "A keeper's blessing. Guess I need
                                           a new purpose now, huh?"
   10. Zinnia walks a path down the stairs, disappears (O14)
  Encounter: ENC_THETA_DEOXYS
Rewards: the Key Stone (Mega Evolution), Theta-Deoxys (caught, holding the Cosmic Rune), MASTER BALL; later
  QUEST_JADE_THETA_4
Notes: ORAS's last line for Zinnia ("find your own purpose") moves into her own mouth (beat 9).

ENCOUNTER: Theta-Deoxys   [event]   id: ENC_THETA_DEOXYS
SPECIES_DEOXYS_THETA Lv70 on Normal, 77 on Hard, 84 on Radical (and Easy 70) in space, above the meteor's fragments
Appears when: QUEST_JADE_THETA_3 at stage 3; after: joins the player (the catch)
Set: Psycho Boost, Cosmic Power, Recover, Giga Impact (user, 2026-12-24); holding the Cosmic Rune (Cosmic Reversion);
  4 random IVs of 31 (user)
Battle: catchable y (mandatory), can run n, HP floor 1%, flees n; at the floor any ball catches (user); a Cherish Ball
  when the bag has none; not a Nuzlocke encounter; the player's lead is the borrowed Mega Rayquaza (O7), whose faint
  is no death; music MUS_RG_VS_DEOXYS
Text: (its cry)
```

```
QUEST: A distant roar   [Main]   id: QUEST_JADE_THETA_4
Log line: Something calls from the top of Sky Pillar.
Description: With Kyogre and Groudon caught, a roar from the sky calls you back to Sky Pillar.
In the log: hidden until it starts
Giver: object (a message on the screen)
Offer: screen says: "A distant roar in the sky
                     calls you…"
  note: shown in the field after the second of Kyogre and Groudon is caught, or right after QUEST_JADE_THETA_3 if
  both already are
Unlocks when: all of: QUEST_JADE_THETA_3 done; Kyogre caught; Groudon caught (Nuzlocke: defeated counts; user,
  2026-12-24. In a normal run a defeated Kyogre or Groudon comes back after 500 steps to be caught)
Pausable: no   Can fail: no   Repeat: once
Fetch form: none

Stage 1: Answer the call at the top of Sky Pillar
  Where: Sky Pillar's summit
  Succeeds when: catch (or defeat, O11) ENC_THETA_RAYQUAZA
  Cutscene "It remembers" (talking to Rayquaza):
    1. Rayquaza cry; faces player
    2. screen says: "RAYQUAZA remembers you!"
    3. battle: ENC_THETA_RAYQUAZA
Rewards: Rayquaza (if caught)

ENCOUNTER: Rayquaza   [event]   id: ENC_THETA_RAYQUAZA
Rayquaza Lv70 at Sky Pillar's summit (vanilla's spot), facing down
Appears when: QUEST_JADE_THETA_4 active; after: until caught (a defeat: back after 500 steps, like Kyogre and
  Groudon; user, 2026-12-24)
Set: vanilla's
Battle: catchable y, can run y, HP floor none; a normal static under N-11
Text: (its cry)
```

---

## 6. Quest givers waiting for a quest (G25-d, G25-e)

2026-12-27, Claude's ideas for the people the user asked for; **open to change, nothing decided**. Each one stands in the
game with an opening line and no quest behind it. Write the quest on the quest page, or replace the line in
`data/maps/<Map>/scripts.inc`.

| Who and where | Opening line says | Idea |
|---|---|---|
| (empty) Route 117's new house, `MAP_ROUTE117_HOUSE`, 11x9 | nobody there yet | The user's own quest givers. Free floor: x 1-9, y 3-7 |
| Retired Devon engineer, Rustboro, `MAP_RUSTBORO_CITY_HOUSE4` | His first Ball never shut; the test Pokémon wandered off, yet stones turn up on his doorstep | **The Ball That Wouldn't Close** [Side]: follow the trail of stones over Route 116 to an old Nosepass, and decide with it whether it comes home. Reward: an evolution stone |
| Old woman, Slateport, `MAP_SLATEPORT_CITY_HOUSE2` | Her brother wrote from sea in bottles; number 4 washed up last week | **Letters in Bottles** [Side]: find letters 1 to 3 on three beaches (Dewford, Route 109, Route 104); read in order, they tell where he settled |
| Hiding boy, Route 101, west clearing (2,24) | He has been hiding since morning and thinks he is winning | **Still Hiding** [Side, early]: his friends in Oldale forgot the game; bring them back, or be the one who finds him |
| Sketching girl, Route 102, by the pond (39,5) | Every Pokémon dives before she can draw it | **The Pond Sketchbook** [Request, repeats]: show her a Pokémon that lives in or by water, a new one each time |
| Hermit, Mauville, `MAP_MAUVILLE_CITY_HOUSE3`, reached only by Route 118's hidden channel | He can't believe anyone found him. He counts the waves; last night one went by the wrong way | **The Wave That Went Back** [Side, hidden]: something large crosses the bay at night against the tide; watch from the islet with him and find out what it is looking for |

### Full drafts (2026-12-28): built 2026-12-28

**Built** (user: "build all five as drafted"), flow 85 and ROADMAP G25-d. What changed while building: the hermit's TM became a Splash Plate, the Nosepass joins under rule P-2, the Big Pearl shows every night after the quest. Not playtested.

Claude's drafts of the five ideas above, in the QUEST_HANDOFF format. **Nothing here is decided**: titles, lines,
places and rewards are suggestions. Spots marked "pick when building" are chosen with `layout_check` and a look at
the map. Every new object uses an existing sprite unless it says otherwise.

```
QUEST: Still hiding   [Side]   id: QUEST_STILL_HIDING
Log line: A boy on ROUTE 101 has been hiding all day.
Description: A boy in ROUTE 101's west clearing is sure he's winning at hide-and-seek. Nobody has come looking
  for him since the morning.
In the log: hidden until it starts
Giver: existing NPC, the hiding boy (Route 101, 2,24)
Unlocks when: the player has their first POKéMON (FLAG_SYS_POKEMON_GET)
Pausable: no   Can fail: no   Repeat: once

Stage 1: Find the other players in OLDALE TOWN
  Where: Oldale Town, a new NPC: a girl (sprite LITTLE_GIRL) by the POKéMON MART, sitting on the fence
  Succeeds when: talk to her
  Cutscene "Forgotten":
    1. girl says: "Hide-and-seek? With TIMMY?
                   ...Oh no. That was this MORNING.
                   We went home for lunch and
                   forgot all about him!"
    2. girl shows emote "!"
    3. girl says: "Is he still hiding?! I'll go and
                   find him. Don't tell him where
                   I'm coming from!"
    4. girl walks off north (to the route), disappears
  Then: moves the quest to stage 2

Stage 2: Go back to the hiding boy
  Where: Route 101, 2,24
  Succeeds when: the cutscene below ends (plays when the player comes within 3 tiles of the boy)
  Cutscene "Found you":
    1. the girl walks in from the east and stops beside the bush, the boy shows emote "!"
    2. girl says: "FOUND YOU!"
    3. boy says: "Aww! ...Wait. You only found me
                  because {PLAYER} told you!
                  That means I WON, right?"
    4. girl says: "...Fine. You won. You win a
                  whole day of hiding."
    5. boy says (to the player): "Here, a prize for my helper!
                  It's what I use to sneak away
                  from wild POKéMON!"
    6. gives SMOKE BALL
    7. both walk off east together, disappear
Rewards: SMOKE BALL
Notes: The boy's name, TIMMY, is only said by the girl. Before the quest the boy keeps his opening line.
```

```
QUEST: The pond sketchbook   [Request]   id: QUEST_POND_SKETCHBOOK
Log line: Show the artist on ROUTE 102 a POKéMON of the water.
Description: A girl by ROUTE 102's pond is drawing every POKéMON that lives in or by the water, but they all dive
  before she can draw them. One that sits still with its trainer would do.
In the log: hidden until it starts
Giver: existing NPC, the sketching girl (Route 102, 39,5)
Unlocks when: always (her talk)
Pausable: no   Can fail: no   Repeat: daily (one page a day)
Fetch form: show a POKéMON in the party; she asks for the next one on her list, in order

Her list (12 pages; a new var keeps the page): LOTAD, MARILL, SURSKIT, WINGULL, GOLDEEN, MAGIKARP, CORPHISH,
  BARBOACH, TENTACOOL, WAILMER, CLAMPERL, LUVDISC
  (note: all catchable in Hoenn; any member of the family counts, so a LOMBRE is a fine LOTAD)

Stage 1: Show her a {SPECIES}
  Where: Route 102, by the pond
  Succeeds when: talk to her with that POKéMON (or its family) in the party
  Cutscene "Hold still":
    1. girl says: "Oh! A {SPECIES}! Can it stay
                   right there? Just like that!"
    2. sound effect (pencil scratch: SE_BALL_TRAY_ENTER or similar), screen fades a little and back
    3. girl says: "Done! Page {N}! Here, for sitting
                   so nicely."
    4. gives 1 NET BALL (odd pages) or 1 DIVE BALL (even pages)
  Then: the request is done for today; tomorrow she asks for the next page
  After page 12 (once):
    girl says: "My book is full! No more ripples!
                ...The POKéMON who taught me to
                draw would love you. Take her EGG."
    gives an EGG: SMEARGLE (Lv1 when hatched)
Rewards: NET BALL or DIVE BALL a page; a SMEARGLE EGG at the end
Notes: Nuzlocke: the egg is a gift, so it uses Route 102's area if that is still free (N-2).
```

```
QUEST: The ball that wouldn't close   [Side]   id: QUEST_OPEN_BALL
Log line: Where do the stones on the old engineer's doorstep come from?
Description: A retired DEVON engineer in RUSTBORO built his first POKé BALL thirty-one years ago. It never shut,
  and the POKéMON he tested it on wandered off. Yet pretty stones keep turning up on his doorstep.
In the log: hidden until it starts
Giver: existing NPC, the engineer (Rustboro City House 4)
Unlocks when: 1st badge (FLAG_BADGE01_GET)
Pausable: no   Can fail: no   Repeat: once

Stage 1: Follow the trail of stones on ROUTE 116
  Where: Route 116, three small grey stones (new objects, sprite BREAKABLE_ROCK at a smaller look, or a new 16x16
    pebble), each a few screens further east (pick when building)
  Succeeds when: examine all three
  Each stone says: "A smooth little stone. Its point
                    faces north..." (the third: "...There's a trail of them,
                    leading north into the grass.")
  note: Nosepass's nose always points north; that is the hint
  Then: moves the quest to stage 2

Stage 2: Find what leaves the stones
  Where: Route 116, a quiet dead end north of the third stone (pick when building)
  Succeeds when: the cutscene below ends
  Cutscene "The compass":
    1. an old NOSEPASS (map object, overworld POKéMON sprite) faces north beside a cracked, open POKé BALL
    2. player examines the ball: "An old POKé BALL. It can't close.
                                  There's a DEVON mark from long ago."
    3. NOSEPASS turns to the player, its cry
    4. screen says: "The NOSEPASS seems to be waiting
                     for something..."
    5. a choice: "Take it home to the engineer" / "Let it choose"
       Take it home: NOSEPASS follows the player (it disappears here; it is in the engineer's house next visit)
       Let it choose: NOSEPASS looks at the ball, then at the player. It nudges the ball to the player's feet:
         it joins the player (a gift: NOSEPASS Lv18, its old ball shown as a POKé BALL, holding a HARD STONE)
  Then: moves the quest to stage 3

Stage 3: Tell the engineer
  Where: Rustboro City House 4
  Succeeds when: talk to him
  If it came home: "...My first POKéMON. You came back.
                    And all those stones were you,
                    bringing me presents."
                   He gives one stone of the player's choice: FIRE STONE, WATER STONE or THUNDER STONE
  If it chose the player: "It chose you? Ha! Then my ball
                    finally did its job.
                    Here, the stones it left me.
                    Its trainer should have one."
                   Same choice of stone
Rewards: a FIRE, WATER or THUNDER STONE (player's choice); maybe NOSEPASS
Notes: Nuzlocke: the NOSEPASS gift uses Route 116's area (N-2); if that area is used, "Let it choose" ends with it
  going home anyway.
```

```
QUEST: Letters in bottles   [Side]   id: QUEST_BOTTLE_LETTERS
Log line: An old woman's brother wrote to her in bottles.
Description: An old woman in SLATEPORT's harbor row got letter number 4 from her brother, washed up last week.
  Numbers 1 to 3 must be on some beach. Read in order, they may tell where he went.
In the log: hidden until it starts
Giver: existing NPC, the old woman (Slateport City House 2)
Unlocks when: always (her talk)
Pausable: no   Can fail: no   Repeat: once

While stages 1-3 run: a bottle twinkles on three beaches (the Mega Stone twinkle sprite, G19-j), each picked up once
  and kept as a key item, LETTER 1 to 3, until handed over:
  - Dewford Town, the south beach (pick when building)
  - Route 109, the beach east of the Seashore House
  - Route 104, the south beach by Mr. BRINEY's cottage

Stage 1: Find the bottles on the beaches (0/3)
  Succeeds when: all three picked up, in any order
  Each says, picked up: "{PLAYER} found a bottle! There's a
                         letter inside, number {N}."
Stage 2: Bring the letters to the old woman
  Succeeds when: talk to her
  Cutscene "Read in order":
    1. woman says: "One... two... three. In order.
                    'Dear sister. The sea is wide.'
                    'I have found a town that floats.'
                    'I am staying. Come if you can.'"
    2. woman says: "A town that floats... PACIFIDLOG!
                    These old legs can't go to sea.
                    Would you find him for me?"
    3. gives MYSTIC WATER
  Then: moves the quest to stage 3
Stage 3: Find her brother in PACIFIDLOG TOWN
  Where: Pacifidlog Town, a new NPC, an old man (sprite OLD_MAN) on the dock of the west house (pick when building)
  Succeeds when: talk to him
  Cutscene "Number five":
    1. old man says: "My sister? She got them?
                      I threw the last one sixty years
                      ago. I thought the sea took them."
    2. old man says: "Take this one back to her. I
                      wrote it today."
    3. gives LETTER 5 (key item)
Stage 4: Bring letter 5 home
  Where: Slateport City House 2
  Succeeds when: talk to the old woman
    woman says: "...He wrote back. After sixty years.
                 Thank you, child. Here, he'd want
                 a sailor to have this."
    gives 3 RARE CANDY (Claude's suggestion; or a TM of the user's choice)
Rewards: MYSTIC WATER; 3 RARE CANDY
Notes: Pacifidlog needs Surf (5th badge), so the quest stays open a long time; that is fine for a Side
  quest. The letters are key items removed at stage 2 and 4.
```

```
QUEST: The wave that went back   [Side]   id: QUEST_WRONG_WAVE
Log line: The hermit's waves are going the wrong way.
Description: A hermit lives in MAUVILLE's yellow building, reached only by ROUTE 118's hidden channel. He has counted
  the waves for eleven years. Last night, one went by the wrong way.
In the log: hidden until it starts
Giver: existing NPC, the hermit (Mauville City House 3)
Unlocks when: always (his talk)
Pausable: no   Can fail: no   Repeat: once

Stage 1: Watch the bay from the islet at night
  Where: Route 118, the empty islet (42,12 is its kept spot)
  Succeeds when: stand on the islet at night (8 PM to 4 AM: the timeOfDay "night" condition)
  Cutscene "Against the tide" (plays on stepping onto the islet at night):
    1. screen shakes (small), sound effect (a big splash)
    2. a WAILORD (map object, its follower sprite) rises in the bay south of the islet, moving west against the
       waves, slowly
    3. WAILORD's cry, it turns toward the hidden channel, then sinks (disappears)
    4. screen says: "It's searching for something
                     near the hidden channel..."
  Then: moves the quest to stage 2
Stage 2: Search the hidden channel
  Where: Route 118's hidden channel south of the rocks (pick a nook when building)
  Succeeds when: talk to the stuck WAILMER
  Cutscene "Small and stuck":
    1. a WAILMER (map object) lies wedged between two rocks, its cry (weak)
    2. screen says: "A WAILMER is stuck between the
                     rocks! It's too heavy to move..."
    3. with a party POKéMON that can use STRENGTH (inherent HMs): "{MON} pushed the
       rocks apart!"; otherwise: "Maybe a strong POKéMON could
                               push these rocks..." (stage stays)
    4. WAILMER swims out south, disappears; far away WAILORD's cry
  Then: moves the quest to stage 3
Stage 3: Tell the hermit
  Where: Mauville City House 3
  Succeeds when: talk to him
    hermit says: "A WAILORD looking for its calf?
                  So that's why the waves ran wrong!
                  ...Eleven years, and that was the
                  most exciting night of them all."
    gives TM (Claude's pick: a Water TM the player can't get earlier, e.g. Water Pulse, if that suits the TM list)
  And: the next night, a BIG PEARL lies on the islet (42,12): the WAILORD's thanks (a one-time item ball)
Rewards: a Water TM; a BIG PEARL on the islet
Notes: Route 118's bay needs Surf (5th badge); Strength (4th badge) is there by then.
```

---

## 7. Legendary quests: the Regis, the birds and Lugia (G19-k)

Drafted 2026-12-27 from the user's request, **no code yet**. Build them when the mechanics in **"Build when ready"** below are in
the game. The user's words are in ROADMAP G19-k. Lines marked *Claude* are suggestions and can be changed.

### Build when ready

| Needs | For | State 2026-12-27 |
|---|---|---|
| **B1. Soaring encounters:** a Pokémon that flies a loop on the soaring map in its season; flying into it starts a wild battle, and after the battle the player is back in the air | 7c, then 7d | built for the birds (G19-r) and Lugia (G19-s), 2026-12-29 |
| **B2. Area F of the hidden map:** a small island there, made with `mapedit`, with a landing spot (G25-g, G25-h) | 7a, then 7b | built 2026-12-28 (`PacifidlogLilycoveRock`, `AtlasLair`; G25-l) |
| Regigigas, Regieleki and Regidrago families switched on (`P_FAMILY_*` in `include/config/species_enabled.h`; Gen 4 and Gen 8 are off) | 7a, 7b | small, done when building |
| A special that checks the party for the puzzle (7a, stage 3) | 7a | small, done when building |
| A cave on Route 134 whose door opens only in a thunderstorm, plus the cave map (`mapedit`) | 7b | small, needs nothing new: the seasons' storms are built (G27-f) |
| Lugia's large sprite swimming underwater (taken from its Surf mount or follower art) | 7d | small |

**Build order:**
- When B2 is done, build 7a and 7b.
- When B1 is done, build 7c and then 7d.

The quest engine already has the conditions needed: "Pokédex caught", flags, "on map" and pop-ups (flow 85).

### 7a. Atlas' Lair (Regigigas)

**Built 2026-12-28** (not playtested): the island and lair by the soaring session, the log entry `QUEST_REGIGIGAS` (flow 85). As drafted; stage 1 finishes when the rock gives way on landing, stage 2 on the wall's first reading.

```
QUEST: Atlas' Lair   [Side]   id: QUEST_REGIGIGAS
Log line: Something old sleeps on a lone island.
Description: REGIROCK, REGICE and REGISTEEL were made by a giant older than HOENN. With all three
  found, an island far out at sea, where no road goes, has opened up.
In the log: hidden until it starts
Giver: none (starts on its own, with the NEW QUEST pop-up)
Unlocks when: all of: Pokédex caught REGIROCK, REGICE and REGISTEEL
  note: the moment the third one is caught. Emerald's Regi caves and the Sealed Chamber stay as they are.
Pausable: no   Can fail: no   Repeat: once
Fetch form: none

Stage 1: Find the island no road reaches
  Where: area F of the hidden map (the sea south of Routes 118 and 121), a small island with a cave
    mouth. It's reached only by soaring (a "???" landing, G25-g).
  Succeeds when: player lands on the island
  Before the quest: the island can be visited, but the cave mouth is solid rock with braille on it:
    "THREE CHILDREN SLEEP IN SAND, ICE AND STONE. FIND THEM."
  Cutscene "The rock gives way" (first landing while stage 1 runs):
    1. screen shakes, sound effect SE_M_STRENGTH
    2. screen says: "The rock face crumbled away...

                     A cave entrance appeared!"
    3. the cave mouth opens (metatiles change, a flag keeps it open)
  Then: moves the quest to stage 2

Stage 2: Read the wall in the first room
  Where: the island cave, first room (built like Emerald's Regi caves)
  Succeeds when: player reads the braille wall at the back of the room
  Braille (the same words in every run, Nuzlocke included):
    "BRING HIS THREE CHILDREN AND THREE WHO HAVE FALLEN. THEN THE FATHER WILL APPEAR."
    note: in a Nuzlocke run the fallen are gone, so their slots are empty (stage 3)
  Then: moves the quest to stage 3

Stage 3: Bring the three Regis, and three who have fallen
  Where: same wall
  Succeeds when: player reads the wall with this party:
    normal run: 6 Pokémon. REGIROCK, REGICE and REGISTEEL, not fainted, plus 3 fainted Pokémon (no Eggs)
    Nuzlocke run: exactly 3 Pokémon, REGIROCK, REGICE and REGISTEEL, and the other 3 slots empty (user, 2026-12-27)
  Wrong party: the wall's braille is shown again, nothing else happens
  Cutscene "The father appears":
    1. REGIROCK, REGICE and REGISTEEL cries, one after another
    2. screen shakes (long), sound effect SE_M_EARTHQUAKE
    3. the wall slides open into a second room
    4. REGIGIGAS appears in the middle of the second room, its cry
  Then: moves the quest to stage 4

Stage 4: Face REGIGIGAS
  Where: the island cave, second room
  Succeeds when: catch (or defeat) ENC_REGIGIGAS
Rewards: Regigigas (if caught)

ENCOUNTER: Regigigas   [static]   id: ENC_REGIGIGAS
Regigigas Lv70 *Claude*, in the second room, facing down
Appears when: QUEST_REGIGIGAS stage 4; after: until caught (a defeat: back after 500 steps, like Rayquaza)
Set: its own level-up moves at Lv70 (Crush Grip included), unless the user sets one in the placer
  note: Slow Start makes it slow for its first five turns, as in the games
Battle: catchable y, can run y; a normal static under N-11 (the island is its own area *Claude*)
Text: (its cry)
```

A second, smaller braille wall in the first room starts 7b (the "forgotten" Regis are an optional part of
Regigigas's story).

### 7b. The Forgotten Regis (Regieleki and Regidrago)

**Built 2026-12-29** (not playtested): scenes by the soaring session (ROADMAP G19-q), the log entry `QUEST_REGI_FORGOTTEN` (flow 85). It starts on reading the small braille plate; stage 2 ends when the storm's hunt ends, so outside a Nuzlocke run both must be caught (a defeated one comes back).

```
QUEST: The Forgotten Regis   [Side]   id: QUEST_REGI_FORGOTTEN
Log line: Two lost Regis wake in the storm.
Description: The giant made two more children, then lost them: one of lightning and one of dragons.
  They wait where the sea runs fast, and wake only in a thunderstorm.
In the log: hidden until it starts
Giver: none: reading the small braille wall in the first room of the island cave (7a) starts it
  Braille: "TWO MORE WERE LOST. ONE OF LIGHTNING, ONE OF DRAGONS. THEY WAIT WHERE THE SEA RUNS FAST,
    AND WAKE IN THE STORM."
Unlocks when: QUEST_REGIGIGAS reached stage 2 (the cave is open); Regigigas doesn't have to be caught
Pausable: no   Can fail: no   Repeat: once
Fetch form: none

Stage 1: Find the cave in the fast water by SLATEPORT
  Where: Route 134 (the currents east of Slateport), a new rock with a cave mouth, away from the
    strongest current so the player can stop beside it
  Succeeds when: player enters the cave
  Clear weather: the mouth is a cracked rock. Text: "A crack runs through the rock. It's sealed tight."
  Thunderstorm on Route 134: the mouth is open
  Cutscene "Lightning shows the way" (the first time the player is on Route 134 in a storm while stage 1 runs):
    1. screen white flash, sound effect SE_THUNDER
    2. camera moves to the rock, the crack lights up and opens, camera moves back
    3. screen says: "The lightning lit up a passage
                     in the rock!"
  Then: moves the quest to stage 2

Stage 2: Wake the forgotten Regis
  Where: the new cave, two chambers (REGIELEKI east, REGIDRAGO west *Claude*)
  Succeeds when: catch (or defeat) both ENC_REGIELEKI and ENC_REGIDRAGO, in any order
Rewards: Regieleki and Regidrago (if caught)

ENCOUNTER: Regieleki   [static]   id: ENC_REGIELEKI
Regieleki Lv70 *Claude*, east chamber, facing down
Appears when: QUEST_REGI_FORGOTTEN stage 1 or 2; after: until caught (a defeat: back after 500 steps)
Set: its own level-up moves at Lv70 unless the user sets one
Battle: catchable y, can run y; normal static under N-11 (the cave is one area *Claude*: only the first of the two is catchable in a Nuzlocke run)

ENCOUNTER: Regidrago   [static]   id: ENC_REGIDRAGO
Regidrago Lv70 *Claude*, west chamber; the same rules as Regieleki
```

### 7c. Wings of the Seasons (the Kanto birds)

**Built 2026-12-29** (not playtested): the birds in the air (G19-r, `src/jade_soar.c`, flow 60). The log entry `QUEST_LEGEND_BIRDS` is built too (2026-12-29, flow 85): it ends on `JadeSoar_IsBirdDone` for all three, not the Pokédex. A bird done for good (caught, or defeated in a Nuzlocke run) is `JadeSoar_IsBirdDone(species)`; "Pokédex caught" would also count a Galarian form from Artisan Cave.

```
QUEST: Wings of the Seasons   [Side]   id: QUEST_LEGEND_BIRDS
Log line: Three legendary birds circle the skies.
Description: Sailors and pilots speak of three great birds that fly over HOENN, each in its own
  season: ARTICUNO in winter, MOLTRES in summer and ZAPDOS in autumn.
In the log: visible from the start (user, 2026-12-27)
Giver: none (starts on its own when the player first becomes Champion, with the NEW QUEST pop-up)
Unlocks when: first Hall of Fame entry
Pausable: no   Can fail: no   Repeat: once
Fetch form: none

Stage 1: Catch ARTICUNO, ZAPDOS and MOLTRES
  Where: the soaring map (Eon Flute)
  Objectives in the log:
    ARTICUNO: winter skies over SHOAL CAVE *Claude*
    MOLTRES: summer skies over MT. CHIMNEY *Claude*
    ZAPDOS: autumn skies over NEW MAUVILLE *Claude*
  Succeeds when: Pokédex caught ARTICUNO, ZAPDOS and MOLTRES
  In the air: during its season, after the first championship (all three, user 2026-12-27), the bird flies
    a loop around its landmark with its shadow on the ground. Flying into it starts the battle (B1).
    Out of season, the sky is empty there.
  Cutscene "A cry in the sky" (first flight in a bird's season while it isn't caught):
    1. the bird's cry, the camera stays on the player
    2. screen says: "A cry rang out across the sky..."
Rewards: the three birds (if caught)

ENCOUNTERS: Articuno, Zapdos, Moltres   [soaring]   ids: ENC_SKY_ARTICUNO, ENC_SKY_ZAPDOS, ENC_SKY_MOLTRES
Levels and moves: Lv60 (user, 2026-12-27; it was Lv50 in the placer); the user's moves: Articuno with Calm Mind, Zapdos with Hurricane, Moltres with Eruption
Appear when: its season, after the first championship; after: until caught (a defeat: back after 500 steps *Claude*, still only in its season)
Battle: catchable y, can run y; the sky over each landmark is its own area under N-11 *Claude*
Moved from: Articuno's static in Shoal Cave's ice room, Zapdos's on Route 133, Moltres's on Mt. Chimney (removed from placements.json)
```

The Galarian birds stay in Artisan Cave, as they are now. They are not part of this quest and don't count for 7d
(user, 2026-12-27).

### 7d. The Guardian of the Seas (Lugia)

**Built 2026-12-29** (not playtested): G19-s, `src/jade_lugia.c`, `data/maps/Underwater_Route126`. The log entry `QUEST_LUGIA` is built too (2026-12-29, flow 85): it starts on `FLAG_JADE_LUGIA_STIRRED`, so its NEW QUEST pop-up follows the note in the sky. It unlocks on `JadeLugia_HasAwoken()` (`JadeSoar_IsBirdDone` for all three, not the Pokédex); the note shows in the sky on the next flight (`FLAG_JADE_LUGIA_STIRRED`); stage 1 ends on `FLAG_JADE_LUGIA_SHADOW_SEEN`; stage 2 on `FLAG_JADE_DEFEATED_LUGIA` (caught or defeated), for good with `JadeTheta_IsLegendDone(SPECIES_LUGIA)` (caught, or defeated in a Nuzlocke run). `JadeLugia_GetState()` gives the whole state (asleep, shadow due, in the trench, gone).

```
QUEST: The Guardian of the Seas   [Side]   id: QUEST_LUGIA
Log line: Something answers the birds from the deep.
Description: When the three birds fight, the guardian of the seas rises to calm them. Divers near
  SOOTOPOLIS say a huge silver shadow has been seen under the waves.
In the log: hidden until it starts
Giver: none (starts on its own, with the NEW QUEST pop-up)
Unlocks when: Pokédex caught ARTICUNO, ZAPDOS and MOLTRES (the Kanto trio only, user 2026-12-27)
  note: just after the third catch: "Far below the waves, something / answered the birds' cries..."
Pausable: no   Can fail: no   Repeat: once
Fetch form: none

Stage 1: Dive near SOOTOPOLIS and look for the guardian
  Where: Underwater Route 126, around Sootopolis's walls
  Succeeds when: player dives on Route 126
  Cutscene "A shadow in the deep" (first dive while stage 1 runs):
    1. the screen trembles a little, a low sound
    2. a huge dark shape (Lugia's sprite, darkened) glides over the player and away to a trench *Claude*
    3. screen says: "Something enormous swam past...!"
  Then: moves the quest to stage 2

Stage 2: Follow the shadow
  Where: a dead-end trench on Underwater Route 126, between seaweed *Claude*
  Succeeds when: catch (or defeat) ENC_LUGIA
  Cutscene "The guardian" (stepping into the trench):
    1. LUGIA rests in the trench and turns to face the player, its cry
    2. battle: ENC_LUGIA
Rewards: Lugia (if caught)

ENCOUNTER: Lugia   [static]   id: ENC_LUGIA
Lugia Lv70 *Claude*, in the trench
Appears when: QUEST_LUGIA stage 2; after: until caught (a defeat: back after 500 steps)
Set: its own level-up moves at Lv70 unless the user sets one
Battle: catchable y, can run y; normal static under N-11 (Underwater Route 126's area)
```

### Settled (user, 2026-12-27: "go with your suggestions, birds Lv60")

- **Names:** the island's "???" name follows G25-g (the two nearest towns plus what it is), and so does the Route 134 cave.
  The Regigigas quest is called **Atlas' Lair** (user).
- **Thunderstorms:** while 7b is active, Route 134's 1-in-3 autumn weather is always a thunderstorm (outside autumn, no storm).
- **Levels:** Lv70 for Regigigas, Regieleki, Regidrago and Lugia; **the birds Lv60**.
- **A defeat** brings the legendary back after 500 steps (the birds only in their season).
- **Places that lose a bird:** Shoal Cave's ice room, Route 133 and Mt. Chimney's summit are left empty.
- **Pokédex caught:** a Regi or bird that was traded in counts toward unlocking.
- Claude's other picks stand: the bird landmarks (Shoal Cave, Mt. Chimney, New Mauville), each place its own Nuzlocke area,
  Regieleki east and Regidrago west.

---

## 8. Rogue reports that repeat (G19-l)

Drafted 2026-12-28 from the user's request; the user took all of Claude's suggestions ("go with your suggestions") and
asked for the engine. **Built 2026-12-28** (KNOWLEDGE "Rogue reports that repeat", `play --rogues`), not playtested. The
user's words and answers are in ROADMAP G19-l.

What the build does differently from the draft below (Claude's choices, open to change):
- The Thousand-Year Tree isn't built yet, so the reports start as soon as the player holds the title. When the Tree is
  built, it comes first.
- The sea spot is Routes 129 to 131.
- The spawn tiles are in `src/data/jade_rogue_spots.h`, each with an object in its map, not on the placer.
- Open reports don't pause when the title is lost: the rogue stays and can still be stopped. Only new reports wait for the title.
- An item that doesn't fit in the bag is lost, with the bag's usual message.

### How it works

- **Who reports:** every rogue quest is reported by **Prof. Birch, through a PokéNav call**, only while the player holds the
  champion title. This includes The Thousand-Year Tree (§2), whose report becomes a Birch call (user). The Sleepless Woods (§3)
  was already Birch's.
- **Order:** The Thousand-Year Tree is the first report after the title. After that, the reports come from the 9 spots below,
  forever *Claude*.
- **Open reports:** at most 2 at once (G19-c), never 2 at the same spot. A new report arrives 500 to 1,000 steps after a slot
  frees *Claude*. While the player doesn't hold the title, no new reports arrive; open ones stay in the log (paused).
- **Picking a report:** first a spot, then one of its 10 rogues at random. Each spot has 1 tier I, 3 tier II, 3 tier III and
  3 tier IV, so tier I comes 1 time in 10 and each other tier 3 in 10.
- **Tiers:** **I is the strongest** and IV the weakest (user, 2026-12-28). They are the rogue's own difficulty, the same in every
  game mode; the game difficulty is added on top.
- **In the log:** one repeatable quest per spot, "Rogue report: <spot>", under Main (champion duties, G19-c). The objective
  names the species and its tier: "Stop the rogue TYRANITAR (I)".
- **On the map:** the rogue stands on one of its spot's 2 or 3 spawn tiles (Claude picks them; the user can move them in the
  placer). It uses its follower sprite with a pulsing aura *Claude*. Talking to it or touching it starts the battle.
- **Battle:** a wild battle with the totem aura and boosts (never called "totem", G19-c), music MUS_C_VS_LEGEND_BEAST (G19-d).
  **It can be caught** (user, 2026-12-28): catching it ends the report with the same rewards as a defeat. Running or whiting out
  leaves the report open and the rogue in place. Nuzlocke: N-11, so the rogue is the spot's area encounter and can only be
  caught while that area is still open.

### Levels, boosts and rewards *Claude*

| Tier | Level (Normal) | Boost | Dropped on the spot | Birch sends |
|---|---|---|---|---|
| IV | 55 | +1 to one stat | 3 Exp. Candy S, 1 common item | ₽3,000 |
| III | 60 | +1 to two stats | 3 Exp. Candy M, 1 mid item, a mint 1 time in 4 | ₽6,000 |
| II | 65 | +1 to three stats | 2 Exp. Candy L, 1 high item, 1 mint | ₽10,000 |
| I | 70 | +1 to all five stats | 2 Exp. Candy XL, 1 top item, 2 mints | ₽20,000 |

- **Game difficulty:** levels are Easy -5, Hard +5 and Radical +10. Candies and money are Easy x0.5, Hard x1.5 and Radical x2, rounded
  up. Items and mints stay the same.
- **Item pools:**
  - common: Hyper Potion x3, Full Restore, Max Repel x3, Ultra Ball x5 or Stardust x3
  - mid: PP Up, Rare Candy, Max Revive, Star Piece or Big Pearl
  - high: PP Max, Ability Capsule, Bottle Cap or Big Nugget
  - top: Gold Bottle Cap, Ability Patch or Comet Shard
- **Mints:** a random one of the 21.
- **Birch's money call:** comes right after the battle: "Thanks, CHAMPION! The League sent a reward: ₽X."

### The 9 spots and their rogues

1. **Route 111's desert** (sandstorm)
   - I: Tyranitar
   - II: Flygon, Rhyperior, Gliscor
   - III: Cacturne, Claydol, Sandslash
   - IV: Dugtrio, Marowak, Golem
2. **Fiery Path and Jagged Pass**
   - I: Arcanine
   - II: Magmortar, Camerupt, Houndoom
   - III: Torkoal, Magcargo, Ninetales
   - IV: Rapidash, Weezing, Flareon
3. **Route 119's jungle and river**
   - I: Kleavor
   - II: Heracross, Scizor, Tangrowth
   - III: Yanmega, Breloom, Tropius
   - IV: Ludicolo, Venomoth, Ninjask
4. **Mt. Pyre** (inside and on the summit)
   - I: Gengar
   - II: Dusknoir, Mismagius, Banette
   - III: Honchkrow, Alolan Marowak, Cursola
   - IV: Dusclops, Chimecho, Hypno
5. **Shoal Cave and Route 125**
   - I: Mamoswine
   - II: Weavile, Froslass, Lapras
   - III: Walrein, Glalie, Cloyster
   - IV: Dewgong, Jynx, Delibird
6. **Victory Road**
   - I: Metagross
   - II: Machamp, Annihilape, Ursaluna
   - III: Gallade, Medicham, Sneasler
   - IV: Hariyama, Exploud, Crobat
7. **The open sea, Routes 128 to 131** (the rogue swims; it is met while surfing)
   - I: Milotic
   - II: Kingdra, Sharpedo, Starmie
   - III: Wailord, Lanturn, Tentacruel
   - IV: Pelipper, Mantine, Overqwil
8. **Granite Cave and Route 106** (the fossil beds)
   - I: Aggron
   - II: Steelix, Kabutops, Aerodactyl
   - III: Omastar, Armaldo, Cradily
   - IV: Sableye, Mawile, Probopass
9. **New Mauville and Route 110** (the power plant)
   - I: Electivire
   - II: Magnezone, Ampharos, Porygon-Z
   - III: Manectric, Jolteon, Alolan Raichu
   - IV: Electrode, Magneton, Minun

Notes on the lists:
- No Pokémon appears twice.
- No legendaries, and none of the story's own rogues and quest Pokémon: Shiftry, Vigoroth, Absol, Zorua.
- Every species is in Jade's pool. Moves: each rogue's own level-up moves at its level, unless the user sets one *Claude*.

### What has to be built

- **The rogue engine:** the totem aura and boosts, the battle rules, and a rogue standing on the map. The Sleepless Woods and The
  Thousand-Year Tree need the same thing.
- **Birch's report calls** (G19-h: they ring anywhere) and the reward call.
- **A random rogue report:** a spot and a rogue picked at random, the quest's text filled in from them, and a repeatable Main quest.
- **Save:** a few bytes for the 2 open reports: spot, rogue and spawn tile each. Much less than a full quest slot.

## 9. More legendaries: Ho-Oh, Celebi and Jirachi (drafts, 2026-12-29)

9a, 9b and 9c built 2026-12-29 (not playtested). The user wrote the Ho-Oh story (9a). The user picked the Celebi and Jirachi hints (9b, 9c) from Claude's list.
Lines marked *Claude* are Claude's suggestions, waiting for the user's word.

### What exists and what is missing (checked 2026-12-29)

| Needed | State |
|---|---|
| Ho-Oh: species on (`P_GEN_2_POKEMON`), cry, overworld sprite (`graphics/pokemon/ho_oh/overworld.png`) | exists |
| Skitty's cry, played faint (`CRY_MODE_WEAK`) | exists |
| Sacred Ash (`ITEM_SACRED_ASH`, vanilla, with an icon) | exists |
| Rainbow Wing | **missing**: it isn't an item in the expansion. A new key item with its own Emerald-style icon (`item_icon.py`), or only a sprite on the ground if the player never holds it |
| The Pokéfan (`OBJ_EVENT_GFX_POKEFAN_M`) | exists |
| Mt. Pyre's summit with the old couple and the orbs, and the graves inside | exists; the couple can hide for the scene behind a flag |
| The three beasts' caught flags: Entei `FLAG_JADE_STATIC_14_CAUGHT`, Raikou `_15_`, Suicune `_17_` | exist. The numbers come from `placements apply`, so the check reads them from there |
| **Mt. Chimney's summit**: a new hidden map above the crater, made with `mapedit` and checked with `layout_check` | **missing** |
| A "beaten, not caught" flag for the static legendaries | **missing**: the statics only keep CAUGHT and HIDE, and HIDE is set from the start. `placements apply` writes the scripts, so it would gain a BEATEN flag |

### 9a. The Rainbow Wing (Ho-Oh)

**Built 2026-12-29** (not playtested): `QUEST_HO_OH`, `data/scripts/jade_rainbow_wing.inc`, `play --rainbow`; flow 85.

QUEST: The Rainbow Wing   [Side]   id: QUEST_HO_OH
Unlocks: Entei, Raikou and Suicune all caught (a new custom check, like the Regis').
Giver: the Pokéfan. He waits outside Lavaridge's Pokémon Center, the nearest town to Mt. Chimney (user).

1. **"Ho-Oh is mine to find."** You meet him after catching the three beasts. He knows the old story: the beasts were brought
   back from the ashes by a rainbow-coloured bird. He wants Ho-Oh, but won't say why, and is short with the player.
   He says the bird was last seen at the top of Mt. Chimney. Stage: "Race the POKéFAN to the top of MT. CHIMNEY".
2. **The race.** On Mt. Chimney he dashes up a new path past the crater to the summit (the new map). However the player
   climbs, he is at the top first: the story needs him to win (no timer).
3. **Chimney's summit.** No Ho-Oh, only a Rainbow Wing shining on the rock. He grabs it ("I got here first, so it's mine").
   When the player steps up, **he battles** (user): a team that isn't a trainer's and has no plan, to show the
   helplessness and despair of grief. Two Pokémon at about the third gym's level, picked by Claude (user):
   - **Azurill Lv21**: Splash, Charm, Water Sport, Helping Hand. Helping Hand fails in a single battle because there is
     no partner: it was Skitty's partner move in their double battles.
   - **Whismur Lv22**: Howl, Screech, Supersonic, Astonish. Mostly wailing; only Astonish hurts.

   All of these are level-up moves at those levels (gamedata.json). Trainer class Pokéfan; the lines and the reward money
   are *Claude*. He loses and runs off with the wing anyway *Claude*: "I don't care! I'll call it at the top of MT. PYRE!"
   Stage: "Go to the summit of MT. PYRE".
4. **Mt. Pyre's summit.** The old couple and their orbs are hidden for the scene. He holds up the wing; a rainbow flash fills
   the sky, then Ho-Oh lands with its cry. Now he tells the truth: he wants his Skitty back. It died a few months ago.
   Ho-Oh lets out a low, sad cry. The text tells the player it can save the weak and the dying, never the dead. It leaves
   Sacred Ash at his feet and flies off. He stands there without a word. The screen fades to black.
5. **The grave.** Back inside Mt. Pyre, the player stands beside him at one of the graves. He sprinkles the ash, which
   sparkles. The music stops. After two or three seconds of silence comes a faint Skitty cry, and he smiles. The scene
   ends and he walks away without a word. Quest done.

Settled (user, 2026-12-29):
- **The grave is on Mt. Pyre 2F.** The woman there, who already mourns "my darling SKITTY" in vanilla, is his mother.
  It is the same Skitty. The grave scene happens beside her, and her line changes after the quest (*Claude* for the text).
- **Ho-Oh in the sky.** After the grave scene he gives the player the Rainbow Wing, a new key item with its own icon
  ("It brought me here. Maybe it'll take you somewhere too"). Holding it, the player can meet Ho-Oh on the soaring map
  after rain (mechanic B1, like the birds; that code belongs to the soaring session). The spot, a rainbow over Mt. Pyre, and
  Lv70 like Lugia are *Claude*. The quest ends at the grave; the meeting in the sky is an added stage or a second quest *Claude*.
  **Built 2026-12-30** (not playtested) as a second quest, `QUEST_HO_OH_SKY` "After the Rain": ROADMAP G13-m, flow 60.
- **Giver and title:** he waits outside Lavaridge's Pokémon Center; the title is "The Rainbow Wing".

### 9b. Voice of the Forest (Celebi hint) *title Claude*

**Built 2026-12-29** (not playtested): `QUEST_CELEBI`, given by the man of FortreeCity_House5 (`data/scripts/jade_legend_hints.inc`); done on `FLAG_JADE_STATIC_19_HIDE` (no BEATEN flag needed, KNOWLEDGE quests).

QUEST: Voice of the Forest   [Side]   id: QUEST_CELEBI   hidden until unlocked
Unlocks: The Thousand-Year Tree (QUEST_ROGUE_SHIFTRY) done, and the Hall of Fame (Celebi appears only after the Elite Four).
Giver: the old treehouse couple in Fortree from The Bad Omen *Claude*. They say the great tree once had a guardian, the
voice of the forest, that slipped through time "to the cave where all things began".
1. "Look for the forest's guardian in the CAVE OF ORIGIN". Done when Celebi is caught or beaten (BEATEN flag above).
Celebi stays where the user placed it: Cave of Origin B1F, Lv24.

### 9c. The Wishing Star (Jirachi hint) *title Claude*

**Built 2026-12-29** (not playtested): `QUEST_JIRACHI`, given by Prof. Cozmo; done on `FLAG_JADE_STATIC_5_HIDE`.

QUEST: The Wishing Star   [Side]   id: QUEST_JIRACHI   hidden until unlocked
Unlocks: the Hall of Fame.
Giver: Prof. Cozmo in Fallarbor (he studies meteorites) *Claude*. He gets one new line: an old tale of a star that grants wishes and
sleeps "where the meteors fell, behind the falling water".
1. "Find the wishing star in METEOR FALLS". Done when Jirachi is caught or beaten.
Jirachi stays where the user placed it: Meteor Falls B1F 2R, Lv40.

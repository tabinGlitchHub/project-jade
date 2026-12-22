# Quest drafts, ready to type into the quest page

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

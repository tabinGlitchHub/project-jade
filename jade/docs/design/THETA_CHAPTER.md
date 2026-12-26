# The Theta chapter: Zinnia, Rayquaza and Theta-Deoxys (post-game)

Design plan, 2026-12-24 (decision G10-k). **The storyboard is the user's (§1b) and is fixed.** Claude has split it into
quests (§6) and build chunks (§8), and listed the art (§9) and the open questions (§7). Anything marked
**(suggested)** waits for the user. The quest blocks, ready for the quest page, are in
[QUEST_DRAFTS.md §5](QUEST_DRAFTS.md). The flow is [flows/97-theta-chapter.md](../flows/97-theta-chapter.md).
New art is made one piece at a time, **only with the user's approval** (user, 2026-12-24: "a lot of new assets will
be required for this, which we will develop as we go with my approval").

**Status:** T0–T4, T9 and T10 built 2026-12-24 (foundations; Meteor Falls and the den, `--cozmo`; the Space Center hand-over, `--spacecenter`; the briefing and Zinnia's reveal, `--briefing`; Sky Pillar and Zinnia's battle, `--zinnia`, her battle pic from the user's art (A2); quest 4's roar, Rayquaza and the 500-step returns, `--roar`; Birth Island's gate); T5–T8 (the ride, space, Deoxys, home) wait on art; T11, T12 later. Every question is settled (§1c, §1d, §7) except O14 (Zinnia after the chapter). Next: chunk T5 (Rayquaza joins, the take-off); A2 (Zinnia's battle pic) still wanted from the user.

## 1. The user's first outline (2026-12-24)

- A post-game chapter of **at least 3 tasks**: it introduces Zinnia, her backstory, how she's tied to Rayquaza,
  what she wants, and how she and the player cross paths.
- Zinnia meets the player and tells them about her **dragon keeper heritage**: it was her duty to look after the
  **dragon guardians**, Rayquaza among them. She's worried about **the threat coming from space**.
- Final beat: **Theta-Deoxys comes down from space to fight a recovering Rayquaza.** After **a battle with Zinnia
  to prove themselves**, the player goes with Rayquaza **to space** and meets Theta-Deoxys there.
- **Rayquaza joins the party for that battle only, as its lead**. If the party is full, the player has to send one
  Pokémon to the PC.
- **A mandatory catch**: Deoxys's HP is gated, as Zorua's was. Then the player comes back to Earth.
- Zinnia says Rayquaza has taken a liking to the player and they should challenge it again sometime. Rayquaza flies off.
- Rayquaza can be caught **only after Kyogre and Groudon are both caught**. Then a message: **a distant roar in the
  sky calls you.**

## 1b. The user's storyboard (2026-12-24, second message; it settles most of §5)

1. **Cozmo's call (first quest).** After the championship, Prof. Cozmo calls: unusually many meteorites are falling.
   He asks the player to meet him in **Meteor Falls** and protect him from the stronger Pokémon in the deep parts.
2. **Meteor Falls.** Cozmo and his **wife** are collecting samples in the cave. He asks the player to fetch **one
   last sample**. It lies in the **den of a Shelgon**: not a rogue, just a strong static. The player fights it, defeats
   or catches it, takes the sample back to Cozmo, and he asks them to take it to the **Space Center** (the second quest).
3. **The Space Center.** The player gives the sample to **the lead on the top floor**, who says to wait while they
   analyse it. The player is free to go. After **500 steps** the Space Center calls.
4. **The urgent call.** The player has to come **right now**. Scientists and Cozmo are there:
   - the samples carry an **extraterrestrial virus**;
   - **a large meteor with the same signature** is heading for Hoenn at great speed;
   - the scientists think **rockets** might stop it.

   Then one of the scientists warns that it is **no ordinary meteor**. The disguise comes off: **Zinnia of the
   Draconids, keeper of the dragon guardians**. Only **Rayquaza, guardian of the sky**, can deal with it. She tells the
   player to meet her at **Sky Pillar** and storms off. The scientists say it is very dangerous and they need time
   to prepare the rockets, so it is in the player's hands. The best they can offer is a **space suit** (as in ORAS's
   Delta Episode), and they hand it over.
5. **Sky Pillar (the final quest).** Zinnia waits with **Rayquaza, awake**: still recovering but better than before.
   - She tells her story: she is meant to **ride Rayquaza to her doom and fulfil her purpose, as the keepers before
     her did**. She's ready for it anyway.
   - **Rayquaza roars and chooses the player instead.** Zinnia hesitates, then **remembers Zorua's trust** and asks
     the player to prove themselves in battle.
   - Her team is **all Dragon types**: **5 Pokémon on Normal, 6 on Hard and Radical**. A loss changes nothing, and
     the scene plays the same way again.
   - A win gets her approval, and the player rides Rayquaza into space. **Rayquaza takes the lead of the party.**
6. **The final showdown.** In space, the camera pans to show **a huge meteor** coming. Rayquaza flies at it by
   itself, fires **Dragon Ascent** and dashes right through it, destroying it. When Rayquaza comes back into view it
   has turned into **Mega Rayquaza**, and **Theta-Deoxys** comes out of the meteor. The battle begins.
7. **The catch.** Deoxys's HP is **gated at 1%** and the catch is **mandatory**. A player with **no Poké Balls** gets
   **a Cherish Ball** in the bag.
8. **Home.** After the catch the screen flashes black and the player is back on Sky Pillar with Rayquaza.
   - Zinnia greets them with **happy tears**.
   - Rayquaza flies away to **clean up the debris**.
   - The Space Center calls to thank them.
   - Zinnia gives the player **a Master Ball, with a wink and her blessing**.
9. (From §1) Rayquaza can be caught again only after **Kyogre and Groudon are both caught**: "a distant roar in the
   sky calls you".

## 1c. The user's answers, second round (2026-12-24)

- **Mossdeep's** Space Center (the user's "Lilycove" was a slip).
- Cozmo's call comes **about 300 steps after becoming champion** (the Hall of Fame).
- The Shelgon: **defeating or catching it both count**.
- **Mega Evolution opens up after this chapter.** Zinnia holds a **Mega Ring**, and after the player beats her she
  **gives them a Key Stone**. Mega Stones will then need placing in the world (later, by the user).
- Zinnia's **sixth Pokémon on Hard and Radical is a Mega Dragonite** (`SPECIES_DRAGONITE_MEGA`, holding Dragoninite;
  both exist in expansion 1.18).
- **Theta-Deoxys: Lv70 on Normal**; Psycho Boost, Cosmic Power, Recover, Giga Impact. **Any ball catches it at 1%.**
- **Rayquaza: Lv70**; Dragon Ascent, Dragon Dance, Dragon Rush, Extreme Speed.
- **Losing in space puts the player back at the start of the space scene.**
- **Explore a mini-game:** riding Rayquaza north through space while meteors come at them, dodging them or boosting
  through with A; after a short level they reach the big meteor and the planned cutscene takes over (§8b).
- The Pokémon sent to the PC **does not** come back on its own.
- Nuzlocke: **defeating Kyogre or Groudon counts** for the roar. In a normal run (no Nuzlocke), a defeated Kyogre or
  Groudon **comes back after 500 steps**, so the player can try to catch it again.
- What Zinnia does after the chapter: **undecided for now**.

## 1d. The user's answers, third round (2026-12-24)

- **"Go with your suggestions"** for every open question (§7), except:
- **The meteor run is the same for every difficulty.** "It's just a cutscene and not a challenge": it can't be failed.
  (Changed 2026-12-25: a health bar, and a restart at 0 HP; see O20 and §8b.)
- **Birth Island** holds a Deoxys **only after the player catches Rayquaza** (quest 4). It **doesn't hold the
  Cosmic Rune** (no rune gift there) and has **3 random IVs of 31**. The **story Deoxys has 4 random IVs of 31**.
- **The Key Stone item keeps the name Mega Ring** (the expansion's `ITEM_MEGA_RING`). Zinnia gives "a MEGA RING".
- Then: **start building T0.**

## 2. What Jade has already set up

| Thread | Where | What it gives this chapter |
|---|---|---|
| Zinnia brought Zorua to Hoenn from a **foreign region**; it ran away from her. She is never named before this chapter | G10-b, ZORUA_ARC.md | The Space Center reveal is the first time her name is said |
| Slateport sailor: Zorua came on a cargo ship "with a traveler from far away" | meeting 3 (G10-e) | She came by sea, recently ("months ago") |
| Meteor Falls vision: something from the sky fights Rayquaza at Sky Pillar and wounds it | meeting 4 (G10-f) | The invader's first strike; the **dark orb** is Theta-Deoxys unseen. Meteor Falls and its light shaft are where Cozmo was then too |
| Magma Hideout: "???" in a Magma grunt's uniform; "Keep your eyes on the sky, kid. It knows something's coming. So do I." | meeting 6 (G10-h) | Her voice so far, and her habit of **disguises**: the Space Center scientist is the same trick. `OBJ_EVENT_GFX_ZINNIA` (palette tag 0x1171) **already exists** |
| Sky Pillar: the real Rayquaza is wounded and **asleep until the Theta story**; it lent Zorua its WILL | meeting 7 (G10-i) | "A recovering Rayquaza"; `JadeRogue_EventScript_SkyPillarKeepAsleep` must let it wake for §1b.5 |
| Zorua joins in Sootopolis with the Condensed Will | meeting 8 (G10-j) | "Zorua's trust" (§1b.5): Zinnia saw Zorua choose the player in the hideout |
| Meeting 6's lent partner: the party is saved, the partner leads, its faint is no Nuzlocke death, the party is restored after the battle | `src/jade_rogue.c` (`JadeRogue_SetPartnerMon`, `JadeRogue_EndPartnerBattle`) | The model for Rayquaza as the temporary lead |
| The rogue's HP floor (`JadeRogue_GetHpFloor`, `JadeRogue_ClampDamage`) | `src/jade_rogue.c` | The model for Deoxys's 1% gate (without the fleeing) |
| Theta-Deoxys: `SPECIES_DEOXYS_THETA` (Deoxys holding the **Cosmic Rune**, like Primal Kyogre) and its shifted formes; Cosmic Reversion | G6-f | The battle itself is built. Theta has an overworld sprite (follower data) |
| Catching **Birth Island's** Deoxys currently gives the Cosmic Rune (`EventScript_JadeGiveCosmicRune`) | G6-f, G3-i | Clashes with the story Deoxys (§7, O13) |
| The Aurora Ticket comes from the **Space Center 2F scientist** | G3-i | The same floor as §1b.3; that scientist could be "the lead" (O4) |
| The story Meteorite **ends up with Prof. Cozmo** | G6-f, G19-g | Cozmo and his wife (`OBJ_EVENT_GFX_SCIENTIST_1`, `OBJ_EVENT_GFX_WOMAN_2` in his house) already exist |
| The user's **Jirachi** static stands in Meteor Falls B1F 2R | G3-h (`FLAG_JADE_STATIC_5_*`) | The Shelgon den must not sit on it |
| Mega Rayquaza (`SPECIES_RAYQUAZA_MEGA`, Delta Stream) exists with a follower overworld sprite; no Key Stone is ever given to the player | expansion data | The user chose Mega in the cutscene (§1b.6), and **Zinnia now gives the player the Key Stone** after her battle (§1c): the player's Mega gate is `ITEM_MEGA_RING` in the bag (`HasPlayerUnlockedGimmick`, `battle_gimmick.c`). Mega Dragonite and Dragoninite exist too |
| The vanilla step-counted calls (`ShouldDoWallyCall`, `VAR_WALLY_CALL_STEP_COUNTER`, `field_control_avatar.c`) | vanilla | The model for Cozmo's call and the 500-step Space Center call |
| The vanilla Rayquaza static on Sky Pillar's summit (`setwildbattle SPECIES_RAYQUAZA, 70`) | vanilla | Reused for "A distant roar" (§1b.9) |

## 3. Zinnia in the sources

### The games (Omega Ruby / Alpha Sapphire, the Delta Episode)
- **Who she is:** the Lorekeeper of the **Draconids**, an ancient people who keep the lore of Rayquaza (whom they
  call the **Dragon Lord**) and of Mega Evolution. She is the only character in the Lorekeeper class. Many in her
  people doubted her as Lorekeeper. [CBR], [Serebii]
- **Aster:** her Whismur is named Aster after someone close to her who died. Per a designer interview, Aster was
  the **previous Lorekeeper**, a person with special powers. The name is the flower that stands for **lasting grief
  for a lost friend**. Japanese: Zinnia is Higana and Aster is Shigana. [Bulbapedia search snippets]
- **The legend** (the Sky Pillar paintings): Primal Groudon and Kyogre fought without end. Meteors fell on a waterfall
  where a dragon tribe lived, and Rayquaza came down and brought peace. A meteor later made Sootopolis's crater.
  The people wished for Rayquaza; a meteor like a Key Stone let it change form (the first Mega Evolution), and it
  drained the Primals. The Draconids built the tower to be closer to it. Then they foresaw a bigger meteor.
  [Serebii]
- **What she does:**
  - She poses as a Magma or Aqua grunt and teaches them Primal Reversion, so that the ancient Pokémon would wake
    and draw Rayquaza.
  - After the Elite Four she drops the disguise in Mossdeep. She meets the player outside their house in
    Littleroot, having just taken the rival's Key Stone.
  - She gathers Key Stones (from the rival, then the Admin, then the team leader) and fights the player in Granite Cave.
  - In Mossdeep she destroys Devon's plan to warp the meteor away. Her reason: saving Hoenn at the cost of
    **another world** is still wrong.
  - At the Sky Pillar summit she watches a meteor shower with her Whismur and tells the player she lost Aster.
    She asks them to look after her Whismur if anything happens to her. She battles them (Lv60–62: Goodra,
    Noivern, Altaria, Tyrantrum, Mega Salamence) and summons Rayquaza.
  - Rayquaza is too weak to Mega Evolve until it swallows the **Meteorite** in the player's bag. The player flies
    it to space, Dragon Ascent destroys the meteor (**Grand Meteor Delta**), and **Deoxys** appears from the
    black triangle that is left.
  - Back on the Sky Pillar, Zinnia is gone. Her Whismur hands over a farewell letter.
  - At Meteor Falls her **grandmother** tells her she is free of her lifelong duty and should find her own purpose.
    She gives the player Zinnia's Salamencite. Zinnia's whereabouts after that are unknown.

  [Serebii], [Pokémon-France], [CBR]
- **Tone:** cheerful and teasing on the surface ("Just what I'd expect of my daughter! We're so in sync! Ahahaha!"
  to her Whismur), and determined underneath. She is ready to die for her home. [DragonKeeper422 blog], [CBR]

### The manga (Pokémon Adventures, ORAS arc)
- **Aster** was the Lorekeeper before her and the only Draconid Rayquaza let ride on its head. When the **Pokémon
  Association, helped by Devon and Greater Mauville Holdings, captured Rayquaza at the Embedded Tower**, Aster
  fought beside it and died. Zinnia arrived to find the place in flames. [search snippets citing Bulbapedia]
- Zinnia swore **revenge on Devon** and was named Aster's successor by the **elder of Meteor Village**, the Draconids'
  hidden home under Meteor Falls. [search snippets citing Bulbapedia]
- She **freed Rayquaza** from the Association's research building, and she rides **Aster's Noivern** and wears Aster's Mega anklet.
  Rayquaza senses Aster's lingering presence in the Noivern ("a dead person's thoughts linger in those they bonded
  with"). [Serebii ch. 019]
- **The Lorekeeper's duty**, in her words: bond with the Dragon Lord, take it to space, make it Mega Evolve and fire
  Dragon Ascent at the meteor, **with no plan for coming back**. [Serebii ch. 020]
- She attacks Ruby and Sapphire for riding Rayquaza; Rayquaza turns on her and knocks her into the sea. She refuses
  Mr. Stone's apology. Steven gives her Aster's Key Stones from the Embedded Tower. Zinnia collapses from her
  wounds and lets Ruby and Sapphire go in her place. She wishes they had met another way. [Serebii ch. 019–020]
- **The ending:** Deoxys comes out of the shattered meteor, grabs Mega Rayquaza and tries to rain the pieces on
  Sootopolis. A Dragon Ascent to the crystal in its chest knocks it out, and it drifts off into space. [Serebii ch. 021]

### Other media
- **Pokémon Masters EX:** sync pairs with Salamence (2021), **Rayquaza** ("The Dragon That Rules the Sky", 2021,
  Mega-capable) and a costume with Thievul (2023). I found no summary of the story itself. [search results]
- I couldn't read Bulbapedia (403) or Fandom (402) this time, so these points rest on search snippets and two
  fan-translated manga summaries. The epctex tool CLAUDE.md names isn't connected in this session. Treat the
  manga's exact wording as unconfirmed.

## 4. How Jade adapts her (updated for the storyboard)

The aim: keep what makes her **Zinnia** (the Lorekeeper, Aster, the grin over the grief, the Dragon Lord, the duty
that ends in the sky) and drop what doesn't fit Jade. Jade's Magma and Aqua acted on their own (vanilla Emerald),
and Devon is a friend. The player is a hero, not a Key Stone donor.

1. **The duty.** The storyboard puts it in her words: she rides the Dragon Lord to her doom, "as the keepers before
   her did". This is the manga's no-return rule. **(suggested)** Make it personal: **Aster** was the last keeper to
   ride up, against the first visitor years ago. Rayquaza came back and Aster didn't. Now it's back and stronger:
   **Theta**. It struck Rayquaza first (meeting 4's vision), which is why Rayquaza is still recovering. Zinnia's
   battle then has a reason: she won't send a kid where Aster died unless they can beat her.
2. **"Keeper of the dragon guardians"** (the user's title for her). **(suggested)** The guardians are **Rayquaza** of
   the sky and **Latios and Latias** of the southern sea. In the Sky Pillar scene she notices the player's Lati
   partner (G13): "The Eon guardians chose you before I did."
3. **Her disguises.** She was the Magma grunt in the hideout (meeting 6) and is the scientist in the Space Center:
   she watches from inside, wherever a falling star might strike. No scheming: she steals no Key Stones and
   teaches no one Primal Reversion. **(suggested)** The player can recognise her: "...The GRUNT from the MAGMA
   HIDEOUT?" "Took you long enough, kid."
4. **Zorua's trust** (the user's beat). Zinnia brought Zorua to Hoenn and saw it choose the player in the hideout.
   At Sky Pillar that is what makes her accept Rayquaza's choice. The line works whether Zorua is in the party, in
   the PC or (Nuzlocke) dead. If it's in the party, it gets a beat of its own (a cry, a heart).
5. **The virus.** The Pokédex calls Deoxys a space virus that mutated. The samples carry it, and the big meteor
   carries Theta-Deoxys. The Space Center's "extraterrestrial virus" is literally true.
6. **The foreign region (G10-b). (suggested)** Unova's Village of Dragons, which is also Zorua's home. After Aster
   died the village doubted Zinnia; she went abroad, signs in the sky brought her back on a cargo ship, and the fox
   stowed away. One or two lines at Sky Pillar at most.
7. **Her voice.** Easygoing and teasing on the surface, as in meeting 6: she calls the player "kid" and laughs things
   off. When Aster comes up her lines go short and flat. Her **Whismur, Aster**, is at her side in the scenes (not in
   the battle: it isn't a Dragon). She talks to it like a daughter.
8. **What Theta means.** ORAS's meteor was "Delta"; Jade's visitor is "Theta", the one that came back. The Draconids
   could have their own word for it, so the name means something when Zinnia says it.
9. **Dropped:** the grandmother and Whismur's farewell note (not in the user's storyboard; parked under "Later ideas"),
   the Meteorite as Rayquaza's food (Rayquaza recovers on its own: "better than before").

## 5. The first round of choices: where they stand

| # | Question | Now |
|---|---|---|
| Q1 | Where they cross paths | **Answered:** Cozmo at Meteor Falls first; Zinnia revealed at the Space Center; the story ends at Sky Pillar |
| Q2 | What starts the chapter | **Answered:** Prof. Cozmo's call. When exactly: O2 |
| Q3 | How Aster died | Half answered: "as the keepers before her did". Aster as the last keeper to ride up is §4.1, to confirm (O15) |
| Q4 | Where Zinnia went abroad | Open, minor: Unova suggested (§4.6) |
| Q5 | Which dragon guardians | Open: Rayquaza + Latis suggested (§4.2, O15) |
| Q6 | How Rayquaza recovers | **Answered:** on its own, "better than before and awake". No Meteorite |
| Q7 | Zorua's part | **Answered:** Zinnia remembers Zorua's trust (§4.4) |
| Q8 | Mega Rayquaza | **Answered:** yes. Rayquaza turns Mega in the space cutscene and battles as Mega |
| Q9 | Birth Island's Deoxys | Open: O13 |
| Q10 | Nuzlocke | Deoxys: not an encounter (suggested, O8). Rayquaza later: O11 |
| Q11 | The PC rule, Rayquaza's level and moves | Open: O7, O10 |
| Q12 | Zinnia afterwards | Half answered: the Master Ball and her blessing. Where she goes after: O14 |

## 6. The quests

Four quests, all in **Main** (the post-game story chain, beside QUEST_JADE_CHAMPION), each acquired only when its task
is left open (the G19-g rule). Full blocks, beats and draft lines: [QUEST_DRAFTS.md §5](QUEST_DRAFTS.md).

| Quest | Acquired | Stages | Ends with |
|---|---|---|---|
| **QUEST_JADE_THETA_1 "Falling stars"** | Cozmo's call | 1. Meet Prof. Cozmo in Meteor Falls · 2. Find the last sample (the Shelgon den) · 3. Bring the sample to Cozmo | Cozmo asks the player to take it to the Space Center |
| **QUEST_JADE_THETA_2 "Written in the stars"** | Cozmo hands the errand over (the player holds the sample) | 1. Take the sample to the Space Center · 2. Wait for the Space Center's call (500 steps) · 3. Hurry back to the Space Center | The briefing, Zinnia's reveal, the space suit |
| **QUEST_JADE_THETA_3 "The Dragon Lord"** | Zinnia storms off ("Sky Pillar. Don't be late.") | 1. Meet Zinnia at the top of Sky Pillar · 2. Ride with Rayquaza · 3. Stop the meteor | The Key Stone after Zinnia's battle; the meteor run; back on Sky Pillar: tears, Rayquaza flies off, the Space Center's thanks, the Master Ball |
| **QUEST_JADE_THETA_4 "A distant roar"** | The message, once Kyogre and Groudon are both caught and quest 3 is done | 1. Answer the call at the top of Sky Pillar | Rayquaza caught (or defeated: O11) |

### The story state (one var, as every Jade arc)

`VAR_JADE_THETA` (from a free `VAR_UNUSED_0x…`), plus `VAR_JADE_THETA_STEPS` for both step-counted calls.
Constants in a new `include/jade_theta.h` (suggested names):

| Value | Name | Meaning |
|---|---|---|
| 0 | `JADE_THETA_NONE` | Before the Hall of Fame, then counting **300 steps** toward Cozmo's call (user) |
| 1 | `JADE_THETA_CALLED` | Cozmo called: go to Meteor Falls |
| 2 | `JADE_THETA_FETCH` | Cozmo asked for the last sample: the Shelgon den is armed |
| 3 | `JADE_THETA_DEN_CLEAR` | Shelgon defeated or caught: the sample can be picked up |
| 4 | `JADE_THETA_DELIVER` | The sample is with the player and Cozmo has sent them to the Space Center |
| 5 | `JADE_THETA_ANALYSING` | Handed over: 500 steps to the call |
| 6 | `JADE_THETA_URGENT` | The call came: the briefing waits on Space Center 2F |
| 7 | `JADE_THETA_TO_PILLAR` | Briefed, space suit in hand: Zinnia waits on Sky Pillar's summit |
| 8 | `JADE_THETA_PROVEN` | Zinnia beaten, Key Stone given. Covers the ride, the meteor run and space: **a loss in space puts the player back at the start of the space scene** (user), not at a Pokémon Center |
| 9 | `JADE_THETA_DONE` | Home, Master Ball given: the summit is empty |
| 10 | `JADE_THETA_ROAR` | "A distant roar…" shown: Rayquaza waits on the summit |
| 11 | `JADE_THETA_RAYQUAZA_DONE` | Rayquaza caught (or defeated, O11) |

**Save layout:** two free vars and a few free flags (for example "caught Kyogre/Groudon", if the Pokédex can't be used).
That fits the existing space, so the save-block layout doesn't change.

**Rule for the ride:** from Rayquaza joining to the return to Sky Pillar, everything is script: the take-off, the space
map, the battle and the warp back. The player has no chance to save while the borrowed Rayquaza is in the party.

## 7. Second-round questions: answers and what is left

| # | Question | Answer (user, 2026-12-24) or recommendation |
|---|---|---|
| O1 | Where the Space Center is | **Mossdeep** (user) |
| O2 | When Cozmo's call comes | **About 300 steps after becoming champion** (user): counted from the Hall of Fame, once the player is back in the field |
| O3 | The Shelgon | **Defeat or catch both clear the den** (user). Still Claude's, open: Lv55 Normal with the rogue tier boost on Hard/Radical (G19-d); a normal static under N-11; B1F 2R, away from the Jirachi |
| O4 | "The lead" on the top floor | Not answered; recommended: a new **Director** NPC with an existing sprite |
| O5 | Zinnia's teams | **Hard and Radical add a sixth: Mega Dragonite** (user). Normal 5: Goodra, Noivern, Altaria, Tyrantrum, Salamence (ORAS; Claude's, open). **Open, O16:** a trainer can Mega Evolve only once per battle, so which one is her Mega on each tier? |
| O6 | Zinnia's battle sprite | Not answered; recommended: the user's AI art by the Drake process (G20-b). Trainer id from the G20-a range, class LOREKEEPER |
| O7 | Rayquaza's battle set | **Lv70; Dragon Ascent, Dragon Dance, Dragon Rush, Extreme Speed** (user). Still Claude's: the player's trainer ID so it obeys, IVs 31; it enters the battle already as Mega Rayquaza (the cutscene's transformation) |
| O8 | Theta-Deoxys's battle | **Lv70 on Normal; Psycho Boost, Cosmic Power, Recover, Giga Impact; any ball catches it at 1%** (user). Still Claude's: holding the Cosmic Rune; no running; a Cherish Ball whenever the bag has no balls; not a Nuzlocke encounter; music `MUS_RG_VS_DEOXYS`. **Open, O17:** its level on Hard and Radical (suggested: the G5-a boost, 77 and 84) |
| O9 | Losing in space | **Back to the start of the space scene** (user). Claude's details, open: no white-out; before the ride Zinnia heals the party ("Rest up first, kid"), and a loss heals it again and replays the space scene; the meteor run (§8b) isn't replayed. Under Nuzlocke, Pokémon that fainted stay dead; Rayquaza is lent, so it never dies |
| O10 | The Pokémon sent to the PC | **Stays in the PC** (user). The player sees it go ("X was sent to the PC.") |
| O11 | Kyogre, Groudon and the later Rayquaza | **Nuzlocke: defeating counts** (user). **Normal runs: a defeated Kyogre or Groudon comes back after 500 steps** to be caught (user). **Open, O18:** does the same 500-step return apply to the later Rayquaza? (recommended: yes) |
| O12 | Where Cozmo and his wife stand | Not answered; recommended: Meteor Falls 1F 1R under meeting 4's light shaft |
| O13 | Birth Island's Deoxys and the Cosmic Rune | **Still open.** Recommended: the story Deoxys arrives holding the rune, and Birth Island loses its second Deoxys (a Star Piece at the triangle) |
| O14 | Zinnia after the chapter | **Undecided for now** (user). The only question left |
| O15 | Aster and the Latis (§4.1, §4.2) | Not answered; both kept as suggestions |
| O16 | Zinnia's Mega on each tier | New. Recommended: Normal Mega Salamence (her ORAS ace, as the 5th); Hard and Radical Mega Dragonite as the 6th, with Salamence a plain Salamence there |
| O17 | Deoxys on Hard and Radical | New. See O8 |
| O18 | The later Rayquaza's return | New. See O11 |
| O19 | The Key Stone as an item | New. The expansion's player Mega gate is `ITEM_MEGA_RING` in the bag (`HasPlayerUnlockedGimmick`, `battle_gimmick.c`). Recommended: Zinnia gives that item ("a KEY STONE, set in a MEGA RING"); its name and icon can stay or become KEY STONE |
| O20 | The meteor run's rules (§8b) | User, 2026-12-24: the same for every difficulty, can't be failed. **Changed by the user, 2026-12-25:** a health bar (small meteors 10, medium 20, big 40); at 0 HP the run starts over and the Nuggets picked up are lost, on every difficulty; on Radical the % of HP lost carries over to the Theta-Deoxys battle. Then: 200 HP on Normal, 150 Hard, 130 Radical; big meteors 30. Settled |

**Third round (user, 2026-12-24): "go with your suggestions".** Every recommendation in this table is now decided: O3 (Lv55 Shelgon with the rogue tier boost, N-11, B1F 2R), O4 (a new Director), O6 (the user's AI art by the Drake process, class LOREKEEPER), O7 (IVs 31, enters as Mega), O8 (the rune held, no running, the Cherish Ball rule, not a Nuzlocke encounter, `MUS_RG_VS_DEOXYS`), O9 (healed, no white-out), O12 (1F 1R under the light shaft), O15 (Aster rode up against the first visitor; the Latis are guardians), O16 (Normal: Mega Salamence; Hard/Radical: Mega Dragonite, Salamence plain), O17 (Deoxys Lv77 Hard, Lv84 Radical), O18 (a defeated Rayquaza comes back after 500 steps too), O19 (the item stays **Mega Ring**). O13: see §1d. Only O14 is open.

## 8. Build chunks

Each chunk builds, passes `jade.py check`, gets its own `jade.py play --X` boot (start tile and avatar checked, per the
playable-boot rule), and is playtested before the next one. **Art pieces (§9) are shown to the user for approval
before they go in.** Code names are suggestions.

| # | Chunk | What gets built | New art | Boot |
|---|---|---|---|---|
| T0 | Foundations (**built 2026-12-24**) | `VAR_JADE_THETA`, `VAR_JADE_THETA_STEPS`; `include/jade_theta.h`, `src/jade_theta.c`, `data/scripts/jade_theta.inc`; a step-counted call hook beside `ShouldDoWallyCall` (`field_control_avatar.c`); key items **METEOR SAMPLE** and **SPACE SUIT**; `test/jade_theta.c` | A4, A5 (item icons) | none |
| T1 | Cozmo's call + Meteor Falls (quest 1) (**built 2026-12-24**: Cozmo 25,13 and his wife 27,13 in 1F 1R; the den on B1F 2R's top ledge, the Shelgon at 4,4 and the sample's ball at 4,3) | The call (a scripted PokéNav call, as vanilla's Wally call); Cozmo and his wife in 1F 1R; the Shelgon den in B1F 2R (a static, then the sample's item ball); Cozmo's talk before and after | none | `--cozmo` |
| T2 | The Space Center hand-over (quest 2, stages 1–2) (**built 2026-12-24**: the Director at 9,2 on 2F) | The Director on 2F; the hand-over; the 500-step counter and the urgent call | none | `--spacecenter` |
| T3 | The briefing and the reveal (quest 2, stage 3) (**built 2026-12-24**: an ON_FRAME scene at stage URGENT; staff 7–8,2, Director 9,2, Cozmo 10,2; the disguise, then Zinnia, at 6,3 with Whismur at 5,3; she leaves down the stairs) | Scientists and Cozmo on 2F; the disguised scientist drops the disguise (meeting 6's spin and poof) into Zinnia (sprite exists); she storms off; the space suit | none (A16 optional) | `--briefing` |
| T4 | Sky Pillar and Zinnia's battle (quest 3, stages 1–2) (**built 2026-12-24**: trainer 865, class LOREKEEPER, Claude's draft teams from Jade's Gen 1–3 Dragons; pic the user's art (A2); the scene starts on arrival and walks the player to 14,11; talking to her at PROVEN is a stand-in line until T5) | The summit wakes Rayquaza at stage TO_PILLAR (an exception in `JadeRogue_EventScript_SkyPillarKeepAsleep`); Zinnia and Whismur; her story; Rayquaza's roar; the battle (new trainer, class LOREKEEPER; Normal 5, Hard/Radical 6 with **Mega Dragonite**, teams on the `trainers` page; her Mega per tier, O16); a loss replays the scene. After the win: **she gives the Key Stone** (`ITEM_MEGA_RING`, O19), which opens Mega Evolution for the player from then on, and heals the party | A2, A3 | `--zinnia` |
| T5 | Rayquaza joins and the ride (**built 2026-12-25**: talk to Zinnia at PROVEN; Yes; a full party picks one for the PC (`ChoosePartyMon`, `JadeTheta_SendChosenMonToPC`); `JadeTheta_RayquazaJoins` (a lent partner that stays, `JadeRogue_SetLentPartnerMon`); she steps aside, the player walks to 14,8, Rayquaza takes its coiled frame, the player hops on, the ride object (`OBJ_EVENT_GFX_JADE_RAYQUAZA_RIDE`, 14,7, FLAG_TEMP_17) rises into a white fade and `JadeMeteorRun_Start` fades in from white. Until T6, a stand-in after the run gives the Nuggets, says the trip to space comes next and takes Rayquaza back) | Meeting 6's partner code generalised (`JadeRogue_*Partner*` → a shared helper); a full party picks one to send to the PC, **where it stays** (user); Rayquaza (Lv70; Dragon Ascent, Dragon Dance, Dragon Rush, Extreme Speed) leads; the take-off (it lowers its head, the player climbs on, they rise, a white fade) | A7 | `--ride` |
| T5b | **The meteor run** (the user's mini-game idea, §8b) | Its own screen after the take-off: Rayquaza flies north through space, meteors come at it, the player dodges or boosts through with A, then reaches the great meteor and T6's cutscene starts (**built 2026-12-25**: `src/jade_meteor_run.c`, `special JadeMeteorRun_Start`, graphics and waves from `jade/tools/meteor_run_gfx.py`; from the take-off it hands over to T6 through `JadeMeteorRun_SetNext`) | A18–A20 | `--meteorrun` |
| T6 | Space and the cutscene | **User, 2026-12-25: the player stays on Rayquaza (no floating in the suit) and the user supplies Mega Rayquaza's art**, so it goes on from the meteor run's screen at its scale (storyboard `t6_mock.py`: the great meteor fills the top; Dragon Ascent with the rush frame up into it; flash, shake, purple pieces; Mega Rayquaza with the player back down; Theta-Deoxys's battle picture rises): **draft A**. **Draft B** (user, 2026-12-25, from the user's five Mega images, `mega_draft.py`, mock `t6_mock_b.py`): side view, Rayquaza roars; Mega Evolution; Mega Rayquaza; Dragon Ascent dash frames on BG_COSMIC with the move's green blend; the hit; face to face (Mega Rayquaza from behind, Theta-Deoxys's battle picture), then the battle. **Draft B built 2026-12-25** (user: "build B"): `src/jade_theta_space.c`, `special JadeThetaSpace_StartAfterRun` from the take-off, `play --space`; KNOWLEDGE.md "The space cutscene". Earlier plan: a new map (a starfield, the Earth's curve below); the camera pan to the meteor; Rayquaza's dash and Dragon Ascent; the meteor shatters; Rayquaza comes back as Mega (meeting 7's palette pulse, then the Mega sprite); Theta-Deoxys rises out of the pieces. **This is "the start of the space scene" a loss comes back to** (user) | A6, A8, A9, A10, A11, A17 | `--space` |
| T7 | The Theta-Deoxys battle | Deoxys Lv70 on Normal (Hard/Radical O17), holding the Cosmic Rune; Psycho Boost, Cosmic Power, Recover, Giga Impact. The partner switched to `SPECIES_RAYQUAZA_MEGA` for the battle; the 1% floor (the rogue's clamp without the flee); no running; **any ball catches at the floor**; the Cherish Ball rule; music; the battle background; the Nuzlocke exemptions. **A loss: no white-out; the party is healed and the space scene (T6) plays again** (user; details O9). **Risk to verify first:** a Mega species at battle start (Delta Stream on entry; the player now holds the Key Stone, so check the Mega button and the once-per-battle rule with Rayquaza already Mega). New tests in `test/battle/`. **Built 2026-12-25** (`src/jade_theta.c`, KNOWLEDGE.md "The Theta-Deoxys battle"): the Mega risk checked (Delta Stream on entry, no Mega button since Rayquaza is already Mega); outside a Nuzlocke run a loss costs no money and replays the cutscene from black, in a Nuzlocke run it is a normal white-out (O9); caught, Deoxys is stored as Deoxys holding the rune; with a full party it goes to the PC. **Space Terrain** (user, 2026-12-25) is always on in this battle: see §8c | A13 | `--theta` |
| T8 | Home | The black flash and the warp to the summit; vanilla's big Rayquaza sprite; Zinnia's happy tears; Rayquaza flies off; the borrowed Rayquaza leaves (the Pokémon sent to the PC stays there); the Space Center's call; the Master Ball with a wink; Zinnia afterwards: undecided (O14). **Built 2026-12-25:** the user replaced the black flash with **story pages on black** (the meteor gone, the invasion over, Rayquaza diving back to Sky Pillar); Rayquaza (the regular sprite) lands in front of Zinnia and the scene plays out; she and Whismur walk off the bottom of the screen afterwards (a placeholder until O14); playtest fixes 2026-12-26: no bracketed stage directions, NPCs keep to walkable tiles, no stray Rayquaza follower, no sign text or solid tiles left where Rayquaza slept; **a page about the meteor's shards with Mega energy** over glimpses of three towns with shards falling (user, 2026-12-26: the hint that Mega Stones are now scattered) | A14, A15 skipped (text instead) | `--home` |
| T9 | A distant roar (quest 4) (**built 2026-12-24**: caught = the Pokédex, or defeated under Nuzlocke; the roar on the first step at DONE; one shared 500-step count in `VAR_JADE_LEGEND_RETURN`; Kyogre and Groudon come back through the Weather Institute's scientist as in vanilla) | "Caught" flags in the Marine Cave and Terra Cave scripts; **under Nuzlocke, defeating counts** (user); **in normal runs a defeated Kyogre or Groudon comes back after 500 steps** (user; Rayquaza too? O18); the message; Rayquaza back on the summit as vanilla's static | none | `--roar` |
| T10 | Birth Island and the rune (**built 2026-12-24**: the triangle hidden before RAYQUAZA_DONE; vanilla's Lv30 Deoxys, which already gets 3 perfect IVs from the expansion; the rune gift removed, its script kept for T7) | Birth Island's Deoxys appears only from stage RAYQUAZA_DONE (user, §1d); it holds nothing, has 3 random IVs of 31, and catching it no longer gives the Cosmic Rune (`EventScript_JadeGiveCosmicRune` moves to the story catch, where Deoxys already holds it; the story Deoxys has 4 random IVs of 31) | none | none |
| T11 | Quest entries | The four quests in `jade/input/quests.json` (from QUEST_DRAFTS §5), once the quest engine (G19) is built | none | none |
| T12 | Mega Evolution in the rest of the game | The user places Mega Stones (the placer's item mode, G3-i), after the chapter is in. Check first: which Mega Stones the expansion has for Jade's species, `jade.py avail` lists them as item sources, and no trainer team or shop gives the player a stone before the Key Stone matters (trainers' own Megas are a separate question) | Mega Stone icons exist in the expansion | none |

Every chunk updates KNOWLEDGE.md, flow 97, the ROADMAP rows and HANDOFF.md as it lands.

## 8b. The meteor run (the user's mini-game idea): explored

**Can it be done? Yes.** It's a medium chunk, smaller than the soaring screen (goal 13), because nothing has to stream
a world map. The soaring screen (`CB2_JadeSoar` in `src/jade_soar.c`) already does the hard parts: its own screen
and callback, a Pokémon's overworld sprite as the mount with the player's surfing picture on its back, BG scrolling,
and the hand-back to the field. The meteor run reuses that skeleton. Rayquaza's overworld sprite is 64x64 with
up-facing frames (`graphics/pokemon/rayquaza/overworld.png`, 6 frames), so the view from behind works with existing art.

**What the player sees (suggested):**
- The view from behind: Rayquaza near the bottom of the screen, flying north with the player on its back. Its two
  up-facing frames make the wing beat.
- Two starfield layers scroll down at different speeds for depth. At the start the Earth's edge drops away below.
- Meteors fall toward them in waves, in three sizes: small (16x16), medium (32x32) and large (64x64).
- **The D-pad dodges** (left and right, a little up and down).
- **A boosts** (Dragon Rush): a short dash forward with Rayquaza glowing green (meeting 7's palette pulse). Small and
  medium meteors in the way shatter into fragments with a thud; a large one can only be dodged. A meter refills
  between boosts, so the player can't boost forever.
- **A hit:** the screen shakes, Rayquaza flickers for a moment, and the run loses some distance.
- A progress bar to the great meteor runs along the edge. In the last seconds the meteor grows on the horizon.
- About 60–90 seconds in all. At the end the great meteor fills the top of the screen, there's a white fade, and the
  space map's cutscene (T6) starts. Its camera pan can then be shorter, since the player has already seen the meteor.

**How it works (suggested):**
- `src/jade_meteor_run.c`, perhaps 500–800 lines: a callback and a main task.
  - BG0 holds the HUD.
  - BG1 and BG2 hold the starfield: small repeating tilemaps that only scroll.
  - Sprites: the mount, the rider, a pool of about 12 meteors, fragments and the HUD bars. That's well within 128 OAM
    entries and the VRAM.
- **The level is a fixed table of waves** (time, lane, size, speed), so it plays the same each time and can be tested.
  Each difficulty tier can have its own table (O20).
- Collision is box overlap each frame, with a moment of invulnerability after a hit.
- It returns a result and warps into the space map, as the soaring screen returns to the field.
- Tests: the wave tables and the result. Review with headless screen captures (`jade.py shot`).

**The ride on screen (user, 2026-12-25).** The run uses the **96-tall ride** (`ride_back_96.png`: 48x96 plain,
80x96 Dragon Rush; cutscenes use the 64-tall one). In normal flight Rayquaza is shown **down to the end of its first
band** (the red-ringed segment under the rider, sprite rows 0-63): the sprite sits at y 96 with the rest cropped off
the bottom of the screen. **A boost moves it fully into view:** it switches to the rush frame and rises 32 px to y 64
(10 frames, ease-out), holds there for the rush (about 40 frames), then eases back down to y 96 (24 frames), turning
back to the plain frame a third of the way down. A 96-tall sprite is bigger than one OAM entry (64x64 at most), so the ride is
a few pieces moved together: 64x64 over 64x32, plus a 16-wide strip on the right for the 80-wide rush frame.

**Dragon Rush feel (user, 2026-12-25: "an apt animation of shake and sound effects"):**
- **Shake:** during the rise and the hold the ride jitters by an 8-step table of 1-2 px offsets (one step a frame),
  and the screen gives one 2 px shake (BG offsets, 6 frames) at the start of the boost. The stars and meteors scroll
  twice as fast while it lasts. Green glow: meeting 7's palette pulse on the ride's palette.
- **Sounds (vanilla):** `SE_M_DRAGON_RAGE` when the boost starts (the dragon's rush), `SE_M_FLY` a moment later as it
  surges up; a meteor shattered by the rush plays `SE_M_ROCK_THROW` (small) or `SE_M_BRICK_BREAK` (medium); a hit on
  Rayquaza plays `SE_M_STRENGTH` with the screen shake; the meter refilled plays `SE_M_THUNDER_WAVE` (a short chime).
  Rayquaza's cry once at the start of the run.
- Mock to agree the feel before coding: `jade/art/drafts/space/run_anim.py` -> `work/run_anim.gif`.
- **Built 2026-12-25** as above (the glow peaks at 6/16, softer than meeting 7's 11, because the rush frame's aura is
  already pale green). A clean run takes about 70 s; a run that takes every possible hit about 90 s. **Lengthened to 120 s clean** (user, 2026-12-26: "it all seemed to go by quick"; `RUN_LENGTH` 7200, the wave table spread over it). Music for now
  `MUS_VS_RAYQUAZA` (`METEOR_RUN_MUSIC`, one line to change).

**Rules (O20; user, 2026-12-25, replacing "it can't be failed"):**
- **A health bar: 200 HP on Normal (Easy too), 150 on Hard, 130 on Radical.** A small meteor costs 10, a medium 20,
  a big 30 (40 at first). Hits no longer cost distance.
- **At 0 HP the run starts over**, on every difficulty, and **everything picked up is lost**. A text box says so.
- **Radical only:** the % of HP lost on the run that reaches the meteor **carries over to the Theta-Deoxys battle**:
  the party's lead (Rayquaza) starts it that much down (`special JadeMeteorRun_ApplyDamage`, never below 1 HP; T7
  calls it). Normal and Hard: low HP at the end doesn't matter.
- **The boost fills faster:** 3 s instead of 5, then **2 s** (user: "even on normal mode i am unable to defend
  myself"). It refills once the rush is over.
- **A text box when the run loads** explains the goal and the controls (4 pages).
- **Loot:** **30% of medium meteors hold a Nugget** (10% at first) and 10% of big ones a **Big Nugget**; **5% of
  meteors are gold** (1% at first; medium-sized, gold-tinted) and hold **10 Big Nuggets**. They are collected only
  when **Dragon Rush** breaks them, so the rush now smashes big meteors too. **Nothing shows which plain meteors hold
  something: a surprise, not a target** (the first build's sparkle was removed). The counts show top right with the
  item's icon and "xN". Claude's details: a pickup plays `SE_M_PAY_DAY`, the gold one `SE_SHINY`; HP out plays
  `SE_FAINT`.
- The run is not replayed after a loss to Deoxys: the user's "start of the space scene" is T6's cutscene.

## 8c. Space Terrain (user, 2026-12-25)

Always on in the Theta-Deoxys battle and in any later battle in space (`BATTLE_ENVIRONMENT_SPACE`); it can't be
replaced. The user's rules: terrain moves fail; Ground moves fail except Thousand Arrows and Thousand Waves; sound
moves fail; Normal and Fighting contact moves -1 accuracy stage; Flying types and Levitate +1 evasion stage; Vacuum
Wave ×1.5; weather moves fail; Weather Ball fails; wind moves (Air Slash, Fairy Wind…) fail; Psychic types +5% Speed;
Water moves do Ice damage; Ice ×1.1; Rock ×1.1; sun is always on. Claude's readings (open to change): Terrain Pulse
and Steel Roller fail with the terrain moves; Ominous Wind, Silver Wind and Razor Wind count as wind moves besides the
expansion's flagged ones; weather abilities (Drought, Drizzle) can't replace the sun, **only Rayquaza's Delta Stream does** (user, 2026-12-25), and
the sun comes back when its winds end;
the Ice ×1.1 also applies to Water moves turned Ice; the evasion bonus is ignored like any stage (Keen Eye, Mind's
Eye); the accuracy cut still applies against Unaware. Same message: Rayquaza's Tailwind becomes **Extreme Speed**
(a Normal contact move, so 75% accurate here). Code: KNOWLEDGE.md "Space Terrain".

## 9. Art register (each needs the user's approval)

| # | Piece | Chunk | Plan | Status |
|---|---|---|---|---|
| A1 | Zinnia overworld | T3, T4, T8 | `OBJ_EVENT_GFX_ZINNIA` from meeting 6 | **exists** |
| A2 | Zinnia battle sprite (64x64 front) | T4 | The user's second (lower-resolution) AI image, kept as drawn: its 80x80 grid sampled 1:1, 15 colours, 8 rows and 5 columns of cloak/legs dropped to fit 61 tall, the face untouched (`zinnia_pic.py`) | **done 2026-12-24** |
| A3 | Trainer class LOREKEEPER | T4 | Text and class only, no art | to make |
| A4 | METEOR SAMPLE icon | T0 | `item_icon.py draw`: a glassy vial or a chip of meteorite with a faint psychic glow | to make |
| A5 | SPACE SUIT icon | T0 | `item_icon.py draw` (no bag sprite exists in any game) | to make |
| A6 | Space tileset and map | T6 | **Backdrop drafted 2026-12-24** from the user's AI image: `jade/art/drafts/space/space_bg.png`, 240x160 (the image's own grid, 1:1), one 16-colour palette (11 sky, 5 stars), watermark patched (`space_bg.py`); 591 distinct tiles, so a full-screen BG layer (2 charblocks), not a map tileset. The Earth's edge is not in it | draft, to wire |
| A7 | The player riding Rayquaza | T5, T6, T5b | User, 2026-12-25: seen **from behind**, Rayquaza looking up with the player on its back (the front-facing draft from vanilla frames was dropped). From the user's two AI images: `ride_back_64.png` (overworld scale, 32x64 + 48x64 Dragon Rush; palette contrast and saturation raised, user 2026-12-25: it looked washed out), `ride_back_96.png` (48x96 + 80x96) and `ride_back_128.png` (64x128 + 112x128; the user found it a bit big), one palette per size from the full-size colours so the frames swap (`ride_back.py`); meteor-run mocks of all three: `run_mock.py`. All rides use vanilla Rayquaza's greens and reds (the aura keeps its own) and the suit is outlined where it meets the body (user, 2026-12-25; `ride_back.py` steps 6). **User, 2026-12-25: 96 for the meteor run, 64 for cutscenes** (128 dropped); the run's framing and Dragon Rush animation in §8b, mock `run_anim.py`. May version later | **sizes chosen** (96 run, 64 cutscenes); T5's take-off uses the overworld object `OBJ_EVENT_GFX_JADE_RAYQUAZA_RIDE`: one 64x64 frame of **a coiled pose** the user sent (2026-12-25; the flying 64 was cut off halfway), same steps and style (`ride_coiled.py` -> `ride_coiled_64.png`, then `ride_ow.py`) |
| A8 | The great meteor | T6 | The biggest rock of the meteor sheet, drawn at 2x (affine), recoloured to the COSMIC RUNE's space purple (user, 2026-12-25): `great_meteor.png` (`great_meteor.py`). Cracked frame (with the rune's pink glow) not needed (the hit shatters it into A10's fragments) | **approved** (user, 2026-12-25: "Great meteor looks good too"); in the ROM (T6, growing as it nears) |
| A9 | Dragon Ascent dash | T6 | The user's two diagonal dash frames (2026-12-25), `mega_dash1_136.png`/`mega_dash2_136.png` (152x136, three palettes per frame), on Dragon Ascent's BG_COSMIC | **in the ROM** (T6) |
| A10 | The meteor shattering | T6 | A white flash, a screen shake and 12 small rock fragments (the meteor sheet's 16x16 rocks in the great meteor's purples) | **in the ROM** (T6) |
| A11 | Mega Rayquaza in the cutscene | T6 | From the user's images (2026-12-25): side views before and after (`mega_side_before_120.png`, `mega_side_after_120.png`) and the back view (`mega_back_112.png`), `mega_draft.py` (the follower sprite was the first idea) | **in the ROM** (T6) |
| A12 | Theta-Deoxys in the cutscene | T6 | Its battle front (`graphics/pokemon/deoxys/theta/anim_front.png`, frame 0) | **in the ROM** (T6) |
| A13 | A space battle background | T7 | User, 2026-12-25: the battle gets its own backdrop with the Earth below (the A6 one is for cutscenes). From the user's AI image: `battle_space_bg.png`, source rows 48-159 above the text box so the Earth's curve shows, 3 palettes per tile, 416 distinct tiles (fits the 512 of BG char block 2), watermark from the cutscene sky (`battle_bg.py`); no platforms (the Pokémon float) | **approved** (user, 2026-12-25: "battle backdrop of partial earth is good"); **in the ROM** (T7, `BATTLE_ENVIRONMENT_SPACE`, `theta_battle_bg.py`) |
| A14 | Happy-tears emote | T8 | Optional; a new emote frame in the follower emote set | skipped (the text says it) |
| A15 | A wink | T8 | Optional; or the music-note emote | skipped (the text says it) |
| A19 | Glimpses for the shard page | T8 | User, 2026-12-26: glimpses of a couple of maps with shiny stuff falling like soot. `theta_glimpse_gfx.py`: Littleroot (the player's house), Fortree (treehouses), Mossdeep (Pokémon Center), 240x120 crops of the real maps (full width under two lines of text; each shown once, then the page turns by itself, user 2026-12-26); an 8x8 four-frame shard (white core, pink/cyan/gold/violet glints). Claude's picks | **needs the user's approval** |
| A18 | Brendan's suited back pic | T7 | User, 2026-12-25: "make a suited version". `suit_back.py`: Brendan's back pic recoloured (white suit, blue pack and gloves) with a drawn helmet and visor; used whenever the battle environment is space. **May's too** (user, 2026-12-25: "fill in for May"; her throw frame hides the arm behind the helmet) | **approved** (user, 2026-12-25: "make the suited Brendan back sprite"); May's in the ROM, awaiting a look |
| A16 | A disguise sprite | T3 | An existing scientist sprite; optional female version | **exists** |
| A17 | The player floating in the space suit | T6 | **Brendan drafted 2026-12-24** (Claude, from vanilla frames): `brendan_suit_sitting.png` frames 0-1 (front, arms in / arms out) drift in space; `brendan_suit_walking.png` is the suit on foot (all 9 frames; `suit.py`): white dome helmet with a blue visor showing his face, white and grey suit, blue air-pack straps. May after approval | **dropped** (user, 2026-12-25: the player stays on Rayquaza; "floating Brendan is not needed") |

| A18 | Meteor-run meteors | T5b | **Done 2026-12-24** from the user's AI sheet: all 28 rocks 1:1 from its 4-px grid, one shared palette, watermark filled (`meteors.py`): `meteors_16.png` (3), `meteors_32.png` (12), `meteors_64.png` (13). Shatter fragments (A10): the 16s. In the run: the six biggest 64s (not the great meteor's rock), all 12 32s and 3 16s | done |
| A19 | Meteor-run starfield | T5b | The A6 backdrop stays still behind two star layers drawn in code that scroll at different speeds (the near stars stretch to streaks in Dragon Rush), so no wrap was needed | **done** 2026-12-25 |
| A20 | Meteor-run HUD | T5b | Drawn in code: the progress bar (teal-jade, G21-c) ending in a purple Cosmic Rune dot for the great meteor, an A icon and the boost meter that flashes yellow when full, and a 6 s hint "Dodge / Dragon Rush" | **done** 2026-12-25, to playtest |

The meteor run's mount and rider already exist: Rayquaza's follower frames and the surfing pictures the soaring screen
uses. Drawing the player in the space suit is optional (A17's art could serve).

Music needs no new tracks (O5, O8). The meteor run could use the soaring theme or an existing battle-intro track.

## Sources
- [Serebii: Delta Episode walkthrough](https://serebii.net/omegarubyalphasapphire/deltaepisode.shtml)
- [Serebii: manga ch. 018](https://serebii.net/manga/oras/018.shtml), [019](https://serebii.net/manga/oras/019.shtml), [020](https://serebii.net/manga/oras/020.shtml), [021](https://serebii.net/manga/oras/021.shtml) (fan summaries)
- [CBR: Who Is Zinnia?](https://www.cbr.com/pokemon-zinnia-role-backstory-explained/)
- [Pokémon-France: Delta Episode walkthrough](https://www.pokemon-france.com/en/guides/omega-ruby-alpha-sapphire/delta-episode/)
- [DragonKeeper422: Delta Episode: Zinnia](https://dragonkeeper422.wordpress.com/2015/07/27/delta-episode-zinnia/) (fan post)
- Bulbapedia [Zinnia](https://bulbapedia.bulbagarden.net/wiki/Zinnia), [Aster](https://bulbapedia.bulbagarden.net/wiki/Aster), [Draconid people](https://bulbapedia.bulbagarden.net/wiki/Draconid_people), [Zinnia (Masters)](https://bulbapedia.bulbagarden.net/wiki/Zinnia_(Masters)) (only search snippets; the pages returned 403)

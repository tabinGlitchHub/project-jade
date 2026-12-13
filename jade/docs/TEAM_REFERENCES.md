# Team references: anime, manga and Pokémon Masters EX

Which Pokémon each Hoenn trainer is shown with outside the games, as raw material for Hard and
Radical teams in the team page (`jade.py trainers`). Normal stays vanilla (goal 2), so these ideas
belong in the Hard/Radical tier blocks.

Researched 2026-12-10. **Every line comes from the page linked next to it.** Nothing was filled in
from memory. Where a page didn't load or doesn't exist, the entry says so.

## Sources and how they were read

- **Anime:** Serebii anime biographies, `serebii.net/anime/characters/<name>.shtml`.
- **Manga:** Serebii manga biographies, `serebii.net/manga/characters/<name>.shtml`. Serebii's manga
  section is *Pokémon Adventures* (Pocket Monsters Special): its index says "Pokémon Adventures a.k.a.
  Pocket Monsters Special", and the chapters cited here are its Ruby & Sapphire saga, chapters
  181–267 ([index](https://www.serebii.net/manga/rs/)).
- **Masters:** Serebii *Pokémon Masters EX* sync-pair pages,
  `serebii.net/pokemonmasters/syncpairs/<name>.shtml`.
- **Bulbapedia was not usable:** it refused every automated request (HTTP 403).
- **Species worked out from sprites:** where a manga page gives only a nickname, the species comes
  from Serebii's sprite file number. Those entries are marked *(sprite #N)*. National-Dex numbers were
  checked against `include/constants/species.h`. Hoenn-Dex numbers (`/pokemon_advance/` sprites) were
  checked against the Hoenn order in `include/constants/pokedex.h`. On the same page that order gives
  Torchic 004, Combusken 005 and Blaziken 006 ("evolved from Combusken"), which confirms the numbering.
- **Nicknames:** given as Serebii spells them. Some are Japanese romanisations (e.g. Chaka, Ronono),
  and the English VIZ translation may use another name (not checked).
- **Lower-confidence lines:** Serebii's pages for Steven, Wally, May, Brendan and Phoebe on Masters
  are long. The last part of each was read through an automatic summary instead of word for word.
  Those lines are marked *(summary)*.

---

## Gym Leaders

### Roxanne
- **Anime** ([page](https://www.serebii.net/anime/characters/roxanne.shtml))
  - **Geodude:** beat Ash's Treecko in the Gym battle, then lost to Pikachu. Also used against Team Rocket in ep. 291.
  - **Nosepass:** her "Powerhouse", in ep. 292 "Winner by a Nosepass".
- **Adventures** ([page](https://www.serebii.net/manga/characters/roxanne.shtml))
  - **Nosepass:** from ch. 190.
  - **Graveler:** from ch. 222.
  - **Cradily:** from ch. 248.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/roxanne.shtml))
  - **Nosepass, Probopass:** her base sync pair.
  - **Runerigus:** Fall 2023 outfit. The flavour text ties it to her love of minerals and fossils.

### Brawly
- **Anime** ([page](https://www.serebii.net/anime/characters/brawly.shtml))
  - **Makuhita → Hariyama:** his main Pokémon. It evolved during the Gym battle in ep. 296, and the
    Hariyama won that first battle quickly. In the rematch it beat Corphish, then lost to Treecko.
  - **Machop:** often used.
- **Adventures** ([page](https://www.serebii.net/manga/characters/brawly.shtml))
  - **Makuhita → Hariyama:** evolved in ch. 195.
  - **Machop → Machoke:** evolved before ch. 222.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/brawly.shtml))
  - **Makuhita, Hariyama.**

### Wattson
- **Anime** ([page](https://www.serebii.net/anime/characters/wattson.shtml))
  - **Electrike → Manectric:** caught near the Mauville power plant in ep. 316. It evolved fighting
    Team Rocket in ep. 335 and later beat Ash's Torkoal.
  - **Gym team:** Magnemite (his lead), Voltorb and Magneton (his last).
- **Adventures** ([page](https://www.serebii.net/manga/characters/wattson.shtml))
  - **Electrike → Manectric:** evolved before ch. 222.
  - **Others:** Magnemite (two), Magneton, Voltorb, Electrode.
- **Masters:** no Serebii page (404).

### Flannery
- **Anime** ([page](https://www.serebii.net/anime/characters/flannery.shtml))
  - **Torkoal:** its Overheat beat Pikachu and Treecko.
  - **"Magu":** Slugma → Magcargo. It evolved in ep. 331 and was her lead in the Gym battle.
  - **"Megu":** the page says it didn't evolve like Magu and uses Yawn. **The page gives no species.**
- **Adventures** ([page](https://www.serebii.net/manga/characters/flannery.shtml))
  - **Magcargo:** from ch. 212.
  - **Vulpix:** from ch. 245.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/flannery.shtml))
  - **Torkoal:** base sync pair.
  - **Magcargo:** Special Costume (it can Terastallise to Fire).

### Norman
- **Anime** ([page](https://www.serebii.net/anime/characters/norman.shtml))
  - **Slaking:** "Norman's most powerful Pokémon". It lost to Grovyle after Overgrow kicked in.
  - **Vigoroth:** beat Pikachu in a training battle.
  - **Slakoth:** his "youngest".
- **Adventures** ([page](https://www.serebii.net/manga/characters/norman.shtml))
  - **Team:** Slaking, Vigoroth, two Slakoth, Spinda.
  - **Rayquaza:** he controlled it from "VS. Rayquaza I" until ch. 264.
  - **Flygon:** caught, then given to Wally in ch. 241.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/norman.shtml))
  - **Slaking.**

### Winona
- **Anime** ([page](https://www.serebii.net/anime/characters/winona.shtml))
  - **Skarmory:** her flying mount.
  - **Altaria:** her lead.
  - **Pelipper:** KO'd Pikachu with a Water move.
  - **Swellow (shiny):** beat Grovyle, then lost to Ash's Swellow.
- **Adventures** ([page](https://www.serebii.net/manga/characters/winona.shtml))
  - **Altaria, Swablu, Skarmory.**
  - **Masquerain, Beautifly.**
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/winona.shtml))
  - **Pelipper:** base sync pair.
  - **Altaria:** 5★.

### Tate & Liza
- **Anime** ([Tate](https://www.serebii.net/anime/characters/tate.shtml), [Liza](https://www.serebii.net/anime/characters/liza.shtml))
  - **Tate:** Solrock only.
  - **Liza:** Lunatone only.
  - **Fought:** together against Pikachu and Swellow.
- **Adventures:** Serebii has no `tate` or `liza` manga page (404). Not checked under another name.
- **Masters** ([Tate](https://www.serebii.net/pokemonmasters/syncpairs/tate.shtml), [Liza](https://www.serebii.net/pokemonmasters/syncpairs/liza.shtml))
  - **Tate:** Solrock, and Jirachi in Summer 2023 ("granted his wish to save Liza").
  - **Liza:** Lunatone, and Celesteela in Summer 2023.

### Juan
- **Anime** ([page](https://www.serebii.net/anime/characters/juan.shtml))
  - **Gym team:** Luvdisc (his lead in standard battles; beat Grovyle), Sealeo, Seaking.
  - **Whiscash:** its Earthquake beat Corphish.
  - **Milotic:** his final "powerhouse".
- **Adventures** ([page](https://www.serebii.net/manga/characters/juan.shtml))
  - **Kingdra.**
  - **Luvdisc (two), Clamperl.**
- **Masters:** no Serebii page (404).

## Elite Four and Champion

### Sidney
- **Anime:** no Serebii page (404).
- **Adventures** ([page](https://www.serebii.net/manga/characters/sidney.shtml))
  - **Zangoose, Metang.**
  - **Regirock:** shared control with Drake until ch. 264.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/sidney.shtml))
  - **Absol:** Mega Absol through its sync move.

### Phoebe
- **Anime:** no Serebii page (404).
- **Adventures** ([page](https://www.serebii.net/manga/characters/phoebe.shtml))
  - **Dusclops, Metang.**
  - **Regice:** shared with Glacia.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/phoebe.shtml))
  - **Dusclops, Dusknoir:** base. The flavour text says she talks with ghosts after training on Mt. Pyre.
  - **Cofagrigus:** Fall 2023.
  - **Sableye:** a further sync pair, no outfit named.

### Glacia
- **Anime:** no Serebii page (404).
- **Adventures** ([page](https://www.serebii.net/manga/characters/glacia.shtml))
  - **Glalie, Snorunt, Spheal, Metang.**
  - **Regice:** shared with Phoebe.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/glacia.shtml))
  - **Glalie:** Mega Glalie through its sync move.

### Drake
- **Anime** ([page](https://www.serebii.net/anime/characters/drakee4.shtml))
  - **Salamence, Altaria, Shelgon.**
  - **Note:** `drake.shtml` is the Orange Islands Drake, a different character. Don't use that page.
- **Adventures** ([page](https://www.serebii.net/manga/characters/drake.shtml))
  - **Shelgon, Metang.**
  - **Regirock:** shared with Sidney.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/drake.shtml))
  - **Salamence:** "Once saved by a Pokémon, now he battles as one of the Elite Four."

> In Adventures all four Elite Four members get a **Metang**, from ch. 251 ([Sidney](https://www.serebii.net/manga/characters/sidney.shtml), [Phoebe](https://www.serebii.net/manga/characters/phoebe.shtml), [Glacia](https://www.serebii.net/manga/characters/glacia.shtml), [Drake](https://www.serebii.net/manga/characters/drake.shtml)).

### Wallace (Champion in Emerald)
- **Anime** ([page](https://www.serebii.net/anime/characters/wallace.shtml))
  - **Milotic:** his "signature Pokémon", mainly used in contest appeals.
  - **Swampert:** used against Ash's Dragonite.
  - **Walrein:** used against Dracovish.
- **Adventures** ([page](https://www.serebii.net/manga/characters/wallace.shtml))
  - **Nicknamed team:** Elizabeth = Luvdisc *(sprite #370)*, Richard = Sealeo *(#364)*,
    Charles = Seaking *(#119)*, Phillipe = Whiscash *(#340)*.
  - **Clamperl.**
  - **Registeel:** shared with Steven.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/wallace.shtml))
  - **Milotic:** base.
  - **Blacephalon:** New Year outfit.

### Steven
- **Anime** ([page](https://www.serebii.net/anime/characters/steven.shtml))
  - **Metagross (shiny, Mega):** "one of Steven's most commonly used Pokémon".
  - **Aggron:** used in Granite Cave, and against Ash in the World Coronation Series.
  - **Cradily:** fell to Pikachu.
  - **Aron:** finds stones.
- **Adventures** ([page](https://www.serebii.net/manga/characters/steven.shtml))
  - **Metagross, Metang, four Beldum.**
  - **Registeel:** shared with Wallace.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/steven.shtml))
  - **Metagross / Mega Metagross:** base.
  - **Alolan Sandslash:** Summer 2020.
  - **Shiny Rayquaza:** Anniversary 2021.
  - *(summary)* **Other sync pairs:**
    - Deoxys, all four Formes (Sygna Suit).
    - Shiny Stoutland (Special Costume).
    - Cradily (Lodge).
    - Skarmory.

## Rival and Wally

### May (Emerald rival)
- **Anime** ([page](https://www.serebii.net/anime/characters/may.shtml))
  - **Torchic → Combusken → Blaziken:** given by Birch; the team's "major powerhouse".
  - **Wurmple → Silcoon → Beautifly, Skitty, Munchlax:** her other team. Munchlax is "the only one…
    that like[s] the Pokéblocks".
  - **Eevee → Glaceon:** hatched.
  - **Squirtle → Wartortle, Bulbasaur → Venusaur.**
- **Adventures:** her counterpart Sapphire ([page](https://www.serebii.net/manga/characters/sapphire.shtml))
  - **Chaka:** Torchic → Combusken → Blaziken *(Hoenn #006)*.
  - **Ronono:** Aron → Lairon → Aggron *(Hoenn #072)*.
  - **Phadodo:** Donphan *(Hoenn #166)*.
  - **Tororo:** Tropius *(Hoenn #150)*, borrowed from Birch.
  - **Wailulu:** Wailord *(Hoenn #100)*, borrowed from Birch.
  - **Relili:** Relicanth *(sprite #369)*.
  - **Minun.**
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/may.shtml))
  - **Mudkip → Marshtomp → Swampert / Mega Swampert:** base.
  - **Lopunny:** Spring 2021.
  - **Blaziken:** Sygna Suit, "her partner Blaziken".
  - **Kyogre:** Champion outfit.
  - **Latias:** Anniversary 2022.

### Brendan (Emerald rival)
- **Anime** ([page](https://www.serebii.net/anime/characters/brendan.shtml))
  - **Shiftry, Aggron:** in the movie *Jirachi: Wish Maker*.
- **Adventures:** his counterpart Ruby ([page](https://www.serebii.net/manga/characters/ruby.shtml)). Each of
  his Pokémon has a contest role on the page.
  - **Zuzu:** Mudkip → Swampert *(Hoenn #009)*, Tough.
  - **Nana:** Poochyena → Mightyena *(#011)*, Cool.
  - **Coco:** Skitty → Delcatty *(#062)*, Cute.
  - **Popo:** Castform *(Hoenn #142)*, Smart.
  - **Mimi:** Feebas → Milotic *(sprite #350)*, Beauty.
  - **Ruru:** Kirlia *(sprite #281)*, lent to Wally and taken back in ch. 267.
  - **Also:** Plusle, and Celebi for a time.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/brendan.shtml))
  - **Treecko → Grovyle → Sceptile / Mega Sceptile:** base.
  - **Latios / Mega Latios:** Sygna Suit.
  - *(summary)* **Other sync pairs:**
    - Shiny Groudon / Primal (Champion).
    - Marshtomp (Academy).
    - Swellow (Lodge).
    - Salamence.

### Wally
- **Anime:** no Serebii page (404).
- **Adventures** ([page](https://www.serebii.net/manga/characters/wally.shtml))
  - **Ruru:** Ralts → Kirlia, Ruby's.
  - **Kecleon:** caught in ch. 187.
  - **Roselia:** befriended on Route 117.
  - **Cacnea → Cacturne:** helped him in the desert.
  - **Treecko → Grovyle:** saved on Route 123, lost after ch. 258.
  - **Flygon:** from Norman.
- **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/wally.shtml))
  - **Gallade / Mega Gallade:** base.
  - **Shiny Gardevoir / Mega Gardevoir:** Sygna Suit.
  - *(summary)* **Other sync pairs:** Delcatty (Lodge), Altaria (Variety).

## Team Aqua and Team Magma

None of these characters has a Serebii anime page (all 404).

- **Archie**
  - **Adventures** ([page](https://www.serebii.net/manga/characters/archie.shtml)): Walrein (four),
    Tentacruel, and Kyogre through the Blue Orb.
  - **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/archie.shtml)): Kyogre, and
    Wo-Chien (Fall 2026, Tera Grass).
- **Maxie**
  - **Adventures** ([page](https://www.serebii.net/manga/characters/maxie.shtml)): Camerupt, Houndoom
    (five), Groudon through the Red Orb, and Kyogre for a while.
  - **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/maxie.shtml)): Groudon, and
    Ting-Lu (Fall 2026).
- **Shelly**
  - **Adventures** ([page](https://www.serebii.net/manga/characters/shelly.shtml)): Lombre → Ludicolo
    and Vibrava. She gave her Nincada to Sean.
  - **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/shelly.shtml)): Sharpedo.
- **Matt** (Serebii calls him Matts)
  - **Adventures** ([page](https://www.serebii.net/manga/characters/matts.shtml)): Sharpedo and
    Azumarill; "the brutal force of the trio".
  - **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/matt.shtml)): Sharpedo / Mega Sharpedo.
- **Tabitha**
  - **Adventures** ([page](https://www.serebii.net/manga/characters/tabitha.shtml)): Torkoal (he
    "can hypnotize others with [its] smoke") and Swellow.
  - **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/tabitha.shtml)): Camerupt.
- **Courtney**
  - **Adventures** ([page](https://www.serebii.net/manga/characters/courtney.shtml)): Ninetales and
    Swellow; "excels at fire assaults".
  - **Masters** ([page](https://www.serebii.net/pokemonmasters/syncpairs/courtney.shtml)): Camerupt /
    Mega Camerupt; "a former scientist".

## Champion candidates (goal 11)

Used by `jade/tools/team_draft_champions.py`. Read from Bulbapedia search results on 2026-12-11 (Bulbapedia
blocks page fetches): the pages named below.

- **Lisia:** *Pokémon Masters EX* sync pair art (Bulbapedia file "Spr Masters Lisia 2") shows Altaria and a shiny
  Galarian Rapidash. Since the G11-a rework her other four are Claude's picks, one type each, not from a source:
  Milotic (her uncle Wallace's signature), Pikachu Pop Star (a nod to the ORAS Cosplay Pikachu she gives the
  player, from memory), Bellossom, Glaceon.
- **Vito Winstrate:** Bulbapedia "Vito Winstrate" and "The Winstrates": anime Alakazam and Swellow; in Emerald
  (`trainers.party`) Dodrio, Kadabra, Electrode and Shiftry. The sixth, Medicham, is Claude's pick: his
  grandmother Vicky's Meditite line (Emerald, Route 111). Since the G11-a rework Swellow and Medicham are out
  (type overlap); Camerupt and Azumarill stand for Vivi Winstrate's Numel and Marill (Claude's picks).
- **Red:** the search confirmed Pikachu, Lapras and Blastoise. **Snorlax, Venusaur and Charizard were not
  confirmed** by the search; they are his usual team from memory, so check before relying on them. Espeon (user's
  pick, 2026-12-13, in place of Lapras) matches his HGSS team as remembered, not checked. Radical Mewtwo stands for
  the one he catches in *Pokémon Origins* (from memory, not checked).
- **Leaf:** Bulbapedia "Leaf (Masters)": Eevee, Venusaur, Moltres, Blastoise, Clefable. Ninetales and Arcanine
  are Claude's picks to fill a Kanto team. Since the G11-a rework Arcanine is out; Hitmonlee stands for the FRLG
  Fighting Dojo gift (Claude's pick).
- **Blue:** Bulbapedia "Blue (game)", HGSS Viridian Gym: Exeggutor, Arcanine, Rhydon, Gyarados, Machamp, Pidgeot.
- **Scott:** the user's team (Swampert, Seviper, Umbreon, Slaking, Registeel, Articuno).
- **Radical legendaries** for the match-call-only candidates are Claude's picks, with no source except Leaf's:
  Red Mewtwo, Leaf Moltres (her Masters partner), Blue Raikou (a Johto beast, from HGSS where his team is from),
  Steven Registeel (his existing Hard/Radical pick). Zapdos and Articuno were dropped for type overlap (G11-a).

## Gaps (not researched or not found)

- **No Serebii anime page (404):**
  - Sidney, Phoebe, Glacia, Wally.
  - All six Aqua/Magma admins and leaders.
  - The Hoenn Drake page's sidebar has no anime entry for Sidney, Phoebe or Glacia.
  - Their *Pokémon Generations* appearances weren't checked.
- **No Serebii manga page (404):** Tate, Liza.
- **No Serebii Masters page (404):** Wattson, Juan.
- **Species unknown:** Flannery's anime "Megu".
- **Other trainers not covered:** the Winstrates, Cooltrainers and minor story trainers. They have
  no anime, manga or Masters counterparts.

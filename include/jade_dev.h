#ifndef GUARD_JADE_DEV_H
#define GUARD_JADE_DEV_H

// Project Jade developer test tools (src/jade_dev.c). Never active in release builds.

// gJadeDevBootMode, set by jade.py in a copy of the built ROM.
#define JADE_DEV_BOOT_NONE   0
#define JADE_DEV_BOOT_BATTLE 1 // `jade.py play --battle`: Route 101, the Jade battle test
#define JADE_DEV_BOOT_ROGUE  2 // `jade.py play --rogue`: Oldale's west exit, the rogue Zorua scenes (G10-a)
#define JADE_DEV_BOOT_DEXNAV 3 // `jade.py play --dexnav`: Route 102's tall grass, every species seen, DexNav ready (G14)
#define JADE_DEV_BOOT_RIKI   4 // `jade.py play --riki`: Route 106 at Riki's door, just after the first sail to Dewford (G12)
#define JADE_DEV_BOOT_SOAR   5 // `jade.py play --soar`: Ever Grande, game cleared, every place visited, the Eon Flute (G13)
#define JADE_DEV_BOOT_SURF   7 // `jade.py play --surf`: Route 119's pool below the first waterfall (already surfing), all badges, six Pokémon to try as Surf mounts (G18-a)
#define JADE_DEV_BOOT_SURF_BLOB   9 // `play --surf-blob`: as SURF, with the old blue blob instead of the mount
#define JADE_DEV_BOOT_GRANITE 11 // `jade.py play --granite`: Route 106 below Granite Cave's door, rogue Zorua meeting 2 ahead (G10-d)
#define JADE_DEV_BOOT_METEOR 13 // `jade.py play --meteor`: Meteor Falls 1F two steps east of the Magma scene, rogue Zorua meeting 4 after it (G10-f)
#define JADE_DEV_BOOT_HIDEOUT 15 // `jade.py play --hideout`: the Magma Hideout 4F near Tabitha, rogue Zorua meeting 6 ahead (G10-h)
#define JADE_DEV_BOOT_BUSHES 55 // `jade.py play --bushes`: Route 117 below the thicket hollow's Secret Power bush, 2 badges, a Linoone for Secret Power (G3-p)
#define JADE_DEV_BOOT_SKY    54 // `jade.py play --sky`: champion with the Eon Flute; soaring, the day's two Sky Trainers just ahead (G13-o)
#define JADE_DEV_BOOT_CLOUDS 49 // `jade.py play --clouds`: champion with the Eon Flute; the first rustling cloud comes at once (G13-j)
#define JADE_DEV_BOOT_MIRAGE 51 // `jade.py play --mirage`: champion with the Eon Flute; the boot picks the Mirage spot out today (G13-f)
#define JADE_DEV_BOOT_LUGIA 48 // `jade.py play --lugia`: underwater on Route 126 with the three birds done, for Lugia's shadow and the trench (G19-s)
#define JADE_DEV_BOOT_BIRDS 47 // `jade.py play --birds`: champion with the Eon Flute below the soaring Articuno (winter), Zapdos (autumn) or Moltres (summer) (G19-r)
#define JADE_DEV_BOOT_STORM 46 // `jade.py play --storm`: Route 134 by the storm cave's rock in a thunderstorm, the Forgotten Regis' braille read (G19-k)
#define JADE_DEV_BOOT_LAIR 45 // `jade.py play --lair`: Atlas' Lair below the braille wall, the three Regis and three fainted Pokémon (G19-k)
#define JADE_DEV_BOOT_PILLAR 16 // `jade.py play --pillar`: Sky Pillar's summit below Rayquaza, rogue Zorua meeting 7 ahead (G10-i)
#define JADE_DEV_BOOT_SOOTO   8 // `jade.py play --sooto`: Sootopolis as vanilla's Rayquaza scene ends, rogue Zorua meeting 8 starts (G10-j)
#define JADE_DEV_BOOT_SHELLY 14 // `jade.py play --shelly`: the Weather Institute 1F below the stairs, Team Aqua inside, rogue Zorua meeting 5 upstairs (G10-g)
#define JADE_DEV_BOOT_NET    12 // `jade.py play --net`: Slateport at the museum door, the Devon Parts delivered, rogue Zorua meeting 3 ahead (G10-e)
#define JADE_DEV_BOOT_LISIA  10 // `jade.py play --lisia`: Slateport below the north exit, the Devon Parts delivered, Lisia's show ahead (goal 7)
#define JADE_DEV_BOOT_DEOXYS 17 // `jade.py play --deoxys`: Route 101, a double battle to try Deoxys's Cosmic Reversion (G6-f)
#define JADE_DEV_BOOT_BAG   18 // `jade.py play --bag`: Route 101, a varied party, an egg, TMs and berries to try the bag's party panel (G21-a)
#define JADE_DEV_BOOT_EVOLVE 19 // `jade.py play --evolve`: Route 101, Bulbasaur and Charmander (Exp. Share) one point short of Lv16, a weak wild battle (G21-d)
#define JADE_DEV_BOOT_COZMO 20 // `jade.py play --cozmo`: Route 114 below Meteor Falls, game cleared, Prof. Cozmo's call one step away (G10-k, Theta chapter T1)
#define JADE_DEV_BOOT_SPACE_CENTER 21 // `jade.py play --spacecenter`: Space Center 1F below the stairs, holding Cozmo's sample (G10-k, Theta chapter T2)
#define JADE_DEV_BOOT_BRIEFING 22 // `jade.py play --briefing`: Space Center 1F below the stairs, the urgent call just over (G10-k, Theta chapter T3)
#define JADE_DEV_BOOT_ZINNIA 23 // `jade.py play --zinnia`: Sky Pillar 5F below the stairs up, Zinnia waiting on the summit (G10-k, Theta chapter T4)
#define JADE_DEV_BOOT_ROAR 24 // `jade.py play --roar`: Sky Pillar 5F below the stairs, the chapter over, Kyogre and Groudon caught (G10-k, Theta chapter T9)
#define JADE_DEV_BOOT_RIDE 26 // `jade.py play --ride`: Sky Pillar's summit below Zinnia, her battle won, a full party (G10-k, Theta chapter T5)
#define JADE_DEV_BOOT_THETA 28 // `jade.py play --theta`: Sky Pillar 5F, Rayquaza lent, the space scene and the Theta-Deoxys battle (G10-k, Theta chapter T7)
#define JADE_DEV_BOOT_HOME 29 // `jade.py play --home`: Sky Pillar's summit as after the catch, the way home on black and the home scene (G10-k, Theta chapter T8)
#define JADE_DEV_BOOT_SPACE 27 // `jade.py play --space`: Route 101, straight into the space cutscene, then offered again (G10-k, Theta chapter T6)
#define JADE_DEV_BOOT_METEOR_RUN 25 // `jade.py play --meteorrun`: Route 101, straight into the meteor run, then offered again (G10-k, Theta chapter T5b)
#define JADE_DEV_BOOT_MAIL 30 // `jade.py play --mail`: Route 101 with the Mail Box, a Delibird delivery every 10 steps (G22)
#define JADE_DEV_BOOT_HOLIDAY 31 // `jade.py play --holiday`: Oldale's Pokémon Center below the nurse, each talk the next holiday's gift (G22-e)
#define JADE_DEV_BOOT_SIZES 32 // `jade.py play --sizes`: Route 101, a party of fixed sizes, a double battle against XL and S foes (goal 23)
#define JADE_DEV_BOOT_NEW_GAME 33 // `jade.py play --newgame`: the new-game settings, then the bag boot's party on Route 101 to try them (G24-c)
#define JADE_DEV_BOOT_QUESTS 34 // `jade.py play --quests`: Route 101 with the PokéNav, some quests in the log and three pop-ups on the way (G19-a)
#define JADE_DEV_BOOT_KARP 35 // `jade.py play --karp`: Dewford below the Magikarp fisherman, Magikarp M, XL and shiny XL in the party (G19-i)
#define JADE_DEV_BOOT_TRIPLE 42 // `jade.py play --triple`: Route 121 beside the dark triple grass, four Pokemon at 32 (goal 28, G28-i)
#define JADE_DEV_BOOT_WEATHERTAIL 43 // `jade.py play --weathertail`: below Treecko Village's square, 5 badges, the Weather Institute freed: The Weather Tail (G25-j)
#define JADE_DEV_BOOT_SURFRACE 52 // `jade.py play --surfrace`: Route 109's beach above the surf race organiser, 5 badges, money, Surfers of three speeds (G30)
#define JADE_DEV_BOOT_HOOH 53 // `jade.py play --hooh`: Route 120 in the rain as champion with the Eon Flute and the Rainbow Wing: soar for Ho-Oh over Mt. Pyre (G13-m)
#define JADE_DEV_BOOT_RAINBOW 50 // `jade.py play --rainbow`: Lavaridge below the Pokéfan, 8 badges, the three beasts caught: The Rainbow Wing (G19-t)
#define JADE_DEV_BOOT_GIVERS 44 // `jade.py play --givers`: Route 101 beside the hiding boy, 6 badges, Fly: the quest givers' quests (G25-d/e)
#define JADE_DEV_BOOT_OMEN   41 // `jade.py play --omen`: Fortree below the treehouse couple, 5 badges, The Bad Omen (G19-e)
#define JADE_DEV_BOOT_TREE   40 // `jade.py play --tree`: Fortree below the Pokémon Center, champion with a Zorua, Birch's Thousand-Year Tree call 3 steps away (G19-b)
#define JADE_DEV_BOOT_WOODS  39 // `jade.py play --woods`: Route 104 by Petalburg Woods, 4 badges, Birch's Sleepless Woods call 3 steps away (G19-f)
#define JADE_DEV_BOOT_ROGUES 38 // `jade.py play --rogues`: Route 119 below a rogue Scizor (tier II), champion, its report open, Birch's next report 3 steps away (G19-l)
#define JADE_DEV_BOOT_MEGASTONES 37 // `jade.py play --megastones`: Route 120 below the Absolite, champion, the Mega Ring, every Mega Stone out and its quests in the log (G19-j)
#define JADE_DEV_BOOT_DAYCARE 36 // `jade.py play --daycare`: Route 117 below the Day-Care man, out with A Hot Delivery's request, a Flame Body Slugma and an egg (G19-i)
#define JADE_DEV_BOOT_LATI   6 // `jade.py play --lati`: Route 118 below Steven's ledge, game cleared, the Lati scene ahead (G13)

extern const volatile u8 gJadeDevBootMode;

bool32 JadeDev_IsBootRom(void);
void JadeDev_StartBoot(void);
void JadeDev_OnNewGame(void);

#endif // GUARD_JADE_DEV_H

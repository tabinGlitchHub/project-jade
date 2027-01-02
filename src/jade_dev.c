// Project Jade developer test tools. Only reachable in non-release builds (DEBUG_OVERWORLD_MENU).
//
// Boot ROMs: `jade.py play --battle` (or `--rogue`, `--dexnav`, `--riki`, `--lisia`, `--soar`, `--lati`, `--pillar`, `--deoxys`...) copies the built ROM to out/project-jade-battle.gba
// (or -rogue.gba) and sets gJadeDevBootMode in the copy (its ROM address comes from the .map file), so that
// ROM always matches the last build without a second compile. It skips the copyright screen, intro and
// title screen and starts a new game:
// - JADE_DEV_BOOT_BATTLE: in Route 101's tall grass, running the debug menu's "Jade battle test" script
//   (data/scripts/debug.inc): a Lv50 test party, Instant text, x8 battle animations and a wild Snorlax
//   battle. R+Start > Scripts > Jade battle test starts another one.
// - JADE_DEV_BOOT_ROGUE: at Oldale Town's west exit, with the story set to just after the Pokédex and
//   Petalburg's Wally visit done (Debug_EventScript_JadeRogueTest), so the rogue Zorua scenes (G10-a) are
//   a few steps away: Route 102, Scott in Petalburg, then Petalburg Woods by the west door.
// - JADE_DEV_BOOT_DEXNAV: in Route 102's middle patch of tall grass (Debug_EventScript_JadeDexNavTest, goal 14):
//   the rogue test's story, the route's trainers beaten, every species of the route seen with a spread of
//   search levels, Poké Balls, a False Swipe Smeargle and the Mach Bike (to make the target flee).
// - JADE_DEV_BOOT_RIKI: on Route 106 outside Riki's house (G12), with the story set to just after Mr. Briney's
//   first sail to Dewford (Debug_EventScript_JadeRikiTest): badge 1, the PokéNav, the Letter and Devon Goods,
//   Lv10-16 Pokémon and ¥20,000 for the paid training.
// - JADE_DEV_BOOT_SOAR: in Ever Grande City at the League's door, the game cleared and holding the champion
//   title (Debug_EventScript_JadeChampionTest_Setup: a Lv75 party, badges, PokéNav with the League's number,
//   healing items; R+Start > Scripts has the champion test actions), plus every town, route and special place
//   visited, the Eon Flute and a Lv50 Latios in the party (Debug_EventScript_JadeSoarTest, goal 13).
// - JADE_DEV_BOOT_LISIA: in Slateport, one step below the north exit's trigger row (goal 7), with the story set to
//   just after the Devon Parts went to Capt. Stern and Scott's talk outside the museum (Debug_EventScript_JadeLisiaTest):
//   walk up for Lisia's show.
// - JADE_DEV_BOOT_GRANITE: on Route 106, one step below Granite Cave's door (G10-d), with the Riki boot's story
//   (just after the first sail to Dewford) and rogue Zorua meeting 1 done (Debug_EventScript_JadeGraniteTest):
//   walk up for meeting 2.
// - JADE_DEV_BOOT_NET: in Slateport on the tile below the museum's door (G10-e), with the Lisia boot's story
//   (the Devon Parts delivered, Scott's talk done) and rogue Zorua meeting 2 done (Debug_EventScript_JadeNetTest):
//   meeting 3 starts when the message closes.
// - JADE_DEV_BOOT_METEOR: in Meteor Falls 1F, two steps east of the Magma/Aqua scene's trigger (14,18), with the Net
//   boot's story and rogue Zorua meeting 3 done (Debug_EventScript_JadeMeteorTest): walk left for the vanilla scene,
//   then Cozmo leaves and the second Cozmo waits in the north-east nook (G10-f).
// - JADE_DEV_BOOT_SHELLY: in the Weather Institute 1F, below the stairs, with the Meteor boot's story, rogue Zorua
//   meeting 4 done and Team Aqua still holding the Institute (Debug_EventScript_JadeShellyTest): go up the stairs
//   and step off them for meeting 5 (G10-g). Only the Institute is set up; the story outside stops at Slateport.
// - JADE_DEV_BOOT_HIDEOUT: in the Magma Hideout 4F, on the corridor below Tabitha, with the Shelly boot's story, rogue
//   Zorua meeting 5 done and the party raised to Lv32 (Debug_EventScript_JadeHideoutTest): walk left and up
//   for meeting 6 (G10-h). Only the hideout's 4F is set up; Maxie and Groudon are still ahead.
// - JADE_DEV_BOOT_PILLAR: on Sky Pillar's summit, one step below vanilla's Rayquaza trigger (14,9), with the Hideout
//   boot's story plus meeting 6 done, vanilla's story up to Wallace opening the pillar, seven badges and the party
//   at Lv45 (Debug_EventScript_JadePillarTest): walk up for meeting 7 (G10-i).
// - JADE_DEV_BOOT_SOOTO: in Sootopolis at the Pokémon Center's door, with the Pillar boot's story, meeting 7 done and
//   vanilla's Rayquaza scene just over, five Pokémon in the party (Debug_EventScript_JadeSootoTest): its white-fade
//   warp runs again, and meeting 8 starts when it ends (G10-j).
// - JADE_DEV_BOOT_DEOXYS: in Route 101's tall grass like the battle boot, running the debug menu's "Jade Deoxys test"
//   (Debug_EventScript_JadeDeoxysTest, G6-f): Deoxys, Smeargle (Gastro Acid, Worry Seed, Simple Beam, Entrainment),
//   Weezing (Neutralizing Gas) and a Deoxys-Speed, in a double battle with two Blissey.
//   R+Start > Scripts > Jade Deoxys test starts another one.
// - JADE_DEV_BOOT_BAG: on Route 101 like the battle boot, running Debug_EventScript_JadeBagTest (G21): a varied
//   party with an egg, TMs (some learnable by all, some by few, one a party member knows) and berries.
// - JADE_DEV_BOOT_MAIL: on Route 101 like the battle boot, running Debug_EventScript_JadeMailTest (G22): the bag
//   boot's party and the Mail Box; Delibird comes every 10 steps (a test present while the gift list is empty).
// - JADE_DEV_BOOT_HOLIDAY: in Oldale's Pokémon Center below the nurse, with the bag boot's party
//   (Debug_EventScript_JadeHolidayTest, G22-e): each talk with her gives the next holiday's gift, whatever the date.
// - JADE_DEV_BOOT_SIZES: on Route 101 like the battle boot, running Debug_EventScript_JadeSizesTest (goal 23): a party
//   of fixed sizes and a double battle against an XL Aggron and an S Natu; then the XL Aggron follows.
// - JADE_DEV_BOOT_NEW_GAME: the new-game settings steps first (G24-c), then as the bag boot, to try them.
// - JADE_DEV_BOOT_EVOLVE: on Route 101 like the battle boot, running Debug_EventScript_JadeEvolveTest (G21-d): a
//   Lv2 wild Wurmple against Bulbasaur and Charmander (holding an Exp. Share), both one point short of Lv16.
// - JADE_DEV_BOOT_METEOR_RUN: on Route 101 like the battle boot, running Debug_EventScript_JadeMeteorRunTest (G10-k,
//   Theta chapter T5b): the meteor run at once, on Hard; back on the field it shows the damage taken, gives the Nuggets and offers another run.
// - JADE_DEV_BOOT_SPACE: on Route 101 like the battle boot, running Debug_EventScript_JadeSpaceTest (G10-k, Theta
//   chapter T6): the space cutscene at once (Mega Evolution, Dragon Ascent, the face-off), then offered again.
// - JADE_DEV_BOOT_COZMO: on Route 114, two steps below Meteor Falls' door, the champion test's cleared game (a Lv75
//   party with Surf and Waterfall users) and the Theta chapter's step counter one short of Prof. Cozmo's call
//   (Debug_EventScript_JadeCozmoTest, G10-k chunk T1): one step for the call, then Meteor Falls 1F's light-shaft nook
//   (Cozmo), and the Shelgon's den in B1F 2R.
// - JADE_DEV_BOOT_SPACE_CENTER / _BRIEFING: in the Mossdeep Space Center 1F, two tiles below the stairs up (13,1),
//   the Cozmo boot's cleared game (G10-k, Theta chapter T2/T3). SPACE_CENTER: holding the Meteor Sample, Cozmo's
//   errand given (DELIVER): go up and give it to the Director. BRIEFING: the Space Center's call just came (URGENT):
//   go up for the briefing and Zinnia's reveal.
// - JADE_DEV_BOOT_ZINNIA: Sky Pillar 5F, two tiles below the stairs up to the summit (10,1), the Cozmo boot's cleared
//   game after the briefing (TO_PILLAR, Space Suit in the bag, Sky Pillar as after Sootopolis): go up for Zinnia's
//   scene and battle (G10-k, Theta chapter T4).
// - JADE_DEV_BOOT_ROAR: the same place, the chapter over (DONE) with Kyogre and Groudon caught (in the PC): the first
//   step brings the distant roar; upstairs, quest 4's Rayquaza (G10-k, Theta chapter T9).
// - JADE_DEV_BOOT_RIDE: the same place; its script sets Zinnia's battle as won (PROVEN, the Mega Ring) and warps
//   onto the summit below her (14,10) with the cleared game's full party: talk to her for the PC choice, Rayquaza
//   joining and the take-off into the meteor run (G10-k, Theta chapter T5).
// - JADE_DEV_BOOT_THETA: the same place, PROVEN; its script lends Rayquaza (the sixth Pokémon to the PC), can empty
//   the bag's balls (the Cherish Ball), then the space cutscene and the Theta-Deoxys battle; after the catch, another
//   go (G10-k, Theta chapter T7).
// - JADE_DEV_BOOT_HOME: Sky Pillar's summit at 14,8 (the take-off spot), the chapter's vars set before the warp so
//   the summit sets itself up at PROVEN; its script puts the field as the take-off leaves it and plays the way home
//   on black and the home scene (G10-k, Theta chapter T8).
// - JADE_DEV_BOOT_KARP: in Dewford below the Magikarp fisherman (G19-i, Debug_EventScript_JadeKarpTest): Magikarp M,
//   XL and shiny XL in the party, for the request, the reward and the shiny Feebas trade.
// - JADE_DEV_BOOT_LAIR: in Atlas' Lair two steps below the braille wall (G19-k, Debug_EventScript_JadeLairTest): the
//   champion boot's save outside a Nuzlocke run, the Eon Flute, the three Regis and three fainted Pokémon, Ultra Balls.
// - JADE_DEV_BOOT_BIRDS: the champion boot's save outside a Nuzlocke run, the Eon Flute and Ultra Balls, on Route 125 in
//   winter (G19-r, Debug_EventScript_JadeBirdsTest); the script asks which bird and moves to Route 110 in autumn for
//   Zapdos or Lavaridge in summer for Moltres (Debug_JadeBirdsSeason). Soaring, the bird circles its landmark.
// - JADE_DEV_BOOT_CLOUDS: the soar boot's save (Ever Grande, champion, the Eon Flute, every place visited) outside a
//   Nuzlocke run, with Ultra Balls (G13-j, Debug_EventScript_JadeCloudsTest): soaring, a rustling cloud shows up just
//   ahead on the right after a second and a half.
// - JADE_DEV_BOOT_MIRAGE: the clouds boot's save at Ever Grande (G13-f, Debug_EventScript_JadeMirageTest): the boot asks which
//   type's Mirage spot is out (the one nearest Ever Grande: island east of Shoal Cave, forest east of Mossdeep, mountain or
//   cave south-east), Debug_JadeMirageSpot. Soar to it and land; its Pokémon are at the champion's levels.
// - JADE_DEV_BOOT_LUGIA: underwater on Route 126 north of the seaweed trench (G19-s, Debug_EventScript_JadeLugiaTest): the
//   champion boot's save outside a Nuzlocke run, the three soaring birds caught, Swampert with Surf and Dive, Ultra Balls.
//   Lugia's shadow passes at once; swim down into the trench for the battle.
// - JADE_DEV_BOOT_STORM: on Route 134 three steps below the storm cave's rock (G19-k, Debug_EventScript_JadeStormTest): the
//   champion boot's save outside a Nuzlocke run, Swampert with Surf, the Eon Flute, the small braille read; Route 134 always
//   storms in this ROM (src/jade_storm_cave.c), so the lightning scene plays at once, then the cave and its two Regis.
// - JADE_DEV_BOOT_MEGASTONES: on Route 120 three steps below the Absolite's twinkle (G19-j,
//   Debug_EventScript_JadeMegaStonesTest): the champion boot's save, FLY anywhere, the Mega Ring, the stones and quests.
// - JADE_DEV_BOOT_TRIPLE: on Route 121 one step right of the dark triple grass (goal 28, G28-i,
//   Debug_EventScript_JadeTripleTest): four Pokemon at 32, Poke Balls and Potions; the Aqua grunts and Jessica are out of the way.
// - JADE_DEV_BOOT_WOODS: on Route 104 below the spot where the Slakoth keeper will stand, 4 badges (G19-f,
//   Debug_EventScript_JadeWoodsTest): Birch's Sleepless Woods call comes after 3 steps, then the keeper and her Slakoth
//   appear; the Zorua chase and the Devon scene in the woods are done. Debug_EventScript_JadeWoodsEnter (for captures)
//   warps into the woods' north part, west of the north-east strip.
// - JADE_DEV_BOOT_TREE: in Fortree two steps below the Pokémon Center's door (G19-b, Debug_EventScript_JadeTreeTest):
//   the champion boot's save with a Zorua in the last party slot; Birch's Thousand-Year Tree call comes after 3 steps,
//   then Chansey is at the counter. Debug_EventScript_JadeTreeEdge (for captures) warps onto Route 120 two steps above the forest's edge.
// - JADE_DEV_BOOT_GIVERS: on Route 101, five steps right of the hiding boy (G25-d/e, Debug_EventScript_JadeGiversTest):
//   6 badges, every town to Fly to, a party for Surf, Strength and Fly and a Lotad for the artist's first page.
// - JADE_DEV_BOOT_HOOH: the birds boot's save (champion, the Eon Flute, Ultra Balls, outside a Nuzlocke run) plus the
//   Rainbow Wing, on Route 120 in its rain (G13-m, Debug_EventScript_JadeHoOhTest): one step in the rain, then the
//   Eon Flute: Ho-Oh circles Mt. Pyre under a rainbow.
// - JADE_DEV_BOOT_RAINBOW: in Lavaridge right below the Pokéfan outside the Pokémon Center (G19-t,
//   Debug_EventScript_JadeRainbowTest): 8 badges, Entei, Raikou and Suicune caught in the Pokédex, Mt. Chimney and Mt. Pyre
//   after their story (the teams gone, the orbs back), a party at 50-55 with Fly: talk to him for The Rainbow Wing.
// - JADE_DEV_BOOT_WEATHERTAIL: in Treecko Village, 6 steps below the square (G25-j, Debug_EventScript_JadeWeatherTailTest):
//   5 badges, the Weather Institute freed, 4 Pokémon; walking up starts The Weather Tail.
// - JADE_DEV_BOOT_DAYCARE: on Route 117 below the Day-Care man, who is out with A Hot Delivery's request (4 badges, a
//   stay and the 200 steps set before the warp; Debug_EventScript_JadeDaycareTest): a Flame Body Slugma holding
//   Charcoal and an egg one cycle from hatching, to give the Slugma, then leave the egg in his incubator.
// - JADE_DEV_BOOT_LATI: the same cleared game on Route 118, two steps below Steven's trigger, with his
//   scene not seen yet (Debug_EventScript_JadeLatiTest, goal 13): walk up for Steven, the Latis, Southern Island.

#include "global.h"
#include "difficulty.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "jade_dev.h"
#include "jade_mirage.h"
#include "jade_run_settings.h"
#include "jade_season.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "constants/jade_quest_npcs.h"
#include "constants/jade_theta.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "constants/vars.h"

// Only jade.py sets this, in the copied ROM. volatile, so the compiler never folds the value in.
const volatile u8 gJadeDevBootMode = JADE_DEV_BOOT_NONE;

extern const u8 Debug_EventScript_Script_1[];
extern const u8 Debug_EventScript_JadeRogueTest[];
extern const u8 Debug_EventScript_JadeDexNavTest[];
extern const u8 Debug_EventScript_JadeRikiTest[];
extern const u8 Debug_EventScript_JadeSoarTest[];
extern const u8 Debug_EventScript_JadeLatiTest[];
extern const u8 Debug_EventScript_JadeSurfTest[];
extern const u8 Debug_EventScript_JadeLisiaTest[];
extern const u8 Debug_EventScript_JadeGraniteTest[];
extern const u8 Debug_EventScript_JadeNetTest[];
extern const u8 Debug_EventScript_JadeMeteorTest[];
extern const u8 Debug_EventScript_JadeShellyTest[];
extern const u8 Debug_EventScript_JadeHideoutTest[];
extern const u8 Debug_EventScript_JadePillarTest[];
extern const u8 Debug_EventScript_JadeSootoTest[];
extern const u8 Debug_EventScript_JadeDeoxysTest[];
extern const u8 Debug_EventScript_JadeBagTest[];
extern const u8 Debug_EventScript_JadeEvolveTest[];
extern const u8 Debug_EventScript_JadeMailTest[];
extern const u8 Debug_EventScript_JadeHolidayTest[];
extern const u8 Debug_EventScript_JadeQuestTest[];
extern const u8 Debug_EventScript_JadeKarpTest[];
extern const u8 Debug_EventScript_JadeDaycareTest[];
extern const u8 Debug_EventScript_JadeLairTest[];
extern const u8 Debug_EventScript_JadeStormTest[];
extern const u8 Debug_EventScript_JadeBirdsTest[];
extern const u8 Debug_EventScript_JadeHoOhTest[];
extern const u8 Debug_EventScript_JadeLugiaTest[];
extern const u8 Debug_EventScript_JadeCloudsTest[];
extern const u8 Debug_EventScript_JadeSkyTest[];
extern const u8 Debug_EventScript_JadeMirageTest[];
extern const u8 Debug_EventScript_JadeMegaStonesTest[];
extern const u8 Debug_EventScript_JadeTripleTest[];
extern const u8 Debug_EventScript_JadeRoguesTest[];
extern const u8 Debug_EventScript_JadeWoodsTest[];
extern const u8 Debug_EventScript_JadeTreeTest[];
extern const u8 Debug_EventScript_JadeOmenTest[];
extern const u8 Debug_EventScript_JadeWeatherTailTest[];
extern const u8 Debug_EventScript_JadeGiversTest[];
extern const u8 Debug_EventScript_JadeRainbowTest[];
extern const u8 Debug_EventScript_JadeSurfRaceTest[];
extern const u8 Debug_EventScript_JadeBushesTest[];
extern const u8 Debug_EventScript_JadeSizesTest[];
extern const u8 Debug_EventScript_JadeMeteorRunTest[];
extern const u8 Debug_EventScript_JadeSpaceTest[];
extern const u8 Debug_EventScript_JadeThetaTest[];
extern const u8 Debug_EventScript_JadeHomeTest[];
extern const u8 Debug_EventScript_JadeCozmoTest[];
extern const u8 Debug_EventScript_JadeSpaceCenterTest[];
extern const u8 Debug_EventScript_JadeBriefingTest[];
extern const u8 Debug_EventScript_JadeZinniaTest[];
extern const u8 Debug_EventScript_JadeRideTest[];
extern const u8 Debug_EventScript_JadeRoarTest[];

// Tall grass, away from Route 101's NPCs and story triggers.
#define BOOT_BATTLE_X 14
#define BOOT_BATTLE_Y 35
// Oldale Town, two steps from its west exit to Route 102.
#define BOOT_ROGUE_X 2
#define BOOT_ROGUE_Y 10
// Ever Grande City, one step south of the Pokémon League's door.
#define BOOT_CHAMPION_X 18
#define BOOT_CHAMPION_Y 6
// Route 102's middle patch of tall grass, away from its trainers and the rogue Zorua trigger (x 46).
#define BOOT_DEXNAV_X 49
#define BOOT_DEXNAV_Y 9
// Route 106, one step south of Riki's door.
#define BOOT_RIKI_X 66
#define BOOT_RIKI_Y 17
// Route 118, two steps below Steven's trigger tiles (43-45, 11).
#define BOOT_LATI_X 74
#define BOOT_LATI_Y 13
// Slateport City, one step below Lisia's trigger row at the north exit (x 16-20, y 5); not under the market awning (rows 7-8).
#define BOOT_GRANITE_X 48
#define BOOT_GRANITE_Y 17

// Slateport City, the tile below the Oceanic Museum's left door (30,26), where the player comes out.
#define BOOT_NET_X 30
#define BOOT_NET_Y 27

// Route 114, two tiles below Meteor Falls' door (8,63).
#define BOOT_COZMO_X 8
#define BOOT_COZMO_Y 65

// Sky Pillar 5F, two tiles below the stairs up to the summit (10,1).
#define BOOT_ZINNIA_X 10
#define BOOT_ZINNIA_Y 3

// The Mossdeep Space Center 1F, two tiles below the stairs up to 2F (13,1).
#define BOOT_SPACE_CENTER_X 13
#define BOOT_SPACE_CENTER_Y 3

// Meteor Falls 1F, on the ledge two tiles east of the Magma scene's trigger (14,18).
#define BOOT_METEOR_X 16
#define BOOT_METEOR_Y 18

// The Weather Institute 1F, the tile below the stairs up (17,1), out of the grunt at 15,3's sight (he looks west).
#define BOOT_SHELLY_X 17
#define BOOT_SHELLY_Y 2

// The Magma Hideout 4F, the corridor below Tabitha (25-30,12), out of the grunts' sight on row 13.
#define BOOT_HIDEOUT_X 28
#define BOOT_HIDEOUT_Y 12

// Sky Pillar's summit, the corridor tile below vanilla's Rayquaza trigger (14,9).
#define BOOT_PILLAR_X 14
#define BOOT_PILLAR_Y 10

// Sootopolis, the Pokémon Center's door: where vanilla's Rayquaza scene warps the player at its end.
#define BOOT_SOOTO_X 43
#define BOOT_SOOTO_Y 32

#define BOOT_LISIA_X 18
#define BOOT_LISIA_Y 6
// Route 109, a shore tile with open water three tiles south (checked in jade/tools/mapview.py's water set).
#define BOOT_SURF_X 18
#define BOOT_SURF_Y 31
// Route 101's state after Prof. Birch's rescue, so its story triggers stay off.
#define ROUTE101_STATE_AFTER_RESCUE 3

bool32 JadeDev_IsBootRom(void)
{
    return DEBUG_OVERWORLD_MENU && gJadeDevBootMode != JADE_DEV_BOOT_NONE;
}

// From CB2_InitCopyrightScreenAfterBootup, once the save is loaded: straight to a new game.
void JadeDev_StartBoot(void)
{
    static const u8 sText_PlayerName[] = _("JADE");

    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    gSaveBlock2Ptr->playerGender = MALE;
    StringCopy_PlayerName(gSaveBlock2Ptr->playerName, sText_PlayerName);
    SetMainCallback2(gJadeDevBootMode == JADE_DEV_BOOT_NEW_GAME ? CB2_JadeRunSettings : CB2_NewGame);
}

static void FieldCB_BootBattle(void)
{
    ScriptContext_SetupScript(Debug_EventScript_Script_1);
    ScriptContext_Stop(); // FieldCB_ContinueScriptHandleMusic starts it once the screen has faded in.
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootRogue(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeRogueTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootDexNav(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeDexNavTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootRiki(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeRikiTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootLati(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeLatiTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootSurf(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeSurfTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootLisia(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeLisiaTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootGranite(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeGraniteTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootNet(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeNetTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootCozmo(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeCozmoTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootZinnia(void)
{
    if (gJadeDevBootMode == JADE_DEV_BOOT_RIDE)
        ScriptContext_SetupScript(Debug_EventScript_JadeRideTest);
    else if (gJadeDevBootMode == JADE_DEV_BOOT_THETA)
        ScriptContext_SetupScript(Debug_EventScript_JadeThetaTest);
    else
        ScriptContext_SetupScript(gJadeDevBootMode == JADE_DEV_BOOT_ROAR ? Debug_EventScript_JadeRoarTest : Debug_EventScript_JadeZinniaTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootHome(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeHomeTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootSpaceCenter(void)
{
    ScriptContext_SetupScript(gJadeDevBootMode == JADE_DEV_BOOT_BRIEFING ? Debug_EventScript_JadeBriefingTest : Debug_EventScript_JadeSpaceCenterTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootMeteor(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeMeteorTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootShelly(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeShellyTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootHideout(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeHideoutTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootPillar(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadePillarTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootSooto(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeSootoTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootDeoxys(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeDeoxysTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootBag(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeBagTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootMail(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeMailTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootQuests(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeQuestTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootKarp(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeKarpTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootClouds(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeCloudsTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootSky(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeSkyTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootMirage(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeMirageTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

// VAR_0x8004: the spot (src/data/jade_soar_spots.h, sJadeSoarMirages)
void Debug_JadeMirageSpot(void)
{
    JadeMirage_DebugSetSpot(gSpecialVar_0x8004);
}

static void FieldCB_BootLugia(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeLugiaTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootHoOh(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeHoOhTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootBirds(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeBirdsTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

// The season the next map is drawn in (before the script's warp): VAR_0x8004 = JADE_* season. With all eight Badges the
// season is the save's base alone.
void Debug_JadeBirdsSeason(void)
{
    gSaveBlock2Ptr->jadeSeasonBase = gSpecialVar_0x8004 + 1;
    gSaveBlock2Ptr->jadeSeasonSteps = 0;
}

static void FieldCB_BootStorm(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeStormTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootLair(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeLairTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

// callnative in Debug_EventScript_JadeLairTest: the party the wall asks for.
void Debug_JadeLairSetParty(void)
{
    static const u16 sRegis[] = {SPECIES_REGIROCK, SPECIES_REGICE, SPECIES_REGISTEEL};
    u32 i, hp = 0;

    for (i = 0; i < ARRAY_COUNT(sRegis); i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        CreateMon(mon, sRegis[i], 70, Random32(), OTID_STRUCT_PLAYER_ID);
        GiveMonInitialMoveset(mon);
        CalculateMonStats(mon);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(sRegis[i]), FLAG_SET_SEEN);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(sRegis[i]), FLAG_SET_CAUGHT);
        SetMonData(&gParties[B_TRAINER_PLAYER][3 + i], MON_DATA_HP, &hp);
    }
    CalculatePlayerPartyCount();
}

static void FieldCB_BootMegaStones(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeMegaStonesTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootTriple(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeTripleTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootRogues(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeRoguesTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootTree(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeTreeTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootOmen(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeOmenTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootWeatherTail(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeWeatherTailTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootGivers(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeGiversTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootSurfRace(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeSurfRaceTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootBushes(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeBushesTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootRainbow(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeRainbowTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootWoods(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeWoodsTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootDaycare(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeDaycareTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootHoliday(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeHolidayTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootSizes(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeSizesTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootEvolve(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeEvolveTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootMeteorRun(void)
{
    SetCurrentDifficultyLevel(DIFFICULTY_HARD);     // user, 2026-12-25: try the run on Hard (150 HP)
    ScriptContext_SetupScript(Debug_EventScript_JadeMeteorRunTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootSpace(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeSpaceTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootSoar(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeSoarTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

// From CB2_NewGame, before the map loads: start where the boot mode's test is instead of the moving truck.
void JadeDev_OnNewGame(void)
{
    if (!JadeDev_IsBootRom())
        return;
    VarSet(VAR_ROUTE101_STATE, ROUTE101_STATE_AFTER_RESCUE);
    if (gJadeDevBootMode == JADE_DEV_BOOT_ROGUE)
    {
        SetWarpDestination(MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), WARP_ID_NONE, BOOT_ROGUE_X, BOOT_ROGUE_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootRogue;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_KARP)
    {
        SetWarpDestination(MAP_GROUP(MAP_DEWFORD_TOWN), MAP_NUM(MAP_DEWFORD_TOWN), WARP_ID_NONE, 10, 1);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootKarp;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_TRIPLE)
    {
        FlagSet(FLAG_HIDE_ROUTE_121_TEAM_AQUA_GRUNTS);
        FlagSet(TRAINER_FLAGS_START + TRAINER_JESSICA_1);
        SetWarpDestination(MAP_GROUP(MAP_ROUTE121), MAP_NUM(MAP_ROUTE121), WARP_ID_NONE, 27, 7);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootTriple;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_CLOUDS)
    {
        SetWarpDestination(MAP_GROUP(MAP_EVER_GRANDE_CITY), MAP_NUM(MAP_EVER_GRANDE_CITY), WARP_ID_NONE, BOOT_CHAMPION_X, BOOT_CHAMPION_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootClouds;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_SKY)
    {
        SetWarpDestination(MAP_GROUP(MAP_EVER_GRANDE_CITY), MAP_NUM(MAP_EVER_GRANDE_CITY), WARP_ID_NONE, BOOT_CHAMPION_X, BOOT_CHAMPION_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootSky;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_MIRAGE)
    {
        SetWarpDestination(MAP_GROUP(MAP_EVER_GRANDE_CITY), MAP_NUM(MAP_EVER_GRANDE_CITY), WARP_ID_NONE, BOOT_CHAMPION_X, BOOT_CHAMPION_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootMirage;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_LUGIA)
    {
        // before the warp, so the map's transition script sees the birds done: caught (flag set, not pending)
        for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
            FlagSet(flag);
        FlagSet(FLAG_SYS_GAME_CLEAR);
        FlagSet(FLAG_JADE_DEFEATED_ARTICUNO);
        FlagSet(FLAG_JADE_DEFEATED_ZAPDOS);
        FlagSet(FLAG_JADE_DEFEATED_MOLTRES);
        FlagSet(FLAG_JADE_LUGIA_STIRRED);
        SetWarpDestination(MAP_GROUP(MAP_UNDERWATER_ROUTE126), MAP_NUM(MAP_UNDERWATER_ROUTE126), WARP_ID_NONE, 34, 10);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootLugia;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_HOOH)
    {
        // before the warp: champion, so Route 120's weather and the soaring map are the post-game's
        for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
            FlagSet(flag);
        FlagSet(FLAG_SYS_GAME_CLEAR);
        FlagClear(FLAG_JADE_SOAR_AFTER_RAIN);
        SetWarpDestination(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), WARP_ID_NONE, 38, 65);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootHoOh;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_BIRDS)
    {
        // before the warp: the ground is drawn in winter, after the first Hall of Fame
        for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
            FlagSet(flag);
        FlagSet(FLAG_SYS_GAME_CLEAR);
        gSaveBlock2Ptr->jadeSeasonBase = JADE_WINTER + 1;
        SetWarpDestination(MAP_GROUP(MAP_ROUTE125), MAP_NUM(MAP_ROUTE125), WARP_ID_NONE, 20, 21);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootBirds;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_STORM)
    {
        // before the warp: Route 134's weather and map scripts look at them
        FlagSet(FLAG_JADE_ATLAS_CAVE_OPEN);
        FlagSet(FLAG_JADE_ATLAS_WALL_OPEN);
        FlagSet(FLAG_JADE_HEARD_FORGOTTEN_REGIS);
        SetWarpDestination(MAP_GROUP(MAP_ROUTE134), MAP_NUM(MAP_ROUTE134), WARP_ID_NONE, 26, 30);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootStorm;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_LAIR)
    {
        FlagSet(FLAG_JADE_ATLAS_CAVE_OPEN);
        FlagSet(FLAG_JADE_FOUND_PACIFIDLOG_LILYCOVE_ROCK);
        SetWarpDestination(MAP_GROUP(MAP_ATLAS_LAIR), MAP_NUM(MAP_ATLAS_LAIR), WARP_ID_NONE, 8, 23);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootLair;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_MEGASTONES)
    {
        SetWarpDestination(MAP_GROUP(MAP_ROUTE120), MAP_NUM(MAP_ROUTE120), WARP_ID_NONE, 38, 65);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootMegaStones;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_ROGUES)
    {
        SetWarpDestination(MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119), WARP_ID_NONE, 33, 10);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootRogues;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_TREE)
    {
        SetWarpDestination(MAP_GROUP(MAP_FORTREE_CITY), MAP_NUM(MAP_FORTREE_CITY), WARP_ID_NONE, 5, 8);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootTree;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_OMEN)
    {
        u32 i;
        for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE05_GET; i++)
            FlagSet(i);
        FlagSet(FLAG_VISITED_FORTREE_CITY); // before the warp: Fortree's map script puts the couple out on first visit
        SetWarpDestination(MAP_GROUP(MAP_FORTREE_CITY), MAP_NUM(MAP_FORTREE_CITY), WARP_ID_NONE, 12, 18);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootOmen;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_WEATHERTAIL)
    {
        u32 i;
        for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE05_GET; i++)
            FlagSet(i);
        VarSet(VAR_WEATHER_INSTITUTE_STATE, 1); // before the warp: the village's map script looks at it
        FlagSet(FLAG_JADE_HEARD_OF_TREECKO_VILLAGE);
        FlagSet(FLAG_JADE_FOUND_FORTREE_LILYCOVE_JUNGLE);
        SetWarpDestination(MAP_GROUP(MAP_TREECKO_VILLAGE), MAP_NUM(MAP_TREECKO_VILLAGE), WARP_ID_NONE, 16, 26);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootWeatherTail;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_GIVERS)
    {
        static const u16 sVisited[] = {
            FLAG_VISITED_LITTLEROOT_TOWN, FLAG_VISITED_OLDALE_TOWN, FLAG_VISITED_PETALBURG_CITY, FLAG_VISITED_RUSTBORO_CITY,
            FLAG_VISITED_DEWFORD_TOWN, FLAG_VISITED_SLATEPORT_CITY, FLAG_VISITED_MAUVILLE_CITY, FLAG_VISITED_VERDANTURF_TOWN,
            FLAG_VISITED_FALLARBOR_TOWN, FLAG_VISITED_LAVARIDGE_TOWN, FLAG_VISITED_FORTREE_CITY, FLAG_VISITED_PACIFIDLOG_TOWN,
        };
        u32 i;
        for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE06_GET; i++)
            FlagSet(i);
        for (i = 0; i < ARRAY_COUNT(sVisited); i++)
            FlagSet(sVisited[i]);
        SetWarpDestination(MAP_GROUP(MAP_ROUTE101), MAP_NUM(MAP_ROUTE101), WARP_ID_NONE, 7, 24);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootGivers;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_SURFRACE)
    {
        // the beach's southern tip, one tile above the organiser (18,23), facing him
        SetWarpDestination(MAP_GROUP(MAP_ROUTE109), MAP_NUM(MAP_ROUTE109), WARP_ID_NONE, 18, 22);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootSurfRace;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_BUSHES)
    {
        // one tile below the thicket hollow's bush (61,7), facing it (G3-p)
        SetWarpDestination(MAP_GROUP(MAP_ROUTE117), MAP_NUM(MAP_ROUTE117), WARP_ID_NONE, 61, 8);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootBushes;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_RAINBOW)
    {
        static const u16 sBeasts[] = {SPECIES_ENTEI, SPECIES_RAIKOU, SPECIES_SUICUNE};
        u32 i;
        // Before the warp: Lavaridge's map script shows the fan once the three are caught.
        for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE08_GET; i++)
            FlagSet(i);
        for (i = 0; i < ARRAY_COUNT(sBeasts); i++)
        {
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(sBeasts[i]), FLAG_SET_SEEN);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(sBeasts[i]), FLAG_SET_CAUGHT);
        }
        FlagSet(FLAG_VISITED_LAVARIDGE_TOWN);
        FlagSet(FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY);
        FlagSet(FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA);
        FlagSet(FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA);
        FlagSet(FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE);
        FlagSet(FLAG_HIDE_MT_PYRE_SUMMIT_MAXIE);
        FlagSet(FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA);
        VarSet(VAR_MT_PYRE_STATE, 3);
        SetWarpDestination(MAP_GROUP(MAP_LAVARIDGE_TOWN), MAP_NUM(MAP_LAVARIDGE_TOWN), WARP_ID_NONE, 11, 8);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootRainbow;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_WOODS)
    {
        u32 i;
        for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE04_GET; i++)
            FlagSet(i);
        SetWarpDestination(MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), WARP_ID_NONE, 20, 43);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootWoods;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_DAYCARE)
    {
        u32 i;
        // Before the warp: Route 117's map script puts the man outside the fence when his request is ready.
        for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE04_GET; i++)
            FlagSet(i);
        FlagSet(FLAG_JADE_DAYCARE_DEPOSITED);
        VarSet(VAR_JADE_HOT_DELIVERY_STEPS, HOT_DELIVERY_STEPS);
        SetWarpDestination(MAP_GROUP(MAP_ROUTE117), MAP_NUM(MAP_ROUTE117), WARP_ID_NONE, 47, 7);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootDaycare;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_HOLIDAY)
    {
        SetWarpDestination(MAP_GROUP(MAP_OLDALE_TOWN_POKEMON_CENTER_1F), MAP_NUM(MAP_OLDALE_TOWN_POKEMON_CENTER_1F), WARP_ID_NONE, 7, 4);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootHoliday;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_DEXNAV)
    {
        SetWarpDestination(MAP_GROUP(MAP_ROUTE102), MAP_NUM(MAP_ROUTE102), WARP_ID_NONE, BOOT_DEXNAV_X, BOOT_DEXNAV_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootDexNav;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_SURF || gJadeDevBootMode == JADE_DEV_BOOT_SURF_BLOB)
    {
        // The start tile is water, so the map load itself puts the player into Surf: the mount must be chosen before it.
        if (gJadeDevBootMode != JADE_DEV_BOOT_SURF_BLOB)
            VarSet(VAR_JADE_SURF_MON, SPECIES_LAPRAS);
        SetWarpDestination(MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119), WARP_ID_NONE, BOOT_SURF_X, BOOT_SURF_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootSurf;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_SOAR)
    {
        SetWarpDestination(MAP_GROUP(MAP_EVER_GRANDE_CITY), MAP_NUM(MAP_EVER_GRANDE_CITY), WARP_ID_NONE, BOOT_CHAMPION_X, BOOT_CHAMPION_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootSoar;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_LATI)
    {
        SetWarpDestination(MAP_GROUP(MAP_ROUTE118), MAP_NUM(MAP_ROUTE118), WARP_ID_NONE, BOOT_LATI_X, BOOT_LATI_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootLati;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_GRANITE)
    {
        SetWarpDestination(MAP_GROUP(MAP_ROUTE106), MAP_NUM(MAP_ROUTE106), WARP_ID_NONE, BOOT_GRANITE_X, BOOT_GRANITE_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootGranite;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_COZMO)
    {
        SetWarpDestination(MAP_GROUP(MAP_ROUTE114), MAP_NUM(MAP_ROUTE114), WARP_ID_NONE, BOOT_COZMO_X, BOOT_COZMO_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootCozmo;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_ZINNIA || gJadeDevBootMode == JADE_DEV_BOOT_ROAR || gJadeDevBootMode == JADE_DEV_BOOT_RIDE
     || gJadeDevBootMode == JADE_DEV_BOOT_THETA)
    {
        SetWarpDestination(MAP_GROUP(MAP_SKY_PILLAR_5F), MAP_NUM(MAP_SKY_PILLAR_5F), WARP_ID_NONE, BOOT_ZINNIA_X, BOOT_ZINNIA_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootZinnia;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_HOME)
    {
        // before the warp, so the summit's ON_TRANSITION shows Zinnia and Rayquaza (JadeTheta_EventScript_SummitSetup)
        VarSet(VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1);
        VarSet(VAR_SKY_PILLAR_STATE, 3);
        VarSet(VAR_JADE_THETA, JADE_THETA_PROVEN);
        SetWarpDestination(MAP_GROUP(MAP_SKY_PILLAR_TOP), MAP_NUM(MAP_SKY_PILLAR_TOP), WARP_ID_NONE, 14, 8);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootHome;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_SPACE_CENTER || gJadeDevBootMode == JADE_DEV_BOOT_BRIEFING)
    {
        SetWarpDestination(MAP_GROUP(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F), MAP_NUM(MAP_MOSSDEEP_CITY_SPACE_CENTER_1F), WARP_ID_NONE, BOOT_SPACE_CENTER_X, BOOT_SPACE_CENTER_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootSpaceCenter;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_METEOR)
    {
        SetWarpDestination(MAP_GROUP(MAP_METEOR_FALLS_1F_1R), MAP_NUM(MAP_METEOR_FALLS_1F_1R), WARP_ID_NONE, BOOT_METEOR_X, BOOT_METEOR_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootMeteor;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_SHELLY)
    {
        SetWarpDestination(MAP_GROUP(MAP_ROUTE119_WEATHER_INSTITUTE_1F), MAP_NUM(MAP_ROUTE119_WEATHER_INSTITUTE_1F), WARP_ID_NONE, BOOT_SHELLY_X, BOOT_SHELLY_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootShelly;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_SOOTO)
    {
        SetWarpDestination(MAP_GROUP(MAP_SOOTOPOLIS_CITY), MAP_NUM(MAP_SOOTOPOLIS_CITY), WARP_ID_NONE, BOOT_SOOTO_X, BOOT_SOOTO_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootSooto;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_PILLAR)
    {
        SetWarpDestination(MAP_GROUP(MAP_SKY_PILLAR_TOP), MAP_NUM(MAP_SKY_PILLAR_TOP), WARP_ID_NONE, BOOT_PILLAR_X, BOOT_PILLAR_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootPillar;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_HIDEOUT)
    {
        SetWarpDestination(MAP_GROUP(MAP_MAGMA_HIDEOUT_4F), MAP_NUM(MAP_MAGMA_HIDEOUT_4F), WARP_ID_NONE, BOOT_HIDEOUT_X, BOOT_HIDEOUT_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootHideout;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_NET)
    {
        SetWarpDestination(MAP_GROUP(MAP_SLATEPORT_CITY), MAP_NUM(MAP_SLATEPORT_CITY), WARP_ID_NONE, BOOT_NET_X, BOOT_NET_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootNet;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_LISIA)
    {
        SetWarpDestination(MAP_GROUP(MAP_SLATEPORT_CITY), MAP_NUM(MAP_SLATEPORT_CITY), WARP_ID_NONE, BOOT_LISIA_X, BOOT_LISIA_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootLisia;
        return;
    }
    if (gJadeDevBootMode == JADE_DEV_BOOT_RIKI)
    {
        SetWarpDestination(MAP_GROUP(MAP_ROUTE106), MAP_NUM(MAP_ROUTE106), WARP_ID_NONE, BOOT_RIKI_X, BOOT_RIKI_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootRiki;
        return;
    }
    SetWarpDestination(MAP_GROUP(MAP_ROUTE101), MAP_NUM(MAP_ROUTE101), WARP_ID_NONE, BOOT_BATTLE_X, BOOT_BATTLE_Y);
    WarpIntoMap();
    if (gJadeDevBootMode == JADE_DEV_BOOT_BAG || gJadeDevBootMode == JADE_DEV_BOOT_NEW_GAME)
        gFieldCallback = FieldCB_BootBag;
    else if (gJadeDevBootMode == JADE_DEV_BOOT_MAIL)
        gFieldCallback = FieldCB_BootMail;
    else if (gJadeDevBootMode == JADE_DEV_BOOT_QUESTS)
        gFieldCallback = FieldCB_BootQuests;
    else if (gJadeDevBootMode == JADE_DEV_BOOT_EVOLVE)
        gFieldCallback = FieldCB_BootEvolve;
    else if (gJadeDevBootMode == JADE_DEV_BOOT_SIZES)
        gFieldCallback = FieldCB_BootSizes;
    else if (gJadeDevBootMode == JADE_DEV_BOOT_METEOR_RUN)
        gFieldCallback = FieldCB_BootMeteorRun;
    else if (gJadeDevBootMode == JADE_DEV_BOOT_SPACE)
        gFieldCallback = FieldCB_BootSpace;
    else
        gFieldCallback = (gJadeDevBootMode == JADE_DEV_BOOT_DEOXYS) ? FieldCB_BootDeoxys : FieldCB_BootBattle;
}

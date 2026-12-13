// Project Jade developer test tools. Only reachable in non-release builds (DEBUG_OVERWORLD_MENU).
//
// Boot ROMs: `jade.py play --battle` (or `--rogue`, `--champion`, `--riki`) copies the built ROM to out/project-jade-battle.gba
// (or -rogue.gba) and sets gJadeDevBootMode in the copy (its ROM address comes from the .map file), so that
// ROM always matches the last build without a second compile. It skips the copyright screen, intro and
// title screen and starts a new game:
// - JADE_DEV_BOOT_BATTLE: in Route 101's tall grass, running the debug menu's "Jade battle test" script
//   (data/scripts/debug.inc): a Lv50 test party, Instant text, x8 battle animations and a wild Snorlax
//   battle. R+Start > Scripts > Jade battle test starts another one.
// - JADE_DEV_BOOT_ROGUE: at Oldale Town's west exit, with the story set to just after the Pokédex and
//   Petalburg's Wally visit done (Debug_EventScript_JadeRogueTest), so the rogue Zorua scenes (G10-a) are
//   a few steps away: Route 102, Scott in Petalburg, then Petalburg Woods by the west door.
// - JADE_DEV_BOOT_CHAMPION: in Ever Grande City at the League's door, after the game is cleared and holding
//   the champion title (Debug_EventScript_JadeChampionTest): a Lv75 party, badges, PokéNav with the League's
//   number, healing items. R+Start > Scripts has the champion test actions (a League call now, the absence
//   call in 10 steps, an Elite Four member takes the title, back to before the first title).
// - JADE_DEV_BOOT_RIKI: on Route 106 outside Riki's house (G12), with the story set to just after Mr. Briney's
//   first sail to Dewford (Debug_EventScript_JadeRikiTest): badge 1, the PokéNav, the Letter and Devon Goods,
//   Lv10-16 Pokémon and ¥20,000 for the paid training.

#include "global.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "jade_dev.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "constants/maps.h"

// Only jade.py sets this, in the copied ROM. volatile, so the compiler never folds the value in.
const volatile u8 gJadeDevBootMode = JADE_DEV_BOOT_NONE;

extern const u8 Debug_EventScript_Script_1[];
extern const u8 Debug_EventScript_JadeRogueTest[];
extern const u8 Debug_EventScript_JadeChampionTest[];
extern const u8 Debug_EventScript_JadeRikiTest[];

// Tall grass, away from Route 101's NPCs and story triggers.
#define BOOT_BATTLE_X 14
#define BOOT_BATTLE_Y 11
// Oldale Town, two steps from its west exit to Route 102.
#define BOOT_ROGUE_X 2
#define BOOT_ROGUE_Y 10
// Ever Grande City, one step south of the Pokémon League's door.
#define BOOT_CHAMPION_X 18
#define BOOT_CHAMPION_Y 6
// Route 106, one step south of Riki's door.
#define BOOT_RIKI_X 66
#define BOOT_RIKI_Y 17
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
    SetMainCallback2(CB2_NewGame);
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

static void FieldCB_BootChampion(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeChampionTest);
    ScriptContext_Stop();
    FieldCB_ContinueScriptHandleMusic();
}

static void FieldCB_BootRiki(void)
{
    ScriptContext_SetupScript(Debug_EventScript_JadeRikiTest);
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
    if (gJadeDevBootMode == JADE_DEV_BOOT_CHAMPION)
    {
        SetWarpDestination(MAP_GROUP(MAP_EVER_GRANDE_CITY), MAP_NUM(MAP_EVER_GRANDE_CITY), WARP_ID_NONE, BOOT_CHAMPION_X, BOOT_CHAMPION_Y);
        WarpIntoMap();
        gFieldCallback = FieldCB_BootChampion;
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
    gFieldCallback = FieldCB_BootBattle;
}

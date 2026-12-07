// Project Jade developer test tools. Only reachable in non-release builds (DEBUG_OVERWORLD_MENU).
//
// Boot-into-battle ROM: `jade.py play --battle` copies the built ROM to out/project-jade-battle.gba and
// sets gJadeDevBootBattle to TRUE in the copy (its ROM address comes from the .map file), so that ROM
// always matches the last build without a second compile. It skips the copyright screen, intro and
// title screen, starts a new game in Route 101's tall grass and runs the debug menu's "Jade battle
// test" script (data/scripts/debug.inc): a Lv50 test party, Instant text, x8 battle animations and a
// wild Snorlax battle. R+Start > Scripts > Jade battle test starts another one.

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

// Only jade.py sets this, in the copied ROM. volatile, so the compiler never folds the FALSE in.
const volatile u8 gJadeDevBootBattle = FALSE;

extern const u8 Debug_EventScript_Script_1[];

// Tall grass, away from Route 101's NPCs and story triggers.
#define BOOT_BATTLE_X 14
#define BOOT_BATTLE_Y 11
// Route 101's state after Prof. Birch's rescue, so its story triggers stay off.
#define ROUTE101_STATE_AFTER_RESCUE 3

bool32 JadeDev_IsBootBattleRom(void)
{
    return DEBUG_OVERWORLD_MENU && gJadeDevBootBattle != FALSE;
}

// From CB2_InitCopyrightScreenAfterBootup, once the save is loaded: straight to a new game.
void JadeDev_StartBootBattle(void)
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

// From CB2_NewGame, before the map loads: start on Route 101 instead of the moving truck.
void JadeDev_OnNewGame(void)
{
    if (!JadeDev_IsBootBattleRom())
        return;
    SetWarpDestination(MAP_GROUP(MAP_ROUTE101), MAP_NUM(MAP_ROUTE101), WARP_ID_NONE, BOOT_BATTLE_X, BOOT_BATTLE_Y);
    WarpIntoMap();
    VarSet(VAR_ROUTE101_STATE, ROUTE101_STATE_AFTER_RESCUE);
    gFieldCallback = FieldCB_BootBattle;
}

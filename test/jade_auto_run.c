#include "global.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "new_game.h"
#include "constants/flags.h"
#include "test/test.h"

// Project Jade (G21-i): Running Shoes from the start, and the AUTO RUN option.

TEST("Auto Run off: B runs, as in vanilla (G21-i)")
{
    gSaveBlock2Ptr->optionsAutoRun = FALSE;
    EXPECT(!JadeAutoRun_WantsToRun(DPAD_UP));
    EXPECT(JadeAutoRun_WantsToRun(DPAD_UP | B_BUTTON));
}

TEST("Auto Run on: runs without B, B walks (G21-i)")
{
    gSaveBlock2Ptr->optionsAutoRun = TRUE;
    EXPECT(JadeAutoRun_WantsToRun(DPAD_UP));
    EXPECT(JadeAutoRun_WantsToRun(DPAD_UP | A_BUTTON));
    EXPECT(!JadeAutoRun_WantsToRun(DPAD_UP | B_BUTTON));
    gSaveBlock2Ptr->optionsAutoRun = FALSE;
}

TEST("Auto Run rests during a DexNav search, whose target flees from a runner (G21-i)")
{
    gSaveBlock2Ptr->optionsAutoRun = TRUE;
    FlagSet(DN_FLAG_SEARCHING);
    EXPECT(!JadeAutoRun_WantsToRun(DPAD_UP));
    EXPECT(!JadeAutoRun_WantsToRun(DPAD_UP | A_BUTTON));
    EXPECT(JadeAutoRun_WantsToRun(DPAD_UP | B_BUTTON));
    FlagClear(DN_FLAG_SEARCHING);
    gSaveBlock2Ptr->optionsAutoRun = FALSE;
}

TEST("A new game starts with the Running Shoes (G21-i)")
{
    FlagClear(FLAG_SYS_B_DASH);
    NewGameInitData();
    EXPECT(FlagGet(FLAG_SYS_B_DASH));
    EXPECT(FlagGet(FLAG_RECEIVED_RUNNING_SHOES));
}

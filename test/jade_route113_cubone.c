#include "global.h"
#include "event_data.h"
#include "constants/moves.h"
#include "test/overworld_script.h"
#include "test/test.h"

// Project Jade (G3-g): the lost Cubone on Route 113 (tile 53,4) is a gift the player can accept or refuse.
// This runs the map's own give label, so it checks exactly the Cubone the game hands out.

TEST("Route 113 Cubone: Lv24, 31 Attack and Defense IVs, and its four set moves (G3-g)")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    static const enum Move moves[MAX_MON_MOVES] = { MOVE_POWER_UP_PUNCH, MOVE_RAGE, MOVE_BONEMERANG, MOVE_FOCUS_ENERGY };

    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(call Route113_EventScript_GiveCubone;);

    EXPECT_EQ(gSpecialVar_Result, MON_GIVEN_TO_PARTY);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_CUBONE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 24);
    EXPECT_EQ(GetMonData(mon, MON_DATA_ATK_IV), 31);
    EXPECT_EQ(GetMonData(mon, MON_DATA_DEF_IV), 31);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1 + i), moves[i]);
    EXPECT(!GetMonData(mon, MON_DATA_IS_EGG));
}

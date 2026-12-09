#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "battle_main.h"
#include "event_data.h"
#include "item_use.h"
#include "constants/items.h"

// Project Jade (G3-b): the Magnezone guarding New Mauville's generator is a wild battle that can't be fled.
// Its script sets FLAG_JADE_NO_RUNNING (the engine's WE_FLAG_NO_RUNNING) for the battle. The engine already
// stops Run, Roar and Whirlwind with it; Project Jade also refuses the escape items (Poké Doll, Fluffy Tail).

TEST("New Mauville: the no-running flag is FLAG_JADE_NO_RUNNING (G3-b)")
{
    EXPECT_EQ(WE_FLAG_NO_RUNNING, FLAG_JADE_NO_RUNNING);
}

TEST("New Mauville: escape items and running are refused while the no-running flag is set (G3-b)")
{
    gBattleTypeFlags = 0;  // a wild battle (no trainer), where escape items normally work
    FlagClear(FLAG_JADE_NO_RUNNING);
    EXPECT(!CannotUseItemsInBattle(ITEM_POKE_DOLL, NULL));
    EXPECT(!CannotUseItemsInBattle(ITEM_FLUFFY_TAIL, NULL));

    FlagSet(FLAG_JADE_NO_RUNNING);
    EXPECT(CannotUseItemsInBattle(ITEM_POKE_DOLL, NULL));
    EXPECT(CannotUseItemsInBattle(ITEM_FLUFFY_TAIL, NULL));
    EXPECT_EQ(IsRunningFromBattleImpossible(B_BATTLER_0), BATTLE_RUN_FORBIDDEN);
    FlagClear(FLAG_JADE_NO_RUNNING);
}

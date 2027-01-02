#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "jade_bush.h"
#include "jade_difficulty.h"
#include "pokemon.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"

// Project Jade G3-p: the Kecleon behind the Secret Power bushes (src/jade_bush.c, flows/85-quests.md).

TEST("Bush Kecleon: the next gym's level cap, its thrown item held, Fling known (G3-p)")
{
    u32 i = 0, badges = 0;

    for (u32 k = 0; k < JADE_KECLEON_COUNT; k++)
    {
        for (u32 b = 0; b <= 8; b += 4)
            PARAMETRIZE_LABEL("K%d, %d badges", k + 1, b) { i = k; badges = b; }
    }
    for (u32 f = FLAG_BADGE01_GET; f <= FLAG_BADGE08_GET; f++)
        FlagClear(f);
    for (u32 f = 0; f < badges; f++)
        FlagSet(FLAG_BADGE01_GET + f);

    gSpecialVar_0x8004 = i;
    JadeKecleon_SetupBattle();
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_KECLEON);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), JadeTier_GetNextBadgeCap());
    EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), JadeKecleon_Get(i)->item);
    bool32 fling = FALSE;
    for (u32 m = 0; m < MAX_MON_MOVES; m++)
    {
        EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1 + m), JadeKecleon_Get(i)->moves[m]);
        EXPECT_NE(GetMonData(mon, MON_DATA_PP1 + m), 0);
        if (JadeKecleon_Get(i)->moves[m] == MOVE_FLING)
            fling = TRUE;
    }
    EXPECT(fling);
    for (u32 f = FLAG_BADGE01_GET; f <= FLAG_BADGE08_GET; f++)
        FlagClear(f);
}

TEST("Bush Kecleon: each throws a different item, one Fling does something with (G3-p)")
{
    for (u32 k = 0; k < JADE_KECLEON_COUNT; k++)
    {
        u32 item = JadeKecleon_Get(k)->item;
        EXPECT_NE(GetItemFlingPower(item), 0);
        for (u32 j = 0; j < k; j++)
            EXPECT_NE(JadeKecleon_Get(j)->item, item);
    }
}

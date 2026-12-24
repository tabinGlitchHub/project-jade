#include "global.h"
#include "item.h"
#include "constants/items.h"
#include "test/test.h"

// Project Jade (user, 2026-12-24): mints cost what a Full Restore costs; every PokeMart sells 3 of them and the
// Lilycove Department Store all 21 (the mart lists are in data/maps/*Mart*/scripts.inc).

TEST("Every mint costs the same as a Full Restore")
{
    u32 item;
    for (item = ITEM_LONELY_MINT; item <= ITEM_SERIOUS_MINT; item++)
        EXPECT_EQ(GetItemPrice(item), GetItemPrice(ITEM_FULL_RESTORE));
}

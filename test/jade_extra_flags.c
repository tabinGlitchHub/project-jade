#include "global.h"
#include "event_data.h"
#include "test/test.h"

// Project Jade (G3-l): flags JADE_EXTRA_FLAGS_START..END live in SaveBlock3's jadeExtraFlags, not past the end of
// SaveBlock1's flag array.

TEST("Extra flags: set, read and cleared in SaveBlock3")
{
    u8 sb1Last = gSaveBlock1Ptr->flags[NUM_FLAG_BYTES - 1];
    u32 ids[] = {JADE_EXTRA_FLAGS_START, JADE_EXTRA_FLAGS_START + 13, JADE_EXTRA_FLAGS_END};

    memset(gSaveBlock3Ptr->jadeExtraFlags, 0, sizeof(gSaveBlock3Ptr->jadeExtraFlags));
    for (u32 i = 0; i < ARRAY_COUNT(ids); i++)
    {
        u32 bit = ids[i] - JADE_EXTRA_FLAGS_START;
        EXPECT(!FlagGet(ids[i]));
        FlagSet(ids[i]);
        EXPECT(FlagGet(ids[i]));
        EXPECT(gSaveBlock3Ptr->jadeExtraFlags[bit / 8] & (1 << (bit % 8)));
    }
    EXPECT_EQ(gSaveBlock1Ptr->flags[NUM_FLAG_BYTES - 1], sb1Last);
    FlagClear(JADE_EXTRA_FLAGS_START + 13);
    EXPECT(!FlagGet(JADE_EXTRA_FLAGS_START + 13));
    EXPECT(FlagGet(JADE_EXTRA_FLAGS_START));
}

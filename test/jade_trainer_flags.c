#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "test/test.h"
#include "constants/battle_partner.h"
#include "constants/opponents.h"

// Project Jade (G20-a): trainer ids 864-895 keep their "beaten" flag in SaveBlock3 (jadeTrainerFlags), so the
// trainer flag range in SaveBlock1 (0x500-0x85F) and the system flags after it stay where old saves have them.

TEST("Jade trainer flags: the SaveBlock1 range and the system flags after it don't move (G20-a)")
{
    EXPECT_EQ(TRAINER_FLAGS_END, 0x85F);
    EXPECT_EQ(SYSTEM_FLAGS, 0x860);
    EXPECT_EQ(MAX_TRAINERS_COUNT, 896);
    EXPECT_EQ(sizeof(gSaveBlock3Ptr->jadeTrainerFlags), 4);
}

TEST("Jade trainer flags: an id from 864 on is beaten in SaveBlock3 and touches no system flag (G20-a)")
{
    u32 id = 0;
    PARAMETRIZE { id = JADE_TRAINER_FLAGS_IN_SB1; }
    PARAMETRIZE { id = JADE_TRAINER_FLAGS_IN_SB1 + 13; }
    PARAMETRIZE { id = MAX_TRAINERS_COUNT - 1; }
    memset(gSaveBlock3Ptr->jadeTrainerFlags, 0, sizeof(gSaveBlock3Ptr->jadeTrainerFlags));
    FlagClear(TRAINER_FLAGS_START + id); // the system flag the old code would have used

    EXPECT(!HasTrainerBeenFought(id));
    SetTrainerFlag(id);
    EXPECT(HasTrainerBeenFought(id));
    EXPECT(!FlagGet(TRAINER_FLAGS_START + id));
    EXPECT_EQ(gSaveBlock3Ptr->jadeTrainerFlags[(id - JADE_TRAINER_FLAGS_IN_SB1) / 8], 1 << ((id - JADE_TRAINER_FLAGS_IN_SB1) % 8));
    EXPECT(!HasTrainerBeenFought(id == JADE_TRAINER_FLAGS_IN_SB1 ? id + 1 : id - 1)); // only its own bit
    ClearTrainerFlag(id);
    EXPECT(!HasTrainerBeenFought(id));
    EXPECT_EQ(gSaveBlock3Ptr->jadeTrainerFlags[(id - JADE_TRAINER_FLAGS_IN_SB1) / 8], 0);
}

TEST("Jade trainer flags: ids below 864 still use SaveBlock1's flags (G20-a)")
{
    u32 id = 0;
    PARAMETRIZE { id = TRAINER_MAY_PLACEHOLDER; }
    PARAMETRIZE { id = JADE_TRAINER_FLAGS_IN_SB1 - 1; }
    memset(gSaveBlock3Ptr->jadeTrainerFlags, 0, sizeof(gSaveBlock3Ptr->jadeTrainerFlags));
    FlagClear(TRAINER_FLAGS_START + id);

    SetTrainerFlag(id);
    EXPECT(FlagGet(TRAINER_FLAGS_START + id));
    EXPECT(HasTrainerBeenFought(id));
    EXPECT_EQ(gSaveBlock3Ptr->jadeTrainerFlags[0], 0);
    ClearTrainerFlag(id);
    EXPECT(!FlagGet(TRAINER_FLAGS_START + id));
}

TEST("Jade trainer flags: a partner id has no flag (G20-a)")
{
    FlagSet(TRAINER_FLAGS_START + TRAINER_PARTNER(PARTNER_STEVEN)); // the system flag the old code would have read
    EXPECT(!HasTrainerBeenFought(TRAINER_PARTNER(PARTNER_STEVEN)));
    SetTrainerFlag(TRAINER_PARTNER(PARTNER_STEVEN));
    EXPECT(!HasTrainerBeenFought(TRAINER_PARTNER(PARTNER_STEVEN)));
    FlagClear(TRAINER_FLAGS_START + TRAINER_PARTNER(PARTNER_STEVEN));
}

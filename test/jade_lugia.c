#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_lugia.h"
#include "jade_theta.h"
#include "constants/flags.h"
#include "constants/jade_theta.h"
#include "constants/species.h"
#include "constants/vars.h"

// Project Jade (G19-s, QUEST_DRAFTS 7d): The Guardian of the Seas (src/jade_lugia.c, data/maps/Underwater_Route126).
// The shadow and the battle are checked in game (jade/tools/shot/lugia.txt); these check when Lugia wakes, where it
// is, and what its battles leave.

static const u16 sBirdFlags[] = {FLAG_JADE_DEFEATED_ARTICUNO, FLAG_JADE_DEFEATED_ZAPDOS, FLAG_JADE_DEFEATED_MOLTRES};

static void ResetLugia(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sBirdFlags); i++)
        FlagClear(sBirdFlags[i]);
    FlagClear(FLAG_JADE_LUGIA_STIRRED);
    FlagClear(FLAG_JADE_LUGIA_SHADOW_SEEN);
    FlagClear(FLAG_JADE_DEFEATED_LUGIA);
    FlagClear(FLAG_JADE_NUZLOCKE);
    VarSet(VAR_JADE_BIRD_RETURN, 0);
    VarSet(VAR_JADE_LEGEND_RETURN, 0);
}

TEST("Lugia: it wakes once all three soaring birds are done, then shows its shadow once (G19-s)")
{
    ResetLugia();
    EXPECT_EQ(JadeLugia_GetState(), JADE_LUGIA_ASLEEP);
    FlagSet(FLAG_JADE_DEFEATED_ARTICUNO);
    FlagSet(FLAG_JADE_DEFEATED_ZAPDOS);
    EXPECT(!JadeLugia_HasAwoken());
    EXPECT_EQ(JadeLugia_GetState(), JADE_LUGIA_ASLEEP);
    FlagSet(FLAG_JADE_DEFEATED_MOLTRES);
    EXPECT(JadeLugia_HasAwoken());
    EXPECT_EQ(JadeLugia_GetState(), JADE_LUGIA_SHADOW);
    EXPECT_EQ(gSpecialVar_Result, JADE_LUGIA_SHADOW);
    FlagSet(FLAG_JADE_LUGIA_SHADOW_SEEN);
    EXPECT_EQ(JadeLugia_GetState(), JADE_LUGIA_IN_TRENCH);
    FlagSet(FLAG_JADE_DEFEATED_LUGIA);
    EXPECT_EQ(JadeLugia_GetState(), JADE_LUGIA_GONE);
    ResetLugia();
}

TEST("Lugia: a bird defeated outside a Nuzlocke run, still to return, doesn't wake it (G19-s)")
{
    ResetLugia();
    for (u32 i = 0; i < ARRAY_COUNT(sBirdFlags); i++)
        FlagSet(sBirdFlags[i]);
    VarSet(VAR_JADE_BIRD_RETURN, 1 << 1); // Zapdos is waiting to come back
    EXPECT(!JadeLugia_HasAwoken());
    FlagSet(FLAG_JADE_NUZLOCKE); // in a Nuzlocke run a defeat is final
    EXPECT(JadeLugia_HasAwoken());
    ResetLugia();
}

TEST("Lugia: outside a Nuzlocke run a defeated Lugia is back in its trench 500 steps later (G19-s)")
{
    u32 i;

    ResetLugia();
    for (i = 0; i < ARRAY_COUNT(sBirdFlags); i++)
        FlagSet(sBirdFlags[i]);
    FlagSet(FLAG_JADE_LUGIA_SHADOW_SEEN);
    FlagSet(FLAG_JADE_DEFEATED_LUGIA);
    gSpecialVar_0x8004 = SPECIES_LUGIA;
    JadeTheta_OnLegendDefeated();
    for (i = 0; i < JADE_LEGEND_RETURN_STEPS - 1; i++)
        JadeTheta_StepLegendReturns();
    EXPECT_EQ(JadeLugia_GetState(), JADE_LUGIA_GONE);
    JadeTheta_StepLegendReturns();
    EXPECT_EQ(JadeLugia_GetState(), JADE_LUGIA_IN_TRENCH);
    EXPECT_EQ(VarGet(VAR_JADE_LEGEND_RETURN), 0);
    ResetLugia();
}

TEST("Lugia: in a Nuzlocke run a defeated Lugia stays gone and counts as done (G19-s)")
{
    u32 i;

    ResetLugia();
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_JADE_DEFEATED_LUGIA);
    gSpecialVar_0x8004 = SPECIES_LUGIA;
    JadeTheta_OnLegendDefeated();
    EXPECT_EQ(VarGet(VAR_JADE_LEGEND_RETURN), 0);
    for (i = 0; i < JADE_LEGEND_RETURN_STEPS + 10; i++)
        JadeTheta_StepLegendReturns();
    EXPECT(FlagGet(FLAG_JADE_DEFEATED_LUGIA));
    EXPECT(JadeTheta_IsLegendDone(SPECIES_LUGIA));
    ResetLugia();
}

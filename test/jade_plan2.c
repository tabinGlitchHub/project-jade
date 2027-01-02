#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "jade_difficulty.h"
#include "jade_plan2.h"
#include "pokedex.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/species.h"

// Project Jade G19-w: Quest plan 2's side quests and requests (src/jade_plan2.c, flows/85-quests.md).

void JadeP2_RequestTask(void);
void JadeP2_HasFamily(void);

static void SetBadges(u32 count)
{
    for (u32 f = FLAG_BADGE01_GET; f <= FLAG_BADGE08_GET; f++)
        FlagClear(f);
    for (u32 f = 0; f < count; f++)
        FlagSet(FLAG_BADGE01_GET + f);
}

TEST("Quest plan 2: the quests' trainers fight with their ace at the next Gym's cap (G19-w)")
{
    u32 badges = 0;

    for (u32 b = 0; b <= 8; b += 2)
        PARAMETRIZE_LABEL("%d badges", b) { badges = b; }
    SetBadges(badges);
    EXPECT_EQ(40 + JadePlan2_GetLevelShift(TRAINER_JADE_OLD_RIVAL_1), JadeTier_GetNextBadgeCap());
    EXPECT_EQ(55 + JadePlan2_GetLevelShift(TRAINER_JADE_OLD_RIVAL_2), JadeTier_GetNextBadgeCap());
    EXPECT_EQ(50 + JadePlan2_GetLevelShift(TRAINER_JADE_FISHERMAN_ROLAND), JadeTier_GetNextBadgeCap());
    EXPECT_EQ(20 + JadePlan2_GetLevelShift(TRAINER_JADE_APPRENTICE_KOJI), JadeTier_GetNextBadgeCap());
    EXPECT_EQ(30 + JadePlan2_GetLevelShift(TRAINER_JADE_TRAINEE_SOLO), JadeTier_GetNextBadgeCap());
    EXPECT_EQ(JadePlan2_GetLevelShift(TRAINER_JADE_SKY_KAI), 0);
    SetBadges(0);
}

TEST("Quest plan 2: every request names a task in range and in words (G19-w)")
{
    for (u32 r = 0; r < JADE_REQ_COUNT; r++)
    {
        gStringVar1[0] = EOS;
        gSpecialVar_0x8004 = r;
        JadeP2_RequestTask();
        EXPECT_NE(gStringVar1[0], EOS);
        EXPECT_EQ(gSpecialVar_0x8005 == JadePlan2_GetTask(r) || r == JADE_REQ_GYM, TRUE);
    }
}

TEST("Quest plan 2: a weekly request is done once stamped this week (G19-w)")
{
    for (u32 f = 0; f < FLAG_JADE_P2_WEEK_STAMPS_COUNT; f++)
        FlagClear(FLAG_JADE_P2_WEEK_STAMPS + f);
    EXPECT_EQ(JadePlan2_IsWeeklyDone(JADE_REQ_WANTED), FALSE);
    JadePlan2_StampWeek(JADE_REQ_WANTED);
    EXPECT_EQ(JadePlan2_IsWeeklyDone(JADE_REQ_WANTED), TRUE);
    EXPECT_EQ(JadePlan2_IsWeeklyDone(JADE_REQ_EGGS), FALSE);
    EXPECT_EQ(JadePlan2_IsWeeklyDone(JADE_REQ_BERRY), FALSE); // a daily one never is
    for (u32 f = 0; f < FLAG_JADE_P2_WEEK_STAMPS_COUNT; f++)
        FlagClear(FLAG_JADE_P2_WEEK_STAMPS + f);
}

TEST("Quest plan 2: the berry cart's request is met with today's berry in the bag (G19-w)")
{
    static const u16 sBerries[] = {ITEM_ORAN_BERRY, ITEM_PECHA_BERRY, ITEM_CHERI_BERRY, ITEM_CHESTO_BERRY, ITEM_RAWST_BERRY,
                                   ITEM_ASPEAR_BERRY, ITEM_PERSIM_BERRY};
    u32 berry = sBerries[JadePlan2_GetTask(JADE_REQ_BERRY)];

    RemoveBagItem(berry, 999);
    EXPECT_EQ(JadePlan2_CheckTask(JADE_REQ_BERRY), FALSE);
    AddBagItem(berry, 1);
    EXPECT_EQ(JadePlan2_CheckTask(JADE_REQ_BERRY), TRUE);
    RemoveBagItem(berry, 1);
}

TEST("Quest plan 2: Field notes I is done once 6 of its species are seen (G19-w)")
{
    static const u16 sSome[] = {SPECIES_POOCHYENA, SPECIES_ZIGZAGOON, SPECIES_WURMPLE, SPECIES_RATTATA, SPECIES_SENTRET,
                                SPECIES_LOTAD};
    u32 before = JadePlan2_CountSeen(0);

    for (u32 i = 0; i < ARRAY_COUNT(sSome); i++)
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(sSome[i]), FLAG_SET_SEEN);
    EXPECT_GE(JadePlan2_CountSeen(0), 6);
    EXPECT_GE(JadePlan2_CountSeen(0), before);
    EXPECT_EQ(JadePlan2_FieldNotesDone(0), TRUE);
}

TEST("Quest plan 2: an evolved Pokémon counts for its family (G19-w)")
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_BRELOOM, 30, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    gSpecialVar_0x8004 = SPECIES_SHROOMISH;
    JadeP2_HasFamily();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSpecialVar_0x8004 = SPECIES_ZUBAT;
    JadeP2_HasFamily();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    ZeroPlayerPartyMons();
}

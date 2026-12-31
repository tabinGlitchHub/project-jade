#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "jade_sim_chamber.h"
#include "load_save.h"
#include "party_menu.h"
#include "pokemon.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/vars.h"

// Project Jade (G34): the Space Center's simulation chamber (src/jade_sim_chamber.c).

TEST("Sim chamber: a run draws three different candidates out of the five")
{
    for (u32 run = 0; run < 20; run++)
    {
        JadeSim_PickCandidates();
        u32 a = VarGet(VAR_TEMP_1), b = VarGet(VAR_TEMP_2), c = VarGet(VAR_TEMP_3);
        EXPECT_LT(a, JADE_SIM_CANDIDATES);
        EXPECT_LT(b, JADE_SIM_CANDIDATES);
        EXPECT_LT(c, JADE_SIM_CANDIDATES);
        EXPECT_NE(a, b);
        EXPECT_NE(a, c);
        EXPECT_NE(b, c);
        EXPECT_NE(JadeSim_GetCandidate(a), TRAINER_NONE);
    }
}

TEST("Sim chamber: a Pokémon above Lv50 is brought down to 50, lower ones stay")
{
    struct Pokemon high, low;

    CreateMon(&high, SPECIES_GYARADOS, 72, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&low, SPECIES_PIKACHU, 30, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    JadeSim_CapLevel(&high, JADE_SIM_LEVEL);
    JadeSim_CapLevel(&low, JADE_SIM_LEVEL);
    EXPECT_EQ(GetMonData(&high, MON_DATA_LEVEL), 50);
    EXPECT_EQ(GetMonData(&low, MON_DATA_LEVEL), 30);
}

TEST("Sim chamber: the chosen three go in at Lv50, healed; the whole party comes back as it was")
{
    u32 hp;
    static const u16 species[] = {SPECIES_GYARADOS, SPECIES_PIKACHU, SPECIES_GEODUDE, SPECIES_LAPRAS};

    ZeroPlayerPartyMons();
    for (u32 i = 0; i < ARRAY_COUNT(species); i++)
        CreateMon(&gParties[B_TRAINER_PLAYER][i], species[i], 60, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    hp = 1;
    SetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_HP, &hp);
    EXPECT(JadeSim_CanEnter());

    SavePlayerParty();
    gSelectedOrderFromParty[0] = 4;   // Lapras (hurt), Pikachu, Geodude
    gSelectedOrderFromParty[1] = 2;
    gSelectedOrderFromParty[2] = 3;
    gSelectedOrderFromParty[3] = 0;
    JadeSim_Prepare();
    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_LAPRAS);
    for (u32 i = 0; i < 3; i++)
    {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_LEVEL), 50);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HP), GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MAX_HP));
    }
    EXPECT(FlagGet(FLAG_JADE_NO_WHITEOUT));

    JadeSim_Restore();
    EXPECT(!FlagGet(FLAG_JADE_NO_WHITEOUT));
    EXPECT_EQ(CalculatePlayerPartyCount(), 4);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_LEVEL), 60);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_HP), 1);
}

TEST("Sim chamber: fewer than three Pokémon (eggs don't count) can't go in")
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_PIKACHU, 30, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_GEODUDE, 30, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!JadeSim_CanEnter());
}

TEST("Sim chamber: the reward is a space item")
{
    for (u32 i = 0; i < 50; i++)
    {
        u32 item = JadeSim_PickReward();
        EXPECT(item == ITEM_STARDUST || item == ITEM_STAR_PIECE || item == ITEM_COMET_SHARD || item == ITEM_MOON_STONE
            || item == ITEM_METAL_COAT || item == ITEM_MAGNET || item == ITEM_LIGHT_CLAY || item == ITEM_CELL_BATTERY
            || item == ITEM_UPGRADE || item == ITEM_ELECTIRIZER || item == ITEM_DUBIOUS_DISC);
    }
}

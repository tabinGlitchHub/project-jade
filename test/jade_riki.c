#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "event_data.h"
#include "item_use.h"
#include "jade_nuzlocke.h"
#include "jade_riki.h"
#include "jade_run_settings.h"
#include "pokemon.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"

// Project Jade, goal 12 (G12): Black Belt Riki on Route 106 (flows/50-riki-training.md). The specials are
// called directly, the way the scripts in data/scripts/jade_riki.inc call them. Test builds don't load the
// real trainer table, so Ditto's level is checked through the level shift, not a battle.

static void SetAllIvs(struct Pokemon *mon, u32 iv)
{
    for (u32 i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_IV + i, &iv);
    CalculateMonStats(mon);
}

TEST("Riki: one IV goes to 31 or 0 and the stats change at once (G12)")
{
    struct Pokemon mon;
    u32 atk, hp, maxHp, hpLost = 20;

    CreateMon(&mon, SPECIES_MACHAMP, 50, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    SetAllIvs(&mon, 0);
    atk = GetMonData(&mon, MON_DATA_ATK);
    JadeRiki_SetIv(&mon, JADE_RIKI_STAT_ATK, TRUE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK_IV), 31);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_DEF_IV), 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED_IV), 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK), atk + 15); // 31 * 50 / 100

    // HP: the damage taken stays the same.
    maxHp = GetMonData(&mon, MON_DATA_MAX_HP);
    hp = maxHp - hpLost;
    SetMonData(&mon, MON_DATA_HP, &hp);
    JadeRiki_SetIv(&mon, JADE_RIKI_STAT_HP, TRUE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MAX_HP), maxHp + 15);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), maxHp + 15 - hpLost);

    JadeRiki_SetIv(&mon, JADE_RIKI_STAT_ATK, FALSE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK_IV), 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK), atk);
}

TEST("Riki: each menu choice changes its own IV (G12)")
{
    struct Pokemon mon;
    static const u8 dataOf[JADE_RIKI_STAT_COUNT] =
    {
        [JADE_RIKI_STAT_HP] = MON_DATA_HP_IV,
        [JADE_RIKI_STAT_ATK] = MON_DATA_ATK_IV,
        [JADE_RIKI_STAT_DEF] = MON_DATA_DEF_IV,
        [JADE_RIKI_STAT_SPATK] = MON_DATA_SPATK_IV,
        [JADE_RIKI_STAT_SPDEF] = MON_DATA_SPDEF_IV,
        [JADE_RIKI_STAT_SPEED] = MON_DATA_SPEED_IV,
    };

    CreateMon(&mon, SPECIES_GARDEVOIR, 30, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    for (u32 stat = JADE_RIKI_STAT_HP; stat < JADE_RIKI_STAT_COUNT; stat++)
    {
        SetAllIvs(&mon, 10);
        JadeRiki_SetIv(&mon, stat, TRUE);
        for (u32 other = JADE_RIKI_STAT_HP; other < JADE_RIKI_STAT_COUNT; other++)
            EXPECT_EQ(GetMonData(&mon, dataOf[other]), other == stat ? 31 : 10);
    }
}

TEST("Riki: ALL sets every IV, and 0 undoes hyper training (G12)")
{
    struct Pokemon mon;
    bool32 hyperTrained = TRUE;

    CreateMon(&mon, SPECIES_AGGRON, 40, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    JadeRiki_SetIv(&mon, JADE_RIKI_STAT_ALL, TRUE);
    for (u32 i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV + i), 31);

    SetMonData(&mon, MON_DATA_HYPER_TRAINED_SPEED, &hyperTrained);
    JadeRiki_SetIv(&mon, JADE_RIKI_STAT_ALL, FALSE);
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV + i), 0);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HYPER_TRAINED_HP + i), FALSE);
    }
}

TEST("Riki: a fresh start sets every EV to 0 and lowers the stats (G12)")
{
    struct Pokemon mon;
    u32 ev = 252, def;

    CreateMon(&mon, SPECIES_AGGRON, 50, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CalculateMonStats(&mon);
    def = GetMonData(&mon, MON_DATA_DEF);
    SetMonData(&mon, MON_DATA_DEF_EV, &ev);
    SetMonData(&mon, MON_DATA_HP_EV, &ev);
    CalculateMonStats(&mon);
    EXPECT_GT(GetMonData(&mon, MON_DATA_DEF), def);
    JadeRiki_ResetEvs(&mon);
    for (u32 i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV + i), 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_DEF), def);
}

TEST("Riki: the trial takes one Pokémon, Ditto matches its level, and the party comes back whole (G12)")
{
    u32 hp, exp;

    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_TORCHIC, 12, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_MACHOP, 15, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][2], SPECIES_WINGULL, 9, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    hp = 1;
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP, &hp); // healed before the trial
    CalculatePlayerPartyCount();
    EXPECT_EQ(JadeRiki_GetLevelShift(TRAINER_JADE_RIKI), 0); // no trial yet

    gSpecialVar_0x8004 = 1;
    JadeRiki_StartTrial();
    EXPECT(JadeRiki_IsTrialActive());
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 1);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MACHOP);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MAX_HP));
    EXPECT_EQ(JadeRiki_GetLevelShift(TRAINER_JADE_RIKI), 14); // Ditto is Lv1 in trainers.party
    EXPECT_EQ(JadeRiki_GetLevelShift(TRAINER_JADE_CHAMP_STEVEN), 0);

    // The battle: the fighter loses all its HP and gains some experience.
    hp = 0;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP, &hp);
    exp = GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP) + 10;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP, &exp);

    JadeRiki_EndTrial();
    EXPECT(!JadeRiki_IsTrialActive());
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 3);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_TORCHIC);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_MACHOP);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_SPECIES), SPECIES_WINGULL);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), exp);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP), GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MAX_HP));
    EXPECT_EQ(JadeRiki_GetLevelShift(TRAINER_JADE_RIKI), 0);
}

TEST("Riki: his trial can't white out, and his sparring Pokémon can't be caught or use up the area (G12)")
{
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    EXPECT_EQ(B_FLAG_NO_WHITEOUT, FLAG_JADE_NO_WHITEOUT);
    EXPECT_EQ(WE_FLAG_NO_CATCHING, FLAG_JADE_NO_CATCHING);
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_106;
    CreateMon(&gParties[B_TRAINER_OPPONENT_A][0], SPECIES_WALREIN, 1, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    gBattleTypeFlags = 0;

    FlagSet(FLAG_JADE_NO_CATCHING);
    JadeNuzlocke_OnBattleStart();
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_ROUTE_106));
    EXPECT(!CanThrowBall());
    FlagClear(FLAG_JADE_NO_CATCHING);

    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    FlagSet(FLAG_JADE_NO_WHITEOUT);
    EXPECT(!JadeNuzlocke_BattleCanKill());
    FlagClear(FLAG_JADE_NO_WHITEOUT);
    EXPECT(JadeNuzlocke_BattleCanKill());
    gBattleTypeFlags = 0;
    gMapHeader.regionMapSectionId = savedMapsec;
}

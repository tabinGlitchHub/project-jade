#include "global.h"
#include "load_save.h"
#include "test/test.h"

// Project Jade (G6-c): the type and base-stat changes in src/data/pokemon/species_info, the abilities
// set on the movepool page (jade/input/movepools.json), and the party stat refresh when a save loads.

static const struct { u16 species; u8 type1; u8 type2; } sTypes[] =
{
    { SPECIES_BLASTOISE,  TYPE_WATER,    TYPE_STEEL },
    { SPECIES_CELEBI,     TYPE_GRASS,    TYPE_FAIRY },
    { SPECIES_ILLUMISE,   TYPE_BUG,      TYPE_FAIRY },
    { SPECIES_VOLBEAT,    TYPE_BUG,      TYPE_FAIRY },
    { SPECIES_PSYDUCK,    TYPE_WATER,    TYPE_PSYCHIC },
    { SPECIES_GOLDUCK,    TYPE_WATER,    TYPE_PSYCHIC },
    { SPECIES_ONIX,       TYPE_ROCK,     TYPE_ROCK },
    { SPECIES_STEELIX,    TYPE_STEEL,    TYPE_STEEL },
    { SPECIES_HAPPINY,    TYPE_FAIRY,    TYPE_FAIRY },
    { SPECIES_CHANSEY,    TYPE_FAIRY,    TYPE_FAIRY },
    { SPECIES_BLISSEY,    TYPE_FAIRY,    TYPE_FAIRY },
    { SPECIES_GYARADOS,   TYPE_WATER,    TYPE_DRAGON },
    { SPECIES_LEDYBA,     TYPE_BUG,      TYPE_PSYCHIC },
    { SPECIES_LEDIAN,     TYPE_BUG,      TYPE_PSYCHIC },
    { SPECIES_MISDREAVUS, TYPE_GHOST,    TYPE_FAIRY },
    { SPECIES_MISMAGIUS,  TYPE_GHOST,    TYPE_FAIRY },
    { SPECIES_SCEPTILE,   TYPE_GRASS,    TYPE_DRAGON },
    { SPECIES_PLUSLE,     TYPE_ELECTRIC, TYPE_PSYCHIC },
    { SPECIES_MINUN,      TYPE_ELECTRIC, TYPE_DARK },
    { SPECIES_GLALIE,     TYPE_ICE,      TYPE_DARK },
    { SPECIES_HUNTAIL,    TYPE_WATER,    TYPE_DARK },
    { SPECIES_GOREBYSS,   TYPE_WATER,    TYPE_PSYCHIC },
    { SPECIES_LUVDISC,    TYPE_WATER,    TYPE_FAIRY },
    { SPECIES_JIRACHI,    TYPE_STEEL,    TYPE_FAIRY },
};

// HP, Attack, Defense, Speed, Sp. Atk, Sp. Def (the game's stat order).
static const struct { u16 species; u8 stats[NUM_STATS]; } sStats[] =
{
    { SPECIES_LEDIAN,     { 90, 100, 80, 110,  35,  85 } },
    { SPECIES_PLUSLE,     { 70,  60, 50, 120, 110,  95 } },
    { SPECIES_MINUN,      { 70,  50, 60, 120,  95, 110 } },
    { SPECIES_MASQUERAIN, { 90,  50, 80, 100, 120, 110 } },
    { SPECIES_ABSOL,      { 95, 130, 80,  90,  50,  80 } },
    { SPECIES_GLALIE,     { 80, 100, 85,  70,  60,  85 } },
};

TEST("Jade species: changed types")
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sTypes); i++)
    {
        EXPECT_EQ(GetSpeciesType(sTypes[i].species, 0), sTypes[i].type1);
        EXPECT_EQ(GetSpeciesType(sTypes[i].species, 1), sTypes[i].type2);
    }
}

TEST("Jade species: changed base stats")
{
    u32 i, j;
    for (i = 0; i < ARRAY_COUNT(sStats); i++)
    {
        for (j = 0; j < NUM_STATS; j++)
            EXPECT_EQ(GetSpeciesBaseStat(sStats[i].species, j), sStats[i].stats[j]);
    }
}

TEST("Jade species: Masquerain has Water Bubble in both regular slots")
{
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MASQUERAIN, 0), ABILITY_WATER_BUBBLE);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MASQUERAIN, 1), ABILITY_WATER_BUBBLE);
    EXPECT_EQ(GetSpeciesAbility(SPECIES_MASQUERAIN, 2), ABILITY_UNNERVE);
}

TEST("Jade species: loading a save recalculates the party's stored stats")
{
    u32 stale = 1, hp, maxHP, speed;
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_LEDIAN, 50, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    maxHP = GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MAX_HP);
    speed = GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPEED);
    // As if the stats were calculated by an older version with lower base stats, and it has lost 10 HP.
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPEED, &stale);
    stale = maxHP - 30;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MAX_HP, &stale);
    hp = stale - 10;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP, &hp);
    JadeSave_RefreshPartyStats();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPEED), speed);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MAX_HP), maxHP);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP), maxHP - 10);
    ZeroPlayerPartyMons();
}

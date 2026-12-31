#include "global.h"
#include "event_data.h"
#include "jade_sim_chamber.h"
#include "load_save.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/vars.h"

// Project Jade (G34, user 2026-12-31): the Space Center's simulation chamber, open after the Theta chapter
// (flow 97 §C). The door scientist on 1F saves the party, lets the player choose three, and this file reduces the party
// to them at most Lv50 and healed (JadeSim_Prepare); the chamber's script then plays three of the five candidates in a
// row without healing, in space (Space Terrain), and LoadPlayerParty brings the whole party back as it was
// (JadeSim_Restore). The visit is one locked script from the door to the way back, so the game can't be saved with the
// party reduced. In the chamber: no experience (BattleTypeAllowsExp), the candidates' Pokémon Lv50 on every
// difficulty (trainer_util.c; the tier still sets IVs, EVs and the AI), the space backdrop (BattleSetup_GetEnvironmentId)
// and no white-out (FLAG_JADE_NO_WHITEOUT, which also keeps a Nuzlocke run's Pokémon from dying).

static const u16 sCandidates[JADE_SIM_CANDIDATES] =
{
    TRAINER_JADE_SIM_ORION, TRAINER_JADE_SIM_LUNA, TRAINER_JADE_SIM_VEGA, TRAINER_JADE_SIM_RIGEL, TRAINER_JADE_SIM_NOVA,
};

// The reward for clearing a run, by weight: space and technology
static const struct { u16 item; u8 weight; } sRewards[] =
{
    {ITEM_STARDUST, 22},     {ITEM_STAR_PIECE, 18},  {ITEM_COMET_SHARD, 10}, {ITEM_MOON_STONE, 10},
    {ITEM_METAL_COAT, 7},    {ITEM_MAGNET, 7},       {ITEM_LIGHT_CLAY, 6},   {ITEM_CELL_BATTERY, 6},
    {ITEM_UPGRADE, 5},       {ITEM_ELECTIRIZER, 5},  {ITEM_DUBIOUS_DISC, 4},
};

bool32 JadeSim_IsActive(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_MOSSDEEP_CITY_SPACE_CENTER_SIM_CHAMBER)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_MOSSDEEP_CITY_SPACE_CENTER_SIM_CHAMBER);
}

u16 JadeSim_GetCandidate(u32 index)
{
    return index < JADE_SIM_CANDIDATES ? sCandidates[index] : TRAINER_NONE;
}

// At least three Pokémon that aren't eggs
u16 JadeSim_CanEnter(void)
{
    u32 count = 0;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG))
            count++;
    }
    return count >= JADE_SIM_PARTY_SIZE;
}

void JadeSim_CapLevel(struct Pokemon *mon, u32 cap)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    u32 exp;

    if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_LEVEL) <= cap)
        return;
    exp = gExperienceTables[gSpeciesInfo[species].growthRate][cap];
    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon);
}

// The chosen three: the party cut to them, levels over 50 brought down to 50, healed. FLAG_JADE_NO_WHITEOUT for the run.
void JadeSim_Prepare(void)
{
    ReducePlayerPartyToSelectedMons();
    for (u32 i = 0; i < PARTY_SIZE; i++)
        JadeSim_CapLevel(&gParties[B_TRAINER_PLAYER][i], JADE_SIM_LEVEL);
    HealPlayerParty();
    FlagSet(FLAG_JADE_NO_WHITEOUT);
}

// The whole party back as it was before the door (SavePlayerParty there)
void JadeSim_Restore(void)
{
    FlagClear(FLAG_JADE_NO_WHITEOUT);
    LoadPlayerParty();
}

// Three of the five, in a random order: VAR_TEMP_1-3 (indices into sCandidates)
void JadeSim_PickCandidates(void)
{
    u8 order[JADE_SIM_CANDIDATES];

    for (u32 i = 0; i < JADE_SIM_CANDIDATES; i++)
        order[i] = i;
    for (u32 i = JADE_SIM_CANDIDATES - 1; i > 0; i--)
    {
        u32 j = Random() % (i + 1);
        u8 t = order[i];
        order[i] = order[j];
        order[j] = t;
    }
    for (u32 i = 0; i < JADE_SIM_ROUNDS; i++)
        VarSet(VAR_TEMP_1 + i, order[i]);
}

// The candidate of the round in VAR_TEMP_4 (0-2)
u16 JadeSim_GetRoundCandidate(void)
{
    u32 round = VarGet(VAR_TEMP_4);

    return VarGet(VAR_TEMP_1 + (round < JADE_SIM_ROUNDS ? round : 0));
}

u16 JadeSim_PickReward(void)
{
    u32 total = 0, roll;

    for (u32 i = 0; i < ARRAY_COUNT(sRewards); i++)
        total += sRewards[i].weight;
    roll = Random() % total;
    for (u32 i = 0; i < ARRAY_COUNT(sRewards); i++)
    {
        if (roll < sRewards[i].weight)
            return sRewards[i].item;
        roll -= sRewards[i].weight;
    }
    return ITEM_STARDUST;
}

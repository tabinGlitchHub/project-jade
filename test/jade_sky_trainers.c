#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "battle_util.h"
#include "event_data.h"
#include "item.h"
#include "jade_sky_trainers.h"
#include "jade_soar.h"
#include "load_save.h"
#include "move.h"
#include "pokemon.h"
#include "constants/abilities.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/species.h"

// Project Jade (G13-o): the Sky Trainers met while soaring (src/jade_sky_trainers.c). The soaring screen's side
// (sprites, "!", flying over) is checked in game: jade/tools/shot/sky_trainers.txt and sky_refuse.txt.

static void SetBadges(u32 n, bool32 champion)
{
    for (u32 i = 0; i < 8; i++)
    {
        if (i < n)
            FlagSet(FLAG_BADGE01_GET + i);
        else
            FlagClear(FLAG_BADGE01_GET + i);
    }
    if (champion)
        FlagSet(FLAG_SYS_GAME_CLEAR);
    else
        FlagClear(FLAG_SYS_GAME_CLEAR);
}

static bool32 SpeciesFlies(u32 species)
{
    if (GetSpeciesType(species, 0) == TYPE_FLYING || GetSpeciesType(species, 1) == TYPE_FLYING)
        return TRUE;
    for (u32 num = 0; num < NUM_ABILITY_SLOTS; num++)
    {
        if (GetAbilityBySpecies(species, num) == ABILITY_LEVITATE)
            return TRUE;
    }
    return FALSE;
}

TEST("Sky Trainers: the Badges pick the team's size and level, from 5 Badges to the Hall of Fame")
{
    SetBadges(3, FALSE);
    EXPECT_EQ(JadeSky_GetTier(), 0);
    SetBadges(6, FALSE);
    EXPECT_EQ(JadeSky_GetTier(), 1);
    SetBadges(7, FALSE);
    EXPECT_EQ(JadeSky_GetTier(), 2);
    SetBadges(8, FALSE);
    EXPECT_EQ(JadeSky_GetTier(), 3);
    SetBadges(8, TRUE);
    EXPECT_EQ(JadeSky_GetTier(), 4);
    for (u32 tier = 1; tier < JADE_SKY_TIER_COUNT; tier++)
    {
        EXPECT_GE(JadeSky_GetPartySize(tier), JadeSky_GetPartySize(tier - 1));
        EXPECT_GT(JadeSky_GetAceLevel(tier), JadeSky_GetAceLevel(tier - 1));
    }
    SetBadges(0, FALSE);
}

TEST("Sky Trainers: every Pokémon of theirs flies, at every Badge count")
{
    for (u32 index = 0; index < JADE_SKY_TRAINER_COUNT; index++)
    {
        EXPECT(JadeSky_IsSkyTrainer(JadeSky_GetTrainerId(index)));
        for (u32 tier = 0; tier < JADE_SKY_TIER_COUNT; tier++)
        {
            u32 size = JadeSky_GetPartySize(tier), ace = JadeSky_GetAceLevel(tier);

            for (u32 slot = JADE_SKY_TEAM_SLOTS - size; slot < JADE_SKY_TEAM_SLOTS; slot++)
            {
                u32 level = (slot == JADE_SKY_TEAM_SLOTS - 1) ? ace : ace - 2;
                u32 species = JadeSky_GetTeamSpecies(index, slot, level);

                EXPECT_NE(species, SPECIES_NONE);
                EXPECT(SpeciesFlies(species));
            }
        }
    }
}

TEST("Sky Trainers: a day has two different trainers at two different posts")
{
    for (u32 day = 0; day < 60; day++)
    {
        struct JadeSkyDay a, b;

        JadeSky_GetDay(day, 30, &a);
        JadeSky_GetDay(day, 30, &b);
        for (u32 i = 0; i < JADE_SKY_PER_DAY; i++)
        {
            EXPECT_LT(a.trainer[i], JADE_SKY_TRAINER_COUNT);
            EXPECT_LT(a.post[i], 30);
            EXPECT_EQ(a.trainer[i], b.trainer[i]);   // the same day, the same pick
            EXPECT_EQ(a.post[i], b.post[i]);
            for (u32 j = 0; j < i; j++)
            {
                EXPECT_NE(a.trainer[i], a.trainer[j]);
                EXPECT_NE(a.post[i], a.post[j]);
            }
        }
    }
}

TEST("Sky Trainers: their team has the Badges' size and levels, evolved by level, with no move that needs the ground")
{
    for (u32 tier = 0; tier < JADE_SKY_TIER_COUNT; tier++)
    {
        for (u32 index = 0; index < JADE_SKY_TRAINER_COUNT; index++)
        {
            u32 count = 0;

            JadeSky_BuildParty(gParties[B_TRAINER_OPPONENT_A], JadeSky_GetTrainerId(index), tier);
            for (u32 i = 0; i < PARTY_SIZE; i++)
            {
                struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];

                if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
                    continue;
                count++;
                EXPECT_LE(GetMonData(mon, MON_DATA_LEVEL), JadeSky_GetAceLevel(tier));
                EXPECT_GE(GetMonData(mon, MON_DATA_LEVEL), JadeSky_GetAceLevel(tier) - 2);
                EXPECT_NE(GetMonData(mon, MON_DATA_MOVE1), MOVE_NONE);
                EXPECT_EQ(GetMonData(mon, MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);
                for (u32 m = 0; m < MAX_MON_MOVES; m++)
                    EXPECT(!IsMoveSkyBattleBanned(GetMonData(mon, MON_DATA_MOVE1 + m)));
                EXPECT(CanMonParticipateInSkyBattle(mon)); // Levitate given where that's how it flies
            }
            EXPECT_EQ(count, JadeSky_GetPartySize(tier));
        }
    }
    // Kai's ace: Starly's line, Staraptor from Lv34
    JadeSky_BuildParty(gParties[B_TRAINER_OPPONENT_A], TRAINER_JADE_SKY_KAI, 0);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][1], MON_DATA_SPECIES), SPECIES_STARAVIA);
    JadeSky_BuildParty(gParties[B_TRAINER_OPPONENT_A], TRAINER_JADE_SKY_KAI, 1);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][2], MON_DATA_SPECIES), SPECIES_STARAPTOR);
}

static void MakeParty(const u16 *species, u32 n)
{
    ZeroPlayerPartyMons();
    for (u32 i = 0; i < n; i++)
    {
        CreateMon(&gParties[B_TRAINER_PLAYER][i], species[i], 40, i + 1, OTID_STRUCT_PLAYER_ID);
        CalculateMonStats(&gParties[B_TRAINER_PLAYER][i]); // 1.18's CreateMon leaves the stats (and HP) at 0
    }
    CalculatePlayerPartyCount();
}

TEST("Sky Trainers: no battle without a Pokémon that flies and can still fight")
{
    static const u16 grounded[] = {SPECIES_METAGROSS, SPECIES_GEODUDE};
    static const u16 withFlyer[] = {SPECIES_METAGROSS, SPECIES_PIDGEOT};
    u32 hp = 0;

    MakeParty(grounded, ARRAY_COUNT(grounded));
    EXPECT(!JadeSky_PlayerCanBattle());
    MakeParty(withFlyer, ARRAY_COUNT(withFlyer));
    EXPECT(JadeSky_PlayerCanBattle());
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP, &hp);
    EXPECT(!JadeSky_PlayerCanBattle());
}

TEST("Sky Trainers: only the flyers go in, and everyone comes back to their own slot as they left the battle")
{
    static const u16 party[] = {SPECIES_METAGROSS, SPECIES_SALAMENCE, SPECIES_GEODUDE, SPECIES_PIDGEOT};
    u32 hp = 7;

    MakeParty(party, ARRAY_COUNT(party));
    JadeSky_PreparePlayerParty();
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_SALAMENCE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_PIDGEOT);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP, &hp); // hurt in the battle

    JadeSky_RestorePlayerParty();
    EXPECT_EQ(CalculatePlayerPartyCount(), 4);
    for (u32 i = 0; i < ARRAY_COUNT(party); i++)
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES), party[i]);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_HP), 7);
    EXPECT(!JadeSky_IsPartyPrepared());
}

TEST("Sky Trainers: a flyer released in the battle (Nuzlocke) doesn't come back, and no one takes its place")
{
    static const u16 party[] = {SPECIES_SALAMENCE, SPECIES_METAGROSS, SPECIES_PIDGEOT, SPECIES_GEODUDE};

    MakeParty(party, ARRAY_COUNT(party));
    JadeSky_PreparePlayerParty();
    ZeroMonData(&gParties[B_TRAINER_PLAYER][0]); // Salamence died and was released (JadeNuzlocke_ReleaseDeadMons)
    CompactPartySlots();

    JadeSky_RestorePlayerParty();
    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_METAGROSS);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_PIDGEOT);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_SPECIES), SPECIES_GEODUDE);
}

TEST("Sky Trainers: a win gives the trainer's Feathers and Gem, more with more Badges; beaten for the rest of the day")
{
    u16 feather, gem;
    u32 featherCount, gemCount, before;

    ClearDailyFlags();
    JadeSky_GetRewards(0, 0, &feather, &featherCount, &gem, &gemCount);
    EXPECT_EQ(feather, ITEM_SWIFT_FEATHER);
    EXPECT_EQ(gem, ITEM_FLYING_GEM);
    before = CountTotalItemQuantityInBag(feather);
    JadeSky_GiveRewardItems(0, 0); // not JadeSky_GiveRewards: the test build's trainer table has no Sky Trainers' names
    EXPECT_EQ(CountTotalItemQuantityInBag(feather), before + featherCount);
    EXPECT_GE(CountTotalItemQuantityInBag(gem), gemCount);
    JadeSky_GetRewards(0, 4, &feather, &featherCount, &gem, &gemCount);
    EXPECT_GT(featherCount, 2);
    EXPECT_EQ(gemCount, 2);

    EXPECT(!JadeSky_IsBeaten(1));
    JadeSky_SetBeaten(1);
    EXPECT(JadeSky_IsBeaten(1));
    ClearDailyFlags(); // a new day
    EXPECT(!JadeSky_IsBeaten(1));
}

TEST("Sky Trainers: every ace, at every Badge count, has its ride sprite for the soaring map")
{
    for (u32 index = 0; index < JADE_SKY_TRAINER_COUNT; index++)
    {
        for (u32 tier = 0; tier < JADE_SKY_TIER_COUNT; tier++)
            EXPECT(JadeSoar_HasSkyMount(JadeSky_GetTeamSpecies(index, JADE_SKY_TEAM_SLOTS - 1, JadeSky_GetAceLevel(tier))));
    }
}

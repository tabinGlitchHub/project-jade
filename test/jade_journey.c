#include "global.h"
#include "test/test.h"
#include "test/battle.h"
#include "event_data.h"
#include "jade_journey.h"
#include "money.h"
#include "overworld.h"
#include "constants/game_stat.h"

// Project Jade (goal 33): the Hall of Fame journey record's counters (src/jade_journey.c).

TEST("Journey: a save from before the record has its new stat slots cleared once")
{
    gSaveBlock1Ptr->jadeJourney.magic = 0;
    for (u32 i = GAME_STAT_JADE_WINS; i <= GAME_STAT_JADE_ONE_HIT_KOS; i++)
        gSaveBlock1Ptr->gameStats[i] = 0; // raw zero: reads as the encryption key
    JadeJourney_UpgradeSave();
    EXPECT_EQ(gSaveBlock1Ptr->jadeJourney.magic, JADE_JOURNEY_MAGIC);
    for (u32 i = GAME_STAT_JADE_WINS; i <= GAME_STAT_JADE_ONE_HIT_KOS; i++)
        EXPECT_EQ(GetGameStat(i), 0);
    // set up once: a later load keeps the counts
    IncrementGameStat(GAME_STAT_JADE_WINS);
    JadeJourney_UpgradeSave();
    EXPECT_EQ(GetGameStat(GAME_STAT_JADE_WINS), 1);
}

TEST("Journey: money added to the player's counts as earned, other money does not")
{
    u32 other = 0;

    JadeJourney_NewGame();
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    AddMoney(&gSaveBlock1Ptr->money, 250);
    AddMoney(&other, 500);
    EXPECT_EQ(GetGameStat(GAME_STAT_JADE_MONEY_EARNED), 250);
}

TEST("Journey: items found count")
{
    JadeJourney_NewGame();
    JadeJourney_ItemFound();
    JadeJourney_ItemFound();
    EXPECT_EQ(gSaveBlock1Ptr->jadeJourney.itemsFound, 2);
}

SINGLE_BATTLE_TEST("Journey: a foe knocked out from full HP counts as a knockout and a one-hit KO")
{
    u32 kosBefore = 0, oneHitBefore = 0;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); MaxHP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        kosBefore = GetGameStat(GAME_STAT_JADE_KNOCKOUTS);
        oneHitBefore = GetGameStat(GAME_STAT_JADE_ONE_HIT_KOS);
        TURN { MOVE(player, MOVE_TACKLE); SEND_OUT(opponent, 1); }
    } SCENE {
        MESSAGE("The opposing Wobbuffet fainted!");
    } THEN {
        EXPECT_EQ(GetGameStat(GAME_STAT_JADE_KNOCKOUTS), kosBefore + 1);
        EXPECT_EQ(GetGameStat(GAME_STAT_JADE_ONE_HIT_KOS), oneHitBefore + 1);
    }
}

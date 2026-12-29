#include "global.h"
#include "battle.h"
#include "jade_battle_ui.h"
#include "safari_zone.h"
#include "test/test.h"

// Project Jade, goal 29 (flow 95 §12): the Sword/Shield-style battle menus.

TEST("Battle menus: the command stack goes Fight, Pokemon, Bag, Run and round")
{
    // gActionSelectionCursor keeps Emerald's 2x2 numbers: 0 Fight, 1 Bag, 2 Pokemon, 3 Run
    gBattleTypeFlags = 0;
    EXPECT_EQ(JadeBattleUi_NextCommandCursor(0, FALSE), 2);
    EXPECT_EQ(JadeBattleUi_NextCommandCursor(2, FALSE), 1);
    EXPECT_EQ(JadeBattleUi_NextCommandCursor(1, FALSE), 3);
    EXPECT_EQ(JadeBattleUi_NextCommandCursor(3, FALSE), 0);
    EXPECT_EQ(JadeBattleUi_NextCommandCursor(0, TRUE), 3);
    EXPECT_EQ(JadeBattleUi_NextCommandCursor(1, TRUE), 2);
}

TEST("Battle menus: the Safari Zone's stack goes in its menu's order")
{
    gBattleTypeFlags = BATTLE_TYPE_SAFARI;
    if (GetSafariActions() == SAFARI_ACTIONS_JADE_PARK)
    {
        EXPECT_EQ(JadeBattleUi_NextCommandCursor(0, FALSE), 1);
        EXPECT_EQ(JadeBattleUi_NextCommandCursor(1, FALSE), 0);
    }
    else
    {
        EXPECT_EQ(JadeBattleUi_NextCommandCursor(0, FALSE), 1);
        EXPECT_EQ(JadeBattleUi_NextCommandCursor(2, FALSE), 3);
        EXPECT_EQ(JadeBattleUi_NextCommandCursor(3, FALSE), 0);
        EXPECT_EQ(JadeBattleUi_NextCommandCursor(0, TRUE), 3);
    }
    gBattleTypeFlags = 0;
}

TEST("Battle menus: the move stack goes down and up and round, over the moves there are")
{
    EXPECT_EQ(JadeBattleUi_NextMoveCursor(0, 4, FALSE), 1);
    EXPECT_EQ(JadeBattleUi_NextMoveCursor(3, 4, FALSE), 0);
    EXPECT_EQ(JadeBattleUi_NextMoveCursor(0, 4, TRUE), 3);
    EXPECT_EQ(JadeBattleUi_NextMoveCursor(1, 2, FALSE), 0);
    EXPECT_EQ(JadeBattleUi_NextMoveCursor(0, 3, TRUE), 2);
    EXPECT_EQ(JadeBattleUi_NextMoveCursor(0, 1, FALSE), 0);
}

TEST("Battle menus: on in every battle but the Battle Arena")
{
    gBattleTypeFlags = BATTLE_TYPE_DOUBLE;
    EXPECT(JadeBattleUi_IsOn());
    gBattleTypeFlags = BATTLE_TYPE_ARENA | BATTLE_TYPE_TRAINER;
    EXPECT(!JadeBattleUi_IsOn());
    gBattleTypeFlags = 0;
}

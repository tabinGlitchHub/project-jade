#include "global.h"
#include "jade_start_menu.h"
#include "test/test.h"

// Project Jade (G21-c): the start menu grid's layout and D-pad movement.

TEST("Start menu grid: rows of 1-5 cards centre on screen, two rows for 6-10 entries (G21-c)")
{
    u8 col, row;

    // BG0 is scrolled 4 px left: a card at tile col c starts on screen at 8c - 4.
    JadeStartMenu_GetCardTile(0, 5, &col, &row);
    EXPECT_EQ(col, 1);           // 5 cards: 4 px margins on both sides
    EXPECT_EQ(row, 7);           // one row sits in the middle
    JadeStartMenu_GetCardTile(4, 5, &col, &row);
    EXPECT_EQ(col * 8 - 4 + 40, 236);
    JadeStartMenu_GetCardTile(0, 1, &col, &row);
    EXPECT_EQ(col * 8 - 4, 100); // a single card is centred: (240 - 40) / 2
    JadeStartMenu_GetCardTile(0, 9, &col, &row);
    EXPECT_EQ(row, 4);
    JadeStartMenu_GetCardTile(5, 9, &col, &row);
    EXPECT_EQ(row, 11);
    EXPECT_EQ(col * 8 - 4, 28);  // a row of 4: (240 - 184) / 2
}

TEST("Start menu grid: left/right step in reading order and wrap (G21-c)")
{
    EXPECT_EQ(JadeStartMenu_Move(0, 9, 1, 0), 1);
    EXPECT_EQ(JadeStartMenu_Move(4, 9, 1, 0), 5);  // end of the first row -> start of the second
    EXPECT_EQ(JadeStartMenu_Move(8, 9, 1, 0), 0);  // last -> first
    EXPECT_EQ(JadeStartMenu_Move(0, 9, -1, 0), 8);
    EXPECT_EQ(JadeStartMenu_Move(5, 9, -1, 0), 4);
}

TEST("Start menu grid: up/down go to the nearest card of the other row (G21-c)")
{
    // 9 entries: first row 5 cards (cols 1, 7, 13, 19, 25), second row 4 (cols 4, 10, 16, 22).
    EXPECT_EQ(JadeStartMenu_Move(0, 9, 0, 1), 5);
    EXPECT_EQ(JadeStartMenu_Move(4, 9, 0, 1), 8);
    EXPECT_EQ(JadeStartMenu_Move(2, 9, 0, 1), 6);  // a tie goes left
    EXPECT_EQ(JadeStartMenu_Move(5, 9, 0, -1), 0);
    EXPECT_EQ(JadeStartMenu_Move(8, 9, 0, 1), 3);  // down from the last row wraps to the first
    // 6 entries: the lone second-row card is reached from anywhere above.
    EXPECT_EQ(JadeStartMenu_Move(0, 6, 0, 1), 5);
    EXPECT_EQ(JadeStartMenu_Move(4, 6, 0, 1), 5);
    EXPECT_EQ(JadeStartMenu_Move(5, 6, 0, -1), 2);
    // one row: up/down do nothing
    EXPECT_EQ(JadeStartMenu_Move(3, 5, 0, 1), 3);
    EXPECT_EQ(JadeStartMenu_Move(3, 5, 0, -1), 3);
}

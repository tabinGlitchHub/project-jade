#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "jade_game_options.h"
#include "jade_healthbox.h"
#include "test/battle.h"
#include "test/test.h"
#include "type_icons.h"

// Project Jade, goal 26 (flow 95 §10): the HP boxes.

TEST("HP box: a bar shows at least a pixel while any HP is left")
{
    EXPECT_EQ(JadeBox_GetBarPixels(0, 100), 0);
    EXPECT_EQ(JadeBox_GetBarPixels(1, 100), 1);
    EXPECT_EQ(JadeBox_GetBarPixels(JADE_BOX_BAR_UNITS / 2, 100), 50);
    EXPECT_EQ(JadeBox_GetBarPixels(JADE_BOX_BAR_UNITS, 100), 100);
    EXPECT_EQ(JadeBox_GetBarPixels(JADE_BOX_BAR_UNITS, 84), 84); // shorter beside a status
}

TEST("HP box: stat changes stop where the number starts")
{
    EXPECT_EQ(JadeBox_GetChipCount(0, 60), 0);
    EXPECT_EQ(JadeBox_GetChipCount(2, 66), 2);
    EXPECT_EQ(JadeBox_GetChipCount(7, 66), 3);
    EXPECT_EQ(JadeBox_GetChipCount(7, 59), 3);
    EXPECT_EQ(JadeBox_GetChipCount(7, 58), 2);
    EXPECT_EQ(JadeBox_GetChipCount(7, 10), 0);
}

WILD_BATTLE_TEST("HP box: a foe's types follow the setting, the player's own are always known")
{
    u32 setting;

    PARAMETRIZE { setting = JADE_TYPE_ICONS_ALWAYS; }
    PARAMETRIZE { setting = JADE_TYPE_ICONS_CAUGHT; }
    FlagSet(FLAG_JADE_TYPE_ANALYSIS);
    gSaveBlock2Ptr->optionsTypeIcons = setting;
    GIVEN {
        PLAYER(SPECIES_PIKACHU);
        OPPONENT(SPECIES_SKARMORY);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(GetBattlerPublicType(0, 0), TYPE_ELECTRIC);
        if (setting == JADE_TYPE_ICONS_ALWAYS)
        {
            EXPECT_EQ(GetBattlerPublicType(1, 0), TYPE_STEEL);
            EXPECT_EQ(GetBattlerPublicType(1, 1), TYPE_FLYING);
        }
        else
        {
            EXPECT_EQ(GetBattlerPublicType(1, 0), TYPE_MYSTERY);
        }
        gSaveBlock2Ptr->optionsTypeIcons = JADE_TYPE_ICONS_OFF;
        FlagClear(FLAG_JADE_TYPE_ANALYSIS);
    }
}

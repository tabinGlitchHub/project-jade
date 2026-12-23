#include "global.h"
#include "event_data.h"
#include "item.h"
#include "test/overworld_script.h"
#include "test/test.h"

// Project Jade (G3-j): evolution items that thematic NPCs give (data/scripts/jade_gifts.inc).
// A gift shows a message, which the immediate script context can't run, so these tests cover the
// gates: a script that reaches the final setvar returned without trying to give anything.

static const u16 sGiftFlags[] =
{
    FLAG_JADE_GIFT_LINKING_CORD,
    FLAG_JADE_GIFT_KINGS_ROCK,
    FLAG_JADE_GIFT_DUBIOUS_DISC,
    FLAG_JADE_GIFT_UPGRADE,
    FLAG_JADE_GIFT_METAL_COAT,
    FLAG_JADE_GIFT_DEEP_SEA_TOOTH,
    FLAG_JADE_GIFT_OVAL_STONE,
    FLAG_JADE_GIFT_SUN_STONE,
    FLAG_JADE_GIFT_DAWN_STONE,
    FLAG_JADE_GIFT_MOON_STONE,
    FLAG_JADE_GIFT_ELECTIRIZER,
    FLAG_JADE_GIFT_ICE_STONE,
    FLAG_JADE_GIFT_TM_DRAINING_KISS,
    FLAG_JADE_GIFT_TM_PLAY_ROUGH,
    FLAG_JADE_GIFT_TM_DAZZLING_GLEAM,
};

#include "jade_tm_gift_flags.h" // Project Jade (G17-d): the flags of the generated TM gifts (jade.py tmgifts apply)

static void SetGiftFlags(bool32 set)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sGiftFlags); i++)
    {
        if (set)
            FlagSet(sGiftFlags[i]);
        else
            FlagClear(sGiftFlags[i]);
    }
    for (i = 0; i < ARRAY_COUNT(sJadeTmGiftFlags); i++)
    {
        if (set)
            FlagSet(sJadeTmGiftFlags[i]);
        else
            FlagClear(sJadeTmGiftFlags[i]);
    }
}

TEST("Evolution item gifts: an NPC who already gave theirs goes back to their usual talk (G3-j)")
{
    SetGiftFlags(TRUE);
    FlagClear(FLAG_TEMP_1);
    VarSet(VAR_TRICK_HOUSE_LEVEL, 7);
    RUN_OVERWORLD_SCRIPT(
        call JadeGifts_EventScript_TrickMaster;
        call JadeGifts_EventScript_MrStone;
        call JadeGifts_EventScript_StevenMetalCoat;
        call JadeGifts_EventScript_SternDeepSeaTooth;
        call JadeGifts_EventScript_DaycareManOvalStone;
        call JadeGifts_EventScript_FlowerShopSunStone;
        call JadeGifts_EventScript_WallysAuntDawnStone;
        call JadeGifts_EventScript_CozmoMoonStone;
        call JadeGifts_EventScript_WattsonElectirizer;
        call JadeGifts_EventScript_WeatherScientistIceStone;
        call JadeGifts_EventScript_WandasBoyfriendDrainingKiss;
        call JadeGifts_EventScript_DaycareLadyPlayRough;
        call JadeGifts_EventScript_LisiaDazzlingGleam;
        setvar VAR_RESULT, 7;
    );
    EXPECT_EQ(gSpecialVar_Result, 7);
    VarSet(VAR_TRICK_HOUSE_LEVEL, 0);
    SetGiftFlags(FALSE);
}

TEST("Evolution item gifts: the Trick Master gives nothing before the first puzzle is done (G3-j)")
{
    SetGiftFlags(FALSE);
    VarSet(VAR_TRICK_HOUSE_LEVEL, 0);
    RUN_OVERWORLD_SCRIPT(
        call JadeGifts_EventScript_TrickMaster;
        setvar VAR_RESULT, 7;
    );
    EXPECT_EQ(gSpecialVar_Result, 7);
    EXPECT(!FlagGet(FLAG_JADE_GIFT_LINKING_CORD));
}

TEST("Evolution item gifts: the Trick Master's later gifts wait for their puzzles (G3-j)")
{
    SetGiftFlags(FALSE);
    FlagSet(FLAG_JADE_GIFT_LINKING_CORD);
    VarSet(VAR_TRICK_HOUSE_LEVEL, 1);
    RUN_OVERWORLD_SCRIPT(
        call JadeGifts_EventScript_TrickMaster;
        setvar VAR_RESULT, 7;
    );
    // After puzzle 1 with the Linking Cord given, neither the King's Rock nor the Dubious Disc is tried.
    EXPECT_EQ(gSpecialVar_Result, 7);
    EXPECT(!FlagGet(FLAG_JADE_GIFT_KINGS_ROCK));
    EXPECT(!FlagGet(FLAG_JADE_GIFT_DUBIOUS_DISC));
    VarSet(VAR_TRICK_HOUSE_LEVEL, 0);
    FlagClear(FLAG_JADE_GIFT_LINKING_CORD);
}

TEST("Evolution item gifts: Mr. Stone keeps the Upgrade for a visit after the Exp. Share (G3-j)")
{
    SetGiftFlags(FALSE);
    FlagSet(FLAG_TEMP_1); // set by the Exp. Share scene, cleared when the player leaves the map
    RUN_OVERWORLD_SCRIPT(
        call JadeGifts_EventScript_MrStone;
        setvar VAR_RESULT, 7;
    );
    EXPECT_EQ(gSpecialVar_Result, 7);
    EXPECT(!FlagGet(FLAG_JADE_GIFT_UPGRADE));
    FlagClear(FLAG_TEMP_1);
}

TEST("Fairy TMs: the TMs teach Dazzling Gleam, Play Rough, Moonblast and Draining Kiss (G6-b)")
{
    // Goal 15: the TM numbers are the user's to arrange (the tutor page), so the items are found by move.
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM_DAZZLING_GLEAM), MOVE_DAZZLING_GLEAM);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM_PLAY_ROUGH), MOVE_PLAY_ROUGH);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM_MOONBLAST), MOVE_MOONBLAST);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM_DRAINING_KISS), MOVE_DRAINING_KISS);
    EXPECT(CanLearnTeachableMove(SPECIES_CLEFAIRY, MOVE_MOONBLAST));
    EXPECT(CanLearnTeachableMove(SPECIES_MAWILE, MOVE_PLAY_ROUGH));
}

// Project Jade (goal 7): Lisia's show in Slateport (data/scripts/jade_lisia.inc). Slateport's OnTransition arms the
// north exit's trigger (VAR_TEMP_9) once the Devon Parts are delivered and until she has given TM Dazzling Gleam;
// the show's people stay hidden (FLAG_TEMP_1D, FLAG_TEMP_1E) until the scene shows them.
static u32 RunLisiaSetup(bool32 delivered, bool32 gotTm)
{
    u32 armed;
    bool32 wasDelivered = FlagGet(FLAG_DELIVERED_DEVON_GOODS);

    if (delivered)
        FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    else
        FlagClear(FLAG_DELIVERED_DEVON_GOODS);
    if (gotTm)
        FlagSet(FLAG_JADE_GIFT_TM_DAZZLING_GLEAM);
    else
        FlagClear(FLAG_JADE_GIFT_TM_DAZZLING_GLEAM);
    VarSet(VAR_TEMP_9, 0);
    FlagClear(FLAG_TEMP_1D);
    FlagClear(FLAG_TEMP_1E);
    RUN_OVERWORLD_SCRIPT(
        call JadeLisia_EventScript_SlateportSetup;
    );
    EXPECT(FlagGet(FLAG_TEMP_1D));
    EXPECT(FlagGet(FLAG_TEMP_1E));
    armed = VarGet(VAR_TEMP_9);
    VarSet(VAR_TEMP_9, 0);
    FlagClear(FLAG_TEMP_1D);
    FlagClear(FLAG_TEMP_1E);
    FlagClear(FLAG_JADE_GIFT_TM_DAZZLING_GLEAM);
    if (wasDelivered)
        FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    else
        FlagClear(FLAG_DELIVERED_DEVON_GOODS);
    return armed;
}

TEST("Lisia: her Slateport show waits for the Devon Parts to be delivered (goal 7)")
{
    EXPECT_EQ(RunLisiaSetup(FALSE, FALSE), 0);
}

TEST("Lisia: her Slateport show is armed after the Devon Parts are delivered (goal 7)")
{
    EXPECT_EQ(RunLisiaSetup(TRUE, FALSE), 1);
}

TEST("Lisia: her Slateport show plays once, until she gave TM Dazzling Gleam (goal 7)")
{
    EXPECT_EQ(RunLisiaSetup(TRUE, TRUE), 0);
}

// Project Jade (G6-f): catching Deoxys gives the Cosmic Rune (data/maps/BirthIsland_Exterior/scripts.inc). The gift
// shows a message, so this covers the gate: a player who already has the rune gets no second one.
TEST("Cosmic Rune: catching Deoxys again doesn't give a second rune (G6-f)")
{
    AddBagItem(ITEM_COSMIC_RUNE, 1);
    RUN_OVERWORLD_SCRIPT(
        call EventScript_JadeGiveCosmicRune;
        setvar VAR_RESULT, 7;
    );
    EXPECT_EQ(gSpecialVar_Result, 7);
    EXPECT(CheckBagHasItem(ITEM_COSMIC_RUNE, 1));
    EXPECT(!CheckBagHasItem(ITEM_COSMIC_RUNE, 2));
    RemoveBagItem(ITEM_COSMIC_RUNE, 1);
}

#include "global.h"
#include "battle_info.h"
#include "test/battle.h"

// Project Jade, goal 21: the battle info menu (L in battle) shows a foe's ability and held item only once the
// battle has shown them (PartyState.abilityShown / itemShown, set by RecordAbilityBattle /
// RecordItemEffectBattle); a consumed item is listed struck through. The player's own Pokémon show everything.

ASSUMPTIONS
{
    ASSUME(gItemsInfo[ITEM_LEFTOVERS].holdEffect == HOLD_EFFECT_LEFTOVERS);
    ASSUME(gItemsInfo[ITEM_SITRUS_BERRY].holdEffect == HOLD_EFFECT_RESTORE_PCT_HP);
}

SINGLE_BATTLE_TEST("Battle info: a foe's ability is ??? until it shows, your own is always known")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); }
    } WHEN {
        TURN {}
    } THEN {
        EXPECT(BattleInfo_IsAbilityKnown(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)));
        EXPECT(!BattleInfo_IsAbilityKnown(GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT)));
    }
}

SINGLE_BATTLE_TEST("Battle info: a foe's ability shown by its pop-up is known")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_NINETALES) { Ability(ABILITY_DROUGHT); }
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_DROUGHT);
    } THEN {
        EXPECT(BattleInfo_IsAbilityKnown(GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT)));
    }
}

SINGLE_BATTLE_TEST("Battle info: a foe's item is ??? until it shows, then named")
{
    u32 hp;
    enum BattleInfoItemReveal expected;

    PARAMETRIZE { hp = 100; expected = B_INFO_ITEM_HIDDEN; } // Leftovers has nothing to heal
    PARAMETRIZE { hp = 50; expected = B_INFO_ITEM_HELD; }    // Leftovers heals at the end of the turn

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_LEFTOVERS); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(100); HP(hp); Item(ITEM_LEFTOVERS); }
    } WHEN {
        TURN {}
    } THEN {
        u32 item = ITEM_NONE;
        EXPECT_EQ(BattleInfo_GetShownItem(GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT), &item), expected);
        if (expected == B_INFO_ITEM_HELD)
            EXPECT_EQ(item, ITEM_LEFTOVERS);
        EXPECT_EQ(BattleInfo_GetShownItem(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT), &item), B_INFO_ITEM_HELD);
        EXPECT_EQ(item, ITEM_LEFTOVERS);
    }
}

SINGLE_BATTLE_TEST("Battle info: a foe's eaten berry is listed as used")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(80); HP(41); Item(ITEM_SITRUS_BERRY); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ITEM_POPUP(opponent, ITEM_SITRUS_BERRY);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_BERRY, opponent);
    } THEN {
        u32 item = ITEM_NONE;
        EXPECT_EQ(BattleInfo_GetShownItem(GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT), &item), B_INFO_ITEM_USED);
        EXPECT_EQ(item, ITEM_SITRUS_BERRY);
    }
}

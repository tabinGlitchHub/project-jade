#include "global.h"
#include "event_data.h"
#include "jade_rogue.h"
#include "test/battle.h"

// Project Jade, goal 10 (G10-a): a rogue chase battle (FLAG_JADE_CHASE_BATTLE). The wild Pokémon's HP stops at
// a tenth of its max (rounded up), and once it is there it flees: right after the action that brought it
// there, or at the end of the turn for end-of-turn damage. Save data (the flag) is cleared before each test.

WILD_BATTLE_TEST("Rogue chase: a hit stops at a tenth of the wild Pokémon's max HP, and it flees at once")
{
    GIVEN {
        FlagSet(FLAG_JADE_CHASE_BATTLE);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(15); MaxHP(100); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, hp: 10);
        MESSAGE("{PLAY_SE SE_FLEE}The wild Wobbuffet fled!");
        NONE_OF { MESSAGE("The wild Wobbuffet fainted!"); }
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
        EXPECT_EQ(opponent->hp, 10);
    }
}

WILD_BATTLE_TEST("Rogue chase: end-of-turn damage stops at the floor too, and it flees at the end of the turn")
{
    GIVEN {
        FlagSet(FLAG_JADE_CHASE_BATTLE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(12); MaxHP(100); Status1(STATUS1_POISON); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("The wild Wobbuffet was hurt by its poisoning!");
        HP_BAR(opponent, hp: 10);
        MESSAGE("{PLAY_SE SE_FLEE}The wild Wobbuffet fled!");
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_MON_FLED);
    }
}

WILD_BATTLE_TEST("Rogue chase: without the flag the same hit knocks it out")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(15); MaxHP(100); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("The wild Wobbuffet fainted!");
    }
}

WILD_BATTLE_TEST("Rogue chase: the player's Pokémon takes damage as usual")
{
    GIVEN {
        FlagSet(FLAG_JADE_CHASE_BATTLE);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet fainted!");
    }
}

// Meeting 2 (G10-d): the Granite Cave Kadabra caught by the player holds its Twisted Spoon. The script sets the
// item before the battle (special JadeRogue_SetCatchHeldItem) and clears it after.
WILD_BATTLE_TEST("Rogue Zorua meeting 2: a Pokémon caught with a catch item set holds that item")
{
    enum Item wildItem = ITEM_NONE, expected = ITEM_NONE;

    PARAMETRIZE { wildItem = ITEM_NONE;       expected = ITEM_TWISTED_SPOON; }
    PARAMETRIZE { wildItem = ITEM_ORAN_BERRY; expected = ITEM_ORAN_BERRY; } // it keeps an item it already holds

    GIVEN {
        gSpecialVar_0x8004 = ITEM_TWISTED_SPOON;
        JadeRogue_SetCatchHeldItem();
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_KADABRA) { Item(wildItem); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_KADABRA);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), expected);
        JadeRogue_ClearCatchHeldItem();
    }
}

WILD_BATTLE_TEST("Rogue Zorua meeting 2: without a catch item set, a caught Pokémon holds nothing new")
{
    GIVEN {
        JadeRogue_ClearCatchHeldItem();
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_KADABRA);
    } WHEN {
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}

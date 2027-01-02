#include "global.h"
#include "event_data.h"
#include "jade_theta.h"
#include "money.h"
#include "test/battle.h"

// Project Jade (G10-k, T7): the Theta-Deoxys battle (FLAG_JADE_THETA_BATTLE, set by src/jade_theta.c). The wild
// Pokémon's HP stops at 1% of its max (rounded up) and it doesn't flee; any ball catches it there; the lent
// Rayquaza enters as Mega Rayquaza. In the game the battle is in space, so Space Terrain is on
// (test/battle/jade_space_terrain.c; tests force their environment).
// Save data (the flag) is cleared before each test.

WILD_BATTLE_TEST("Theta-Deoxys battle: a hit stops at 1% of the wild Pokémon's max HP, and it stays")
{
    GIVEN {
        FlagSet(FLAG_JADE_THETA_BATTLE);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(20); MaxHP(250); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_EMBER); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent, hp: 3);
        NONE_OF { MESSAGE("The wild Wobbuffet fainted!"); MESSAGE("{PLAY_SE SE_FLEE}The wild Wobbuffet fled!"); }
    } THEN {
        EXPECT_EQ(opponent->hp, 3);
    }
}

WILD_BATTLE_TEST("Theta-Deoxys battle: a one-hit KO move stops at the floor too")
{
    GIVEN {
        FlagSet(FLAG_JADE_THETA_BATTLE);
        PLAYER(SPECIES_GLALIE) { Level(100); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(50); MaxHP(200); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SHEER_COLD); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        NONE_OF { MESSAGE("The wild Wobbuffet fainted!"); }
    } THEN {
        EXPECT_EQ(opponent->hp, 2);
    }
}

WILD_BATTLE_TEST("Theta-Deoxys battle: at the floor any ball catches it")
{
    GIVEN {
        FlagSet(FLAG_JADE_THETA_BATTLE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_DEOXYS_THETA) { HP(2); MaxHP(200); Item(ITEM_COSMIC_RUNE); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_POKE_BALL, WITH_RNG(RNG_BALLTHROW_SHAKE, MAX_u16)); }
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_CAUGHT);
        // Theta is a battle forme (as Primal Kyogre's): caught, it is Deoxys holding the rune, Theta again in battle (G6-f)
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_DEOXYS_NORMAL);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_COSMIC_RUNE);
    }
}

WILD_BATTLE_TEST("Theta-Deoxys battle: above the floor a ball can miss it")
{
    GIVEN {
        FlagSet(FLAG_JADE_THETA_BATTLE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_DEOXYS_THETA) { HP(150); MaxHP(200); Item(ITEM_COSMIC_RUNE); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_POKE_BALL, WITH_RNG(RNG_BALLTHROW_SHAKE, MAX_u16)); }
    } THEN {
        EXPECT_NE(gBattleOutcome, B_OUTCOME_CAUGHT);
    }
}

WILD_BATTLE_TEST("Theta-Deoxys battle: in space, Mega Rayquaza's Delta Stream replaces Space Terrain's sun")
{
    GIVEN {
        FlagSet(FLAG_JADE_THETA_BATTLE);
        Environment(BATTLE_ENVIRONMENT_SPACE); // the game picks it for this battle (battle_setup.c); tests run as recorded battles, which force BUILDING
        PLAYER(SPECIES_RAYQUAZA_MEGA);
        OPPONENT(SPECIES_DEOXYS_THETA);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT(gFieldStatuses & STATUS_FIELD_JADE_SPACE);
        EXPECT_EQ(gBattleWeather, B_WEATHER_STRONG_WINDS);
        EXPECT_EQ(player->species, SPECIES_RAYQUAZA_MEGA);
    }
}

// Outside a Nuzlocke run a loss only replays the battle (src/jade_theta.c), so it costs no money and says nothing of it
WILD_BATTLE_TEST("Theta-Deoxys battle: losing costs no money")
{
    GIVEN {
        FlagSet(FLAG_JADE_THETA_BATTLE);
        SetMoney(&gSaveBlock1Ptr->money, 5000);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(1); }
        OPPONENT(SPECIES_DEOXYS_THETA) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_EMBER); }
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_LOST);
        EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 5000);
    }
}

WILD_BATTLE_TEST("Theta-Deoxys battle: without the flag a lost wild battle still costs money")
{
    GIVEN {
        SetMoney(&gSaveBlock1Ptr->money, 5000);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(1); }
        OPPONENT(SPECIES_DEOXYS_THETA) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_EMBER); }
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_LOST);
        EXPECT_LT(GetMoney(&gSaveBlock1Ptr->money), 5000);
    }
}

WILD_BATTLE_TEST("Theta-Deoxys battle: once it is down to the floor, each turn's end says to throw a ball")
{
    GIVEN {
        FlagSet(FLAG_JADE_THETA_BATTLE);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(20); MaxHP(250); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_EMBER); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        NOT MESSAGE("The wild Wobbuffet can barely move!\nNow's the chance: throw a Poké Ball!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, player);
        HP_BAR(opponent, hp: 3);
        MESSAGE("The wild Wobbuffet can barely move!\nNow's the chance: throw a Poké Ball!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("The wild Wobbuffet can barely move!\nNow's the chance: throw a Poké Ball!");
    }
}

// Project Jade (G10-l, user 2027-01-01): Theta-Deoxys starts with the totem aura, +1 to its five stats. The game
// queues it when it makes the battle (JadeTheta_QueueDeoxysAura in CB2_StartDeoxysBattle); here the test queues it.
WILD_BATTLE_TEST("Theta-Deoxys battle: Deoxys starts with +1 to its five stats and the totem aura")
{
    GIVEN {
        FlagSet(FLAG_JADE_THETA_BATTLE);
        JadeTheta_QueueDeoxysAura();
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_DEOXYS_THETA) { Item(ITEM_COSMIC_RUNE); }
    } WHEN {
        TURN {}
    } SCENE {
        MESSAGE("The wild Deoxys's aura flared to life!");
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(opponent->statStages[STAT_ACC], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

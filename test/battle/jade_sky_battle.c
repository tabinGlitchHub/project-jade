#include "global.h"
#include "test/battle.h"
#include "jade_soar.h"
#include "constants/region_map_sections.h"

// Project Jade (G13-o): every battle begun while soaring is a Sky Battle: the moves that need the ground fail
// (the expansion's skyBattleBanned), for the player and the wild Pokémon alike. JadeSoar_SetCloudBattle stands in
// for flying into a rustling cloud.

WILD_BATTLE_TEST("Sky Battle: a Ground move fails in a battle begun while soaring")
{
    GIVEN {
        JadeSoar_SetCloudBattle(MAPSEC_ROUTE_119);
        PLAYER(SPECIES_PIDGEOT) { Ability(ABILITY_KEEN_EYE); Moves(MOVE_EARTHQUAKE, MOVE_AIR_SLASH); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); }
    } WHEN {
        TURN { MOVE(player, MOVE_EARTHQUAKE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, player);
        MESSAGE("But it failed!");
    } THEN {
        EXPECT(gBattleStruct->isSkyBattle);
        JadeSoar_SetCloudBattle(MAPSEC_NONE);
    }
}

WILD_BATTLE_TEST("Sky Battle: moves that work in the sky still hit while soaring")
{
    GIVEN {
        JadeSoar_SetCloudBattle(MAPSEC_ROUTE_119);
        PLAYER(SPECIES_PIDGEOT) { Ability(ABILITY_KEEN_EYE); Moves(MOVE_EARTHQUAKE, MOVE_AIR_SLASH); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); }
    } WHEN {
        TURN { MOVE(player, MOVE_AIR_SLASH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AIR_SLASH, player);
    } THEN {
        JadeSoar_SetCloudBattle(MAPSEC_NONE);
    }
}

WILD_BATTLE_TEST("Sky Battle: a battle on the ground is not one")
{
    GIVEN {
        JadeSoar_SetCloudBattle(MAPSEC_NONE);
        PLAYER(SPECIES_PIDGEOT) { Ability(ABILITY_KEEN_EYE); Moves(MOVE_EARTHQUAKE, MOVE_AIR_SLASH); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); }
    } WHEN {
        TURN { MOVE(player, MOVE_EARTHQUAKE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, player);
    } THEN {
        EXPECT(!gBattleStruct->isSkyBattle);
    }
}

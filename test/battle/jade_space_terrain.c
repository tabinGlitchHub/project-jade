#include "global.h"
#include "test/battle.h"
#include "battle_anim.h"

// Project Jade (G10-k): Space Terrain (src/jade_space_terrain.c), on for the whole of any battle in
// BATTLE_ENVIRONMENT_SPACE (the Theta-Deoxys battle), with permanent sun.

SINGLE_BATTLE_TEST("Space Terrain: a space battle starts with it and permanent sun")
{
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
        TURN { }
        TURN { }
        TURN { }
        TURN { }
        TURN { }
    } SCENE {
        MESSAGE("The battle is in space! Space Terrain is in effect!");
    } THEN {
        EXPECT(gFieldStatuses & STATUS_FIELD_JADE_SPACE);
        EXPECT(gBattleWeather & B_WEATHER_SUN_NORMAL);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: not in other battles")
{
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_PLAIN);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } THEN {
        EXPECT(!(gFieldStatuses & STATUS_FIELD_JADE_SPACE));
        EXPECT(!(gBattleWeather & B_WEATHER_SUN));
    }
}

SINGLE_BATTLE_TEST("Space Terrain: terrain, weather, sound, wind and Ground moves fail")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_ELECTRIC_TERRAIN; }
    PARAMETRIZE { move = MOVE_TERRAIN_PULSE; }
    PARAMETRIZE { move = MOVE_RAIN_DANCE; }
    PARAMETRIZE { move = MOVE_SUNNY_DAY; }
    PARAMETRIZE { move = MOVE_WEATHER_BALL; }
    PARAMETRIZE { move = MOVE_HYPER_VOICE; }
    PARAMETRIZE { move = MOVE_AIR_SLASH; }
    PARAMETRIZE { move = MOVE_FAIRY_WIND; }
    PARAMETRIZE { move = MOVE_TAILWIND; }
    PARAMETRIZE { move = MOVE_EARTHQUAKE; }
    PARAMETRIZE { move = MOVE_SPIKES; }
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        MESSAGE("But it can't work in Space Terrain!");
        NONE_OF { ANIMATION(ANIM_TYPE_MOVE, move, player); }
    } THEN {
        EXPECT(gFieldTimers.terrain == B_TERRAIN_NONE);
        EXPECT(gBattleWeather & B_WEATHER_SUN_NORMAL);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: Thousand Arrows and Thousand Waves still work")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THOUSAND_ARROWS; }
    PARAMETRIZE { move = MOVE_THOUSAND_WAVES; }
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: Normal and Fighting contact moves are one accuracy stage down")
{
    PASSES_RANDOMLY(3, 4, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_TACKLE) == 100);
        ASSUME(MoveMakesContact(MOVE_TACKLE));
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: Flying types and Levitate are one evasion stage up")
{
    enum Species species;
    enum Ability ability;
    PARAMETRIZE { species = SPECIES_PIDGEY; ability = ABILITY_KEEN_EYE; }
    PARAMETRIZE { species = SPECIES_BRONZOR; ability = ABILITY_LEVITATE; }
    PASSES_RANDOMLY(3, 4, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_EMBER) == 100);
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, player);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: Vacuum Wave has 1.5x power", s16 damage)
{
    u32 environment;
    PARAMETRIZE { environment = BATTLE_ENVIRONMENT_PLAIN; }
    PARAMETRIZE { environment = BATTLE_ENVIRONMENT_SPACE; }
    GIVEN {
        Environment(environment);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_VACUUM_WAVE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: Ice and Rock moves have 1.1x power", s16 damage)
{
    u32 environment;
    enum Move move;
    PARAMETRIZE { environment = BATTLE_ENVIRONMENT_PLAIN; move = MOVE_ICE_SHARD; }
    PARAMETRIZE { environment = BATTLE_ENVIRONMENT_SPACE; move = MOVE_ICE_SHARD; }
    PARAMETRIZE { environment = BATTLE_ENVIRONMENT_PLAIN; move = MOVE_ROCK_THROW; }
    PARAMETRIZE { environment = BATTLE_ENVIRONMENT_SPACE; move = MOVE_ROCK_THROW; }
    GIVEN {
        ASSUME(!MoveMakesContact(MOVE_ICE_SHARD));
        ASSUME(!MoveMakesContact(MOVE_ROCK_THROW));
        Environment(environment);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.1), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.1), results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: Water moves are Ice moves (the sun doesn't weaken them, the Ice boost applies)", s16 damage)
{
    u32 environment;
    PARAMETRIZE { environment = BATTLE_ENVIRONMENT_PLAIN; }
    PARAMETRIZE { environment = BATTLE_ENVIRONMENT_SPACE; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_WATER_GUN) == TYPE_WATER);
        Environment(environment);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.1), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: a Water move hits a Dragon type super effectively")
{
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_DRATINI);
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_GUN, player);
        MESSAGE("It's super effective!");
    }
}

SINGLE_BATTLE_TEST("Space Terrain: Psychic types are 5% faster")
{
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(SPECIES_ABRA) { Speed(100); }
        OPPONENT(SPECIES_RATTATA) { Speed(104); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: other weather and terrain Abilities don't replace it or the sun")
{
    enum Species species;
    enum Ability ability;
    PARAMETRIZE { species = SPECIES_PELIPPER; ability = ABILITY_DRIZZLE; }
    PARAMETRIZE { species = SPECIES_TAPU_KOKO; ability = ABILITY_ELECTRIC_SURGE; }
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(species) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } THEN {
        EXPECT_EQ(gBattleWeather, B_WEATHER_SUN_NORMAL);
        EXPECT(gFieldTimers.terrain == B_TERRAIN_NONE);
    }
}

SINGLE_BATTLE_TEST("Space Terrain: only Delta Stream replaces the sun, which comes back when the winds end")
{
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_SPACE);
        PLAYER(SPECIES_RAYQUAZA_MEGA) { Ability(ABILITY_DELTA_STREAM); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PELIPPER) { Ability(ABILITY_DRIZZLE); }
    } WHEN {
        TURN { }
        TURN { SWITCH(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DELTA_STREAM);
        MESSAGE("Mysterious strong winds are protecting Flying-type Pokémon!");
        SWITCH_OUT_MESSAGE("Rayquaza");
        MESSAGE("The mysterious strong winds have dissipated!");
        MESSAGE("The harsh sunlight of space is back!");
    } THEN {
        EXPECT_EQ(gBattleWeather, B_WEATHER_SUN_NORMAL);
        EXPECT(gFieldStatuses & STATUS_FIELD_JADE_SPACE);
    }
}

// A move animation's background blend (Dragon Pulse darkening the screen, a flash) covers the battle background's
// palettes 1-3, as in vanilla, and the space backdrop's fourth as well. The space change had made every other battle
// blend palette 2 only, so the player's platform (palette 3) stayed bright (user's playtest, 2026-12-27).
TEST("A move animation's background blend covers palettes 1-3, and 4 in space (G10-k)")
{
    u32 env = gBattleEnvironment;

    gMain.inBattle = TRUE; // not a contest
    gBattleEnvironment = BATTLE_ENVIRONMENT_GRASS;
    EXPECT_EQ(GetBattlePalettesMask(TRUE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE), 0xE);
    gBattleEnvironment = BATTLE_ENVIRONMENT_SPACE;
    EXPECT_EQ(GetBattlePalettesMask(TRUE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE), 0x1E);
    gBattleEnvironment = env;
    gMain.inBattle = FALSE;
}

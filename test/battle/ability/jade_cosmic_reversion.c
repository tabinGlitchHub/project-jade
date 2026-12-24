#include "global.h"
#include "test/battle.h"

// Project Jade (G6-f): Theta Deoxys and Cosmic Reversion (KNOWLEDGE.md "Cosmic Reversion").
// A Deoxys holding the Cosmic Rune reverts to Theta Forme on entry, like Kyogre with the Blue Orb, and gets
// Cosmic Reversion. Status move: Defense Forme before it, kept until Deoxys next acts. Damaging move: Attack
// Forme before it, Speed Forme after it. Losing the ability, switching out or fainting: back to Theta Forme.
// End of battle: Normal Forme. Without the rune Deoxys is a plain Normal Forme with Protean.

#define THETA_MESSAGE "Deoxys's Cosmic Reversion! It unleashed its full potential!"

SINGLE_BATTLE_TEST("Cosmic Reversion: Deoxys reverts to Theta Forme only when holding the Cosmic Rune")
{
    enum Item heldItem;
    PARAMETRIZE { heldItem = ITEM_NONE; }
    PARAMETRIZE { heldItem = ITEM_COSMIC_RUNE; }
    PARAMETRIZE { heldItem = ITEM_BLUE_ORB; }
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(heldItem); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        if (heldItem == ITEM_COSMIC_RUNE) {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_PRIMAL_REVERSION, player);
            MESSAGE(THETA_MESSAGE);
        } else {
            NONE_OF {
                ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_PRIMAL_REVERSION, player);
                MESSAGE(THETA_MESSAGE);
            }
        }
    } THEN {
        if (heldItem == ITEM_COSMIC_RUNE) {
            EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_DEFENSE); // Theta, then Celebrate (a status move) shifted it
            EXPECT_EQ(player->ability, ABILITY_COSMIC_REVERSION);
        } else {
            EXPECT_EQ(player->species, SPECIES_DEOXYS_NORMAL);
            EXPECT_EQ(player->ability, ABILITY_PROTEAN);
        }
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: the rune does nothing for other Pokemon")
{
    GIVEN {
        PLAYER(SPECIES_KYOGRE) { Item(ITEM_COSMIC_RUNE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        NONE_OF {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_PRIMAL_REVERSION, player);
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_KYOGRE);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: a Normal Forme Deoxys without the rune never shifts")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LEER); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_NORMAL);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: a damaging move hits with Attack Forme's stats, then Deoxys becomes Speed Forme", s16 damage)
{
    enum Species species;
    enum Ability ability;
    enum Item item;
    PARAMETRIZE { species = SPECIES_DEOXYS_NORMAL; ability = ABILITY_PROTEAN;  item = ITEM_COSMIC_RUNE; }
    PARAMETRIZE { species = SPECIES_DEOXYS_ATTACK; ability = ABILITY_PRESSURE; item = ITEM_NONE; }
    GIVEN {
        PLAYER(species) { Ability(ability); Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        if (item == ITEM_COSMIC_RUNE) {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
        if (item == ITEM_COSMIC_RUNE) {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
    } THEN {
        if (item == ITEM_COSMIC_RUNE)
            EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_SPEED);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: special moves also go through Attack Forme to Speed Forme")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SWIFT); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWIFT, player);
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_SPEED);
    }
}

// The baseline is a standard Deoxys-Defense (same stats as Theta's, no form changes), hit before anything else happens.
SINGLE_BATTLE_TEST("Cosmic Reversion: a status move gives Defense Forme, which takes the foe's hit later that turn", s16 damage)
{
    enum Species species;
    enum Ability ability;
    enum Item item;
    u32 speed;
    PARAMETRIZE { species = SPECIES_DEOXYS_NORMAL;  ability = ABILITY_PROTEAN;  item = ITEM_COSMIC_RUNE; speed = 100; }
    PARAMETRIZE { species = SPECIES_DEOXYS_DEFENSE; ability = ABILITY_PRESSURE; item = ITEM_NONE;        speed = 1; }
    GIVEN {
        PLAYER(species) { Ability(ability); Item(item); Speed(speed); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_LEER); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        if (item == ITEM_COSMIC_RUNE) {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_LEER, player);
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } THEN {
        if (item == ITEM_COSMIC_RUNE)
            EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_DEFENSE);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: Defense Forme stays through more status moves, and each move picks the next forme")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_COSMIC_POWER); }
        TURN { MOVE(player, MOVE_LEER); }
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_LEER); }
    } SCENE {
        // Turn 1: Theta -> Defense
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_COSMIC_POWER, player);
        // Turn 2: already Defense, no change
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LEER, player);
        // Turn 3: Defense -> Attack -> Speed
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        // Turn 4: Speed -> Defense
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LEER, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_DEFENSE);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: no forme change when Deoxys can't move")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); Status1(STATUS1_SLEEP_TURN(3)); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_PRIMAL_REVERSION, player);
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: losing the ability to a move reverts Deoxys to Theta Forme")
{
    enum Move move;
    enum Ability expectedAbility;
    PARAMETRIZE { move = MOVE_GASTRO_ACID;   expectedAbility = ABILITY_COSMIC_REVERSION; } // suppressed, not replaced
    PARAMETRIZE { move = MOVE_WORRY_SEED;    expectedAbility = ABILITY_INSOMNIA; }
    PARAMETRIZE { move = MOVE_SIMPLE_BEAM;   expectedAbility = ABILITY_SIMPLE; }
    PARAMETRIZE { move = MOVE_ENTRAINMENT;   expectedAbility = ABILITY_TELEPATHY; }
    PARAMETRIZE { move = MOVE_SKILL_SWAP;    expectedAbility = ABILITY_TELEPATHY; }
    PARAMETRIZE { move = MOVE_CORE_ENFORCER; expectedAbility = ABILITY_COSMIC_REVERSION; } // suppressed, not replaced
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, move); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION); // -> Speed
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player); // -> Theta
        MESSAGE("Deoxys transformed!");
        // Turn 2: no ability, no change
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA);
        EXPECT_EQ(player->ability, expectedAbility); // the form change doesn't hand the old ability back
        if (move == MOVE_SKILL_SWAP)
            EXPECT_EQ(opponent->ability, ABILITY_COSMIC_REVERSION);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: Mummy taking the ability on contact reverts Deoxys to Theta Forme instead of Speed Forme")
{
    GIVEN {
        ASSUME(MoveMakesContact(MOVE_SCRATCH));
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_MUMMY); } // not Yamask: Scratch can't hit a Ghost
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player); // -> Attack
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(opponent, ABILITY_MUMMY);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player); // -> Theta
        MESSAGE("Deoxys transformed!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA);
        EXPECT_EQ(player->ability, ABILITY_MUMMY);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: Neutralizing Gas switching in reverts Deoxys to Theta Forme at once")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WEEZING) { Ability(ABILITY_NEUTRALIZING_GAS); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_LEER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION); // -> Speed
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        ABILITY_POPUP(opponent, ABILITY_NEUTRALIZING_GAS);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player); // -> Theta, before Deoxys moves
        MESSAGE("Deoxys transformed!");
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LEER, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: Theta reversion still happens under Neutralizing Gas, without any shifting")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); }
        OPPONENT(SPECIES_WEEZING) { Ability(ABILITY_NEUTRALIZING_GAS); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_PRIMAL_REVERSION, player);
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: an Ability Shield keeps the ability and the forme")
{
    GIVEN {
        ASSUME(gItemsInfo[ITEM_ABILITY_SHIELD].holdEffect == HOLD_EFFECT_ABILITY_SHIELD);
        PLAYER(SPECIES_DEOXYS_THETA) { Item(ITEM_ABILITY_SHIELD); Speed(100); } // no room for the rune
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_WORRY_SEED); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION); // -> Speed
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        NONE_OF {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_SPEED);
        EXPECT_EQ(player->ability, ABILITY_COSMIC_REVERSION);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: switching out reverts to Theta Forme, which comes back without a second reversion")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
        TURN { MOVE(player, MOVE_LEER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_PRIMAL_REVERSION, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        NONE_OF {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_PRIMAL_REVERSION, player);
            MESSAGE(THETA_MESSAGE);
        }
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION); // -> Defense
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LEER, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_DEFENSE);
        EXPECT_EQ(player->ability, ABILITY_COSMIC_REVERSION);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: Deoxys is back in Normal Forme after the battle")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_SPEED);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_DEOXYS_NORMAL);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: Knock Off can't remove the Cosmic Rune, whatever forme Deoxys is in")
{
    bool32 shiftFirst;
    PARAMETRIZE { shiftFirst = FALSE; }
    PARAMETRIZE { shiftFirst = TRUE; }
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, shiftFirst ? MOVE_SCRATCH : MOVE_CELEBRATE); MOVE(opponent, MOVE_KNOCK_OFF); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_KNOCK_OFF, opponent);
        NOT MESSAGE("The opposing Wobbuffet knocked off Deoxys's Cosmic Rune!");
    } THEN {
        EXPECT_EQ(player->item, ITEM_COSMIC_RUNE);
        EXPECT_EQ(player->species, shiftFirst ? SPECIES_DEOXYS_THETA_SPEED : SPECIES_DEOXYS_THETA_DEFENSE);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: Trick can't take the Cosmic Rune from Deoxys, whoever uses it")
{
    bool32 deoxysTricks;
    PARAMETRIZE { deoxysTricks = FALSE; }
    PARAMETRIZE { deoxysTricks = TRUE; }
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_SITRUS_BERRY); Speed(1); }
    } WHEN {
        if (deoxysTricks)
            TURN { MOVE(player, MOVE_TRICK); }
        else
            TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_TRICK); }
    } SCENE {
        MESSAGE("But it failed!");
    } THEN {
        EXPECT_EQ(player->item, ITEM_COSMIC_RUNE);
        EXPECT_EQ(opponent->item, ITEM_SITRUS_BERRY);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: a Pokemon transformed into Theta Deoxys doesn't change forme")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_THETA) { Speed(1); Moves(MOVE_LEER, MOVE_QUICK_ATTACK); }
        OPPONENT(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); Speed(1); Moves(MOVE_LEER, MOVE_QUICK_ATTACK); } // same slots as the moves it copies
    } WHEN {
        TURN { MOVE(opponent, MOVE_QUICK_ATTACK); MOVE(player, MOVE_LEER); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_IMPOSTER);
        NONE_OF {
            ABILITY_POPUP(opponent, ABILITY_COSMIC_REVERSION);
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, opponent);
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_QUICK_ATTACK, opponent);
    } THEN {
        EXPECT_EQ(opponent->species, SPECIES_DEOXYS_THETA);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: forme changes keep a type the battle gave Deoxys")
{
    GIVEN {
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1000); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SOAK); MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SOAK, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_SPEED);
        EXPECT_EQ(player->types[0], TYPE_WATER);
        EXPECT_EQ(player->types[1], TYPE_WATER);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: a Deoxys that faints from its own attack doesn't become Speed Forme")
{
    GIVEN {
        ASSUME(GetMoveRecoil(MOVE_DOUBLE_EDGE) > 0);
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); HP(1); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_EDGE); SEND_OUT(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player); // -> Attack
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DOUBLE_EDGE, player);
        MESSAGE("Deoxys fainted!");
        NONE_OF {
            ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_DEOXYS_NORMAL);
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: a multi-hit move stays in Attack Forme for every hit and changes to Speed Forme once")
{
    GIVEN {
        ASSUME(GetMoveStrikeCount(MOVE_DOUBLE_KICK) == 2);
        PLAYER(SPECIES_DEOXYS_NORMAL) { Item(ITEM_COSMIC_RUNE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_KICK); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player); // -> Attack
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DOUBLE_KICK, player);
        HP_BAR(opponent);
        NONE_OF {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player);
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DOUBLE_KICK, player);
        HP_BAR(opponent);
        ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player); // -> Speed
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DEOXYS_THETA_SPEED);
    }
}

TEST("Cosmic Reversion: Theta's shifted formes have the standard formes' stats and types, with Theta's own pictures")
{
    u32 i;
    static const u16 pairs[][2] = {
        {SPECIES_DEOXYS_THETA_ATTACK,  SPECIES_DEOXYS_ATTACK},
        {SPECIES_DEOXYS_THETA_DEFENSE, SPECIES_DEOXYS_DEFENSE},
        {SPECIES_DEOXYS_THETA_SPEED,   SPECIES_DEOXYS_SPEED},
    };
    for (i = 0; i < ARRAY_COUNT(pairs); i++)
    {
        const struct SpeciesInfo *theta = &gSpeciesInfo[pairs[i][0]], *std = &gSpeciesInfo[pairs[i][1]];
        EXPECT_EQ(theta->baseHP, std->baseHP);
        EXPECT_EQ(theta->baseAttack, std->baseAttack);
        EXPECT_EQ(theta->baseDefense, std->baseDefense);
        EXPECT_EQ(theta->baseSpeed, std->baseSpeed);
        EXPECT_EQ(theta->baseSpAttack, std->baseSpAttack);
        EXPECT_EQ(theta->baseSpDefense, std->baseSpDefense);
        EXPECT_EQ(theta->types[0], std->types[0]);
        EXPECT_EQ(theta->types[1], std->types[1]);
        EXPECT_EQ(theta->abilities[0], ABILITY_COSMIC_REVERSION);
        EXPECT_EQ(GetBaseSpecies(pairs[i][0]), SPECIES_DEOXYS);
    #if !P_GBA_STYLE_SPECIES_GFX
        EXPECT_NE(theta->frontPic, std->frontPic);
        EXPECT_NE(theta->backPic, std->backPic);
        EXPECT_NE(theta->palette, std->palette);
        EXPECT_NE(theta->shinyPalette, std->shinyPalette);
    #endif
    #if !P_GBA_STYLE_SPECIES_ICONS
        EXPECT_NE(theta->iconSprite, std->iconSprite);
    #endif
    }
}

SINGLE_BATTLE_TEST("Cosmic Reversion: the standard Attack, Defense and Speed Formes keep Pressure and never change forme")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_DEOXYS_ATTACK; }
    PARAMETRIZE { species = SPECIES_DEOXYS_DEFENSE; }
    PARAMETRIZE { species = SPECIES_DEOXYS_SPEED; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        NONE_OF { ABILITY_POPUP(player, ABILITY_COSMIC_REVERSION); ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE, player); }
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_PRESSURE);
        EXPECT_EQ(player->species, species);
    }
}

#include "global.h"
#include "difficulty.h"
#include "event_data.h"
#include "jade_rogue.h"
#include "test/battle.h"

// Project Jade, goal 5b: the Nuzlocke messages in battle. The release after the battle and the catch rules
// are tested in test/jade_nuzlocke.c. These are wild battles: SINGLE_BATTLE_TEST runs as a recorded link
// battle, where faints never kill (N-1).

WILD_BATTLE_TEST("Nuzlocke: the player's Pokémon that faints is dead, and the message says where its item goes")
{
    u32 item = ITEM_NONE;
    bool32 radical = FALSE;

    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_LEFTOVERS; }
    PARAMETRIZE { item = ITEM_LEFTOVERS; radical = TRUE; }
    GIVEN {
        FlagSet(FLAG_JADE_NUZLOCKE);
        SetCurrentDifficultyLevel(radical ? DIFFICULTY_RADICAL : DIFFICULTY_NORMAL);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet fainted!");
        if (item == ITEM_NONE)
            MESSAGE("Wobbuffet is dead. It will be released after the battle.");
        else if (!radical)
            MESSAGE("Wobbuffet is dead. It will be released after the battle, and its Leftovers will go back to the BAG.");
        else
            MESSAGE("Wobbuffet is dead. It will be released after the battle, and its Leftovers is lost with it.");
    } FINALLY {
        SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    }
}

WILD_BATTLE_TEST("Nuzlocke: without Nuzlocke a faint is just a faint")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Wobbuffet fainted!");
        NONE_OF { MESSAGE("Wobbuffet is dead. It will be released after the battle."); }
    }
}

WILD_BATTLE_TEST("Nuzlocke: the opponent's fainted Pokémon isn't 'dead'")
{
    GIVEN {
        FlagSet(FLAG_JADE_NUZLOCKE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("The wild Wobbuffet fainted!");
        NONE_OF { MESSAGE("The wild Wobbuffet is dead. It will be released after the battle."); }
    }
}

WILD_BATTLE_TEST("Nuzlocke: the Pokémon lent for a battle (Zorua at the Magma Hideout) faints without dying (G10-h)")
{
    PARAMETRIZE { } // for FINALLY, which clears the mark
    GIVEN {
        FlagSet(FLAG_JADE_NUZLOCKE);
        // The lent Pokémon (no Illusion here, so the messages name it). Test Pokémon get their personality from
        // their nature and gender, so the opponent's (Hardy) can't match it.
        PLAYER(SPECIES_RATTATA) { HP(1); Nature(NATURE_ADAMANT); }
        OPPONENT(SPECIES_WOBBUFFET);
        JadeRogue_SetPartnerMon(&PLAYER_PARTY[0]);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Rattata fainted!");
        NONE_OF { MESSAGE("Rattata is dead. It will be released after the battle."); }
    } FINALLY {
        JadeRogue_SetPartnerMon(NULL);
    }
}

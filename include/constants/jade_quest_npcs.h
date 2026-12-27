#ifndef GUARD_CONSTANTS_JADE_QUEST_NPCS_H
#define GUARD_CONSTANTS_JADE_QUEST_NPCS_H

// Project Jade (G19-i): the people behind the user's own quests (src/jade_quest_npcs.c).

// JadeKarp_CheckShown: what the Dewford fisherman makes of the Pokémon he is shown.
#define KARP_NOT_KARP       0
#define KARP_SMALLER        1 // S or M
#define KARP_SAME           2 // L, as big as his
#define KARP_BIGGER         3 // XL
#define KARP_SHINY_BIGGER   4 // XL and shiny: he offers his shiny Feebas

// JadeDaycare_HotDeliveryState: the Route 117 Day-Care man and A Hot Delivery.
#define HOT_DELIVERY_NOT_YET    0 // fewer than 4 badges, nothing ever left at the Day-Care, or under 200 steps since
#define HOT_DELIVERY_REQUEST    1 // he wants a Pokémon with Magma Armor or Flame Body
#define HOT_DELIVERY_SERVICE    2 // done: the Incubator is the player's, and he keeps eggs warm

#define HOT_DELIVERY_STEPS      200
#define JADE_INCUBATOR_SLOTS    4 // eggs he keeps warm (struct JadeIncubator, at the end of PokemonStorage)
#define INCUBATOR_FEE           1000

// JadeDaycare_CheckWarmMon
#define WARM_MON_NO         0
#define WARM_MON_YES        1
#define WARM_MON_EGG        2
#define WARM_MON_LAST       3 // the party's only Pokémon that can battle

// JadeDaycare_TakeUnhatched
#define RETURN_EGG_NONE     0
#define RETURN_EGG_NO_ROOM  1
#define RETURN_EGG_NO_MONEY 2
#define RETURN_EGG_DONE     3

// JadeDaycare_LeaveEgg
#define LEAVE_EGG_NOT_EGG   0
#define LEAVE_EGG_DONE      1
#define LEAVE_EGG_FULL      2

// The Mega Stone givers (G19-j). JadeMega_GiverState and JadeMega_NextGift read the giver from VAR_0x8009.
#define JADE_MEGA_GIVER_TRAVELLER   0 // the traveller in the League's lobby: the Kanto and Johto starters
#define JADE_MEGA_GIVER_BIRCH       1 // Prof. Birch: the Hoenn starters
#define JADE_MEGA_GIVER_STEVEN      2 // Steven in Meteor Falls: steel and rock Pokémon
#define JADE_MEGA_GIVER_ELDER       3 // the dragon elder in Meteor Falls: dragons
#define JADE_MEGA_GIVER_COZMO       4 // Prof. Cozmo in Fallarbor: Clefable
#define JADE_MEGA_GIVER_MR_STONE    5 // Mr. Stone at Devon: Latias, Latios and Mewtwo
#define JADE_MEGA_GIVER_COUNT       6

// JadeMega_GiverState
#define JADE_MEGA_NO_RING   0 // the player has no Mega Ring yet
#define JADE_MEGA_FIRST     1 // the ring, and the giver hasn't explained yet
#define JADE_MEGA_WAITING   2 // explained; nothing in the party he can give a stone for
#define JADE_MEGA_GIFT      3 // a Pokémon in the party gets a stone from him
#define JADE_MEGA_ALL_GIVEN 4 // every stone he has is the player's

#endif // GUARD_CONSTANTS_JADE_QUEST_NPCS_H

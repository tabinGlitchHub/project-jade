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

#endif // GUARD_CONSTANTS_JADE_QUEST_NPCS_H

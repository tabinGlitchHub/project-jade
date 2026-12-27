#ifndef GUARD_CONSTANTS_JADE_SIZE_H
#define GUARD_CONSTANTS_JADE_SIZE_H

// Project Jade, goal 23: Pokémon sizes (src/jade_size.c, flow 99). MON_DATA_JADE_SIZE holds one of these;
// 0 is M, so a Pokémon from a save made before sizes existed is Medium.
#define JADE_SIZE_M     0
#define JADE_SIZE_S     1
#define JADE_SIZE_L     2
#define JADE_SIZE_XL    3
#define JADE_SIZE_COUNT 4

// Odds of each size for a new Pokémon, out of 100 (G23-b).
#define JADE_SIZE_ODDS_S  15
#define JADE_SIZE_ODDS_M  55
#define JADE_SIZE_ODDS_L  20
#define JADE_SIZE_ODDS_XL 10

// A legendary or mythical with at least this base stat total is always drawn L (G23-c), except Theta Deoxys.
#define JADE_SIZE_LOCK_BST 600

#endif // GUARD_CONSTANTS_JADE_SIZE_H

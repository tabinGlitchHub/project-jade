#ifndef GUARD_CONSTANTS_JADE_CHAMPION_H
#define GUARD_CONSTANTS_JADE_CHAMPION_H

// Project Jade (goal 11): the champion system. See src/jade_champion.c and jade/docs/KNOWLEDGE.md.

// Champion candidates, the values of VAR_JADE_CHAMPION.
#define JADE_CHAMP_NONE     0
#define JADE_CHAMP_WALLACE  1   // first-time champion (FTC)
#define JADE_CHAMP_LISIA    2   // FTC
#define JADE_CHAMP_SCOTT    3   // FTC
#define JADE_CHAMP_VITO     4   // FTC
#define JADE_CHAMP_WALLY    5   // FTC
#define JADE_CHAMP_RED      6   // match call only (MC)
#define JADE_CHAMP_LEAF     7   // MC
#define JADE_CHAMP_BLUE     8   // MC
#define JADE_CHAMP_STEVEN   9   // MC
#define JADE_CHAMP_SIDNEY   10  // Elite Four: a rare challenger, or promoted after beating the player
#define JADE_CHAMP_PHOEBE   11
#define JADE_CHAMP_GLACIA   12
#define JADE_CHAMP_DRAKE    13
// Added later, after the Elite Four so the ids saved in VAR_JADE_CHAMPION keep their meaning.
#define JADE_CHAMP_DRAKE_ORANGE 14  // MC (G20-b): Drake of the Orange Islands
#define JADE_CHAMP_COUNT    15

#define JADE_CHAMP_FIRST_E4 JADE_CHAMP_SIDNEY
#define JADE_CHAMP_LAST_E4  JADE_CHAMP_DRAKE
#define JADE_CHAMP_LAST_FTC JADE_CHAMP_WALLY
#define JADE_CHAMP_LAST_MC  JADE_CHAMP_STEVEN   // the MC ids in one run; later ones are listed in sChallengers

// Elite Four rooms, the 4-bit slots of VAR_JADE_E4_LINEUP (room n uses bits 4n..4n+3).
#define JADE_E4_ROOM_SIDNEY 0
#define JADE_E4_ROOM_PHOEBE 1
#define JADE_E4_ROOM_GLACIA 2
#define JADE_E4_ROOM_DRAKE  3
#define JADE_E4_ROOM_COUNT  4

// Who stands in a room: 0 = its own Elite Four member, 1-8 = a gym leader filling in.
#define JADE_E4_ORIGINAL    0
#define JADE_E4_ROXANNE     1
#define JADE_E4_BRAWLY      2
#define JADE_E4_WATTSON     3
#define JADE_E4_FLANNERY    4
#define JADE_E4_NORMAN      5
#define JADE_E4_WINONA      6
#define JADE_E4_TATE_LIZA   7
#define JADE_E4_JUAN        8
#define JADE_E4_LEADER_COUNT 8

// The League's calls (decided with the user, ROADMAP goal 11).
#define JADE_LEAGUE_CALL_STEPS    500   // a roll every 500 steps while champion with no challenger waiting
#define JADE_LEAGUE_CALL_CHANCE   10    // percent per roll
#define JADE_LEAGUE_ABSENCE_STEPS 1000  // steps after a call before the title is lost for absence
#define JADE_CHALLENGER_E4_CHANCE 15    // percent: the challenger is an Elite Four member instead

// Perks while champion.
#define JADE_CHAMP_EXP_PERCENT    115
#define JADE_CHAMP_CATCH_PERCENT  110

#endif // GUARD_CONSTANTS_JADE_CHAMPION_H

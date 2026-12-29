#ifndef GUARD_CONSTANTS_JADE_THETA_H
#define GUARD_CONSTANTS_JADE_THETA_H

// Project Jade (G10-k): the post-game Theta chapter (jade/docs/design/THETA_CHAPTER.md, flow 97).
// VAR_JADE_THETA holds the stage; VAR_JADE_THETA_STEPS counts steps toward the next call.
#define JADE_THETA_NONE             0  // before the Hall of Fame; then counting steps toward Prof. Cozmo's call
#define JADE_THETA_CALLED           1  // Cozmo called: go to Meteor Falls (quest 1)
#define JADE_THETA_FETCH            2  // Cozmo asked for the last sample: the Shelgon's den is armed
#define JADE_THETA_DEN_CLEAR        3  // the Shelgon was defeated or caught: the sample can be picked up
#define JADE_THETA_DELIVER          4  // the player holds the sample; Cozmo sent them to the Space Center (quest 2)
#define JADE_THETA_ANALYSING        5  // the Director has the sample: counting steps toward the Space Center's call
#define JADE_THETA_URGENT           6  // the Space Center called: the briefing waits on 2F
#define JADE_THETA_TO_PILLAR        7  // briefed, Space Suit in hand: Zinnia waits on Sky Pillar's summit (quest 3)
#define JADE_THETA_PROVEN           8  // Zinnia beaten, Mega Ring given: the ride, the meteor run and space; a loss
                                       // in space goes back to the start of the space scene
#define JADE_THETA_DONE             9  // home, Master Ball given: the summit is empty
#define JADE_THETA_ROAR            10  // "A distant roar..." shown: Rayquaza waits on the summit (quest 4)
#define JADE_THETA_RAYQUAZA_DONE   11  // Rayquaza caught

// The two step-counted calls (user, 2026-12-24).
#define JADE_THETA_COZMO_CALL_STEPS         300 // after becoming champion (the Hall of Fame)
#define JADE_THETA_SPACE_CENTER_CALL_STEPS  500 // after the Director takes the sample

// Quest 1: the Shelgon in Meteor Falls B1F 2R's den (Normal and Easy; Hard and Radical add 10% and 20%).
#define JADE_THETA_SHELGON_LEVEL             55
#define JADE_THETA_RAYQUAZA_LEVEL            70 // the lent Rayquaza (user, 2026-12-24)
#define JADE_THETA_DEOXYS_LEVEL              70 // Theta-Deoxys on Normal and Easy (user, O8); Hard and Radical: O17
#define JADE_THETA_DEOXYS_LEVEL_HARD         77
#define JADE_THETA_DEOXYS_LEVEL_RADICAL      84

// Quest 4 (T9): outside a Nuzlocke run a defeated Kyogre, Groudon or the later Rayquaza comes back 500 steps after
// the defeat, to be caught (user, 2026-12-24); so do Regigigas, Regieleki, Regidrago and Lugia (G19-k). VAR_JADE_LEGEND_RETURN:
// bits 0-6 the legends waiting to return, the rest the steps since the last defeat (one count for all of them).
#define JADE_LEGEND_KYOGRE                  (1 << 0)
#define JADE_LEGEND_GROUDON                 (1 << 1)
#define JADE_LEGEND_RAYQUAZA                (1 << 2)
#define JADE_LEGEND_REGIGIGAS               (1 << 3)
#define JADE_LEGEND_REGIELEKI               (1 << 4)
#define JADE_LEGEND_REGIDRAGO               (1 << 5)
#define JADE_LEGEND_LUGIA                   (1 << 6)
#define JADE_LEGEND_PENDING_MASK            (JADE_LEGEND_KYOGRE | JADE_LEGEND_GROUDON | JADE_LEGEND_RAYQUAZA | JADE_LEGEND_REGIGIGAS \
                                             | JADE_LEGEND_REGIELEKI | JADE_LEGEND_REGIDRAGO | JADE_LEGEND_LUGIA)
#define JADE_LEGEND_STEP_SHIFT              7 // 9 bits of steps: up to 511
#define JADE_LEGEND_RETURN_STEPS            500

#endif // GUARD_CONSTANTS_JADE_THETA_H

#ifndef GUARD_CONSTANTS_JADE_WEATHER_TAIL_H
#define GUARD_CONSTANTS_JADE_WEATHER_TAIL_H

// Project Jade (G25-j): The Weather Tail (QUEST_WEATHER_TAIL), Treecko Village's story. VAR_JADE_WEATHER_TAIL:
#define JADE_TAIL_NONE        0 // the village is calm, or its trouble waits for the player (once the Weather Institute is free)
#define JADE_TAIL_WRONG       1 // the wrong forecast was seen; the elder waits in his house
#define JADE_TAIL_SEARCH      2 // the three signs are known: the snowy clearing and the sunny pool, in either order
#define JADE_TAIL_WEST_DONE   3
#define JADE_TAIL_POOL_DONE   4
#define JADE_TAIL_BOTH_DONE   5 // fog in the lower clearing
#define JADE_TAIL_LAKE        6 // the Castform is at the forest lake
#define JADE_TAIL_CALMED      7 // back to the village
#define JADE_TAIL_FIRST_DROP  8 // quest done; the grandchild waits on the elder's deck
#define JADE_TAIL_JOINED      9 // the grandchild came along

// What a tail shows, and what a forecast can be (3 bits in the save).
#define JADE_SKY_NONE     0
#define JADE_SKY_CLEAR    1
#define JADE_SKY_SUN      2
#define JADE_SKY_RAIN     3
#define JADE_SKY_STORM    4
#define JADE_SKY_SNOW     5
#define JADE_SKY_FOG      6
#define JADE_SKY_CLOUDS   7
#define JADE_SKY_COUNT    8

#endif // GUARD_CONSTANTS_JADE_WEATHER_TAIL_H

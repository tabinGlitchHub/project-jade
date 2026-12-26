#ifndef GUARD_CONSTANTS_JADE_HOLIDAY_H
#define GUARD_CONSTANTS_JADE_HOLIDAY_H

// Project Jade (G22-e): holiday gifts from the Pokémon Center nurse. Each id is a byte in SaveBlock3's jadeHolidayYear,
// so add new ones at the end and never reorder them.
#define JADE_HOLIDAY_NEW_YEAR       0
#define JADE_HOLIDAY_VALENTINE      1
#define JADE_HOLIDAY_POKEMON_DAY    2
#define JADE_HOLIDAY_WOMENS_DAY     3
#define JADE_HOLIDAY_LABOUR_DAY     4
#define JADE_HOLIDAY_FRIENDSHIP_DAY 5
#define JADE_HOLIDAY_HALLOWEEN      6
#define JADE_HOLIDAY_CHRISTMAS      7
#define JADE_HOLIDAY_LUNAR_NEW_YEAR 8
#define JADE_HOLIDAY_HOLI           9
#define JADE_HOLIDAY_EID_AL_FITR    10
#define JADE_HOLIDAY_EASTER         11
#define JADE_HOLIDAY_EID_AL_ADHA    12
#define JADE_HOLIDAY_MID_AUTUMN     13
#define JADE_HOLIDAY_DIWALI         14
#define JADE_HOLIDAY_COUNT          15

#define JADE_HOLIDAY_SLOTS          20 // bytes in the save: room for five more

#endif // GUARD_CONSTANTS_JADE_HOLIDAY_H

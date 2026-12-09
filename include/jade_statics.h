#ifndef GUARD_JADE_STATICS_H
#define GUARD_JADE_STATICS_H

// Project Jade (decision G3-h): the user's placed static encounters and gifts are generated from
// jade/input/placements.json by `py jade/tools/jade.py placements apply` (data/scripts/jade_statics.inc).
//
// A gift can have an ability its species never has (the Mauville City Porygon's Adaptability). It is stored as
// ability slot 3, which Pokémon data can hold (2 bits) but the game never uses (slots 0-2). GetAbilityBySpecies
// turns slot 3 into the species line's special ability (src/data/jade_special_abilities.h, generated), so battles,
// the summary screen and field effects all see it, and evolution keeps it. Species without one fall back to
// their hidden ability.
#define JADE_SPECIAL_ABILITY_NUM 3

struct JadeSpecialAbility
{
    enum Species species;
    enum Ability ability;
};

enum Ability JadeGetSpecialAbility(enum Species species);

#endif // GUARD_JADE_STATICS_H

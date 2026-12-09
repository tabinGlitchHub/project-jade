#include "global.h"
#include "jade_statics.h"
#include "constants/abilities.h"
#include "constants/species.h"

// Project Jade (G3-h): see include/jade_statics.h.
#include "data/jade_special_abilities.h"

enum Ability JadeGetSpecialAbility(enum Species species)
{
    for (u32 i = 0; sJadeSpecialAbilities[i].species != SPECIES_NONE; i++)
    {
        if (sJadeSpecialAbilities[i].species == species)
            return sJadeSpecialAbilities[i].ability;
    }
    return ABILITY_NONE;
}

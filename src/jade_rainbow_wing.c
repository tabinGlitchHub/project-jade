#include "global.h"
#include "jade_rainbow_wing.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "constants/species.h"

// Project Jade (G19-t, flow 85): The Rainbow Wing (QUEST_HO_OH). The Pokéfan only comes to Lavaridge once the three
// beasts are caught (the quest's unlock, JQCHECK_THREE_BEASTS). Scenes: data/scripts/jade_rainbow_wing.inc.

static const u16 sBeasts[] = {SPECIES_ENTEI, SPECIES_RAIKOU, SPECIES_SUICUNE};

bool8 JadeRainbowWing_HasCaughtBeasts(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sBeasts); i++)
    {
        if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(sBeasts[i]), FLAG_GET_CAUGHT))
            return FALSE;
    }
    return TRUE;
}

// The grave scene starts in silence: the warp from Mt. Pyre's summit to 2F would start 2F's music, so the summit's
// scene stops the map music on the next map load, and the grave scene lets it play again at its end.
void JadeRainbowWing_SilenceNextMap(void)
{
    gDisableMapMusicChangeOnMapLoad = MUSIC_DISABLE_STOP;
}

void JadeRainbowWing_MusicBack(void)
{
    gDisableMapMusicChangeOnMapLoad = MUSIC_DISABLE_OFF;
}

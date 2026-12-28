#include "global.h"
#include "jade_atlas_lair.h"
#include "jade_run_settings.h"
#include "pokedex.h"
#include "pokemon.h"
#include "constants/pokedex.h"
#include "constants/species.h"

// Project Jade (G25-l, flow 60): when the rock of the Pacifidlog-Lilycove Rock gives way, and when the braille wall in the cave behind it
// becomes a door. Scripts: data/maps/PacifidlogLilycoveRock/scripts.inc and data/maps/AtlasLair/scripts.inc.

static const u16 sRegis[] = {SPECIES_REGIROCK, SPECIES_REGICE, SPECIES_REGISTEEL};

bool8 JadeAtlasLair_HasCaughtRegis(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sRegis); i++)
    {
        if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(sRegis[i]), FLAG_GET_CAUGHT))
            return FALSE;
    }
    return TRUE;
}

// The three Regis able to battle, and three fainted Pokemon. In a Nuzlocke run the fallen are gone: their three slots are empty.
bool32 JadeAtlasLair_IsPartyWhatTheWallAsks(struct Pokemon *party, bool32 nuzlocke)
{
    u32 regis = 0;

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        u32 i, species = GetMonData(&party[slot], MON_DATA_SPECIES_OR_EGG);

        if (species == SPECIES_NONE)
        {
            if (nuzlocke)
                continue;
            return FALSE;
        }
        if (species != SPECIES_EGG && GetMonData(&party[slot], MON_DATA_HP) == 0)
        {
            if (nuzlocke)
                return FALSE;
            continue;
        }
        for (i = 0; i < ARRAY_COUNT(sRegis); i++)
        {
            if (species == sRegis[i] && !(regis & (1u << i)))
                break;
        }
        if (i == ARRAY_COUNT(sRegis))
            return FALSE;
        regis |= 1u << i;
    }
    return regis == (1u << ARRAY_COUNT(sRegis)) - 1;
}

bool8 JadeAtlasLair_IsPartyRight(void)
{
    return JadeAtlasLair_IsPartyWhatTheWallAsks(gParties[B_TRAINER_PLAYER], JadeRun_IsNuzlocke());
}

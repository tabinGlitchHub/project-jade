#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_atlas_lair.h"
#include "pokedex.h"
#include "pokemon.h"
#include "constants/pokedex.h"
#include "constants/species.h"

// Project Jade (G25-l): the cave on the Pacifidlog-Lilycove Rock: when it opens, and which party the braille wall wants.

static void SetParty(const u16 *species, u32 faintedSlots)
{
    u32 hp = 0;

    ZeroPlayerPartyMons();
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (species[i] == SPECIES_NONE)
            continue;
        CreateMon(&gParties[B_TRAINER_PLAYER][i], species[i], 40, 0, OTID_STRUCT_PLAYER_ID);
        CalculateMonStats(&gParties[B_TRAINER_PLAYER][i]);
        if (faintedSlots & (1 << i))
            SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HP, &hp);
    }
}

TEST("Atlas' Lair: the wall wants the three Regis and three fainted Pokemon, or the Regis alone in a Nuzlocke run")
{
    u16 species[PARTY_SIZE] = {SPECIES_REGIROCK, SPECIES_REGICE, SPECIES_REGISTEEL, SPECIES_WOBBUFFET, SPECIES_ZIGZAGOON, SPECIES_WINGULL};
    u32 fainted, normal, nuzlocke;

    PARAMETRIZE { fainted = 0b111000; normal = TRUE; nuzlocke = FALSE; }
    PARAMETRIZE { fainted = 0b011000; normal = FALSE; nuzlocke = FALSE; } // one of the three can still battle
    PARAMETRIZE { fainted = 0b111001; normal = FALSE; nuzlocke = FALSE; } // Regirock has fainted too
    PARAMETRIZE { fainted = 0b110001; species[3] = SPECIES_REGIROCK; species[0] = SPECIES_WOBBUFFET; normal = TRUE; nuzlocke = FALSE; } // any order
    PARAMETRIZE { fainted = 0b111000; species[2] = SPECIES_REGICE; normal = FALSE; nuzlocke = FALSE; } // the same one twice
    PARAMETRIZE { fainted = 0b011000; species[5] = SPECIES_NONE; normal = FALSE; nuzlocke = FALSE; } // only two have fallen
    PARAMETRIZE { fainted = 0; species[3] = species[4] = species[5] = SPECIES_NONE; normal = FALSE; nuzlocke = TRUE; }
    PARAMETRIZE { fainted = 0b000010; species[3] = species[4] = species[5] = SPECIES_NONE; normal = FALSE; nuzlocke = FALSE; }
    PARAMETRIZE { fainted = 0; species[2] = species[3] = species[4] = species[5] = SPECIES_NONE; normal = FALSE; nuzlocke = FALSE; }

    SetParty(species, fainted);
    EXPECT_EQ(JadeAtlasLair_IsPartyWhatTheWallAsks(gParties[B_TRAINER_PLAYER], FALSE), normal);
    EXPECT_EQ(JadeAtlasLair_IsPartyWhatTheWallAsks(gParties[B_TRAINER_PLAYER], TRUE), nuzlocke);
}

TEST("Atlas' Lair: an Egg is not one of the fallen")
{
    u16 species[PARTY_SIZE] = {SPECIES_REGIROCK, SPECIES_REGICE, SPECIES_REGISTEEL, SPECIES_WOBBUFFET, SPECIES_ZIGZAGOON, SPECIES_WINGULL};
    bool32 isEgg = TRUE;

    SetParty(species, 0b111000);
    SetMonData(&gParties[B_TRAINER_PLAYER][5], MON_DATA_IS_EGG, &isEgg);
    EXPECT(!JadeAtlasLair_IsPartyWhatTheWallAsks(gParties[B_TRAINER_PLAYER], FALSE));
}

TEST("Atlas' Lair: the rock gives way once all three Regis are caught")
{
    EXPECT(!JadeAtlasLair_HasCaughtRegis());
    GetSetPokedexFlag(NATIONAL_DEX_REGIROCK, FLAG_SET_CAUGHT);
    GetSetPokedexFlag(NATIONAL_DEX_REGICE, FLAG_SET_CAUGHT);
    EXPECT(!JadeAtlasLair_HasCaughtRegis());
    GetSetPokedexFlag(NATIONAL_DEX_REGISTEEL, FLAG_SET_CAUGHT);
    EXPECT(JadeAtlasLair_HasCaughtRegis());
}

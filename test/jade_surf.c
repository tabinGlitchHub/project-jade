#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_surf.h"
#include "pokemon.h"

// Project Jade, goal 16 (G18-a): the Surf mounts (src/jade_surf.c, flows/90-surf-mounts.md).

static bool32 CanBeAMount(enum Species species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    // The test build switches every species on, but this game has Gen 1-3 (and their regional forms) and a few later relatives
    // (Mantyke...), so only National Dex 1-386 is checked here; jade/tools/surf_mounts.py makes the table from the real pool.
    // A battle form can't be in the party outside a battle.
    // The other forms (Pikachu's costumes, Unown's letters...) are not in the pool either: the base species and the regional forms.
    if ((species > SPECIES_CHIMECHO && !info->isAlolanForm && !info->isGalarianForm && !info->isHisuianForm && !info->isPaldeanForm)
     || info->natDexNum > 386 || info->overworldPalette == NULL || info->isMegaEvolution || info->isPrimalReversion || info->isUltraBurst
     || info->isGigantamax || info->isTeraForm || info->isTotem)
        return FALSE;
    return CanLearnTeachableMove(species, MOVE_SURF);
}

TEST("Surf mounts: every Pokémon that can learn Surf has a mount sprite (G18-a)")
{
    enum Species species = SPECIES_NONE;

    for (u32 i = SPECIES_NONE + 1; i < NUM_SPECIES; i++)
    {
        if (CanBeAMount(i))
            PARAMETRIZE_LABEL("%S", GetSpeciesName(i)) { species = i; }
    }
    EXPECT(JadeSurf_Find(species) != NULL);
}

TEST("Surf mounts: the later relatives that are in this game have one too (G18-a)")
{
    EXPECT(JadeSurf_Find(SPECIES_MANTYKE) != NULL);
    EXPECT(JadeSurf_Find(SPECIES_LICKILICKY) != NULL);
    EXPECT(JadeSurf_Find(SPECIES_PIPLUP) == NULL);   // Gen 4, not in this game
}

TEST("Surf mounts: the Pokémon that used Surf is remembered with its shininess (G18-a)")
{
    enum Species species;
    bool32 shiny;

    VarSet(VAR_JADE_SURF_MON, SPECIES_LAPRAS);
    EXPECT(JadeSurf_GetCurrent(&species, &shiny) != NULL);
    EXPECT_EQ(species, SPECIES_LAPRAS);
    EXPECT(!shiny);

    VarSet(VAR_JADE_SURF_MON, SPECIES_LAPRAS | 0x8000);
    EXPECT(JadeSurf_GetCurrent(&species, &shiny) != NULL);
    EXPECT_EQ(species, SPECIES_LAPRAS);
    EXPECT(shiny);

    // nobody yet, or a Pokémon with no mount sprite: the old blob
    VarSet(VAR_JADE_SURF_MON, 0);
    EXPECT(JadeSurf_GetCurrent(&species, &shiny) == NULL);
    VarSet(VAR_JADE_SURF_MON, SPECIES_AERODACTYL);
    EXPECT(JadeSurf_GetCurrent(&species, &shiny) == NULL);
    VarSet(VAR_JADE_SURF_MON, 0);
}

TEST("Surf mounts: remembering takes the species of the Pokémon in that party slot (G18-a)")
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WAILMER, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_LAPRAS, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);

    JadeSurf_RememberMount(1);
    EXPECT_EQ(VarGet(VAR_JADE_SURF_MON) & 0x7FFF, SPECIES_LAPRAS);
    JadeSurf_RememberMount(0);
    EXPECT_EQ(VarGet(VAR_JADE_SURF_MON) & 0x7FFF, SPECIES_WAILMER);
    VarSet(VAR_JADE_SURF_MON, 0);
}

TEST("Surf mounts: the table is well formed (G18-a)")
{
    u32 count = JadeSurf_GetMountCount();

    EXPECT_GT(count, 100);
    for (u32 i = 0; i < count; i++)
    {
        const struct JadeSurfMount *m = JadeSurf_GetMountAt(i);

        EXPECT(m->size == 32 || m->size == 64);
        EXPECT(m->frames == 3 || m->frames == 4);
        EXPECT_LT(m->foam, 6);
        EXPECT(m->gfx != NULL);
        for (u32 d = 0; d < 4; d++)
        {
            EXPECT_LT(m->waterline[d], m->size);
            EXPECT_GE(m->riderDy[d], -30);
            EXPECT_LE(m->riderDy[d], 25);   // the big (64x64) Pokémon sit lower: Wailord +21
        }
        for (u32 j = i + 1; j < count; j++)
            EXPECT(m->species != JadeSurf_GetMountAt(j)->species);
    }
}

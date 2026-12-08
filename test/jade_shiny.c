#include "global.h"
#include "test/test.h"
#include "event_object_movement.h"
#include "pokemon.h"
#include "random.h"
#include "wild_encounter_ow.h"
#include "constants/event_objects.h"
#include "constants/trainer_types.h"

// Project Jade: shiny odds and shiny overworld Pokémon (decisions S-1 to S-3, ROADMAP goal 9).

#define NO_DESPAWN (1 << 7) // wild_encounter_ow.c: OWE_NO_DESPAWN_FLAG, kept in trainerRange_berryTreeId

// A generated overworld Pokémon in a spawn slot, as UpdateOverworldWildEncounter leaves it. age: higher is older.
static struct ObjectEvent *SetSpawn(u32 slot, u32 species, bool32 keptShiny, u32 age)
{
    struct ObjectEvent *owe = &gObjectEvents[1 + slot];

    memset(owe, 0, sizeof(*owe));
    owe->active = TRUE;
    owe->trainerType = TRAINER_TYPE_OW_WILD_ENCOUNTER;
    owe->localId = LOCALID_OW_ENCOUNTER_END - slot;
    owe->graphicsId = OBJ_EVENT_MON | species | (keptShiny ? OBJ_EVENT_MON_SHINY : 0);
    owe->trainerRange_berryTreeId = 5 | (keptShiny ? NO_DESPAWN : 0); // its level
    owe->playerCopyableMovement = age;
    return owe;
}

TEST("Shinies: the player's new Pokémon are shiny about 1 in 2,048 (S-1)")
{
    u32 shinies = 0;

    for (u32 i = 0; i < 65536; i++)
        shinies += ComputePlayerShinyOdds(Random32(), READ_OTID_FROM_SAVE);
    EXPECT_GE(shinies, 16); // expected 32; 1 in 8,192 would give 8
    EXPECT_LE(shinies, 52);
}

TEST("Shinies: the shiny threshold itself is unchanged, so earlier and trainers' Pokémon keep their shininess (S-1)")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_ZIGZAGOON, 5, 7, OTID_STRUCT_PRESET(0)); // shiny value 7
    EXPECT(GetMonData(&mon, MON_DATA_IS_SHINY));
    CreateMon(&mon, SPECIES_ZIGZAGOON, 5, 8, OTID_STRUCT_PRESET(0)); // shiny value 8
    EXPECT(!GetMonData(&mon, MON_DATA_IS_SHINY));
}

TEST("Shinies: when an overworld Pokémon must make room, the oldest that isn't a kept shiny goes (S-2)")
{
    memset(gObjectEvents, 0, sizeof(gObjectEvents)); // RAM outside the save blocks isn't reset between tests
    SetSpawn(0, SPECIES_ZIGZAGOON, TRUE, 9); // the oldest, but a shiny
    SetSpawn(1, SPECIES_WURMPLE, FALSE, 3);
    SetSpawn(2, SPECIES_POOCHYENA, FALSE, 7);
    SetSpawn(3, SPECIES_SEEDOT, FALSE, 1);
    EXPECT_EQ(GetOWESlotToForceRemove(), 2);

    // Only shinies out: the oldest of them, the last resort that keeps NPCs and sprite colours working.
    SetSpawn(1, SPECIES_WURMPLE, TRUE, 3);
    SetSpawn(2, SPECIES_POOCHYENA, TRUE, 7);
    SetSpawn(3, SPECIES_SEEDOT, TRUE, 1);
    EXPECT_EQ(GetOWESlotToForceRemove(), 0);
    memset(gObjectEvents, 0, sizeof(gObjectEvents));
}

TEST("Shinies: an NPC that walks into a kept shiny is blocked by it instead of removing it (S-2)")
{
    struct ObjectEvent *shiny, *npc = &gObjectEvents[8];

    memset(gObjectEvents, 0, sizeof(gObjectEvents));
    shiny = SetSpawn(0, SPECIES_ZIGZAGOON, TRUE, 0);
    npc->active = TRUE;
    npc->localId = 1;
    npc->trainerType = TRAINER_TYPE_NONE;
    EXPECT(!DespawnOWEDueToNPCCollision(shiny, npc));
    EXPECT(shiny->active);
    memset(gObjectEvents, 0, sizeof(gObjectEvents));
}

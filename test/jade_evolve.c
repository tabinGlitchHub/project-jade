#include "global.h"
#include "jade_evolve.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/items.h"

// Project Jade (G21-d): evolving is the player's choice; level-ups queue a notice instead.

TEST("Evolve: a Pokémon can evolve from the party menu once it meets its conditions (G21-d)")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    enum Item everstone = ITEM_EVERSTONE;
    bool32 isEgg = TRUE;

    ZeroPlayerPartyMons();
    CreateMon(mon, SPECIES_BULBASAUR, 15, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    EXPECT(!JadeEvolve_CanEvolve(mon));
    CreateMon(mon, SPECIES_BULBASAUR, 16, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    EXPECT(JadeEvolve_CanEvolve(mon));
    SetMonData(mon, MON_DATA_HELD_ITEM, &everstone);
    EXPECT(!JadeEvolve_CanEvolve(mon));     // the Everstone still holds it back
    CreateMon(mon, SPECIES_TAUROS, 50, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    EXPECT(!JadeEvolve_CanEvolve(mon));     // never evolves
    CreateMon(mon, SPECIES_BULBASAUR, 16, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    SetMonData(mon, MON_DATA_IS_EGG, &isEgg);
    EXPECT(!JadeEvolve_CanEvolve(mon));
}

TEST("Evolve: the after-battle notice queues each Pokémon that can evolve once (G21-d)")
{
    struct Pokemon *bulbasaur = &gParties[B_TRAINER_PLAYER][0];
    struct Pokemon *charmander = &gParties[B_TRAINER_PLAYER][1];
    struct Pokemon *pidgey = &gParties[B_TRAINER_PLAYER][2];

    ZeroPlayerPartyMons();
    JadeEvolve_ClearNotices();
    CreateMon(bulbasaur, SPECIES_BULBASAUR, 16, 1, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(charmander, SPECIES_CHARMANDER, 16, 2, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(pidgey, SPECIES_PIDGEY, 10, 3, OTID_STRUCT_RANDOM_NO_SHINY);

    JadeEvolve_QueueNotice(bulbasaur);
    JadeEvolve_QueueNotice(bulbasaur);
    JadeEvolve_QueueNotice(pidgey);        // can't evolve yet: no notice
    EXPECT_EQ(JadeEvolve_PendingNoticeCount(), 1);
    JadeEvolve_QueueNotice(charmander);
    EXPECT_EQ(JadeEvolve_PendingNoticeCount(), 2);
    JadeEvolve_ClearNotices();
    EXPECT_EQ(JadeEvolve_PendingNoticeCount(), 0);
}

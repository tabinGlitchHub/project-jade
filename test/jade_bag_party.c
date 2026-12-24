#include "global.h"
#include "item.h"
#include "jade_bag_party.h"
#include "party_menu.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/items.h"

// Project Jade (G21-a, G21-b): which party icons the TM and Berries pockets show in colour.

TEST("Bag party panel: the TM and Berries pockets show it, other pockets keep the bag (G21-a, G21-b)")
{
    EXPECT(JadeBagParty_IsPanelPocket(POCKET_TM_HM));
    EXPECT(JadeBagParty_IsPanelPocket(POCKET_BERRIES));
    EXPECT(!JadeBagParty_IsPanelPocket(POCKET_ITEMS));
    EXPECT(!JadeBagParty_IsPanelPocket(POCKET_POKE_BALLS));
}

TEST("Bag party panel: colour = can learn the TM and doesn't know it yet (G21-a)")
{
    struct Pokemon *pikachu = &gParties[B_TRAINER_PLAYER][0];
    struct Pokemon *geodude = &gParties[B_TRAINER_PLAYER][1];
    enum Move thunderbolt = MOVE_THUNDERBOLT;

    ASSUME(CanLearnTeachableMove(SPECIES_PIKACHU, MOVE_THUNDERBOLT));
    ASSUME(!CanLearnTeachableMove(SPECIES_GEODUDE, MOVE_THUNDERBOLT));

    ZeroPlayerPartyMons();
    CreateMon(pikachu, SPECIES_PIKACHU, 20, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(geodude, SPECIES_GEODUDE, 20, 0, OTID_STRUCT_RANDOM_NO_SHINY);

    EXPECT(JadeBagParty_IsMonRelevant(pikachu, POCKET_TM_HM, ITEM_TM_THUNDERBOLT));
    EXPECT(!JadeBagParty_IsMonRelevant(geodude, POCKET_TM_HM, ITEM_TM_THUNDERBOLT));

    // Already known: grey (user's pick)
    SetMonData(pikachu, MON_DATA_MOVE1, &thunderbolt);
    EXPECT(!JadeBagParty_IsMonRelevant(pikachu, POCKET_TM_HM, ITEM_TM_THUNDERBOLT));

    // The Close Bag row and items of other pockets: grey
    EXPECT(!JadeBagParty_IsMonRelevant(geodude, POCKET_TM_HM, ITEM_NONE));
    EXPECT(!JadeBagParty_IsMonRelevant(geodude, POCKET_TM_HM, ITEM_POTION));
}

TEST("Bag party panel: eggs are grey (G21-a)")
{
    struct Pokemon *egg = &gParties[B_TRAINER_PLAYER][0];
    bool32 isEgg = TRUE;

    ASSUME(CanLearnTeachableMove(SPECIES_PIKACHU, MOVE_THUNDERBOLT));
    ZeroPlayerPartyMons();
    CreateMon(egg, SPECIES_PIKACHU, 5, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    SetMonData(egg, MON_DATA_IS_EGG, &isEgg);
    EXPECT(!JadeBagParty_IsMonRelevant(egg, POCKET_TM_HM, ITEM_TM_THUNDERBOLT));
}

#define BERRY(mon, item) JadeBagParty_IsMonRelevant(mon, POCKET_BERRIES, item)

static struct Pokemon *MakeMon(u32 slot, enum Species species, u32 personality)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
    CreateMon(mon, species, 30, personality, OTID_STRUCT_RANDOM_NO_SHINY);
    return mon;
}

TEST("Berries: type-resist berries are colour on Pokémon weak to that type (G21-b)")
{
    struct Pokemon *bulbasaur, *geodude, *gyarados, *gengar, *pikachu;
    ZeroPlayerPartyMons();
    bulbasaur = MakeMon(0, SPECIES_BULBASAUR, 0);
    geodude = MakeMon(1, SPECIES_GEODUDE, 0);
    gyarados = MakeMon(2, SPECIES_GYARADOS, 0);
    gengar = MakeMon(3, SPECIES_GENGAR, 0);
    pikachu = MakeMon(4, SPECIES_PIKACHU, 0);

    EXPECT(BERRY(bulbasaur, ITEM_OCCA_BERRY));   // Fire on Grass/Poison
    EXPECT(!BERRY(geodude, ITEM_OCCA_BERRY));    // Fire on Rock/Ground
    EXPECT(BERRY(geodude, ITEM_PASSHO_BERRY));   // Water: 4x
    EXPECT(BERRY(gyarados, ITEM_HABAN_BERRY));   // Dragon on Jade's Water/Dragon Gyarados (G6-c)
    EXPECT(!BERRY(gyarados, ITEM_WACAN_BERRY));  // Electric: neutral on it
    EXPECT(!BERRY(pikachu, ITEM_WACAN_BERRY));
    EXPECT(BERRY(pikachu, ITEM_CHILAN_BERRY));   // Chilan: any Normal hit...
    EXPECT(!BERRY(gengar, ITEM_CHILAN_BERRY));   // ...but Ghosts take none
}

TEST("Berries: status berries are grey on Pokémon that can't get the status (G21-b)")
{
    struct Pokemon *pikachu, *geodude, *gengar, *blaziken;
    ZeroPlayerPartyMons();
    pikachu = MakeMon(0, SPECIES_PIKACHU, 0);
    geodude = MakeMon(1, SPECIES_GEODUDE, 0);
    gengar = MakeMon(2, SPECIES_GENGAR, 0);
    blaziken = MakeMon(3, SPECIES_BLAZIKEN, 0);

    EXPECT(!BERRY(pikachu, ITEM_CHERI_BERRY));   // Electric: no paralysis
    EXPECT(BERRY(geodude, ITEM_CHERI_BERRY));
    EXPECT(!BERRY(gengar, ITEM_PECHA_BERRY));    // Poison: no poison
    EXPECT(BERRY(geodude, ITEM_PECHA_BERRY));
    EXPECT(!BERRY(blaziken, ITEM_RAWST_BERRY));  // Fire: no burn
    EXPECT(BERRY(geodude, ITEM_RAWST_BERRY));
    EXPECT(BERRY(pikachu, ITEM_LUM_BERRY));
}

TEST("Berries: everyone, no one, flavour, EVs and attack berries (G21-b)")
{
    struct Pokemon *bold, *adamant;
    enum Move growl = MOVE_GROWL, none = MOVE_NONE, tackle = MOVE_TACKLE;
    u32 i, ev = 4;
    ZeroPlayerPartyMons();
    bold = MakeMon(0, SPECIES_GEODUDE, NATURE_BOLD);       // -Atk: dislikes spicy
    adamant = MakeMon(1, SPECIES_GEODUDE, NATURE_ADAMANT); // +Atk: likes spicy

    EXPECT(BERRY(bold, ITEM_ORAN_BERRY));
    EXPECT(BERRY(bold, ITEM_SITRUS_BERRY));
    EXPECT(!BERRY(bold, ITEM_RAZZ_BERRY));       // Pokéblock-only
    EXPECT(!BERRY(bold, ITEM_FIGY_BERRY));       // spicy would confuse it
    EXPECT(BERRY(adamant, ITEM_FIGY_BERRY));

    EXPECT(!BERRY(bold, ITEM_POMEG_BERRY));      // no HP EVs to lower
    SetMonData(bold, MON_DATA_HP_EV, &ev);
    EXPECT(BERRY(bold, ITEM_POMEG_BERRY));

    SetMonData(bold, MON_DATA_MOVE1, &tackle);
    for (i = 1; i < MAX_MON_MOVES; i++)
        SetMonData(bold, MON_DATA_MOVE1 + i, &none);
    EXPECT(BERRY(bold, ITEM_LIECHI_BERRY));      // a physical move
    EXPECT(!BERRY(bold, ITEM_PETAYA_BERRY));     // no special move
    SetMonData(bold, MON_DATA_MOVE1, &growl);
    EXPECT(!BERRY(bold, ITEM_LIECHI_BERRY));

    EXPECT(!BERRY(bold, ITEM_POTION));
}

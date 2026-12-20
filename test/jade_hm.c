#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "field_move.h"
#include "item.h"
#include "jade_hm.h"
#include "pokemon.h"
#include "constants/flags.h"

// Project Jade, goal 15 (G17-a, G17-b): the TM pocket (a bit per TM in the save) and the inherent HMs
// (flows/80-inherent-hms.md). Species are picked by their TM compatibility, which the build generates.

static void SetParty(enum Species a, enum Species b)
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], a, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);
    if (b != SPECIES_NONE)
        CreateMon(&gParties[B_TRAINER_PLAYER][1], b, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);
}

TEST("TMs: 150 fit in the bag and every one is a TM pocket item (G17-c)")
{
    ASSUME((u32)NUM_TECHNICAL_MACHINES <= (u32)BAG_TMHM_COUNT);
    EXPECT_EQ((u32)BAG_TMHM_COUNT, 150);
    for (u32 n = 1; n <= (u32)NUM_TECHNICAL_MACHINES; n++)
    {
        enum Item item = gTMHMItemMoveIds[n].itemId;

        EXPECT_EQ(GetItemPocket(item), POCKET_TM_HM);
        EXPECT_EQ(GetItemTMHMIndex(item), n);
        EXPECT_EQ(GetItemTMHMMoveId(item), gTMHMItemMoveIds[n].moveId);
    }
}

TEST("TMs: the pocket survives a save (packed into bits) and a load (G17-c)")
{
    u8 bits[sizeof(gSaveBlock1Ptr->bag.tmBits)];

    ClearBag();
    EXPECT(AddBagItem(ITEM_TM_SURF, 1));
    EXPECT(AddBagItem(ITEM_TM_CUT, 1));
    EXPECT(AddBagItem(ITEM_TM_DIVE, 1));
    EXPECT(CheckBagHasItem(ITEM_TM_SURF, 1));

    JadeBag_PackTms();
    memcpy(bits, gSaveBlock1Ptr->bag.tmBits, sizeof(bits));
    ClearBag(); // a new game or a reload empties the pocket
    EXPECT(!CheckBagHasItem(ITEM_TM_SURF, 1));
    memcpy(gSaveBlock1Ptr->bag.tmBits, bits, sizeof(bits));
    JadeBag_UnpackTms();

    EXPECT(CheckBagHasItem(ITEM_TM_SURF, 1));
    EXPECT(CheckBagHasItem(ITEM_TM_CUT, 1));
    EXPECT(CheckBagHasItem(ITEM_TM_DIVE, 1));
    EXPECT(!CheckBagHasItem(ITEM_TM_FLY, 1));
    ClearBag();
}

TEST("TMs: a second copy of a reusable TM adds nothing (G17-c)")
{
    u32 slots = 0;

    ClearBag();
    EXPECT(AddBagItem(ITEM_TM_SURF, 1));
    AddBagItem(ITEM_TM_SURF, 1); // a duplicate source is wasted, not harmful
    for (u32 i = 0; i < gBagPockets[POCKET_TM_HM].capacity; i++)
    {
        if (gBagPockets[POCKET_TM_HM].itemSlots[i].itemId == ITEM_TM_SURF)
            slots++;
    }
    EXPECT_EQ(slots, 1);
    ClearBag();
}

TEST("HMs: the first Pokémon in the party that can learn the move is the user (G17-a)")
{
    ASSUME(CanLearnTeachableMove(SPECIES_BLASTOISE, MOVE_SURF));
    ASSUME(!CanLearnTeachableMove(SPECIES_CATERPIE, MOVE_SURF));

    SetParty(SPECIES_CATERPIE, SPECIES_BLASTOISE);
    EXPECT_EQ(JadeHm_FindFieldMoveUser(FIELD_MOVE_SURF), 1);
    SetParty(SPECIES_BLASTOISE, SPECIES_CATERPIE);
    EXPECT_EQ(JadeHm_FindFieldMoveUser(FIELD_MOVE_SURF), 0);
    SetParty(SPECIES_CATERPIE, SPECIES_NONE);
    EXPECT_EQ(JadeHm_FindFieldMoveUser(FIELD_MOVE_SURF), PARTY_SIZE);
}

TEST("HMs: a Pokémon that knows the move counts, an egg never does (G17-a)")
{
    enum Move surf = MOVE_SURF;
    u32 isEgg = TRUE;

    ASSUME(!CanLearnTeachableMove(SPECIES_CATERPIE, MOVE_SURF));
    SetParty(SPECIES_CATERPIE, SPECIES_BLASTOISE);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1, &surf);
    EXPECT_EQ(JadeHm_FindFieldMoveUser(FIELD_MOVE_SURF), 0);

    SetParty(SPECIES_BLASTOISE, SPECIES_BLASTOISE);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_IS_EGG, &isEgg);
    EXPECT_EQ(JadeHm_FindFieldMoveUser(FIELD_MOVE_SURF), 1);
}

TEST("HMs: only the eight HM moves and Secret Power are inherent (G17-a)")
{
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_CUT));
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_FLASH));
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_ROCK_SMASH));
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_STRENGTH));
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_SURF));
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_FLY));
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_DIVE));
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_WATERFALL));
    EXPECT(JadeHm_IsHmFieldMove(FIELD_MOVE_SECRET_POWER));
    EXPECT(!JadeHm_IsHmFieldMove(FIELD_MOVE_TELEPORT));
    EXPECT(!JadeHm_IsHmFieldMove(FIELD_MOVE_DIG));
    EXPECT(!JadeHm_IsHmFieldMove(FIELD_MOVE_SOFT_BOILED));
}

TEST("HMs: Flash has no TM but is still known to the species that can learn it (G17-b)")
{
    ASSUME(CanLearnTeachableMove(SPECIES_ALAKAZAM, MOVE_FLASH));
    SetParty(SPECIES_CATERPIE, SPECIES_ALAKAZAM);
    EXPECT_EQ(JadeHm_FindFieldMoveUser(FIELD_MOVE_FLASH), 1);
}

TEST("HMs: the party menu lists the move only after the badge, and not twice (G17-a)")
{
    enum Move surf = MOVE_SURF;

    ASSUME(CanLearnTeachableMove(SPECIES_BLASTOISE, MOVE_SURF));
    SetParty(SPECIES_BLASTOISE, SPECIES_CATERPIE);
    FlagClear(FLAG_BADGE05_GET);
    EXPECT(!JadeHm_ShouldListInPartyMenu(&gParties[B_TRAINER_PLAYER][0], FIELD_MOVE_SURF));

    FlagSet(FLAG_BADGE05_GET);
    EXPECT(JadeHm_ShouldListInPartyMenu(&gParties[B_TRAINER_PLAYER][0], FIELD_MOVE_SURF));
    EXPECT(!JadeHm_ShouldListInPartyMenu(&gParties[B_TRAINER_PLAYER][1], FIELD_MOVE_SURF));

    // Knowing it: the move list gives the entry, so the extra one is skipped.
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1, &surf);
    EXPECT(!JadeHm_ShouldListInPartyMenu(&gParties[B_TRAINER_PLAYER][0], FIELD_MOVE_SURF));
    FlagClear(FLAG_BADGE05_GET);
}

TEST("TMs: a TM the player already has becomes a Rare Candy (user, 2026-12-15)")
{
    ClearBag();

    // not owned: unchanged
    VarSet(VAR_0x8000, ITEM_TM_SURF);
    VarSet(VAR_0x8001, 1);
    JadeBag_ConvertOwnedTm();
    EXPECT_EQ(VarGet(VAR_0x8000), ITEM_TM_SURF);

    // owned: a Rare Candy, one
    EXPECT(AddBagItem(ITEM_TM_SURF, 1));
    JadeBag_ConvertOwnedTm();
    EXPECT_EQ(VarGet(VAR_0x8000), ITEM_RARE_CANDY);
    EXPECT_EQ(VarGet(VAR_0x8001), 1);

    // a hidden item reads other variables
    VarSet(VAR_0x8005, ITEM_TM_SURF);
    VarSet(VAR_0x8009, 1);
    JadeBag_ConvertOwnedTmHidden();
    EXPECT_EQ(VarGet(VAR_0x8005), ITEM_RARE_CANDY);

    // ordinary items are never swapped, owned or not
    EXPECT(AddBagItem(ITEM_POTION, 1));
    VarSet(VAR_0x8000, ITEM_POTION);
    VarSet(VAR_0x8001, 3);
    JadeBag_ConvertOwnedTm();
    EXPECT_EQ(VarGet(VAR_0x8000), ITEM_POTION);
    EXPECT_EQ(VarGet(VAR_0x8001), 3);
    ClearBag();
}

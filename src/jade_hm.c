#include "global.h"
#include "event_data.h"
#include "item.h"
#include "field_move.h"
#include "jade_hm.h"
#include "party_menu.h"
#include "pokemon.h"
#include "constants/field_move.h"
#include "constants/flags.h"

// Project Jade, goal 15: inherent HMs. See jade_hm.h and flows/80-inherent-hms.md.

bool32 JadeHm_IsHmFieldMove(enum FieldMove fieldMove)
{
    switch (fieldMove)
    {
    case FIELD_MOVE_CUT:
    case FIELD_MOVE_FLASH:
    case FIELD_MOVE_ROCK_SMASH:
    case FIELD_MOVE_STRENGTH:
    case FIELD_MOVE_SURF:
    case FIELD_MOVE_FLY:
    case FIELD_MOVE_DIVE:
    case FIELD_MOVE_WATERFALL:
    case FIELD_MOVE_SECRET_POWER: // no TM: any Pokémon that can learn it makes secret bases (SecretBase_EventScript_CheckEntrance)
        return TRUE;
    default:
        return FALSE;
    }
}

bool32 JadeHm_MonCanUseFieldMove(struct Pokemon *mon, enum FieldMove fieldMove)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    enum Move move = FieldMove_GetMoveId(fieldMove);

    if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;
    if (MonKnowsMove(mon, move))
        return TRUE;
    return JadeHm_IsHmFieldMove(fieldMove) && CanLearnTeachableMove(species, move);
}

bool32 JadeHm_BoxMonCanUseFieldMove(struct BoxPokemon *boxMon, enum FieldMove fieldMove)
{
    enum Species species = GetBoxMonData(boxMon, MON_DATA_SPECIES);
    enum Move move = FieldMove_GetMoveId(fieldMove);

    if (species == SPECIES_NONE || GetBoxMonData(boxMon, MON_DATA_IS_EGG))
        return FALSE;
    if (BoxMonKnowsMove(boxMon, move))
        return TRUE;
    return JadeHm_IsHmFieldMove(fieldMove) && CanLearnTeachableMove(species, move);
}

u32 JadeHm_FindFieldMoveUser(enum FieldMove fieldMove)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == SPECIES_NONE)
            break;
        if (JadeHm_MonCanUseFieldMove(&gParties[B_TRAINER_PLAYER][i], fieldMove))
            return i;
    }
    return PARTY_SIZE;
}

bool32 JadeHm_ShouldListInPartyMenu(struct Pokemon *mon, enum FieldMove fieldMove)
{
    // Secret Power is used from the secret base prompt, not from the menu.
    if (!JadeHm_IsHmFieldMove(fieldMove) || fieldMove == FIELD_MOVE_SECRET_POWER || !IsFieldMoveUnlocked(fieldMove))
        return FALSE;
    // A Pokémon that knows the move already gets its entry from the move list.
    if (MonKnowsMove(mon, FieldMove_GetMoveId(fieldMove)))
        return FALSE;
    return JadeHm_MonCanUseFieldMove(mon, fieldMove);
}

// Project Jade (user, 2026-12-15): a TM the player already has, from a gift, an item ball or a hidden item, is a Rare Candy
// instead (a reusable TM can't be held twice). Only TMs are swapped; the scripts then show and add the candy as usual.
static void ConvertOwnedTm(u32 itemVar, u32 amountVar)
{
    enum Item item = VarGet(itemVar);

    if (GetItemTMHMIndex(item) == 0 || !CheckBagHasItem(item, 1))
        return;
    VarSet(itemVar, ITEM_RARE_CANDY);
    VarSet(amountVar, 1);
}

void JadeBag_ConvertOwnedTm(void)
{
    ConvertOwnedTm(VAR_0x8000, VAR_0x8001);
}

void JadeBag_ConvertOwnedTmHidden(void)
{
    ConvertOwnedTm(VAR_0x8005, VAR_0x8009);
}

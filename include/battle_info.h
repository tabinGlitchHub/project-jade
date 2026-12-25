#ifndef GUARD_BATTLE_STATUS_MENU_H
#define GUARD_BATTLE_STATUS_MENU_H

void CB2_BattleInfoFromBattle(void);

// Jade: what the battle info menu may show about a battler's ability and held item. The player's own
// Pokémon show everything; a foe's only once the battle has shown it (see PartyState.abilityShown/itemShown).
enum BattleInfoItemReveal
{
    B_INFO_ITEM_HIDDEN, // "???"
    B_INFO_ITEM_HELD,   // *item is held
    B_INFO_ITEM_NONE,   // known to hold nothing
    B_INFO_ITEM_USED,   // *item was consumed: struck through
};

bool32 BattleInfo_IsAbilityKnown(u32 battler);
enum BattleInfoItemReveal BattleInfo_GetShownItem(u32 battler, u32 *item);
const u8 *BattleInfo_GetStageMultiplierText(u32 stat, u32 stage);
struct Pokemon *BattleInfo_GetDisplayMon(enum BattlerId battler);

#endif // GUARD_BATTLE_STATUS_MENU_H

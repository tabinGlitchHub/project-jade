#ifndef GUARD_JADE_SIZE_H
#define GUARD_JADE_SIZE_H

#include "constants/jade_size.h"

// Project Jade, goal 23: Pokémon sizes. Each Pokémon is S, M, L or XL (MON_DATA_JADE_SIZE); its normal sprite is
// drawn scaled (sprite.c: SetSpriteJadeScale), in battle and on the map. Purely visual (G23-d).

struct ObjectEvent;

u32 JadeSize_FromPersonality(u32 personality);
bool32 JadeSize_AreOn(void);
bool32 JadeSize_IsLockedM(enum Species species);
bool32 JadeSize_IsLockedL(enum Species species);
bool32 JadeSize_IsAtLeastM(enum Species species);
u32 JadeSize_Shown(enum Species species, u32 storedSize);
u32 JadeSize_BattleScale(u32 size);
u32 JadeSize_FieldScale(u32 size);

// Battle: the battler Pokémon sprites (marked where they are made), their shadows.
void JadeSize_MarkBattlerSprite(u32 spriteId, enum BattlerId battler);
u32 JadeSize_GetBattlerScale(enum BattlerId battler);
void JadeSize_SyncBattleSprites(void);
void JadeSize_OnBattlerPicLoaded(enum BattlerId battler, bool32 isFront, enum Species species, u32 personality);
void JadeSize_OnBattlerPicOther(enum BattlerId battler);
bool32 JadeSize_IsBaking(void);
u32 JadeSize_BakeStepLines(void);
void JadeSize_BakeStep(void);
bool32 JadeSize_DrawBattlerOnBg(u32 bgId, enum BattlerId battler, u32 battlerPosition, u32 paletteId, u8 *tiles,
                                u16 *tilemap, u32 tilesOffset);
void JadeSize_ClearBattlerBg(u32 bgId);
void JadeSize_RedrawBattlerOnBg(enum BattlerId battler);

// Field: the follower, the visible wild Pokémon and other Pokémon objects, their shadows.
u32 JadeSize_ForOverworldEncounter(const struct ObjectEvent *owe);
void JadeSize_SetFromOverworldEncounter(struct Pokemon *mon, const struct ObjectEvent *owe);
void JadeSize_SetPendingWild(u32 size);
void JadeSize_ApplyPendingWild(struct Pokemon *mon);
void JadeSize_SyncFieldSprites(void);

#endif // GUARD_JADE_SIZE_H

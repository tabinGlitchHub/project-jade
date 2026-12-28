#ifndef GUARD_JADE_HEALTHBOX_H
#define GUARD_JADE_HEALTHBOX_H

#include "constants/battle.h"

// Project Jade, goal 26 (flow 95 §10): the HP boxes as index cards. battle_interface.c still owns the sprites and the
// bars' timing; everything inside a box is drawn here. Positions are in the card's own pixels, (0, 0) at its top left.

#define JADE_BOX_WIDTH 112
#define JADE_BOX_TOP 1        // the card starts one line down in its sprites
#define JADE_BOX_BAR_LEFT 6
#define JADE_BOX_BAR_RIGHT 106
#define JADE_TRIPLE_BOX_WIDTH 78 // goal 28 (G28-f): a triple battle's short card, 19 high
#define JADE_TRIPLE_BOX_TILES (32 + 8) // in sprite memory: a 64x32 sprite and a 16x32 one
#define JADE_TRIPLE_BAR_TILES 12       // three 32x8 sprites

#define TAG_JADE_BOX_TYPES_TILE 0xD7B0 // + battler
#define TAG_JADE_BOX_TYPES_PAL  0xD7B0

struct Pokemon;
struct Sprite;

void JadeBox_LoadBoxPalette(void); // also colours the shadows on the ground
void JadeBox_LoadPalettes(void);
void JadeBox_Create(enum BattlerId battler, u32 boxSpriteId, u32 barSpriteId);
void JadeBox_BarCallback(struct Sprite *sprite); // follows the box, drains the lost HP and watches for changes
void JadeBox_DrawHeader(enum BattlerId battler, struct Pokemon *mon); // name, level and types
void JadeBox_DrawLowerRow(enum BattlerId battler); // status, stat changes, caught ball and HP number
void JadeBox_SetHp(enum BattlerId battler, s32 hp, s32 maxHp); // the number
// Shares of the whole bar in 1/JADE_BOX_BAR_UNITS; level is HP_BAR_*
#define JADE_BOX_BAR_UNITS 1600
void JadeBox_SetBar(enum BattlerId battler, u32 units, u32 level, bool32 isDamage);
void JadeBox_SetExp(enum BattlerId battler, u32 units);

// Exposed for the tests
u32 JadeBox_GetBarPixels(u32 units, u32 width);
u32 JadeBox_GetChipCount(u32 changes, u32 room);

#endif // GUARD_JADE_HEALTHBOX_H

#ifndef GUARD_JADE_MOVE_INFO_H
#define GUARD_JADE_MOVE_INFO_H

// Jade: the move info panel (L in the FIGHT menu, G21-h). It replaces the expansion's move description box.
// Shows the move under the cursor; call again when the cursor moves. Hide restores the screen.
void JadeMoveInfo_Show(enum BattlerId battler);
void JadeMoveInfo_Hide(void);
// Closes it as the player asked (L or B): with the Sword/Shield-style menus the bar slides back down first (goal 29)
void JadeMoveInfo_Close(void);
// While a target is chosen (double battles): power against that target, its row marked
void JadeMoveInfo_ShowTarget(enum BattlerId battler, enum BattlerId target);
bool32 JadeMoveInfo_IsOpen(void);
// The damage the panel shows: the lowest and highest roll, a foe's unrevealed ability and item left out
// The accuracy the panel shows (user 2026-12-31): the hit check's own number against that target, with what the player
// knows of abilities and items; 0 when the move never checks accuracy, JADE_ACC_SURE_HIT when it cannot miss now.
#define JADE_ACC_SURE_HIT 0xFFFF
u32 JadeMoveInfo_GetAccuracy(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move);
void JadeMoveInfo_EstimateDamage(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, s32 *low, s32 *high);

#endif // GUARD_JADE_MOVE_INFO_H

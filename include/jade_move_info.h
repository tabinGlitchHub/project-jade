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
void JadeMoveInfo_EstimateDamage(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, s32 *low, s32 *high);

#endif // GUARD_JADE_MOVE_INFO_H

#ifndef GUARD_JADE_BATTLE_UI_H
#define GUARD_JADE_BATTLE_UI_H

// Project Jade, goal 29 (flow 95 §12): Sword/Shield-style battle menus. A short message bar (32 px of teal under a
// 4 px frame, BG0 rows 15-19 of each page), the player's side lowered to meet it, the commands and the moves as
// stacks of slanted buttons on the right. Off in the Battle Arena (its referee boxes keep Emerald's layout).

// How well the chosen move works on the foe, as the move menu works it out (moved here from battle_controller_player.c).
// Order based numerically, with EFFECTIVENESS_CANNOT_VIEW at 0 to always prioritize any other effectiveness during comparison
enum
{
    EFFECTIVENESS_CANNOT_VIEW,
    EFFECTIVENESS_NO_EFFECT,
    EFFECTIVENESS_MOSTLY_INEFFECTIVE,
    EFFECTIVENESS_NOT_VERY_EFFECTIVE,
    EFFECTIVENESS_NORMAL,
    EFFECTIVENESS_SUPER_EFFECTIVE,
    EFFECTIVENESS_EXTREMELY_EFFECTIVE,
};

#define JADE_BATTLE_UI_PLAYER_DY 12 // the player's Pokemon and trainer are drawn this much lower (its platform one tile)

bool32 JadeBattleUi_IsOn(void);
void JadeBattleUi_LowerPlayerPlatform(void); // after a battle background's tilemap is loaded to BG3
void JadeBattleUi_FillMoveBg(u32 bgId, u32 tilemapRows); // after a move/terrain background's tilemap is loaded to BG3
const u32 *JadeBattleUi_GetTextboxTilemap(void);

// The command stack (B_WIN_ACTION_MENU): drawn instead of Emerald's 2x2 menu text, its cursor is the chosen button.
bool32 JadeBattleUi_DrawsCommands(void);
void JadeBattleUi_DrawCommands(void);
void JadeBattleUi_SetCommandCursor(u32 cursor);
bool32 JadeBattleUi_ActionDpad(u8 *cursor); // TRUE when it took a D-pad press (up/down move along the stack)
u32 JadeBattleUi_NextCommandCursor(u32 cursor, bool32 up); // gActionSelectionCursor one button up or down, round
u32 JadeBattleUi_NextMoveCursor(u32 cursor, u32 count, bool32 up);

// The move stack (B_WIN_JADE_MOVES) and the move page's bar (B_WIN_JADE_MOVE_BAR), drawn by the player's controller
// in place of Emerald's move names, PP and type windows.
struct JadeMoveButton
{
    const u8 *name;
    enum Move move;   // for the info line: category, power, accuracy
    u8 type;          // as shown (dynamic types, Tera Blast...)
    u8 pp;
    u8 maxPp;
    bool8 hidePp;
};
// The move page's bar: closed (two lines of info), hidden (while the open one slides), open (only the tail to the
// chosen move, over the open bar on BG2: jade_move_info.c)
enum JadeMoveBarMode
{
    JADE_MOVE_BAR_CLOSED,
    JADE_MOVE_BAR_HIDDEN,
    JADE_MOVE_BAR_OPEN,
};
void JadeBattleUi_SetMoveBarMode(enum JadeMoveBarMode mode);

// slideIn: the move menu has just opened (the buttons slide in); FALSE for a cursor move
void JadeBattleUi_DrawMoves(const struct JadeMoveButton *buttons, u32 count, u32 cursor, u32 effectiveness, bool32 slideIn);

#endif // GUARD_JADE_BATTLE_UI_H

#ifndef GUARD_JADE_START_MENU_H
#define GUARD_JADE_START_MENU_H

// Project Jade, goal 21 (G21-c): the start menu as a full-screen grid of icon cards (teal jade, see-through
// stripes at 31% over the field). src/start_menu.c builds the entries; this file draws and closes the grid.

enum {
    JADE_SM_ICON_POKEDEX,
    JADE_SM_ICON_DEXNAV,
    JADE_SM_ICON_POKEMON,
    JADE_SM_ICON_BAG,
    JADE_SM_ICON_PYRAMID_BAG,
    JADE_SM_ICON_POKENAV,
    JADE_SM_ICON_PLAYER,
    JADE_SM_ICON_SAVE,
    JADE_SM_ICON_OPTION,
    JADE_SM_ICON_EXIT,
    JADE_SM_ICON_RETIRE,
    JADE_SM_ICON_REST,
    JADE_SM_ICON_DEBUG,
    JADE_SM_ICON_COUNT
};

#define JADE_SM_MAX_ENTRIES 10
#define JADE_SM_COLUMNS     5

// icons[i] / labels[i] per entry; topLeft, topRight (may be NULL) and hints are printed in the bars.
void JadeStartMenu_Open(const u8 *icons, const u8 *const *labels, u8 count, u8 cursor,
                        const u8 *topLeft, const u8 *topRight, const u8 *hints);
void JadeStartMenu_SetCursor(u8 cursor);
void JadeStartMenu_Close(void);
bool32 JadeStartMenu_IsOpen(void);

// Grid navigation: dx/dy = -1, 0 or 1. Left/right step in reading order and wrap; up/down jump to the nearest
// card of the other row (left on a tie) and wrap; a single row ignores up/down.
u8 JadeStartMenu_Move(u8 cursor, u8 count, s8 dx, s8 dy);
// Tile column and row of an entry's card on the 32x32 BG0 map (BG0 is scrolled 4 px left while the menu is open).
void JadeStartMenu_GetCardTile(u8 index, u8 count, u8 *col, u8 *row);

#endif // GUARD_JADE_START_MENU_H

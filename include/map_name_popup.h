#ifndef GUARD_MAP_NAME_POPUP_H
#define GUARD_MAP_NAME_POPUP_H

// Exported type declarations

// Exported RAM declarations

// Exported ROM declarations
void HideMapNamePopUpWindow(void);
bool32 IsMapNamePopupActive(void); // Project Jade (G19-a)
void ShowMapNamePopup(void);
u8 *GetPopUpMapName(u8 *dest, const struct MapHeader *mapHeader);
void MapNamePopUp_DrawThemedPlate(u8 windowId, mapsec_u16_t mapsec, u16 frameTile);
void MapNamePopUp_ClearThemedPlate(u8 windowId);
bool32 MapNamePopUp_SplitName(const u8 *name, u8 *first, u8 *second); // Project Jade (G25-g)
void MapNamePopUp_PrintSplitName(u32 windowId, const u8 *first, const u8 *second, u32 width, const u8 *colors);

#define MAP_POPUP_STRING_BUFFER_LENGTH 48
#define MAP_POPUP_PREFIX_BUFFER_LENGTH 6

#endif //GUARD_MAP_NAME_POPUP_H

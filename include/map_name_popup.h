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

#define MAP_POPUP_STRING_BUFFER_LENGTH 27
#define MAP_POPUP_PREFIX_BUFFER_LENGTH 6

#endif //GUARD_MAP_NAME_POPUP_H

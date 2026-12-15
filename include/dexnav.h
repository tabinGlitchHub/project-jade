#ifndef GUARD_DEXNAV_H
#define GUARD_DEXNAV_H

#include "config/dexnav.h"

// GUI Info
enum RowGUIInfo
{
    ROW_WATER,
    ROW_LAND_TOP,
    ROW_LAND_BOT,
    ROW_HIDDEN,
    ROWS_COUNT
};

#define ROW_WATER_ICON_X        30
#define ROW_WATER_ICON_Y        35

#define ROW_LAND_ICON_X         20
#define ROW_LAND_TOP_ICON_Y     72
#define ROW_LAND_BOT_ICON_Y     (ROW_LAND_TOP_ICON_Y + 28)

#define ROW_HIDDEN_ICON_X       52
#define ROW_HIDDEN_ICON_Y       138

enum EncounterType
{
    ENCOUNTER_TYPE_LAND,
    ENCOUNTER_TYPE_WATER,
    ENCOUNTER_TYPE_HIDDEN // Get from species
};

#define COL_WATER_COUNT         5
#define COL_LAND_COUNT          6
#define COL_HIDDEN_COUNT        3

#define COL_WATER_MAX           (COL_WATER_COUNT - 1)
#define COL_LAND_MAX            (COL_LAND_COUNT - 1)
#define COL_HIDDEN_MAX          (COL_HIDDEN_COUNT - 1)

// SEARCH INFO
#define SCANSTART_X             0
#define SCANSTART_Y             0
#define SCANSIZE_X              12
#define SCANSIZE_Y              12

#define SPECIES_INFO_Y          5
#define TYPE_ICONS_Y            (SPECIES_INFO_Y + 24)
#define SEARCH_LEVEL_Y          (TYPE_ICONS_Y + 24)
#define HA_INFO_Y               (SEARCH_LEVEL_Y + 24)
#define CHAIN_BONUS_Y           (HA_INFO_Y + 24)

#define MON_LEVEL_NONEXISTENT   255 // If mon not in area GetEncounterLevel returns this to exit the search

// GUI tags
#define ICON_PAL_TAG            56000
#define ICON_GFX_TAG            55130
#define SELECTION_CURSOR_TAG    0x4005
#define CAPTURED_ALL_TAG        0x4002

// Search tags
#define OWNED_ICON_TAG          0x4003
#define HIDDEN_SEARCH_TAG       SELECTION_CURSOR_TAG
#define HIDDEN_MON_ICON_TAG     0x4006
#define LIT_STAR_TILE_TAG       0x4010
#define HELD_ITEM_TAG           0xd750

// DexNav search variable
#define DEXNAV_MASK_SPECIES         0x3FFF  // First 14 bits
#define DEXNAV_MASK_ENVIRONMENT     0xC000  // Last two bit

void EndDexNavSearch(void);
void Task_OpenDexNavFromStartMenu(u8 taskId);
bool32 TryStartDexNavSearch(void);
void TryIncrementSpeciesSearchLevel(void);
void ResetDexNavSearch(void);
bool32 TryFindHiddenPokemon(void);
u32 CalculateDexNavShinyRolls(void);
void IncrementDexNavChain(void);
bool32 OnStep_DexNavSearch(void);

extern enum Species gDexNavSpecies;

// Project Jade (G14): DexNav works with the overworld encounters (jade/docs/flows/70-dexnav.md). A search
// despawns every wild Pokémon on the map except shinies and spawns the searched one as an overworld
// encounter near the player (OWE_SpawnDexNavTarget). Walking up to it starts its battle with the DexNav
// bonuses; running or biking during the search makes it flee. Search levels are 4 bits per wild species.
struct DexNavBattleMon
{
    u16 species;
    u16 heldItem;
    u16 moves[MAX_MON_MOVES];
    u8 level;
    u8 potential;   // perfect IVs, at most 3
    u8 abilityNum;
    u8 localId;     // the overworld encounter it belongs to
};

bool32 DexNav_IsAvailable(void);
void DexNav_OnEncounterEngaged(u32 localId);
bool32 DexNav_TryCreateBattleMon(u32 localId, enum Species species, u32 gender, bool32 isShiny);
void DexNav_CreateBattleMon(const struct DexNavBattleMon *dexNavMon, enum Species species, u32 gender, bool32 isShiny);
u32 DexNav_GetSearchSlot(enum Species species); // the species' slot + 1, 0 if it has none
u32 DexNav_GetSearchCount(enum Species species); // DexNav Pokémon of the species beaten or caught, 0-15
void DexNav_SetSearchCount(enum Species species, u32 count);
u32 DexNav_GetSearchLevel(enum Species species); // the search level the bonuses use, 0-100
struct ScriptContext;
void DexNav_DebugPrepareArea(struct ScriptContext *ctx); // dev boot: area species seen, mixed search levels

#endif // GUARD_DEXNAV_H

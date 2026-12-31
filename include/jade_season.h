#ifndef GUARD_JADE_SEASON_H
#define GUARD_JADE_SEASON_H

// Project Jade, goal 27: seasons (jade/docs/ROADMAP.md, G27-a to c).

enum JadeSeason
{
    JADE_SPRING,
    JADE_SUMMER, // Emerald's own look
    JADE_AUTUMN,
    JADE_WINTER,
    JADE_SEASON_COUNT,
};

#define JADE_SEASON_BADGES 2    // Badges per change, before the championship
#define JADE_SEASON_STEPS 15000 // steps per change, after it

enum JadeSeason JadeSeason_FromMonth(u32 month);
enum JadeSeason JadeSeason_GetCurrent(void); // by Badges and steps
void JadeSeason_GetCurrentForScript(void);    // special: VAR_RESULT = the current season
enum JadeSeason JadeSeason_GetShown(void);   // the one the loaded map is drawn in; changes when a map loads
void JadeSeason_OnStep(void);
void JadeSeason_FieldUpdate(void);
bool32 JadeSeason_ArePondsFrozen(void); // on this map: MB_POND_WATER and MB_PUDDLE are then MB_FROZEN_POND
bool32 JadeSeason_CanFishThroughIce(s32 x, s32 y);
void JadeSeason_MakeFishingHole(void); // in front of the player, if that is ice
void JadeSeason_CloseFishingHole(void);
void JadeSeason_OnMapLoad(void);
u32 JadeSeason_GetColor(enum JadeSeason season, u32 color);
struct Tileset;
void JadeSeason_LoadTreePalettes(const struct Tileset *secondary, bool32 unfadedOnly);
void JadeSeason_LoadTiles(const struct Tileset *tileset, u32 offset);
bool32 JadeSeason_ChangeMetatile(const u16 *tiles, u16 *changed, u32 metatileId, s32 x, s32 y);
bool32 JadeSeason_TreesNeedRedraw(void);
bool32 JadeSeason_TreeColourMovesAt(u32 metatileId, s32 x, s32 y);
u32 JadeSeason_GetMapWeather(u32 weather, bool32 isWarp); // the map's own, or the season's
u32 JadeSeason_PickWeather(enum JadeSeason season, u32 roll, bool32 isMorning); // roll: any number
struct MapHeader;
bool32 JadeSeason_CanMapHaveWeather(const struct MapHeader *header, u32 mapId); // by its own header; mapId: group << 8 | num
u32 JadeSeason_PickRealWeather(enum JadeSeason season, u32 roll); // never plain sunshine
u32 JadeSeason_PeekWeather(void); // here, when the next half hour of play starts; WEATHER_NONE: the place's own
bool32 JadeSeason_IsWeatherSeasonal(void); // the weather outside now
u32 JadeSeason_GetBattleWeather(void); // the overworld weather a battle starts with
bool32 JadeSeason_IsImportantTrainerClass(u32 trainerClass);
// Stage 5 (G27-g): a wild table's species in a season (area: WILD_AREA_LAND or WILD_AREA_WATER; others never change).
u32 JadeSeason_GetWildSpeciesAt(u32 species, u32 mapGroup, u32 mapNum, u32 area, enum JadeSeason season);
u32 JadeSeason_GetWildSpeciesHere(u32 species, u32 area); // on the current map, in the season it is drawn in
// Stage 6 (G27-h): Berries' favourite seasons (berryColor: BERRY_COLOR_*), by the current season.
enum JadeSeason JadeSeason_GetBerrySeason(u32 berryColor);
bool32 JadeSeason_IsBerryInSeason(u32 berryColor);
u32 JadeSeason_GetBerryStageMinutes(u32 minutes, u32 berryColor); // a quarter less in season
u32 JadeSeason_GetBerryYield(u32 yield, u32 berryColor);          // half again, rounded up, in season
const u8 *JadeSeason_GetName(enum JadeSeason season);
const u16 *JadeSeason_GetBattlePalette(u32 environment, const u16 *palette);
void JadeSeason_ApplyToPalettes(u32 offset, u32 count, bool32 unfadedOnly);

#endif // GUARD_JADE_SEASON_H

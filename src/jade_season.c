#include "global.h"
#include "jade_journey.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "sound.h"
#include "constants/battle.h"
#include "constants/map_groups.h"
#include "constants/trainers.h"
#include "constants/metatile_behaviors.h"
#include "constants/songs.h"
#include "field_camera.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "random.h"
#include "sprite.h"
#include "trig.h"
#include "constants/weather.h"
#include "jade_season.h"
#include "jade_soar.h"
#include "jade_storm_cave.h"
#include "jade_weather_tail.h"
#include "bg.h"
#include "tilesets.h"
#include "overworld.h"
#include "palette.h"
#include "rtc.h"
#include "siirtc.h"
#include "constants/rgb.h"
#include "wild_encounter.h"
#include "constants/berry.h"

// Project Jade, goal 27: seasons. The clock's date gives a new game its first season, every second Badge moves it on by
// one, and once the player is champion so do every 15,000 steps. Maps outdoors are drawn in the season's colours: the
// greens every Hoenn tileset shares are swapped as the palettes load, so new maps and tilesets follow by themselves.

EWRAM_DATA static u8 sShownSeason = JADE_SPRING;

static bool32 HasSeason(void);

#define HEX(c) RGB2GBA((((c) >> 16) & 0xFF), (((c) >> 8) & 0xFF), ((c) & 0xFF))

struct SeasonColor
{
    u16 summer;
    u16 others[3]; // spring, autumn, winter
};

#define COLOR(summer, spring, autumn, winter) {HEX(summer), {HEX(spring), HEX(autumn), HEX(winter)}}

static const struct SeasonColor sSeasonColors[] =
{
    // leaves, from light to dark: trees, tall grass, hedges, flowers
    COLOR(0xB4FF83, 0xDEFF94, 0xFFDE62, 0xFFFFFF),
    COLOR(0x83C562, 0x9CD55A, 0xF69C39, 0xCDDEEE),
    COLOR(0x398B31, 0x52A439, 0xC55229, 0x6A9CA4),
    COLOR(0x395200, 0x396218, 0x6A2918, 0x31526A),
    COLOR(0x4A5A08, 0x4A6A20, 0x7B3920, 0x426A7B), // the rustling grass's own
    COLOR(0x314100, 0x315210, 0x5A2010, 0x294A62),
    // ground: pale, plain, specks, shade
    COLOR(0xA4D5C5, 0xD5EEAC, 0xE6D58B, 0xFFFFFF),
    COLOR(0x73C5A4, 0x94D58B, 0xC5BD73, 0xDEE6F6),
    COLOR(0x41B483, 0x62BD6A, 0xA49C4A, 0xBDCDE6),
    COLOR(0x18A46A, 0x41A45A, 0x8B7B39, 0x9CB4D5),
    // Fallarbor, Routes 113 and 114
    COLOR(0xC5FF9C, 0xDEFF94, 0xFFDE62, 0xFFFFFF),
    COLOR(0x9CBD62, 0xA4CD5A, 0xE69C41, 0xCDDEEE),
    COLOR(0x738331, 0x6A9439, 0xB45A29, 0x7BA4AC),
    COLOR(0x4A5220, 0x416220, 0x6A3120, 0x395A6A),
    // Fortree
    COLOR(0xA4FF62, 0xDEFF83, 0xFFDE62, 0xF6FAFF),
    COLOR(0x4AD54A, 0x7BDE4A, 0xF69C39, 0xCDDEEE),
    COLOR(0x419C31, 0x52AC39, 0xC55229, 0x6A9CA4),
    COLOR(0xB4CD31, 0xBDDE4A, 0xEEB439, 0xDEE6F6),
    // Ever Grande City
    COLOR(0x5AA431, 0x73B441, 0xD57331, 0xA4C5CD),
    COLOR(0x416210, 0x417220, 0x7B3920, 0x416273),
    COLOR(0x62AC94, 0x83C57B, 0xB4A462, 0xC5D5E6),
    COLOR(0x31A473, 0x52AC5A, 0x948341, 0xA4BDD5),
    // Verdanturf Town, Slateport City, Safari Zone
    COLOR(0x9CFFBD, 0xDEFFA4, 0xFFEE9C, 0xFFFFFF),
    COLOR(0x7BDE9C, 0xACE67B, 0xE6CD73, 0xE6EEFF),
    COLOR(0x41A473, 0x5AAC52, 0x9C8B41, 0xA4B4D5),
    COLOR(0x18946A, 0x41945A, 0x83733A, 0x94ACCD),
    COLOR(0x399C5A, 0x52A44A, 0xA48B41, 0x9CB4D5),
    COLOR(0x94D5C5, 0xC5E6A4, 0xDECD83, 0xF6FAFF),
};

// The flowers on the ground share their reds with roofs, so they change by their place in the palette.
#define FLOWER_PALETTE 2
#define FLOWER_FIRST 9 // light petal, petal, dark petal

static const u16 sFlowerColors[3][3] = // spring, autumn, winter
{
    {HEX(0xFFD5E6), HEX(0xF68BB4), HEX(0xDE528B)},
    {HEX(0xFFEE9C), HEX(0xEEB439), HEX(0xC57B20)},
    {HEX(0xFFFFFF), HEX(0xCDDEEE), HEX(0x9CB4D5)},
};

static u32 GetOtherIndex(enum JadeSeason season) // the season's place in the tables above
{
    return season == JADE_SPRING ? 0 : season - 1;
}

enum JadeSeason JadeSeason_FromMonth(u32 month)
{
    return ((month + 12 - MONTH_MAR) % 12) / 3; // March is the first month of spring
}

static u32 GetChangesByBadges(void)
{
    u32 badges = 0;

    for (u32 flag = FLAG_BADGE01_GET; flag < FLAG_BADGE01_GET + NUM_BADGES; flag++)
    {
        if (FlagGet(flag))
            badges++;
    }
    return badges / JADE_SEASON_BADGES;
}

// The save holds the season without the Badges' changes, plus one, so that zero (an older save) means "not set yet".
enum JadeSeason JadeSeason_GetCurrent(void)
{
    u32 changes = GetChangesByBadges();

    if (gSaveBlock2Ptr->jadeSeasonBase == 0)
    {
        struct SiiRtcInfo rtc;
        u32 month;

        RtcGetInfo(&rtc);
        month = ConvertBcdToBinary(rtc.month);
        if (month < MONTH_JAN || month > MONTH_DEC)
            month = MONTH_JUN; // no working clock: Emerald's own look
        // A save from before seasons starts in the date's season too, whatever Badges it has.
        gSaveBlock2Ptr->jadeSeasonBase = (JadeSeason_FromMonth(month) + JADE_SEASON_COUNT * 2 - changes) % JADE_SEASON_COUNT + 1;
    }
    return (gSaveBlock2Ptr->jadeSeasonBase - 1 + changes) % JADE_SEASON_COUNT;
}

enum JadeSeason JadeSeason_GetShown(void)
{
    return sShownSeason;
}

void JadeSeason_OnStep(void)
{
    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return;
    if (++gSaveBlock2Ptr->jadeSeasonSteps < JADE_SEASON_STEPS)
        return;
    JadeSeason_GetCurrent(); // makes sure the base is set
    gSaveBlock2Ptr->jadeSeasonSteps = 0;
    gSaveBlock2Ptr->jadeSeasonBase = gSaveBlock2Ptr->jadeSeasonBase % JADE_SEASON_COUNT + 1;
    JadeSoar_OnSeasonChange(); // G19-r: the birds' cries can be heard again
}

// Not when walking over a map's edge: the two maps share half their palettes and would not match.
// Lakes that stay water in winter: Sootopolis's for the story, the Safari Zone's, and the one far below Mt. Pyre.
static bool32 HasFreezingPonds(void)
{
    switch (gSaveBlock1Ptr->location.mapGroup << 8 | (u8)gSaveBlock1Ptr->location.mapNum)
    {
    case MAP_SOOTOPOLIS_CITY:
    case MAP_MT_PYRE_SUMMIT:
    case MAP_SAFARI_ZONE_NORTHWEST:
    case MAP_SAFARI_ZONE_NORTH:
    case MAP_SAFARI_ZONE_SOUTHWEST:
    case MAP_SAFARI_ZONE_SOUTH:
    case MAP_SAFARI_ZONE_NORTHEAST:
    case MAP_SAFARI_ZONE_SOUTHEAST:
        return FALSE;
    case MAP_PETALBURG_CITY:
        // user 2026-12-31: the pond walked round the gym triggers before the player met Dad; it stays water until then
        if (VarGet(VAR_PETALBURG_CITY_STATE) == 0)
            return FALSE;
        break;
    }
    return gMapHeader.mapLayout->primaryTileset == &gTileset_General;
}

bool32 JadeSeason_ArePondsFrozen(void)
{
    return sShownSeason == JADE_WINTER && HasSeason() && HasFreezingPonds();
}

enum
{
    NOT_ON_POND,
    ON_ICE,
    SURFING_ON_POND,
};

// By the player's height, which a save keeps: on the water it is the water's.
static u32 GetPlayerPondState(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 behavior;

    if (layout == NULL || layout->isFrlg || !HasFreezingPonds() || x < 0 || y < 0 || x >= layout->width || y >= layout->height)
        return NOT_ON_POND;
    behavior = GetAttributeByMetatileIdAndMapLayout(layout->map[x + y * layout->width] & MAPGRID_METATILE_ID_MASK, METATILE_ATTRIBUTE_BEHAVIOR, FALSE);
    if (behavior != MB_POND_WATER && behavior != MB_BRIDGE_OVER_POND_LOW && behavior != MB_BRIDGE_OVER_POND_MED && behavior != MB_BRIDGE_OVER_POND_HIGH)
        return NOT_ON_POND;
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (!gObjectEvents[i].active || !gObjectEvents[i].isPlayer)
            continue;
        if (gObjectEvents[i].currentElevation == ELEVATION_SURF)
            return SURFING_ON_POND;
        return behavior == MB_POND_WATER || gObjectEvents[i].currentElevation == ELEVATION_DEFAULT ? ON_ICE : NOT_ON_POND; // else on the bridge
    }
    return NOT_ON_POND;
}

static void BuildTreeAnchors(void);

void JadeSeason_OnMapLoad(void)
{
    BuildTreeAnchors(); // once, behind the load's fade, not in the first crossing
    sShownSeason = JadeSeason_GetCurrent();
    // A map also loads after a battle or a menu and when a save is continued. The ice cannot melt under the player then, nor
    // the pond freeze around their Pokémon: the season waits for the next map.
    switch (GetPlayerPondState())
    {
    case ON_ICE:
        sShownSeason = JADE_WINTER;
        break;
    case SURFING_ON_POND:
        if (sShownSeason == JADE_WINTER)
            sShownSeason = JADE_AUTUMN;
        break;
    }
    if (HasSeason())
        JadeJourney_OnSeasonShown(sShownSeason); // Project Jade (goal 33)
}

// The table sorted by its summer colour (stable: the first of equal ones wins, as in the table), built on first use.
// A map's palettes look up every colour, and walking over a map's edge does so in the middle of the crossing.
EWRAM_DATA static u8 sSeasonColorOrder[ARRAY_COUNT(sSeasonColors)] = {0};
EWRAM_DATA static bool8 sSeasonColorOrderReady = FALSE;

static void SortSeasonColors(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sSeasonColors); i++)
    {
        u32 j = i;

        while (j > 0 && sSeasonColors[sSeasonColorOrder[j - 1]].summer > sSeasonColors[i].summer)
        {
            sSeasonColorOrder[j] = sSeasonColorOrder[j - 1];
            j--;
        }
        sSeasonColorOrder[j] = i;
    }
    sSeasonColorOrderReady = TRUE;
}

u32 JadeSeason_GetColor(enum JadeSeason season, u32 color)
{
    u32 low = 0, high = ARRAY_COUNT(sSeasonColors);

    if (season == JADE_SUMMER)
        return color;
    if (!sSeasonColorOrderReady)
        SortSeasonColors();
    while (low < high) // the first entry not below the colour
    {
        u32 mid = (low + high) / 2;

        if (sSeasonColors[sSeasonColorOrder[mid]].summer < color)
            low = mid + 1;
        else
            high = mid;
    }
    if (low < ARRAY_COUNT(sSeasonColors) && sSeasonColors[sSeasonColorOrder[low]].summer == color)
        return sSeasonColors[sSeasonColorOrder[low]].others[GetOtherIndex(season)];
    return color;
}

static bool32 HasSeason(void)
{
    return sShownSeason != JADE_SUMMER && gMapHeader.mapType != MAP_TYPE_UNDERWATER && IsMapTypeOutdoors(gMapHeader.mapType);
}

void JadeSeason_ApplyToPalettes(u32 offset, u32 count, bool32 unfadedOnly)
{
    if (!HasSeason())
        return;
    for (u32 i = offset; i < offset + count; i++)
    {
        u32 flower = i - (BG_PLTT_ID(FLOWER_PALETTE) + FLOWER_FIRST);

        if (flower < ARRAY_COUNT(sFlowerColors[0]))
        {
            gPlttBufferUnfaded[i] = sFlowerColors[GetOtherIndex(sShownSeason)][flower];
            if (!unfadedOnly)
                gPlttBufferFaded[i] = gPlttBufferUnfaded[i];
            continue;
        }
        gPlttBufferUnfaded[i] = JadeSeason_GetColor(sShownSeason, gPlttBufferUnfaded[i]);
        if (!unfadedOnly)
            gPlttBufferFaded[i] = JadeSeason_GetColor(sShownSeason, gPlttBufferFaded[i]);
    }
}

// Trees in more than one colour. Every tree of the general tileset is drawn with palette 2, which it shares with the grass.
// Some trees get another palette instead: 12 is free in every tileset with these trees, a second one in some of them.
#define TREE_PALETTE 2
#define TREE_ALT_PALETTE 12
#define NO_PALETTE 0 // never a second one

EWRAM_DATA static u8 sSecondTreePalette = 0; // for the third colour
EWRAM_DATA static bool8 sTreesNeedRedraw = FALSE;

static const u16 sTreeColors[3][2][4] = // spring, autumn, winter; light leaf to outline
{
    {
        {HEX(0xFFEEF6), HEX(0xFFB4CD), HEX(0xDE7B9C), HEX(0x834A5A)},
        {HEX(0xFFF6FA), HEX(0xFFCDDE), HEX(0xE694B4), HEX(0x945A6A)},
    },
    {
        {HEX(0xFF9C62), HEX(0xDE5231), HEX(0x9C2929), HEX(0x521820)},
        {HEX(0xFFEE83), HEX(0xE6C541), HEX(0xAC8329), HEX(0x624A18)},
    },
    {
        {HEX(0xFFFFFF), HEX(0xDEE6F6), HEX(0x5A8B83), HEX(0x294A52)},
        {HEX(0xFFFFFF), HEX(0xCDDEEE), HEX(0x7B9CAC), HEX(0x394A62)},
    },
};

// Ice: the plain water tile in the second tree palette, and glints and shade on free tiles. These three colours are the ones no
// tree uses (seasons_gfx.py check).
#define WATER_TILE 286
#define WATER_SHADE_TILE 270
#define ICE_COLOR 9
#define ICE_SHADE_COLOR 10
#define ICE_GLINT_COLOR 5

static u32 FindSecondTreePalette(const struct Tileset *secondary)
{
    if (secondary == &gTileset_Petalburg || secondary == &gTileset_Lilycove || secondary == &gTileset_Dewford
     || secondary == &gTileset_Sootopolis)
        return 11;
    if (secondary == &gTileset_Rustboro)
        return 6;
    return NO_PALETTE;
}

static void LoadTreePalette(u32 palette, const u16 *leaves, bool32 unfadedOnly)
{
    for (u32 i = 0; i < 16; i++)
    {
        u16 color = gPlttBufferUnfaded[BG_PLTT_ID(TREE_PALETTE) + i];

        if (i >= 1 && i <= 4)
            color = leaves[i - 1];
        else if (sShownSeason == JADE_WINTER && i == ICE_COLOR)
            color = HEX(0xB4DEF6);
        else if (sShownSeason == JADE_WINTER && i == ICE_SHADE_COLOR)
            color = HEX(0x7BA4C5);
        else if (sShownSeason == JADE_WINTER && i == ICE_GLINT_COLOR)
            color = HEX(0xE6F6FF);
        gPlttBufferUnfaded[BG_PLTT_ID(palette) + i] = color;
        if (!unfadedOnly)
            gPlttBufferFaded[BG_PLTT_ID(palette) + i] = color;
    }
}

// After the secondary tileset's palettes, which fill these two with colours nothing uses.
void JadeSeason_LoadTreePalettes(const struct Tileset *secondary, bool32 unfadedOnly)
{
    u32 second = FindSecondTreePalette(secondary);

    // Only walking over a map's edge (palettes for Unfaded only) leaves trees in view drawn for the old one: a map
    // loaded by a warp is drawn whole afterwards, and a flag left over from it redrew trees at the next crossing.
    sTreesNeedRedraw = (second != sSecondTreePalette) && unfadedOnly;
    sSecondTreePalette = second;
    if (!HasSeason() || secondary == NULL || !secondary->isSecondary
     || secondary == &gTileset_BattleFrontierOutsideWest || secondary == &gTileset_BattleFrontierOutsideEast)
        return;
    LoadTreePalette(TREE_ALT_PALETTE, sTreeColors[GetOtherIndex(sShownSeason)][0], unfadedOnly);
    if (second != NO_PALETTE)
        LoadTreePalette(second, sTreeColors[GetOtherIndex(sShownSeason)][1], unfadedOnly);
}

// Walking over a map's edge can move the third colour to another palette while trees drawn with the old one are in view.
bool32 JadeSeason_TreesNeedRedraw(void)
{
    bool32 redraw = sTreesNeedRedraw && HasSeason();

    sTreesNeedRedraw = FALSE;
    return redraw;
}

struct SeasonTileRun
{
    u16 first;
    u16 count;
};

struct SeasonTileset
{
    const struct Tileset *tileset;
    const u32 *tiles;
    const struct SeasonTileRun *runs;
    u32 runCount;
};

#include "data/jade_seasons_gfx.h"

#define TILE_WORDS (TILE_SIZE_4BPP / sizeof(u32))

// Copied after the tileset itself: both wait in the same queue.
void JadeSeason_LoadTiles(const struct Tileset *tileset, u32 offset)
{
    if (!HasSeason())
        return;
    if (tileset == &gTileset_General && sShownSeason != JADE_WINTER)
        LoadBgTiles(2, sShownSeason == JADE_SPRING ? sLitterTiles_Spring : sLitterTiles_Autumn, sizeof(sLitterTiles_Spring), offset + LITTER_TILE);
    if (sShownSeason != JADE_WINTER)
        return;
    if (tileset == &gTileset_General)
        LoadBgTiles(2, sIceTiles, sizeof(sIceTiles), offset + LITTER_TILE); // the same free tiles as the other seasons' litter
    for (u32 i = 0; i < ARRAY_COUNT(sSnowTilesets); i++)
    {
        const u32 *tiles = sSnowTilesets[i].tiles;

        if (sSnowTilesets[i].tileset != tileset)
            continue;
        for (u32 j = 0; j < sSnowTilesets[i].runCount; j++)
        {
            const struct SeasonTileRun *run = &sSnowTilesets[i].runs[j];

            LoadBgTiles(2, tiles, run->count * TILE_SIZE_4BPP, offset + run->first);
            tiles += run->count * TILE_WORDS;
        }
    }
}

// Which part of a tree a tile of the general tileset shows, as the way from its metatile to the crown's left one.
enum TreePart
{
    NOT_TREE,
    CROWN_LEFT,
    CROWN_RIGHT,
    FOOT_LEFT,
    FOOT_RIGHT,
    TIP_LEFT, // the top of the tree below, over the foot of this one or over the ground
    TIP_RIGHT,
};

// By tile number. A table, because every tile of every metatile that scrolls into view is looked up.
static const u8 sTreeParts[] =
{
    [8] = CROWN_LEFT, [9] = CROWN_LEFT, [24] = CROWN_LEFT, [25] = CROWN_LEFT, [384] = CROWN_LEFT, [400] = CROWN_LEFT,
    [10] = CROWN_RIGHT, [11] = CROWN_RIGHT, [27] = CROWN_RIGHT, [385] = CROWN_RIGHT, [401] = CROWN_RIGHT,
    [40] = FOOT_LEFT, [41] = FOOT_LEFT, [56] = FOOT_LEFT, [57] = FOOT_LEFT, [416] = FOOT_LEFT, [418] = FOOT_LEFT, [419] = FOOT_LEFT,
    [43] = FOOT_RIGHT, [59] = FOOT_RIGHT, [417] = FOOT_RIGHT, [420] = FOOT_RIGHT, [421] = FOOT_RIGHT,
    [204] = TIP_LEFT,
    [205] = TIP_RIGHT,
};

static u32 GetTreePart(u32 tile)
{
    u32 number = tile & 0x3FF;

    if (tile >> 12 != TREE_PALETTE || number >= ARRAY_COUNT(sTreeParts))
        return NOT_TREE;
    if ((tile & 0x400) && (number == 25 || number == 41 || number == 57)) // these are the right half when flipped
        return sTreeParts[number] + 1;
    return sTreeParts[number];
}


// A number for a place that is the same seen from its own map and from the maps next to it.
static u32 HashPlace(s32 x, s32 y)
{
    s32 width = gMapHeader.mapLayout->width, height = gMapHeader.mapLayout->height;
    u32 map = gSaveBlock1Ptr->location.mapGroup << 8 | (u8)gSaveBlock1Ptr->location.mapNum;
    u32 hash;

    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    if ((x < 0 || y < 0 || x >= width || y >= height) && gMapHeader.connections != NULL)
    {
        for (s32 i = 0; i < gMapHeader.connections->count; i++)
        {
            const struct MapConnection *connection = &gMapHeader.connections->connections[i];
            const struct MapLayout *layout;
            s32 thereX = x, thereY = y;

            if (connection->direction < CONNECTION_SOUTH || connection->direction > CONNECTION_EAST)
                continue;
            layout = GetMapHeaderFromConnection(connection)->mapLayout;
            switch (connection->direction)
            {
            case CONNECTION_SOUTH: thereX -= connection->offset; thereY -= height; break;
            case CONNECTION_NORTH: thereX -= connection->offset; thereY += layout->height; break;
            case CONNECTION_WEST:  thereX += layout->width; thereY -= connection->offset; break;
            default:               thereX -= width; thereY -= connection->offset; break;
            }
            if (thereX >= 0 && thereY >= 0 && thereX < layout->width && thereY < layout->height)
            {
                x = thereX;
                y = thereY;
                map = connection->mapGroup << 8 | connection->mapNum;
                break;
            }
        }
    }
    hash = (x + 64) * 0x9E3779B1 ^ (y + 64) * 0x85EBCA77 ^ map * 0xC2B2AE3D;
    hash ^= hash >> 15;
    hash *= 0x2C1B3C6D;
    return hash ^ hash >> 13;
}

// n % 10 without a division: Thumb code has none, and the library's took most of the ~3,200 cycles a tree's metatile
// cost to draw (user 2026-12-31: slow-down walking over a map's edge, which redraws the trees in view). Checked equal
// to n % 10 for all 2^32 values (Hacker's Delight, divu10), so every tree keeps its colour.
static inline u32 Mod10(u32 n)
{
    u32 q = (n >> 1) + (n >> 2);
    u32 r;

    q += q >> 4;
    q += q >> 8;
    q += q >> 16;
    q >>= 3;
    r = n - q * 10;
    return r > 9 ? r - 10 : r;
}

static u32 GetTreePalette(s32 x, s32 y)
{
    u32 pick = Mod10(HashPlace(x, y));

    if (pick < 4)
        return TREE_PALETTE;
    if (pick < 7 || sSecondTreePalette == NO_PALETTE)
        return pick < 8 ? TREE_ALT_PALETTE : TREE_PALETTE;
    return sSecondTreePalette;
}

// The trees each metatile of the general tileset shows, as a bit per place of the tree (its left crown's metatile) from
// the metatile: its own (0,0) or (-1,0) or the one above (0,-1) (-1,-1), or the tip of the tree below (0,+1) (-1,+1).
// Worked out on the first map load, behind its fade.
static const s8 sTreeAnchorOffsets[][2] = {{0, 0}, {-1, 0}, {0, -1}, {-1, -1}, {0, 1}, {-1, 1}};
EWRAM_DATA static u8 sTreeAnchors[NUM_METATILES_IN_PRIMARY] = {0};
EWRAM_DATA static bool8 sTreeAnchorsReady = FALSE;

static void BuildTreeAnchors(void)
{
    if (sTreeAnchorsReady)
        return;
    for (u32 id = 0; id < NUM_METATILES_IN_PRIMARY; id++)
    {
        for (u32 i = 0; i < NUM_TILES_PER_METATILE; i++)
        {
            u32 part = GetTreePart(gTileset_General.metatiles[id * NUM_TILES_PER_METATILE + i]);
            s32 dx, dy;

            if (part == NOT_TREE)
                continue;
            dx = -(part == CROWN_RIGHT || part == FOOT_RIGHT || part == TIP_RIGHT);
            dy = -(part == FOOT_LEFT || part == FOOT_RIGHT) + (part == TIP_LEFT || part == TIP_RIGHT);
            for (u32 k = 0; k < ARRAY_COUNT(sTreeAnchorOffsets); k++)
            {
                if (sTreeAnchorOffsets[k][0] == dx && sTreeAnchorOffsets[k][1] == dy)
                    sTreeAnchors[id] |= 1 << k;
            }
        }
    }
    sTreeAnchorsReady = TRUE;
}

// Whether a tree shown by the metatile at x, y changes colour when the third colour moves to another palette (or comes
// or goes): those picked 7 to 9 of 10 (GetTreePalette). Only their metatiles are drawn again (field_camera.c); redrawing
// the whole view took about 1M cycles (user 2026-12-31: slow-down walking over a map's edge).
bool32 JadeSeason_TreeColourMovesAt(u32 metatileId, s32 x, s32 y)
{
    u32 anchors;

    if (metatileId >= NUM_METATILES_IN_PRIMARY || gMapHeader.mapLayout->primaryTileset != &gTileset_General)
        return FALSE;
    BuildTreeAnchors();
    anchors = sTreeAnchors[metatileId];
    for (u32 k = 0; anchors != 0; k++, anchors >>= 1)
    {
        if ((anchors & 1) && Mod10(HashPlace(x + sTreeAnchorOffsets[k][0], y + sTreeAnchorOffsets[k][1])) >= 7)
            return TRUE;
    }
    return FALSE;
}

#define GROUND_METATILE 1 // plain grass

static bool32 IsTreeAt(s32 x, s32 y)
{
    u32 metatileId = MapGridGetMetatileIdAt(x, y);

    return metatileId >= 468 && metatileId <= 487 && GetTreePart(gTileset_General.metatiles[metatileId * NUM_TILES_PER_METATILE]) != NOT_TREE;
}

// The glints run from tile to tile along the diagonals, in stretches; x and y count tiles.
static bool32 HasGlint(s32 x, s32 y)
{
    return (x + y) % 6 == 0 && (u32)(x - y + (x + y) / 6 * 10 + 1024) % 28 < 18;
}

static u32 GetIceTile(s32 x, s32 y)
{
    if (HasGlint(x, y))
        return LITTER_TILE;
    if (HasGlint(x - 1, y) && HasGlint(x, y - 1))
        return LITTER_TILE + 1;
    if (HasGlint(x + 1, y) && HasGlint(x, y + 1))
        return LITTER_TILE + 2;
    if (HasGlint(x - 1, y - 1))
        return LITTER_TILE + 3;
    return WATER_TILE;
}

// The season's own tiles for one metatile of the map. FALSE: draw it as it is.
bool32 JadeSeason_ChangeMetatile(const u16 *tiles, u16 *changed, u32 metatileId, s32 x, s32 y)
{
    bool32 isChanged = FALSE;

    // The palettes of the last two trees met: a metatile's two layers can show two trees (a crown, and the tip of the
    // tree below), and their tiles alternate.
    s32 treeX[2] = {0}, treeY[2] = {0};
    u32 treePalette[2] = {NO_PALETTE, NO_PALETTE};

    if (!HasSeason() || gMapHeader.mapLayout->primaryTileset != &gTileset_General)
        return FALSE;
    for (u32 i = 0; i < NUM_TILES_PER_METATILE; i++)
        changed[i] = tiles[i];
    if (metatileId == GROUND_METATILE)
    {
        u32 hash, chance = 1;

        if (sShownSeason == JADE_WINTER)
            return FALSE;
        hash = HashPlace(x, y);
        for (u32 i = 0; i < 4; i++) // the chance is 1 of 8 for each quarter, 3 of 8 beside a tree; trees are looked for only if it matters
        {
            u32 roll = (hash >> (i * 5)) & 7;

            if (roll != 1 && roll != 2)
                continue;
            if (IsTreeAt(x, y - 1) || IsTreeAt(x - 1, y) || IsTreeAt(x + 1, y))
                chance = 3;
            break;
        }
        for (u32 i = 0; i < 4; i++, hash >>= 5)
        {
            if ((hash & 7) >= chance)
                continue;
            changed[i] = TREE_PALETTE << 12 | (LITTER_TILE + ((hash >> 3) & 3));
            isChanged = TRUE;
        }
        return isChanged;
    }
    if (JadeSeason_ArePondsFrozen())
    {
        u32 behavior = GetAttributeByMetatileIdAndMapLayout(metatileId, METATILE_ATTRIBUTE_BEHAVIOR, FALSE);

        for (u32 i = 0; i < 4 && (behavior == MB_POND_WATER || behavior == MB_PUDDLE); i++) // the upper layer, banks and plants, stays
        {
            u32 tile = tiles[i] & 0x3FF;

            if (tile == WATER_SHADE_TILE)
                changed[i] = TREE_ALT_PALETTE << 12 | (LITTER_TILE + 4);
            else if (tile == WATER_TILE || behavior == MB_POND_WATER) // Route 104's waves are tiles of their own; puddles can lie in grass
                changed[i] = TREE_ALT_PALETTE << 12 | GetIceTile(x * 2 + i % 2, y * 2 + i / 2);
            isChanged = TRUE;
        }
    }
    for (u32 i = 0; i < NUM_TILES_PER_METATILE; i++)
    {
        u32 part = GetTreePart(tiles[i]);
        s32 atX, atY;

        if (part == NOT_TREE)
            continue;
        atX = x - (part == CROWN_RIGHT || part == FOOT_RIGHT || part == TIP_RIGHT);
        atY = y - (part == FOOT_LEFT || part == FOOT_RIGHT) + (part == TIP_LEFT || part == TIP_RIGHT);
        if (treePalette[0] == NO_PALETTE || atX != treeX[0] || atY != treeY[0])
        {
            if (treePalette[1] != NO_PALETTE && atX == treeX[1] && atY == treeY[1])
            {
                s32 swapX = treeX[0], swapY = treeY[0];
                u32 swapPalette = treePalette[0];

                treeX[0] = treeX[1];
                treeY[0] = treeY[1];
                treePalette[0] = treePalette[1];
                treeX[1] = swapX;
                treeY[1] = swapY;
                treePalette[1] = swapPalette;
            }
            else
            {
                treeX[1] = treeX[0];
                treeY[1] = treeY[0];
                treePalette[1] = treePalette[0];
                treeX[0] = atX;
                treeY[0] = atY;
                treePalette[0] = GetTreePalette(atX, atY);
            }
        }
        if (treePalette[0] != TREE_PALETTE)
        {
            changed[i] = (tiles[i] & 0xFFF) | treePalette[0] << 12;
            isChanged = TRUE;
        }
    }
    return isChanged;
}

// Petals, leaves and snowflakes in the air, on clear days: real weather has its own look. They use the weather sprites'
// palette, whose colours 10 and 11 nothing else needs (9 is the shadow under people), and the sprite slots nobody asks for.
#define DRIFT_COLOR 10
#define DRIFT_INTERVAL 16 // frames between two new ones

static const u16 sDriftColors[3][2] = // spring, autumn, winter
{
    {HEX(0xFFB4CD), HEX(0xDE7B9C)},
    {HEX(0xEE8431), HEX(0xA43920)},
    {HEX(0xCDDEEE), HEX(0x9CB4D5)},
};

static const u8 sDriftCounts[3] = {7, 7, 14};

static const struct SpriteFrameImage sDriftImages[] =
{
    {sDriftTiles_Spring, TILE_SIZE_4BPP},
    {&sDriftTiles_Spring[TILE_WORDS], TILE_SIZE_4BPP},
    {sDriftTiles_Autumn, TILE_SIZE_4BPP},
    {&sDriftTiles_Autumn[TILE_WORDS], TILE_SIZE_4BPP},
    {sDriftTiles_Winter, TILE_SIZE_4BPP},
    {&sDriftTiles_Winter[TILE_WORDS], TILE_SIZE_4BPP},
};

static const union AnimCmd sDriftAnim_Petal[] = {ANIMCMD_FRAME(0, 24), ANIMCMD_FRAME(1, 24), ANIMCMD_JUMP(0)};
static const union AnimCmd sDriftAnim_Leaf[] = {ANIMCMD_FRAME(2, 20), ANIMCMD_FRAME(3, 20), ANIMCMD_JUMP(0)};
static const union AnimCmd sDriftAnim_SmallFlake[] = {ANIMCMD_FRAME(4, 32), ANIMCMD_END};
static const union AnimCmd sDriftAnim_BigFlake[] = {ANIMCMD_FRAME(5, 32), ANIMCMD_END};

static const union AnimCmd *const sDriftAnims[] =
{
    sDriftAnim_Petal,
    sDriftAnim_Leaf,
    sDriftAnim_SmallFlake,
    sDriftAnim_BigFlake,
};

static const struct OamData sDriftOam =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 1,
};

static void SpriteCB_Drift(struct Sprite *sprite);

static const struct SpriteTemplate sDriftTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_WEATHER,
    .oam = &sDriftOam,
    .anims = sDriftAnims,
    .images = sDriftImages,
    .callback = SpriteCB_Drift,
};

#define sFall   data[0] // what is left of a pixel, in 128ths
#define sSpeed  data[1]
#define sWave   data[2]
#define sDrift  data[3] // the same, sideways
#define sWind   data[4]

static void SpriteCB_Drift(struct Sprite *sprite)
{
    s32 left;

    sprite->sFall += sprite->sSpeed;
    sprite->y += sprite->sFall / 128;
    sprite->sFall %= 128;
    sprite->sDrift += sprite->sWind;
    sprite->x += sprite->sDrift / 128;
    sprite->sDrift %= 128;
    sprite->sWave = (sprite->sWave + 2) & 0xFF;
    sprite->x2 = gSineTable[sprite->sWave] / (sShownSeason == JADE_WINTER ? 64 : 24);

    left = sprite->x + gSpriteCoordOffsetX; // the player's walking moves them past the screen's sides: in again across
    if (left < -12)
        sprite->x += 264;
    else if (left > 252)
        sprite->x -= 264;
    if (sprite->y + gSpriteCoordOffsetY > DISPLAY_HEIGHT + 8 || sprite->y + gSpriteCoordOffsetY < -24)
        DestroySprite(sprite);
}

static void CreateDrift(u32 season)
{
    u32 spriteId = CreateSpriteAtEndUnchecked(&sDriftTemplate, Random2() % DISPLAY_WIDTH - gSpriteCoordOffsetX, -8 - gSpriteCoordOffsetY, 78);
    struct Sprite *sprite;

    if (spriteId >= MAX_SPRITES)
        return;
    sprite = &gSprites[spriteId];
    sprite->coordOffsetEnabled = TRUE;
    sprite->sSpeed = 48 + Random2() % 48;
    sprite->sWave = Random2() & 0xFF;
    sprite->sWind = season == 2 ? 0 : -(16 + Random2() % 32);
    StartSpriteAnim(sprite, season == 2 ? 2 + (Random2() & 1) : season);
}

static bool32 IsSkyClear(void)
{
    u32 weather = GetCurrentWeather();

    return weather == WEATHER_NONE || weather == WEATHER_SUNNY || weather == WEATHER_SUNNY_CLOUDS || weather == WEATHER_SHADE;
}

void JadeSeason_FieldUpdate(void)
{
    u32 season, palette, count = 0;

    if (gMain.vblankCounter1 % DRIFT_INTERVAL != 0 || !HasSeason() || gPaletteFade.active || !IsSkyClear())
        return;
    palette = IndexOfSpritePaletteTag(PALTAG_WEATHER);
    if (palette == 0xFF)
        return;
    season = GetOtherIndex(sShownSeason);
    if (gPlttBufferUnfaded[OBJ_PLTT_ID(palette) + DRIFT_COLOR] != sDriftColors[season][0])
    {
        CpuCopy16(sDriftColors[season], &gPlttBufferUnfaded[OBJ_PLTT_ID(palette) + DRIFT_COLOR], sizeof(sDriftColors[season]));
        UpdateSpritePaletteWithWeather(palette, FALSE);
    }
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_Drift)
            count++;
    }
    if (count < sDriftCounts[season])
        CreateDrift(season);
}

// Ice fishing: a round hole in front of the player while the rod is out, in the weather sprites' palette too. Sideways it lies
// beside the player's feet, and a line runs down to it from the rod's tip.
#define HOLE_TILES (8 * TILE_SIZE_4BPP)

enum
{
    HOLE_SMALL,
    HOLE_FULL,
    HOLE_LINE,      // for the rod's frame 3 (sAnim_TakeOutRodWest)
    HOLE_LONG_LINE, // for its frame 2
};

static const struct SpriteFrameImage sHoleImages[] =
{
    [HOLE_SMALL] = {sHoleTiles_Small, HOLE_TILES},
    [HOLE_FULL] = {sHoleTiles_Full, HOLE_TILES},
    [HOLE_LINE] = {sHoleTiles_Line, HOLE_TILES},
    [HOLE_LONG_LINE] = {sHoleTiles_LongLine, HOLE_TILES},
};

static const union AnimCmd sHoleAnim_Small[] = {ANIMCMD_FRAME(HOLE_SMALL, 8), ANIMCMD_END};
static const union AnimCmd sHoleAnim_Full[] = {ANIMCMD_FRAME(HOLE_FULL, 8), ANIMCMD_END};
static const union AnimCmd sHoleAnim_Line[] = {ANIMCMD_FRAME(HOLE_LINE, 8), ANIMCMD_END};
static const union AnimCmd sHoleAnim_LongLine[] = {ANIMCMD_FRAME(HOLE_LONG_LINE, 8), ANIMCMD_END};

static const union AnimCmd *const sHoleAnims[] =
{
    [HOLE_SMALL] = sHoleAnim_Small,
    [HOLE_FULL] = sHoleAnim_Full,
    [HOLE_LINE] = sHoleAnim_Line,
    [HOLE_LONG_LINE] = sHoleAnim_LongLine,
};

static const struct OamData sHoleOam =
{
    .shape = SPRITE_SHAPE(16x32),
    .size = SPRITE_SIZE(16x32),
    .priority = 3, // on the ice, under everything that stands on it
};

#define sTimer    data[0]
#define sSideways data[1]

static void SpriteCB_Hole(struct Sprite *sprite)
{
    const struct Sprite *player = &gSprites[gPlayerAvatar.spriteId];
    const union AnimCmd *cmd = &player->anims[player->animNum][player->animCmdIndex];

    if (sprite->sTimer < 8)
    {
        sprite->sTimer++;
        return;
    }
    if (cmd->type == -1) // the end: the frame before it stays
        cmd--;
    if (!sprite->sSideways)
        StartSpriteAnimIfDifferent(sprite, HOLE_FULL);
    else if (cmd->type >= 0)
        StartSpriteAnimIfDifferent(sprite, cmd->type == 3 ? HOLE_LINE : cmd->type == 2 ? HOLE_LONG_LINE : HOLE_FULL);
}

static const struct SpriteTemplate sHoleTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_WEATHER,
    .oam = &sHoleOam,
    .anims = sHoleAnims,
    .images = sHoleImages,
    .callback = SpriteCB_Hole,
};

static bool32 IsFrozenPondAt(s32 x, s32 y) // not a puddle
{
    return MapGridGetMetatileBehaviorAt(x, y) == MB_FROZEN_POND
        && GetAttributeByMetatileIdAndMapLayout(MapGridGetMetatileIdAt(x, y), METATILE_ATTRIBUTE_BEHAVIOR, FALSE) == MB_POND_WATER;
}

bool32 JadeSeason_CanFishThroughIce(s32 x, s32 y)
{
    return IsFrozenPondAt(x, y) && MapGridGetCollisionAt(x, y) == 0 && GetObjectEventIdByXY(x, y) == OBJECT_EVENTS_COUNT;
}

void JadeSeason_MakeFishingHole(void)
{
    s16 x, y, screenX, screenY;
    u32 spriteId;
    enum Direction direction = GetPlayerFacingDirection();
    bool32 sideways = direction == DIR_WEST || direction == DIR_EAST;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) || !IsFrozenPondAt(x, y))
        return;
    PlaySE(SE_ICE_BREAK);
    if (IndexOfSpritePaletteTag(PALTAG_WEATHER) == 0xFF)
        return;
    SetSpritePosToMapCoords(x, y, &screenX, &screenY);
    spriteId = CreateSpriteAtEndUnchecked(&sHoleTemplate, screenX + (direction == DIR_WEST ? 5 : direction == DIR_EAST ? 11 : 8), screenY + (sideways ? 6 : 1), 0xFE); // the hole is 7 pixels below the picture's middle
    if (spriteId >= MAX_SPRITES)
        return;
    gSprites[spriteId].coordOffsetEnabled = TRUE;
    gSprites[spriteId].sSideways = sideways;
    gSprites[spriteId].hFlip = direction == DIR_EAST;
}

void JadeSeason_CloseFishingHole(void)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].anims == sHoleAnims)
            DestroySprite(&gSprites[i]);
    }
}

// Weather (stage 4). A town or route whose own weather is plain sunshine has the season's about one time in three. It is drawn
// anew for every half hour of play, and changes when the player enters a map.
#define WEATHER_CHANCE 3 // one in

bool32 JadeSeason_CanMapHaveWeather(const struct MapHeader *header, u32 mapId) // mapId: group << 8 | num
{
    if (header->weather != WEATHER_SUNNY || !IsMapTypeOutdoors(header->mapType) || header->mapLayout == NULL || header->mapLayout->isFrlg)
        return FALSE;
    switch (mapId)
    {
    case MAP_ROUTE111: // the desert
    case MAP_ROUTE113: // the ash
    case MAP_ROUTE119: // their own rain
    case MAP_ROUTE120:
    case MAP_ROUTE123:
    case MAP_SOOTOPOLIS_CITY: // the story's
        return FALSE;
    }
    return TRUE;
}

static u32 GetCurrentMapId(void)
{
    u32 mapId = gSaveBlock1Ptr->location.mapGroup << 8 | (u8)gSaveBlock1Ptr->location.mapNum;

    // The park entrance west of Littleroot and the park are part of the town: they share its weather, so it doesn't
    // change over the entrance's edge (user's report, 2026-12-30)
    if (mapId == MAP_LITTLEROOT_PARK_ENTRANCE || mapId == MAP_LITTLEROOT_PARK)
        return MAP_LITTLEROOT_TOWN;
    // The groves behind the Secret Power bushes have their route's weather (G3-p)
    if (mapId == MAP_ROUTE117_THICKET_HOLLOW)
        return MAP_ROUTE117;
    if (mapId == MAP_ROUTE119_SUN_GLADE)
        return MAP_ROUTE119;
    if (mapId == MAP_ROUTE123_OLD_ORCHARD)
        return MAP_ROUTE123;
    if (mapId == MAP_ROUTE115_PADDOCK_DEN)
        return MAP_ROUTE115;
    if (mapId == MAP_ROUTE118_HONEY_CLEARING)
        return MAP_ROUTE118;
    if (mapId == MAP_ROUTE121_WET_HOLLOW)
        return MAP_ROUTE121;
    return mapId;
}

static bool32 CanHaveSeasonWeather(void)
{
    if (VarGet(VAR_ABNORMAL_WEATHER_LOCATION) != ABNORMAL_WEATHER_NONE) // Terra Cave's drought or Marine Cave's downpour is somewhere
        return FALSE;
    return JadeSeason_CanMapHaveWeather(&gMapHeader, GetCurrentMapId());
}

u32 JadeSeason_PickWeather(enum JadeSeason season, u32 roll, bool32 isMorning)
{
    u32 kind;

    if (roll % WEATHER_CHANCE != 0)
        return WEATHER_SUNNY;
    kind = roll / WEATHER_CHANCE % 6;
    switch (season)
    {
    case JADE_SPRING:
        return kind < 3 && isMorning ? WEATHER_FOG_HORIZONTAL : WEATHER_RAIN;
    case JADE_SUMMER:
        return WEATHER_DROUGHT;
    case JADE_AUTUMN:
        return kind < 2 ? WEATHER_RAIN : kind < 4 ? WEATHER_RAIN_THUNDERSTORM : WEATHER_FOG_HORIZONTAL;
    default:
        return kind < 4 ? WEATHER_SNOW : WEATHER_SHADE;
    }
}

// Never plain sunshine: for the old Treecko's forecasts (G25-j).
u32 JadeSeason_PickRealWeather(enum JadeSeason season, u32 roll)
{
    return JadeSeason_PickWeather(season, roll % 12 * WEATHER_CHANCE, roll % 12 >= 6);
}

static u32 RollMapWeather(u32 halfHour) // the current map's number for that half hour of play
{
    u32 roll = (halfHour + 1) * 0x9E3779B1;

    roll ^= (GetCurrentMapId() + 1) * 0x85EBCA77;
    roll ^= (gSaveBlock2Ptr->playerTrainerId[0] | gSaveBlock2Ptr->playerTrainerId[1] << 8) * 0xC2B2AE3D;
    roll ^= roll >> 15;
    roll *= 0x2C1B3C6D;
    roll ^= roll >> 13;
    return roll;
}

static u32 GetHalfHour(void)
{
    return gSaveBlock2Ptr->playTimeHours * 2 + gSaveBlock2Ptr->playTimeMinutes / 30;
}

u32 JadeSeason_GetMapWeather(u32 weather, bool32 isWarp)
{
    u32 foretold;
    enum JadeSeason season;

    if (!CanHaveSeasonWeather())
        return weather;
    RtcCalcLocalTime();
    foretold = JadeForecast_GetWeatherOn(GetCurrentMapId(), gLocalTime.days); // the old Treecko's forecast holds all day
    if (foretold != WEATHER_NONE)
        return foretold;
    // after a warp the map is about to be drawn in the current season; over a map's edge the shown one stays
    season = isWarp ? JadeSeason_GetCurrent() : sShownSeason;
    return JadeStormCave_GetWeather(GetCurrentMapId(), JadeSeason_PickWeather(season, RollMapWeather(GetHalfHour()), GetTimeOfDay() == TIME_MORNING), season);
}

// What JadeSeason_GetMapWeather will say on this map when the next half hour of play starts. WEATHER_NONE if the place has
// its own weather.
u32 JadeSeason_PeekWeather(void)
{
    u32 minutes, foretold;

    if (!CanHaveSeasonWeather())
        return WEATHER_NONE;
    RtcCalcLocalTime();
    minutes = gLocalTime.hours * MINUTES_PER_HOUR + gLocalTime.minutes + 30 - gSaveBlock2Ptr->playTimeMinutes % 30;
    foretold = JadeForecast_GetWeatherOn(GetCurrentMapId(), gLocalTime.days + minutes / (HOURS_PER_DAY * MINUTES_PER_HOUR));
    if (foretold != WEATHER_NONE)
        return foretold;
    return JadeStormCave_GetWeather(GetCurrentMapId(), JadeSeason_PickWeather(JadeSeason_GetCurrent(), RollMapWeather(GetHalfHour() + 1),
                                    IsBetweenHours(minutes / MINUTES_PER_HOUR % HOURS_PER_DAY, MORNING_HOUR_BEGIN, MORNING_HOUR_END)), JadeSeason_GetCurrent());
}

bool32 JadeSeason_IsWeatherSeasonal(void)
{
    u32 weather = GetCurrentWeather();

    return weather != WEATHER_NONE && weather != WEATHER_SUNNY && CanHaveSeasonWeather();
}

bool32 JadeSeason_IsImportantTrainerClass(u32 trainerClass)
{
    switch (trainerClass)
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_RIVAL:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_ADMIN:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_RS_PROTAG:
    case TRAINER_CLASS_PKMN_TRAINER_1:
    case TRAINER_CLASS_LOREKEEPER:
        return TRUE;
    default:
        return FALSE;
    }
}

// Wild battles and everyday trainers start in the season's weather. Leaders, rivals and the like start under a clear sky.
u32 JadeSeason_GetBattleWeather(void)
{
    if (JadeSeason_IsWeatherSeasonal() && IsTrainerBattle()
     && (JadeSeason_IsImportantTrainerClass(GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA))
      || (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS) && JadeSeason_IsImportantTrainerClass(GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentB)))))
        return WEATHER_NONE;
    return GetCurrentWeather();
}

// The battle's background in the season's colours, outdoors.
const u16 *JadeSeason_GetBattlePalette(u32 environment, const u16 *palette)
{
    u32 season;

    if (gMapHeader.mapLayout == NULL || !HasSeason())
        return palette;
    season = GetOtherIndex(sShownSeason);
    switch (environment)
    {
    case BATTLE_ENVIRONMENT_GRASS:
        return sBattlePalettes_TallGrass[season];
    case BATTLE_ENVIRONMENT_LONG_GRASS:
        return sBattlePalettes_LongGrass[season];
    case BATTLE_ENVIRONMENT_PLAIN:
        return sBattlePalettes_Plain[season];
    case BATTLE_ENVIRONMENT_POND:
        return JadeSeason_ArePondsFrozen() ? sBattlePalette_FrozenPond : sBattlePalettes_PondWater[season];
    }
    return palette;
}

// ---------------------------------------------------------------- stage 5: wild Pokemon (G27-g)
// In spring, autumn and winter some maps swap one species of their land or Surf table for a seasonal one, at the
// same chance and levels, at every time of day. Summer is Emerald's. The list is made by `jade.py placements apply`
// from jade/input/placements.json ("wild_seasons", edited in the placer's season tabs).
struct JadeSeasonWild
{
    u8 season;
    u8 mapGroup;
    u8 mapNum;
    bool8 water;
    u16 from;
    u16 to;
};

#include "data/jade_season_wild.h"

u32 JadeSeason_GetWildSpeciesAt(u32 species, u32 mapGroup, u32 mapNum, u32 area, enum JadeSeason season)
{
    bool32 water;

    if (area == WILD_AREA_LAND)
        water = FALSE;
    else if (area == WILD_AREA_WATER)
        water = TRUE;
    else
        return species;
    for (u32 i = 0; i < ARRAY_COUNT(sJadeSeasonWild); i++)
    {
        const struct JadeSeasonWild *e = &sJadeSeasonWild[i];

        if (e->from == species && e->season == season && e->mapNum == mapNum && e->mapGroup == mapGroup && e->water == water)
            return e->to;
    }
    return species;
}

u32 JadeSeason_GetWildSpeciesHere(u32 species, u32 area)
{
    return JadeSeason_GetWildSpeciesAt(species, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum,
                                       area, JadeSeason_GetShown());
}

// Stage 6 (G27-h): each Berry's favourite season, by its colour (the ORAS colours the game uses).
// In it, a tree's stages take a quarter less time and it gives half as many Berries again (rounded up).
enum JadeSeason JadeSeason_GetBerrySeason(u32 berryColor)
{
    switch (berryColor)
    {
    case BERRY_COLOR_PINK:
        return JADE_SPRING;
    case BERRY_COLOR_GREEN:
        return JADE_SUMMER;
    case BERRY_COLOR_BLUE:
        return JADE_WINTER;
    default: // red and yellow (and purple, which only the XY colours use)
        return JADE_AUTUMN;
    }
}

bool32 JadeSeason_IsBerryInSeason(u32 berryColor)
{
    return JadeSeason_GetBerrySeason(berryColor) == JadeSeason_GetCurrent();
}

u32 JadeSeason_GetBerryStageMinutes(u32 minutes, u32 berryColor)
{
    if (!JadeSeason_IsBerryInSeason(berryColor) || minutes < 2)
        return minutes;
    return minutes - minutes / 4;
}

u32 JadeSeason_GetBerryYield(u32 yield, u32 berryColor)
{
    if (!JadeSeason_IsBerryInSeason(berryColor))
        return yield;
    return yield + (yield + 1) / 2;
}

const u8 *JadeSeason_GetName(enum JadeSeason season)
{
    switch (season)
    {
    case JADE_SPRING:
        return COMPOUND_STRING("Spring");
    case JADE_SUMMER:
        return COMPOUND_STRING("Summer");
    case JADE_AUTUMN:
        return COMPOUND_STRING("Autumn");
    case JADE_WINTER:
    default:
        return COMPOUND_STRING("Winter");
    }
}

// G31-a: the current season for scripts (VAR_RESULT: JADE_SPRING..JADE_WINTER)
void JadeSeason_GetCurrentForScript(void)
{
    gSpecialVar_Result = JadeSeason_GetCurrent();
}

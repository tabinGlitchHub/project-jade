#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "fieldmap.h"
#include "item.h"
#include "item_use.h"
#include "decompress.h"
#include "jade_sky_isle.h"
#include "jade_soar.h"
#include "map_name_popup.h"
#include "overworld.h"
#include "region_map.h"
#include "string_util.h"
#include "text.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_soar.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"
#include "constants/region_map_sections.h"

// Project Jade, goal 13 (G13): soaring (flows/60-soaring.md). The soaring screen itself is checked in game;
// these check its data (jade/tools/soarmap.py --export) and the rules around it.

TEST("Soaring: every marked place lies inside the flight bounds (G13)")
{
    u32 i;
    s32 px, py;

    FlagSet(FLAG_JADE_HEARD_OF_TREECKO_VILLAGE); // G25-j: that landing isn't there before
    FlagSet(FLAG_JADE_SEEN_SKY_ISLAND_SHADOW); // G25-k: nor is this one
    for (i = 0; i < JadeSoar_NumSpots(); i++)
    {
        JadeSoar_GetSpotPos(i, &px, &py);
        EXPECT(JadeSoar_IsInsideBounds(px, py));
        EXPECT_EQ(JadeSoar_SpotAt(px, py), (s32)i);
    }
}

TEST("Soaring: the far corners of the picture are outside the flight bounds (G13)")
{
    EXPECT(!JadeSoar_IsInsideBounds(0, 0));
    EXPECT(!JadeSoar_IsInsideBounds(JADE_SOAR_MAP_WIDTH * 8 - 1, JADE_SOAR_MAP_HEIGHT * 8 - 1));
    EXPECT(!JadeSoar_IsInsideBounds(-1, 100));
    EXPECT(!JadeSoar_IsInsideBounds(100, JADE_SOAR_WORLD_HEIGHT * JADE_SOAR_PX_PER_METATILE));
}

TEST("Soaring: no walls inside the region (G13-i)")
{
    EXPECT(JadeSoar_IsInsideBounds(300 * JADE_SOAR_PX_PER_METATILE, 100 * JADE_SOAR_PX_PER_METATILE)); // east of Route 111
    EXPECT(JadeSoar_IsInsideBounds(547 * JADE_SOAR_PX_PER_METATILE, 234
 * JADE_SOAR_PX_PER_METATILE)); // the sea west of Route 126
}

TEST("Soaring: each season's picture has all its tiles and palettes (G27-e)")
{
    u32 season;

    PARAMETRIZE { season = JADE_SPRING; }
    PARAMETRIZE { season = JADE_SUMMER; }
    PARAMETRIZE { season = JADE_AUTUMN; }
    PARAMETRIZE { season = JADE_WINTER; }
    EXPECT(JadeSoar_IsPictureComplete(season));
}

TEST("Soaring: every landing tile is inside its map and not a wall (G13)")
{
    u32 i;

    for (i = 0; i < JadeSoar_NumSpots(); i++)
    {
        u16 map;
        s32 x, y;
        const struct MapLayout *layout;
        JadeSoar_GetSpotLand(i, &map, &x, &y);
        layout = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map))->mapLayout;
        EXPECT(x >= 0 && x < layout->width);
        EXPECT(y >= 0 && y < layout->height);
        EXPECT_EQ(layout->map[y * layout->width + x] & MAPGRID_COLLISION_MASK, 0);
    }
}

TEST("Soaring: a place can be landed on once it has been visited (G13)")
{
    s32 px, py, spot;

    JadeSoar_GetSpotPos(0, &px, &py); // Littleroot Town
    spot = JadeSoar_SpotAt(px + 3, py - 3);
    EXPECT_EQ(spot, 0);
    FlagClear(FLAG_VISITED_LITTLEROOT_TOWN);
    EXPECT(!JadeSoar_IsSpotLandable(spot));
    FlagSet(FLAG_VISITED_LITTLEROOT_TOWN);
    EXPECT(JadeSoar_IsSpotLandable(spot));
    EXPECT(!JadeSoar_IsSpotLandable(-1));
}

TEST("Soaring: a hidden place shows ??? and can be landed on before the first visit, and only then gets its name (G25-g)")
{
    s32 spot = -1, px, py, startX, startY;
    u32 i, count = 0, map = MAP_UNDEFINED, flag = 0;
    s32 x = 0, y = 0;

    PARAMETRIZE { map = MAP_VERDANTURF_PETALBURG_GLADE; flag = FLAG_JADE_FOUND_VERDANTURF_PETALBURG_GLADE; x = 11; y = 9; }
    PARAMETRIZE { map = MAP_RUSTBORO_PETALBURG_LAKE; flag = FLAG_JADE_FOUND_RUSTBORO_PETALBURG_LAKE; x = 9; y = 24; }
    PARAMETRIZE { map = MAP_OLDALE_VERDANTURF_SPRING; flag = FLAG_JADE_FOUND_OLDALE_VERDANTURF_SPRING; x = 17; y = 22; }
    PARAMETRIZE { map = MAP_VERDANTURF_RUSTBORO_HOLLOW; flag = FLAG_JADE_FOUND_VERDANTURF_RUSTBORO_HOLLOW; x = 15; y = 15; }
    PARAMETRIZE { map = MAP_VERDANTURF_MAUVILLE_MEADOW; flag = FLAG_JADE_FOUND_VERDANTURF_MAUVILLE_MEADOW; x = 20; y = 6; }
    PARAMETRIZE { map = MAP_PETALBURG_RUSTBORO_CLEARING; flag = FLAG_JADE_FOUND_PETALBURG_RUSTBORO_CLEARING; x = 15; y = 10; }
    PARAMETRIZE { map = MAP_LAVARIDGE_VERDANTURF_TRAIL; flag = FLAG_JADE_FOUND_LAVARIDGE_VERDANTURF_TRAIL; x = 71; y = 34; }
    PARAMETRIZE { map = MAP_MAUVILLE_FORTREE_GORGE; flag = FLAG_JADE_FOUND_MAUVILLE_FORTREE_GORGE; x = 28; y = 15; }
    PARAMETRIZE { map = MAP_FORTREE_LILYCOVE_JUNGLE; flag = FLAG_JADE_FOUND_FORTREE_LILYCOVE_JUNGLE; x = 76; y = 19; }
    PARAMETRIZE { map = MAP_LITTLEROOT_SLATEPORT_COAST; flag = FLAG_JADE_FOUND_LITTLEROOT_SLATEPORT_COAST; x = 28; y = 19; }
    PARAMETRIZE { map = MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND; flag = FLAG_JADE_FOUND_LITTLEROOT_SLATEPORT_SKY_ISLAND; x = 39; y = 27; }
    PARAMETRIZE { map = MAP_MAUVILLE_SLATEPORT_DUNES; flag = FLAG_JADE_FOUND_MAUVILLE_SLATEPORT_DUNES; x = 33; y = 35; }
    PARAMETRIZE { map = MAP_MAUVILLE_SLATEPORT_LAGOON; flag = FLAG_JADE_FOUND_MAUVILLE_SLATEPORT_LAGOON; x = 29; y = 17; }
    PARAMETRIZE { map = MAP_PACIFIDLOG_LILYCOVE_ROCK; flag = FLAG_JADE_FOUND_PACIFIDLOG_LILYCOVE_ROCK; x = 28; y = 29; }
    PARAMETRIZE { map = MAP_PACIFIDLOG_LILYCOVE_SANDBANKS; flag = FLAG_JADE_FOUND_PACIFIDLOG_LILYCOVE_SANDBANKS; x = 18; y = 28; }

    for (i = 0; i < JadeSoar_NumSpots(); i++)
    {
        u16 spotMap;
        s32 landX, landY;

        JadeSoar_GetSpotLand(i, &spotMap, &landX, &landY);
        if (spotMap == map)
        {
            EXPECT_EQ(landX, x);
            EXPECT_EQ(landY, y);
            spot = i;
            count++;
        }
    }
    EXPECT_EQ(count, 1);
    FlagClear(flag);
    if (map == MAP_LITTLEROOT_SLATEPORT_SKY_ISLAND)   // its shadow wasn't found yet: no island in the sky (G25-k)
    {
        FlagClear(FLAG_JADE_SEEN_SKY_ISLAND_SHADOW);
        JadeSoar_GetSpotPos(spot, &px, &py);
        EXPECT_NE(JadeSoar_SpotAt(px, py), spot);
        EXPECT(!JadeSoar_IsSpotLandable(spot));
        EXPECT_EQ(JadeSoar_GetSkyIsleSpot(), -1);
        FlagSet(FLAG_JADE_SEEN_SKY_ISLAND_SHADOW);
        EXPECT_EQ(JadeSoar_GetSkyIsleSpot(), spot);
    }
    if (map == MAP_FORTREE_LILYCOVE_JUNGLE)   // nobody has told of it yet: no sign and no landing (G25-j)
    {
        FlagClear(FLAG_JADE_HEARD_OF_TREECKO_VILLAGE);
        JadeSoar_GetSpotPos(spot, &px, &py);
        EXPECT_NE(JadeSoar_SpotAt(px, py), spot);
        EXPECT(!JadeSoar_IsSpotLandable(spot));
        FlagSet(FLAG_JADE_HEARD_OF_TREECKO_VILLAGE);
    }
    EXPECT(JadeSoar_IsSpotSecret(spot));
    EXPECT(JadeSoar_IsSpotLandable(spot));
    JadeSoar_GetSpotPos(spot, &px, &py);
    EXPECT_EQ(JadeSoar_SpotAt(px, py), spot);
    if (map == MAP_VERDANTURF_PETALBURG_GLADE)
    {
        EXPECT_EQ(JadeSoar_SpotAt(px + 40, py + 20), spot);  // it has no marker to aim at, so it is found from further off
        EXPECT_NE(JadeSoar_SpotAt(px + 60, py + 20), spot);
    }

    // standing in it finds it, and soaring starts right above the player
    gSaveBlock1Ptr->location.mapGroup = map >> 8;
    gSaveBlock1Ptr->location.mapNum = map & 0xFF;
    gSaveBlock1Ptr->pos.x = x;
    gSaveBlock1Ptr->pos.y = y;
    JadeSoar_OnMapLoaded();
    EXPECT(FlagGet(flag));
    EXPECT(!JadeSoar_IsSpotSecret(spot));
    EXPECT(JadeSoar_IsSpotLandable(spot));
    JadeSoar_GetStartPos(&startX, &startY);
    EXPECT_LE(abs(startX - px), 4);
    EXPECT_LE(abs(startY - py), 4);

    JadeSoar_GetSpotPos(0, &px, &py); // an ordinary place is never a secret
    FlagClear(FLAG_VISITED_LITTLEROOT_TOWN);
    EXPECT(!JadeSoar_IsSpotSecret(0));
    EXPECT(!JadeSoar_IsSpotLandable(0));
}

TEST("Place names: every one fits its buffers and a sign, broken after the hyphen if it is long (G25-g)")
{
    u8 name[MAP_NAME_BUFFER_LENGTH * 2], first[MAP_NAME_BUFFER_LENGTH], second[MAP_NAME_BUFFER_LENGTH];
    u32 i, splits = 0;

    for (i = 0; i < MAPSEC_NONE; i++)
    {
        if (i == MAPSEC_SECRET_BASE || i == MAPSEC_DYNAMIC || gRegionMapEntries[i].name == NULL)
            continue;
        GetMapName(name, i, 0);
        EXPECT_LT(StringLength(name), MAP_NAME_BUFFER_LENGTH);
        EXPECT_LE(GetStringWidth(GetFontIdToFit(name, FONT_NORMAL, 0, 112), name, 0), 112); // the save menu's line
        if (MapNamePopUp_SplitName(name, first, second))
        {
            splits++;
            EXPECT_LE(GetStringWidth(GetFontIdToFit(first, FONT_SMALL, 0, 80), first, 0), 80);
            EXPECT_LE(GetStringWidth(GetFontIdToFit(second, FONT_SMALL, 0, 80), second, 0), 80);
        }
        else
        {
            EXPECT_LE(GetStringWidth(GetFontIdToFit(name, FONT_NORMAL, 0, 80), name, 0), 80);
        }
    }
    EXPECT_GE(splits, 1);
    MapNamePopUp_SplitName(COMPOUND_STRING("VERDANTURF-PETALBURG GLADE"), first, second);
    EXPECT_EQ(StringCompare(first, COMPOUND_STRING("VERDANTURF-")), 0);
    EXPECT_EQ(StringCompare(second, COMPOUND_STRING("PETALBURG GLADE")), 0);
}

TEST("Soaring: entering a route marks it visited, and soaring starts above the player (G13)")
{
    s32 px, py;

    FlagClear(FLAG_JADE_VISITED_ROUTE110);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE110);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE110);
    gSaveBlock1Ptr->pos.x = 10;
    gSaveBlock1Ptr->pos.y = 50;
    JadeSoar_OnMapLoaded();
    EXPECT(FlagGet(FLAG_JADE_VISITED_ROUTE110));
    JadeSoar_GetStartPos(&px, &py);
    EXPECT(JadeSoar_IsInsideBounds(px, py));

    // a place that isn't drawn on the soaring map starts from its marked spot
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SOOTOPOLIS_CITY);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SOOTOPOLIS_CITY);
    JadeSoar_GetStartPos(&px, &py);
    EXPECT(JadeSoar_IsInsideBounds(px, py));
    EXPECT_NE(JadeSoar_SpotAt(px, py), -1);
}

TEST("Soaring: a map nobody lengthened keeps its coordinates on the soaring map (G25-b)")
{
    s32 x = 13, y = 7;

    JadeSoar_GetDrawnPos(MAP_LITTLEROOT_TOWN, &x, &y);
    EXPECT_EQ(x, 13);
    EXPECT_EQ(y, 7);
}

TEST("Soaring: the Eon Flute is a key item used in the field (G13)")
{
    EXPECT_EQ(GetItemPocket(ITEM_EON_FLUTE), POCKET_KEY_ITEMS);
    EXPECT(GetItemFieldFunc(ITEM_EON_FLUTE) == ItemUseOutOfBattle_EonFlute);
}

TEST("Soaring: the Latios and Latias pictures decode into the mount's six frames (G13)")
{
    // Pokémon overworld pics are ".rlfast" with OW_GFX_COMPRESS == OGC_FAST; LoadMountGfx in src/jade_soar.c
    // decodes them frame by frame (they were once read as LZ data: a decompression error and no Lati)
    extern const u32 gObjectEventPic_Latios[];
    extern const u32 gObjectEventPic_Latias[];
    const u32 *pics[] = {gObjectEventPic_Latios, gObjectEventPic_Latias};
    u32 i;

    for (i = 0; i < ARRAY_COUNT(pics); i++)
    {
        EXPECT(!IsCompressedData(pics[i]));
        EXPECT_EQ(GetRlFastUncompSize((const u8 *)pics[i]), 32 * 32 / 2);
        EXPECT_GE(GetRlFastUncompFrames((const u8 *)pics[i]), 6);
    }
}

TEST("Soaring: the Lati the player didn't choose roams Hoenn at the partner's level (G13)")
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
        gSaveBlock1Ptr->roamer[i].active = FALSE;
    gSpecialVar_0x8004 = SPECIES_LATIAS;
    JadeSoar_StartRoamer();
    EXPECT(gSaveBlock1Ptr->roamer[0].active);
    EXPECT_EQ(gSaveBlock1Ptr->roamer[0].species, SPECIES_LATIAS);
    EXPECT_EQ(gSaveBlock1Ptr->roamer[0].level, 30);
    gSaveBlock1Ptr->roamer[0].active = FALSE;
}

TEST("Soaring: the partner is the Lati the player chose, wherever it is kept, never one picked by gender (G13)")
{
    gSaveBlock2Ptr->playerGender = MALE;
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
    FlagSet(FLAG_JADE_LATI_CHOSEN);
    FlagSet(FLAG_JADE_PARTNER_LATIAS);
    EXPECT_EQ(JadeSoar_GetPartnerSpecies(), SPECIES_LATIAS);       // in the PC (a full party sends it there)

    // a Latios caught later in the party doesn't take her place
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_LATIOS, 40, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CalculatePlayerPartyCount();
    EXPECT_EQ(JadeSoar_GetPartnerSpecies(), SPECIES_LATIAS);

    FlagClear(FLAG_JADE_PARTNER_LATIAS);
    EXPECT_EQ(JadeSoar_GetPartnerSpecies(), SPECIES_LATIOS);
    FlagClear(FLAG_JADE_LATI_CHOSEN);
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
}

TEST("Southern Island: no Fly, Teleport or soaring out before a Lati is chosen (G13)")
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SOUTHERN_ISLAND_INTERIOR);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SOUTHERN_ISLAND_INTERIOR);
    FlagSet(FLAG_JADE_LATI_SCENE);
    FlagClear(FLAG_JADE_LATI_CHOSEN);
    EXPECT(JadeSoar_LatiChoicePending());
    EXPECT(!Overworld_MapTypeAllowsTeleportAndFly(MAP_TYPE_ROUTE));

    FlagSet(FLAG_JADE_LATI_CHOSEN);                                  // chosen: the island is like any route
    EXPECT(Overworld_MapTypeAllowsTeleportAndFly(MAP_TYPE_ROUTE));
    FlagClear(FLAG_JADE_LATI_CHOSEN);

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE118);   // the flag alone blocks nothing elsewhere
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE118);
    EXPECT(!JadeSoar_LatiChoicePending());
    EXPECT(Overworld_MapTypeAllowsTeleportAndFly(MAP_TYPE_ROUTE));
    FlagClear(FLAG_JADE_LATI_SCENE);
}

TEST("Soaring: only the dark water off the hidden coast is the floating island's shadow (G25-k)")
{
    EXPECT(JadeSkyIsle_IsShadow(MAP_LITTLEROOT_SLATEPORT_COAST, MB_DEEP_WATER));
    EXPECT(!JadeSkyIsle_IsShadow(MAP_LITTLEROOT_SLATEPORT_COAST, MB_OCEAN_WATER));
    EXPECT(!JadeSkyIsle_IsShadow(MAP_LITTLEROOT_SLATEPORT_COAST_NORTH, MB_DEEP_WATER));
    EXPECT(!JadeSkyIsle_IsShadow(MAP_ROUTE127, MB_DEEP_WATER));
}

TEST("Soaring: the floating island lies over its shadow (G25-k)")
{
    s32 spot, px, py, x = 0, y = 0;

    FlagSet(FLAG_JADE_SEEN_SKY_ISLAND_SHADOW);
    spot = JadeSoar_GetSkyIsleSpot();
    ASSUME(spot >= 0);
    JadeSoar_GetSpotPos(spot, &px, &py);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_LITTLEROOT_SLATEPORT_COAST);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_LITTLEROOT_SLATEPORT_COAST);
    gSaveBlock1Ptr->pos.x = 82;   // the middle of the dark water
    gSaveBlock1Ptr->pos.y = 33;
    JadeSoar_GetStartPos(&x, &y);
    EXPECT(abs(x - px) < 32 && abs(y - py) < 32);
}

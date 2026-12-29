// Project Jade (G13-f): the Mirage spots (include/jade_mirage.h). The soaring screen draws today's island and lands on it
// (src/jade_soar.c); TryGenerateWildMon asks here for the Mirage maps' wild Pokémon (src/wild_encounter.c).
#include "global.h"
#include "event_data.h"
#include "jade_mirage.h"
#include "jade_season.h"
#include "jade_soar.h"
#include "random.h"
#include "rtc.h"
#include "constants/maps.h"
#include "constants/species.h"

struct JadeMirageMon
{
    u8 weight;              // out of 100
    u16 species[3];         // the family's stages
    u8 evoLevel[2];         // the level each next stage is reached at
};

// The user's pick (2026-12-29, "Use this draft"): later generations' Pokémon, found nowhere else.
static const struct JadeMirageMon sCaveMons[] =
{
    {20, {SPECIES_ROGGENROLA, SPECIES_BOLDORE}, {25}},
    {18, {SPECIES_DRILBUR, SPECIES_EXCADRILL}, {31}},
    {18, {SPECIES_WOOBAT}},
    {14, {SPECIES_AXEW, SPECIES_FRAXURE, SPECIES_HAXORUS}, {38, 48}},
    {12, {SPECIES_CARBINK}},
    {10, {SPECIES_RIOLU}},
    { 8, {SPECIES_GIBLE, SPECIES_GABITE, SPECIES_GARCHOMP}, {24, 48}},
};

static const struct JadeMirageMon sForestMons[] =
{
    {20, {SPECIES_DEERLING, SPECIES_SAWSBUCK}, {34}},       // in the season's coat (GetForm)
    {18, {SPECIES_FOONGUS, SPECIES_AMOONGUSS}, {39}},
    {16, {SPECIES_PETILIL}},
    {14, {SPECIES_PHANTUMP}},
    {12, {SPECIES_FOMANTIS, SPECIES_LURANTIS}, {34}},
    {12, {SPECIES_SHINX, SPECIES_LUXIO, SPECIES_LUXRAY}, {15, 30}},
    { 8, {SPECIES_PUMPKABOO}},                              // of any size (GetForm)
};

static const struct JadeMirageMon sIslandMons[] =  // on land and on the water alike
{
    {20, {SPECIES_BINACLE, SPECIES_BARBARACLE}, {39}},
    {18, {SPECIES_CLAUNCHER, SPECIES_CLAWITZER}, {37}},
    {16, {SPECIES_FRILLISH, SPECIES_JELLICENT}, {40}},
    {14, {SPECIES_WIMPOD, SPECIES_GOLISOPOD}, {30}},
    {12, {SPECIES_MAREANIE, SPECIES_TOXAPEX}, {38}},
    {12, {SPECIES_ALOMOMOLA}},
    { 8, {SPECIES_SKRELP, SPECIES_DRAGALGE}, {48}},
};

static const struct JadeMirageMon sMountainMons[] =
{
    {20, {SPECIES_SANDILE, SPECIES_KROKOROK, SPECIES_KROOKODILE}, {29, 40}},
    {18, {SPECIES_LITLEO, SPECIES_PYROAR}, {35}},
    {16, {SPECIES_ROCKRUFF, SPECIES_LYCANROC_MIDDAY}, {25}}, // by night Midnight (GetForm)
    {14, {SPECIES_BERGMITE, SPECIES_AVALUGG}, {37}},
    {12, {SPECIES_SALANDIT, SPECIES_SALAZZLE}, {33}},
    {12, {SPECIES_DRUDDIGON}},
    { 8, {SPECIES_LARVESTA, SPECIES_VOLCARONA}, {59}},
};

static const struct
{
    const struct JadeMirageMon *mons;
    u8 count;
    u16 map;
    s16 landX, landY;       // where the bird sets the player down
} sMirageTypes[JADE_MIRAGE_TYPES] =
{
    [JADE_MIRAGE_CAVE]     = {sCaveMons, ARRAY_COUNT(sCaveMons), MAP_MIRAGE_CAVE, 18, 20},
    [JADE_MIRAGE_FOREST]   = {sForestMons, ARRAY_COUNT(sForestMons), MAP_MIRAGE_FOREST, 12, 6},
    [JADE_MIRAGE_ISLAND]   = {sIslandMons, ARRAY_COUNT(sIslandMons), MAP_MIRAGE_ISLAND, 17, 10},
    [JADE_MIRAGE_MOUNTAIN] = {sMountainMons, ARRAY_COUNT(sMountainMons), MAP_MIRAGE_MOUNTAIN, 13, 20},
};

static EWRAM_DATA s8 sDebugSpot = 0; // the --mirage boot's spot + 1; 0: by the clock

// Day by day the spot moves JADE_MIRAGE_SPOT_STEP down the list, from a start the Trainer ID gives: every save has its own order.
u32 JadeMirage_GetSpotOnDay(u32 day)
{
    u32 count = JadeSoar_CountMirages();
    u32 start = (gSaveBlock2Ptr->playerTrainerId[0] | (gSaveBlock2Ptr->playerTrainerId[1] << 8)) % count;

    return (day % count * JADE_MIRAGE_SPOT_STEP + start) % count;
}

s32 JadeMirage_GetTodaysSpot(void)
{
    if (sDebugSpot > 0)
        return sDebugSpot - 1;
    RtcCalcLocalTime();
    return JadeMirage_GetSpotOnDay(gLocalTime.days < 0 ? 0 : gLocalTime.days);
}

void JadeMirage_DebugSetSpot(s32 spot)
{
    sDebugSpot = spot + 1;
}

u32 JadeMirage_GetType(u32 spot)
{
    return JadeSoar_GetMirageType(spot);
}

u16 JadeMirage_GetMap(u32 type)
{
    return sMirageTypes[type].map;
}

void JadeMirage_GetLanding(u32 type, s16 *x, s16 *y)
{
    *x = sMirageTypes[type].landX;
    *y = sMirageTypes[type].landY;
}

s32 JadeMirage_GetMapType(void)
{
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (u32 i = 0; i < JADE_MIRAGE_TYPES; i++)
    {
        if (sMirageTypes[i].map == here)
            return i;
    }
    return -1;
}

bool32 JadeMirage_IsMirageMap(void)
{
    return JadeMirage_GetMapType() >= 0;
}

u32 JadeMirage_CountMons(u32 type)
{
    return sMirageTypes[type].count;
}

u32 JadeMirage_GetWeight(u32 type, u32 i)
{
    return sMirageTypes[type].mons[i].weight;
}

// roll: 0-99. The family by its weight, then the stage the level has reached.
u16 JadeMirage_GetSpecies(u32 type, u32 roll, u32 level)
{
    const struct JadeMirageMon *mon = &sMirageTypes[type].mons[0];
    u32 i, stage = 0;

    for (i = 0; i < sMirageTypes[type].count; i++)
    {
        mon = &sMirageTypes[type].mons[i];
        if (roll < mon->weight)
            break;
        roll -= mon->weight;
    }
    while (stage < 2 && mon->species[stage + 1] != SPECIES_NONE && level >= mon->evoLevel[stage])
        stage++;
    return mon->species[stage];
}

// The forms the pool's base species stand for: Deerling and Sawsbuck in the season's coat (spring is the base form),
// Lycanroc Midnight from 18:00 to 5:59, a Pumpkaboo of any size (2 in 5 average, then small, large and super).
u16 JadeMirage_GetForm(u16 species, u32 roll)
{
    static const u16 sDeerling[] = {SPECIES_DEERLING_SPRING, SPECIES_DEERLING_SUMMER, SPECIES_DEERLING_AUTUMN, SPECIES_DEERLING_WINTER};
    static const u16 sSawsbuck[] = {SPECIES_SAWSBUCK_SPRING, SPECIES_SAWSBUCK_SUMMER, SPECIES_SAWSBUCK_AUTUMN, SPECIES_SAWSBUCK_WINTER};
    enum JadeSeason season = JadeSeason_GetCurrent();

    switch (species)
    {
    case SPECIES_DEERLING:
        return sDeerling[season];
    case SPECIES_SAWSBUCK:
        return sSawsbuck[season];
    case SPECIES_LYCANROC_MIDDAY:
        RtcCalcLocalTime();
        return (gLocalTime.hours >= 18 || gLocalTime.hours < 6) ? SPECIES_LYCANROC_MIDNIGHT : SPECIES_LYCANROC_MIDDAY;
    case SPECIES_PUMPKABOO:
        if (roll % 100 < 40)
            return SPECIES_PUMPKABOO_AVERAGE;
        if (roll % 100 < 70)
            return SPECIES_PUMPKABOO_SMALL;
        if (roll % 100 < 90)
            return SPECIES_PUMPKABOO_LARGE;
        return SPECIES_PUMPKABOO_SUPER;
    }
    return species;
}

bool32 JadeMirage_PickWildMon(u16 *species, u8 *level)
{
    s32 type = JadeMirage_GetMapType();
    u32 min, max;

    if (type < 0)
        return FALSE;
    JadeSoar_GetCloudLevels(&min, &max); // the clouds' levels, by the Badges
    *level = min + Random() % (max - min + 1);
    *species = JadeMirage_GetForm(JadeMirage_GetSpecies(type, Random() % 100, *level), Random());
    return TRUE;
}

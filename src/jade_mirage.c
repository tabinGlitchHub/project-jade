// Project Jade (G13-f): the Mirage spots (include/jade_mirage.h). The soaring screen draws today's island and lands on it
// (src/jade_soar.c); TryGenerateWildMon asks here for the Mirage maps' wild Pokémon (src/wild_encounter.c).
#include "global.h"
#include "event_data.h"
#include "battle.h"
#include "constants/jade_quests.h"
#include "jade_quests.h"
#include "jade_mirage.h"
#include "jade_season.h"
#include "jade_soar.h"
#include "random.h"
#include "rtc.h"
#include "wild_encounter.h"
#include "constants/rtc.h"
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

// The starter island (user, 2026-12-30): one island spot, JADE_MIRAGE_STARTER_SPOT, has the starters in its grass instead,
// by the time of day: morning Kanto's, evening Johto's, night Hoenn's, and at midday all nine, always the first stage
// (user, 2026-12-30). Its water keeps the sea's.
static const struct JadeMirageMon sStartersMorning[] =
{
    {34, {SPECIES_BULBASAUR}},
    {33, {SPECIES_CHARMANDER}},
    {33, {SPECIES_SQUIRTLE}},
};

static const struct JadeMirageMon sStartersEvening[] =
{
    {34, {SPECIES_CHIKORITA}},
    {33, {SPECIES_CYNDAQUIL}},
    {33, {SPECIES_TOTODILE}},
};

static const struct JadeMirageMon sStartersNight[] =
{
    {34, {SPECIES_TREECKO}},
    {33, {SPECIES_TORCHIC}},
    {33, {SPECIES_MUDKIP}},
};

static const struct JadeMirageMon sStartersDay[] =
{
    {11, {SPECIES_BULBASAUR}},
    {11, {SPECIES_CHARMANDER}},
    {11, {SPECIES_SQUIRTLE}},
    {11, {SPECIES_CHIKORITA}},
    {11, {SPECIES_CYNDAQUIL}},
    {11, {SPECIES_TOTODILE}},
    {11, {SPECIES_TREECKO}},
    {11, {SPECIES_TORCHIC}},
    {12, {SPECIES_MUDKIP}},
};

static const struct
{
    const struct JadeMirageMon *mons;
    u8 count;
} sStarters[] =
{
    [TIME_MORNING] = {sStartersMorning, ARRAY_COUNT(sStartersMorning)},
    [TIME_DAY]     = {sStartersDay, ARRAY_COUNT(sStartersDay)},
    [TIME_EVENING] = {sStartersEvening, ARRAY_COUNT(sStartersEvening)},
    [TIME_NIGHT]   = {sStartersNight, ARRAY_COUNT(sStartersNight)},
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
    // G13-n: while the Mewtwo quest is open, Mewtwo's island is out one day in three
    if (JadeQuests_IsInLog(QUEST_MEWTWO) && !FlagGet(FLAG_JADE_MIRAGE_MEWTWO_MET) && gLocalTime.days % 3 == 0)
        return JADE_MIRAGE_MEWTWO_SPOT;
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
static u16 PickFromPool(const struct JadeMirageMon *mons, u32 count, u32 roll, u32 level)
{
    const struct JadeMirageMon *mon = &mons[0];
    u32 i, stage = 0;

    for (i = 0; i < count; i++)
    {
        mon = &mons[i];
        if (roll < mon->weight)
            break;
        roll -= mon->weight;
    }
    while (stage < 2 && mon->species[stage + 1] != SPECIES_NONE && level >= mon->evoLevel[stage])
        stage++;
    return mon->species[stage];
}

u16 JadeMirage_GetSpecies(u32 type, u32 roll, u32 level)
{
    return PickFromPool(sMirageTypes[type].mons, sMirageTypes[type].count, roll, level);
}

u16 JadeMirage_GetStarter(u32 timeOfDay, u32 roll, u32 level)
{
    if (timeOfDay >= ARRAY_COUNT(sStarters))
        timeOfDay = TIME_DAY;
    return PickFromPool(sStarters[timeOfDay].mons, sStarters[timeOfDay].count, roll, level);
}

bool32 JadeMirage_IsStarterIsland(void)
{
    return JadeMirage_GetMapType() == JADE_MIRAGE_ISLAND && JadeMirage_GetTodaysSpot() == JADE_MIRAGE_STARTER_SPOT;
}

// The DexNav reads the map's land table, which on every island day lists the sea's Pokémon (the real pick is
// PickWildMon). On the starter island's day it gets the time of day's starters instead, in the table's slots and levels.
static EWRAM_DATA struct WildPokemon sStarterSlots[NUM_LAND_MONS_ENCOUNTER_SLOTS] = {0};
static EWRAM_DATA struct WildPokemonInfo sStarterInfo = {0};

const struct WildPokemonInfo *JadeMirage_GetLandInfo(const struct WildPokemonInfo *info)
{
    u32 time;

    if (info == NULL || !JadeMirage_IsStarterIsland())
        return info;
    time = GetTimeOfDay();
    if (time >= ARRAY_COUNT(sStarters))
        time = TIME_DAY;
    for (u32 i = 0; i < NUM_LAND_MONS_ENCOUNTER_SLOTS; i++)
    {
        sStarterSlots[i] = info->wildPokemon[i];
        sStarterSlots[i].species = sStarters[time].mons[i % sStarters[time].count].species[0];
    }
    sStarterInfo.encounterRate = info->encounterRate;
    sStarterInfo.wildPokemon = sStarterSlots;
    return &sStarterInfo;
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

static EWRAM_DATA bool8 sMewtwoBattle = FALSE;

// On the island map while Mewtwo's spot is today's and Mewtwo hasn't left
bool32 JadeMirage_IsMewtwoIslandToday(void)
{
    return JadeMirage_GetMapType() == JADE_MIRAGE_ISLAND && JadeMirage_GetTodaysSpot() == JADE_MIRAGE_MEWTWO_SPOT
        && !FlagGet(FLAG_JADE_MIRAGE_MEWTWO_MET);
}

// From CB2_EndWildBattle: after Mewtwo's battle, TRUE when it was beaten (it leaves the region: the caller shows
// JadeMirage_EventScript_MewtwoLeft). Caught: gone too, no message. Ran: it stays.
bool32 JadeMirage_EndWildBattle(void)
{
    if (!sMewtwoBattle)
        return FALSE;
    sMewtwoBattle = FALSE;
    if (gBattleOutcome == B_OUTCOME_CAUGHT)
        FlagSet(FLAG_JADE_MIRAGE_MEWTWO_MET);
    if (gBattleOutcome != B_OUTCOME_WON)
        return FALSE;
    FlagSet(FLAG_JADE_MIRAGE_MEWTWO_MET);
    return TRUE;
}

bool32 JadeMirage_PickWildMon(u16 *species, u8 *level, bool32 onWater)
{
    s32 type = JadeMirage_GetMapType();
    u32 min, max;

    if (type < 0)
        return FALSE;
    JadeSoar_GetCloudLevels(&min, &max); // the clouds' levels, by the Badges
    *level = min + Random() % (max - min + 1);
    // Mewtwo's retreat (G13-n, user 2026-12-30, after the first movie): 1 in 100 in the grass of one island spot. Run
    // from it and it stays; beaten or caught, it is gone for good (JadeMirage_EndWildBattle).
    if (!onWater && JadeMirage_IsMewtwoIslandToday() && Random() % 100 == 0)
    {
        sMewtwoBattle = TRUE;
        *species = SPECIES_MEWTWO;
        *level = JADE_MIRAGE_MEWTWO_LEVEL;
        return TRUE;
    }
    if (!onWater && JadeMirage_IsStarterIsland())
    {
        *species = JadeMirage_GetStarter(GetTimeOfDay(), Random() % 100, *level);
        return TRUE;
    }
    *species = JadeMirage_GetForm(JadeMirage_GetSpecies(type, Random() % 100, *level), Random());
    return TRUE;
}

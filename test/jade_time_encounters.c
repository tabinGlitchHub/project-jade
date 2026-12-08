#include "global.h"
#include "test/test.h"
#include "overworld.h"
#include "rtc.h"
#include "wild_encounter.h"
#include "constants/rtc.h"

// Project Jade: time-of-day encounter tables (decision G3-e, ROADMAP goal 3). A map's plain table is the
// morning table and stands in for every time that has no table of its own, so maps without day, evening or
// night tables play as before at every hour.

// One hour inside each time of day, for the OW_TIMES_OF_DAY setting in use (constants/rtc.h).
static const u8 sHourOf[TIMES_OF_DAY_COUNT] =
{
    [TIME_MORNING] = MORNING_HOUR_BEGIN + 1,
    [TIME_DAY]     = DAY_HOUR_BEGIN + 1,
    [TIME_EVENING] = EVENING_HOUR_BEGIN,
    [TIME_NIGHT]   = NIGHT_HOUR_BEGIN + 1,
};

static const struct WildPokemonInfo *LandTable(u32 headerId, enum TimeOfDay time)
{
    return gWildMonHeaders[headerId].encounterTypes[time].landMonsInfo;
}

TEST("Time encounters: the time-of-day tables are switched on, with morning as the fallback (G3-e)")
{
    EXPECT(OW_TIME_OF_DAY_ENCOUNTERS);
    EXPECT(!OW_TIME_OF_DAY_DISABLE_FALLBACK);
    EXPECT_EQ(OW_TIME_OF_DAY_FALLBACK, TIME_MORNING);
}

TEST("Time encounters: each time of day reads its own table, or the morning table when it has none (G3-e)")
{
    u32 headers = 0, ownTables = 0;

    for (enum TimeOfDay time = TIME_MORNING; time < TIMES_OF_DAY_COUNT; time++)
    {
        SetTimeOfDay(sHourOf[time]);
        EXPECT_EQ(GetTimeOfDay(), time);
        for (u32 i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
        {
            enum TimeOfDay used = GetTimeOfDayForEncounters(i, WILD_AREA_LAND);

            if (LandTable(i, time) != NULL)
            {
                EXPECT_EQ(used, time);
                ownTables++;
            }
            else
            {
                EXPECT_EQ(used, TIME_MORNING);
            }
            headers++;
        }
    }
    SetTimeOfDay(0);
    EXPECT_GT(headers, 0);
    EXPECT_GT(ownTables, 0);
}

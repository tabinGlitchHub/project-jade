// Project Jade (G22-e): holiday gifts from the Pokémon Center nurse. See include/jade_holiday.h.

#include "global.h"
#include "event_data.h"
#include "jade_dev.h"
#include "jade_holiday.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/items.h"

// The moving holidays, {month, day} for 2027 to 2036. Countries and calendars can differ by a day, so the day before
// and the day after count too. In 2033 Eid al-Fitr falls twice (January 3 and December 23): the gift comes once a year.
static const u8 sLunarNewYear[JADE_HOLIDAY_YEARS][2] = {{2, 6}, {1, 26}, {2, 13}, {2, 3}, {1, 23}, {2, 11}, {1, 31}, {2, 19}, {2, 8}, {1, 28}};
static const u8 sHoli[JADE_HOLIDAY_YEARS][2] = {{3, 22}, {3, 11}, {3, 1}, {3, 20}, {3, 9}, {3, 27}, {3, 16}, {3, 5}, {3, 24}, {3, 12}};
static const u8 sEidAlFitr[JADE_HOLIDAY_YEARS][2] = {{3, 9}, {2, 26}, {2, 14}, {2, 4}, {1, 24}, {1, 14}, {1, 3}, {12, 12}, {12, 1}, {11, 19}};
static const u8 sEaster[JADE_HOLIDAY_YEARS][2] = {{3, 28}, {4, 16}, {4, 1}, {4, 21}, {4, 13}, {3, 28}, {4, 17}, {4, 9}, {3, 25}, {4, 13}};
static const u8 sEidAlAdha[JADE_HOLIDAY_YEARS][2] = {{5, 16}, {5, 5}, {4, 24}, {4, 13}, {4, 2}, {3, 22}, {3, 12}, {3, 1}, {2, 19}, {2, 8}};
static const u8 sMidAutumn[JADE_HOLIDAY_YEARS][2] = {{9, 15}, {10, 3}, {9, 22}, {9, 12}, {10, 1}, {9, 19}, {9, 8}, {9, 27}, {9, 16}, {10, 4}};
static const u8 sDiwali[JADE_HOLIDAY_YEARS][2] = {{10, 29}, {10, 17}, {11, 5}, {10, 26}, {11, 14}, {11, 2}, {10, 22}, {11, 10}, {10, 30}, {10, 18}};

static const struct JadeHoliday sHolidays[JADE_HOLIDAY_COUNT] =
{
    [JADE_HOLIDAY_NEW_YEAR] =
    {
        .greeting = COMPOUND_STRING("Happy New Year!\pHere's something to help your\nPOKéMON grow this year."),
        .item = ITEM_RARE_CANDY,
        .amount = 3,
        .month = 1,
        .firstDay = 1,
        .lastDay = 1,
    },
    [JADE_HOLIDAY_VALENTINE] =
    {
        .greeting = COMPOUND_STRING("Happy Valentine's Day!\pThese are for someone you'd love\nto meet."),
        .item = ITEM_LOVE_BALL,
        .amount = 5,
        .month = 2,
        .firstDay = 14,
        .lastDay = 14,
    },
    [JADE_HOLIDAY_POKEMON_DAY] =
    {
        .greeting = COMPOUND_STRING("Happy POKéMON Day!\pLet's celebrate every POKéMON\nyou've met, and those to come."),
        .item = ITEM_CHERISH_BALL,
        .amount = 5,
        .month = 2,
        .firstDay = 27,
        .lastDay = 27,
    },
    [JADE_HOLIDAY_WOMENS_DAY] =
    {
        .greeting = COMPOUND_STRING("Happy International Women's Day!\pFlowers are the custom today.\nThis seed will grow into one."),
        .item = ITEM_MIRACLE_SEED,
        .amount = 1,
        .month = 3,
        .firstDay = 8,
        .lastDay = 8,
    },
    [JADE_HOLIDAY_LABOUR_DAY] =
    {
        .greeting = COMPOUND_STRING("Happy Labour Day!\pYou and your POKéMON work so hard.\nTake it easy today."),
        .item = ITEM_PP_UP,
        .amount = 2,
        .month = 5,
        .firstDay = 1,
        .lastDay = 1,
    },
    [JADE_HOLIDAY_FRIENDSHIP_DAY] =
    {
        .greeting = COMPOUND_STRING("Happy Friendship Day!\pMay you make many new friends\non your journey."),
        .item = ITEM_FRIEND_BALL,
        .amount = 5,
        .month = 7,
        .firstDay = 30,
        .lastDay = 30,
    },
    [JADE_HOLIDAY_HALLOWEEN] =
    {
        .greeting = COMPOUND_STRING("Happy Halloween!\pTrick or treat? For you, a treat.\nIt's a little spooky, though…"),
        .item = ITEM_DUSK_STONE,
        .amount = 1,
        .month = 10,
        .firstDay = 31,
        .lastDay = 31,
    },
    [JADE_HOLIDAY_CHRISTMAS] =
    {
        .greeting = COMPOUND_STRING("Merry Christmas, {PLAYER}!\pDELIBIRD left this here for you.\nYou must have been good this year!"),
        .item = ITEM_ABILITY_PATCH,
        .amount = 1,
        .month = 12,
        .firstDay = 25,
        .lastDay = 31,
    },
    [JADE_HOLIDAY_LUNAR_NEW_YEAR] =
    {
        .greeting = COMPOUND_STRING("Happy Lunar New Year!\pThis red envelope is for you.\nMay it bring you good fortune!"),
        .item = ITEM_NUGGET,
        .amount = 2,
        .dates = sLunarNewYear,
    },
    [JADE_HOLIDAY_HOLI] =
    {
        .greeting = COMPOUND_STRING("Happy Holi!\pMay your day be as bright as\nthese BERRIES."),
        .item = ITEM_LUM_BERRY,
        .amount = 5,
        .dates = sHoli,
    },
    [JADE_HOLIDAY_EID_AL_FITR] =
    {
        .greeting = COMPOUND_STRING("Eid Mubarak!\pWe're sharing sweets today.\nPlease, have some!"),
        .item = ITEM_BIG_MALASADA,
        .amount = 3,
        .dates = sEidAlFitr,
    },
    [JADE_HOLIDAY_EASTER] =
    {
        .greeting = COMPOUND_STRING("Happy Easter!\pI found this in our egg hunt.\nIt's even shaped like an egg!"),
        .item = ITEM_OVAL_STONE,
        .amount = 1,
        .dates = sEaster,
    },
    [JADE_HOLIDAY_EID_AL_ADHA] =
    {
        .greeting = COMPOUND_STRING("Eid Mubarak!\pToday is a day for sharing food.\nPlease, take these."),
        .item = ITEM_SITRUS_BERRY,
        .amount = 5,
        .dates = sEidAlAdha,
    },
    [JADE_HOLIDAY_MID_AUTUMN] =
    {
        .greeting = COMPOUND_STRING("Happy Mid-Autumn Festival!\pThe moon is at its fullest.\nThis stone shines just like it."),
        .item = ITEM_MOON_STONE,
        .amount = 1,
        .dates = sMidAutumn,
    },
    [JADE_HOLIDAY_DIWALI] =
    {
        .greeting = COMPOUND_STRING("Happy Diwali!\pMay your path always be bright.\nThis stone glows like a lamp."),
        .item = ITEM_SHINY_STONE,
        .amount = 1,
        .dates = sDiwali,
    },
};

STATIC_ASSERT(JADE_HOLIDAY_COUNT <= JADE_HOLIDAY_SLOTS, JadeHolidaysFitInTheSave);

static EWRAM_DATA u8 sHoliday = 0;      // the one being given
static EWRAM_DATA u8 sHolidayYear = 0;
static EWRAM_DATA u8 sTestHoliday = 0;  // `jade.py play --holiday`: the next visit's holiday

const struct JadeHoliday *JadeHoliday_Get(u32 holiday)
{
    return &sHolidays[holiday];
}

// year = 2000 + year.
bool32 JadeHoliday_IsOn(u32 holiday, u32 year, u32 month, u32 day)
{
    const struct JadeHoliday *info = &sHolidays[holiday];
    const u8 *date;
    s32 distance;

    if (info->dates == NULL)
        return month == info->month && day >= info->firstDay && day <= info->lastDay;
    if (year < JADE_HOLIDAY_FIRST_YEAR || year > JADE_HOLIDAY_LAST_YEAR)
        return FALSE;
    date = info->dates[year - JADE_HOLIDAY_FIRST_YEAR];
    distance = ConvertDateToDayCount(year, month, day) - ConvertDateToDayCount(year, date[0], date[1]);
    return distance >= -1 && distance <= 1;
}

// The first holiday of that day whose gift wasn't taken this year. JADE_HOLIDAY_COUNT: none.
u32 JadeHoliday_FindUnclaimed(u32 year, u32 month, u32 day)
{
    u32 i;

    if (year < 26) // the clock was never set, or its battery is dead (it reads 2000): the game came out in 2026
        return JADE_HOLIDAY_COUNT;
    for (i = 0; i < JADE_HOLIDAY_COUNT; i++)
    {
        if (gSaveBlock3Ptr->jadeHolidayYear[i] != year && JadeHoliday_IsOn(i, year, month, day))
            return i;
    }
    return JADE_HOLIDAY_COUNT;
}

// VAR_RESULT = there is a gift today: its greeting is in gStringVar4, item and amount in VAR_0x8004 and VAR_0x8005.
u16 JadeHoliday_PrepareGift(void)
{
    if (JadeDev_IsBootRom() && gJadeDevBootMode == JADE_DEV_BOOT_HOLIDAY)
    {
        sHoliday = sTestHoliday;
        sHolidayYear = 0;
    }
    else
    {
        struct SiiRtcInfo rtc;

        RtcGetInfo(&rtc); // the clock's own date: the in-game day count starts from the clock Mom has the player set
        sHolidayYear = ConvertBcdToBinary(rtc.year);
        sHoliday = JadeHoliday_FindUnclaimed(sHolidayYear, ConvertBcdToBinary(rtc.month), ConvertBcdToBinary(rtc.day));
    }
    if (sHoliday >= JADE_HOLIDAY_COUNT)
        return FALSE;

    StringExpandPlaceholders(gStringVar4, sHolidays[sHoliday].greeting);
    gSpecialVar_0x8004 = sHolidays[sHoliday].item;
    gSpecialVar_0x8005 = sHolidays[sHoliday].amount;
    return TRUE;
}

// The gift is in the Bag: not again this year.
void JadeHoliday_Claim(void)
{
    gSaveBlock3Ptr->jadeHolidayYear[sHoliday] = sHolidayYear;
    sTestHoliday = (sHoliday + 1) % JADE_HOLIDAY_COUNT;
}

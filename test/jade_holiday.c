#include "global.h"
#include "event_data.h"
#include "item.h"
#include "jade_holiday.h"
#include "rtc.h"
#include "string_util.h"
#include "text.h"
#include "constants/items.h"
#include "test/test.h"

// Project Jade (G22-e): the nurse's holiday gifts (src/jade_holiday.c).

static void ResetHolidays(void)
{
    memset(gSaveBlock3Ptr->jadeHolidayYear, 0, sizeof(gSaveBlock3Ptr->jadeHolidayYear));
}

TEST("Holidays: fixed ones come on their day, Christmas until New Year's Eve (G22-e)")
{
    ResetHolidays();
    EXPECT_EQ(JadeHoliday_FindUnclaimed(27, 1, 1), JADE_HOLIDAY_NEW_YEAR);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(27, 1, 2), JADE_HOLIDAY_COUNT);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(27, 2, 27), JADE_HOLIDAY_POKEMON_DAY);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(27, 10, 31), JADE_HOLIDAY_HALLOWEEN);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(26, 12, 24), JADE_HOLIDAY_COUNT);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(26, 12, 25), JADE_HOLIDAY_CHRISTMAS);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(26, 12, 31), JADE_HOLIDAY_CHRISTMAS);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(50, 12, 31), JADE_HOLIDAY_CHRISTMAS); // past the moving holidays' table
}

TEST("Holidays: moving ones come on their date, the day before and the day after (G22-e)")
{
    u32 i;
    static const struct { u8 holiday, year, month, day; } dates[] =
    {
        {JADE_HOLIDAY_LUNAR_NEW_YEAR, 27, 2, 6},
        {JADE_HOLIDAY_HOLI, 28, 3, 11},
        {JADE_HOLIDAY_EID_AL_FITR, 27, 3, 9},
        {JADE_HOLIDAY_EASTER, 27, 3, 28},
        {JADE_HOLIDAY_EID_AL_ADHA, 28, 5, 5},
        {JADE_HOLIDAY_MID_AUTUMN, 30, 9, 12},
        {JADE_HOLIDAY_DIWALI, 36, 10, 18},
    };

    for (i = 0; i < ARRAY_COUNT(dates); i++)
    {
        EXPECT(!JadeHoliday_IsOn(dates[i].holiday, dates[i].year, dates[i].month, dates[i].day - 2));
        EXPECT(JadeHoliday_IsOn(dates[i].holiday, dates[i].year, dates[i].month, dates[i].day - 1));
        EXPECT(JadeHoliday_IsOn(dates[i].holiday, dates[i].year, dates[i].month, dates[i].day));
        EXPECT(JadeHoliday_IsOn(dates[i].holiday, dates[i].year, dates[i].month, dates[i].day + 1));
        EXPECT(!JadeHoliday_IsOn(dates[i].holiday, dates[i].year, dates[i].month, dates[i].day + 2));
    }
    // over the end of a month, in a leap year and not
    EXPECT(JadeHoliday_IsOn(JADE_HOLIDAY_HOLI, 29, 2, 28));
    EXPECT(JadeHoliday_IsOn(JADE_HOLIDAY_EASTER, 29, 3, 31));
    EXPECT(!JadeHoliday_IsOn(JADE_HOLIDAY_DIWALI, 26, 11, 8)); // before the table
    EXPECT(!JadeHoliday_IsOn(JADE_HOLIDAY_DIWALI, 37, 11, 7)); // after it
}

TEST("Holidays: every holiday comes in every year of the table (G22-e)")
{
    u32 holiday, year, month, day, days;

    for (year = JADE_HOLIDAY_FIRST_YEAR; year <= JADE_HOLIDAY_LAST_YEAR; year++)
    {
        for (holiday = 0; holiday < JADE_HOLIDAY_COUNT; holiday++)
        {
            days = 0;
            for (month = 1; month <= 12; month++)
            {
                for (day = 1; day <= sNumDaysInMonths[month - 1] + (month == 2 && IsLeapYear(year)); day++)
                    days += JadeHoliday_IsOn(holiday, year, month, day);
            }
            if (holiday == JADE_HOLIDAY_CHRISTMAS)
                EXPECT_EQ(days, 7);
            else
                EXPECT_EQ(days, JadeHoliday_Get(holiday)->dates != NULL ? 3 : 1);
        }
    }
}

TEST("Holidays: a gift comes once a year; two on one day come one after the other (G22-e)")
{
    ResetHolidays();
    // February 14, 2029: Valentine's Day, the day after Lunar New Year, and Eid al-Fitr
    EXPECT_EQ(JadeHoliday_FindUnclaimed(29, 2, 14), JADE_HOLIDAY_VALENTINE);
    gSaveBlock3Ptr->jadeHolidayYear[JADE_HOLIDAY_VALENTINE] = 29;
    EXPECT_EQ(JadeHoliday_FindUnclaimed(29, 2, 14), JADE_HOLIDAY_LUNAR_NEW_YEAR);
    gSaveBlock3Ptr->jadeHolidayYear[JADE_HOLIDAY_LUNAR_NEW_YEAR] = 29;
    EXPECT_EQ(JadeHoliday_FindUnclaimed(29, 2, 14), JADE_HOLIDAY_EID_AL_FITR);
    gSaveBlock3Ptr->jadeHolidayYear[JADE_HOLIDAY_EID_AL_FITR] = 29;
    EXPECT_EQ(JadeHoliday_FindUnclaimed(29, 2, 14), JADE_HOLIDAY_COUNT);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(30, 2, 14), JADE_HOLIDAY_VALENTINE);
    ResetHolidays();
}

TEST("Holidays: a clock that was reset to 2000 gives nothing (G22-e)")
{
    ResetHolidays();
    EXPECT_EQ(JadeHoliday_FindUnclaimed(0, 1, 1), JADE_HOLIDAY_COUNT);
    EXPECT_EQ(JadeHoliday_FindUnclaimed(0, 12, 25), JADE_HOLIDAY_COUNT);
}

TEST("Holidays: every gift is a real item, with a greeting that fits the box (G22-e)")
{
    u32 i, j, start;
    u8 line[100];

    for (i = 0; i < JADE_HOLIDAY_COUNT; i++)
    {
        const struct JadeHoliday *holiday = JadeHoliday_Get(i);

        EXPECT_NE(holiday->item, ITEM_NONE);
        EXPECT_GT(holiday->amount, 0);
        ClearBag();
        EXPECT(AddBagItem(holiday->item, holiday->amount));
        StringExpandPlaceholders(gStringVar4, holiday->greeting);
        for (j = 0, start = 0; ; j++)
        {
            if (gStringVar4[j] == CHAR_NEWLINE || gStringVar4[j] == CHAR_PROMPT_CLEAR || gStringVar4[j] == EOS)
            {
                EXPECT_LT(j - start, sizeof(line));
                memcpy(line, &gStringVar4[start], j - start);
                line[j - start] = EOS;
                EXPECT_LE(GetStringWidth(FONT_NORMAL, line, 0), 208);
                start = j + 1;
            }
            if (gStringVar4[j] == EOS)
                break;
        }
    }
    ClearBag();
}

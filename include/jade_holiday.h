#ifndef GUARD_JADE_HOLIDAY_H
#define GUARD_JADE_HOLIDAY_H

// Project Jade (G22-e): holiday gifts from the Pokémon Center nurse, by the date of the cartridge clock (in mGBA, the
// PC's). See jade/docs/flows/98-mail-delivery.md.

#include "constants/jade_holiday.h"

// Moving holidays have dates for these years (2000 + n); after the last one only the fixed ones are left.
#define JADE_HOLIDAY_FIRST_YEAR 27
#define JADE_HOLIDAY_LAST_YEAR  36
#define JADE_HOLIDAY_YEARS      (JADE_HOLIDAY_LAST_YEAR - JADE_HOLIDAY_FIRST_YEAR + 1)

struct JadeHoliday
{
    const u8 *greeting;
    const u8 (*dates)[2];   // {month, day} per year from JADE_HOLIDAY_FIRST_YEAR; NULL: the fixed date below
    u16 item;
    u8 amount;
    u8 month;
    u8 firstDay;
    u8 lastDay;
};

const struct JadeHoliday *JadeHoliday_Get(u32 holiday);
bool32 JadeHoliday_IsOn(u32 holiday, u32 year, u32 month, u32 day);
u32 JadeHoliday_FindUnclaimed(u32 year, u32 month, u32 day);
u16 JadeHoliday_PrepareGift(void);
void JadeHoliday_Claim(void);

#endif // GUARD_JADE_HOLIDAY_H

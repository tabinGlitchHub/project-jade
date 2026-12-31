#include "global.h"
#include "jade_sim_chamber.h"
#include "battle.h"
#include "battle_setup.h"
#include "bg.h"
#include "credits.h"
#include "difficulty.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "hall_of_fame.h"
#include "item.h"
#include "jade_journey.h"
#include "jade_quests.h"
#include "jade_run_settings.h"
#include "jade_size.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokeball.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "region_map.h"
#include "rtc.h"
#include "save.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "test_runner.h"
#include "text.h"
#include "window.h"
#include "constants/flags.h"
#include "constants/game_stat.h"
#include "constants/jade_size.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Project Jade (goal 33, user 2026-12-31): the Hall of Fame JOURNEY RECORD (flow 95 §14, mock
// jade/tools/hof_stats_mock.py). After the Hall of Fame has shown the team and the trainer: four pages (JOURNEY,
// BATTLES, POKéMON, FUN FACTS), L/R or the D-pad turn them, A goes on, B goes back; A on the last page saves the game
// (the Hall of Fame no longer saves before showing the team) and the credits start.
//
// Counters: game stats 53-63 (the 11 slots vanilla left free) and SaveBlock1 jadeJourney (44 bytes), from hooks in the
// battle engine, the field and Jade's own features (each hook calls one JadeJourney_On* below). Most-used and MVP pages
// were dropped (user: not worth the save space). Worked out when the screen opens: win rate, best friend (the party's
// highest friendship), top ball and biggest Pokémon (party and boxes), quests done.

#define SAVE ((struct JadeJourneySave *)&gSaveBlock1Ptr->jadeJourney)
#define NUM_TOWNS (MAPSEC_EVER_GRANDE_CITY - MAPSEC_LITTLEROOT_TOWN + 1)

static u16 GetToday(void)
{
    RtcCalcLocalTime();
    return gLocalTime.days;
}

static void AddStat(u32 stat, u32 amount)
{
    u32 value = GetGameStat(stat);

    value = (value + amount > 0xFFFFFF) ? 0xFFFFFF : value + amount;
    SetGameStat(stat, value);
}

static void Inc16(u16 *counter)
{
    if (*counter < 0xFFFF)
        (*counter)++;
}

// Test battles run as recorded link battles: they count, so the tests can check the counters.
static bool32 IsCountedBattle(void)
{
    if (gTestRunnerEnabled)
        return TRUE;
    if (JadeSim_IsActive())
        return FALSE; // the simulation chamber (G34) is practice
    return !HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER
                            | BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_CATCH_TUTORIAL);
}

// The player's own battlers: not an in-game partner's (Steven at Mossdeep, multi battles)
static bool32 IsPlayersOwn(enum BattlerId battler)
{
    if (!IsOnPlayerSide(battler))
        return FALSE;
    return !(HasAnyBattleFlags(BATTLE_TYPE_INGAME_PARTNER | BATTLE_TYPE_MULTI)
             && GetBattlerPosition(battler) == B_POSITION_PLAYER_RIGHT);
}

// --- the save -----------------------------------------------------------------------------------------------

void JadeJourney_NewGame(void)
{
    memset(SAVE, 0, sizeof(*SAVE));
    SAVE->magic = JADE_JOURNEY_MAGIC;
    SAVE->startDay = GetToday();
    for (u32 i = GAME_STAT_JADE_WINS; i <= GAME_STAT_JADE_ONE_HIT_KOS; i++)
        SetGameStat(i, 0);
}

// A save from before goal 33: game stats 53-63 hold raw zeros, which read as the encryption key. Cleared once; the
// counters start from now, the days on the road from today.
void JadeJourney_UpgradeSave(void)
{
    if (SAVE->magic != JADE_JOURNEY_MAGIC)
        JadeJourney_NewGame();
}

// --- counters -----------------------------------------------------------------------------------------------

void JadeJourney_AddMoneyEarned(u32 amount)
{
    AddStat(GAME_STAT_JADE_MONEY_EARNED, amount);
}

static bool32 IsCloseCall(void)
{
    u32 alive = 0;
    struct Pokemon *last = NULL;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG)
         && GetMonData(mon, MON_DATA_HP) != 0)
        {
            alive++;
            last = mon;
        }
    }
    return alive == 1 && GetMonData(last, MON_DATA_HP) * 4 <= GetMonData(last, MON_DATA_MAX_HP);
}

// HandleEndTurn_FinishBattle (battle_main.c), once per battle
void JadeJourney_OnBattleEnd(void)
{
    if (!IsCountedBattle())
        return;
    if (gBattleOutcome == B_OUTCOME_WON && HasAnyBattleFlags(BATTLE_TYPE_TRAINER))
    {
        IncrementGameStat(GAME_STAT_JADE_WINS);
        Inc16(&SAVE->curStreak);
        if (SAVE->curStreak > SAVE->bestStreak)
            SAVE->bestStreak = SAVE->curStreak;
        if (TRAINER_BATTLE_PARAM.isRematch)
            IncrementGameStat(GAME_STAT_JADE_REMATCHES_WON);
        if (IsCloseCall())
            IncrementGameStat(GAME_STAT_JADE_CLOSE_CALLS);
    }
    else if (gBattleOutcome == B_OUTCOME_LOST || gBattleOutcome == B_OUTCOME_DREW)
    {
        IncrementGameStat(GAME_STAT_JADE_LOSSES);
        SAVE->curStreak = 0;
    }
    if (!HasAnyBattleFlags(BATTLE_TYPE_TRAINER) && gBattleResults.shinyWildMon)
        IncrementGameStat(GAME_STAT_JADE_SHINIES);
}

// SetValuesOnFaint (battle_util.c), once per faint
void JadeJourney_OnFaint(enum BattlerId battler)
{
    if (!IsCountedBattle())
        return;
    if (!IsOnPlayerSide(battler))
    {
        IncrementGameStat(GAME_STAT_JADE_KNOCKOUTS);
    }
    else if (IsPlayersOwn(battler))
    {
        IncrementGameStat(GAME_STAT_JADE_OWN_FAINTED);
        if (JadeRun_IsNuzlocke())
            Inc16(&SAVE->fallen);
    }
}

// A move's damage took the target from full HP to 0 (battle_move_resolution.c)
void JadeJourney_NoteOneHit(enum BattlerId battlerDef, enum BattlerId battlerAtk)
{
    if (IsCountedBattle() && !IsOnPlayerSide(battlerDef) && IsOnPlayerSide(battlerAtk))
        IncrementGameStat(GAME_STAT_JADE_ONE_HIT_KOS);
}

// FinalizeCapture (battle_script_commands.c): the ball that caught it was the battle's first
void JadeJourney_OnCatch(void)
{
    u32 thrown = 0;

    for (u32 i = 0; i < POKEBALL_COUNT; i++)
        thrown += gBattleResults.catchAttempts[i];
    if (thrown == 1)
        IncrementGameStat(GAME_STAT_JADE_FIRST_BALL);
}

void JadeJourney_OnEggBred(void)
{
    IncrementGameStat(GAME_STAT_JADE_EGGS_BRED);
}

void JadeJourney_OnRareCandy(void)
{
    Inc16(&SAVE->rareCandies);
}

void JadeJourney_OnMegaEvolution(enum BattlerId battler)
{
    if (IsCountedBattle() && IsPlayersOwn(battler))
        Inc16(&SAVE->megaEvolutions);
}

void JadeJourney_OnRepel(void)
{
    Inc16(&SAVE->repels);
}

void JadeJourney_OnSoar(void)
{
    Inc16(&SAVE->soared);
}

void JadeJourney_OnSurfRaceWin(void)
{
    Inc16(&SAVE->surfRacesWon);
}

void JadeJourney_OnMailDelivered(void)
{
    Inc16(&SAVE->mailDelivered);
}

void JadeJourney_ItemFound(void)
{
    Inc16(&SAVE->itemsFound);
}

static void UpdateSession(void)
{
    static bool8 sStarted;
    static u32 sStartMinutes;
    u32 now = gSaveBlock2Ptr->playTimeHours * 60 + gSaveBlock2Ptr->playTimeMinutes;

    if (!sStarted || now < sStartMinutes)
    {
        sStarted = TRUE;
        sStartMinutes = now;
    }
    if (now - sStartMinutes > SAVE->longestSession)
        SAVE->longestSession = min(now - sStartMinutes, 0xFFFF);
}

// LoadMapFromWarp / LoadMapFromCameraTransition (overworld.c): a visit to a town or city each time its section is
// entered from another one (a building keeps its town's section)
void JadeJourney_OnMapEntered(void)
{
    static u16 sLastMapSecPlusOne; // 0: none yet (bss: a static here may not start non-zero)
    u32 mapsec = gMapHeader.regionMapSectionId;

    UpdateSession();
    if (mapsec + 1 != sLastMapSecPlusOne && mapsec >= MAPSEC_LITTLEROOT_TOWN && mapsec <= MAPSEC_EVER_GRANDE_CITY
     && SAVE->townVisits[mapsec - MAPSEC_LITTLEROOT_TOWN] < 0xFF)
        SAVE->townVisits[mapsec - MAPSEC_LITTLEROOT_TOWN]++;
    sLastMapSecPlusOne = mapsec + 1;
}

void JadeJourney_OnSeasonShown(u32 season)
{
    if (season < 8)
        SAVE->seasonsSeen |= 1 << season;
}

// --- the screen -----------------------------------------------------------------------------------------------

#include "data/jade_journey_gfx.h"

enum { WIN_HEADER, WIN_CARD, WIN_FOOTER, WIN_COUNT };
enum { PAGE_JOURNEY, PAGE_BATTLES, PAGE_POKEMON, PAGE_FUN, PAGE_COUNT };

enum
{
    COL_CLEAR, COL_WHITE, COL_INK, COL_INK_SHADOW, COL_RED, COL_DIM, COL_GOLD, COL_GOLD_SHADOW, COL_TEAL,
    COL_CREAM_DARK, COL_HDR_SHADOW, COL_DOT_OFF, COL_GOLD_DARK, COL_NOTE, COL_DARK_SHADOW,
};

// Colours 1-3 are the key icons' (white, dark, light), as they are copied into the window as they are
static const u16 sTextPal[16] =
{
    [COL_CLEAR] = RGB(0, 0, 0),             [COL_WHITE] = RGB(31, 31, 31),       [COL_INK] = RGB(5, 6, 7),
    [COL_INK_SHADOW] = RGB(25, 24, 23),     [COL_RED] = RGB(29, 8, 8),           [COL_DIM] = RGB(15, 14, 12),
    [COL_GOLD] = RGB(31, 26, 9),            [COL_GOLD_SHADOW] = RGB(12, 8, 2),   [COL_TEAL] = RGB(21, 27, 28),
    [COL_CREAM_DARK] = RGB(28, 26, 23),     [COL_HDR_SHADOW] = RGB(8, 9, 10),    [COL_DOT_OFF] = RGB(8, 10, 12),
    [COL_GOLD_DARK] = RGB(21, 15, 3),       [COL_NOTE] = RGB(21, 18, 13),        [COL_DARK_SHADOW] = RGB(3, 5, 7),
};

static const u8 sColorsHeader[] = {COL_CLEAR, COL_GOLD, COL_GOLD_SHADOW};
static const u8 sColorsHeaderSmall[] = {COL_CLEAR, COL_WHITE, COL_HDR_SHADOW};
static const u8 sColorsName[] = {COL_CLEAR, COL_WHITE, COL_DARK_SHADOW};
static const u8 sColorsTeal[] = {COL_CLEAR, COL_TEAL, COL_DARK_SHADOW};
static const u8 sColorsLabel[] = {COL_CLEAR, COL_DIM, COL_CLEAR};
static const u8 sColorsValue[] = {COL_CLEAR, COL_INK, COL_INK_SHADOW};
static const u8 sColorsNote[] = {COL_CLEAR, COL_NOTE, COL_CLEAR};

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
    {.bg = 3, .charBaseIndex = 2, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_HEADER] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 30, .height = 4, .paletteNum = 15, .baseBlock = 1},
    [WIN_CARD]   = {.bg = 0, .tilemapLeft = 1, .tilemapTop = 4, .width = 28, .height = 14, .paletteNum = 15, .baseBlock = 121},
    [WIN_FOOTER] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 18, .width = 30, .height = 2, .paletteNum = 15, .baseBlock = 513},
    DUMMY_WIN_TEMPLATE,
};

static const u8 *const sPageTitles[PAGE_COUNT] =
{
    [PAGE_JOURNEY] = COMPOUND_STRING("JOURNEY"),   [PAGE_BATTLES] = COMPOUND_STRING("BATTLES"),
    [PAGE_POKEMON] = COMPOUND_STRING("POKéMON"),   [PAGE_FUN] = COMPOUND_STRING("FUN FACTS"),
};

#define MAX_ROWS 16
#define VALUE_LEN 24

struct Row
{
    const u8 *label;
    u8 value[VALUE_LEN];
    const u8 *note;
};

struct JourneyRecord
{
    u8 page;
    bool8 saveAfter;
    u8 state;
    u8 timer;
    u8 numRows;
    struct Row rows[MAX_ROWS];
    // worked out once
    u16 bestFriendSpecies;
    u8 bestFriendName[POKEMON_NAME_LENGTH + 1];
    u16 topBall;
    u16 biggestSpecies;
    u8 biggestSize;
};

static EWRAM_DATA struct JourneyRecord *sRecord = NULL;
static EWRAM_DATA u16 *sBg3Tilemap = NULL;

static void Task_Record(u8 taskId);

static u8 *Num(u8 *dst, u32 value)
{
    u8 digits[12];
    u32 n = 0;

    do
    {
        digits[n++] = CHAR_0 + value % 10;
        value /= 10;
    } while (value != 0);
    while (n != 0)
    {
        *dst++ = digits[--n];
        if (n != 0 && n % 3 == 0)
            *dst++ = CHAR_COMMA;
    }
    *dst = EOS;
    return dst;
}

static u8 *Time(u8 *dst, u32 hours, u32 minutes)
{
    dst = Num(dst, hours);
    *dst++ = CHAR_COLON;
    return ConvertIntToDecimalStringN(dst, minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
}

static u32 CountBadges(void)
{
    u32 n = 0;

    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
        n += FlagGet(flag) ? 1 : 0;
    return n;
}

static u32 DaysOnTheRoad(void)
{
    u16 today = GetToday();

    return (today >= SAVE->startDay) ? today - SAVE->startDay + 1 : 1;
}

static u32 SizeRank(u32 size)
{
    switch (size)
    {
    case JADE_SIZE_S:  return 0;
    case JADE_SIZE_M:  return 1;
    case JADE_SIZE_L:  return 2;
    default:           return 3;
    }
}

static void ConsiderOwned(struct BoxPokemon *boxMon, u16 *ballCounts, u32 *bestKey)
{
    u32 species = GetBoxMonData(boxMon, MON_DATA_SPECIES);
    u32 ball, size, key;

    if (species == SPECIES_NONE || GetBoxMonData(boxMon, MON_DATA_IS_EGG))
        return;
    ball = GetBoxMonData(boxMon, MON_DATA_POKEBALL);
    if (ball < POKEBALL_COUNT && ballCounts[ball] < 0xFFFF)
        ballCounts[ball]++;
    size = JadeSize_Shown(species, GetBoxMonData(boxMon, MON_DATA_JADE_SIZE));
    key = (SizeRank(size) << 16) | min(gSpeciesInfo[species].height, 0xFFFF);
    if (key > *bestKey)
    {
        *bestKey = key;
        sRecord->biggestSpecies = species;
        sRecord->biggestSize = size;
    }
}

static void WorkOutOwned(void)
{
    u16 ballCounts[POKEBALL_COUNT] = {0};
    u32 bestKey = 0, bestFriendship = 0;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 friendship;

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        ConsiderOwned(&mon->box, ballCounts, &bestKey);
        friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
        if (friendship >= bestFriendship)
        {
            bestFriendship = friendship;
            sRecord->bestFriendSpecies = GetMonData(mon, MON_DATA_SPECIES);
            GetMonData(mon, MON_DATA_NICKNAME, sRecord->bestFriendName);
        }
    }
    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
        for (u32 pos = 0; pos < IN_BOX_COUNT; pos++)
            ConsiderOwned(GetBoxedMonPtr(box, pos), ballCounts, &bestKey);
    sRecord->topBall = 0;
    for (u32 ball = 1; ball < POKEBALL_COUNT; ball++)
        if (ballCounts[ball] > ballCounts[sRecord->topBall])
            sRecord->topBall = ball;
}

static struct Row *AddRow(const u8 *label)
{
    struct Row *row = &sRecord->rows[sRecord->numRows++];

    row->label = label;
    row->value[0] = EOS;
    row->note = NULL;
    return row;
}

static void AddNum(const u8 *label, u32 value)
{
    Num(AddRow(label)->value, value);
}

static void AddText(const u8 *label, const u8 *text)
{
    StringCopyN(AddRow(label)->value, text, VALUE_LEN - 1);
}

static void BuildRows(u32 page)
{
    struct Row *row;
    u32 wins, losses, quests = 0;
    const u8 *ball;

    sRecord->numRows = 0;
    switch (page)
    {
    case PAGE_JOURNEY:
        row = AddRow(COMPOUND_STRING("PLAY TIME"));
        Time(row->value, gSaveBlock2Ptr->playTimeHours, gSaveBlock2Ptr->playTimeMinutes);
        AddNum(COMPOUND_STRING("DAYS ON THE ROAD"), DaysOnTheRoad());
        AddNum(COMPOUND_STRING("STEPS TAKEN"), GetGameStat(GAME_STAT_STEPS));
        AddNum(COMPOUND_STRING("BADGES"), CountBadges());
        row = AddRow(COMPOUND_STRING("POKéDEX"));
        {
            bool32 national = IsNationalPokedexEnabled();
            u8 *end = Num(row->value, national ? GetNationalPokedexCount(FLAG_GET_CAUGHT) : GetHoennPokedexCount(FLAG_GET_CAUGHT));
            end = StringCopy(end, COMPOUND_STRING(" / "));
            Num(end, national ? GetNationalPokedexCount(FLAG_GET_SEEN) : GetHoennPokedexCount(FLAG_GET_SEEN));
        }
        row->note = COMPOUND_STRING("caught / seen");
        row = AddRow(COMPOUND_STRING("MONEY EARNED"));
        row->value[0] = CHAR_CURRENCY;
        Num(&row->value[1], GetGameStat(GAME_STAT_JADE_MONEY_EARNED));
        for (u32 quest = 0; quest < JADE_QUEST_COUNT; quest++)
            quests += (JadeQuests_GetStatus(quest) == JQS_DONE);
        AddNum(COMPOUND_STRING("QUESTS DONE"), quests);
        row = AddRow(COMPOUND_STRING("FIRST CHAMPION"));
        {
            u32 first = GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME);
            Time(row->value, first >> 16, (first >> 8) & 0xFF);
        }
        break;
    case PAGE_BATTLES:
        wins = GetGameStat(GAME_STAT_JADE_WINS);
        losses = GetGameStat(GAME_STAT_JADE_LOSSES);
        AddNum(COMPOUND_STRING("BATTLES"), GetGameStat(GAME_STAT_TOTAL_BATTLES));
        AddNum(COMPOUND_STRING("TRAINERS"), GetGameStat(GAME_STAT_TRAINER_BATTLES));
        AddNum(COMPOUND_STRING("WILD"), GetGameStat(GAME_STAT_WILD_BATTLES));
        AddNum(COMPOUND_STRING("WINS"), wins);
        AddNum(COMPOUND_STRING("LOSSES"), losses);
        row = AddRow(COMPOUND_STRING("WIN RATE"));
        if (wins + losses == 0)
        {
            StringCopy(row->value, COMPOUND_STRING("-"));
        }
        else
        {
            u32 tenths = (wins * 1000 + (wins + losses) / 2) / (wins + losses); // rounded
            u8 *end = Num(row->value, tenths / 10);
            *end++ = CHAR_PERIOD;
            *end++ = CHAR_0 + tenths % 10;
            *end++ = CHAR_PERCENT;
            *end = EOS;
        }
        AddNum(COMPOUND_STRING("KNOCKOUTS"), GetGameStat(GAME_STAT_JADE_KNOCKOUTS));
        AddNum(COMPOUND_STRING("OWN FAINTED"), GetGameStat(GAME_STAT_JADE_OWN_FAINTED));
        AddNum(COMPOUND_STRING("BEST WIN STREAK"), SAVE->bestStreak);
        AddNum(COMPOUND_STRING("REMATCHES WON"), GetGameStat(GAME_STAT_JADE_REMATCHES_WON));
        AddNum(COMPOUND_STRING("CLOSE CALLS"), GetGameStat(GAME_STAT_JADE_CLOSE_CALLS));
        AddNum(COMPOUND_STRING("ONE-HIT KOs"), GetGameStat(GAME_STAT_JADE_ONE_HIT_KOS));
        break;
    case PAGE_POKEMON:
        AddNum(COMPOUND_STRING("ENCOUNTERED"), GetGameStat(GAME_STAT_WILD_BATTLES));
        AddNum(COMPOUND_STRING("CAUGHT"), GetGameStat(GAME_STAT_POKEMON_CAPTURES));
        AddNum(COMPOUND_STRING("FIRST-BALL CATCHES"), GetGameStat(GAME_STAT_JADE_FIRST_BALL));
        AddNum(COMPOUND_STRING("SHINY FOUND"), GetGameStat(GAME_STAT_JADE_SHINIES));
        AddNum(COMPOUND_STRING("EVOLVED"), GetGameStat(GAME_STAT_EVOLVED_POKEMON));
        AddNum(COMPOUND_STRING("EGGS BRED"), GetGameStat(GAME_STAT_JADE_EGGS_BRED));
        AddNum(COMPOUND_STRING("EGGS HATCHED"), GetGameStat(GAME_STAT_HATCHED_EGGS));
        AddNum(COMPOUND_STRING("TRADED"), GetGameStat(GAME_STAT_POKEMON_TRADES));
        if (JadeRun_IsNuzlocke())
            AddNum(COMPOUND_STRING("FALLEN (NUZLOCKE)"), SAVE->fallen);
        if (sRecord->biggestSpecies != SPECIES_NONE)
        {
            static const u8 *const sSizeNames[JADE_SIZE_COUNT] =
            {
                [JADE_SIZE_S] = COMPOUND_STRING("S "), [JADE_SIZE_M] = COMPOUND_STRING("M "),
                [JADE_SIZE_L] = COMPOUND_STRING("L "), [JADE_SIZE_XL] = COMPOUND_STRING("XL "),
            };
            row = AddRow(COMPOUND_STRING("BIGGEST"));
            StringCopy(StringCopy(row->value, sSizeNames[sRecord->biggestSize]), GetSpeciesName(sRecord->biggestSpecies));
        }
        ball = (sRecord->topBall != 0) ? GetItemName(gPokeBalls[sRecord->topBall].itemId) : COMPOUND_STRING("-");
        AddText(COMPOUND_STRING("TOP BALL"), ball);
        if (sRecord->bestFriendSpecies != SPECIES_NONE)
            AddText(COMPOUND_STRING("BEST FRIEND"), sRecord->bestFriendName);
        AddNum(COMPOUND_STRING("FISH HOOKED"), GetGameStat(GAME_STAT_FISHING_ENCOUNTERS));
        AddNum(COMPOUND_STRING("POKéMON CENTERS"), GetGameStat(GAME_STAT_USED_POKECENTER));
        AddNum(COMPOUND_STRING("RARE CANDIES"), SAVE->rareCandies);
        AddNum(COMPOUND_STRING("MEGA EVOLUTIONS"), SAVE->megaEvolutions);
        break;
    case PAGE_FUN:
    {
        u32 bestTown = 0, seasons = 0;

        AddNum(COMPOUND_STRING("STRUGGLED"), GetGameStat(GAME_STAT_USED_STRUGGLE));
        AddNum(COMPOUND_STRING("ITEMS FOUND"), SAVE->itemsFound);
        AddNum(COMPOUND_STRING("REPELS USED"), SAVE->repels);
        row = AddRow(COMPOUND_STRING("SOARED"));
        StringCopy(Num(row->value, SAVE->soared), COMPOUND_STRING(" times"));
        AddNum(COMPOUND_STRING("SURF RACES WON"), SAVE->surfRacesWon);
        AddNum(COMPOUND_STRING("MAIL FROM DELIBIRD"), SAVE->mailDelivered);
        AddNum(COMPOUND_STRING("CONTESTS WON"), GetGameStat(GAME_STAT_WON_CONTEST));
        for (u32 i = 1; i < NUM_TOWNS; i++)
            if (SAVE->townVisits[i] > SAVE->townVisits[bestTown])
                bestTown = i;
        row = AddRow(COMPOUND_STRING("MOST VISITED"));
        if (SAVE->townVisits[bestTown] == 0)
            StringCopy(row->value, COMPOUND_STRING("-"));
        else
        {
            // LILYCOVE CITY -> LILYCOVE: the name alone fits beside the label
            u8 *p = GetMapName(row->value, MAPSEC_LITTLEROOT_TOWN + bestTown, 0);
            u8 *space = NULL;
            for (u8 *c = row->value; c < p; c++)
                if (*c == CHAR_SPACE)
                    space = c;
            if (space != NULL && space != row->value)
                *space = EOS;
        }
        row = AddRow(COMPOUND_STRING("LONGEST SESSION"));
        Time(row->value, SAVE->longestSession / 60, SAVE->longestSession % 60);
        AddNum(COMPOUND_STRING("DEXNAV SCANS"), GetGameStat(GAME_STAT_DEXNAV_SCANNED));
        for (u32 i = 0; i < 8; i++)
            seasons += (SAVE->seasonsSeen >> i) & 1;
        AddNum(COMPOUND_STRING("SEASONS SEEN"), seasons);
        AddNum(COMPOUND_STRING("SAVES"), GetGameStat(GAME_STAT_SAVED_GAME));
        break;
    }
    }
}

static void Print(u32 windowId, const u8 *str, u32 font, u32 x, u32 y, const u8 *colors)
{
    AddTextPrinterParameterized3(windowId, font, x, y, colors, TEXT_SKIP_DRAW, str);
}

static void DrawHeader(void)
{
    u32 x;
    u8 *end;

    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(0));
    Print(WIN_HEADER, COMPOUND_STRING("HALL OF FAME"), FONT_NORMAL, 4, 0, sColorsHeader);
    x = 4 + GetStringWidth(FONT_NORMAL, COMPOUND_STRING("HALL OF FAME"), 0) + 4;
    Print(WIN_HEADER, sPageTitles[sRecord->page], FONT_SMALL, x, 1, sColorsHeaderSmall);
    for (u32 i = 0; i < PAGE_COUNT; i++)
    {
        u32 cx = 240 - 8 - (PAGE_COUNT - 1 - i) * 7;
        u32 color = (i == sRecord->page) ? COL_GOLD : COL_DOT_OFF;

        FillWindowPixelRect(WIN_HEADER, PIXEL_FILL(color), cx - 1, 6, 3, 5);
        FillWindowPixelRect(WIN_HEADER, PIXEL_FILL(color), cx - 2, 7, 5, 3);
    }
    // the trainer, the title, the difficulty, Nuzlocke; the day
    Print(WIN_HEADER, gSaveBlock2Ptr->playerName, FONT_SMALL, 6, 17, sColorsName);
    x = 6 + GetStringWidth(FONT_SMALL, gSaveBlock2Ptr->playerName, 0) + 6;
    end = StringCopy(gStringVar4, COMPOUND_STRING("CHAMPION"));
    switch (GetCurrentDifficultyLevel())
    {
    case DIFFICULTY_EASY:    end = StringCopy(end, COMPOUND_STRING(" · EASY")); break;
    case DIFFICULTY_HARD:    end = StringCopy(end, COMPOUND_STRING(" · HARD")); break;
    case DIFFICULTY_RADICAL: end = StringCopy(end, COMPOUND_STRING(" · RADICAL")); break;
    default:                 end = StringCopy(end, COMPOUND_STRING(" · NORMAL")); break;
    }
    if (JadeRun_IsNuzlocke())
        StringCopy(end, COMPOUND_STRING(" · NUZLOCKE"));
    Print(WIN_HEADER, gStringVar4, FONT_SMALL_NARROW, x, 17, sColorsTeal);
    end = StringCopy(gStringVar1, COMPOUND_STRING("DAY "));
    Num(end, DaysOnTheRoad());
    Print(WIN_HEADER, gStringVar1, FONT_SMALL, 240 - 6 - GetStringWidth(FONT_SMALL, gStringVar1, 0), 17, sColorsName);
    CopyWindowToVram(WIN_HEADER, COPYWIN_GFX);
}

static void DrawFooter(const u8 *right)
{
    FillWindowPixelBuffer(WIN_FOOTER, PIXEL_FILL(0));
    Print(WIN_FOOTER, COMPOUND_STRING("{L_BUTTON}{R_BUTTON}PAGE"), FONT_SMALL, 4, 1, sColorsHeaderSmall);
    Print(WIN_FOOTER, right, FONT_SMALL, 240 - 4 - GetStringWidth(FONT_SMALL, right, 0), 1, sColorsHeaderSmall);
    CopyWindowToVram(WIN_FOOTER, COPYWIN_GFX);
}

// label ........ value rows; two columns on the long pages. Card window: screen x 8, y 32.
static void DrawCard(void)
{
    u32 cols = (sRecord->page == PAGE_JOURNEY) ? 1 : 2;
    u32 step = (sRecord->numRows > 12) ? 13 : (cols == 1 ? 13 : 16);
    u32 top = (sRecord->numRows > 12) ? 2 : (cols == 1 ? 4 : 6);
    u32 left = 2, right = 222;
    u32 perCol = (sRecord->numRows + cols - 1) / cols;
    u32 colW = (right - left - (cols - 1) * 8) / cols;

    FillWindowPixelBuffer(WIN_CARD, PIXEL_FILL(0));
    for (u32 i = 0; i < sRecord->numRows; i++)
    {
        const struct Row *row = &sRecord->rows[i];
        u32 x0 = left + (i / perCol) * (colW + 8), x1 = x0 + colW, y = top + (i % perCol) * step;
        u32 labelW = GetStringWidth(FONT_SMALL, row->label, 0);
        u32 font = (labelW + 6 + GetStringWidth(FONT_SMALL, row->value, 0) <= colW) ? FONT_SMALL : FONT_SMALL_NARROW;
        u32 valueW = GetStringWidth(font, row->value, 0);
        u32 dotsEnd = x1 - valueW - 3;

        Print(WIN_CARD, row->label, FONT_SMALL, x0, y, sColorsLabel);
        if (row->note != NULL)
        {
            u32 noteW = GetStringWidth(FONT_SMALL_NARROW, row->note, 0);
            Print(WIN_CARD, row->note, FONT_SMALL_NARROW, x1 - valueW - noteW - 3, y, sColorsNote);
            dotsEnd -= noteW + 3;
        }
        for (u32 dx = x0 + labelW + 3; dx + 3 < dotsEnd; dx += 3)
            FillWindowPixelRect(WIN_CARD, PIXEL_FILL(COL_CREAM_DARK), dx, y + 9, 1, 1);
        Print(WIN_CARD, row->value, font, x1 - valueW, y, sColorsValue);
    }
    CopyWindowToVram(WIN_CARD, COPYWIN_GFX);
}

static void DrawPage(void)
{
    BuildRows(sRecord->page);
    DrawHeader();
    DrawCard();
    DrawFooter(sRecord->page == PAGE_COUNT - 1 ? COMPOUND_STRING("{A_BUTTON}SAVE THE RECORD") : COMPOUND_STRING("{A_BUTTON}NEXT"));
}

static void VBlankCB_Record(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Record(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_InitRecord(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    for (u32 bg = 0; bg < 4; bg++)
    {
        ChangeBgX(bg, 0, BG_COORD_SET);
        ChangeBgY(bg, 0, BG_COORD_SET);
    }
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);

    sBg3Tilemap = AllocZeroed(0x800);
    memcpy(sBg3Tilemap, sJourneyBgTilemap, sizeof(sJourneyBgTilemap));
    LoadBgTiles(3, sJourneyBgTiles, sizeof(sJourneyBgTiles), 0);
    SetBgTilemapBuffer(3, sBg3Tilemap);
    CopyBgTilemapBufferToVram(3);
    LoadPalette(sJourneyBgPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sTextPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);

    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    for (u32 i = 0; i < WIN_COUNT; i++)
        PutWindowTilemap(i);
    WorkOutOwned();
    UpdateSession();
    DrawPage();
    CopyBgTilemapBufferToVram(0);

    ShowBg(0);
    ShowBg(3);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG3_ON);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_Record);
    SetMainCallback2(CB2_Record);
    CreateTask(Task_Record, 0);
}

void JadeJourney_ShowRecord(bool32 saveAfter)
{
    sRecord = AllocZeroed(sizeof(*sRecord));
    sRecord->saveAfter = saveAfter;
    SetMainCallback2(CB2_InitRecord);
}

static void FreeRecord(void)
{
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(3);
    TRY_FREE_AND_SET_NULL(sBg3Tilemap);
    TRY_FREE_AND_SET_NULL(sRecord);
}

enum { STATE_INPUT, STATE_SAVE_MESSAGE, STATE_SAVE, STATE_SAVED, STATE_FADE, STATE_EXIT };

static void Task_Record(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    switch (sRecord->state)
    {
    case STATE_INPUT:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (sRecord->page + 1 < PAGE_COUNT)
            {
                sRecord->page++;
                DrawPage();
            }
            else
            {
                sRecord->state = sRecord->saveAfter ? STATE_SAVE_MESSAGE : STATE_FADE;
            }
        }
        else if (JOY_NEW(B_BUTTON | L_BUTTON | DPAD_LEFT) && sRecord->page != 0)
        {
            PlaySE(SE_SELECT);
            sRecord->page--;
            DrawPage();
        }
        else if (JOY_NEW(R_BUTTON | DPAD_RIGHT) && sRecord->page + 1 < PAGE_COUNT)
        {
            PlaySE(SE_SELECT);
            sRecord->page++;
            DrawPage();
        }
        break;
    case STATE_SAVE_MESSAGE:
        DrawFooter(COMPOUND_STRING("SAVING… DON’T TURN OFF THE POWER."));
        sRecord->state = STATE_SAVE;
        break;
    case STATE_SAVE:
        // as the Hall of Fame did before showing the team (Task_Hof_TrySaveData): a continue replays it unsaved
        gGameContinueCallback = CB2_DoHallOfFameScreenDontSaveData;
        if (TrySavingData(SAVE_HALL_OF_FAME) == SAVE_STATUS_ERROR && gDamagedSaveSectors != 0)
        {
            TRY_FREE_AND_SET_NULL(gHoFSaveBuffer);
            FreeRecord();
            DestroyTask(taskId);
            return;
        }
        PlaySE(SE_SAVE);
        DrawFooter(COMPOUND_STRING("THE RECORD IS SAVED."));
        sRecord->timer = 60;
        sRecord->state = STATE_SAVED;
        break;
    case STATE_SAVED:
        if (--sRecord->timer == 0)
            sRecord->state = STATE_FADE;
        break;
    case STATE_FADE:
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 8, 0, 16, RGB_BLACK);
        sRecord->state = STATE_EXIT;
        break;
    case STATE_EXIT:
        TRY_FREE_AND_SET_NULL(gHoFSaveBuffer);
        FreeRecord();
        DestroyTask(taskId);
        SetMainCallback2(CB2_StartCreditsSequence);
        break;
    }
}

#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "jade_champion.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "test/test.h"

// Project Jade (goal 11): the champion system (src/jade_champion.c).

static void ResetChampionState(void)
{
    FlagClear(FLAG_JADE_CHAMPION);
    FlagClear(FLAG_JADE_CHAMPION_ONCE);
    FlagClear(FLAG_JADE_LEAGUE_PENDING);
    FlagClear(FLAG_JADE_CHAMPION_FIXED);
    FlagClear(FLAG_JADE_DEFENDING);
    FlagClear(FLAG_ENABLE_LEAGUE_MATCH_CALL);
    FlagClear(FLAG_DEFEATED_ELITE_4_SIDNEY);
    FlagClear(FLAG_DEFEATED_ELITE_4_DRAKE);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_NONE);
    VarSet(VAR_JADE_LEAGUE_STEPS, 0);
    VarSet(VAR_JADE_E4_LINEUP, 0);
    VarSet(VAR_JADE_TITLE_DEFENCES, 0);
}

static void SetLocation(u32 map)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
}

// Test builds don't load the game's trainer table (src/data.c), so this checks the ids only; `jade.py trainers
// check` and the build check the teams.
TEST("Champion: every candidate and gym leader stand-in has its own trainer (G11)")
{
    u16 seen[JADE_CHAMP_COUNT + JADE_E4_LEADER_COUNT];
    u32 i, j, n = 0;

    for (i = 1; i < JADE_CHAMP_COUNT; i++)
        seen[n++] = JadeChampion_GetTrainerId(i);
    for (i = 1; i <= JADE_E4_LEADER_COUNT; i++)
        seen[n++] = JadeChampion_GetStandInTrainerId(i);
    for (i = 0; i < n; i++)
    {
        EXPECT_NE(seen[i], TRAINER_NONE);
        EXPECT_LT(seen[i], TRAINERS_COUNT);
        for (j = i + 1; j < n; j++)
            EXPECT_NE(seen[i], seen[j]);
    }
    EXPECT_EQ(JadeChampion_GetStandInTrainerId(JADE_E4_ORIGINAL), TRAINER_NONE);
}

TEST("Champion: the first champion is always a first-time candidate, and stays seated (G11)")
{
    u32 i;

    for (i = 0; i < 64; i++)
    {
        ResetChampionState();
        JadeChampion_PickChampion();
        EXPECT_GE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_WALLACE);
        EXPECT_LE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_LAST_FTC);
        EXPECT(FlagGet(FLAG_JADE_CHAMPION_FIXED));
    }
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_SCOTT);
    JadeChampion_PickChampion();
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_SCOTT);
    ResetChampionState();
}

TEST("Champion: beating the champion gives the title, the League contact and the perks (G11)")
{
    ResetChampionState();
    EXPECT_EQ(JadeChampion_ShopPriceShift(), 0);
    EXPECT_EQ(JadeChampion_ApplyExpBoost(1000), 1000);
    EXPECT_EQ(JadeChampion_ApplyCatchBoost(200), 200);
    EXPECT(!JadeChampion_DoublesPrizeMoney());

    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_LISIA);
    FlagSet(FLAG_JADE_CHAMPION_FIXED);
    JadeChampion_OnChampionDefeated();
    EXPECT(FlagGet(FLAG_JADE_CHAMPION));
    EXPECT(FlagGet(FLAG_JADE_CHAMPION_ONCE));
    EXPECT(FlagGet(FLAG_ENABLE_LEAGUE_MATCH_CALL));
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION_FIXED));
    EXPECT_EQ(JadeChampion_ShopPriceShift(), 1);
    EXPECT_EQ(JadeChampion_ApplyExpBoost(1000), 1150);
    EXPECT_EQ(JadeChampion_ApplyCatchBoost(200), 220);
    EXPECT(JadeChampion_DoublesPrizeMoney());
    ResetChampionState();
}

TEST("Champion: {PLAYER_TITLE} and {CHAMP_HAIL} follow the title (G11)")
{
    static const u8 sTitle[] = _("{PLAYER_TITLE}");
    static const u8 sHail[] = _("{CHAMP_HAIL}Hi");
    static const u8 sChampionName[] = _("CHAMPION ");
    static const u8 sHi[] = _("Hi");
    u8 expected[64];

    ResetChampionState();
    StringExpandPlaceholders(gStringVar4, sTitle);
    EXPECT_EQ(StringCompare(gStringVar4, gSaveBlock2Ptr->playerName), 0);
    StringExpandPlaceholders(gStringVar4, sHail);
    EXPECT_EQ(StringCompare(gStringVar4, sHi), 0);

    FlagSet(FLAG_JADE_CHAMPION);
    StringExpandPlaceholders(gStringVar4, sTitle);
    StringAppend(StringCopy(expected, sChampionName), gSaveBlock2Ptr->playerName);
    EXPECT_EQ(StringCompare(gStringVar4, expected), 0);
    StringExpandPlaceholders(gStringVar4, sHail);
    EXPECT_NE(StringCompare(gStringVar4, sHi), 0);
    ResetChampionState();
}

TEST("Champion: the League calls every 500 steps at most, and only on a town, city or route (G11)")
{
    u32 savedType = gMapHeader.mapType, savedMapsec = gMapHeader.regionMapSectionId;
    u32 i, calls = 0;

    ResetChampionState();
    gMapHeader.mapType = MAP_TYPE_ROUTE;
    gMapHeader.regionMapSectionId = MAPSEC_ROUTE_101;
    for (i = 0; i < 1000; i++)
        EXPECT(JadeChampion_GetStepScript() == NULL); // not champion: no calls

    FlagSet(FLAG_JADE_CHAMPION);
    for (i = 0; i < JADE_LEAGUE_CALL_STEPS - 1; i++)
        EXPECT(JadeChampion_GetStepScript() == NULL);
    // Keep rolling until a challenger calls (10% a roll).
    for (i = 0; i < 200 * JADE_LEAGUE_CALL_STEPS && !FlagGet(FLAG_JADE_LEAGUE_PENDING); i++)
    {
        if (JadeChampion_GetStepScript() != NULL)
            calls++;
    }
    EXPECT_EQ(calls, 1);
    EXPECT(FlagGet(FLAG_JADE_LEAGUE_PENDING));
    EXPECT_GE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_WALLACE);
    EXPECT_LT(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_COUNT);

    // Indoors the absence steps count, but the call waits for the outdoors.
    gMapHeader.mapType = MAP_TYPE_INDOOR;
    for (i = 0; i < JADE_LEAGUE_ABSENCE_STEPS + 50; i++)
        EXPECT(JadeChampion_GetStepScript() == NULL);
    gMapHeader.mapType = MAP_TYPE_CITY;
    EXPECT(JadeChampion_GetStepScript() == JadeChampion_EventScript_AbsenceCall);

    gMapHeader.mapType = savedType;
    gMapHeader.regionMapSectionId = savedMapsec;
    ResetChampionState();
}

TEST("Champion: absence loses the title to the waiting challenger (G11)")
{
    ResetChampionState();
    FlagSet(FLAG_JADE_CHAMPION);
    FlagSet(FLAG_JADE_CHAMPION_ONCE);
    FlagSet(FLAG_JADE_LEAGUE_PENDING);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_RED);
    JadeChampion_LoseTitleForAbsence();
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION));
    EXPECT(!FlagGet(FLAG_JADE_LEAGUE_PENDING));
    EXPECT(FlagGet(FLAG_JADE_CHAMPION_FIXED));
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_RED);
    EXPECT_EQ(JadeChampion_ShopPriceShift(), 0);
    JadeChampion_PickChampion(); // the next Elite Four run meets Red
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_RED);
    ResetChampionState();
}

TEST("Champion: a lost defence crowns the challenger; a won one counts (G11)")
{
    ResetChampionState();
    FlagSet(FLAG_JADE_CHAMPION);
    FlagSet(FLAG_JADE_CHAMPION_ONCE);
    FlagSet(FLAG_JADE_LEAGUE_PENDING);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_BLUE);
    JadeChampion_StartDefence();
    JadeChampion_OnChampionDefeated();
    EXPECT(FlagGet(FLAG_JADE_CHAMPION));
    EXPECT(!FlagGet(FLAG_JADE_LEAGUE_PENDING));
    EXPECT(!FlagGet(FLAG_JADE_DEFENDING));
    EXPECT_EQ(VarGet(VAR_JADE_TITLE_DEFENCES), 1);

    FlagSet(FLAG_JADE_LEAGUE_PENDING);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_GLACIA);
    JadeChampion_StartDefence();
    JadeChampion_OnWhiteOut();
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION));
    EXPECT(!FlagGet(FLAG_JADE_DEFENDING));
    EXPECT(FlagGet(FLAG_JADE_CHAMPION_FIXED));
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_GLACIA);
    // Glacia took the seat: a gym leader stands in her room.
    EXPECT_NE(JadeChampion_GetStandIn(JADE_E4_ROOM_GLACIA), JADE_E4_ORIGINAL);
    EXPECT_EQ(JadeChampion_GetStandIn(JADE_E4_ROOM_SIDNEY), JADE_E4_ORIGINAL);
    // Beating her gives her room back.
    JadeChampion_OnChampionDefeated();
    EXPECT_EQ(JadeChampion_GetStandIn(JADE_E4_ROOM_GLACIA), JADE_E4_ORIGINAL);
    ResetChampionState();
}

TEST("Champion: losing to an Elite Four member after the first title promotes them (G11)")
{
    ResetChampionState();
    SetLocation(MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM);
    JadeChampion_OnWhiteOut(); // never champion: an ordinary loss
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION_FIXED));
    EXPECT_EQ(VarGet(VAR_JADE_E4_LINEUP), 0);

    FlagSet(FLAG_JADE_CHAMPION_ONCE);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_WALLACE);
    FlagSet(FLAG_JADE_CHAMPION_FIXED);
    JadeChampion_OnWhiteOut();
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_SIDNEY);
    EXPECT_NE(JadeChampion_GetStandIn(JADE_E4_ROOM_SIDNEY), JADE_E4_ORIGINAL);

    // The stand-in, not Sidney, now holds the room; losing to the stand-in promotes nobody.
    VarSet(VAR_TEMP_2, JADE_E4_ROOM_SIDNEY);
    JadeChampion_GetStandInState();
    EXPECT_EQ(gSpecialVar_Result, 1);
    EXPECT_EQ(VarGet(VAR_TEMP_3), JadeChampion_GetStandIn(JADE_E4_ROOM_SIDNEY));
    JadeChampion_OnWhiteOut();
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_SIDNEY);
    JadeChampion_SetRoomDefeated();
    EXPECT(FlagGet(FLAG_DEFEATED_ELITE_4_SIDNEY));
    JadeChampion_GetStandInState();
    EXPECT_EQ(gSpecialVar_Result, 2);

    // Drake promoted next: Sidney goes back to his room, and the two stand-ins never share a leader.
    SetLocation(MAP_EVER_GRANDE_CITY_DRAKES_ROOM);
    JadeChampion_OnWhiteOut();
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_DRAKE);
    EXPECT_EQ(JadeChampion_GetStandIn(JADE_E4_ROOM_SIDNEY), JADE_E4_ORIGINAL);
    EXPECT_NE(JadeChampion_GetStandIn(JADE_E4_ROOM_DRAKE), JADE_E4_ORIGINAL);
    SetLocation(MAP_LITTLEROOT_TOWN);
    ResetChampionState();
}

TEST("Champion: the champion room and Elite Four rooms show who is there (G11)")
{
    ResetChampionState();
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_STEVEN);
    FlagSet(FLAG_JADE_CHAMPION_FIXED);
    JadeChampion_SetupChampionRoom();
    EXPECT_EQ(VarGet(VAR_OBJ_GFX_ID_1), OBJ_EVENT_GFX_STEVEN);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_LISIA);
    JadeChampion_SetupChampionRoom();
    EXPECT_EQ(VarGet(VAR_OBJ_GFX_ID_1), OBJ_EVENT_GFX_LISIA);

    gSpecialVar_0x8004 = JADE_E4_ROOM_PHOEBE;
    JadeChampion_SetupE4Room();
    EXPECT_EQ(VarGet(VAR_OBJ_GFX_ID_1), OBJ_EVENT_GFX_PHOEBE);
    VarSet(VAR_JADE_E4_LINEUP, JADE_E4_JUAN << (JADE_E4_ROOM_PHOEBE * 4));
    JadeChampion_SetupE4Room();
    EXPECT_EQ(VarGet(VAR_OBJ_GFX_ID_1), OBJ_EVENT_GFX_JUAN);

    // No champion picked yet (an old save): entering the room picks one.
    ResetChampionState();
    JadeChampion_SetupChampionRoom();
    EXPECT_GE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_WALLACE);
    EXPECT_LE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_LAST_FTC);
    ResetChampionState();
}

TEST("Champion: the League lobby state (G11)")
{
    ResetChampionState();
    JadeChampion_GetLeagueState();
    EXPECT_EQ(gSpecialVar_Result, 0);
    FlagSet(FLAG_JADE_CHAMPION);
    JadeChampion_GetLeagueState();
    EXPECT_EQ(gSpecialVar_Result, 1);
    FlagSet(FLAG_JADE_LEAGUE_PENDING);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_LEAF);
    JadeChampion_GetLeagueState();
    EXPECT_EQ(gSpecialVar_Result, 2);
    ResetChampionState();
}

TEST("Champion: a champion who runs the Elite Four meets a random challenger in the champion room (G11)")
{
    u32 i;

    for (i = 0; i < 64; i++)
    {
        ResetChampionState();
        FlagSet(FLAG_JADE_CHAMPION);
        FlagSet(FLAG_JADE_CHAMPION_ONCE);
        VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_WALLACE);
        JadeChampion_PickChampion(); // after Drake: nobody is seated for a player with the title
        EXPECT(!FlagGet(FLAG_JADE_CHAMPION_FIXED));
        JadeChampion_StartDefence(); // the champion room, entered through the door
        EXPECT(FlagGet(FLAG_JADE_DEFENDING));
        EXPECT_GE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_WALLACE);
        EXPECT_LT(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_COUNT);
    }
    // A challenger who called keeps their place.
    ResetChampionState();
    FlagSet(FLAG_JADE_CHAMPION);
    FlagSet(FLAG_JADE_LEAGUE_PENDING);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_VITO);
    JadeChampion_StartDefence();
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_VITO);
    ResetChampionState();
}

TEST("Champion: a champion who loses to an Elite Four member loses the title to them (G11)")
{
    ResetChampionState();
    FlagSet(FLAG_JADE_CHAMPION);
    FlagSet(FLAG_JADE_CHAMPION_ONCE);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_WALLACE);
    SetLocation(MAP_EVER_GRANDE_CITY_PHOEBES_ROOM);
    JadeChampion_OnWhiteOut();
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION));
    EXPECT(FlagGet(FLAG_JADE_CHAMPION_FIXED));
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_PHOEBE);
    EXPECT_NE(JadeChampion_GetStandIn(JADE_E4_ROOM_PHOEBE), JADE_E4_ORIGINAL);
    SetLocation(MAP_LITTLEROOT_TOWN);
    ResetChampionState();
}

// The shifted levels themselves need the game's trainer table, which test builds don't load.
TEST("Champion: only a gym leader seated in an Elite Four room fights at a shifted level (G11)")
{
    ResetChampionState();
    EXPECT_EQ(JadeChampion_GetStandInLevelShift(TRAINER_JADE_E4_JUAN), 0);
    EXPECT_EQ(JadeChampion_GetStandInLevelShift(TRAINER_SIDNEY), 0);
    VarSet(VAR_JADE_E4_LINEUP, JADE_E4_WATTSON << (JADE_E4_ROOM_GLACIA * 4));
    EXPECT_EQ(JadeChampion_GetStandInLevelShift(TRAINER_JADE_E4_JUAN), 0);
    ResetChampionState();
}

TEST("Champion: {TRAINER_TITLE} and the challenger's class follow the title and the defence (G11)")
{
    static const u8 sTitle[] = _("{TRAINER_TITLE}!");
    static const u8 sTrainer[] = _("TRAINER!");
    static const u8 sChampion[] = _("CHAMPION!");
    static const u8 sChallenger[] = _("CHALLENGER");

    ResetChampionState();
    StringExpandPlaceholders(gStringVar4, sTitle);
    EXPECT_EQ(StringCompare(gStringVar4, sTrainer), 0);
    EXPECT(JadeChampion_GetOpponentClassName() == NULL);

    FlagSet(FLAG_JADE_CHAMPION);
    StringExpandPlaceholders(gStringVar4, sTitle);
    EXPECT_EQ(StringCompare(gStringVar4, sChampion), 0);
    EXPECT(JadeChampion_GetOpponentClassName() == NULL);
    JadeChampion_StartDefence();
    EXPECT_EQ(StringCompare(JadeChampion_GetOpponentClassName(), sChallenger), 0);
    ResetChampionState();
}

TEST("Champion: Drake of the Orange Islands is a match-call challenger, not an Elite Four member (G20-b)")
{
    u32 i;
    bool32 seen = FALSE;

    EXPECT_EQ(JadeChampion_GetTrainerId(JADE_CHAMP_DRAKE_ORANGE), TRAINER_JADE_CHAMP_DRAKE_ORANGE);
    // Never the first champion.
    for (i = 0; i < 64; i++)
    {
        ResetChampionState();
        JadeChampion_PickChampion();
        EXPECT_NE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_DRAKE_ORANGE);
    }
    // A challenger once the player holds the title.
    ResetChampionState();
    FlagSet(FLAG_JADE_CHAMPION);
    FlagSet(FLAG_JADE_CHAMPION_ONCE);
    for (i = 0; i < 2000 && !seen; i++)
    {
        FlagClear(FLAG_JADE_LEAGUE_PENDING);
        FlagClear(FLAG_JADE_DEFENDING);
        JadeChampion_StartDefence();
        seen = VarGet(VAR_JADE_CHAMPION) == JADE_CHAMP_DRAKE_ORANGE;
    }
    EXPECT(seen);
    // He wins the defence and takes the seat: no gym leader fills an Elite Four room.
    JadeChampion_OnWhiteOut();
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION));
    EXPECT(FlagGet(FLAG_JADE_CHAMPION_FIXED));
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_DRAKE_ORANGE);
    EXPECT_EQ(VarGet(VAR_JADE_E4_LINEUP), 0);
    // Beaten in the champion room, he leaves the Elite Four as it was.
    JadeChampion_OnChampionDefeated();
    EXPECT(FlagGet(FLAG_JADE_CHAMPION));
    EXPECT_EQ(VarGet(VAR_JADE_E4_LINEUP), 0);
    ResetChampionState();
}

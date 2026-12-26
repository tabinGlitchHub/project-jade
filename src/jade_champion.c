#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "fieldmap.h"
#include "jade_champion.h"
#include "jade_difficulty.h"
#include "random.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/vars.h"

// Project Jade (goal 11): the champion system. The design, its numbers and the user's answers are in
// jade/docs/ROADMAP.md goal 11; how it fits together is in jade/docs/KNOWLEDGE.md and flows/00-project-map.md.

struct JadeChampionInfo
{
    u16 trainerId;
    u16 graphicsId;
    const u8 *name;
};

static const struct JadeChampionInfo sChampions[JADE_CHAMP_COUNT] =
{
    [JADE_CHAMP_WALLACE] = {TRAINER_WALLACE,           OBJ_EVENT_GFX_WALLACE,       COMPOUND_STRING("WALLACE")},
    [JADE_CHAMP_LISIA]   = {TRAINER_JADE_CHAMP_LISIA,  OBJ_EVENT_GFX_LISIA,         COMPOUND_STRING("LISIA")},
    [JADE_CHAMP_SCOTT]   = {TRAINER_JADE_CHAMP_SCOTT,  OBJ_EVENT_GFX_SCOTT,         COMPOUND_STRING("SCOTT")},
    [JADE_CHAMP_VITO]    = {TRAINER_JADE_CHAMP_VITO,   OBJ_EVENT_GFX_COOLTRAINER_M, COMPOUND_STRING("VITO")},
    [JADE_CHAMP_WALLY]   = {TRAINER_JADE_CHAMP_WALLY,  OBJ_EVENT_GFX_WALLY,         COMPOUND_STRING("WALLY")},
    [JADE_CHAMP_RED]     = {TRAINER_RED,               OBJ_EVENT_GFX_RED,           COMPOUND_STRING("RED")},
    [JADE_CHAMP_LEAF]    = {TRAINER_LEAF,              OBJ_EVENT_GFX_LEAF,          COMPOUND_STRING("LEAF")},
    [JADE_CHAMP_BLUE]    = {TRAINER_JADE_CHAMP_BLUE,   OBJ_EVENT_GFX_BLUE,          COMPOUND_STRING("BLUE")},
    [JADE_CHAMP_STEVEN]  = {TRAINER_JADE_CHAMP_STEVEN, OBJ_EVENT_GFX_STEVEN,        COMPOUND_STRING("STEVEN")},
    [JADE_CHAMP_SIDNEY]  = {TRAINER_JADE_CHAMP_SIDNEY, OBJ_EVENT_GFX_SIDNEY,        COMPOUND_STRING("SIDNEY")},
    [JADE_CHAMP_PHOEBE]  = {TRAINER_JADE_CHAMP_PHOEBE, OBJ_EVENT_GFX_PHOEBE,        COMPOUND_STRING("PHOEBE")},
    [JADE_CHAMP_GLACIA]  = {TRAINER_JADE_CHAMP_GLACIA, OBJ_EVENT_GFX_GLACIA,        COMPOUND_STRING("GLACIA")},
    [JADE_CHAMP_DRAKE]   = {TRAINER_JADE_CHAMP_DRAKE,  OBJ_EVENT_GFX_DRAKE,         COMPOUND_STRING("DRAKE")},
    [JADE_CHAMP_DRAKE_ORANGE] = {TRAINER_JADE_CHAMP_DRAKE_ORANGE, OBJ_EVENT_GFX_DRAKE_ORANGE, COMPOUND_STRING("DRAKE")},
};

// Who can be a challenger besides the Elite Four: the first-time and the match-call candidates.
static const u8 sChallengers[] =
{
    JADE_CHAMP_WALLACE, JADE_CHAMP_LISIA, JADE_CHAMP_SCOTT, JADE_CHAMP_VITO, JADE_CHAMP_WALLY,
    JADE_CHAMP_RED, JADE_CHAMP_LEAF, JADE_CHAMP_BLUE, JADE_CHAMP_STEVEN, JADE_CHAMP_DRAKE_ORANGE,
};

// A gym leader standing in for an Elite Four member who became champion.
static const struct {
    u16 trainerId;
    u16 graphicsId;
} sStandIns[JADE_E4_LEADER_COUNT + 1] =
{
    [JADE_E4_ROXANNE]   = {TRAINER_JADE_E4_ROXANNE,       OBJ_EVENT_GFX_ROXANNE},
    [JADE_E4_BRAWLY]    = {TRAINER_JADE_E4_BRAWLY,        OBJ_EVENT_GFX_BRAWLY},
    [JADE_E4_WATTSON]   = {TRAINER_JADE_E4_WATTSON,       OBJ_EVENT_GFX_WATTSON},
    [JADE_E4_FLANNERY]  = {TRAINER_JADE_E4_FLANNERY,      OBJ_EVENT_GFX_FLANNERY},
    [JADE_E4_NORMAN]    = {TRAINER_JADE_E4_NORMAN,        OBJ_EVENT_GFX_NORMAN},
    [JADE_E4_WINONA]    = {TRAINER_JADE_E4_WINONA,        OBJ_EVENT_GFX_WINONA},
    [JADE_E4_TATE_LIZA] = {TRAINER_JADE_E4_TATE_AND_LIZA, OBJ_EVENT_GFX_TATE},
    [JADE_E4_JUAN]      = {TRAINER_JADE_E4_JUAN,          OBJ_EVENT_GFX_JUAN},
};

static const struct {
    u16 map;
    u16 graphicsId;
    u16 defeatedFlag;
    u16 trainerId;
} sE4Rooms[JADE_E4_ROOM_COUNT] =
{
    [JADE_E4_ROOM_SIDNEY] = {MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM, OBJ_EVENT_GFX_SIDNEY, FLAG_DEFEATED_ELITE_4_SIDNEY, TRAINER_SIDNEY},
    [JADE_E4_ROOM_PHOEBE] = {MAP_EVER_GRANDE_CITY_PHOEBES_ROOM, OBJ_EVENT_GFX_PHOEBE, FLAG_DEFEATED_ELITE_4_PHOEBE, TRAINER_PHOEBE},
    [JADE_E4_ROOM_GLACIA] = {MAP_EVER_GRANDE_CITY_GLACIAS_ROOM, OBJ_EVENT_GFX_GLACIA, FLAG_DEFEATED_ELITE_4_GLACIA, TRAINER_GLACIA},
    [JADE_E4_ROOM_DRAKE]  = {MAP_EVER_GRANDE_CITY_DRAKES_ROOM,  OBJ_EVENT_GFX_DRAKE,  FLAG_DEFEATED_ELITE_4_DRAKE,  TRAINER_DRAKE},
};

static const u8 sText_ChampionPlayer[] = _("CHAMPION {PLAYER}");
static const u8 sText_Player[] = _("{PLAYER}");
static const u8 sText_ChampionHail[] = _("Oh! CHAMPION {PLAYER}!\p");
static const u8 sText_Empty[] = _("");
static const u8 sText_Champion[] = _("CHAMPION");
static const u8 sText_Trainer[] = _("TRAINER");
static const u8 sText_Challenger[] = _("CHALLENGER");

static bool32 IsCandidate(u32 id)
{
    return id > JADE_CHAMP_NONE && id < JADE_CHAMP_COUNT;
}

static bool32 IsEliteFour(u32 id)
{
    return id >= JADE_CHAMP_FIRST_E4 && id <= JADE_CHAMP_LAST_E4;
}

bool32 JadeChampion_IsChampion(void)
{
    return FlagGet(FLAG_JADE_CHAMPION);
}

u32 JadeChampion_GetTrainerId(u32 candidate)
{
    return IsCandidate(candidate) ? sChampions[candidate].trainerId : TRAINER_WALLACE;
}

static void SetMet(u32 candidate)
{
    VarSet(VAR_JADE_CHAMPIONS_MET, VarGet(VAR_JADE_CHAMPIONS_MET) | (1 << candidate));
}

bool32 JadeChampion_HasMet(u32 candidate)
{
    if (!IsCandidate(candidate))
        return FALSE;
    // The champion trainer's own flag covers those beaten before VAR_JADE_CHAMPIONS_MET existed.
    if ((VarGet(VAR_JADE_CHAMPIONS_MET) >> candidate) & 1 || HasTrainerBeenFought(sChampions[candidate].trainerId))
        return TRUE;
    switch (candidate)
    {
    case JADE_CHAMP_WALLACE:
        return FlagGet(FLAG_WALLACE_GOES_TO_SKY_PILLAR);     // the Cave of Origin
    case JADE_CHAMP_LISIA:
        return FlagGet(FLAG_JADE_GIFT_TM_DAZZLING_GLEAM);    // her Slateport show
    case JADE_CHAMP_SCOTT:
        return VarGet(VAR_SCOTT_STATE) != 0;                 // Petalburg City
    case JADE_CHAMP_VITO:
        return HasTrainerBeenFought(TRAINER_VITO);           // Victory Road
    case JADE_CHAMP_WALLY:
        return VarGet(VAR_PETALBURG_GYM_STATE) != 0;
    case JADE_CHAMP_STEVEN:
        return FlagGet(FLAG_DELIVERED_STEVEN_LETTER);        // Granite Cave
    case JADE_CHAMP_SIDNEY:
    case JADE_CHAMP_PHOEBE:
    case JADE_CHAMP_GLACIA:
    case JADE_CHAMP_DRAKE:
        // No gym leader stands in for one before the first title, so a champion has beaten all four.
        return FlagGet(sE4Rooms[candidate - JADE_CHAMP_FIRST_E4].defeatedFlag) || FlagGet(FLAG_JADE_CHAMPION_ONCE);
    default:
        return FALSE;
    }
}

// ------------------------------------------------------------------ Elite Four line-up
u32 JadeChampion_GetStandIn(u32 room)
{
    u32 leader;

    if (room >= JADE_E4_ROOM_COUNT)
        return JADE_E4_ORIGINAL;
    leader = (VarGet(VAR_JADE_E4_LINEUP) >> (room * 4)) & 0xF;
    return leader <= JADE_E4_LEADER_COUNT ? leader : JADE_E4_ORIGINAL;
}

u32 JadeChampion_GetStandInTrainerId(u32 leader)
{
    return (leader >= 1 && leader <= JADE_E4_LEADER_COUNT) ? sStandIns[leader].trainerId : TRAINER_NONE;
}

// The room a gym leader's Elite Four trainer stands in, or JADE_E4_ROOM_COUNT.
static u32 GetStandInRoom(u32 trainerId)
{
    u32 room, leader;

    for (room = 0; room < JADE_E4_ROOM_COUNT; room++)
    {
        leader = JadeChampion_GetStandIn(room);
        if (leader != JADE_E4_ORIGINAL && sStandIns[leader].trainerId == trainerId)
            return room;
    }
    return JADE_E4_ROOM_COUNT;
}

// A gym leader in an Elite Four room fights at the level of the member they replace (user, 2026-12-11: the
// rooms' levels must keep rising from the first to the fourth): their ace takes the member's ace level for this
// tier and the rest of the team moves with it.
s32 JadeChampion_GetStandInLevelShift(u32 trainerId)
{
    u32 room = GetStandInRoom(trainerId);
    u32 target, ace;

    if (room >= JADE_E4_ROOM_COUNT)
        return 0;
    target = JadeTier_GetTrainerAceLevel(sE4Rooms[room].trainerId);
    ace = JadeTier_GetTrainerAceLevel(trainerId);
    if (target == 0 || ace == 0)
        return 0;
    return (s32)target - (s32)ace;
}

static void SetStandIn(u32 room, u32 leader)
{
    u32 lineup = VarGet(VAR_JADE_E4_LINEUP);

    lineup &= ~(0xF << (room * 4));
    lineup |= (leader & 0xF) << (room * 4);
    VarSet(VAR_JADE_E4_LINEUP, lineup);
}

// A random gym leader not already standing in another room.
static void FillRoomWithLeader(u32 room)
{
    u8 free[JADE_E4_LEADER_COUNT];
    u32 leader, other, count = 0;

    for (leader = 1; leader <= JADE_E4_LEADER_COUNT; leader++)
    {
        for (other = 0; other < JADE_E4_ROOM_COUNT; other++)
        {
            if (other != room && JadeChampion_GetStandIn(other) == leader)
                break;
        }
        if (other == JADE_E4_ROOM_COUNT)
            free[count++] = leader;
    }
    SetStandIn(room, free[Random() % count]);
}

// Seats a champion other than the player. An Elite Four member who takes the seat leaves a gym leader in
// their room; one who loses it goes back.
static void SeatChampion(u32 id)
{
    u32 old = VarGet(VAR_JADE_CHAMPION);

    if (FlagGet(FLAG_JADE_CHAMPION_FIXED) && IsEliteFour(old) && old != id)
        SetStandIn(old - JADE_CHAMP_FIRST_E4, JADE_E4_ORIGINAL);
    VarSet(VAR_JADE_CHAMPION, id);
    FlagSet(FLAG_JADE_CHAMPION_FIXED);
    if (IsEliteFour(id) && JadeChampion_GetStandIn(id - JADE_CHAMP_FIRST_E4) == JADE_E4_ORIGINAL)
        FillRoomWithLeader(id - JADE_CHAMP_FIRST_E4);
}

static u32 PickChallenger(void)
{
    if (Random() % 100 < JADE_CHALLENGER_E4_CHANCE)
        return JADE_CHAMP_FIRST_E4 + Random() % JADE_E4_ROOM_COUNT;
    return sChallengers[Random() % ARRAY_COUNT(sChallengers)];
}

static void DropTitle(void)
{
    FlagClear(FLAG_JADE_CHAMPION);
    FlagClear(FLAG_JADE_LEAGUE_PENDING);
    FlagClear(FLAG_JADE_DEFENDING);
    VarSet(VAR_JADE_LEAGUE_STEPS, 0);
}

static void LoseTitle(void)
{
    u32 challenger = VarGet(VAR_JADE_CHAMPION);

    DropTitle();
    SeatChampion(IsCandidate(challenger) ? challenger : PickChallenger());
}

// ------------------------------------------------------------------ specials
// After the last Elite Four member: the champion waiting in the next room. One who is seated stays until the
// player beats them; the first time only a first-time champion can be picked. A player who holds the title
// meets a challenger there instead (JadeChampion_StartDefence, from the champion room).
void JadeChampion_PickChampion(void)
{
    if (JadeChampion_IsChampion())
        return;
    if (FlagGet(FLAG_JADE_CHAMPION_FIXED) && IsCandidate(VarGet(VAR_JADE_CHAMPION)))
        return;
    if (!FlagGet(FLAG_JADE_CHAMPION_ONCE))
        SeatChampion(1 + Random() % JADE_CHAMP_LAST_FTC);
    else
        SeatChampion(PickChallenger());
}

// Champion room and Hall of Fame, on transition: VAR_OBJ_GFX_ID_1 is the champion (or the challenger).
void JadeChampion_SetupChampionRoom(void)
{
    u32 id = VarGet(VAR_JADE_CHAMPION);

    if (!IsCandidate(id))
    {
        if (!JadeChampion_IsChampion())
            JadeChampion_PickChampion();
        id = VarGet(VAR_JADE_CHAMPION);
        if (!IsCandidate(id))
            id = JADE_CHAMP_WALLACE;
    }
    SetMet(id);
    VarSet(VAR_OBJ_GFX_ID_1, sChampions[id].graphicsId);
    gSpecialVar_Result = id;
}

// Elite Four room VAR_0x8004, on transition: VAR_OBJ_GFX_ID_1 is whoever stands in the room.
void JadeChampion_SetupE4Room(void)
{
    u32 room = gSpecialVar_0x8004;
    u32 leader = JadeChampion_GetStandIn(room);

    if (room >= JADE_E4_ROOM_COUNT)
        return;
    VarSet(VAR_OBJ_GFX_ID_1, leader ? sStandIns[leader].graphicsId : sE4Rooms[room].graphicsId);
}

// Elite Four room VAR_TEMP_2: VAR_TEMP_3 = the stand-in (0 none); VAR_RESULT 0 = its own member, 1 = a gym
// leader to battle, 2 = a gym leader already beaten.
void JadeChampion_GetStandInState(void)
{
    u32 room = VarGet(VAR_TEMP_2);
    u32 leader = JadeChampion_GetStandIn(room);

    VarSet(VAR_TEMP_3, leader);
    if (leader == JADE_E4_ORIGINAL || room >= JADE_E4_ROOM_COUNT)
        gSpecialVar_Result = 0;
    else
        gSpecialVar_Result = FlagGet(sE4Rooms[room].defeatedFlag) ? 2 : 1;
}

// Elite Four room VAR_TEMP_2 after its gym leader lost.
void JadeChampion_SetRoomDefeated(void)
{
    u32 room = VarGet(VAR_TEMP_2);

    if (room < JADE_E4_ROOM_COUNT)
        FlagSet(sE4Rooms[room].defeatedFlag);
}

// The player beat the champion, or a challenger in a defence.
void JadeChampion_OnChampionDefeated(void)
{
    u32 id = VarGet(VAR_JADE_CHAMPION);

    if (FlagGet(FLAG_JADE_CHAMPION_FIXED) && IsEliteFour(id))
        SetStandIn(id - JADE_CHAMP_FIRST_E4, JADE_E4_ORIGINAL);
    if (FlagGet(FLAG_JADE_DEFENDING) && VarGet(VAR_JADE_TITLE_DEFENCES) < 0xFFFF)
        VarSet(VAR_JADE_TITLE_DEFENCES, VarGet(VAR_JADE_TITLE_DEFENCES) + 1);
    FlagSet(FLAG_JADE_CHAMPION);
    FlagSet(FLAG_JADE_CHAMPION_ONCE);
    FlagSet(FLAG_ENABLE_LEAGUE_MATCH_CALL);
    FlagClear(FLAG_JADE_CHAMPION_FIXED);
    FlagClear(FLAG_JADE_LEAGUE_PENDING);
    FlagClear(FLAG_JADE_DEFENDING);
    VarSet(VAR_JADE_LEAGUE_STEPS, 0);
}

// gStringVar1 = the champion's (or the challenger's) name.
void JadeChampion_BufferName(void)
{
    u32 id = VarGet(VAR_JADE_CHAMPION);

    StringCopy(gStringVar1, sChampions[IsCandidate(id) ? id : JADE_CHAMP_WALLACE].name);
}

// League lobby: VAR_RESULT 0 = not champion, 1 = champion with no challenger, 2 = a challenger is waiting.
void JadeChampion_GetLeagueState(void)
{
    if (!JadeChampion_IsChampion())
        gSpecialVar_Result = 0;
    else if (FlagGet(FLAG_JADE_LEAGUE_PENDING) && IsCandidate(VarGet(VAR_JADE_CHAMPION)))
        gSpecialVar_Result = 2;
    else
        gSpecialVar_Result = 1;
}

// A title defence: the challenger who called, or (the player came through the Elite Four) a random one.
void JadeChampion_StartDefence(void)
{
    if (!FlagGet(FLAG_JADE_LEAGUE_PENDING) || !IsCandidate(VarGet(VAR_JADE_CHAMPION)))
        VarSet(VAR_JADE_CHAMPION, PickChallenger());
    SetMet(VarGet(VAR_JADE_CHAMPION));
    FlagSet(FLAG_JADE_DEFENDING);
}

void JadeChampion_LoseTitleForAbsence(void)
{
    if (JadeChampion_IsChampion())
        LoseTitle();
}

// ------------------------------------------------------------------ hooks
void JadeChampion_OnWhiteOut(void)
{
    u32 room;

    if (FlagGet(FLAG_JADE_DEFENDING))
    {
        LoseTitle();
        return;
    }
    if (!FlagGet(FLAG_JADE_CHAMPION_ONCE))
        return;
    for (room = 0; room < JADE_E4_ROOM_COUNT; room++)
    {
        if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(sE4Rooms[room].map)
         && gSaveBlock1Ptr->location.mapNum == MAP_NUM(sE4Rooms[room].map))
        {
            // Claude's choice (2026-12-11): this holds for a player with the title too, who loses it.
            if (JadeChampion_GetStandIn(room) == JADE_E4_ORIGINAL)
            {
                if (JadeChampion_IsChampion())
                    DropTitle();
                SeatChampion(JADE_CHAMP_FIRST_E4 + room);
            }
            return;
        }
    }
}

static bool32 CanTakeCallHere(void)
{
    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        return TRUE;
    default:
        return FALSE;
    }
}

// Steps count everywhere but inside the League; the calls wait for a town, city or route.
const u8 *JadeChampion_GetStepScript(void)
{
    u32 steps, limit;

    if (!JadeChampion_IsChampion())
        return NULL;
    if (gMapHeader.regionMapSectionId == MAPSEC_EVER_GRANDE_CITY && gMapHeader.mapType == MAP_TYPE_INDOOR)
        return NULL;

    limit = FlagGet(FLAG_JADE_LEAGUE_PENDING) ? JADE_LEAGUE_ABSENCE_STEPS : JADE_LEAGUE_CALL_STEPS;
    steps = VarGet(VAR_JADE_LEAGUE_STEPS);
    if (steps < limit)
        VarSet(VAR_JADE_LEAGUE_STEPS, ++steps);
    if (steps < limit || !CanTakeCallHere())
        return NULL;

    VarSet(VAR_JADE_LEAGUE_STEPS, 0);
    if (FlagGet(FLAG_JADE_LEAGUE_PENDING))
        return JadeChampion_EventScript_AbsenceCall;
    if (Random() % 100 >= JADE_LEAGUE_CALL_CHANCE)
        return NULL;
    VarSet(VAR_JADE_CHAMPION, PickChallenger());
    FlagSet(FLAG_JADE_LEAGUE_PENDING);
    return JadeChampion_EventScript_LeagueCall;
}

// ------------------------------------------------------------------ perks
u32 JadeChampion_ShopPriceShift(void)
{
    return JadeChampion_IsChampion() ? 1 : 0;
}

bool32 JadeChampion_DoublesPrizeMoney(void)
{
    return JadeChampion_IsChampion();
}

s32 JadeChampion_ApplyExpBoost(s32 exp)
{
    if (JadeChampion_IsChampion())
        exp = (exp * JADE_CHAMP_EXP_PERCENT) / 100;
    return exp;
}

u32 JadeChampion_ApplyCatchBoost(u32 odds)
{
    if (JadeChampion_IsChampion())
        odds = (odds * JADE_CHAMP_CATCH_PERCENT) / 100;
    return odds;
}

const u8 *JadeChampion_GetPlayerTitleText(void)
{
    return JadeChampion_IsChampion() ? sText_ChampionPlayer : sText_Player;
}

const u8 *JadeChampion_GetChampionHailText(void)
{
    return JadeChampion_IsChampion() ? sText_ChampionHail : sText_Empty;
}

const u8 *JadeChampion_GetTrainerTitleText(void)
{
    return JadeChampion_IsChampion() ? sText_Champion : sText_Trainer;
}

// In a title defence the opponent is the challenger, whatever their trainer class.
const u8 *JadeChampion_GetOpponentClassName(void)
{
    return FlagGet(FLAG_JADE_DEFENDING) ? sText_Challenger : NULL;
}

// ------------------------------------------------------------------ dev tools
// The debug menu's champion scripts (data/scripts/debug.inc; `jade.py play --soar` boots holding the title), through callnative.

// A challenger is waiting, as after the League's call (VAR_RESULT = FALSE if the player isn't champion).
void JadeChampion_DevQueueChallenger(struct ScriptContext *ctx)
{
    gSpecialVar_Result = JadeChampion_IsChampion();
    if (!gSpecialVar_Result)
        return;
    VarSet(VAR_JADE_CHAMPION, PickChallenger());
    FlagSet(FLAG_JADE_LEAGUE_PENDING);
    VarSet(VAR_JADE_LEAGUE_STEPS, 0);
}

// A waiting challenger takes the title 10 steps from now.
void JadeChampion_DevAbsenceSoon(struct ScriptContext *ctx)
{
    gSpecialVar_Result = JadeChampion_IsChampion() && FlagGet(FLAG_JADE_LEAGUE_PENDING);
    if (gSpecialVar_Result)
        VarSet(VAR_JADE_LEAGUE_STEPS, JADE_LEAGUE_ABSENCE_STEPS - 10);
}

// A random Elite Four member takes the title; a gym leader fills their room.
void JadeChampion_DevPromoteEliteFour(struct ScriptContext *ctx)
{
    DropTitle();
    FlagSet(FLAG_JADE_CHAMPION_ONCE);
    SeatChampion(JADE_CHAMP_FIRST_E4 + Random() % JADE_E4_ROOM_COUNT);
    gSpecialVar_Result = VarGet(VAR_JADE_CHAMPION);
}

// As before the first title: the next Elite Four run ends at a first-time champion.
void JadeChampion_DevNeverChampion(struct ScriptContext *ctx)
{
    u32 room;

    DropTitle();
    FlagClear(FLAG_JADE_CHAMPION_ONCE);
    FlagClear(FLAG_JADE_CHAMPION_FIXED);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_NONE);
    for (room = 0; room < JADE_E4_ROOM_COUNT; room++)
        SetStandIn(room, JADE_E4_ORIGINAL);
}

#include "global.h"
#include "jade_rogue_reports.h"
#include "jade_quests.h"
#include "jade_plan2.h"
#include "jade_atlas_lair.h"
#include "jade_storm_cave.h"
#include "jade_soar.h"
#include "jade_rainbow_wing.h"
#include "bg.h"
#include "difficulty.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "item.h"
#include "jade_champion.h"
#include "jade_run_settings.h"
#include "jade_settings_ui.h"
#include "map_name_popup.h"
#include "constants/region_map_sections.h"
#include "menu.h"
#include "money.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "battle_setup.h"
#include "rtc.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/flags.h"
#include "constants/lilycove_lady.h"
#include "constants/songs.h"
#include "constants/vars.h"

// Project Jade (G19-a, flow 85): the quest engine. See include/jade_quests.h.

#include "jade_surf_race.h"
#include "data/jade_quests.h"

STATIC_ASSERT(JADE_QUEST_COUNT <= JADE_QUEST_CAPACITY, JadeQuestsFitTheSave);

#define STATUS_MASK  0x07
#define STAGE_SHIFT  3
#define CHECKS_PER_FRAME 4 // quests looked at per frame when nothing happened: all of them take about a third of a second
#define MAX_PASSES   8  // one quest finishing can unlock the next: checks again, up to this many times
#define SIZE_RECORD_DEFAULT 0x8000 // src/pokemon_size_record.c DEFAULT_MAX_SIZE: no record shown yet

#define Q (&gSaveBlock1Ptr->jadeQuests)

enum PopupKind
{
    POPUP_NEW,
    POPUP_STAGE,
    POPUP_DONE,
    POPUP_FAILED,
};

#define POPUP_QUEUE 6

struct Popup
{
    u8 kind;
    u8 quest;
};

static EWRAM_DATA bool8 sDirty = FALSE;
static EWRAM_DATA bool8 sSilent = FALSE;
static EWRAM_DATA u8 sNextCheck = 0;
static EWRAM_DATA u16 sTalkMap = 0;    // the map and object of the talk in progress; sTalkLocalId 0 = none
static EWRAM_DATA u8 sTalkLocalId = 0;
static EWRAM_DATA u16 sEndedTalkMap = 0;
static EWRAM_DATA u8 sEndedTalkLocalId = 0;
static EWRAM_DATA struct Popup sPopups[POPUP_QUEUE] = {0};
static EWRAM_DATA u8 sPopupCount = 0;
static EWRAM_DATA bool8 sPopupShown = FALSE; // sPopupTaskId and sPopupWindowId are valid
static EWRAM_DATA u8 sPopupTaskId = 0;
static EWRAM_DATA u8 sPopupWindowId = 0;

// What the PC's Pokémon are and what they and the party hold, one bit each. The field checks the quests all the time, and
// reading 420 encrypted Pokémon for each item of each quest took many frames. The lists are made once and kept until a script ends or another
// screen opens (JadeQuests_ForgetBoxes): nothing else changes them.
static EWRAM_DATA bool8 sBoxesKnown = FALSE;
static EWRAM_DATA u32 sHeldItems[(ITEMS_COUNT + 31) / 32] = {0};
static EWRAM_DATA u32 sBoxSpecies[(NUM_SPECIES + 1 + 31) / 32] = {0}; // SPECIES_EGG is NUM_SPECIES

static bool32 OwnsItem(u32 item);
static void QueuePopup(u32 kind, u32 quest);
static void AdvanceStages(u32 quest, bool32 announce);

// --- state -------------------------------------------------------------------------------------------------

const struct JadeQuestInfo *JadeQuests_GetInfo(u32 quest)
{
    return &sJadeQuests[quest];
}

enum JadeQuestStatus JadeQuests_GetStatus(u32 quest)
{
    if (quest >= JADE_QUEST_COUNT)
        return JQS_NONE;
    return Q->state[quest] & STATUS_MASK;
}

u32 JadeQuests_GetStage(u32 quest)
{
    if (quest >= JADE_QUEST_COUNT)
        return 0;
    return Q->state[quest] >> STAGE_SHIFT;
}

static void SetState(u32 quest, enum JadeQuestStatus status, u32 stage)
{
    Q->state[quest] = status | (stage << STAGE_SHIFT);
}

static void MarkUnseen(u32 quest)
{
    Q->unseen[quest / 8] |= 1 << (quest % 8);
}

bool32 JadeQuests_IsUnseen(u32 quest)
{
    return (Q->unseen[quest / 8] >> (quest % 8)) & 1;
}

void JadeQuests_MarkSeen(u32 quest)
{
    Q->unseen[quest / 8] &= ~(1 << (quest % 8));
}

bool32 JadeQuests_IsInLog(u32 quest)
{
    switch (JadeQuests_GetStatus(quest))
    {
    case JQS_ACTIVE:
    case JQS_DONE:
    case JQS_FAILED:
    case JQS_PAUSED:
        return TRUE;
    default:
        return FALSE;
    }
}

bool32 JadeQuests_HasLog(void)
{
    return FlagGet(FLAG_SYS_POKENAV_GET);
}

static u16 GetToday(void)
{
    RtcCalcLocalTime();
    return gLocalTime.days;
}

// --- timers: steps since a stage started, days since a repeatable quest was done -------------------------

static struct JadeQuestTimer *FindTimer(u32 quest, bool32 isCooldown)
{
    u32 i;

    for (i = 0; i < JADE_QUEST_TIMERS; i++)
    {
        if (Q->timers[i].quest == quest + 1 && Q->timers[i].isCooldown == isCooldown)
            return &Q->timers[i];
    }
    return NULL;
}

static void FreeTimers(u32 quest, bool32 isCooldown)
{
    struct JadeQuestTimer *timer;

    while ((timer = FindTimer(quest, isCooldown)) != NULL)
        timer->quest = 0;
}

static void StartTimer(u32 quest, bool32 isCooldown, u16 start)
{
    u32 i;
    struct JadeQuestTimer *timer = FindTimer(quest, isCooldown);

    for (i = 0; timer == NULL && i < JADE_QUEST_TIMERS; i++)
    {
        if (Q->timers[i].quest == 0)
            timer = &Q->timers[i];
    }
    if (timer == NULL) // all taken: the oldest step timer makes room
        timer = &Q->timers[0];
    timer->quest = quest + 1;
    timer->isCooldown = isCooldown;
    timer->start = start;
}

static bool32 StageCounts(const struct JadeQuestCondBlock *block, u32 type)
{
    u32 i;

    for (i = 0; i < block->count; i++)
    {
        if (block->conds[i].type == type)
            return TRUE;
    }
    return FALSE;
}

// A stage that counts steps gets a timer when it starts.
static void OnStageStart(u32 quest)
{
    u32 stage = JadeQuests_GetStage(quest);
    const struct JadeQuestInfo *info = &sJadeQuests[quest];

    FreeTimers(quest, FALSE);
    if (stage < info->numStages
     && (StageCounts(&info->stages[stage].success, JQC_STEPS) || StageCounts(&info->stages[stage].fail, JQC_STEPS)))
        StartTimer(quest, FALSE, Q->stepCounter);
}

// --- conditions --------------------------------------------------------------------------------------------

static bool32 Compare(u32 value, u32 op, u32 target)
{
    switch (op)
    {
    default:
    case JQOP_EQ: return value == target;
    case JQOP_GE: return value >= target;
    case JQOP_LE: return value <= target;
    case JQOP_NE: return value != target;
    }
}

static u32 CountBadges(void)
{
    u32 i, count = 0;

    for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE08_GET; i++)
        count += FlagGet(i);
    return count;
}

void JadeQuests_ForgetBoxes(void)
{
    sBoxesKnown = FALSE;
}

static void SetHeld(u32 item)
{
    if (item < ITEMS_COUNT)
        sHeldItems[item / 32] |= 1u << (item % 32);
}

static void ReadBoxes(void)
{
    u32 box, pos;

    if (sBoxesKnown)
        return;
    memset(sHeldItems, 0, sizeof(sHeldItems));
    memset(sBoxSpecies, 0, sizeof(sBoxSpecies));
    for (pos = 0; pos < PARTY_SIZE; pos++)
        SetHeld(GetMonData(&gParties[B_TRAINER_PLAYER][pos], MON_DATA_HELD_ITEM));
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            const struct BoxPokemon *mon = &gPokemonStoragePtr->boxes[box][pos];
            u32 species, item;

            if (!mon->hasSpecies)
                continue;
            GetBoxMonSpeciesAndItem(mon, &species, &item);
            if (species <= NUM_SPECIES)
                sBoxSpecies[species / 32] |= 1u << (species % 32);
            SetHeld(item);
        }
    }
    sBoxesKnown = TRUE;
}

static bool32 HasMon(u32 species, u32 where)
{
    u32 i;

    if (where == 2)
        return GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES_OR_EGG) == species;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG) == species)
            return TRUE;
    }
    if (where == 0)
        return FALSE;
    ReadBoxes();
    return species <= NUM_SPECIES && (sBoxSpecies[species / 32] & (1u << (species % 32))) != 0;
}

static bool32 RunCheck(u32 check)
{
    switch (check)
    {
    case JQCHECK_HOENN_DEX:
        return HasAllHoennMons();
    case JQCHECK_LOTAD_RECORD:
        return VarGet(VAR_LOTAD_SIZE_RECORD) != SIZE_RECORD_DEFAULT;
    case JQCHECK_SEEDOT_RECORD:
        return VarGet(VAR_SEEDOT_SIZE_RECORD) != SIZE_RECORD_DEFAULT;
    case JQCHECK_FAVOR_LADY:
        return gSaveBlock1Ptr->lilycoveLady.favor.id == LILYCOVE_LADY_FAVOR
            && gSaveBlock1Ptr->lilycoveLady.favor.state != LILYCOVE_LADY_STATE_READY;
    case JQCHECK_THREE_REGIS:
        return JadeAtlasLair_HasCaughtRegis();
    case JQCHECK_FORGOTTEN_REGIS:
        return FlagGet(FLAG_JADE_HEARD_FORGOTTEN_REGIS) && !JadeStormCave_IsHuntOn();
    case JQCHECK_THREE_BIRDS:
        return JadeSoar_IsBirdDone(SPECIES_ARTICUNO) && JadeSoar_IsBirdDone(SPECIES_ZAPDOS) && JadeSoar_IsBirdDone(SPECIES_MOLTRES);
    case JQCHECK_THREE_BEASTS:
        return JadeRainbowWing_HasCaughtBeasts();
    case JQCHECK_HO_OH:
        return JadeSoar_IsBirdDone(SPECIES_HO_OH);
    case JQCHECK_FIELD_NOTES_1:
    case JQCHECK_FIELD_NOTES_2:
    case JQCHECK_FIELD_NOTES_3:
        return JadePlan2_FieldNotesDone(check - JQCHECK_FIELD_NOTES_1);
    }
    return FALSE;
}

static bool32 EvalCond(u32 quest, const struct JadeQuestCond *cond)
{
    switch (cond->type)
    {
    default:
    case JQC_NEVER:
        return FALSE;
    case JQC_FLAG:
        return FlagGet(cond->a) == (cond->b != 0);
    case JQC_VAR:
        return Compare(VarGet(cond->a), cond->op, cond->b);
    case JQC_BADGES:
        return CountBadges() >= cond->b;
    case JQC_CHAMPION:
        if (cond->b == 1)
            return JadeChampion_IsChampion();
        if (cond->b == 2)
            return !FlagGet(FLAG_JADE_CHAMPION_ONCE);
        return FlagGet(FLAG_JADE_CHAMPION_ONCE);
    case JQC_QUEST:
    {
        enum JadeQuestStatus status = JadeQuests_GetStatus(cond->a);

        switch (cond->op)
        {
        case 0: return status == JQS_NONE;
        case 1: return (status == JQS_ACTIVE || status == JQS_PAUSED) && JadeQuests_GetStage(cond->a) >= cond->b;
        case 2: return status == JQS_DONE || status == JQS_DONE_UNLOGGED;
        case 3: return status == JQS_FAILED;
        case 4: return status == JQS_PAUSED;
        }
        return FALSE;
    }
    case JQC_HAS_ITEM:
        if (cond->op == 1)
            return OwnsItem(cond->a);
        return CheckBagHasItem(cond->a, cond->b);
    case JQC_HAS_MON:
        return HasMon(cond->a, cond->op);
    case JQC_PARTY_SIZE:
        return CalculatePlayerPartyCount() >= cond->b;
    case JQC_MONEY:
        return GetMoney(&gSaveBlock1Ptr->money) >= cond->b;
    case JQC_ON_MAP:
        return ((gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum) == cond->a;
    case JQC_TIME_OF_DAY:
        return GetTimeOfDay() == cond->a;
    case JQC_STEPS:
    {
        struct JadeQuestTimer *timer = FindTimer(quest, FALSE);

        if (timer == NULL)
            return FALSE;
        return Compare((u16)(Q->stepCounter - timer->start), cond->op, cond->b);
    }
    case JQC_DIFFICULTY:
        return GetCurrentDifficultyLevel() == cond->a;
    case JQC_NUZLOCKE:
        return (JadeRun_IsNuzlocke() != FALSE) == (cond->b != 0);
    case JQC_TRAINER:
        return HasTrainerBeenFought(cond->a);
    case JQC_DEX_CAUGHT:
        return GetSetPokedexFlag(SpeciesToNationalPokedexNum(cond->a), FLAG_GET_CAUGHT);
    case JQC_CHECK:
        return RunCheck(cond->a);
    }
}

static bool32 EvalBlock(u32 quest, const struct JadeQuestCondBlock *block, bool32 emptyHolds)
{
    u32 i;

    if (block->count == 0)
        return emptyHolds;
    for (i = 0; i < block->count; i++)
    {
        bool32 holds = EvalCond(quest, &block->conds[i]);

        if (block->any && holds)
            return TRUE;
        if (!block->any && !holds)
            return FALSE;
    }
    return !block->any;
}

bool32 JadeQuests_IsOffered(u32 quest)
{
    const struct JadeQuestInfo *info;
    enum JadeQuestStatus status = JadeQuests_GetStatus(quest);

    if (quest >= JADE_QUEST_COUNT)
        return FALSE;
    info = &sJadeQuests[quest];
    if (status != JQS_NONE && !(status == JQS_FAILED && info->redo))
        return FALSE;
    return EvalBlock(quest, &info->unlock, TRUE);
}

// Project Jade (S-10): whether any quest is given by a person on this map (the NPC bubbles ask once per map)
bool32 JadeQuests_HasNpcGiverOn(u16 map)
{
    for (u32 quest = 0; quest < JADE_QUEST_COUNT; quest++)
    {
        if (sJadeQuests[quest].giver == JADE_GIVER_NPC && sJadeQuests[quest].giverMap == map)
            return TRUE;
    }
    return FALSE;
}

bool32 JadeQuests_IsOfferedByNpc(u16 map, u8 localId)
{
    for (u32 quest = 0; quest < JADE_QUEST_COUNT; quest++)
    {
        const struct JadeQuestInfo *info = &sJadeQuests[quest];

        if (info->giver == JADE_GIVER_NPC && info->giverLocalId == localId && info->giverMap == map
         && JadeQuests_IsOffered(quest))
            return TRUE;
    }
    return FALSE;
}

bool32 JadeQuests_IsStageDone(u32 quest, u32 stage)
{
    const struct JadeQuestInfo *info = &sJadeQuests[quest];

    if (stage < JadeQuests_GetStage(quest) || JadeQuests_GetStatus(quest) == JQS_DONE)
        return TRUE;
    if (stage >= info->numStages)
        return FALSE;
    return EvalBlock(quest, &info->stages[stage].success, FALSE);
}

// --- changes -----------------------------------------------------------------------------------------------

static void Finish(u32 quest, bool32 announce)
{
    const struct JadeQuestInfo *info = &sJadeQuests[quest];

    SetState(quest, JQS_DONE, info->numStages);
    FreeTimers(quest, FALSE);
    if (info->repeat == JADE_REPEAT_DAILY || info->repeat == JADE_REPEAT_WEEKLY || info->cooldownDays != 0)
        StartTimer(quest, TRUE, GetToday());
    MarkUnseen(quest);
    if (announce)
        QueuePopup(POPUP_DONE, quest);
    if (Q->tracked == quest + 1)
        Q->tracked = 0;
    sDirty = TRUE;
}

// Goes past every stage whose success already holds.
static void AdvanceStages(u32 quest, bool32 announce)
{
    const struct JadeQuestInfo *info = &sJadeQuests[quest];
    u32 stage = JadeQuests_GetStage(quest);
    bool32 moved = FALSE;

    while (stage < info->numStages && EvalBlock(quest, &info->stages[stage].success, FALSE))
    {
        stage++;
        moved = TRUE;
    }
    if (!moved)
        return;
    if (stage >= info->numStages)
    {
        Finish(quest, announce);
        return;
    }
    SetState(quest, JadeQuests_GetStatus(quest), stage);
    OnStageStart(quest);
    MarkUnseen(quest);
    if (announce)
        QueuePopup(POPUP_STAGE, quest);
    sDirty = TRUE;
}

// fromTalk: the talk that gave the quest may also have finished it; then it never shows.
static bool32 Acquire(u32 quest, bool32 fromTalk)
{
    const struct JadeQuestInfo *info = &sJadeQuests[quest];

    SetState(quest, JQS_ACTIVE, 0);
    OnStageStart(quest);
    AdvanceStages(quest, FALSE);
    if (JadeQuests_GetStatus(quest) == JQS_DONE)
    {
        if (fromTalk)
        {
            SetState(quest, JQS_DONE_UNLOGGED, info->numStages);
            JadeQuests_MarkSeen(quest);
        }
        else if (!sSilent)
        {
            QueuePopup(POPUP_DONE, quest);
        }
        return FALSE;
    }
    MarkUnseen(quest);
    if (!sSilent)
        QueuePopup(POPUP_NEW, quest);
    sDirty = TRUE;
    return TRUE;
}

bool32 JadeQuests_Start(u32 quest)
{
    if (quest >= JADE_QUEST_COUNT)
        return FALSE;
    switch (JadeQuests_GetStatus(quest))
    {
    case JQS_ACTIVE:
    case JQS_PAUSED:
        return FALSE;
    default:
        return Acquire(quest, FALSE);
    }
}

void JadeQuests_SetStage(u32 quest, u32 stage)
{
    const struct JadeQuestInfo *info;
    enum JadeQuestStatus status;

    if (quest >= JADE_QUEST_COUNT)
        return;
    info = &sJadeQuests[quest];
    status = JadeQuests_GetStatus(quest);
    if (status != JQS_ACTIVE && status != JQS_PAUSED)
    {
        // A stage set on a quest never taken: it's taken now, silently if that finishes it.
        SetState(quest, JQS_ACTIVE, 0);
        status = JQS_ACTIVE;
        if (stage < info->numStages)
        {
            MarkUnseen(quest);
            if (!sSilent)
                QueuePopup(POPUP_NEW, quest);
        }
    }
    if (stage >= info->numStages)
    {
        Finish(quest, !sSilent);
        return;
    }
    SetState(quest, status, stage);
    OnStageStart(quest);
    MarkUnseen(quest);
    if (!sSilent)
        QueuePopup(POPUP_STAGE, quest);
    sDirty = TRUE;
}

void JadeQuests_Advance(u32 quest)
{
    enum JadeQuestStatus status = JadeQuests_GetStatus(quest);

    if (quest >= JADE_QUEST_COUNT)
        return;
    if (status != JQS_ACTIVE && status != JQS_PAUSED)
        JadeQuests_Complete(quest);
    else
        JadeQuests_SetStage(quest, JadeQuests_GetStage(quest) + 1);
}

void JadeQuests_ForceStageDone(u32 quest, u32 stage)
{
    enum JadeQuestStatus status = JadeQuests_GetStatus(quest);

    if ((status == JQS_ACTIVE || status == JQS_PAUSED) && JadeQuests_GetStage(quest) == stage)
        JadeQuests_SetStage(quest, stage + 1);
}

// A quest finished without ever being taken (done on the spot) is never shown.
void JadeQuests_Complete(u32 quest)
{
    enum JadeQuestStatus status;

    if (quest >= JADE_QUEST_COUNT)
        return;
    status = JadeQuests_GetStatus(quest);
    if (status == JQS_ACTIVE || status == JQS_PAUSED)
    {
        Finish(quest, !sSilent);
    }
    else if (status == JQS_NONE)
    {
        SetState(quest, JQS_DONE_UNLOGGED, sJadeQuests[quest].numStages);
        if (sJadeQuests[quest].repeat != JADE_REPEAT_NONE)
            StartTimer(quest, TRUE, GetToday());
    }
}

void JadeQuests_Fail(u32 quest)
{
    const struct JadeQuestInfo *info;
    enum JadeQuestStatus status = JadeQuests_GetStatus(quest);

    if (quest >= JADE_QUEST_COUNT || (status != JQS_ACTIVE && status != JQS_PAUSED))
        return;
    info = &sJadeQuests[quest];
    switch (info->onFail)
    {
    case JADE_ONFAIL_RESTART_STAGE:
        OnStageStart(quest);
        break;
    case JADE_ONFAIL_RESTART_QUEST:
        SetState(quest, status, 0);
        OnStageStart(quest);
        break;
    default:
        SetState(quest, JQS_FAILED, JadeQuests_GetStage(quest));
        FreeTimers(quest, FALSE);
        if (Q->tracked == quest + 1)
            Q->tracked = 0;
        break;
    }
    MarkUnseen(quest);
    if (!sSilent)
        QueuePopup(POPUP_FAILED, quest);
    sDirty = TRUE;
}

// --- the current objective ---------------------------------------------------------------------------------

u32 JadeQuests_GetTracked(void)
{
    s32 i;

    if (Q->tracked != 0 && JadeQuests_GetStatus(Q->tracked - 1) == JQS_ACTIVE)
        return Q->tracked - 1;
    for (i = JADE_QUEST_COUNT - 1; i >= 0; i--)
    {
        if (sJadeQuests[i].category == JADE_QUEST_MAIN && JadeQuests_GetStatus(i) == JQS_ACTIVE)
            return i;
    }
    return JADE_QUEST_COUNT;
}

void JadeQuests_SetTracked(u32 quest)
{
    Q->tracked = (quest < JADE_QUEST_COUNT) ? quest + 1 : 0;
}

// Project Jade (G19-p): the town map, the fly map and the PokéNav's map put a flag on this square.
mapsec_u8_t JadeQuests_GetTrackedMapSec(void)
{
    u32 quest = JadeQuests_GetTracked(), stage;

    if (quest >= JADE_QUEST_COUNT)
        return MAPSEC_NONE;
    stage = JadeQuests_GetStage(quest);
    if (stage >= sJadeQuests[quest].numStages)
        return MAPSEC_NONE;
    return sJadeQuests[quest].stages[stage].mapSec;
}

const u8 *JadeQuests_GetObjective(u32 quest)
{
    const struct JadeQuestInfo *info;
    u32 stage;

    if (quest >= JADE_QUEST_COUNT)
        return NULL;
    info = &sJadeQuests[quest];
    stage = JadeQuests_GetStage(quest);
    if (stage >= info->numStages)
        return info->summary;
    return JadeQuests_GetStageObjective(quest, stage);
}

// A stage's objective; an open rogue report names its rogue (G19-l).
const u8 *JadeQuests_GetStageObjective(u32 quest, u32 stage)
{
    const u8 *rogue;

    if (quest >= JADE_QUEST_COUNT || stage >= sJadeQuests[quest].numStages)
        return NULL;
    rogue = JadeRogueReports_GetObjective(quest);
    return rogue != NULL ? rogue : sJadeQuests[quest].stages[stage].objective;
}

// --- items -------------------------------------------------------------------------------------------------

static bool32 AnyMonHolds(enum Item item)
{
    ReadBoxes();
    return item < ITEMS_COUNT && (sHeldItems[item / 32] & (1u << (item % 32))) != 0;
}

// The player has one somewhere: in the bag, the PC or held by a Pokémon (G19-j: a Mega Stone given to its Pokémon
// still counts as found).
static bool32 OwnsItem(u32 item)
{
    return CheckBagHasItem(item, 1) || CheckPCHasItem(item, 1) || AnyMonHolds(item);
}

bool32 JadeQuests_PlayerOwnsItem(u32 item) // for scripts, which may just have changed the boxes
{
    JadeQuests_ForgetBoxes();
    return OwnsItem(item);
}

// --- checking every quest ----------------------------------------------------------------------------------

static bool32 CooldownOver(u32 quest)
{
    const struct JadeQuestInfo *info = &sJadeQuests[quest];
    struct JadeQuestTimer *timer = FindTimer(quest, TRUE);
    u32 days = info->cooldownDays;

    if (info->repeat == JADE_REPEAT_DAILY && days < 1)
        days = 1;
    if (info->repeat == JADE_REPEAT_WEEKLY && days < 7)
        days = 7;
    if (timer == NULL || days == 0)
        return TRUE;
    if ((u16)(GetToday() - timer->start) < days)
        return FALSE;
    FreeTimers(quest, TRUE);
    return TRUE;
}

static void CheckQuest(u32 quest, u16 talkMap, u8 talkLocalId)
{
    const struct JadeQuestInfo *info = &sJadeQuests[quest];
    enum JadeQuestStatus status = JadeQuests_GetStatus(quest);
    bool32 announce = !sSilent;

    switch (status)
    {
    case JQS_DONE:
    case JQS_DONE_UNLOGGED:
        // A repeatable request can be taken again once its cooldown is over.
        if (info->repeat == JADE_REPEAT_NONE || !CooldownOver(quest))
            return;
        if (info->giver != JADE_GIVER_NPC || talkLocalId == 0)
            return;
        // its giver is being asked again
        if (info->giverLocalId == talkLocalId && info->giverMap == talkMap && EvalBlock(quest, &info->unlock, TRUE))
            Acquire(quest, TRUE);
        return;
    case JQS_NONE:
    case JQS_FAILED:
        if (status == JQS_FAILED && !info->redo)
            return;
        if (info->giver == JADE_GIVER_SCRIPT)
            return;
        if (info->giver == JADE_GIVER_NPC && (talkLocalId == 0 || info->giverLocalId != talkLocalId || info->giverMap != talkMap))
            return;
        if (info->giver == JADE_GIVER_NONE && status != JQS_NONE)
            return;
        if (EvalBlock(quest, &info->unlock, TRUE))
            Acquire(quest, info->giver == JADE_GIVER_NPC);
        return;
    case JQS_ACTIVE:
    case JQS_PAUSED:
        if (info->pause.count != 0)
        {
            bool32 paused = EvalBlock(quest, &info->pause, FALSE);

            if (paused != (status == JQS_PAUSED))
            {
                status = paused ? JQS_PAUSED : JQS_ACTIVE;
                SetState(quest, status, JadeQuests_GetStage(quest));
                MarkUnseen(quest);
            }
            if (paused)
                return;
        }
        if (info->failable && JadeQuests_GetStage(quest) < info->numStages
         && EvalBlock(quest, &info->stages[JadeQuests_GetStage(quest)].fail, FALSE))
        {
            JadeQuests_Fail(quest);
            return;
        }
        AdvanceStages(quest, announce);
        return;
    }
}

static void UpdateAll(bool32 silent)
{
    u32 pass, quest;
    u16 talkMap = sEndedTalkMap;
    u8 talkLocalId = sEndedTalkLocalId;

    sEndedTalkLocalId = 0;
    if (Q->version != JADE_QUEST_SAVE_VERSION)
    {
        // A save from before the quest log, or a new game: catch up from the flags without pop-ups.
        Q->version = JADE_QUEST_SAVE_VERSION;
        silent = TRUE;
    }
    sSilent = silent;
    for (pass = 0; pass < MAX_PASSES; pass++)
    {
        sDirty = FALSE;
        for (quest = 0; quest < JADE_QUEST_COUNT; quest++)
            CheckQuest(quest, talkMap, talkLocalId);
        talkLocalId = 0; // a talk takes quests in the first pass only
        if (!sDirty)
            break;
    }
    sSilent = FALSE;
    sDirty = FALSE;
}

void JadeQuests_Update(bool32 silent)
{
    JadeQuests_ForgetBoxes();
    UpdateAll(silent);
}

// --- hooks -------------------------------------------------------------------------------------------------

void JadeQuests_OnNewGame(void)
{
    memset(Q, 0, sizeof(*Q));
}

void JadeQuests_OnTalk(u32 localId)
{
    sTalkMap = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    sTalkLocalId = localId;
}

void JadeQuests_OnScriptEnd(void)
{
    if (sTalkLocalId != 0)
    {
        sEndedTalkMap = sTalkMap;
        sEndedTalkLocalId = sTalkLocalId;
        sTalkLocalId = 0;
    }
    JadeQuests_ForgetBoxes();
    sDirty = TRUE;
}

void JadeQuests_OnStep(void)
{
    Q->stepCounter++; // the quests that count steps are looked at within a third of a second
}

// Finding one changed makes the next frame check them all, as before.
static void CheckNextQuests(void)
{
    sSilent = FALSE;
    for (u32 i = 0; i < CHECKS_PER_FRAME; i++)
    {
        CheckQuest(sNextCheck, 0, 0);
        sNextCheck = (sNextCheck + 1) % JADE_QUEST_COUNT;
    }
}

static void TryShowPopup(void);

void JadeQuests_FieldUpdate(void)
{
    if (sDirty || sEndedTalkLocalId != 0 || Q->version != JADE_QUEST_SAVE_VERSION)
        UpdateAll(FALSE);
    else
        CheckNextQuests();
    TryShowPopup();
}

// --- pop-ups -----------------------------------------------------------------------------------------------
// A plate at the top of the screen in the menus' teal (src/jade_settings_ui.c), sliding in on BG0 as the map name
// does. Only while the player has control; anything that takes it away (a talk, a battle, the start menu) hides it.

#define POPUP_WIDTH    26
#define POPUP_HEIGHT   4
#define POPUP_TILE     0x107 // the map name pop-up's tiles: that one is never shown at the same time
#define POPUP_PALETTE  STD_WINDOW_PALETTE_NUM
#define POPUP_HIDDEN_Y (POPUP_HEIGHT * 8 + 4)
#define POPUP_WAIT     150

enum
{
    tState,
    tY,
    tTimer,
};

static const struct WindowTemplate sPopupWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = (30 - POPUP_WIDTH) / 2,
    .tilemapTop = 0,
    .width = POPUP_WIDTH,
    .height = POPUP_HEIGHT,
    .paletteNum = POPUP_PALETTE,
    .baseBlock = POPUP_TILE,
};

static const u8 sText_NewQuest[]     = _("NEW QUEST");
static const u8 sText_NewMain[]      = _("NEW MAIN QUEST");
static const u8 sText_NewRequest[]   = _("NEW REQUEST");
static const u8 sText_QuestDone[]    = _("QUEST COMPLETE");
static const u8 sText_RequestDone[]  = _("REQUEST COMPLETE");
static const u8 sText_QuestFailed[]  = _("QUEST FAILED");

static void QueuePopup(u32 kind, u32 quest)
{
    u32 i;

    if (!JadeQuests_HasLog())
        return;
    // A newer word on the same quest replaces the older one still waiting.
    for (i = 0; i < sPopupCount; i++)
    {
        if (sPopups[i].quest == quest)
        {
            if (!(sPopups[i].kind == POPUP_NEW && kind == POPUP_STAGE))
                sPopups[i].kind = kind;
            return;
        }
    }
    if (sPopupCount == POPUP_QUEUE)
    {
        memmove(&sPopups[0], &sPopups[1], sizeof(sPopups[0]) * (POPUP_QUEUE - 1));
        sPopupCount--;
    }
    sPopups[sPopupCount].kind = kind;
    sPopups[sPopupCount].quest = quest;
    sPopupCount++;
}

static void DrawPopup(const struct Popup *popup)
{
    static const u8 sColors_Head[] = {TEXT_COLOR_TRANSPARENT, ROW_VALUE, ROW_VALUE_SH};
    static const u8 sColors_Text[] = {TEXT_COLOR_TRANSPARENT, ROW_INK, ROW_INK_SH};
    const struct JadeQuestInfo *info = &sJadeQuests[popup->quest];
    const u8 *head, *text = info->title;
    u32 width = POPUP_WIDTH * 8;

    switch (popup->kind)
    {
    default:
    case POPUP_NEW:
        head = info->category == JADE_QUEST_MAIN ? sText_NewMain : info->category == JADE_QUEST_REQUEST ? sText_NewRequest : sText_NewQuest;
        break;
    case POPUP_STAGE:
        head = info->title;
        text = JadeQuests_GetObjective(popup->quest);
        break;
    case POPUP_DONE:
        head = info->category == JADE_QUEST_REQUEST ? sText_RequestDone : sText_QuestDone;
        break;
    case POPUP_FAILED:
        head = sText_QuestFailed;
        break;
    }

    FillWindowPixelBuffer(sPopupWindowId, PIXEL_FILL(0));
    JadeSettingsUi_DrawBox(sPopupWindowId, ROW_BAR_LINE, ROW_BAR_LINE, 0, 0, width, POPUP_HEIGHT * 8, 4);
    JadeSettingsUi_DrawBox(sPopupWindowId, ROW_CARD, ROW_BORDER, 1, 1, width - 2, POPUP_HEIGHT * 8 - 2, 4);
    FillWindowPixelRect(sPopupWindowId, PIXEL_FILL(ROW_ORANGE), 5, 5, 3, POPUP_HEIGHT * 8 - 10);
    AddTextPrinterParameterized3(sPopupWindowId, JadeSettingsUi_PickFont(head, width - 20), 12, 2, sColors_Head, TEXT_SKIP_DRAW, head);
    AddTextPrinterParameterized3(sPopupWindowId, JadeSettingsUi_PickFont(text, width - 20), 12, 15, sColors_Text, TEXT_SKIP_DRAW, text);
    PutWindowTilemap(sPopupWindowId);
    CopyWindowToVram(sPopupWindowId, COPYWIN_FULL);
}

static void Task_Popup(u8 taskId);

static void RemovePopup(void)
{
    if (!sPopupShown)
        return;
    sPopupShown = FALSE;
    if (gTasks[sPopupTaskId].isActive && gTasks[sPopupTaskId].func == Task_Popup)
        DestroyTask(sPopupTaskId);
    ClearWindowTilemap(sPopupWindowId);
    CopyWindowToVram(sPopupWindowId, COPYWIN_MAP);
    RemoveWindow(sPopupWindowId);
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(POPUP_PALETTE), PLTT_SIZE_4BPP);
}

static void Task_Popup(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (data[tState])
    {
    case 0: // slide in
        data[tY] -= 2;
        if (data[tY] <= 0)
        {
            data[tY] = 0;
            data[tState]++;
        }
        break;
    case 1:
        if (++data[tTimer] >= POPUP_WAIT)
            data[tState]++;
        break;
    case 2: // slide out
        data[tY] += 2;
        if (data[tY] >= POPUP_HIDDEN_Y)
        {
            RemovePopup();
            SetGpuReg(REG_OFFSET_BG0VOFS, 0);
            return;
        }
        break;
    }
    SetGpuReg(REG_OFFSET_BG0VOFS, data[tY]);
}

static bool32 IsPopupShown(void)
{
    if (!sPopupShown)
        return FALSE;
    if (gTasks[sPopupTaskId].isActive && gTasks[sPopupTaskId].func == Task_Popup)
        return TRUE;
    // The overworld was set up again (after a battle or a menu): its windows and tasks went with the old one.
    sPopupShown = FALSE;
    return FALSE;
}

static void TryShowPopup(void)
{
    struct Popup popup;

    // (in a surf race the pop-ups wait: they slide bg0, where its HUD is)
    if (sPopupCount == 0 || IsPopupShown() || IsMapNamePopupActive() || JadeSurfRace_IsActive())
        return;
    popup = sPopups[0];
    sPopupCount--;
    memmove(&sPopups[0], &sPopups[1], sizeof(sPopups[0]) * sPopupCount);

    sPopupWindowId = AddWindow(&sPopupWindowTemplate);
    if (sPopupWindowId == WINDOW_NONE)
        return;
    LoadPalette(gJadeSettingsRows_Pal, BG_PLTT_ID(POPUP_PALETTE), PLTT_SIZE_4BPP);
    SetGpuReg(REG_OFFSET_BG0VOFS, POPUP_HIDDEN_Y);
    DrawPopup(&popup);
    PlaySE(popup.kind == POPUP_DONE ? SE_RG_HELP_OPEN : SE_RG_CARD_FLIP);
    sPopupTaskId = CreateTask(Task_Popup, 90);
    gTasks[sPopupTaskId].data[tState] = 0;
    gTasks[sPopupTaskId].data[tY] = POPUP_HIDDEN_Y;
    gTasks[sPopupTaskId].data[tTimer] = 0;
    sPopupShown = TRUE;
}

// The player lost control (a talk, a battle, the start menu): the pop-up goes at once; the queue waits.
void JadeQuests_HidePopup(void)
{
    if (!IsPopupShown())
        return;
    RemovePopup();
    SetGpuReg_ForcedBlank(REG_OFFSET_BG0VOFS, 0);
}

// --- specials (asm/macros/event.inc: quest_start, quest_advance...) ----------------------------------------

void JadeQuest_Start(void)
{
    gSpecialVar_Result = JadeQuests_Start(gSpecialVar_0x8004);
}

void JadeQuest_Advance(void)
{
    JadeQuests_Advance(gSpecialVar_0x8004);
}

void JadeQuest_SetStage(void)
{
    JadeQuests_SetStage(gSpecialVar_0x8004, gSpecialVar_0x8005);
}

void JadeQuest_Complete(void)
{
    JadeQuests_Complete(gSpecialVar_0x8004);
}

void JadeQuest_Fail(void)
{
    JadeQuests_Fail(gSpecialVar_0x8004);
}

// VAR_RESULT: QUEST_STATE_* (constants/jade_quests.h: 0 not taken, 1 active, 2 done, 3 failed, 4 paused)
void JadeQuest_GetState(void)
{
    static const u8 sScriptState[] =
    {
        [JQS_NONE] = 0,
        [JQS_ACTIVE] = 1,
        [JQS_DONE] = 2,
        [JQS_FAILED] = 3,
        [JQS_DONE_UNLOGGED] = 2,
        [JQS_PAUSED] = 4,
    };

    gSpecialVar_Result = sScriptState[JadeQuests_GetStatus(gSpecialVar_0x8004)];
}

void JadeQuest_GetStage(void)
{
    gSpecialVar_Result = JadeQuests_GetStage(gSpecialVar_0x8004);
}

// The `play --quests` boot: catch up now, so the changes after it bring pop-ups.
void JadeQuest_DebugCatchUp(void)
{
    JadeQuests_Update(TRUE);
}

// G19-j: a script hands over something that unlocks many quests at once (the Mega Ring): they're taken without a
// pop-up each, and the script says so in one line.
void JadeQuest_UpdateSilently(void)
{
    JadeQuests_Update(TRUE);
}

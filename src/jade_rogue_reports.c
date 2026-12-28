#include "global.h"
#include "battle.h"
#include "difficulty.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "item.h"
#include "jade_champion.h"
#include "jade_quests.h"
#include "jade_rogue_reports.h"
#include "money.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/jade_quests.h"
#include "constants/maps.h"
#include "constants/species.h"

// Project Jade (G19-l, flow 85): rogue reports that repeat. See include/jade_rogue_reports.h.

extern const u8 JadeRogueReport_EventScript_ReportCall[];
extern const u8 JadeRogueReport_EventScript_Rogue[];

#include "data/jade_rogue_spots.h"

#define SLOT_SPOT(v)   (((v) & 0xF) - 1)
#define SLOT_ROGUE(v)  (((v) >> 4) & 0xF)
#define SLOT_SPAWN(v)  (((v) >> 8) & 0x3)

struct JadeRogueReward
{
    u16 item;
    u16 qty;
};

static const struct JadeRogueReward sPoolCommon[] =
{
    {ITEM_HYPER_POTION, 3}, {ITEM_FULL_RESTORE, 1}, {ITEM_MAX_REPEL, 3}, {ITEM_ULTRA_BALL, 5}, {ITEM_STARDUST, 3},
};
static const struct JadeRogueReward sPoolMid[] =
{
    {ITEM_PP_UP, 1}, {ITEM_RARE_CANDY, 1}, {ITEM_MAX_REVIVE, 1}, {ITEM_STAR_PIECE, 1}, {ITEM_BIG_PEARL, 1},
};
static const struct JadeRogueReward sPoolHigh[] =
{
    {ITEM_PP_MAX, 1}, {ITEM_ABILITY_CAPSULE, 1}, {ITEM_BOTTLE_CAP, 1}, {ITEM_BIG_NUGGET, 1},
};
static const struct JadeRogueReward sPoolTop[] =
{
    {ITEM_GOLD_BOTTLE_CAP, 1}, {ITEM_ABILITY_PATCH, 1}, {ITEM_COMET_SHARD, 1},
};

#define NUM_MINTS (ITEM_SERIOUS_MINT - ITEM_LONELY_MINT + 1)
#define MAX_REWARDS 4

EWRAM_DATA bool8 gJadeRogueBattle = FALSE;
static EWRAM_DATA u8 sActiveSlot = 0;
static EWRAM_DATA struct JadeRogueReward sRewards[MAX_REWARDS] = {0};
static EWRAM_DATA u8 sNumRewards = 0;
static EWRAM_DATA u8 sNextReward = 0;
static EWRAM_DATA u8 sObjective[JADE_ROGUE_SLOTS][48] = {0};

static const u8 *const sTierNames[] =
{
    [JADE_ROGUE_TIER_I] = COMPOUND_STRING("I"),
    [JADE_ROGUE_TIER_II] = COMPOUND_STRING("II"),
    [JADE_ROGUE_TIER_III] = COMPOUND_STRING("III"),
    [JADE_ROGUE_TIER_IV] = COMPOUND_STRING("IV"),
};

static u16 SlotVar(u32 slot)
{
    return slot == 0 ? VAR_JADE_ROGUE_SLOT_0 : VAR_JADE_ROGUE_SLOT_1;
}

const struct JadeRogueSpot *JadeRogueReports_GetSpot(u32 spot)
{
    return spot < JADE_ROGUE_SPOT_COUNT ? &sJadeRogueSpots[spot] : NULL;
}

bool32 JadeRogueReports_GetSlot(u32 slot, u32 *spot, u32 *rogue, u32 *spawn)
{
    u32 value;

    if (slot >= JADE_ROGUE_SLOTS)
        return FALSE;
    value = VarGet(SlotVar(slot));
    if (value == 0 || SLOT_SPOT(value) >= JADE_ROGUE_SPOT_COUNT || SLOT_ROGUE(value) >= JADE_ROGUE_PER_SPOT
     || SLOT_SPAWN(value) >= sJadeRogueSpots[SLOT_SPOT(value)].numSpawns)
        return FALSE;
    if (spot)
        *spot = SLOT_SPOT(value);
    if (rogue)
        *rogue = SLOT_ROGUE(value);
    if (spawn)
        *spawn = SLOT_SPAWN(value);
    return TRUE;
}

void JadeRogueReports_OpenSlot(u32 slot, u32 spot, u32 rogue, u32 spawn)
{
    if (slot < JADE_ROGUE_SLOTS)
        VarSet(SlotVar(slot), (spot + 1) | (rogue << 4) | (spawn << 8));
}

void JadeRogueReports_ClearSlot(u32 slot)
{
    if (slot < JADE_ROGUE_SLOTS)
        VarSet(SlotVar(slot), 0);
}

bool32 JadeRogueReports_IsSpotOpen(u32 spot)
{
    u32 i, open;

    for (i = 0; i < JADE_ROGUE_SLOTS; i++)
    {
        if (JadeRogueReports_GetSlot(i, &open, NULL, NULL) && open == spot)
            return TRUE;
    }
    return FALSE;
}

static u32 FreeSlot(void)
{
    u32 i;

    for (i = 0; i < JADE_ROGUE_SLOTS; i++)
    {
        if (!JadeRogueReports_GetSlot(i, NULL, NULL, NULL))
            return i;
    }
    return JADE_ROGUE_SLOTS;
}

u32 JadeRogueReports_Open(u32 rand)
{
    u32 slot = FreeSlot(), spots[JADE_ROGUE_SPOT_COUNT], count = 0, i, spot;

    if (slot >= JADE_ROGUE_SLOTS)
        return JADE_ROGUE_SLOTS;
    for (i = 0; i < JADE_ROGUE_SPOT_COUNT; i++)
    {
        if (!JadeRogueReports_IsSpotOpen(i))
            spots[count++] = i;
    }
    if (count == 0)
        return JADE_ROGUE_SLOTS;
    spot = spots[rand % count];
    rand /= count;
    // Each spot lists 1 tier I and 3 each of II, III, IV, so an even pick of 10 gives tier I 1 time in 10.
    JadeRogueReports_OpenSlot(slot, spot, rand % JADE_ROGUE_PER_SPOT, (rand / JADE_ROGUE_PER_SPOT) % sJadeRogueSpots[spot].numSpawns);
    return slot;
}

// --- rules -------------------------------------------------------------------------------------------------

static s32 DifficultyLevelShift(u32 difficulty)
{
    switch (difficulty)
    {
    case DIFFICULTY_EASY:    return -5;
    case DIFFICULTY_HARD:    return 5;
    case DIFFICULTY_RADICAL: return 10;
    default:                 return 0;
    }
}

u32 JadeRogueReports_GetLevel(u32 tier, u32 difficulty)
{
    static const u8 sBase[] = {[JADE_ROGUE_TIER_I] = 70, [JADE_ROGUE_TIER_II] = 65, [JADE_ROGUE_TIER_III] = 60, [JADE_ROGUE_TIER_IV] = 55};
    s32 level;

    if (tier < JADE_ROGUE_TIER_I || tier > JADE_ROGUE_TIER_IV)
        tier = JADE_ROGUE_TIER_IV;
    level = sBase[tier] + DifficultyLevelShift(difficulty);
    return level > MAX_LEVEL ? MAX_LEVEL : level;
}

// Candies and money: Easy x0.5, Normal x1, Hard x1.5, Radical x2, rounded up.
static u32 ScaleReward(u32 amount, u32 difficulty)
{
    switch (difficulty)
    {
    case DIFFICULTY_EASY:    return (amount + 1) / 2;
    case DIFFICULTY_HARD:    return (amount * 3 + 1) / 2;
    case DIFFICULTY_RADICAL: return amount * 2;
    default:                 return amount;
    }
}

u32 JadeRogueReports_GetCandyItem(u32 tier)
{
    switch (tier)
    {
    case JADE_ROGUE_TIER_I:   return ITEM_EXP_CANDY_XL;
    case JADE_ROGUE_TIER_II:  return ITEM_EXP_CANDY_L;
    case JADE_ROGUE_TIER_III: return ITEM_EXP_CANDY_M;
    default:                  return ITEM_EXP_CANDY_S;
    }
}

u32 JadeRogueReports_GetCandyCount(u32 tier, u32 difficulty)
{
    return ScaleReward(tier <= JADE_ROGUE_TIER_II ? 2 : 3, difficulty);
}

u32 JadeRogueReports_GetMoney(u32 tier, u32 difficulty)
{
    static const u16 sMoney[] = {[JADE_ROGUE_TIER_I] = 20000, [JADE_ROGUE_TIER_II] = 10000, [JADE_ROGUE_TIER_III] = 6000, [JADE_ROGUE_TIER_IV] = 3000};

    if (tier < JADE_ROGUE_TIER_I || tier > JADE_ROGUE_TIER_IV)
        tier = JADE_ROGUE_TIER_IV;
    return ScaleReward(sMoney[tier], difficulty);
}

// IV: +1 to its better attacking stat; III: and Speed; II: and its better defence; I: all five (SM's totems' omni-boost).
u32 JadeRogueReports_GetBoostStats(u32 species, u32 tier)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];
    u32 stats;

    if (tier == JADE_ROGUE_TIER_I)
        return (1 << STAT_ATK) | (1 << STAT_DEF) | (1 << STAT_SPEED) | (1 << STAT_SPATK) | (1 << STAT_SPDEF);
    stats = 1 << (info->baseSpAttack > info->baseAttack ? STAT_SPATK : STAT_ATK);
    if (tier <= JADE_ROGUE_TIER_III)
        stats |= 1 << STAT_SPEED;
    if (tier <= JADE_ROGUE_TIER_II)
        stats |= 1 << (info->baseSpDefense > info->baseDefense ? STAT_SPDEF : STAT_DEF);
    return stats;
}

// --- the report call ---------------------------------------------------------------------------------------

static void BufferSlot(u32 slot)
{
    u32 spot, rogue, spawn;

    if (!JadeRogueReports_GetSlot(slot, &spot, &rogue, &spawn))
        return;
    StringCopy(gStringVar1, GetSpeciesName(sJadeRogueSpots[spot].rogues[rogue].species));
    StringCopy(gStringVar2, sJadeRogueSpots[spot].name);
    StringCopy(gStringVar3, sTierNames[sJadeRogueSpots[spot].rogues[rogue].tier]);
}

const u8 *JadeRogueReports_GetStepScript(void)
{
    u32 steps, slot;

    if (!JadeChampion_IsChampion() || FreeSlot() >= JADE_ROGUE_SLOTS)
        return NULL;
    steps = VarGet(VAR_JADE_ROGUE_STEPS);
    if (steps == 0)
    {
        VarSet(VAR_JADE_ROGUE_STEPS, JADE_ROGUE_STEPS_MIN + Random() % (JADE_ROGUE_STEPS_MAX - JADE_ROGUE_STEPS_MIN + 1));
        return NULL;
    }
    VarSet(VAR_JADE_ROGUE_STEPS, --steps);
    if (steps != 0)
        return NULL;
    // 0 again: the next count is drawn on the next step a slot is free.
    slot = JadeRogueReports_Open(Random32());
    if (slot >= JADE_ROGUE_SLOTS)
        return NULL;
    BufferSlot(slot);
    gSpecialVar_0x8004 = slot;
    return JadeRogueReport_EventScript_ReportCall;
}

// After the call: the spot's quest is taken (again), which shows the NEW QUEST pop-up.
void JadeRogueReports_StartQuest(void)
{
    u32 spot;

    if (JadeRogueReports_GetSlot(gSpecialVar_0x8004, &spot, NULL, NULL))
        JadeQuests_Start(sJadeRogueSpots[spot].quest);
}

// --- on the map --------------------------------------------------------------------------------------------

static u32 CurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

// The open report whose rogue stands on this map, or JADE_ROGUE_SLOTS.
static u32 SlotOnThisMap(void)
{
    u32 i, spot, rogue, spawn;

    for (i = 0; i < JADE_ROGUE_SLOTS; i++)
    {
        if (JadeRogueReports_GetSlot(i, &spot, &rogue, &spawn) && sJadeRogueSpots[spot].spawns[spawn].map == CurrentMap())
            return i;
    }
    return JADE_ROGUE_SLOTS;
}

void JadeRogueReports_OnMapLoad(void)
{
    u32 i, slot = SlotOnThisMap(), spot, rogue, spawn;
    struct ObjectEventTemplate *template = NULL;

    for (i = 0; i < gMapHeader.events->objectEventCount && i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
    {
        if (gSaveBlock1Ptr->objectEventTemplates[i].script == JadeRogueReport_EventScript_Rogue)
        {
            template = &gSaveBlock1Ptr->objectEventTemplates[i];
            break;
        }
    }
    if (template == NULL)
        return;
    if (slot >= JADE_ROGUE_SLOTS)
    {
        FlagSet(FLAG_JADE_ROGUE_HIDE);
        return;
    }
    JadeRogueReports_GetSlot(slot, &spot, &rogue, &spawn);
    template->graphicsId = OBJ_EVENT_MON + sJadeRogueSpots[spot].rogues[rogue].species;
    template->x = sJadeRogueSpots[spot].spawns[spawn].x;
    template->y = sJadeRogueSpots[spot].spawns[spawn].y;
    template->elevation = sJadeRogueSpots[spot].spawns[spawn].elevation;
    FlagClear(FLAG_JADE_ROGUE_HIDE);
}

// Talking to the rogue: VAR_RESULT FALSE if no report is open here (stale object); else VAR_0x8005 its species and
// STR_VAR_1 its name.
void JadeRogueReports_FindHere(void)
{
    u32 slot = SlotOnThisMap(), spot, rogue;

    gSpecialVar_Result = FALSE;
    if (slot >= JADE_ROGUE_SLOTS)
        return;
    JadeRogueReports_GetSlot(slot, &spot, &rogue, NULL);
    sActiveSlot = slot;
    gSpecialVar_0x8005 = sJadeRogueSpots[spot].rogues[rogue].species;
    BufferSlot(slot);
    gSpecialVar_Result = TRUE;
}

void JadeRogueReports_SetupBattle(void)
{
    u32 spot, rogue, stats, stat, species, tier;

    if (!JadeRogueReports_GetSlot(sActiveSlot, &spot, &rogue, NULL))
        return;
    species = sJadeRogueSpots[spot].rogues[rogue].species;
    tier = sJadeRogueSpots[spot].rogues[rogue].tier;
    CreateScriptedWildMon(species, JadeRogueReports_GetLevel(tier, GetCurrentDifficultyLevel()), ITEM_NONE);
    stats = JadeRogueReports_GetBoostStats(species, tier);
    gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats = 0;
    for (stat = STAT_ATK; stat <= STAT_SPDEF; stat++)
    {
        if (stats & (1 << stat))
        {
            gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats |= 1 << stat;
            gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].statChanges[stat] = 1;
        }
    }
}

// --- rewards -----------------------------------------------------------------------------------------------

static void AddReward(u32 item, u32 qty)
{
    if (sNumRewards < MAX_REWARDS && item != ITEM_NONE && qty != 0)
    {
        sRewards[sNumRewards].item = item;
        sRewards[sNumRewards].qty = qty;
        sNumRewards++;
    }
}

static void AddPoolItem(const struct JadeRogueReward *pool, u32 count)
{
    const struct JadeRogueReward *pick = &pool[Random() % count];

    AddReward(pick->item, pick->qty);
}

void JadeRogueReports_RollRewards(void)
{
    u32 spot, rogue, tier, difficulty = GetCurrentDifficultyLevel(), mint;

    sNumRewards = 0;
    sNextReward = 0;
    if (!JadeRogueReports_GetSlot(sActiveSlot, &spot, &rogue, NULL))
        return;
    tier = sJadeRogueSpots[spot].rogues[rogue].tier;
    AddReward(JadeRogueReports_GetCandyItem(tier), JadeRogueReports_GetCandyCount(tier, difficulty));
    switch (tier)
    {
    case JADE_ROGUE_TIER_I:
        AddPoolItem(sPoolTop, ARRAY_COUNT(sPoolTop));
        mint = Random() % NUM_MINTS;
        AddReward(ITEM_LONELY_MINT + mint, 1);
        AddReward(ITEM_LONELY_MINT + (mint + 1 + Random() % (NUM_MINTS - 1)) % NUM_MINTS, 1); // a different one
        break;
    case JADE_ROGUE_TIER_II:
        AddPoolItem(sPoolHigh, ARRAY_COUNT(sPoolHigh));
        AddReward(ITEM_LONELY_MINT + Random() % NUM_MINTS, 1);
        break;
    case JADE_ROGUE_TIER_III:
        AddPoolItem(sPoolMid, ARRAY_COUNT(sPoolMid));
        if (Random() % 4 == 0)
            AddReward(ITEM_LONELY_MINT + Random() % NUM_MINTS, 1);
        break;
    default:
        AddPoolItem(sPoolCommon, ARRAY_COUNT(sPoolCommon));
        break;
    }
}

// VAR_RESULT TRUE with VAR_0x8000 item and VAR_0x8001 quantity, or FALSE when every reward has been given.
void JadeRogueReports_NextReward(void)
{
    gSpecialVar_Result = FALSE;
    if (sNextReward >= sNumRewards)
        return;
    gSpecialVar_0x8000 = sRewards[sNextReward].item;
    gSpecialVar_0x8001 = sRewards[sNextReward].qty;
    sNextReward++;
    gSpecialVar_Result = TRUE;
}

// Before Birch's reward call (the item messages used the string vars): STR_VAR_1 the species, STR_VAR_2 the money.
void JadeRogueReports_BufferMoney(void)
{
    u32 spot, rogue;

    if (!JadeRogueReports_GetSlot(sActiveSlot, &spot, &rogue, NULL))
        return;
    BufferSlot(sActiveSlot);
    ConvertIntToDecimalStringN(gStringVar2, JadeRogueReports_GetMoney(sJadeRogueSpots[spot].rogues[rogue].tier, GetCurrentDifficultyLevel()),
                               STR_CONV_MODE_LEFT_ALIGN, 6);
}

// After it: the money is paid, the spot's quest is done and the slot is free for the next report.
void JadeRogueReports_PayAndClose(void)
{
    u32 spot, rogue;

    if (!JadeRogueReports_GetSlot(sActiveSlot, &spot, &rogue, NULL))
        return;
    AddMoney(&gSaveBlock1Ptr->money, JadeRogueReports_GetMoney(sJadeRogueSpots[spot].rogues[rogue].tier, GetCurrentDifficultyLevel()));
    JadeRogueReports_ClearSlot(sActiveSlot);
    JadeQuests_Complete(sJadeRogueSpots[spot].quest);
}

// --- the quest log -----------------------------------------------------------------------------------------

static const u8 sText_StopRogue[] = _("Stop the Rogue ");
static const u8 sText_TierOpen[] = _(" (tier ");
static const u8 sText_TierClose[] = _(")");

const u8 *JadeRogueReports_GetObjective(u32 quest)
{
    u32 i, spot, rogue;
    u8 *end;

    for (i = 0; i < JADE_ROGUE_SLOTS; i++)
    {
        if (!JadeRogueReports_GetSlot(i, &spot, &rogue, NULL) || sJadeRogueSpots[spot].quest != quest)
            continue;
        end = StringCopy(sObjective[i], sText_StopRogue);
        end = StringCopy(end, GetSpeciesName(sJadeRogueSpots[spot].rogues[rogue].species));
        end = StringCopy(end, sText_TierOpen);
        end = StringCopy(end, sTierNames[sJadeRogueSpots[spot].rogues[rogue].tier]);
        StringCopy(end, sText_TierClose);
        return sObjective[i];
    }
    return NULL;
}

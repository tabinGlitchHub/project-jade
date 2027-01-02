#include "global.h"
#include "battle.h"
#include "difficulty.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_player_avatar.h"
#include "item.h"
#include "jade_absol_storm.h"
#include "jade_champion.h"
#include "jade_givers.h"
#include "jade_plan2.h"
#include "jade_quests.h"
#include "jade_rogue_reports.h"
#include "money.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/jade_quests.h"
#include "constants/maps.h"
#include "constants/map_event_ids.h"
#include "constants/vars.h"
#include "constants/heal_locations.h"
#include "constants/species.h"

// Project Jade (G19-l, flow 85): rogue reports that repeat. See include/jade_rogue_reports.h.

extern const u8 JadeRogueReport_EventScript_ReportCall[];
extern const u8 JadeRogueReport_EventScript_Rogue[];
extern const u8 JadeRogueStory_EventScript_VigorothCall[];
extern const u8 JadeRogueStory_EventScript_VigorothThanksCall[];
extern const u8 JadeRogueStory_EventScript_WoodsCrash[];
extern const u8 JadeRogueStory_EventScript_Uproar[];
extern const u8 JadeRogueStory_EventScript_Rampage[];
extern const u8 JadeRogueStory_EventScript_ShiftryCall[];
extern const u8 JadeRogueStory_EventScript_Sentries[];
extern const u8 JadeRogueStory_EventScript_NuzleafAmbush[];
extern const u8 JadeRogueStory_EventScript_ShiftryApproach[];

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
static EWRAM_DATA u8 sWoodsSteps = 0;
EWRAM_DATA u8 gJadeRogueApproach[40] = {0};

static u32 CurrentMap(void);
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

// Before the title (QUEST_DRAFTS.md §3, G19-f): Birch's one Rogue report, The Sleepless Woods, 500 steps after the 4th
// badge if the 5th isn't won yet; the crashes heard in Petalburg Woods while it runs; and Birch's call 50 steps after
// it. VAR_JADE_ROGUE_STEPS counts these steps too: the champion's reports don't use it before the title.
static const u8 *GetStoryStepScript(void)
{
    u32 steps = VarGet(VAR_JADE_ROGUE_STEPS);

    if (steps & JADE_ROGUE_STEPS_THANKS)
    {
        steps &= ~JADE_ROGUE_STEPS_THANKS;
        if (steps > 1)
        {
            VarSet(VAR_JADE_ROGUE_STEPS, JADE_ROGUE_STEPS_THANKS | (steps - 1));
            return NULL;
        }
        VarSet(VAR_JADE_ROGUE_STEPS, 0);
        return JadeRogueStory_EventScript_VigorothThanksCall;
    }
    if (!FlagGet(FLAG_BADGE04_GET) || FlagGet(FLAG_BADGE05_GET) || JadeQuests_GetStatus(QUEST_ROGUE_VIGOROTH) != JQS_NONE)
        return NULL;
    if (steps == 0)
    {
        VarSet(VAR_JADE_ROGUE_STEPS, JADE_ROGUE_VIGOROTH_CALL_STEPS);
        return NULL;
    }
    VarSet(VAR_JADE_ROGUE_STEPS, --steps);
    if (steps != 0)
        return NULL;
    // On Route 104 already: the call script brings the keeper and her Slakoth out at once.
    gSpecialVar_0x8006 = CurrentMap() == ((MAP_GROUP(MAP_ROUTE104) << 8) | MAP_NUM(MAP_ROUTE104));
    return JadeRogueStory_EventScript_VigorothCall;
}

// Petalburg Woods while the Sleepless Woods runs (any time, also after the title if the player put it off): the
// crashes, "Uproar" on turning into the north-east (rows 9-13 from x 37), and "Rampage" on the lower half of the
// north-east strip, a dead end above a one-way ledge, off every path between the doors. Positions are map tiles
// (data/maps/PetalburgWoods); the strip is only entered from the north.
static const u8 *GetWoodsScript(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    u32 stage;

    if (CurrentMap() != ((MAP_GROUP(MAP_PETALBURG_WOODS) << 8) | MAP_NUM(MAP_PETALBURG_WOODS))
     || JadeQuests_GetStatus(QUEST_ROGUE_VIGOROTH) != JQS_ACTIVE)
        return NULL;
    stage = JadeQuests_GetStage(QUEST_ROGUE_VIGOROTH);
    if (stage >= JADE_ROGUE_VIGOROTH_STAGE_TELL)
        return NULL;
    if (stage >= 1 && x >= 41 && y >= 14 && y <= 19)
        return JadeRogueStory_EventScript_Rampage;
    if (stage == 1 && x >= 37 && y >= 9 && y <= 13)
        return JadeRogueStory_EventScript_Uproar;
    if (++sWoodsSteps >= JADE_ROGUE_WOODS_CRASH_STEPS)
    {
        sWoodsSteps = 0;
        return JadeRogueStory_EventScript_WoodsCrash;
    }
    return NULL;
}

// The Thousand-Year Tree (QUEST_DRAFTS.md §2, G19-b). On Route 120 the forest's edge east of the south-west meadow
// (x 9-13, y 75-80, the path past the pond) starts the sentries at stage 0 or 1. Inside the great tree
// (MAP_ROUTE120_GREAT_TREE, the gang at y 3, the Shiftry's perch at 5,1) two tiles from the gang starts the Nuzleaf
// fight at stage 3, and a step from the Shiftry's row the Shiftry at stage 4.
static const u8 *GetTreeScript(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    u32 stage, map = CurrentMap();

    if (JadeQuests_GetStatus(QUEST_ROGUE_SHIFTRY) != JQS_ACTIVE)
        return NULL;
    stage = JadeQuests_GetStage(QUEST_ROGUE_SHIFTRY);
    if (map == ((MAP_GROUP(MAP_ROUTE120) << 8) | MAP_NUM(MAP_ROUTE120)))
    {
        if (stage <= 1 && x >= 9 && x <= 13 && y >= 75 && y <= 80)
            return JadeRogueStory_EventScript_Sentries;
    }
    else if (map == ((MAP_GROUP(MAP_ROUTE120_GREAT_TREE) << 8) | MAP_NUM(MAP_ROUTE120_GREAT_TREE)))
    {
        if (stage == JADE_ROGUE_SHIFTRY_STAGE_NUZLEAF && y <= 5)
            return JadeRogueStory_EventScript_NuzleafAmbush;
        if (stage == JADE_ROGUE_SHIFTRY_STAGE_SHIFTRY && y <= 4)
            return JadeRogueStory_EventScript_ShiftryApproach;
    }
    return NULL;
}

// special: VAR_0x8004 an object's local id. gJadeRogueApproach becomes the movement that runs it to the tile beside
// the player: along the column first, then the row, then it faces the player (a rogue charging; the clearing is open).
void JadeRogueReports_BuildApproach(void)
{
    u32 objId = GetObjectEventIdByLocalId(gSpecialVar_0x8004), n = 0, i;
    s32 dx, dy, steps;

    if (objId >= OBJECT_EVENTS_COUNT)
    {
        gJadeRogueApproach[0] = MOVEMENT_ACTION_STEP_END;
        return;
    }
    dx = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.x - gObjectEvents[objId].currentCoords.x;
    dy = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y - gObjectEvents[objId].currentCoords.y;
    steps = dy < 0 ? -dy : dy;
    if (dx == 0 && steps > 0)
        steps--;
    for (i = 0; i < (u32)steps && n < ARRAY_COUNT(gJadeRogueApproach) - 2; i++)
        gJadeRogueApproach[n++] = dy < 0 ? MOVEMENT_ACTION_WALK_FAST_UP : MOVEMENT_ACTION_WALK_FAST_DOWN;
    steps = dx < 0 ? -dx : dx;
    if (steps > 0)
        steps--;
    for (i = 0; i < (u32)steps && n < ARRAY_COUNT(gJadeRogueApproach) - 2; i++)
        gJadeRogueApproach[n++] = dx < 0 ? MOVEMENT_ACTION_WALK_FAST_LEFT : MOVEMENT_ACTION_WALK_FAST_RIGHT;
    if (dx != 0)
        gJadeRogueApproach[n++] = dx < 0 ? MOVEMENT_ACTION_FACE_LEFT : MOVEMENT_ACTION_FACE_RIGHT;
    else
        gJadeRogueApproach[n++] = dy < 0 ? MOVEMENT_ACTION_FACE_UP : MOVEMENT_ACTION_FACE_DOWN;
    gJadeRogueApproach[n] = MOVEMENT_ACTION_STEP_END;
}

// special: gJadeRogueApproach walks the player to (VAR_0x8004, VAR_0x8005): along the row first, then the column.
void JadeRogueReports_BuildPlayerPath(void)
{
    s32 dx = (s32)gSpecialVar_0x8004 - gSaveBlock1Ptr->pos.x, dy = (s32)gSpecialVar_0x8005 - gSaveBlock1Ptr->pos.y;
    u32 n = 0;

    for (; dx != 0 && n < ARRAY_COUNT(gJadeRogueApproach) - 1; dx += dx < 0 ? 1 : -1)
        gJadeRogueApproach[n++] = dx < 0 ? MOVEMENT_ACTION_WALK_NORMAL_LEFT : MOVEMENT_ACTION_WALK_NORMAL_RIGHT;
    for (; dy != 0 && n < ARRAY_COUNT(gJadeRogueApproach) - 1; dy += dy < 0 ? 1 : -1)
        gJadeRogueApproach[n++] = dy < 0 ? MOVEMENT_ACTION_WALK_NORMAL_UP : MOVEMENT_ACTION_WALK_NORMAL_DOWN;
    gJadeRogueApproach[n] = MOVEMENT_ACTION_STEP_END;
}

// The player's Zorua or Zoroark (any form) in the party, or PARTY_SIZE.
static u32 FindZoruaSlot(void)
{
    u32 i, species;

    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            continue;
        species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
        if (species == SPECIES_ZORUA || species == SPECIES_ZOROARK
         || species == SPECIES_ZORUA_HISUI || species == SPECIES_ZOROARK_HISUI)
            return i;
    }
    return PARTY_SIZE;
}

// specialvar: TRUE if a Zorua or Zoroark is in the party; then its sprite goes in VAR_OBJ_GFX_ID_0 (for the Route 120
// objects LOCALID_ROUTE120_TREE_ZORUA and LOCALID_GREAT_TREE_ZORUA), its species in VAR_0x8005 and its nickname in STR_VAR_1.
bool8 JadeRogueReports_FindZorua(void)
{
    u32 slot = FindZoruaSlot(), species;

    if (slot >= PARTY_SIZE)
        return FALSE;
    species = GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES);
    VarSet(VAR_OBJ_GFX_ID_0, species + OBJ_EVENT_MON);
    gSpecialVar_0x8005 = species;
    GetMonData(&gPlayerParty[slot], MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    return TRUE;
}

// While Joy is away (before the last stage), Fortree's Chansey heals at the counter.
bool8 JadeRogueReports_ChanseyAtCounter(void)
{
    return JadeQuests_GetStatus(QUEST_ROGUE_SHIFTRY) == JQS_ACTIVE
        && JadeQuests_GetStage(QUEST_ROGUE_SHIFTRY) < JADE_ROGUE_SHIFTRY_STAGE_BACK;
}

// specialvar: in Fortree's Pokémon Center with the Chansey at the counter (its talk and the white-out heal).
bool8 JadeRogueReports_IsChanseyNurse(void)
{
    return CurrentMap() == ((MAP_GROUP(MAP_FORTREE_CITY_POKEMON_CENTER_1F) << 8) | MAP_NUM(MAP_FORTREE_CITY_POKEMON_CENTER_1F))
        && JadeRogueReports_ChanseyAtCounter();
}

// src/heal_location.c: who heals the party after a white-out at this Pokémon Center.
u32 JadeRogueReports_WhiteoutHealer(u32 healLocationId, u32 healNpcLocalId)
{
    if (healLocationId == HEAL_LOCATION_FORTREE_CITY && healNpcLocalId != LOCALID_NONE && JadeRogueReports_ChanseyAtCounter())
        return LOCALID_FORTREE_CHANSEY;
    return healNpcLocalId;
}

static u32 OpenReports(void)
{
    u32 i, count = 0;

    for (i = 0; i < JADE_ROGUE_SLOTS; i++)
    {
        if (JadeRogueReports_GetSlot(i, NULL, NULL, NULL))
            count++;
    }
    return count;
}

// After the Sleepless Woods: Birch calls once the player has walked 50 more steps.
void JadeRogueReports_QueueThanksCall(void)
{
    VarSet(VAR_JADE_ROGUE_STEPS, JADE_ROGUE_STEPS_THANKS | JADE_ROGUE_THANKS_STEPS);
}

const u8 *JadeRogueReports_GetStepScript(void)
{
    u32 steps, slot;
    u32 tree, limit = JADE_ROGUE_SLOTS;
    const u8 *script = GetWoodsScript();

    if (script == NULL)
        script = GetTreeScript();
    if (script == NULL)
        script = JadeAbsolStorm_GetStepScript(); // The Bad Omen (G19-e), any time
    if (script == NULL)
        script = JadeGivers_GetStepScript(); // the quest givers' scenes (G25-d/e), any time
    if (script == NULL)
        script = JadePlan2_GetStepScript(); // Quest plan 2's scenes and calls (G19-w), any time
    if (script != NULL)
        return script;
    if (!JadeChampion_IsChampion())
        return GetStoryStepScript();
    if (VarGet(VAR_JADE_ROGUE_STEPS) & JADE_ROGUE_STEPS_THANKS)
        VarSet(VAR_JADE_ROGUE_STEPS, 0); // a thank-you call the player outran: the champion's count starts afresh
    tree = JadeQuests_GetStatus(QUEST_ROGUE_SHIFTRY);
    if (tree == JQS_ACTIVE)
        limit--; // the Thousand-Year Tree takes one of the two report places
    if (OpenReports() >= limit)
        return NULL;
    steps = VarGet(VAR_JADE_ROGUE_STEPS);
    if (tree == JQS_NONE)
    {
        // The champion's first report is always the Thousand-Year Tree. Not inside Fortree's Pokémon Center, where
        // Joy would vanish from the counter in front of the player.
        if (CurrentMap() == ((MAP_GROUP(MAP_FORTREE_CITY_POKEMON_CENTER_1F) << 8) | MAP_NUM(MAP_FORTREE_CITY_POKEMON_CENTER_1F)))
            return NULL;
        if (steps == 0)
        {
            VarSet(VAR_JADE_ROGUE_STEPS, JADE_ROGUE_SHIFTRY_CALL_STEPS);
            return NULL;
        }
        VarSet(VAR_JADE_ROGUE_STEPS, --steps);
        return steps == 0 ? JadeRogueStory_EventScript_ShiftryCall : NULL;
    }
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

STATIC_ASSERT(JADE_ROGUE_BOOST_ATK == (1 << STAT_ATK) && JADE_ROGUE_BOOST_SPEED == (1 << STAT_SPEED)
           && JADE_ROGUE_BOOST_SPDEF == (1 << STAT_SPDEF), JadeRogueBoostBitsAreStats);

static void QueueBoosts(u32 stats)
{
    u32 stat;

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

// The placed statics' totem aura (placements.json "aura"; unused since the user's 2027-01-02 rule, G3-r: only rogues, Riki's
// Ditto and Theta-Deoxys have an aura. The Woodcutter's Hollow's Kleavor had one). VAR_0x8004 holds
// 1 << STAT_x for each stat raised by one stage at the battle's start, as the rogues' boosts.
void JadeStatics_QueueAura(void)
{
    QueueBoosts(gSpecialVar_0x8004);
}

void JadeRogueReports_SetupBattle(void)
{
    u32 spot, rogue, species, tier;

    if (!JadeRogueReports_GetSlot(sActiveSlot, &spot, &rogue, NULL))
        return;
    species = sJadeRogueSpots[spot].rogues[rogue].species;
    tier = sJadeRogueSpots[spot].rogues[rogue].tier;
    CreateScriptedWildMon(species, JadeRogueReports_GetLevel(tier, GetCurrentDifficultyLevel()), ITEM_NONE);
    QueueBoosts(JadeRogueReports_GetBoostStats(species, tier));
}

// A story rogue (QUEST_DRAFTS.md §2, §3): the script made it with setwildbattle and createmon at its level on Normal.
// Here its level moves with the game difficulty (G19-d) and VAR_0x8004 (1 << STAT_x each) says which stats its aura
// raises by one. Then special BattleSetup_StartJadeRogueBattle.
void JadeRogueReports_SetupStoryRogue(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 species = GetMonData(mon, MON_DATA_SPECIES);
    s32 level = (s32)GetMonData(mon, MON_DATA_LEVEL) + DifficultyLevelShift(GetCurrentDifficultyLevel());

    if (level < 1)
        level = 1;
    if (level > MAX_LEVEL)
        level = MAX_LEVEL;
    SetMonData(mon, MON_DATA_EXP, &gExperienceTables[gSpeciesInfo[species].growthRate][level]);
    CalculateMonStats(mon);
    QueueBoosts(gSpecialVar_0x8004);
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

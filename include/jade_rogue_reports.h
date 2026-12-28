#ifndef GUARD_JADE_ROGUE_REPORTS_H
#define GUARD_JADE_ROGUE_REPORTS_H

#include "constants/jade_rogue_reports.h"

// Project Jade (G19-l, flow 85): rogue reports that repeat. While the player holds the champion title, Prof. Birch
// calls (anywhere, G19-h) about a rogue at one of the 9 spots, 500 to 1,000 steps after a report slot frees (at most
// 2 open, never 2 at one spot). The rogue stands on one of its spot's spawn tiles: a wild battle with the totem aura
// and boosts by tier, MUS_C_VS_LEGEND_BEAST. Defeated or caught: Exp. Candies, an item and mints drop on the spot,
// then Birch's call sends money; candies and money scale with the game difficulty. Each spot has a repeatable
// Main quest (QUEST_ROGUE_*) whose objective names the current rogue.

struct JadeRogue
{
    u16 species;
    u8 tier;
};

struct JadeRogueSpawn
{
    u16 map; // MAP_*
    u8 x, y, elevation;
};

struct JadeRogueSpot
{
    const u8 *name;
    u16 quest;
    u8 numSpawns;
    struct JadeRogueSpawn spawns[JADE_ROGUE_MAX_SPAWNS];
    struct JadeRogue rogues[JADE_ROGUE_PER_SPOT];
};

const struct JadeRogueSpot *JadeRogueReports_GetSpot(u32 spot);

// An open report: spot, rogue index and spawn index; FALSE if the slot is empty.
bool32 JadeRogueReports_GetSlot(u32 slot, u32 *spot, u32 *rogue, u32 *spawn);
void JadeRogueReports_OpenSlot(u32 slot, u32 spot, u32 rogue, u32 spawn);
void JadeRogueReports_ClearSlot(u32 slot);
bool32 JadeRogueReports_IsSpotOpen(u32 spot);
// Opens a new report in a free slot from a random number; returns the slot, or JADE_ROGUE_SLOTS if none is free.
u32 JadeRogueReports_Open(u32 rand);

// Rules (tests read them too)
u32 JadeRogueReports_GetLevel(u32 tier, u32 difficulty);
u32 JadeRogueReports_GetCandyItem(u32 tier);
u32 JadeRogueReports_GetCandyCount(u32 tier, u32 difficulty);
u32 JadeRogueReports_GetMoney(u32 tier, u32 difficulty);
u32 JadeRogueReports_GetBoostStats(u32 species, u32 tier); // bit (1 << STAT_*) per stat raised one stage

// TRUE from a rogue report's battle start to its end: the battle calls the foe "the Rogue X" (src/battle_message.c).
extern bool8 gJadeRogueBattle;

// Hooks
const u8 *JadeRogueReports_GetStepScript(void); // src/field_control_avatar.c
void JadeRogueReports_OnMapLoad(void);
void JadeRogueReports_SetupStoryRogue(void);    // special: a story rogue made by setwildbattle + createmon
void JadeRogueReports_QueueThanksCall(void);
void JadeRogueReports_BuildApproach(void);      // special: gJadeRogueApproach runs object VAR_0x8004 up to the player
extern u8 gJadeRogueApproach[40];
void JadeRogueReports_BuildPlayerPath(void);
bool8 JadeRogueReports_FindZorua(void);
bool8 JadeRogueReports_ChanseyAtCounter(void);
bool8 JadeRogueReports_IsChanseyNurse(void);
u32 JadeRogueReports_WhiteoutHealer(u32 healLocationId, u32 healNpcLocalId);    // special: Birch's call 50 steps after the Sleepless Woods          // src/overworld.c, after the map's object templates are loaded
const u8 *JadeRogueReports_GetObjective(u32 quest); // the quest log: "Stop the Rogue Tyranitar (tier I)"

#endif // GUARD_JADE_ROGUE_REPORTS_H

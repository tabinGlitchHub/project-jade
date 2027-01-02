#ifndef GUARD_JADE_QUESTS_H
#define GUARD_JADE_QUESTS_H

#include "constants/jade_quests.h"

// Project Jade (G19-a, flow 85): the quest engine. Quests are written on the page `jade.py quests`
// (jade/input/quests.json) and turned into src/data/jade_quests.h by `jade.py quests apply`.
//
// Each quest has stages; a stage is done when its success conditions hold (flags, vars, items, the champion
// title...), checked by JadeQuests_Update a few times a second in the field, or when a script says so
// (quest_advance). Vanilla chores only watch the flags vanilla scripts already set.
//
// Taking a quest ("acquiring" it, G19-g): quests without a giver are taken as soon as their unlock conditions hold;
// quests with an NPC giver when a talk with that NPC ends while they are unlocked, and only if a task is left open
// (a talk that also finishes the job is never logged: JQS_DONE_UNLOGGED); quests whose giver has no map object only
// by their script (quest_start). The log is on the PokéNav (QUESTS); pop-ups announce new quests, stages and
// completions once the player has it.

#define JADE_QUEST_SAVE_VERSION  1 // JADE_QUEST_CAPACITY and JADE_QUEST_TIMERS: global.h

enum JadeQuestStatus
{
    JQS_NONE,          // not taken
    JQS_ACTIVE,
    JQS_DONE,
    JQS_FAILED,
    JQS_DONE_UNLOGGED, // finished in the talk that would have started it: never in the log
    JQS_PAUSED,
};

enum JadeQuestCategory
{
    JADE_QUEST_MAIN,
    JADE_QUEST_SIDE,
    JADE_QUEST_REQUEST,
    JADE_QUEST_CATEGORY_COUNT,
};

enum JadeQuestGiver
{
    JADE_GIVER_NONE,   // taken when unlocked
    JADE_GIVER_NPC,    // taken when a talk with giverMap/giverLocalId ends while unlocked
    JADE_GIVER_SCRIPT, // taken by quest_start only
};

enum JadeQuestRepeat
{
    JADE_REPEAT_NONE,
    JADE_REPEAT_AFTER_DONE,
    JADE_REPEAT_DAILY,
    JADE_REPEAT_WEEKLY,
};

enum JadeQuestOnFail
{
    JADE_ONFAIL_RESTART_STAGE,
    JADE_ONFAIL_RESTART_QUEST,
    JADE_ONFAIL_END,
};

enum JadeQuestCondType
{
    JQC_NEVER,        // only a script finishes it
    JQC_FLAG,         // a: flag, b: 1 set / 0 clear
    JQC_VAR,          // a: var, op, b: value
    JQC_BADGES,       // b: at least this many badges
    JQC_CHAMPION,     // b: 0 ever been champion, 1 holds the title now, 2 never been champion
    JQC_QUEST,        // a: quest, op: 0 not started 1 active 2 done 3 failed 4 paused, b: active at stage >= b
    JQC_HAS_ITEM,     // a: item, b: quantity; op 1: one owned anywhere (bag, PC, held by a Pokémon; G19-j)
    JQC_HAS_MON,      // a: species, op: 0 in the party, 1 party or PC, 2 the lead
    JQC_PARTY_SIZE,   // b: at least
    JQC_MONEY,        // b: at least
    JQC_ON_MAP,       // a: MAP_*
    JQC_TIME_OF_DAY,  // a: TIME_*
    JQC_STEPS,        // op, b: steps since the stage started
    JQC_DIFFICULTY,   // a: JADE_TIER_*
    JQC_NUZLOCKE,     // b: 1 on / 0 off
    JQC_TRAINER,      // a: trainer beaten
    JQC_DEX_CAUGHT,   // a: species registered as caught
    JQC_CHECK,        // a: JQCHECK_*
};

enum JadeQuestCheck
{
    JQCHECK_HOENN_DEX,
    JQCHECK_LOTAD_RECORD,
    JQCHECK_SEEDOT_RECORD,
    JQCHECK_FAVOR_LADY,
    JQCHECK_THREE_REGIS, // Regirock, Regice and Registeel caught (Pokédex), for Atlas' Lair (G19-k)
    JQCHECK_FORGOTTEN_REGIS, // the storm cave's hunt is over: Regieleki and Regidrago both done (G19-k §7b)
    JQCHECK_THREE_BIRDS,     // the soaring Articuno, Zapdos and Moltres all done for good (G19-k §7c; Galarian forms don't count)
    JQCHECK_THREE_BEASTS,    // Entei, Raikou and Suicune caught (Pokédex), for The Rainbow Wing (G19-t)
    JQCHECK_HO_OH,           // the soaring Ho-Oh over Mt. Pyre done for good (G13-m)
    JQCHECK_FIELD_NOTES_1,   // Field notes: seen 6 of the species of Routes 101-103 (G19-w, src/jade_plan2.c)
    JQCHECK_FIELD_NOTES_2,   // Field notes II: 4 of the desert and the ash grass
    JQCHECK_FIELD_NOTES_3,   // Field notes III: 5 of the Safari Zone
};

enum JadeQuestOp
{
    JQOP_EQ,
    JQOP_GE,
    JQOP_LE,
    JQOP_NE,
};

struct JadeQuestCond
{
    u8 type;
    u8 op;
    u16 a;
    u32 b;
};

struct JadeQuestCondBlock
{
    const struct JadeQuestCond *conds;
    u8 count;
    bool8 any; // any of them instead of all; an empty block never holds (an empty unlock always does)
};

struct JadeQuestStage
{
    const u8 *objective;
    struct JadeQuestCondBlock success;
    struct JadeQuestCondBlock fail;
    mapsec_u8_t mapSec; // the stage's place on the region map (the quest page's map pointer), MAPSEC_NONE: none (G19-p)
};

struct JadeQuestReward
{
    u16 item;
    u16 qty;
};

struct JadeQuestInfo
{
    const u8 *title;
    const u8 *summary;
    const u8 *description;
    const u8 *rewardNote;
    const struct JadeQuestStage *stages;
    const struct JadeQuestReward *rewardItems;
    const u16 *rewardMons;
    struct JadeQuestCondBlock unlock;
    struct JadeQuestCondBlock pause;
    u32 rewardMoney;
    u16 giverMap;
    u8 giverLocalId;
    u8 numStages;
    u8 numRewardItems;
    u8 numRewardMons;
    u8 category:2;
    u8 giver:2;
    u8 repeat:2;
    u8 onFail:2;
    u8 failable:1;
    u8 redo:1;
    u8 padding:6;
    u8 cooldownDays;
};

// struct JadeQuestSave (SaveBlock1 jadeQuests) is in global.h.

const struct JadeQuestInfo *JadeQuests_GetInfo(u32 quest);
enum JadeQuestStatus JadeQuests_GetStatus(u32 quest);
u32 JadeQuests_GetStage(u32 quest);
bool32 JadeQuests_IsInLog(u32 quest);
bool32 JadeQuests_IsUnseen(u32 quest);
void JadeQuests_MarkSeen(u32 quest);
bool32 JadeQuests_HasLog(void);
bool32 JadeQuests_IsStageDone(u32 quest, u32 stage);
// The bubbles over quest givers (user 2026-12-31, src/jade_npc_markers.c): TRUE while the quest could be taken now
// (not taken, or failed and redoable, and its unlock conditions hold); and whether that person gives such a quest.
bool32 JadeQuests_IsOffered(u32 quest);
bool32 JadeQuests_HasNpcGiverOn(u16 map);
bool32 JadeQuests_IsOfferedByNpc(u16 map, u8 localId);

// Changes, also used by the script commands. They announce themselves with a pop-up.
bool32 JadeQuests_Start(u32 quest);
void JadeQuests_Advance(u32 quest);           // the current stage is done
void JadeQuests_SetStage(u32 quest, u32 stage);
void JadeQuests_Complete(u32 quest);
void JadeQuests_Fail(u32 quest);
void JadeQuests_ForceStageDone(u32 quest, u32 stage); // advances only if the quest is at that stage

// The current objective: the tracked quest, else the newest active Main quest. JADE_QUEST_COUNT if none.
u32 JadeQuests_GetTracked(void);
void JadeQuests_SetTracked(u32 quest);
const u8 *JadeQuests_GetObjective(u32 quest);
mapsec_u8_t JadeQuests_GetTrackedMapSec(void); // the tracked quest's current place for the region maps (G19-p)
const u8 *JadeQuests_GetStageObjective(u32 quest, u32 stage);

// Hooks
void JadeQuests_OnNewGame(void);
bool32 JadeQuests_PlayerOwnsItem(u32 item);
void JadeQuests_ForgetBoxes(void); // the party's or the PC's Pokémon may have changed: SetMainCallback2 (every new screen), the end of a script
void JadeQuests_OnTalk(u32 localId);   // a talk with an object starts (src/field_control_avatar.c)
void JadeQuests_OnScriptEnd(void);     // the global script ended (src/script.c)
void JadeQuests_OnStep(void);
void JadeQuests_FieldUpdate(void);     // every frame the player has control (src/overworld.c)
void JadeQuests_Update(bool32 silent); // checks every quest; also called by the tests
void JadeQuests_HidePopup(void);       // the player lost control

// The log is a PokéNav page: src/pokenav_quests.c

#endif // GUARD_JADE_QUESTS_H

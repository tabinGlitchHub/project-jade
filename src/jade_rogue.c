#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "data.h"
#include "difficulty.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "fieldmap.h"
#include "follower_helper.h"
#include "jade_rogue.h"
#include "jade_theta.h"
#include "load_save.h"
#include "palette.h"
#include "pokemon.h"
#include "script.h"
#include "string_util.h"
#include "task.h"
#include "constants/battle.h"
#include "constants/field_effects.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/rgb.h"

// Project Jade, goal 10 (G10-a): the rogue Zorua side story. The scenes are in data/scripts/jade_rogue.inc;
// this is the engine side: the hidden TM pocket and the chase battle rules.

bool32 JadeRogue_IsTmCaseStolen(void)
{
    u32 stage = VarGet(VAR_JADE_ROGUE_ZORUA);

    return stage >= JADE_ROGUE_STOLEN && stage <= JADE_ROGUE_WOODS;
}

bool32 JadeRogue_IsChaseBattle(void)
{
    return FlagGet(FLAG_JADE_CHASE_BATTLE)
        && !HasAnyBattleFlags(BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER
                            | BATTLE_TYPE_SAFARI);
}

// The Theta-Deoxys battle (G10-k, T7) has an HP floor too: 1%, and no fleeing.
static bool32 IsChaseTarget(u32 battler)
{
    return (JadeRogue_IsChaseBattle() || JadeTheta_IsDeoxysBattle()) && !IsOnPlayerSide(battler);
}

// A tenth of the max HP, rounded up, and at least 1 (the Theta-Deoxys battle: a hundredth).
u32 JadeRogue_GetHpFloor(u32 battler)
{
    if (JadeTheta_IsDeoxysBattle())
        return JadeTheta_DeoxysHpFloor(gBattleMons[battler].maxHP);
    u32 floor = (gBattleMons[battler].maxHP + 9) / 10;

    return floor != 0 ? floor : 1;
}

// Damage to the chased Pokémon stops at its HP floor. Called wherever HP is taken (move damage, and every
// passive HP update), before the health bar shows it.
s32 JadeRogue_ClampDamage(u32 battler, s32 damage)
{
    s32 hp, floor;

    if (damage <= 0 || !IsChaseTarget(battler))
        return damage;
    hp = gBattleMons[battler].hp;
    floor = JadeRogue_GetHpFloor(battler);
    if (hp <= floor)
        return 0;
    if (hp - damage < floor)
        return hp - floor;
    return damage;
}

// After an action and at the end of the turn: a chased Pokémon down to its floor flees, as a wild Pokémon
// that runs (B_OUTCOME_MON_FLED, "The wild X fled!").
EWRAM_DATA static u16 sCatchHeldItem = ITEM_NONE;

void JadeRogue_SetCatchHeldItem(void)
{
    sCatchHeldItem = gSpecialVar_0x8004;
}

void JadeRogue_ClearCatchHeldItem(void)
{
    sCatchHeldItem = ITEM_NONE;
}

// From the catch, before the Pokémon goes to the party or the PC.
void JadeRogue_ApplyCatchHeldItem(struct Pokemon *mon)
{
    u16 item = sCatchHeldItem;

    sCatchHeldItem = ITEM_NONE;
    if (item != ITEM_NONE && GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_NONE)
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
}

bool32 JadeRogue_TryChaseFlee(void)
{
    if (gBattleOutcome != 0 || !JadeRogue_IsChaseBattle())
        return FALSE;
    for (u32 battler = 0; battler < gBattlersCount; battler++)
    {
        if (IsOnPlayerSide(battler) || !IsBattlerAlive(battler))
            continue;
        if (gBattleMons[battler].hp <= JadeRogue_GetHpFloor(battler))
        {
            gBattlerAttacker = battler;
            gBattleOutcome = B_OUTCOME_MON_FLED;
            return TRUE;
        }
    }
    return FALSE;
}

// Project Jade (G10-f): a scene only emotes over the follower when there is one to see; applymovement on a
// missing follower would wait forever.
void JadeRogue_IsFollowerShown(void)
{
    struct ObjectEvent *follower = GetFollowerObject();
    gSpecialVar_Result = follower != NULL && !follower->invisible;
}

STATIC_ASSERT(JADE_EMOTE_PENSIVE == FOLLOWER_EMOTION_PENSIVE, JadeEmotePensive);
STATIC_ASSERT(JADE_EMOTE_LOVE == FOLLOWER_EMOTION_LOVE, JadeEmoteLove);
STATIC_ASSERT(JADE_EMOTE_MUSIC == FOLLOWER_EMOTION_MUSIC, JadeEmoteMusic);

// G10-g: one of the followers' emotes (VAR_0x8005, a JADE_EMOTE_*) over the current map's object VAR_0x8004 (a local
// id); a script waits for it with `waitfieldeffect FLDEFF_EMOTE`. Movement scripts only have "!", "?", "!!", "X"
// and the heart.
void JadeRogue_ObjectEmote(void)
{
    u32 objectEventId = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    if (objectEventId >= OBJECT_EVENTS_COUNT)
        return;
    ObjectEventGetLocalIdAndMap(&gObjectEvents[objectEventId], &gFieldEffectArguments[0], &gFieldEffectArguments[1], &gFieldEffectArguments[2]);
    gFieldEffectArguments[7] = gSpecialVar_0x8005 % FOLLOWER_EMOTION_LENGTH;
    FieldEffectStart(FLDEFF_EMOTE);
}

// G10-i: the real Rayquaza's power flowing into Zorua. The palette of the current map's object VAR_0x8004 (its own
// palette: OBJ_EVENT_GFX_JADE_RAYQUAZA_WILL) blends toward green and back, JADE_GREEN_PULSES times, peaking at
// JADE_GREEN_PEAK/16 (the user's pick from jade/art/drafts/rayquaza_will/will_mock.png: 70%). A `waitstate` special.
#define JADE_GREEN_PULSES     2
#define JADE_GREEN_PEAK      11 // of 16
#define JADE_GREEN_RISE      16 // frames from none to the peak
#define JADE_GREEN           RGB(12, 31, 12)

#define tPaletteNum data[0]
#define tFrame      data[1]

static void Task_JadeRogue_PulseGreen(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 phase = tFrame % (2 * JADE_GREEN_RISE);
    u32 rise = (phase < JADE_GREEN_RISE) ? phase : 2 * JADE_GREEN_RISE - phase;

    if (tFrame >= JADE_GREEN_PULSES * 2 * JADE_GREEN_RISE)
    {
        BlendPalettes(1u << (16 + tPaletteNum), 0, JADE_GREEN);
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    BlendPalettes(1u << (16 + tPaletteNum), rise * JADE_GREEN_PEAK / JADE_GREEN_RISE, JADE_GREEN);
    tFrame++;
}

void JadeRogue_PulseObjectGreen(void)
{
    u32 objectEventId = GetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    u8 taskId;

    if (objectEventId >= OBJECT_EVENTS_COUNT)
    {
        ScriptContext_Enable();
        return;
    }
    taskId = CreateTask(Task_JadeRogue_PulseGreen, 80);
    gTasks[taskId].tPaletteNum = gSprites[gObjectEvents[objectEventId].spriteId].oam.paletteNum;
    gTasks[taskId].tFrame = 0;
}

#undef tPaletteNum
#undef tFrame

// G10-i: from stage STANDIN, Sky Pillar's summit keeps the real Rayquaza asleep at 14,7 (LOCALID_RAYQUAZA_SLEEPING). Its
// picture draws the coiled body over x 13-15, y 5-6, above its own tile; make those tiles solid (ON_LOAD).
#define SLEEPING_RAYQUAZA_X 14
#define SLEEPING_RAYQUAZA_Y 7

static void SetSleepingRayquazaBlocked(bool32 blocked)
{
    for (s32 y = SLEEPING_RAYQUAZA_Y - 2; y < SLEEPING_RAYQUAZA_Y; y++)
    {
        for (s32 x = SLEEPING_RAYQUAZA_X - 1; x <= SLEEPING_RAYQUAZA_X + 1; x++)
            MapGridSetMetatileImpassabilityAt(x + MAP_OFFSET, y + MAP_OFFSET, blocked);
    }
}

void JadeRogue_BlockSleepingRayquaza(void)
{
    SetSleepingRayquazaBlocked(TRUE);
}

// G10-k: when Rayquaza flies off the summit (the Theta chapter's end), its tiles are walkable again at once (both
// summit layouts have them walkable), not only on the next visit.
void JadeRogue_UnblockSleepingRayquaza(void)
{
    SetSleepingRayquazaBlocked(FALSE);
}

// ---------------------------------------------------------------------------------------------------------
// Meeting 6 (G10-h): Tabitha's fair double battle. The script saves the party, has the player choose one fewer
// than Tabitha's team (ChoosePartyForBattle) and keeps only those; JadeRogue_AddPartnerZorua puts Zorua in front
// of them and marks it. (Not createmon: a gift on the player's side would use up the area's Nuzlocke catch.) When the battle ends, won or lost and before the Nuzlocke rules
// look at the party, JadeRogue_EndPartnerBattle writes the chosen Pokémon back over their saved copies (found
// by personality, so switches and evolutions don't matter) and restores the whole party: Zorua is gone. While
// it is marked, Zorua's faint is no death and it isn't counted among the player's Pokémon alive at the start.
// The Theta chapter's Rayquaza (G10-k, T5) is the same kind of lent Pokémon, but it stays in the party from the
// take-off to the return home, through every battle (JadeRogue_SetLentPartnerMon): battles' ends leave it be.

EWRAM_DATA static bool8 sPartnerActive = FALSE;
EWRAM_DATA static bool8 sPartnerStays = FALSE;
EWRAM_DATA static u32 sPartnerPersonality = 0;

// Zorua's level by difficulty: three below Tabitha's ace on Normal (Lv33), near his on Hard and Radical.
static u32 GetPartnerZoruaLevel(void)
{
    switch (GetCurrentDifficultyLevel())
    {
    case DIFFICULTY_HARD:
        return 34;
    case DIFFICULTY_RADICAL:
        return 35;
    default:
        return 30;
    }
}

// special: STR_VAR_1 = Tabitha's team size on this difficulty, STR_VAR_2 = one fewer (the player's share),
// VAR_0x8005 = that share (for ChoosePartyForBattle), VAR_0x8006 = Zorua's level.
void JadeRogue_SetupFairFight(void)
{
    u32 size = GetTrainerPartySizeFromId(TRAINER_TABITHA_MAGMA_HIDEOUT);

    if (size < 2)
        size = 2;
    if (size > PARTY_SIZE)
        size = PARTY_SIZE;
    ConvertIntToDecimalStringN(gStringVar1, size, STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, size - 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_0x8005 = size - 1;
    gSpecialVar_0x8006 = GetPartnerZoruaLevel();
}

// special, after ReducePlayerPartyToSelectedMons: the chosen Pokémon move one slot down and Zorua (VAR_0x8006's
// level) leads. It is meeting 1's Zorua (G10-a): Naughty, IVs 31, Dark Pulse, Fake Tears, Taunt, Mimic, Illusion.
// It carries the player's trainer ID, so it obeys.
void JadeRogue_AddPartnerZorua(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct PokemonTemplate zorua = {
        .species = SPECIES_ZORUA,
        .level = gSpecialVar_0x8006,
        .gender = MON_GENDER_RANDOM,
        .nature = NATURE_NAUGHTY,
        .origin = GIFTMON_ORIGIN,
        .ivs = {MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS},
        .moves = {MOVE_DARK_PULSE, MOVE_FAKE_TEARS, MOVE_TAUNT, MOVE_MIMIC},
    };

    for (u32 i = PARTY_SIZE - 1; i > 0; i--)
        party[i] = party[i - 1];
    CreateMonFromTemplate(&party[0], &zorua);
    JadeRogue_SetPartnerMon(&party[0]);
    CalculatePlayerPartyCount();
}

// Marks the lent Pokémon (NULL: none). The tests call it directly.
void JadeRogue_SetPartnerMon(struct Pokemon *mon)
{
    sPartnerActive = (mon != NULL);
    sPartnerStays = FALSE;
    sPartnerPersonality = (mon != NULL) ? GetMonData(mon, MON_DATA_PERSONALITY) : 0;
}

// A partner that stays past the battle's end, until whoever lent it takes it back (NULL).
void JadeRogue_SetLentPartnerMon(struct Pokemon *mon)
{
    JadeRogue_SetPartnerMon(mon);
    sPartnerStays = (mon != NULL);
}

bool32 JadeRogue_IsPartnerMon(struct Pokemon *mon)
{
    return sPartnerActive && GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && GetMonData(mon, MON_DATA_PERSONALITY) == sPartnerPersonality;
}

// ReturnFromBattleToOverworld, before JadeNuzlocke_OnBattleEnd.
void JadeRogue_EndPartnerBattle(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    if (!sPartnerActive || sPartnerStays)
        return;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u32 personality;

        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE || JadeRogue_IsPartnerMon(&party[i]))
            continue;
        personality = GetMonData(&party[i], MON_DATA_PERSONALITY);
        for (u32 j = 0; j < PARTY_SIZE; j++)
        {
            struct Pokemon *saved = GetSavedPlayerPartyMon(j);

            if (GetMonData(saved, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(saved, MON_DATA_PERSONALITY) == personality)
            {
                SavePlayerPartyMon(j, &party[i]);
                break;
            }
        }
    }
    sPartnerActive = FALSE;
    LoadPlayerParty();
    CalculatePlayerPartyCount();
}

// ---------------------------------------------------------------------------------------------------------
// Meeting 8 (G10-j): Sootopolis, right after vanilla's Rayquaza scene. Zorua chooses the player: the same Zorua as
// meetings 1 and 6 (Naughty, IVs 31; male, the user's), Lv40 with the Condensed Will (G10-c), in its own old Moon
// Ball, never shiny. Dragon Pulse instead of its Fake Tears: what is left of Rayquaza's power-up. Not createmon or
// givemon: those go through JadeNuzlocke_OnGiftMon, and Zorua must not use up Sootopolis's Nuzlocke catch (the
// user, 2026-12-21). VAR_RESULT: MON_GIVEN_TO_PARTY, MON_GIVEN_TO_PC or MON_CANT_GIVE (party and boxes full).
void JadeRogue_GiveZorua(void)
{
    struct Pokemon mon;
    struct PokemonTemplate zorua = {
        .species = SPECIES_ZORUA,
        .level = 40,
        .heldItem = ITEM_CONDENSED_WILL,
        .ball = BALL_MOON,
        .doNotUseDefaultBall = TRUE,
        .gender = MON_MALE,
        .nature = NATURE_NAUGHTY,
        .isShiny = FALSE,
        .doNotUseDefaultShinyness = TRUE,
        .origin = GIFTMON_ORIGIN,
        .ivs = {MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS},
        .moves = {MOVE_DARK_PULSE, MOVE_DRAGON_PULSE, MOVE_TAUNT, MOVE_MIMIC},
    };

    CreateMonFromTemplate(&mon, &zorua);
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

// Project Jade (G10-k): the post-game Theta chapter. See include/jade_theta.h, jade/docs/design/THETA_CHAPTER.md
// and jade/docs/flows/97-theta-chapter.md. The scenes are scripts (data/scripts/jade_theta.inc); this is the
// engine side.

#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "difficulty.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "item.h"
#include "item_menu.h"
#include "jade_meteor_run.h"
#include "jade_nuzlocke.h"
#include "jade_rogue.h"
#include "jade_soar.h"
#include "jade_theta.h"
#include "jade_story_text.h"
#include "jade_theta_space.h"
#include "main.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "wild_encounter_ow.h"
#include "config/wild_encounter.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/songs.h"
#include "constants/jade_theta.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/vars.h"

// Steps count everywhere and the call rings wherever the player is when they are up (user, 2026-12-24: quest
// calls can happen anywhere; only a call that starts a countdown of its own, like the League's challenger call,
// waits for a town, city or route). The call's script moves the stage on, so each call comes once.
const u8 *JadeTheta_GetStepScript(void)
{
    u32 steps, limit;
    const u8 *script;

    JadeTheta_StepLegendReturns();
    switch (VarGet(VAR_JADE_THETA))
    {
    case JADE_THETA_NONE:
        if (!FlagGet(FLAG_SYS_GAME_CLEAR))
            return NULL;
        limit = JADE_THETA_COZMO_CALL_STEPS;
        script = JadeTheta_EventScript_CozmoCall;
        break;
    case JADE_THETA_ANALYSING:
        limit = JADE_THETA_SPACE_CENTER_CALL_STEPS;
        script = JadeTheta_EventScript_SpaceCenterCall;
        break;
    case JADE_THETA_DONE:
        // Quest 4: once both Kyogre and Groudon are done, on the next step (no count); the script sets ROAR.
        if (JadeTheta_IsLegendDone(SPECIES_KYOGRE) && JadeTheta_IsLegendDone(SPECIES_GROUDON))
            return JadeTheta_EventScript_DistantRoar;
        return NULL;
    default:
        return NULL;
    }

    steps = VarGet(VAR_JADE_THETA_STEPS);
    if (steps < limit)
        VarSet(VAR_JADE_THETA_STEPS, ++steps);
    if (steps < limit)
        return NULL;
    VarSet(VAR_JADE_THETA_STEPS, 0);
    return script;
}

// Quest 1's Shelgon (B1F 2R's den): Lv55, boosted on Hard and Radical like the other rogue and event Pokémon (G19-d,
// G5-a's +10% and +20%). special: VAR_0x8004 = its level, for createmon.
u32 JadeTheta_ShelgonLevel(void)
{
    switch (GetCurrentDifficultyLevel())
    {
    case DIFFICULTY_HARD:
        return (JADE_THETA_SHELGON_LEVEL * 110 + 50) / 100;     // 61, rounded to the nearest level as G5-a's boosts
    case DIFFICULTY_RADICAL:
        return (JADE_THETA_SHELGON_LEVEL * 120 + 50) / 100;     // 66
    default:
        return JADE_THETA_SHELGON_LEVEL;
    }
}

void JadeTheta_GetShelgonLevel(void)
{
    gSpecialVar_0x8004 = JadeTheta_ShelgonLevel();
}

// ---------------------------------------------------------------------------------------------------------------
// Quest 4 (T9): Kyogre, Groudon and the later Rayquaza; Regigigas, Regieleki and Regidrago return the same way (G19-k).

static u32 LegendBit(u32 species)
{
    switch (species)
    {
    case SPECIES_KYOGRE:
        return JADE_LEGEND_KYOGRE;
    case SPECIES_GROUDON:
        return JADE_LEGEND_GROUDON;
    case SPECIES_RAYQUAZA:
        return JADE_LEGEND_RAYQUAZA;
    case SPECIES_REGIGIGAS:
        return JADE_LEGEND_REGIGIGAS;
    case SPECIES_REGIELEKI:
        return JADE_LEGEND_REGIELEKI;
    case SPECIES_REGIDRAGO:
        return JADE_LEGEND_REGIDRAGO;
    case SPECIES_LUGIA:
        return JADE_LEGEND_LUGIA;
    default:
        return 0;
    }
}

static u32 LegendDefeatFlag(u32 species)
{
    switch (species)
    {
    case SPECIES_KYOGRE:
        return FLAG_DEFEATED_KYOGRE;
    case SPECIES_GROUDON:
        return FLAG_DEFEATED_GROUDON;
    case SPECIES_REGIGIGAS:
        return FLAG_JADE_DEFEATED_REGIGIGAS;
    case SPECIES_REGIELEKI:
        return FLAG_JADE_DEFEATED_REGIELEKI;
    case SPECIES_REGIDRAGO:
        return FLAG_JADE_DEFEATED_REGIDRAGO;
    case SPECIES_LUGIA:
        return FLAG_JADE_DEFEATED_LUGIA;
    default:
        return FLAG_DEFEATED_RAYQUAZA;
    }
}

// Caught (the Pokédex says so), or, in a Nuzlocke run, defeated (user, 2026-12-24). Vanilla's FLAG_DEFEATED_* are
// set on a catch too, so they alone can't tell the two apart.
bool32 JadeTheta_IsLegendDone(u32 species)
{
    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
        return TRUE;
    return FlagGet(FLAG_JADE_NUZLOCKE) && FlagGet(LegendDefeatFlag(species));
}

// special, after a won battle with Kyogre (Marine Cave), Groudon (Terra Cave), quest 4's Rayquaza or
// Regigigas, Regieleki or Regidrago: VAR_0x8004 = the species. Outside a Nuzlocke run it waits to return; each new defeat starts the count again.
void JadeTheta_OnLegendDefeated(void)
{
    u32 bit = LegendBit(gSpecialVar_0x8004);

    if (bit == 0 || FlagGet(FLAG_JADE_NUZLOCKE))
        return;
    VarSet(VAR_JADE_LEGEND_RETURN, (VarGet(VAR_JADE_LEGEND_RETURN) & JADE_LEGEND_PENDING_MASK) | bit);
}

STATIC_ASSERT(JADE_LEGEND_RETURN_STEPS < (1 << (16 - JADE_LEGEND_STEP_SHIFT)), JadeLegendStepsFitTheVar);

// Every step: JADE_LEGEND_RETURN_STEPS after the last defeat, the waiting legends' FLAG_DEFEATED_* are cleared. Kyogre
// and Groudon then come back the vanilla way (the Weather Institute's scientist starts the abnormal weather for the
// one not defeated); Rayquaza is back on Sky Pillar's summit, the Regis in their caves.
void JadeTheta_StepLegendReturns(void)
{
    u32 value = VarGet(VAR_JADE_LEGEND_RETURN);
    u32 pending = value & JADE_LEGEND_PENDING_MASK;
    u32 steps = value >> JADE_LEGEND_STEP_SHIFT;

    JadeSoar_StepBirdReturns(); // G19-r: the soaring birds count on their own (VAR_JADE_BIRD_RETURN)
    if (pending == 0)
        return;
    if (++steps < JADE_LEGEND_RETURN_STEPS)
    {
        VarSet(VAR_JADE_LEGEND_RETURN, pending | (steps << JADE_LEGEND_STEP_SHIFT));
        return;
    }
    if (pending & JADE_LEGEND_KYOGRE)
        FlagClear(FLAG_DEFEATED_KYOGRE);
    if (pending & JADE_LEGEND_GROUDON)
        FlagClear(FLAG_DEFEATED_GROUDON);
    if (pending & JADE_LEGEND_RAYQUAZA)
        FlagClear(FLAG_DEFEATED_RAYQUAZA);
    if (pending & JADE_LEGEND_REGIGIGAS)
        FlagClear(FLAG_JADE_DEFEATED_REGIGIGAS);
    if (pending & JADE_LEGEND_REGIELEKI)
        FlagClear(FLAG_JADE_DEFEATED_REGIELEKI);
    if (pending & JADE_LEGEND_REGIDRAGO)
        FlagClear(FLAG_JADE_DEFEATED_REGIDRAGO);
    if (pending & JADE_LEGEND_LUGIA)
        FlagClear(FLAG_JADE_DEFEATED_LUGIA);
    VarSet(VAR_JADE_LEGEND_RETURN, 0);
}

// ---------------------------------------------------------------------------------------------------------------
// T5: Rayquaza joins as the lead for the trip to space (from the take-off to the return to Sky Pillar, all script:
// no chance to save while it is in the party).

void JadeTheta_RayquazaJoins(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct PokemonTemplate rayquaza = {
        .species = SPECIES_RAYQUAZA,
        .level = JADE_THETA_RAYQUAZA_LEVEL,
        .gender = MON_GENDER_RANDOM,
        .nature = NATURE_ADAMANT,
        .origin = GIFTMON_ORIGIN,
        .ivs = {MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS, MAX_PER_STAT_IVS},
        .moves = {MOVE_DRAGON_ASCENT, MOVE_DRAGON_DANCE, MOVE_DRAGON_RUSH, MOVE_EXTREME_SPEED}, // Extreme Speed, not Tailwind (a wind move, which fails in Space Terrain; user)
    };

    if (GetMonData(&party[PARTY_SIZE - 1], MON_DATA_SPECIES) != SPECIES_NONE)
        return;     // the script sends one to the PC first
    for (u32 i = PARTY_SIZE - 1; i > 0; i--)
        party[i] = party[i - 1];
    CreateMonFromTemplate(&party[0], &rayquaza);
    JadeRogue_SetLentPartnerMon(&party[0]);
    CalculatePlayerPartyCount();
}

bool32 JadeTheta_IsLentRayquaza(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) == SPECIES_RAYQUAZA && JadeRogue_IsPartnerMon(mon);
}

void JadeTheta_RayquazaLeaves(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (JadeTheta_IsLentRayquaza(&party[i]))
            ZeroMonData(&party[i]);
    }
    JadeRogue_SetLentPartnerMon(NULL);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    UpdateFollowingPokemon(); // the follower object still had Rayquaza's look, shown on the next step
}

void JadeTheta_SendChosenMonToPC(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    u32 slot = gSpecialVar_0x8004;

    gSpecialVar_Result = FALSE;
    if (slot >= PARTY_SIZE || GetMonData(&party[slot], MON_DATA_SPECIES) == SPECIES_NONE)
        return;
    if (CopyMonToPC(&party[slot]) != MON_GIVEN_TO_PC)
        return;
    ZeroMonData(&party[slot]);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    gSpecialVar_Result = TRUE;
}

// ---------------------------------------------------------------------------------------------------------------
// T7: the Theta-Deoxys battle. In C from start to end, so the screen never shows the summit in between: the
// take-off's special runs the meteor run, the space scene (T6) and then the battle from the scene's black. A catch
// goes back to the take-off's script. A loss outside a Nuzlocke run heals the party and plays the space scene and
// the battle again (user: "back to the start of the space scene"; the run isn't replayed); in a Nuzlocke run it is
// a whiteout like any other, which loses the run (the dead stay dead, O9). The battle: Theta-Deoxys holding the
// Cosmic Rune, Lv70/77/84 (O8, O17), Psycho Boost, Cosmic Power, Recover, Giga Impact, at least 4 IVs of 31; the
// lent Rayquaza enters as Mega Rayquaza (O7) and goes back after; no running; its HP stops at 1% and any ball
// catches it there; the bag gets a Cherish Ball whenever it holds no balls; MUS_RG_VS_DEOXYS on
// BATTLE_ENVIRONMENT_SPACE (the Earth below); not a Nuzlocke encounter.

#define DEOXYS_PERFECT_IVS 4

bool32 JadeTheta_IsDeoxysBattle(void)
{
    return FlagGet(FLAG_JADE_THETA_BATTLE)
        && !HasAnyBattleFlags(BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER
                            | BATTLE_TYPE_SAFARI);
}

// The end of each turn in the Theta-Deoxys battle: Deoxys down to its floor gets a nudge to throw a ball, and the
// action menu's cursor waits on BAG, which opens on the Poké Balls.
bool32 JadeTheta_ShouldPromptCatch(void)
{
    if (!JadeTheta_IsDeoxysBattle() || gBattleOutcome != 0)
        return FALSE;
    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        if (IsOnPlayerSide(battler) || !IsBattlerAlive(battler))
            continue;
        if (gBattleMons[battler].hp <= JadeTheta_DeoxysHpFloor(gBattleMons[battler].maxHP))
        {
            gBattleScripting.battler = battler;
            for (enum BattlerId i = 0; i < gBattlersCount; i++)
            {
                if (IsOnPlayerSide(i))
                    gActionSelectionCursor[i] = 1; // BAG, the menu's top right
            }
            gBagPosition.pocket = POCKET_POKE_BALLS; // and the bag opens on the balls
            return TRUE;
        }
    }
    return FALSE;
}

bool32 JadeTheta_IsReplayLoss(void)
{
    return JadeTheta_IsDeoxysBattle() && !JadeNuzlocke_BattleCanKill();
}

u32 JadeTheta_DeoxysLevel(void)
{
    switch (GetCurrentDifficultyLevel())
    {
    case DIFFICULTY_HARD:
        return JADE_THETA_DEOXYS_LEVEL_HARD;
    case DIFFICULTY_RADICAL:
        return JADE_THETA_DEOXYS_LEVEL_RADICAL;
    default:
        return JADE_THETA_DEOXYS_LEVEL;
    }
}

// A hundredth of the max HP, rounded up, and at least 1.
u32 JadeTheta_DeoxysHpFloor(u32 maxHp)
{
    u32 floor = (maxHp + 99) / 100;

    return floor != 0 ? floor : 1;
}

bool32 JadeTheta_IsCatchGuaranteed(u32 battler)
{
    return JadeTheta_IsDeoxysBattle() && !IsOnPlayerSide(battler)
        && gBattleMons[battler].hp <= JadeTheta_DeoxysHpFloor(gBattleMons[battler].maxHP);
}

// The catch can't be missed for want of a ball: a Cherish Ball whenever the bag has none (before the battle and
// after each ball that fails). TRUE if one was given.
bool32 JadeTheta_TopUpBalls(void)
{
    if (IsBagPocketNonEmpty(POCKET_POKE_BALLS))
        return FALSE;
    return AddBagItem(ITEM_CHERISH_BALL, 1);
}

// special: VAR_RESULT TRUE if a Cherish Ball was given (Zinnia hands it over before the take-off).
void JadeTheta_GiveCherishBallIfNoBalls(void)
{
    gSpecialVar_Result = JadeTheta_TopUpBalls();
}

// Theta-Deoxys in the wild party's first slot.
void JadeTheta_CreateDeoxys(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    struct PokemonTemplate deoxys = {
        .species = SPECIES_DEOXYS_THETA,
        .heldItem = ITEM_COSMIC_RUNE,
        .level = JadeTheta_DeoxysLevel(),
        .gender = MON_GENDER_RANDOM,
        .nature = NATURE_RANDOM,
        .origin = STATIC_WILDMON_ORIGIN,
        .ivs = {USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS, USE_RANDOM_IVS},
        .moves = {MOVE_PSYCHO_BOOST, MOVE_COSMIC_POWER, MOVE_RECOVER, MOVE_GIGA_IMPACT},
    };
    u32 perfect = 0, max = MAX_PER_STAT_IVS;

    ZeroEnemyPartyMons();
    CreateMonFromTemplate(mon, &deoxys);
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        if (GetMonData(mon, MON_DATA_HP_IV + i) == MAX_PER_STAT_IVS)
            perfect++;
    }
    // the legendary rule gives some already; more at random up to DEOXYS_PERFECT_IVS (user, 2026-12-24)
    while (perfect < DEOXYS_PERFECT_IVS)
    {
        u32 stat = Random() % NUM_STATS;

        if (GetMonData(mon, MON_DATA_HP_IV + stat) == MAX_PER_STAT_IVS)
            continue;
        SetMonData(mon, MON_DATA_HP_IV + stat, &max);
        perfect++;
    }
    CalculateMonStats(mon);
}

// The totem aura (user, 2027-01-01, G10-l; kept by the user's 2027-01-02 rule, G3-r): Theta-Deoxys starts the battle
// with +1 in Attack, Defense, Speed, Sp. Atk and Sp. Def, as SM's strongest totems. Queued before the battle, shown at its
// first turn.
void JadeTheta_QueueDeoxysAura(void)
{
    u32 battler = B_POSITION_OPPONENT_LEFT;

    gQueuedStatBoosts[battler].stats = 0;
    for (u32 stat = STAT_ATK; stat <= STAT_SPDEF; stat++)
    {
        gQueuedStatBoosts[battler].stats |= 1 << stat;
        gQueuedStatBoosts[battler].statChanges[stat] = 1;
    }
}

// The lent Rayquaza (found by its mark, whichever form it is in) as SPECIES_RAYQUAZA_MEGA or back.
void JadeTheta_SetRayquazaForm(u32 species)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u32 now = GetMonData(&party[i], MON_DATA_SPECIES);

        if ((now == SPECIES_RAYQUAZA || now == SPECIES_RAYQUAZA_MEGA) && JadeRogue_IsPartnerMon(&party[i]))
        {
            SetMonData(&party[i], MON_DATA_SPECIES, &species);
            CalculateMonStats(&party[i]);
        }
    }
}

static void CB2_EndDeoxysBattle(void);

// The meteor run's results (VAR_0x8004-0x8006: Nuggets, Big Nuggets, restarts) wait out the battles for the script.
static EWRAM_DATA u16 sRunResults[3] = {0};
static EWRAM_DATA bool8 sRunResultsKept = FALSE;

static void CB2_StartDeoxysBattle(void)
{
    if (!sRunResultsKept)
    {
        sRunResults[0] = gSpecialVar_0x8004;
        sRunResults[1] = gSpecialVar_0x8005;
        sRunResults[2] = gSpecialVar_0x8006;
        sRunResultsKept = TRUE;
    }
    JadeTheta_CreateDeoxys();
    JadeTheta_QueueDeoxysAura();
    JadeTheta_SetRayquazaForm(SPECIES_RAYQUAZA_MEGA);
    JadeMeteorRun_ApplyDamage();    // Radical: the run's damage (once: it clears what it applied)
    JadeTheta_TopUpBalls();
    FlagSet(FLAG_JADE_THETA_BATTLE);
    FlagSet(WE_FLAG_NO_RUNNING);
    DespawnOWEOnBattleStart();
    gMain.savedCallback = CB2_EndDeoxysBattle;
    gBattleTypeFlags = BATTLE_TYPE_LEGENDARY;
    PlayMapChosenOrBattleBGM(MUS_RG_VS_DEOXYS);
    IncrementGameStat(GAME_STAT_TOTAL_BATTLES);
    IncrementGameStat(GAME_STAT_WILD_BATTLES);
    SetMainCallback2(CB2_InitBattle);
}

static void CB2_EndDeoxysBattle(void)
{
    bool32 replay = JadeTheta_IsReplayLoss(); // before the flag is cleared

    CpuFill16(0, (void *)(BG_PLTT), BG_PLTT_SIZE);
    ResetOamRange(0, 128);
    JadeTheta_SetRayquazaForm(SPECIES_RAYQUAZA);
    FlagClear(FLAG_JADE_THETA_BATTLE);
    FlagClear(WE_FLAG_NO_RUNNING);
    if (gBattleOutcome == B_OUTCOME_CAUGHT)
    {
        gSpecialVar_0x8004 = sRunResults[0];
        gSpecialVar_0x8005 = sRunResults[1];
        gSpecialVar_0x8006 = sRunResults[2];
        sRunResultsKept = FALSE;
        SetMainCallback2(CB2_JadeTheta_HomeText); // T8: the way home on black, then the summit (the script)
    }
    else if ((gBattleOutcome == B_OUTCOME_LOST || gBattleOutcome == B_OUTCOME_DREW) && !replay)
    {
        SetMainCallback2(CB2_WhiteOut);
    }
    else
    {
        // lost (or, though the floor should stop it, Deoxys gone some other way): the space scene and the battle again
        HealPlayerParty();
        JadeThetaSpace_SetNext(CB2_StartDeoxysBattle);
        SetMainCallback2(CB2_JadeThetaSpace_FromBlack);
    }
}

// special (follow with waitstate): the meteor run, the space scene, then the battle; the script goes on after the
// catch.
void JadeTheta_StartSpaceAndBattle(void)
{
    sRunResultsKept = FALSE;
    JadeThetaSpace_SetNext(CB2_StartDeoxysBattle);
    JadeThetaSpace_StartAfterRun();
}

// special (follow with waitstate): the space scene and the battle, without the run (the `play --theta` boot).
void JadeTheta_StartSpaceBattle(void)
{
    sRunResultsKept = FALSE;
    JadeThetaSpace_SetNext(CB2_StartDeoxysBattle);
    JadeThetaSpace_Start();
}

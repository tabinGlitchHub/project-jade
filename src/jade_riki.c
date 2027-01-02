#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "battle.h"
#include "jade_riki.h"
#include "pokemon.h"
#include "constants/opponents.h"

// Project Jade, goal 12 (G12): Black Belt Riki. See include/jade_riki.h and flows/50-riki-training.md.

// The party as it was before the trial, and the fighter's slot in it. Only RAM: the game can't be saved
// during the battle, and a reset reloads the party from the save.
EWRAM_DATA static struct Pokemon sSavedParty[PARTY_SIZE] = {0};
EWRAM_DATA static u8 sFighterSlot = 0;
EWRAM_DATA static bool8 sTrialActive = FALSE;

// Ditto is Lv1 in trainers.party; the shift brings it to the fighter's level.
s32 JadeRiki_GetLevelShift(u32 trainerId)
{
    if (trainerId != TRAINER_JADE_RIKI || !sTrialActive)
        return 0;
    return (s32)GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL) - 1;
}

bool32 JadeRiki_IsTrialActive(void)
{
    return sTrialActive;
}

// Riki's Ditto, once Imposter has made it a copy of the fighter, gets +1 Speed with the totem aura, so the copy
// moves first (user, 2027-01-01, G12-b). After the Transform, since Transform copies the foe's stat stages.
bool32 JadeRiki_ShouldBoostImposter(u32 battler)
{
    return sTrialActive && !IsOnPlayerSide(battler) && (gBattleTypeFlags & BATTLE_TYPE_TRAINER);
}

#if TESTING
void JadeRiki_SetTrialActiveForTest(bool32 active)
{
    sTrialActive = active;
}
#endif

void JadeRiki_StartTrial(void)
{
    u32 slot = gSpecialVar_0x8004;

    if (slot >= PARTY_SIZE)
        return;
    for (u32 i = 0; i < PARTY_SIZE; i++)
        sSavedParty[i] = gParties[B_TRAINER_PLAYER][i];
    sFighterSlot = slot;
    sTrialActive = TRUE;
    ZeroPlayerPartyMons();
    gParties[B_TRAINER_PLAYER][0] = sSavedParty[slot];
    HealPokemon(&gParties[B_TRAINER_PLAYER][0]); // both sides start fresh
    CalculatePlayerPartyCount();
}

void JadeRiki_EndTrial(void)
{
    if (!sTrialActive)
        return;
    HealPokemon(&gParties[B_TRAINER_PLAYER][0]);
    sSavedParty[sFighterSlot] = gParties[B_TRAINER_PLAYER][0]; // keeps what it gained (experience, a new move, evolution)
    for (u32 i = 0; i < PARTY_SIZE; i++)
        gParties[B_TRAINER_PLAYER][i] = sSavedParty[i];
    sTrialActive = FALSE;
    CalculatePlayerPartyCount();
    if (!TESTING)
        UpdateFollowingPokemon(); // the follower is the old lead again (no overworld in the tests)
}

// MON_DATA_HP_IV .. MON_DATA_SPDEF_IV and MON_DATA_HYPER_TRAINED_HP .. _SPDEF share one order.
static const u8 sStatToIvIndex[JADE_RIKI_STAT_COUNT] =
{
    [JADE_RIKI_STAT_HP] = 0,
    [JADE_RIKI_STAT_ATK] = 1,
    [JADE_RIKI_STAT_DEF] = 2,
    [JADE_RIKI_STAT_SPEED] = 3,
    [JADE_RIKI_STAT_SPATK] = 4,
    [JADE_RIKI_STAT_SPDEF] = 5,
};

static void SetOneIv(struct Pokemon *mon, u32 index, u32 iv)
{
    bool32 hyperTrained = FALSE; // hyper training would keep the stat at 31

    SetMonData(mon, MON_DATA_HP_IV + index, &iv);
    SetMonData(mon, MON_DATA_HYPER_TRAINED_HP + index, &hyperTrained);
}

void JadeRiki_SetIv(struct Pokemon *mon, enum JadeRikiStat stat, bool32 max)
{
    u32 iv = max ? MAX_PER_STAT_IVS : 0;

    if (stat == JADE_RIKI_STAT_ALL)
    {
        for (u32 i = 0; i < NUM_STATS; i++)
            SetOneIv(mon, i, iv);
    }
    else if (stat < JADE_RIKI_STAT_COUNT)
    {
        SetOneIv(mon, sStatToIvIndex[stat], iv);
    }
    CalculateMonStats(mon);
}

void JadeRiki_ResetEvs(struct Pokemon *mon)
{
    u32 zero = 0;

    for (u32 i = 0; i < NUM_STATS; i++)
        SetMonData(mon, MON_DATA_HP_EV + i, &zero);
    CalculateMonStats(mon);
}

void JadeRiki_SetIvSpecial(void)
{
    if (gSpecialVar_0x8004 < PARTY_SIZE)
        JadeRiki_SetIv(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], gSpecialVar_0x8005, gSpecialVar_0x8006);
}

void JadeRiki_ResetEvsSpecial(void)
{
    if (gSpecialVar_0x8004 < PARTY_SIZE)
        JadeRiki_ResetEvs(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004]);
}

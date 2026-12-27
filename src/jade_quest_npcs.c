#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "item.h"
#include "money.h"
#include "jade_quest_npcs.h"
#include "jade_quests.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/jade_quests.h"
#include "constants/jade_size.h"
#include "constants/species.h"

// Project Jade (G19-i): the people behind the user's own quests (flow 85, jade/input/quests.json).
//
// - There's always a bigger MAGIKARP (Dewford, data/maps/DewfordTown/scripts.inc): the fisherman's Magikarp is L; he
//   rewards an XL one once (Gyaradosite, or 10 Rage Candy Bars if the player already has a Gyaradosite) and offers
//   his shiny Feebas for a shiny XL one, also after the reward (INGAME_TRADE_JADE_FEEBAS). After that trade he retires.
// - A Hot Delivery (Route 117, data/scripts/day_care.inc): with 4 badges and a Pokémon left at the Day-Care once,
//   200 steps later the Day-Care man stands outside the fence and asks for a Pokémon with Magma Armor or Flame Body.
//   He keeps it and gives the Incubator (eggs in the party hatch as with Flame Body, daycare.c). From then on he keeps
//   up to 4 eggs warm (the player's, or one he found): they hatch as the player walks, at the Incubator's speed, and
//   the player pays 1000 for each hatched Pokémon taken back. An egg taken back before it hatches costs the share of
//   its warming done here (cycles taken off since he took it, out of those it had then) of 1000, rounded up to the next
//   50 (user, 2026-12-27): 0 if it has had none.

static u32 CountBadges(void)
{
    u32 i, n = 0;

    for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE08_GET; i++)
        n += FlagGet(i) ? 1 : 0;
    return n;
}

static struct JadeIncubator *Incubator(void)
{
    return &gPokemonStoragePtr->jadeIncubator;
}

static bool32 SlotUsed(u32 i)
{
    return GetBoxMonData(&Incubator()->eggs[i], MON_DATA_SPECIES) != SPECIES_NONE;
}

static bool32 SlotHatched(u32 i)
{
    return SlotUsed(i) && GetBoxMonData(&Incubator()->eggs[i], MON_DATA_FRIENDSHIP) == 0;
}

u32 JadeDaycare_CountIncubated(bool32 hatchedOnly)
{
    u32 i, n = 0;

    for (i = 0; i < JADE_INCUBATOR_SLOTS; i++)
    {
        if (hatchedOnly ? SlotHatched(i) : SlotUsed(i))
            n++;
    }
    return n;
}

bool32 JadeDaycare_HasIncubator(void)
{
    return CheckBagHasItem(ITEM_INCUBATOR, 1);
}

static bool32 HasEverUsedDaycare(void)
{
    return FlagGet(FLAG_JADE_DAYCARE_DEPOSITED)
        || GetBoxMonData(&gSaveBlock1Ptr->daycare.mons[0].mon, MON_DATA_SPECIES) != SPECIES_NONE;
}

// field_control_avatar.c, each step the player takes.
void JadeQuestNpcs_OnStep(void)
{
    struct JadeIncubator *inc = Incubator();
    u16 steps = VarGet(VAR_JADE_HOT_DELIVERY_STEPS);
    u32 i;

    if (steps < HOT_DELIVERY_STEPS && CountBadges() >= 4 && HasEverUsedDaycare())
        VarSet(VAR_JADE_HOT_DELIVERY_STEPS, steps + 1);

    if (JadeDaycare_CountIncubated(FALSE) == 0)
        return;
    if (++inc->stepCounter < Daycare_GetEggCycleLength())
        return;
    inc->stepCounter = 0;
    for (i = 0; i < JADE_INCUBATOR_SLOTS; i++)
    {
        u32 cycles;

        if (!SlotUsed(i))
            continue;
        cycles = GetBoxMonData(&inc->eggs[i], MON_DATA_FRIENDSHIP);
        if (cycles == 0)
            continue;
        cycles = cycles > 2 ? cycles - 2 : 0; // the Incubator's speed, as Flame Body
        SetBoxMonData(&inc->eggs[i], MON_DATA_FRIENDSHIP, &cycles);
    }
}

// --- There's always a bigger MAGIKARP --------------------------------------------------------------------------

// After chooseboxmon: what the fisherman thinks of the chosen Pokémon. STR_VAR_1 = its nickname. The stored size
// counts, also with POKéMON SIZES off in the options (he measures, he doesn't look).
u16 JadeKarp_CheckShown(void)
{
    struct BoxPokemon *boxmon = GetSelectedBoxMonFromPcOrParty();
    u32 size;

    if (GetBoxMonData(boxmon, MON_DATA_IS_EGG) || GetBoxMonData(boxmon, MON_DATA_SPECIES) != SPECIES_MAGIKARP)
        return KARP_NOT_KARP;
    GetBoxMonData(boxmon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    size = GetBoxMonData(boxmon, MON_DATA_JADE_SIZE);
    if (size == JADE_SIZE_XL)
        return GetBoxMonData(boxmon, MON_DATA_IS_SHINY) ? KARP_SHINY_BIGGER : KARP_BIGGER;
    if (size == JADE_SIZE_L)
        return KARP_SAME;
    return KARP_SMALLER;
}

static bool32 AnyMonHolds(enum Item item)
{
    u32 i, box, pos;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HELD_ITEM) == item)
            return TRUE;
    }
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            if (GetBoxMonDataAt(box, pos, MON_DATA_HELD_ITEM) == item)
                return TRUE;
        }
    }
    return FALSE;
}

// The reward is a Gyaradosite, unless the player has one: in the bag, the PC or held by a Pokémon.
u16 JadeKarp_HasGyaradosite(void)
{
    return CheckBagHasItem(ITEM_GYARADOSITE, 1) || CheckPCHasItem(ITEM_GYARADOSITE, 1) || AnyMonHolds(ITEM_GYARADOSITE);
}

// --- A Hot Delivery ------------------------------------------------------------------------------------------------

u16 JadeDaycare_HotDeliveryState(void)
{
    u32 state = JadeQuests_GetStatus(QUEST_A_HOT_DELIVERY);

    if (state == JQS_DONE || state == JQS_DONE_UNLOGGED || JadeDaycare_HasIncubator())
        return HOT_DELIVERY_SERVICE;
    if (CountBadges() >= 4 && VarGet(VAR_JADE_HOT_DELIVERY_STEPS) >= HOT_DELIVERY_STEPS)
        return HOT_DELIVERY_REQUEST;
    return HOT_DELIVERY_NOT_YET;
}

// Route 117's map script: he waits outside the fence with a request, or with a hatched egg.
u16 JadeDaycare_ManOut(void)
{
    u32 state = JadeDaycare_HotDeliveryState();

    if (state == HOT_DELIVERY_REQUEST)
        return TRUE;
    return state == HOT_DELIVERY_SERVICE && JadeDaycare_CountIncubated(TRUE) != 0;
}

static bool32 IsWarm(struct Pokemon *mon)
{
    enum Ability ability = GetMonAbility(mon);
    return ability == ABILITY_MAGMA_ARMOR || ability == ABILITY_FLAME_BODY;
}

// After ChoosePartyMon (VAR_0x8004 = the slot). STR_VAR_1 = its nickname.
u16 JadeDaycare_CheckWarmMon(void)
{
    struct Pokemon *mon;
    u32 i, others = 0;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return WARM_MON_NO;
    mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    if (GetMonData(mon, MON_DATA_IS_EGG))
        return WARM_MON_EGG;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    if (!IsWarm(mon))
        return WARM_MON_NO;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *other = &gParties[B_TRAINER_PLAYER][i];
        if (i != gSpecialVar_0x8004 && GetMonData(other, MON_DATA_SPECIES) != SPECIES_NONE
         && !GetMonData(other, MON_DATA_IS_EGG) && GetMonData(other, MON_DATA_HP) != 0)
            others++;
    }
    return others == 0 ? WARM_MON_LAST : WARM_MON_YES;
}

// He keeps the Pokémon in VAR_0x8004 for good; its held item goes back to the bag (VAR_RESULT = that item, or 0).
u16 JadeDaycare_TakeWarmMon(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    enum Item item = GetMonData(mon, MON_DATA_HELD_ITEM);

    if (item != ITEM_NONE && !AddBagItem(item, 1))
        item = ITEM_NONE;
    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    return item;
}

static u32 CountPartyEggs(void)
{
    u32 i, n = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE
         && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            n++;
    }
    return n;
}

static s32 FreeSlot(void)
{
    u32 i;

    for (i = 0; i < JADE_INCUBATOR_SLOTS; i++)
    {
        if (!SlotUsed(i))
            return i;
    }
    return -1;
}

// VAR_RESULT = eggs in the incubator, VAR_0x8006 = how many have hatched, VAR_0x8007 = eggs in the party.
// STR_VAR_1 = the number warming, STR_VAR_2 = the number hatched.
u16 JadeDaycare_IncubatorInfo(void)
{
    u32 stored = JadeDaycare_CountIncubated(FALSE), hatched = JadeDaycare_CountIncubated(TRUE);

    gSpecialVar_0x8006 = hatched;
    gSpecialVar_0x8007 = CountPartyEggs();
    ConvertIntToDecimalStringN(gStringVar1, stored - hatched, STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, hatched, STR_CONV_MODE_LEFT_ALIGN, 1);
    return stored;
}

// After ChoosePartyMon: the egg in VAR_0x8004 goes into the incubator.
u16 JadeDaycare_LeaveEgg(void)
{
    struct Pokemon *mon;
    s32 slot = FreeSlot();

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return LEAVE_EGG_NOT_EGG;
    mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    if (!GetMonData(mon, MON_DATA_IS_EGG))
        return LEAVE_EGG_NOT_EGG;
    if (slot < 0)
        return LEAVE_EGG_FULL;
    Incubator()->eggs[slot] = mon->box;
    Incubator()->startCycles[slot] = GetMonData(mon, MON_DATA_FRIENDSHIP);
    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    return LEAVE_EGG_DONE;
}

// The egg the Day-Care made goes into the incubator instead of the party. FALSE: no room (or no egg after all).
u16 JadeDaycare_IncubateDaycareEgg(void)
{
    struct Pokemon egg;
    s32 slot = FreeSlot();

    if (slot < 0 || !Daycare_MakeEgg(&egg))
        return FALSE;
    Incubator()->eggs[slot] = egg.box;
    Incubator()->startCycles[slot] = GetMonData(&egg, MON_DATA_FRIENDSHIP);
    return TRUE;
}

// The first hatched egg goes to the end of the party, VAR_0x8004 = its slot, for EggHatch's scene. FALSE: none
// hatched, or the party is full.
u16 JadeDaycare_TakeHatched(void)
{
    u32 i, count = CalculatePlayerPartyCount();

    if (count >= PARTY_SIZE)
        return FALSE;
    for (i = 0; i < JADE_INCUBATOR_SLOTS; i++)
    {
        if (!SlotHatched(i))
            continue;
        BoxMonToMon(&Incubator()->eggs[i], &gParties[B_TRAINER_PLAYER][count]);
        ZeroBoxMonData(&Incubator()->eggs[i]);
        CalculatePlayerPartyCount();
        gSpecialVar_0x8004 = count;
        return TRUE;
    }
    return FALSE;
}

// What an egg not hatched yet costs to take back: its share of the warming done here, of 1000, rounded up to 50.
u32 JadeDaycare_UnhatchedFee(u32 slot, u32 *percent)
{
    u32 start = Incubator()->startCycles[slot];
    u32 left = GetBoxMonData(&Incubator()->eggs[slot], MON_DATA_FRIENDSHIP);
    u32 done;

    if (start == 0) // an egg from before startCycles was kept: count from the species' full cycles
        start = gSpeciesInfo[GetBoxMonData(&Incubator()->eggs[slot], MON_DATA_SPECIES)].eggCycles;
    done = (start > left) ? start - left : 0;
    if (start == 0 || done == 0)
    {
        *percent = 0;
        return 0;
    }
    *percent = (done * 100 + start - 1) / start;
    return ((INCUBATOR_FEE * done + 50 * start - 1) / (50 * start)) * 50;
}

// The next egg not hatched yet from slot VAR_0x8005 on: VAR_RESULT = its slot (VAR_0x8005 too), or
// JADE_INCUBATOR_SLOTS when there is none left; VAR_0x8006 = its fee; STR_VAR_1 = the fee, STR_VAR_2 = the percent.
u16 JadeDaycare_NextUnhatched(void)
{
    u32 i, percent, fee;

    for (i = gSpecialVar_0x8005; i < JADE_INCUBATOR_SLOTS; i++)
    {
        if (!SlotUsed(i) || SlotHatched(i))
            continue;
        fee = JadeDaycare_UnhatchedFee(i, &percent);
        gSpecialVar_0x8005 = i;
        gSpecialVar_0x8006 = fee;
        ConvertIntToDecimalStringN(gStringVar1, fee, STR_CONV_MODE_LEFT_ALIGN, 4);
        ConvertIntToDecimalStringN(gStringVar2, percent, STR_CONV_MODE_LEFT_ALIGN, 3);
        return i;
    }
    gSpecialVar_0x8005 = JADE_INCUBATOR_SLOTS;
    return JADE_INCUBATOR_SLOTS;
}

// The egg in slot VAR_0x8005 comes back for its fee (VAR_0x8006). RETURN_EGG_* .
u16 JadeDaycare_TakeUnhatched(void)
{
    u32 slot = gSpecialVar_0x8005, count = CalculatePlayerPartyCount(), percent, fee;

    if (slot >= JADE_INCUBATOR_SLOTS || !SlotUsed(slot) || SlotHatched(slot))
        return RETURN_EGG_NONE;
    if (count >= PARTY_SIZE)
        return RETURN_EGG_NO_ROOM;
    fee = JadeDaycare_UnhatchedFee(slot, &percent);
    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, fee))
        return RETURN_EGG_NO_MONEY;
    RemoveMoney(&gSaveBlock1Ptr->money, fee);
    BoxMonToMon(&Incubator()->eggs[slot], &gParties[B_TRAINER_PLAYER][count]);
    ZeroBoxMonData(&Incubator()->eggs[slot]);
    Incubator()->startCycles[slot] = 0;
    CalculatePlayerPartyCount();
    return RETURN_EGG_DONE;
}

#include "global.h"
#include "test/test.h"
#include "test/overworld_script.h"
#include "daycare.h"
#include "event_data.h"
#include "item.h"
#include "jade_quest_npcs.h"
#include "jade_quests.h"
#include "money.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/abilities.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_quests.h"
#include "constants/jade_size.h"
#include "constants/trade.h"
#include "constants/vars.h"

// Project Jade (G19-i, flow 85): the user's own quests' people (src/jade_quest_npcs.c): the Dewford fisherman's
// Magikarp check and shiny Feebas trade, and the Route 117 Day-Care man's request and incubator.

u16 JadeKarp_CheckShown(void);
u16 JadeDaycare_HotDeliveryState(void);
u16 JadeDaycare_ManOut(void);
u16 JadeDaycare_CheckWarmMon(void);
u16 JadeDaycare_TakeWarmMon(void);
u16 JadeDaycare_LeaveEgg(void);
u16 JadeDaycare_TakeHatched(void);
u16 JadeDaycare_NextUnhatched(void);
u16 JadeDaycare_TakeUnhatched(void);
void CreateInGameTradePokemon(void);

static void SetSize(u32 slot, u32 size)
{
    SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_JADE_SIZE, &size);
}

static void SetShiny(u32 slot, bool32 shiny)
{
    SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_IS_SHINY, &shiny);
}

static void ResetDaycare(void)
{
    u32 i;

    JadeQuests_OnNewGame();
    for (i = FLAG_BADGE01_GET; i <= FLAG_BADGE08_GET; i++)
        FlagClear(i);
    FlagClear(FLAG_JADE_DAYCARE_DEPOSITED);
    VarSet(VAR_JADE_HOT_DELIVERY_STEPS, 0);
    ZeroBoxMonData(&gSaveBlock1Ptr->daycare.mons[0].mon);
    ZeroBoxMonData(&gSaveBlock1Ptr->daycare.mons[1].mon);
    for (i = 0; i < JADE_INCUBATOR_SLOTS; i++)
        ZeroBoxMonData(&gPokemonStoragePtr->jadeIncubator.eggs[i]);
    gPokemonStoragePtr->jadeIncubator.stepCounter = 0;
    gSaveBlock1Ptr->daycare.stepCounter = 0;
    RemoveBagItem(ITEM_INCUBATOR, 1);
}

static void Walk(u32 steps)
{
    while (steps--)
        JadeQuestNpcs_OnStep();
}

static void GiveEgg(u32 slot, u32 cycles)
{
    CreateEgg(&gParties[B_TRAINER_PLAYER][slot], SPECIES_TORCHIC, FALSE);
    SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_FRIENDSHIP, &cycles);
    CalculatePlayerPartyCount();
}

TEST("Bigger MAGIKARP: the fisherman judges the shown Magikarp by its stored size (G19-i)")
{
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_MAGIKARP, 10;
        givemon SPECIES_GOLDEEN, 10;
    );
    gSpecialVar_0x8004 = 0;
    SetShiny(0, FALSE);
    SetSize(0, JADE_SIZE_M);
    EXPECT_EQ(JadeKarp_CheckShown(), KARP_SMALLER);
    SetSize(0, JADE_SIZE_S);
    EXPECT_EQ(JadeKarp_CheckShown(), KARP_SMALLER);
    SetSize(0, JADE_SIZE_L);
    EXPECT_EQ(JadeKarp_CheckShown(), KARP_SAME);
    SetSize(0, JADE_SIZE_XL);
    EXPECT_EQ(JadeKarp_CheckShown(), KARP_BIGGER);
    SetShiny(0, TRUE);
    EXPECT_EQ(JadeKarp_CheckShown(), KARP_SHINY_BIGGER);
    SetSize(0, JADE_SIZE_L);
    EXPECT_EQ(JadeKarp_CheckShown(), KARP_SAME); // shiny but not bigger: no offer
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(JadeKarp_CheckShown(), KARP_NOT_KARP);
}

TEST("Bigger MAGIKARP: the fisherman's Feebas is shiny, Modest and XL (G19-i)")
{
    struct Pokemon *feebas = &gParties[B_TRAINER_OPPONENT_A][0];

    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_MAGIKARP, 25;);
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8005 = INGAME_TRADE_JADE_FEEBAS;
    CreateInGameTradePokemon();
    EXPECT_EQ(GetMonData(feebas, MON_DATA_SPECIES), SPECIES_FEEBAS);
    EXPECT_EQ(GetMonData(feebas, MON_DATA_IS_SHINY), TRUE);
    EXPECT_EQ(GetMonData(feebas, MON_DATA_LEVEL), 25);
    EXPECT_EQ(GetNature(feebas), NATURE_MODEST);
    EXPECT_EQ(GetMonData(feebas, MON_DATA_JADE_SIZE), JADE_SIZE_XL);
}

TEST("Hot Delivery: 200 steps after the 4th badge and a first Day-Care stay, the man asks (G19-i)")
{
    ResetDaycare();
    FlagSet(FLAG_BADGE01_GET);
    FlagSet(FLAG_BADGE02_GET);
    FlagSet(FLAG_BADGE03_GET);
    Walk(300);
    EXPECT_EQ(VarGet(VAR_JADE_HOT_DELIVERY_STEPS), 0); // nothing ever left at the Day-Care
    FlagSet(FLAG_JADE_DAYCARE_DEPOSITED);
    Walk(300);
    EXPECT_EQ(VarGet(VAR_JADE_HOT_DELIVERY_STEPS), 0); // 3 badges
    FlagSet(FLAG_BADGE04_GET);
    Walk(199);
    EXPECT_EQ(JadeDaycare_HotDeliveryState(), HOT_DELIVERY_NOT_YET);
    EXPECT_EQ(JadeDaycare_ManOut(), FALSE);
    Walk(1);
    EXPECT_EQ(JadeDaycare_HotDeliveryState(), HOT_DELIVERY_REQUEST);
    EXPECT_EQ(JadeDaycare_ManOut(), TRUE);
    Walk(50);
    EXPECT_EQ(VarGet(VAR_JADE_HOT_DELIVERY_STEPS), HOT_DELIVERY_STEPS);
    JadeQuests_Complete(QUEST_A_HOT_DELIVERY);
    EXPECT_EQ(JadeDaycare_HotDeliveryState(), HOT_DELIVERY_SERVICE);
    EXPECT_EQ(JadeDaycare_ManOut(), FALSE); // no hatched egg waiting
}

TEST("Hot Delivery: he takes only a warm Pokémon, never the last one, and gives its item back (G19-i)")
{
    u32 abilityNum = 1; // Jade's Slugma: Earth Eater, Flame Body (G6)

    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_SLUGMA, 20, item=ITEM_CHARCOAL;
        givemon SPECIES_ZIGZAGOON, 20;
    );
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_ABILITY_NUM, &abilityNum);
    ASSUME(GetMonAbility(&gParties[B_TRAINER_PLAYER][0]) == ABILITY_FLAME_BODY);
    RemoveBagItem(ITEM_CHARCOAL, CountTotalItemQuantityInBag(ITEM_CHARCOAL));
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(JadeDaycare_CheckWarmMon(), WARM_MON_NO);
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(JadeDaycare_CheckWarmMon(), WARM_MON_YES);
    EXPECT_EQ(JadeDaycare_TakeWarmMon(), ITEM_CHARCOAL);
    EXPECT(CheckBagHasItem(ITEM_CHARCOAL, 1));
    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_ZIGZAGOON);

    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_SLUGMA, 20;);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_ABILITY_NUM, &abilityNum);
    GiveEgg(1, 5);
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(JadeDaycare_CheckWarmMon(), WARM_MON_LAST);
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(JadeDaycare_CheckWarmMon(), WARM_MON_EGG);
}

TEST("Hot Delivery: incubated eggs hatch as the player walks, at the Incubator's speed (G19-i)")
{
    u32 cycle = Daycare_GetEggCycleLength();

    ResetDaycare();
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_ZIGZAGOON, 20;);
    GiveEgg(1, 3);
    GiveEgg(2, 10);
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(JadeDaycare_LeaveEgg(), LEAVE_EGG_NOT_EGG);
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(JadeDaycare_LeaveEgg(), LEAVE_EGG_DONE);
    EXPECT_EQ(CalculatePlayerPartyCount(), 2); // the other egg moved up to slot 1
    EXPECT_EQ(JadeDaycare_CountIncubated(FALSE), 1);

    Walk(cycle);
    EXPECT_EQ(GetBoxMonData(&gPokemonStoragePtr->jadeIncubator.eggs[0], MON_DATA_FRIENDSHIP), 1);
    EXPECT_EQ(JadeDaycare_CountIncubated(TRUE), 0);
    Walk(cycle);
    EXPECT_EQ(JadeDaycare_CountIncubated(TRUE), 1);
    JadeQuests_Complete(QUEST_A_HOT_DELIVERY);
    EXPECT_EQ(JadeDaycare_ManOut(), TRUE); // out with the hatched egg

    // The party's egg goes in too; then the hatched one comes back for the hatching scene, the other free (no warming yet).
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(JadeDaycare_LeaveEgg(), LEAVE_EGG_DONE);
    EXPECT_EQ(JadeDaycare_TakeHatched(), TRUE);
    EXPECT_EQ(gSpecialVar_0x8004, 1);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_IS_EGG), TRUE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FRIENDSHIP), 0);
    EXPECT_EQ(JadeDaycare_TakeHatched(), FALSE);
    SetMoney(&gSaveBlock1Ptr->money, 0);
    gSpecialVar_0x8005 = 0;
    EXPECT_EQ(JadeDaycare_NextUnhatched(), 1);
    EXPECT_EQ(gSpecialVar_0x8006, 0);
    EXPECT_EQ(JadeDaycare_TakeUnhatched(), RETURN_EGG_DONE);
    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(JadeDaycare_CountIncubated(FALSE), 0);
    gSpecialVar_0x8005 = 0;
    EXPECT_EQ(JadeDaycare_NextUnhatched(), JADE_INCUBATOR_SLOTS);
}

TEST("Hot Delivery: an egg taken back before it hatches costs its share of the warming, of 1000, up to the next 50 (G19-i)")
{
    u32 cycle = Daycare_GetEggCycleLength(), percent;

    ResetDaycare();
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_ZIGZAGOON, 20;);
    GiveEgg(1, 7);
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(JadeDaycare_LeaveEgg(), LEAVE_EGG_DONE);
    EXPECT_EQ(JadeDaycare_UnhatchedFee(0, &percent), 0);
    EXPECT_EQ(percent, 0);

    Walk(cycle); // 2 of its 7 cycles done: 285.7 -> 300
    EXPECT_EQ(JadeDaycare_UnhatchedFee(0, &percent), 300);
    EXPECT_EQ(percent, 29);
    Walk(cycle); // 4 of 7: 571.4 -> 600
    EXPECT_EQ(JadeDaycare_UnhatchedFee(0, &percent), 600);

    SetMoney(&gSaveBlock1Ptr->money, 599);
    gSpecialVar_0x8005 = 0;
    EXPECT_EQ(JadeDaycare_NextUnhatched(), 0);
    EXPECT_EQ(gSpecialVar_0x8006, 600);
    EXPECT_EQ(JadeDaycare_TakeUnhatched(), RETURN_EGG_NO_MONEY);
    EXPECT_EQ(JadeDaycare_CountIncubated(FALSE), 1);
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    EXPECT_EQ(JadeDaycare_TakeUnhatched(), RETURN_EGG_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 400);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FRIENDSHIP), 3);
    EXPECT_EQ(JadeDaycare_CountIncubated(FALSE), 0);
}

TEST("Hot Delivery: the Incubator in the bag hatches party eggs as Flame Body does (G19-i)")
{
    u32 cycle = Daycare_GetEggCycleLength(), i;

    ResetDaycare();
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_ZIGZAGOON, 20;);
    GiveEgg(1, 10);
    for (i = 0; i < cycle; i++)
        ShouldEggHatch();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FRIENDSHIP), 9);
    AddBagItem(ITEM_INCUBATOR, 1);
    for (i = 0; i < cycle; i++)
        ShouldEggHatch();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FRIENDSHIP), 7);
    RemoveBagItem(ITEM_INCUBATOR, 1);
}

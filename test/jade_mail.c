#include "global.h"
#include "event_data.h"
#include "item.h"
#include "item_icon.h"
#include "jade_champion.h"
#include "jade_mail.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_mail.h"
#include "constants/jade_theta.h"
#include "constants/vars.h"
#include "test/test.h"

// Project Jade (G22): Mail delivery's rolls and gift picking (src/jade_mail.c). The gift lists are the tests' own.

static const struct JadeMailGift sGifts[] =
{
    {.item = ITEM_POTION, .amount = 1, .odds = 50, .slot = 0, .sender = JADE_MAIL_SENDER_MOM},
    {.item = ITEM_RARE_CANDY, .amount = 1, .odds = 20, .slot = 1, .once = TRUE, .sender = JADE_MAIL_SENDER_MOM},
    {.item = ITEM_NUGGET, .amount = 1, .odds = 30, .slot = 9, .flag = FLAG_BADGE03_GET, .sender = JADE_MAIL_SENDER_MOM},
    {.item = ITEM_POKE_BALL, .amount = 1, .odds = 100, .slot = 10, .sender = JADE_MAIL_SENDER_DAD},
};

#define CHAMPION(name) (JADE_MAIL_SENDER_CHAMPION + JADE_CHAMP_##name)
#define ANY(who) {.item = ITEM_POTION, .amount = 1, .odds = 100, .sender = who}

// One gift from everyone, so that only the meetings decide who can send.
static const struct JadeMailGift sEveryone[] =
{
    ANY(JADE_MAIL_SENDER_MOM), ANY(JADE_MAIL_SENDER_DAD), ANY(JADE_MAIL_SENDER_BIRCH), ANY(JADE_MAIL_SENDER_RIVAL),
    ANY(JADE_MAIL_SENDER_WALLY), ANY(JADE_MAIL_SENDER_DEVON),
    ANY(CHAMPION(WALLACE)), ANY(CHAMPION(LISIA)), ANY(CHAMPION(SCOTT)), ANY(CHAMPION(VITO)), ANY(CHAMPION(WALLY)),
    ANY(CHAMPION(RED)), ANY(CHAMPION(LEAF)), ANY(CHAMPION(BLUE)), ANY(CHAMPION(STEVEN)), ANY(CHAMPION(SIDNEY)),
    ANY(CHAMPION(PHOEBE)), ANY(CHAMPION(GLACIA)), ANY(CHAMPION(DRAKE)), ANY(CHAMPION(DRAKE_ORANGE)),
};

static void ResetMail(void)
{
    memset(gSaveBlock3Ptr->jadeMailGiven, 0, sizeof(gSaveBlock3Ptr->jadeMailGiven));
    FlagClear(FLAG_BADGE03_GET);
    FlagClear(FLAG_JADE_MAIL_BOX);
    FlagClear(FLAG_RECEIVED_POKENAV);
    FlagClear(FLAG_DELIVERED_STEVEN_LETTER);
    FlagClear(FLAG_WALLACE_GOES_TO_SKY_PILLAR);
    FlagClear(FLAG_JADE_CHAMPION_ONCE);
    VarSet(VAR_PETALBURG_GYM_STATE, 0);
    VarSet(VAR_JADE_CHAMPIONS_MET, 0);
    VarSet(VAR_JADE_MAIL_STEPS, 0);
    VarSet(VAR_JADE_MAIL_PENDING, 0);
}

// How many of `rolls` rolls each sender gets.
static void CountSenders(u16 *counts, u32 rolls)
{
    u32 i;

    memset(counts, 0, (JADE_MAIL_SENDER_COUNT + 1) * sizeof(u16));
    for (i = 0; i < rolls; i++)
        counts[JadeMail_PickSender(sEveryone, ARRAY_COUNT(sEveryone), i)]++;
}

TEST("Mail: a sender's gifts are picked by their odds, those that can't come yet left out (G22)")
{
    u32 i, potions = 0, candies = 0;

    ResetMail();
    for (i = 0; i < 70; i++) // the Nugget waits for badge 3: 50 + 20 left
    {
        const struct JadeMailGift *gift = JadeMail_PickGift(sGifts, ARRAY_COUNT(sGifts), JADE_MAIL_SENDER_MOM, i);
        EXPECT(gift != NULL);
        potions += gift->item == ITEM_POTION;
        candies += gift->item == ITEM_RARE_CANDY;
    }
    EXPECT_EQ(potions, 50);
    EXPECT_EQ(candies, 20);

    FlagSet(FLAG_BADGE03_GET);
    EXPECT_EQ(JadeMail_PickGift(sGifts, ARRAY_COUNT(sGifts), JADE_MAIL_SENDER_MOM, 70)->item, ITEM_NUGGET);
    EXPECT_EQ(JadeMail_PickGift(sGifts, ARRAY_COUNT(sGifts), JADE_MAIL_SENDER_MOM, 99)->item, ITEM_NUGGET);
    EXPECT_EQ(JadeMail_PickGift(sGifts, ARRAY_COUNT(sGifts), JADE_MAIL_SENDER_DAD, 99)->item, ITEM_POKE_BALL);
    ResetMail();
}

TEST("Mail: a once-only gift doesn't come again, and no gift left means no delivery (G22)")
{
    u32 i;

    ResetMail();
    EXPECT(!JadeMail_WasGiven(1));
    JadeMail_SetGiven(1);
    EXPECT(JadeMail_WasGiven(1));
    EXPECT(!JadeMail_WasGiven(0));
    EXPECT(!JadeMail_WasGiven(9));
    for (i = 0; i < 100; i++)
        EXPECT_EQ(JadeMail_PickGift(sGifts, ARRAY_COUNT(sGifts), JADE_MAIL_SENDER_MOM, i)->item, ITEM_POTION);
    EXPECT(JadeMail_PickGift(&sGifts[1], 1, JADE_MAIL_SENDER_MOM, 0) == NULL);
    EXPECT_EQ(JadeMail_PickSender(&sGifts[1], 1, 0), JADE_MAIL_SENDER_COUNT);
    EXPECT_EQ(JadeMail_PickSender(sGifts, 0, 0), JADE_MAIL_SENDER_COUNT);
    EXPECT(JadeMail_PickGift(sGifts, ARRAY_COUNT(sGifts), JADE_MAIL_SENDER_COUNT, 0) == NULL);
    ResetMail();
}

TEST("Mail: before the first title, senders have their fixed odds once met (G22-c)")
{
    u16 counts[JADE_MAIL_SENDER_COUNT + 1];

    ResetMail();
    CountSenders(counts, 49); // only Mom, Prof. Birch and the rival: 30 + 5 + 14
    EXPECT_EQ(counts[JADE_MAIL_SENDER_MOM], 30);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_BIRCH], 5);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_RIVAL], 14);

    VarSet(VAR_PETALBURG_GYM_STATE, 1);
    FlagSet(FLAG_RECEIVED_POKENAV);
    FlagSet(FLAG_DELIVERED_STEVEN_LETTER);
    FlagSet(FLAG_WALLACE_GOES_TO_SKY_PILLAR); // met, but he only sends after the first title
    CountSenders(counts, 100);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_MOM], 30);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_DAD], 15);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_BIRCH], 5);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_RIVAL], 14);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_WALLY], 12);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_DEVON], 12);
    EXPECT_EQ(counts[CHAMPION(STEVEN)], 12);
    ResetMail();
}

TEST("Mail: after the first title, the champions met share 20% evenly, Wally apart (G22-c)")
{
    u16 counts[JADE_MAIL_SENDER_COUNT + 1];

    ResetMail();
    VarSet(VAR_PETALBURG_GYM_STATE, 1);
    FlagSet(FLAG_RECEIVED_POKENAV);
    FlagSet(FLAG_DELIVERED_STEVEN_LETTER);
    FlagSet(FLAG_JADE_CHAMPION_ONCE); // the Elite Four are met with it
    CountSenders(counts, 500);        // 5 champions: each gets one round of 100
    EXPECT_EQ(counts[JADE_MAIL_SENDER_MOM], 150);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_DAD], 75);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_BIRCH], 25);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_RIVAL], 50);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_WALLY], 50);
    EXPECT_EQ(counts[JADE_MAIL_SENDER_DEVON], 50);
    EXPECT_EQ(counts[CHAMPION(STEVEN)], 20);
    EXPECT_EQ(counts[CHAMPION(SIDNEY)], 20);
    EXPECT_EQ(counts[CHAMPION(DRAKE)], 20);
    EXPECT_EQ(counts[CHAMPION(WALLY)], 0);
    EXPECT_EQ(counts[CHAMPION(RED)], 0);
    ResetMail();
}

TEST("Mail: a champion counts as met once faced in the champion room (G22-c)")
{
    u32 champion = VarGet(VAR_JADE_CHAMPION);

    ResetMail();
    EXPECT(!JadeMail_HasMetSender(CHAMPION(RED)));
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_RED); // a waiting challenger is not met yet
    EXPECT(!JadeMail_HasMetSender(CHAMPION(RED)));
    JadeChampion_SetupChampionRoom();
    EXPECT(JadeMail_HasMetSender(CHAMPION(RED)));
    EXPECT(!JadeMail_HasMetSender(CHAMPION(BLUE)));
    EXPECT(!JadeMail_HasMetSender(CHAMPION(NONE)));
    VarSet(VAR_JADE_CHAMPION, champion);
    ResetMail();
}

TEST("Mail: steps count only with the Mail Box, up to the roll (G22)")
{
    ResetMail();
    EXPECT(JadeMail_GetStepScript() == NULL);
    EXPECT_EQ(VarGet(VAR_JADE_MAIL_STEPS), 0);
    FlagSet(FLAG_JADE_MAIL_BOX);
    EXPECT(JadeMail_GetStepScript() == NULL);
    EXPECT_EQ(VarGet(VAR_JADE_MAIL_STEPS), 1);
    ResetMail();
}

TEST("Mail: a gift that left the list is dropped, not delivered (G22)")
{
    ResetMail();
    FlagSet(FLAG_JADE_MAIL_BOX);
    VarSet(VAR_JADE_MAIL_STEPS, JADE_MAIL_ROLL_STEPS);
    VarSet(VAR_JADE_MAIL_PENDING, JADE_MAIL_MAX_GIFTS + 1); // no gift can have this slot
    EXPECT(JadeMail_GetStepScript() == NULL);
    EXPECT_EQ(VarGet(VAR_JADE_MAIL_PENDING), 0);
    EXPECT_EQ(VarGet(VAR_JADE_MAIL_STEPS), 0);
    ResetMail();
}

TEST("Mail: a once-only gift is marked and the count restarts after a delivery; a full Bag brings it back sooner (G22)")
{
    ResetMail();
    VarSet(VAR_JADE_MAIL_PENDING, JADE_MAIL_TEST_SLOT + 1);
    JadeMail_PostponeDelivery();
    EXPECT_EQ(VarGet(VAR_JADE_MAIL_PENDING), JADE_MAIL_TEST_SLOT + 1);
    EXPECT_EQ(VarGet(VAR_JADE_MAIL_STEPS), JADE_MAIL_ROLL_STEPS - JADE_MAIL_RETRY_STEPS);
    JadeMail_FinishDelivery();
    EXPECT_EQ(VarGet(VAR_JADE_MAIL_PENDING), 0);
    EXPECT_EQ(VarGet(VAR_JADE_MAIL_STEPS), 0);
    ResetMail();
}

TEST("Mail: a berry stack that is full counts as a full Bag (G22)")
{
    ClearBag();
    gSpecialVar_0x8004 = ITEM_ORAN_BERRY;
    gSpecialVar_0x8005 = 3;
    JadeMail_CheckBagSpace();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT(!CheckBagHasItem(ITEM_ORAN_BERRY, 1));    // only a check: nothing was added
    AddBagItem(ITEM_ORAN_BERRY, MAX_BAG_ITEM_CAPACITY - 1);
    JadeMail_CheckBagSpace();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT(CheckBagHasItem(ITEM_ORAN_BERRY, MAX_BAG_ITEM_CAPACITY - 1));
    ClearBag();
}

TEST("Mail: a gift for after the Theta chapter waits for its end, then comes once (G22-d)")
{
    static const struct JadeMailGift gift[] =
    {
        {.item = ITEM_GARDEVOIRITE, .amount = 1, .odds = 100, .slot = 153, .flag = JADE_MAIL_AFTER_THETA, .once = TRUE, .sender = JADE_MAIL_SENDER_MOM},
    };
    u32 stage;

    ResetMail();
    for (stage = JADE_THETA_NONE; stage <= JADE_THETA_RAYQUAZA_DONE; stage++)
    {
        VarSet(VAR_JADE_THETA, stage);
        EXPECT_EQ(JadeMail_PickGift(gift, 1, JADE_MAIL_SENDER_MOM, 0) != NULL, stage >= JADE_THETA_DONE);
    }
    JadeMail_SetGiven(153);
    EXPECT(JadeMail_PickGift(gift, 1, JADE_MAIL_SENDER_MOM, 0) == NULL);
    VarSet(VAR_JADE_THETA, JADE_THETA_NONE);
    ResetMail();
}

TEST("The Mail Box is a key item with its own icon (G22)")
{
    EXPECT_EQ(GetItemPocket(ITEM_MAIL_BOX), POCKET_KEY_ITEMS);
    EXPECT_EQ(GetItemImportance(ITEM_MAIL_BOX), 1);
    EXPECT(GetItemIconPic(ITEM_MAIL_BOX) != GetItemIconPic(ITEM_SPACE_SUIT));
}

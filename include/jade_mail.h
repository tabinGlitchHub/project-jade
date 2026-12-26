#ifndef GUARD_JADE_MAIL_H
#define GUARD_JADE_MAIL_H

// Project Jade (G22): Mail delivery. With Mom's Mail Box, every JADE_MAIL_ROLL_STEPS steps a roll may send a Delibird
// with a present. src/jade_mail.c, data/scripts/jade_mail.inc, jade/docs/flows/98-mail-delivery.md.
// The gifts are src/data/jade_mail_gifts.h, written by `jade.py mail apply` from the page `jade.py mail`.

struct JadeMailSender
{
    const u8 *name;
    u8 oddsBefore;      // %, until the player first becomes champion
    u8 oddsAfter;       // %, from then on; the champions have 0 here and share JADE_MAIL_CHAMPION_ODDS
};

struct JadeMailGift
{
    const u8 *message;  // NULL: none
    u16 item;
    u16 slot;           // its bit in SaveBlock3's jadeMailGiven, and VAR_JADE_MAIL_PENDING - 1
    u16 flag;           // it can come once this flag is set; 0 = from the start, or JADE_MAIL_AFTER_THETA
    u8 amount;
    u8 odds;            // the page's percentage: its weight among its sender's gifts that can come now
    u8 sender;          // JADE_MAIL_SENDER_*
    bool8 once;
};

const u8 *JadeMail_GetStepScript(void);
bool32 JadeMail_HasMetSender(u32 sender);
u32 JadeMail_PickSender(const struct JadeMailGift *gifts, u32 count, u32 random);
const struct JadeMailGift *JadeMail_PickGift(const struct JadeMailGift *gifts, u32 count, u32 sender, u32 random);
bool32 JadeMail_WasGiven(u32 slot);
void JadeMail_SetGiven(u32 slot);

// specials
void JadeMail_PrepareDelivery(void);
void JadeMail_CheckBagSpace(void);
void JadeMail_BufferSender(void);
void JadeMail_BufferMessage(void);
void JadeMail_FinishDelivery(void);
void JadeMail_PostponeDelivery(void);
void JadeMail_DelibirdArrive(void);
void JadeMail_DelibirdHandOver(void);
void JadeMail_DelibirdLeave(void);

#endif // GUARD_JADE_MAIL_H

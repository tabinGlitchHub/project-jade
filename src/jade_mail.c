// Project Jade (G22): Mail delivery. See include/jade_mail.h and jade/docs/flows/98-mail-delivery.md.

#include "global.h"
#include "jade_journey.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "follower_npc.h"
#include "item.h"
#include "jade_champion.h"
#include "jade_dev.h"
#include "jade_hm.h"
#include "jade_mail.h"
#include "overworld.h"
#include "random.h"
#include "safari_zone.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "trig.h"
#include "config/dexnav.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/jade_mail.h"
#include "constants/jade_theta.h"
#include "constants/map_types.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/vars.h"

#include "data/jade_mail_gifts.h"

extern const u8 JadeMail_EventScript_Delivery[];

static const struct JadeMailGift sTestGift =
{
    .sender = JADE_MAIL_SENDER_MOM,
    .message = COMPOUND_STRING("“This is a test present.\nEat well, honey!”"),
    .item = ITEM_ORAN_BERRY,
    .amount = 3,
    .odds = 100,
    .slot = JADE_MAIL_TEST_SLOT,
};

// ---------------------------------------------------------------------------------------------------------------
// Rolls and gifts

static bool32 IsMailTestBoot(void)
{
    return JadeDev_IsBootRom() && gJadeDevBootMode == JADE_DEV_BOOT_MAIL;
}

bool32 JadeMail_WasGiven(u32 slot)
{
    if (slot >= JADE_MAIL_MAX_GIFTS)
        return FALSE;
    return (gSaveBlock3Ptr->jadeMailGiven[slot / 8] >> (slot % 8)) & 1;
}

void JadeMail_SetGiven(u32 slot)
{
    if (slot < JADE_MAIL_MAX_GIFTS)
        gSaveBlock3Ptr->jadeMailGiven[slot / 8] |= 1 << (slot % 8);
}

static bool32 CanGiftCome(const struct JadeMailGift *gift)
{
    if (gift->odds == 0 || (gift->once && JadeMail_WasGiven(gift->slot)))
        return FALSE;
    if (gift->flag == JADE_MAIL_AFTER_THETA)
        return VarGet(VAR_JADE_THETA) >= JADE_THETA_DONE;
    return gift->flag == 0 || FlagGet(gift->flag);
}

// A sender joins once the player has met them in the story. Mom, Prof. Birch and the rival come before the Mail Box.
bool32 JadeMail_HasMetSender(u32 sender)
{
    switch (sender)
    {
    case JADE_MAIL_SENDER_MOM:
    case JADE_MAIL_SENDER_BIRCH:
    case JADE_MAIL_SENDER_RIVAL:
        return TRUE;
    case JADE_MAIL_SENDER_DAD:
    case JADE_MAIL_SENDER_WALLY:
        return VarGet(VAR_PETALBURG_GYM_STATE) != 0; // both in the scene at Petalburg's Gym
    case JADE_MAIL_SENDER_DEVON:
        return FlagGet(FLAG_RECEIVED_POKENAV);       // Mr. Stone
    default:
        return sender > JADE_MAIL_SENDER_CHAMPION && JadeChampion_HasMet(sender - JADE_MAIL_SENDER_CHAMPION);
    }
}

// The sender's share of the deliveries, champions apart. Until the player is champion Steven has one of his own.
static u32 GetSenderOdds(u32 sender)
{
    return FlagGet(FLAG_JADE_CHAMPION_ONCE) ? sJadeMailSenders[sender].oddsAfter : sJadeMailSenders[sender].oddsBefore;
}

static bool32 CanSend(const struct JadeMailGift *gifts, u32 count, u32 sender)
{
    u32 i;

    if (!JadeMail_HasMetSender(sender))
        return FALSE;
    for (i = 0; i < count; i++)
    {
        if (gifts[i].sender == sender && CanGiftCome(&gifts[i]))
            return TRUE;
    }
    return FALSE;
}

// Who sends the next present, by the senders' fixed odds. Those the player hasn't met, or with nothing to send now,
// leave their share to the others in proportion. After the first title the champions met share one slice evenly;
// Wally is not among them, since he has his own. JADE_MAIL_SENDER_COUNT: nobody.
u32 JadeMail_PickSender(const struct JadeMailGift *gifts, u32 count, u32 random)
{
    u8 odds[JADE_MAIL_SENDER_COUNT];
    u8 champions[JADE_CHAMP_COUNT];
    u32 i, roll, total = 0, championCount = 0;
    bool32 after = FlagGet(FLAG_JADE_CHAMPION_ONCE);

    for (i = 0; i < JADE_MAIL_SENDER_COUNT; i++)
    {
        odds[i] = 0;
        if (!CanSend(gifts, count, i))
            continue;
        if (after && i > JADE_MAIL_SENDER_CHAMPION)
        {
            if (i != JADE_MAIL_SENDER_CHAMPION + JADE_CHAMP_WALLY)
                champions[championCount++] = i;
            continue;
        }
        odds[i] = GetSenderOdds(i);
        total += odds[i];
    }
    if (championCount != 0)
        total += JADE_MAIL_CHAMPION_ODDS;
    if (total == 0)
        return JADE_MAIL_SENDER_COUNT;

    roll = random % total;
    for (i = 0; i < JADE_MAIL_SENDER_COUNT; i++)
    {
        if (roll < odds[i])
            return i;
        roll -= odds[i];
    }
    return champions[(random / total) % championCount];
}

// One of the sender's gifts that can come now, by their odds. They add up to 100 per sender on the page; while some
// can't come, the others share the whole in the same proportions. NULL: none can come.
const struct JadeMailGift *JadeMail_PickGift(const struct JadeMailGift *gifts, u32 count, u32 sender, u32 random)
{
    u32 i, total = 0;

    for (i = 0; i < count; i++)
    {
        if (gifts[i].sender == sender && CanGiftCome(&gifts[i]))
            total += gifts[i].odds;
    }
    if (total == 0)
        return NULL;

    random %= total;
    for (i = 0; i < count; i++)
    {
        if (gifts[i].sender != sender || !CanGiftCome(&gifts[i]))
            continue;
        if (random < gifts[i].odds)
            return &gifts[i];
        random -= gifts[i].odds;
    }
    return NULL;
}

static const struct JadeMailGift *RollGift(void)
{
    u32 sender = JadeMail_PickSender(sJadeMailGifts, JADE_MAIL_GIFT_COUNT, Random());

    return JadeMail_PickGift(sJadeMailGifts, JADE_MAIL_GIFT_COUNT, sender, Random());
}

// The gift on its way. NULL when there is none, or when it left the list after this save was made.
static const struct JadeMailGift *GetPendingGift(void)
{
    u32 i, pending = VarGet(VAR_JADE_MAIL_PENDING);

    if (pending == 0)
        return NULL;
    if (pending - 1 == JADE_MAIL_TEST_SLOT)
        return &sTestGift;
    for (i = 0; i < JADE_MAIL_GIFT_COUNT; i++)
    {
        if (sJadeMailGifts[i].slot == pending - 1)
            return &sJadeMailGifts[i];
    }
    return NULL;
}

// On foot, under the open sky, with nothing else going on.
static bool32 CanDeliverHere(void)
{
    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
        break;
    default:
        return FALSE;
    }
    return !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_BIKE | PLAYER_AVATAR_FLAG_SURFING | PLAYER_AVATAR_FLAG_UNDERWATER)
        && !FlagGet(DN_FLAG_SEARCHING)
        && !GetSafariZoneFlag()
        && !PlayerHasFollowerNPC();
}

// Every step, after the story's calls (TryStartStepCountScript). Steps count everywhere; a present that is on its way
// waits until the player is where Delibird can land.
const u8 *JadeMail_GetStepScript(void)
{
    u32 steps, limit = JADE_MAIL_ROLL_STEPS, chance = JADE_MAIL_ROLL_CHANCE;
    const struct JadeMailGift *gift;

    if (!FlagGet(FLAG_JADE_MAIL_BOX))
        return NULL;
    if (IsMailTestBoot())
    {
        limit = 10;
        chance = 100;
    }

    steps = VarGet(VAR_JADE_MAIL_STEPS);
    if (steps < limit)
        VarSet(VAR_JADE_MAIL_STEPS, ++steps);
    if (steps < limit)
        return NULL;

    if (VarGet(VAR_JADE_MAIL_PENDING) == 0)
    {
        gift = NULL;
        if (Random() % 100 < chance)
            gift = RollGift();
        if (gift == NULL && IsMailTestBoot())
            gift = &sTestGift;
        if (gift == NULL)
        {
            VarSet(VAR_JADE_MAIL_STEPS, 0);
            return NULL;
        }
        VarSet(VAR_JADE_MAIL_PENDING, gift->slot + 1);
    }
    else if (GetPendingGift() == NULL)
    {
        VarSet(VAR_JADE_MAIL_PENDING, 0);
        VarSet(VAR_JADE_MAIL_STEPS, 0);
        return NULL;
    }

    return CanDeliverHere() ? JadeMail_EventScript_Delivery : NULL;
}

// ---------------------------------------------------------------------------------------------------------------
// The script's specials

// VAR_0x8004, VAR_0x8005 = item and amount (a TM the player has becomes a Rare Candy first, so the Bag check is
// about what is really given). VAR_RESULT = the following Pokémon stands where Delibird lands.
void JadeMail_PrepareDelivery(void)
{
    JadeJourney_OnMailDelivered(); // Project Jade (goal 33)
    const struct JadeMailGift *gift = GetPendingGift();
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct ObjectEvent *follower = GetFollowerObject();

    gSpecialVar_0x8000 = gift->item;
    gSpecialVar_0x8001 = gift->amount;
    JadeBag_ConvertOwnedTm();
    gSpecialVar_0x8004 = gSpecialVar_0x8000;
    gSpecialVar_0x8005 = gSpecialVar_0x8001;
    gSpecialVar_Result = follower != NULL && !follower->invisible
                      && follower->currentCoords.x == player->currentCoords.x
                      && follower->currentCoords.y == player->currentCoords.y - 1;
}

// VAR_RESULT = the item really fits. CheckBagHasSpace also counts empty slots a second stack could take, which the
// Berries pocket doesn't allow, so this adds the item and takes it out again.
void JadeMail_CheckBagSpace(void)
{
    gSpecialVar_Result = AddBagItem(gSpecialVar_0x8004, gSpecialVar_0x8005);
    if (gSpecialVar_Result)
        RemoveBagItem(gSpecialVar_0x8004, gSpecialVar_0x8005);
}

void JadeMail_BufferSender(void)
{
    StringExpandPlaceholders(gStringVar1, sJadeMailSenders[GetPendingGift()->sender].name);
}

// VAR_RESULT = the gift has a message; it is in gStringVar4.
void JadeMail_BufferMessage(void)
{
    const u8 *message = GetPendingGift()->message;

    gSpecialVar_Result = message != NULL;
    if (message != NULL)
        StringExpandPlaceholders(gStringVar4, message);
}

void JadeMail_FinishDelivery(void)
{
    const struct JadeMailGift *gift = GetPendingGift();

    if (gift->once)
        JadeMail_SetGiven(gift->slot);
    VarSet(VAR_JADE_MAIL_PENDING, 0);
    VarSet(VAR_JADE_MAIL_STEPS, 0);
}

// The Bag was full: the same present comes back a little later.
void JadeMail_PostponeDelivery(void)
{
    VarSet(VAR_JADE_MAIL_STEPS, JADE_MAIL_ROLL_STEPS - JADE_MAIL_RETRY_STEPS);
}

// ---------------------------------------------------------------------------------------------------------------
// Delibird: a sprite of its own, not an object, so it can fly over anything. It comes from the top of the screen,
// hovers over the tile north of the player, and leaves the same way. Each special ends its waitstate when done.

#define ARRIVE_FRAMES    64
#define HAND_OVER_FRAMES 24
#define LEAVE_FRAMES     48
#define OFFSCREEN_Y      (-24)
#define PRESENT_BELOW    12     // the present hangs this far below Delibird's centre
#define HOVER_ABOVE      32     // Delibird's centre above the player's: clear of the head, present included
#define TAG_JADE_PRESENT 0x4A4D

#define sTimer  data[0]
#define sFromX  data[1]
#define sFromY  data[2]
#define sToX    data[3]
#define sToY    data[4]

static EWRAM_DATA u8 sDelibirdSpriteId = 0;
static EWRAM_DATA u8 sPresentSpriteId = 0;

static const u32 sPresentGfx[] = INCGFX_U32("graphics/jade/mail/present.png", ".4bpp");
static const u16 sPresentPal[] = INCGFX_U16("graphics/jade/mail/present.png", ".gbapal");

static const struct SpritePalette sPresentPalette = {sPresentPal, TAG_JADE_PRESENT};

static const struct OamData sPresentOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1,
};

static const struct SpriteFrameImage sPresentImages[] = {{sPresentGfx, sizeof(sPresentGfx)}};

// The frame command is what copies the picture to VRAM.
static const union AnimCmd sPresentAnim[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd *const sPresentAnims[] = {sPresentAnim};

static const struct SpriteTemplate sPresentTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_JADE_PRESENT,
    .oam = &sPresentOam,
    .anims = sPresentAnims,
    .images = sPresentImages,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static void GetPlayerScreenPos(s32 *x, s32 *y)
{
    struct Sprite *player = &gSprites[gPlayerAvatar.spriteId];

    *x = player->x + player->x2;
    *y = player->y + player->y2;
    if (player->coordOffsetEnabled)
    {
        *x += gSpriteCoordOffsetX;
        *y += gSpriteCoordOffsetY;
    }
}

static void DestroyMailSprite(u8 *spriteId)
{
    if (*spriteId != MAX_SPRITES)
    {
        u32 paletteNum = gSprites[*spriteId].oam.paletteNum;

        DestroySprite(&gSprites[*spriteId]);
        FieldEffectFreePaletteIfUnused(paletteNum);
        *spriteId = MAX_SPRITES;
    }
}

static void CarryPresent(struct Sprite *delibird)
{
    if (sPresentSpriteId != MAX_SPRITES)
    {
        gSprites[sPresentSpriteId].x = delibird->x + delibird->x2;
        gSprites[sPresentSpriteId].y = delibird->y + delibird->y2 + PRESENT_BELOW;
    }
}

static void SpriteCB_DelibirdHover(struct Sprite *sprite)
{
    sprite->sTimer = (sprite->sTimer + 4) & 0xFF;
    sprite->y2 = Sin(sprite->sTimer, 2);
}

static void SpriteCB_DelibirdArrive(struct Sprite *sprite)
{
    s32 left = ARRIVE_FRAMES - ++sprite->sTimer;

    // Fast at the top, braking as it lands, swaying less and less.
    sprite->y = sprite->sToY - (sprite->sToY - sprite->sFromY) * left * left / (ARRIVE_FRAMES * ARRIVE_FRAMES);
    sprite->x2 = Sin((left * 6) & 0xFF, left / 2);
    CarryPresent(sprite);
    if (left == 0)
    {
        sprite->x2 = 0;
        sprite->sTimer = 0;
        sprite->callback = SpriteCB_DelibirdHover;
        ScriptContext_Enable();
    }
}

static void SpriteCB_DelibirdLeave(struct Sprite *sprite)
{
    s32 t = ++sprite->sTimer;

    sprite->y = sprite->sFromY + (OFFSCREEN_Y - sprite->sFromY) * t * t / (LEAVE_FRAMES * LEAVE_FRAMES);
    CarryPresent(sprite); // with a full Bag it takes the present along
    if (t == LEAVE_FRAMES)
    {
        DestroyMailSprite(&sPresentSpriteId);
        DestroyMailSprite(&sDelibirdSpriteId);
        ScriptContext_Enable();
    }
}

static void SpriteCB_PresentHandOver(struct Sprite *sprite)
{
    s32 t = ++sprite->sTimer;

    sprite->x = sprite->sFromX + (sprite->sToX - sprite->sFromX) * t / HAND_OVER_FRAMES;
    sprite->y = sprite->sFromY + (sprite->sToY - sprite->sFromY) * t / HAND_OVER_FRAMES;
    sprite->y2 = -Sin(t * 128 / HAND_OVER_FRAMES, 8); // a small toss
    if (t == HAND_OVER_FRAMES)
    {
        DestroyMailSprite(&sPresentSpriteId);
        ScriptContext_Enable();
    }
}

void JadeMail_DelibirdArrive(void)
{
    s32 x, y;
    struct Sprite *sprite;

    GetPlayerScreenPos(&x, &y);
    sPresentSpriteId = MAX_SPRITES;
    sDelibirdSpriteId = CreateObjectGraphicsSprite(OBJ_EVENT_GFX_SPECIES(DELIBIRD), SpriteCB_DelibirdArrive, x, OFFSCREEN_Y, 0);
    if (sDelibirdSpriteId == MAX_SPRITES)
    {
        // No free sprite: the present comes without the scene.
        ScriptContext_Enable();
        return;
    }
    sprite = &gSprites[sDelibirdSpriteId];
    sprite->oam.priority = 1;
    sprite->sFromY = OFFSCREEN_Y;
    sprite->sToY = y - HOVER_ABOVE;
    StartSpriteAnim(sprite, ANIM_STD_GO_SOUTH);

    if (LoadSpritePalette(&sPresentPalette) != 0xFF)
    {
        UpdateSpritePaletteWithWeather(IndexOfSpritePaletteTag(TAG_JADE_PRESENT), FALSE);
        sPresentSpriteId = CreateSprite(&sPresentTemplate, x, OFFSCREEN_Y, 0);
        CarryPresent(sprite);
    }
    PlaySE(SE_M_FLY);
}

void JadeMail_DelibirdHandOver(void)
{
    s32 x, y;
    struct Sprite *sprite;

    if (sPresentSpriteId == MAX_SPRITES)
    {
        ScriptContext_Enable();
        return;
    }
    GetPlayerScreenPos(&x, &y);
    sprite = &gSprites[sPresentSpriteId];
    sprite->sTimer = 0;
    sprite->sFromX = sprite->x;
    sprite->sFromY = sprite->y;
    sprite->sToX = x;
    sprite->sToY = y + 4;
    sprite->callback = SpriteCB_PresentHandOver;
}

void JadeMail_DelibirdLeave(void)
{
    struct Sprite *sprite;

    if (sDelibirdSpriteId == MAX_SPRITES)
    {
        ScriptContext_Enable();
        return;
    }
    sprite = &gSprites[sDelibirdSpriteId];
    sprite->y += sprite->y2;
    sprite->y2 = 0;
    sprite->sTimer = 0;
    sprite->sFromY = sprite->y;
    sprite->callback = SpriteCB_DelibirdLeave;
    StartSpriteAnim(sprite, ANIM_STD_GO_NORTH);
    PlaySE(SE_M_FLY);
}

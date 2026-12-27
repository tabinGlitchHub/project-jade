#include "global.h"
#include "battle_info.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_interface.h"
#include "battle_gimmick.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "bg.h"
#include "data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "line_break.h"
#include "palette.h"
#include "party_menu.h"
#include "jade_game_options.h"
#include "item.h"
#include "frontier_util.h"
#include "link.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_summary_screen.h"
#include "scanline_effect.h"
#include "decompress.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "config/battle_info.h"
#include "constants/battle_info.h"
#include "constants/battle.h"
#include "constants/party_menu.h"
#include "constants/abilities.h"
#include "constants/characters.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/pokemon.h"
#include "data/jade_battle_info_gfx.h"

_Static_assert(B_BATTLE_INFO_BUTTON == R_BUTTON || B_BATTLE_INFO_BUTTON == L_BUTTON, "must be L_BUTTON or R_BUTTON");

struct PrintText
{
    u8 windowId;
    u8 font;
    u8 left;
    u8 top;
    u8 letterSpacing;
    u8 lineSpacing;
    const u8 *color;
    s8 speed;
    const u8 *string;
};

struct BattleInfo
{
    u8 label;
    u8 durationRemaining;
    u8 baseTotalDuration;
    u8 stackCount:4;
    u8 setterSide:2;
    u8 durationKnown:1;
    u8 padding:1;
    u8 group; // Jade: enum BattleInfoGroup
};

// Jade: effects are listed in three groups; the detail page heads each group with a row
enum BattleInfoGroup
{
    B_INFO_GROUP_PERSONAL,
    B_INFO_GROUP_SIDE,
    B_INFO_GROUP_FIELD,
};
#define B_INFO_ROW_HEADER 0x80

struct BattleInfoCard
{
    enum BattlerId battler;
    s16 x;
    s16 y;
    u8 hpBarSpriteId;
    u8 monIconSpriteId;
    u8 gimmickSpriteId;
    u8 statusSpriteId;
    u8 updateSpriteId;
    u8 hpBarLeftEndcapSpriteId;
    u8 hpBarRightEndcapSpriteId;
};

struct BattleInfoMenuData
{
    u8 menuState;
    u8 page;
    u8 selectedCard;
    u8 cursorSpriteId;
    u8 iconSpriteId;
    u8 hpBarSpriteId;
    u8 hpBarLeftEndcapSpriteId;
    u8 hpBarRightEndcapSpriteId;
    u8 statusSpriteId;
    u8 teraTypeSpriteId;
    u8 gimmickSpriteId;
    u8 typeIconSpriteIds[2];
    u8 statPipSpriteIds[B_INFO_DETAIL_STAT_ROW_COUNT][B_INFO_DETAIL_STAT_PIPS_PER_ROW];
    struct BattleInfoCard cards[MAX_BATTLERS_COUNT];
    struct BattleInfo activeEffects[B_INFO_DETAIL_MAX_ACTIVE_EFFECTS];
    u8 activeEffectsCount;
    u8 buildGroup;
    u8 effectRows[B_INFO_DETAIL_MAX_ACTIVE_EFFECTS + 3]; // entry index, or B_INFO_ROW_HEADER | group
    u8 effectRowCount;
    u8 effectsCursor; // a row of effectRows, never a header
    u8 effectsScrollbarSpriteId;
    u16 effectsScroll;
    u32 windowIds[WIN_DETAIL_COUNT];
    u16 bg0Tilemap[BG_SCREEN_SIZE];
    u16 bg1Tilemap[BG_SCREEN_SIZE];
    u16 bg2Tilemap[BG_SCREEN_SIZE];
};

static EWRAM_DATA struct BattleInfoMenuData *sData = NULL;

static void CB2_BattleInfoMenu(void);
static void Task_BattleInfoLoadPage(u8 taskId);
static void BattleInfoVBlankCB(void);
static void BattleInfoMainCB(void);
static void BattleInfoResetSpriteIds(void);
static void BattleInfoInitBgs(void);
static void BattleInfoInit(void);
static void Overview_Exit(void);
static void CreateGimmickIndicator(struct BattleInfoCard *card, u32 iconCenterY);
static void Overview_SetBgTile(s32 x, u32 y, u32 tileNum, u32 attrs);
static void BackdropLoadBaseTilemap(void);
static void LoadBackdropAssets(void);
static void DrawHeaderBoxRow(u32 cornerLeftTile, u32 fillTile, u32 cornerRightTile, u32 baseAttrs, s32 x, u32 y, u32 width);
static const u8 *GetTrainerNameForBattler(enum BattlerId battler);
static void Overview_CreateWindows(void);
static void Task_BattleMenuStatus_HandleInput(u8 taskId);
static void Overview_HandleInput(u8 taskId);
static void Overview_Enter(void);
static void Overview_ClearWindows(void);
static void Overview_InitCardValues(void);
static void Overview_DrawBackground(void);
static void Overview_DrawCardChrome(u32 slot);
static void Overview_DrawCards(void);
static void Overview_DrawCard(u32 slot);
static void Overview_DrawFieldBar(void);
static void Overview_DrawSideStrip(enum BattleSide side);
static void Overview_DrawPanel(void);
static void Overview_TryMoveCursor(u32 direction);
static u32 GetDefaultCard(void);
static void DrawChromeBox(u32 x, u32 y, u32 width, u32 height, u32 chromePal);
static void SetIconBlock(u32 x, u32 y, enum BattleInfoIcon icon);
static void ClearIconRect(u32 x, u32 y, u32 width, u32 height);
static enum BattleInfoIcon GetEntryIcon(const struct BattleInfo *entry);
static void BuildFieldEffects(void);
static void BuildSideEffects(enum BattleSide side);
static void BuildPersonalEffects(enum BattlerId battler);
static void BuildEffectText(u8 *dst, const struct BattleInfo *entry);
static void BuildTurnsText(u8 *dst, const struct BattleInfo *entry);
static struct Pokemon *GetDisplayMon(enum BattlerId battler);
static void PrintStatMultiplier(u32 windowId, u32 font, u32 rightX, u32 y, u32 row, s32 stage);
static void DrawStageArrows(u32 windowId, u32 x, u32 y, s32 stage, u32 step);
static void PrintStruckText(struct PrintText *text);
static void PrintAbilityValue(struct PrintText text, enum BattlerId battler, u32 maxWidth);
static void PrintItemValue(struct PrintText text, enum BattlerId battler, u32 maxWidth);

static void Detail_Enter(void);
static void Detail_Exit(void);
static void Detail_HandleInput(u8 taskId);
static void Detail_CreateWindows(void);
static void Detail_DestroyWindows(void);
static const u8 *GetGimmickIndicatorData(enum BattlerId battler, u32 *palTag);
static void Detail_DestroyHpBar(void);
static void Detail_RefreshHpBar(void);
static void Detail_DestroyStatusIcon(void);
static void Detail_RefreshStatusIcon(void);
static void Detail_DestroyGimmickIndicator(void);
static void Detail_RefreshGimmickIndicator(void);
static void Detail_DestroyTeraTypeIndicator(void);
static void Detail_RefreshTeraTypeIndicator(void);
static void Detail_RefreshHeader(void);
static void Detail_PrintMonName(struct PrintText text, struct Pokemon *mon, s32 levelX);
static void Detail_DisplayMonGender(struct PrintText text, struct Pokemon *mon, s32 genderX);
static void Detail_DisplayMonLevel(struct PrintText text, struct Pokemon *mon, s32 levelX);
static void Detail_DisplayGimmickIndicator(struct PrintText text);
static void Detail_RefreshIcon(void);
static void Detail_RefreshTypeIcons(void);
static void Detail_DestroyTypeIcons(void);
static void Detail_DrawBoxRow(void);
static void Detail_CreateStatPips(void);
static void Detail_DestroyStatPips(void);
static void Detail_RefreshStatPips(void);
static void Detail_RefreshStatsWindow(void);
static void Detail_RefreshItemAbilityWindow(void);
static void Detail_InitEffectsList(void);
static void Detail_BuildActiveEffectsForBattler(void);
static bool32 Detail_TryMoveEffectCursor(s32 direction);
static void Detail_RefreshEffectsWindow(void);
static void Detail_RefreshEffectsScrollbar(void);
static void Detail_UpdateScrollbarLane(bool32 hasScrollbar);
static s32 Detail_GetStatRowTextY(u32 row);
static void Detail_SetStatPipSpriteGraphic(u32 spriteId, u32 tileTag);
static void Detail_CycleBattler(s32 direction);
static void Detail_PreviousBattler(void);
static void Detail_NextBattler(void);
static void TryAddActiveWeather(enum BattleInfoLabels label, enum BattleSide side);
static void TryAddActiveTerrain(enum BattleInfoLabels label, enum BattleSide side);
static void TryAddActiveScreen(enum BattleInfoLabels label, u32 sideStatus, u32 remaining, u32 extendedTotal, enum BattleSide side);
static bool32 ShouldShowIncreasedDuration(enum BattleSide side);

struct DisplayTimer
{
    s8 baseTotal;
    s8 extendedTotal;
    s8 remaining;
};
static void SetRemainingDuration(struct DisplayTimer *timer);
static void TryAddActiveFieldStatus(enum BattleInfoLabels label, u32 fieldStatus, u32 timer, u32 totalTimer, enum BattleSide side);
static void TryAddActiveSideStatus(enum BattleInfoLabels label, u32 sideStatus, u32 timer, u32 totalTimer, enum BattleSide side);
static void TryAddActiveStatus(enum BattleInfoLabels label, u32 timerOrFlag, enum BattleSide side);
static void TryAddActiveStatusTimer(enum BattleInfoLabels label, u32 remaining, u32 baseTotal, enum BattleSide side);
static void TryAddActiveStatusInternal(enum BattleInfoLabels label, u32 timerOrFlag, u32 baseTotal, enum BattleSide side, bool32 isTimer);
static enum BattleInfoLabels GetStatusEffectFromWeather(void);
static enum BattleInfoLabels GetStatusEffectFromTerrain(void);
static enum BattleInfoLabels GetInfoFromSemiInvulnerableState(u32 semiInvulnerable);
static void TryAddActiveDamageNonTypes(enum BattleSide side);
static void TryAddActiveThirdType(enum BattlerId battler, enum BattleSide side);

static void Detail_RefreshDescriptionWindow(void);
static void Detail_RefreshEffectsSection(void);
static void Detail_DestroyIconSprite(void);
static void Detail_SetDescriptionPlaceholder(enum BattleInfoLabels  label);
static void Detail_ClampTextLines(u8 *text, u32 maxLines);
static void Detail_ResetWithTransparentTextColor(u32 windowId);
static u32 GetOpponentTrainerCount(void);
static void BattleInfoDestroy(void);
static void DestroyOverviewCardSprites(struct BattleInfoCard *card);
static u32 CreateHpBarSprite(u32 tileTag, u32 x, u32 y);
static void DestroyHpBarEndcaps(u8 *leftEndcapSpriteId, u8 *rightEndcapSpriteId);
static void CreateHpBarEndcaps(u8 *leftEndcapSpriteId, u8 *rightEndcapSpriteId);
static void CreateEndCapSprite(const struct SpriteTemplate *template, u8 *endcapSpriteId);
static void UpdateHpBarEndcaps(u32 leftEndCapSpriteId, u32 rightEndCapSpriteId, u32 barCenterX, u32 barY, u32 segmentCount);
static void UpdateEndcapsSprites(u32 endcapSpriteId, u32 x, u32 y);
static void UpdateHpBarTilesWithWidth(u32 spriteId, u32 hp, u32 maxHp, u32 totalPixels, u32 segmentCount);
static u32 GetBarGfxId(u32 hp, u32 maxHp);
static u32 GetAilmentFromBattler(enum BattlerId battler);
static bool32 CanViewCard(enum BattlerId battler);
static u32 GetCardCount(void);
static enum BattlerId GetSelectedBattler(void);
static enum BattlerId GetBattlerFromSlot(u32 slot);
static void PrintTextOnWindow(struct PrintText *text);

static const u8 sTextColor_BattleInfo_Default[] =
{
    B_INFO_TEXT_COLOR_TRANSPARENT,
    B_INFO_TEXT_COLOR_WHITE,
    B_INFO_TEXT_COLOR_DARK_GRAY
};

static const u8 sTextColor_BattleInfo_Male[] =
{
    B_INFO_TEXT_COLOR_TRANSPARENT,
    B_INFO_TEXT_COLOR_BLUE,
    B_INFO_TEXT_COLOR_LIGHT_BLUE
};

static const u8 sTextColor_BattleInfo_Female[] =
{
    B_INFO_TEXT_COLOR_TRANSPARENT,
    B_INFO_TEXT_COLOR_PINK,
    B_INFO_TEXT_COLOR_DARK_PINK
};

// Jade: text on the dark ink (field bar, side strips) gets a black shadow
static const u8 sTextColor_BattleInfo_OnInk[] = {B_INFO_TEXT_COLOR_TRANSPARENT, B_INFO_TEXT_COLOR_WHITE, B_INFO_TEXT_COLOR_BLACK};
static const u8 sTextColor_BattleInfo_LabelOnInk[] = {B_INFO_TEXT_COLOR_TRANSPARENT, B_INFO_TEXT_COLOR_LIGHT_GRAY, B_INFO_TEXT_COLOR_BLACK};
static const u8 sTextColor_BattleInfo_GoldOnInk[] = {B_INFO_TEXT_COLOR_TRANSPARENT, B_INFO_TEXT_COLOR_GOLD, B_INFO_TEXT_COLOR_BLACK};
static const u8 sTextColor_BattleInfo_DimOnInk[] = {B_INFO_TEXT_COLOR_TRANSPARENT, B_INFO_TEXT_COLOR_DIM, B_INFO_TEXT_COLOR_BLACK};
static const u8 sTextColor_BattleInfo_Label[] = {B_INFO_TEXT_COLOR_TRANSPARENT, B_INFO_TEXT_COLOR_LIGHT_GRAY, B_INFO_TEXT_COLOR_DARK_GRAY};
static const u8 sTextColor_BattleInfo_Gold[] = {B_INFO_TEXT_COLOR_TRANSPARENT, B_INFO_TEXT_COLOR_GOLD, B_INFO_TEXT_COLOR_DARK_GRAY};
static const u8 sTextColor_BattleInfo_Up[] = {B_INFO_TEXT_COLOR_TRANSPARENT, B_INFO_TEXT_COLOR_LIGHT_BLUE, B_INFO_TEXT_COLOR_DARK_GRAY};
static const u8 sTextColor_BattleInfo_Down[] = {B_INFO_TEXT_COLOR_TRANSPARENT, B_INFO_TEXT_COLOR_PINK, B_INFO_TEXT_COLOR_DARK_GRAY};
static const u16 sBattleInfoTextExtraColors[] = {RGB(31, 27, 14), RGB(19, 19, 21)}; // gold, dim

// The multiplier each stage gives, -6..+6: stats by gStatStageRatios, accuracy/evasion by gAccuracyStageRatios
static const u8 *const sStatStageMultipliers[MAX_STAT_STAGE + 1] =
{
    COMPOUND_STRING("×0.25"), COMPOUND_STRING("×0.29"), COMPOUND_STRING("×0.33"), COMPOUND_STRING("×0.4"),
    COMPOUND_STRING("×0.5"), COMPOUND_STRING("×0.67"), COMPOUND_STRING(""), COMPOUND_STRING("×1.5"),
    COMPOUND_STRING("×2"), COMPOUND_STRING("×2.5"), COMPOUND_STRING("×3"), COMPOUND_STRING("×3.5"),
    COMPOUND_STRING("×4"),
};
static const u8 *const sAccuracyStageMultipliers[MAX_STAT_STAGE + 1] =
{
    COMPOUND_STRING("×0.33"), COMPOUND_STRING("×0.36"), COMPOUND_STRING("×0.43"), COMPOUND_STRING("×0.5"),
    COMPOUND_STRING("×0.6"), COMPOUND_STRING("×0.75"), COMPOUND_STRING(""), COMPOUND_STRING("×1.33"),
    COMPOUND_STRING("×1.66"), COMPOUND_STRING("×2"), COMPOUND_STRING("×2.33"), COMPOUND_STRING("×2.66"),
    COMPOUND_STRING("×3"),
};
static const u8 *const sBattleInfoShortStatLabels[B_INFO_DETAIL_STAT_ROW_COUNT] =
{
    COMPOUND_STRING("Atk"), COMPOUND_STRING("Def"), COMPOUND_STRING("SpA"), COMPOUND_STRING("SpD"),
    COMPOUND_STRING("Spe"), COMPOUND_STRING("Acc"), COMPOUND_STRING("Eva"),
};

static const u8 sText_BattleInfo_DetailLButtonGlyph[] = _("{L_BUTTON}");
static const u8 sText_BattleInfo_DetailRButtonGlyph[] = _("{R_BUTTON}");

static const u8 *const sBattleInfoDetailStatLabels[B_INFO_DETAIL_STAT_ROW_COUNT] =
{
    COMPOUND_STRING("Attack"),
    COMPOUND_STRING("Defense"),
    COMPOUND_STRING("Sp. Atk"),
    COMPOUND_STRING("Sp. Def"),
    COMPOUND_STRING("Speed"),
    COMPOUND_STRING("Accuracy"),
    COMPOUND_STRING("Evasion"),
};

static const enum Stat sBattleInfoDetailStatIds[B_INFO_DETAIL_STAT_ROW_COUNT] =
{
    STAT_ATK,
    STAT_DEF,
    STAT_SPATK,
    STAT_SPDEF,
    STAT_SPEED,
    STAT_ACC,
    STAT_EVASION,
};

struct BattleInfoEffectData
{
    const u8 *name;
    const u8 *description;
};

static const struct BattleInfoEffectData sBattleInfoEffects[INFO_COUNT] =
{
    [INFO_HARSH_SUNLIGHT] =
    {
        COMPOUND_STRING("Harsh Sunlight"),
        COMPOUND_STRING("Boosts the damage dealt by Fire-type moves by 50% and halves the damage dealt by Water-type moves.")
    },
    [INFO_RAIN] =
    {
        COMPOUND_STRING("Rain"),
        COMPOUND_STRING("Boosts the damage dealt by Water-type moves by 50% and halves the damage dealt by Fire-type moves.")
    },
    [INFO_SANDSTORM] =
    {
        COMPOUND_STRING("Sandstorm"),
        COMPOUND_STRING("Pokémon that are not Rock, Ground, or Steel types take damage equal to 1/16 of their max HP at the end of every turn. Boosts the Sp. Def stats of Rock-type Pokémon by 50%.")
    },
    [INFO_SNOW] =
    {
        COMPOUND_STRING("Snow"),
        COMPOUND_STRING("Boosts the Defense stats of Ice-type Pokémon by 50%.")
    },
    [INFO_ELECTRIC_TERRAIN] =
    {
        COMPOUND_STRING("Electric Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Electric-type moves boosted by 30% and they cannot fall asleep.")
    },
    [INFO_GRASSY_TERRAIN] =
    {
        COMPOUND_STRING("Grassy Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Grass-type moves boosted by 30% and they have 1/16 of their max HP restored at the end of every turn.")
    },
    [INFO_MISTY_TERRAIN] =
    {
        COMPOUND_STRING("Misty Terrain"),
        COMPOUND_STRING("Halves the damage dealt by Dragon-type moves used against Pokémon on the ground. Pokémon on the ground are also immune to status conditions and cannot become confused.")
    },
    [INFO_TRICK_ROOM] =
    {
        COMPOUND_STRING("Trick Room"),
        COMPOUND_STRING("Pokémon with lower Speed stats move first.")
    },
    [INFO_MAGIC_ROOM] =
    {
        COMPOUND_STRING("Magic Room"),
        COMPOUND_STRING("Most held items do not work.")
    },
    [INFO_WONDER_ROOM] =
    {
        COMPOUND_STRING("Wonder Room"),
        COMPOUND_STRING("Pokémon's Defense and Sp. Def stats are swapped.")
    },
    [INFO_CRITICAL_HIT_BOOST] =
    {
        COMPOUND_STRING("Critical Hit Boost"),
        COMPOUND_STRING("The Pokémon's attacks are more likely to be critical hits.")
    },
    [INFO_CONFUSION] =
    {
        COMPOUND_STRING("Confused"),
        COMPOUND_STRING("For 1-4 turns, the Pokémon has a 1-in-3 chance of hurting itself.")
    },
    [INFO_INFATUATION] =
    {
        COMPOUND_STRING("Infatuation"),
        COMPOUND_STRING("The Pokémon has a 50% chance of being unable to use its moves while the Pokémon that gave it the Infatuated status is on the field.")
    },
    [INFO_NIGHTMARE] =
    {
        COMPOUND_STRING("Nightmare"),
        COMPOUND_STRING("The Pokémon will lose HP each turn as long as it is sleeping.")
    },
    [INFO_DROWSY] =
    {
        COMPOUND_STRING("Drowsy"),
        COMPOUND_STRING("The Pokémon will fall asleep at the end of the next turn after becoming drowsy.")
    },
    [INFO_ENCORE] =
    {
        COMPOUND_STRING("Encore"),
        COMPOUND_STRING("The Pokémon can only use {STR_VAR_1}.")
    },
    [INFO_NO_ABILITY] =
    {
        COMPOUND_STRING("No Ability"),
        COMPOUND_STRING("The Pokémon's Ability loses its effect.")
    },
    [INFO_TORMENT] =
    {
        COMPOUND_STRING("Unable to Repeat"),
        COMPOUND_STRING("The Pokémon cannot use the same move twice in a row.")
    },
    [INFO_TAILWIND] =
    {
        COMPOUND_STRING("Tailwind"),
        COMPOUND_STRING("Doubles the Pokémon's Speed stat.")
    },
    [INFO_LUCKY_CHANT] =
    {
        COMPOUND_STRING("Lucky Chant"),
        COMPOUND_STRING("The opponent's moves won't result in a critical hit.")
    },
    [INFO_GRUDGE] =
    {
        COMPOUND_STRING("Grudge"),
        COMPOUND_STRING("If the Pokémon faints as a result of a move, the PP of that move will be reduced to 0.")
    },
    [INFO_HEALING_PREVENTED] =
    {
        COMPOUND_STRING("Healing Prevented"),
        COMPOUND_STRING("The Pokémon is unable to restore HP through moves, Abilities, or held items.")
    },
    [INFO_IDENTIFIED] =
    {
        COMPOUND_STRING("-"),
        COMPOUND_STRING("The Pokémon will be hit by certain moves that usually wouldn't affect it. If the Pokémon's evasiveness has been boosted, the benefits will be ignored when it is attacked.")
    },
    [INFO_MOVE_DISABLED] =
    {
        COMPOUND_STRING("Move Disabled"),
        COMPOUND_STRING("{STR_VAR_1} cannot be used.")
    },
    [INFO_CANT_ESCAPE] =
    {
        COMPOUND_STRING("Can't Escape"),
        COMPOUND_STRING("The Pokémon cannot be switched out of battle.")
    },
    [INFO_LOCK_ON] =
    {
        COMPOUND_STRING("Lock-On"),
        COMPOUND_STRING("On the next turn after gaining the Locked On status, the Pokémon's move will not miss if targeting the Pokémon that was locked onto.")
    },
    [INFO_EMBARGO] =
    {
        COMPOUND_STRING("Embargo"),
        COMPOUND_STRING("The Pokémon cannot use its held item and no items can be used on it.")
    },
    [INFO_CHARGE] =
    {
        COMPOUND_STRING("Electric Boost"),
        COMPOUND_STRING("The power of the next Electric-type move used by the Pokémon will be doubled.")
    },
    [INFO_GRAVITY] =
    {
        COMPOUND_STRING("Gravity"),
        COMPOUND_STRING("Boosts the accuracy of moves by 67%. Pokémon such as Flying types or ones with the Levitate Ability become grounded. Moves that involve flying or leaping cannot be used.")
    },
    [INFO_MIST] =
    {
        COMPOUND_STRING("Mist"),
        COMPOUND_STRING("The Pokémon's stats won't be lowered.")
    },
    [INFO_SAFEGUARD] =
    {
        COMPOUND_STRING("Safeguard"),
        COMPOUND_STRING("The Pokémon is immune to status conditions and cannot become confused.")
    },
    [INFO_STEALTH_ROCK] =
    {
        COMPOUND_STRING("Stealth Rock"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage equal to 1/8 of their max HP. This damage differs depending on the Pokémon's type matchup with the Rock type.")
    },
    [INFO_STOCKPILING] =
    {
        COMPOUND_STRING("Stockpiling"),
        COMPOUND_STRING("The Pokémon's Defense and Sp. Def stats are boosted by 1 stage for each time it has used Stockpile.")
    },
    [INFO_TAUNT] =
    {
        COMPOUND_STRING("Taunted"),
        COMPOUND_STRING("The Pokémon can use only attacks.")
    },
    [INFO_TELEKINESIS] =
    {
        COMPOUND_STRING("Telekinesis"),
        COMPOUND_STRING("Moves used against the Pokémon will hit without fail, except for one-hit KO moves. Also, Ground-type moves won't hit the Pokémon.")
    },
    [INFO_MAGNET_RISE] =
    {
        COMPOUND_STRING("Magnet Rise"),
        COMPOUND_STRING("The Pokémon floats off the ground, making it immune to Ground-type moves, as well as the Spikes, Toxic Spikes, and Sticky Web statuses.")
    },
    [INFO_TOXIC_SPIKES] =
    {
        COMPOUND_STRING("Toxic Spikes"),
        COMPOUND_STRING("Pokémon that switch into battle will be poisoned or, if 2 layers of Toxic Spikes are set, badly poisoned. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_MUD_SPORT] =
    {
        COMPOUND_STRING("Mud Sport"),
        COMPOUND_STRING("The power of Electric-type moves will be halved.")
    },
    [INFO_WISH] =
    {
        COMPOUND_STRING("Wish"),
        COMPOUND_STRING("At the end of the next turn after the Wish status is activated, the HP of the Pokémon in the affected spot will be restored by 1/2 of the max HP of the Pokémon that caused the status.")
    },
    [INFO_STICKY_WEB] =
    {
        COMPOUND_STRING("Sticky Web"),
        COMPOUND_STRING("Pokémon that switch into battle will have their Speed stats lowered by 1 stage. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_INGRAIN] =
    {
        COMPOUND_STRING("Ingrained"),
        COMPOUND_STRING("The Pokémon loses 1/4 of its max HP at the end of every turn.")
    },
    [INFO_CURSE] =
    {
        COMPOUND_STRING("Cursed"),
        COMPOUND_STRING("The Pokémon loses 1/4 of its max HP at the end of every turn.")
    },
    [INFO_TRICK_OR_TREAT] =
    {
        COMPOUND_STRING("Trick-or-Treating"),
        COMPOUND_STRING("The Pokémon gains the Ghost type.")
    },
    [INFO_LIGHT_SCREEN] =
    {
        COMPOUND_STRING("Light Screen"),
        COMPOUND_STRING("Halves the damage taken from special moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_REFLECT] =
    {
        COMPOUND_STRING("Reflect"),
        COMPOUND_STRING("Halves the damage taken from physical moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_IMPRISON] =
    {
        COMPOUND_STRING("Sealing Off"),
        COMPOUND_STRING("Any moves known by the Pokémon that caused this status cannot be used by its opponents.")
    },
    [INFO_PERISHING] =
    {
        COMPOUND_STRING("Perishing"),
        COMPOUND_STRING("The Pokémon will faint 3 turns after gaining the Perishing status.")
    },
    [INFO_SPIKES] =
    {
        COMPOUND_STRING("Spikes"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage equal to 1/8 of their max HP. This damage will increase if 2 layers of Spikes are set, and again if 3 layers are set. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_WATER_SPORT] =
    {
        COMPOUND_STRING("Water Sport"),
        COMPOUND_STRING("The power of Fire-type moves will be halved.")
    },
    [INFO_DESTINY_BOND] =
    {
        COMPOUND_STRING("Destiny Bound"),
        COMPOUND_STRING("If the Pokémon is knocked out by an opponent, that opponent will also be knocked out.")
    },
    [INFO_FORESTS_CURSE] =
    {
        COMPOUND_STRING("Forest's Curse"),
        COMPOUND_STRING("The Pokémon gains the Grass type.")
    },
    [INFO_LEECH_SEED] =
    {
        COMPOUND_STRING("Leech Seeded"),
        COMPOUND_STRING("The Pokémon takes damage equal to 1/8 of its max HP at the end of every turn. Whichever Pokémon is in the spot of the Pokémon that caused the Leech Seeded status has its HP restored by the same amount.")
    },
    [INFO_BOUND] =
    {
        COMPOUND_STRING("Bound"),
        COMPOUND_STRING("For 4-5 turns, the Pokémon takes damage equal to 1/8 of its max HP at the end of every turn. It cannot be switched out of battle.")
    },
    [INFO_BIDE] =
    {
        COMPOUND_STRING("Bide"),
        COMPOUND_STRING("The Pokémon endures attacks for two turns, then strikes back to inflict double the damage it has taken.")
    },
    [INFO_RAMPAGING] =
    {
        COMPOUND_STRING("Rampaging"),
        COMPOUND_STRING("For 2-3 turns, the Pokémon continues its attack and is unable to take any other actions. After that, it becomes confused.")
    },
    [INFO_BADLY_POISONED] =
    {
        COMPOUND_STRING("Badly Poisoned"),
        COMPOUND_STRING("The Pokémon takes increasing poison damage at the end of every turn, starting at 1/16 of the Pokémon's max HP, then 2/16, then 3/16, and so on. If the Pokémon switches out and reenters battle, the damage restarts at 1/16 of its max HP.")
    },
    [INFO_FUTURE_ATTACK] =
    {
        COMPOUND_STRING("Future Attack"),
        COMPOUND_STRING("The Pokémon in the targeted spot will take damage 2 turns after the Future Attack status is activated.")
    },
    [INFO_UPROAR] =
    {
        COMPOUND_STRING("Uproar"),
        COMPOUND_STRING("For 3 turns, the Pokémon continues its attack and is unable to take any other actions. During this time, no Pokémon on the field can fall asleep.")
    },
    [INFO_AQUA_RING] =
    {
        COMPOUND_STRING("Aqua Ring"),
        COMPOUND_STRING("The Pokémon has 1/16 of its max HP restored at the end of every turn.")
    },
    [INFO_AUTOTOMIZE] =
    {
        COMPOUND_STRING("Autotomize"),
        COMPOUND_STRING("The Pokémon's weight is reduced, and its Speed is sharply increased.")
    },
    [INFO_SMACK_DOWN] =
    {
        COMPOUND_STRING("Landed"),
        COMPOUND_STRING("The Pokémon is now grounded and can be affected by Ground-type moves.")
    },
    [INFO_FAIRY_LOCK] =
    {
        COMPOUND_STRING("Fairy Locked"),
        COMPOUND_STRING("No Pokémon on the field can be switched out of battle until the end of the next turn after the Fairy Locked status is activated.")
    },
    [INFO_RAINBOW] =
    {
        COMPOUND_STRING("Rainbow"),
        COMPOUND_STRING("The additional effects of moves are more likely to occur.")
    },
    [INFO_SWAMP] =
    {
        COMPOUND_STRING("Swamp"),
        COMPOUND_STRING("Speed is reduced by 75% in swampy conditions.")
    },
    [INFO_SEA_OF_FIRE] =
    {
        COMPOUND_STRING("Sea of Fire"),
        COMPOUND_STRING("Pokémon that are not Fire types will take damage every turn.")
    },
    [INFO_EXTREMELY_HARSH_SUNLIGHT] =
    {
        COMPOUND_STRING("Extremely Harsh Sunlight"),
        COMPOUND_STRING("Boosts the power of Fire-type moves and protects Pokémon from Water-type moves.")
    },
    [INFO_HEAVY_RAIN] =
    {
        COMPOUND_STRING("Heavy Rain"),
        COMPOUND_STRING("Boosts the power of Water-type moves and protects Pokémon from Fire-type moves.")
    },
    [INFO_STRONG_WINDS] =
    {
        COMPOUND_STRING("Strong Winds"),
        COMPOUND_STRING("The power of moves that are super effective against Flying-type Pokémon is decreased.")
    },
    [INFO_PSYCHIC_TERRAIN] =
    {
        COMPOUND_STRING("Psychic Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Psychic-type moves boosted by 30% and they are immune to priority moves.")
    },
    [INFO_THROAT_CHOP] =
    {
        COMPOUND_STRING("Throat Chopped"),
        COMPOUND_STRING("The Pokémon cannot use any sound-based moves for 2 turns.")
    },
    [INFO_AURORA_VEIL] =
    {
        COMPOUND_STRING("Aurora Veil"),
        COMPOUND_STRING("Halves the damage taken from physical and special moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_LASER_FOCUS] =
    {
        COMPOUND_STRING("Laser Focus"),
        COMPOUND_STRING("The next move used will always result in a critical hit.")
    },
    [INFO_TAR_SHOT] =
    {
        COMPOUND_STRING("Tar Shot"),
        COMPOUND_STRING("The Pokémon has been made weaker to Fire-type moves.")
    },
    [INFO_OCTOLOCK] =
    {
        COMPOUND_STRING("Octolock"),
        COMPOUND_STRING("The Pokémon's Defense and Sp. Def are both lowered with each passing turn.")
    },
    [INFO_WIDE_OPEN] =
    {
        COMPOUND_STRING("Wide Open"),
        COMPOUND_STRING("Opponents’ moves will not miss the Pokémon and will deal double damage.")
    },
    // G-Max effects
    [INFO_G_MAX_WILDFIRE] =
    {
        COMPOUND_STRING("G-Max Wildfire"),
        COMPOUND_STRING("Pokémon that are not Fire types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_VOLCALITH] =
    {
        COMPOUND_STRING("G-Max Volcalith"),
        COMPOUND_STRING("Pokémon that are not Rock types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_STEELSURGE] =
    {
        COMPOUND_STRING("G-Max Steelsurge"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage.")
    },
    [INFO_G_MAX_VINE_LASH] =
    {
        COMPOUND_STRING("G-Max Vine Lash"),
        COMPOUND_STRING("Pokémon that are not Grass types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_CANNONADE] =
    {
        COMPOUND_STRING("G-Max Cannonade"),
        COMPOUND_STRING("Pokémon that are not Water types will take damage every turn for four turns.")
    },
    [INFO_FOG] =
    {
        COMPOUND_STRING("Fog"),
        COMPOUND_STRING("All moves are less accurate, apart from moves that are always sure to hit.")
    },
    [INFO_SALT_CURE] =
    {
        COMPOUND_STRING("Salt Cured"),
        COMPOUND_STRING("The Pokémon takes damage equal to 1/16 of its max HP at the end of every turn. If the Pokémon is a Steel type or Water type, it takes damage equal to 1/8 of its max HP instead.")
    },
    [INFO_SYRUPY] =
    {
        COMPOUND_STRING("Syrupy"),
        COMPOUND_STRING("The Pokémon's Speed stat is lowered by 1 stage at the end of every turn.")
    },
    [INFO_GOING_ALL_OUT] =
    {
        COMPOUND_STRING("Going All Out"),
        COMPOUND_STRING("The Pokémon's Attack and Sp. Atk are both boosted thanks to a Trainer's cheer.")
    },
    [INFO_HANGING_TOUGH] =
    {
        COMPOUND_STRING("Hanging Tough"),
        COMPOUND_STRING("The Pokémon's Defense and Sp. Def are both boosted thanks to a Trainer's cheer.")
    },
    [INFO_BATTLE_STATE_112] =
    {
        COMPOUND_STRING("-"),
        COMPOUND_STRING("No description.")
    },
    [INFO_RECHARGING] =
    {
        COMPOUND_STRING("Recharging"),
        COMPOUND_STRING("The Pokémon cannot take any actions for 1 turn.")
    },
    [INFO_CHARGING] =
    {
        COMPOUND_STRING("Charging"),
        COMPOUND_STRING("The Pokémon spends 1 turn charging before using a move.")
    },
    [INFO_SKY_HIGH] =
    {
        COMPOUND_STRING("Sky-High"), // Fly, Bounce, Sky Drop
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, excluding moves such as Thunder, Hurricane, and Smack Down. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_SUBMERGED] =
    {
        COMPOUND_STRING("Submerged"), // Dive
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, but Surf and Whirlpool will hit and will deal double damage. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_UNDERGROUND] =
    {
        COMPOUND_STRING("Underground"), // Dig
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, but Earthquake will hit and will deal double damage. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_CONCEALED] =
    {
        COMPOUND_STRING("Concealed"), // Shadow Force, Phantom Force
        COMPOUND_STRING("The Pokémon cannot be hit by moves and is unaffected by the terrain.")
    },
    [INFO_MINIMIZED] =
    {
        COMPOUND_STRING("Minimized"),
        COMPOUND_STRING("Moves such as Supercell Slam, Body Slam, Dragon Rush, Flying Press, Heat Crash, and Heavy Slam will not miss the Pokémon and will deal double damage.")
    },
    [INFO_ATK_DEF_SWAPPED] =
    {
        COMPOUND_STRING("Atk/Def Swapped"), // Power Trick
        COMPOUND_STRING("The Pokémon's Attack and Defense stats are swapped.")
    },
    [INFO_FLASH_FIRE] =
    {
        COMPOUND_STRING("Flash Fire"),
        COMPOUND_STRING("Boosts the power of the Pokémon's Fire-type moves by 50%.")
    },
    [INFO_MICLE_BERRY] =
    {
        COMPOUND_STRING("Micle Berry"),
        COMPOUND_STRING("Boosts the accuracy of the Pokémon's next move by 20%.")
    },
    [INFO_SPACE_TERRAIN] =
    {
        COMPOUND_STRING("Space Terrain"),
        COMPOUND_STRING("In space: a sun only Delta Stream replaces. Terrain, weather, sound, wind and Ground moves fail (not Thousand Arrows or Waves).")
    },
    [INFO_SPACE_TERRAIN_MOVES] =
    {
        COMPOUND_STRING("Space: moves"),
        COMPOUND_STRING("Water moves become Ice moves. Ice and Rock moves have 10% more power, Vacuum Wave 50% more.")
    },
    [INFO_SPACE_TERRAIN_AIM] =
    {
        COMPOUND_STRING("Space: aim"),
        COMPOUND_STRING("Normal and Fighting contact moves are 1 accuracy stage down. Flying types and Levitate are 1 evasion stage up. Psychic types are 5% faster.")
    },
};

static const u8 sBattleInfoHpBarTiles[8 * TILE_SIZE_4BPP] = {0};
static const u8 sBattleInfoHpBarLeftEndcapGfx[] = INCBIN_U8("graphics/battle_interface/hpbar_left_endcap.4bpp");
static const u8 sBattleInfoHpBarRightEndcapGfx[] = INCBIN_U8("graphics/battle_interface/hpbar_right_endcap.4bpp");
static const u16 sBattleInfoMenuBgPalette[] = INCBIN_U16("graphics/battle_interface/battle_status_menu.gbapal");
static const u32 sBattleInfoMenuBgTiles[] = INCBIN_U32("graphics/battle_interface/battle_status_menu.4bpp");
static const u16 sBattleInfoMenuOverviewBaseTilemap[] = INCBIN_U16("graphics/battle_interface/active_battlers_overview.bin");
static const u16 sBattleInfoMenuDetailsBaseTilemap[] = INCBIN_U16("graphics/battle_interface/active_battlers_details.bin");

static const struct OamData sOamData_BattleInfoHpBar =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x8),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct Subsprite sBattleInfoHpBarSubsprites[] =
{
    {
        .x = -16,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 16,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
        .priority = 1
    }
};

static const struct SubspriteTable sBattleInfoHpBarSubspriteTable[] =
{
    {ARRAY_COUNT(sBattleInfoHpBarSubsprites), sBattleInfoHpBarSubsprites}
};

static const struct SpriteSheet sSpriteSheet_BattleInfoHpBar =
{
    sBattleInfoHpBarTiles, sizeof(sBattleInfoHpBarTiles), B_INFO_HP_BAR_TILE_TAG_BASE
};

static const struct SpritePalette sSpritePalette_BattleInfoHpBar =
{
    gBattleInterface_BallDisplayPal, B_INFO_HP_BAR_PAL_TAG
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoHpBar =
{
    .tileTag = B_INFO_HP_BAR_TILE_TAG_BASE,
    .paletteTag = B_INFO_HP_BAR_PAL_TAG,
    .oam = &sOamData_BattleInfoHpBar,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOamData_BattleInfoHpBarEndcap =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteSheet sSpriteSheet_BattleInfoHpBarLeftEndcap =
{
    sBattleInfoHpBarLeftEndcapGfx, sizeof(sBattleInfoHpBarLeftEndcapGfx), B_INFO_HP_BAR_ENDCAP_LEFT_TILE_TAG
};

static const struct SpriteSheet sSpriteSheet_BattleInfoHpBarRightEndcap =
{
    sBattleInfoHpBarRightEndcapGfx, sizeof(sBattleInfoHpBarRightEndcapGfx), B_INFO_HP_BAR_ENDCAP_RIGHT_TILE_TAG
};

static const struct SpritePalette sSpritePalette_BattleInfoHpBarEndcap =
{
    gBattleInterface_BallDisplayPal, B_INFO_HP_BAR_ENDCAP_PAL_TAG
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoHpBarLeftEndcap =
{
    .tileTag = B_INFO_HP_BAR_ENDCAP_LEFT_TILE_TAG,
    .paletteTag = B_INFO_HP_BAR_ENDCAP_PAL_TAG,
    .oam = &sOamData_BattleInfoHpBarEndcap,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoHpBarRightEndcap =
{
    .tileTag = B_INFO_HP_BAR_ENDCAP_RIGHT_TILE_TAG,
    .paletteTag = B_INFO_HP_BAR_ENDCAP_PAL_TAG,
    .oam = &sOamData_BattleInfoHpBarEndcap,
    .callback = SpriteCallbackDummy
};

static const u8 sBattleInfoUpdateIconGfx[] = INCBIN_U8("graphics/battle_interface/update_indicator.4bpp");

static const struct OamData sOamData_BattleInfoUpdateIcon =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteSheet sSpriteSheet_BattleInfoUpdateIcon =
{
    sBattleInfoUpdateIconGfx, sizeof(sBattleInfoUpdateIconGfx), B_INFO_UPDATE_ICON_TILE_TAG
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoUpdateIcon =
{
    .tileTag = B_INFO_UPDATE_ICON_TILE_TAG,
    .paletteTag = TAG_MISC_INDICATOR_PAL,
    .oam = &sOamData_BattleInfoUpdateIcon,
    .callback = SpriteCallbackDummy
};

static const u8 sBattleInfoDetailStatPipDotGfx[] = INCBIN_U8("graphics/battle_interface/battle_status_stat_slot_indicator.4bpp");
static const u8 sBattleInfoDetailStatPipUpGfx[] = INCBIN_U8("graphics/battle_interface/battle_status_stat_raise_indicator.4bpp");
static const u8 sBattleInfoDetailStatPipDownGfx[] = INCBIN_U8("graphics/battle_interface/battle_status_stat_drop_indicator.4bpp");

static const struct OamData sOamData_BattleInfoDetailStatPip =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteSheet sSpriteSheet_BattleInfoDetailStatPipDot =
{
    sBattleInfoDetailStatPipDotGfx, sizeof(sBattleInfoDetailStatPipDotGfx), B_INFO_DETAIL_STAT_PIP_DOT_TILE_TAG
};

static const struct SpriteSheet sSpriteSheet_BattleInfoDetailStatPipUp =
{
    sBattleInfoDetailStatPipUpGfx, sizeof(sBattleInfoDetailStatPipUpGfx), B_INFO_DETAIL_STAT_PIP_UP_TILE_TAG
};

static const struct SpriteSheet sSpriteSheet_BattleInfoDetailStatPipDown =
{
    sBattleInfoDetailStatPipDownGfx, sizeof(sBattleInfoDetailStatPipDownGfx), B_INFO_DETAIL_STAT_PIP_DOWN_TILE_TAG
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoDetailStatPip =
{
    .tileTag = B_INFO_DETAIL_STAT_PIP_DOT_TILE_TAG,
    .paletteTag = B_INFO_DETAIL_STAT_PIP_PAL_TAG,
    .oam = &sOamData_BattleInfoDetailStatPip,
    .callback = SpriteCallbackDummy,
};

static const u8 sBattleInfoDetailEffectsScrollbarGfx[] = INCBIN_U8("graphics/battle_interface/scrollbar.4bpp");

static const struct OamData sOamData_BattleInfoDetailEffectsScrollbar =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteSheet sSpriteSheet_BattleInfoDetailEffectsScrollbar =
{
    sBattleInfoDetailEffectsScrollbarGfx, sizeof(sBattleInfoDetailEffectsScrollbarGfx), B_INFO_DETAIL_EFFECTS_SCROLLBAR_TILE_TAG
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoDetailEffectsScrollbar =
{
    .tileTag = B_INFO_DETAIL_EFFECTS_SCROLLBAR_TILE_TAG,
    .paletteTag = TAG_MISC_INDICATOR_PAL,
    .oam = &sOamData_BattleInfoDetailEffectsScrollbar,
    .callback = SpriteCallbackDummy,
};

static const u8 sBattleInfoCursorGfx[] = INCBIN_U8("graphics/battle_interface/arrow_indicator.4bpp");

static const struct OamData sOamData_BattleInfoCursor =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoCursor =
{
    .tileTag = B_INFO_CURSOR_TILE_TAG,
    .paletteTag = TAG_MISC_INDICATOR_PAL,
    .oam = &sOamData_BattleInfoCursor,
    .callback = SpriteCallbackDummy
};

static const struct SpriteSheet sSpriteSheet_BattleInfoCursor =
{
    sBattleInfoCursorGfx, sizeof(sBattleInfoCursorGfx), B_INFO_CURSOR_TILE_TAG
};

static const struct OamData sOamData_BattleInfoDetailGimmick =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoDetailGimmick =
{
    .tileTag = B_INFO_DETAIL_GIMMICK_TILE_TAG,
    .paletteTag = TAG_MISC_INDICATOR_PAL,
    .oam = &sOamData_BattleInfoDetailGimmick,
    .callback = SpriteCallbackDummy,
};

static const struct BgTemplate sBattleInfoMenuBgTemplates[] =
{
    [B_INFO_TEXT_BG] = {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0,
    },
    [B_INFO_BACKDROP_BG] = {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0,
    },
    [B_INFO_ICON_BG] = {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0,
    },
};

static const struct WindowTemplate sBattleInfoMenuWindowTemplates[] =
{
    [WIN_OV_FIELD] = {
        .bg = 0, .tilemapLeft = 0, .tilemapTop = B_INFO_OV_FIELD_Y,
        .width = B_INFO_OV_SCREEN_W, .height = B_INFO_OV_BAR_H,
        .paletteNum = B_INFO_TEXT_PAL, .baseBlock = B_INFO_WIN_OV_FIELD_BASE,
    },
    [WIN_OV_FOE_STRIP] = {
        .bg = 0, .tilemapLeft = 0, .tilemapTop = B_INFO_OV_FOE_STRIP_Y,
        .width = B_INFO_OV_ROW_W, .height = B_INFO_OV_BAR_H,
        .paletteNum = B_INFO_TEXT_PAL, .baseBlock = B_INFO_WIN_OV_FOE_STRIP_BASE,
    },
    [WIN_OV_FOE_ROW] = {
        .bg = 0, .tilemapLeft = 0, .tilemapTop = B_INFO_OV_FOE_CARD_Y,
        .width = B_INFO_OV_ROW_W, .height = B_INFO_CARD_TILE_H,
        .paletteNum = B_INFO_TEXT_PAL, .baseBlock = B_INFO_WIN_OV_FOE_ROW_BASE,
    },
    [WIN_OV_PLAYER_ROW] = {
        .bg = 0, .tilemapLeft = 0, .tilemapTop = B_INFO_OV_PLAYER_CARD_Y,
        .width = B_INFO_OV_ROW_W, .height = B_INFO_CARD_TILE_H,
        .paletteNum = B_INFO_TEXT_PAL, .baseBlock = B_INFO_WIN_OV_PLAYER_ROW_BASE,
    },
    [WIN_OV_PLAYER_STRIP] = {
        .bg = 0, .tilemapLeft = 0, .tilemapTop = B_INFO_OV_PLAYER_STRIP_Y,
        .width = B_INFO_OV_ROW_W, .height = B_INFO_OV_BAR_H,
        .paletteNum = B_INFO_TEXT_PAL, .baseBlock = B_INFO_WIN_OV_PLAYER_STRIP_BASE,
    },
    [WIN_OV_PANEL] = {
        .bg = 0, .tilemapLeft = B_INFO_OV_PANEL_X, .tilemapTop = B_INFO_OV_PANEL_Y,
        .width = B_INFO_OV_PANEL_W, .height = B_INFO_OV_PANEL_H,
        .paletteNum = B_INFO_TEXT_PAL, .baseBlock = B_INFO_WIN_OV_PANEL_BASE,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct WindowTemplate sBattleInfoDetailWindowTemplates[WIN_DETAIL_COUNT] =
{
    [WIN_DETAIL_HEADER] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 0,
        .width = B_INFO_DETAIL_HEADER_WIN_W,
        .height = B_INFO_DETAIL_HEADER_WIN_H,
        .paletteNum = B_INFO_TEXT_PAL,
        .baseBlock = B_INFO_WIN_DETAIL_HEADER_BASE,
    },
    [WIN_DETAIL_ITEM_ABILITY] = {
        .bg = 0,
        .tilemapLeft = 7,
        .tilemapTop = 4,
        .width = B_INFO_DETAIL_ITEM_WIN_W,
        .height = B_INFO_DETAIL_ITEM_WIN_H,
        .paletteNum = B_INFO_TEXT_PAL,
        .baseBlock = B_INFO_WIN_DETAIL_ITEM_BASE,
    },
    [WIN_DETAIL_STATS] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 10,
        .width = B_INFO_DETAIL_STATS_WIN_W,
        .height = B_INFO_DETAIL_STATS_WIN_H,
        .paletteNum = B_INFO_TEXT_PAL,
        .baseBlock = B_INFO_WIN_DETAIL_STATS_BASE,
    },
    [WIN_DETAIL_EFFECTS] = {
        .bg = 0,
        .tilemapLeft = 16,
        .tilemapTop = 0,
        .width = B_INFO_DETAIL_EFFECTS_WIN_W,
        .height = B_INFO_DETAIL_EFFECTS_WIN_H,
        .paletteNum = B_INFO_TEXT_PAL,
        .baseBlock = B_INFO_WIN_DETAIL_EFFECTS_BASE,
    },
    [WIN_DETAIL_DESCRIPTION] = {
        .bg = 0,
        .tilemapLeft = 16,
        .tilemapTop = 12,
        .width = B_INFO_DETAIL_DESC_WIN_W,
        .height = B_INFO_DETAIL_DESC_WIN_H,
        .paletteNum = B_INFO_TEXT_PAL,
        .baseBlock = B_INFO_WIN_DETAIL_DESC_BASE,
    },
};

void CB2_BattleInfoFromBattle(void)
{
    sData = AllocZeroed(sizeof(struct BattleInfoMenuData));

    if (sData == NULL)
    {
        SetMainCallback2(CB2_SetUpReshowBattleScreenAfterMenu);
        return;
    }

    SetMainCallback2(CB2_BattleInfoMenu);
}

static void CB2_BattleInfoMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetSpriteData();
        if (!MenuHelpers_IsLinkActive())
            ResetTasks();
        BattleInfoResetSpriteIds();
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 2:
        BattleInfoInitBgs();
        gMain.state++;
        break;
    case 3:
        InitWindows((const struct WindowTemplate[]){DUMMY_WIN_TEMPLATE});
        DeactivateAllTextPrinters();
        BattleInfoInit();
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 4:
        sData->menuState = B_INFO_STATE_HANDLE_INPUT;
        CreateTask(Task_BattleInfoLoadPage, 0);
        SetVBlankCallback(BattleInfoVBlankCB);
        SetMainCallback2(BattleInfoMainCB);
        gMain.state++;
        break;
    }
}

static void Task_BattleInfoLoadPage(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    switch (sData->menuState)
    {
    case B_INFO_STATE_CLEAR_PAGE:
        if (sData->page == B_INFO_PAGE_DETAIL)
            Overview_Exit();
        else if (sData->page == B_INFO_PAGE_OVERVIEW)
            Detail_Exit();
        sData->menuState++;
        break;
    case B_INFO_STATE_ENTER_PAGE:
        if (sData->page == B_INFO_PAGE_DETAIL)
            Detail_Enter();
        else if (sData->page == B_INFO_PAGE_OVERVIEW)
            Overview_Enter();
        sData->menuState = B_INFO_STATE_HANDLE_INPUT;
        break;
    case B_INFO_STATE_EXIT:
        BattleInfoDestroy();
        FreeAllWindowBuffers();
        DestroyTask(taskId);
        SetMainCallback2(CB2_SetUpReshowBattleScreenAfterMenu);
        break;
    case B_INFO_STATE_HANDLE_INPUT:
        gTasks[taskId].func = Task_BattleMenuStatus_HandleInput;
        sData->menuState++;
        break;
    case B_INFO_STATE_DONE:
        break;
    }
}

static void BattleInfoVBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void BattleInfoMainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void DestroySpriteById(u8 *spriteId)
{
    if (*spriteId == SPRITE_NONE)
        return;
    DestroySprite(&gSprites[*spriteId]);
    *spriteId = SPRITE_NONE;
}

static void BattleInfoResetSpriteIds(void)
{
    sData->cursorSpriteId = SPRITE_NONE;
    sData->iconSpriteId = SPRITE_NONE;
    sData->hpBarSpriteId = SPRITE_NONE;
    sData->hpBarLeftEndcapSpriteId = SPRITE_NONE;
    sData->hpBarRightEndcapSpriteId = SPRITE_NONE;
    sData->statusSpriteId = SPRITE_NONE;
    sData->teraTypeSpriteId = SPRITE_NONE;
    sData->gimmickSpriteId = SPRITE_NONE;
    sData->effectsScrollbarSpriteId = SPRITE_NONE;
    sData->typeIconSpriteIds[0] = SPRITE_NONE;
    sData->typeIconSpriteIds[1] = SPRITE_NONE;

    for (u32 i = 0; i < B_INFO_DETAIL_STAT_ROW_COUNT; i++)
    {
        for (u32 j = 0; j < B_INFO_DETAIL_STAT_PIPS_PER_ROW; j++)
            sData->statPipSpriteIds[i][j] = SPRITE_NONE;
    }

    for (u32 i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        sData->cards[i].hpBarSpriteId = SPRITE_NONE;
        sData->cards[i].monIconSpriteId = SPRITE_NONE;
        sData->cards[i].gimmickSpriteId = SPRITE_NONE;
        sData->cards[i].statusSpriteId = SPRITE_NONE;
        sData->cards[i].updateSpriteId = SPRITE_NONE;
        sData->cards[i].hpBarLeftEndcapSpriteId = SPRITE_NONE;
        sData->cards[i].hpBarRightEndcapSpriteId = SPRITE_NONE;
    }
}

static void BattleInfoInitBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(0);
    CpuFill16(0, (void *)BG_CHAR_ADDR(0), BG_CHAR_SIZE);
    CpuFill16(0, (void *)BG_CHAR_ADDR(2), BG_CHAR_SIZE);
    CpuFill16(0, (void *)BG_CHAR_ADDR(3), BG_CHAR_SIZE);

    InitBgsFromTemplates(0, sBattleInfoMenuBgTemplates, ARRAY_COUNT(sBattleInfoMenuBgTemplates));
    SetBgTilemapBuffer(B_INFO_TEXT_BG, sData->bg0Tilemap);
    SetBgTilemapBuffer(B_INFO_BACKDROP_BG, sData->bg1Tilemap);
    SetBgTilemapBuffer(B_INFO_ICON_BG, sData->bg2Tilemap);
    FillBgTilemapBufferRect(B_INFO_TEXT_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    FillBgTilemapBufferRect(B_INFO_BACKDROP_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    FillBgTilemapBufferRect(B_INFO_ICON_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);
    CopyBgTilemapBufferToVram(B_INFO_ICON_BG);

    ResetAllBgsCoordinates();
    LoadBgTiles(B_INFO_BACKDROP_BG, sBattleInfoMenuBgTiles, sizeof(sBattleInfoMenuBgTiles), 0);
    LoadPalette(sBattleInfoMenuBgPalette, BG_PLTT_ID(0), sizeof(sBattleInfoMenuBgPalette));
    LoadPalette(gBattleInfoTextPalette, BG_PLTT_ID(B_INFO_TEXT_PAL), PLTT_SIZE_4BPP);
    LoadPalette(sBattleInfoTextExtraColors, BG_PLTT_ID(B_INFO_TEXT_PAL) + B_INFO_TEXT_COLOR_GOLD, sizeof(sBattleInfoTextExtraColors));

    // Jade: card/panel chrome on BG1 after the stock tiles, condition icons on BG2
    LoadBgTiles(B_INFO_BACKDROP_BG, sBattleInfoChrome_Gfx, BINFO_CHROME_TILE_COUNT * TILE_SIZE_4BPP, B_INFO_CHROME_TILE_BASE);
    for (u32 i = 0; i < BINFO_CHROME_COUNT; i++)
        LoadPalette(sBattleInfoChromePals[i], BG_PLTT_ID(B_INFO_CHROME_PAL_BASE + i), sizeof(sBattleInfoChromePals[i]));
    for (u32 i = 0; i < ARRAY_COUNT(sBattleInfoIconSheets); i++)
    {
        const struct BattleInfoIconSheet *sheet = &sBattleInfoIconSheets[i];
        LoadBgTiles(B_INFO_ICON_BG, sheet->gfx, sheet->tiles * TILE_SIZE_4BPP, sheet->firstTile);
        LoadPalette(sheet->pal, BG_PLTT_ID(sheet->palette), PLTT_SIZE_4BPP);
    }

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(B_INFO_BACKDROP_BG);
    ShowBg(B_INFO_ICON_BG);
    ShowBg(B_INFO_TEXT_BG);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
}

static void BattleInfoInit(void)
{
    LoadMonIconPalettes();
    LoadPartyMenuAilmentGfx();
    LoadSpriteSheet(&sSpriteSheet_BattleInfoHpBar);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoHpBarLeftEndcap);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoHpBarRightEndcap);
    LoadSpritePalette(&sSpritePalette_BattleInfoHpBar);
    LoadSpritePalette(&sSpritePalette_BattleInfoHpBarEndcap);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoUpdateIcon);
    LoadCompressedSpriteSheet(&gSpriteSheet_MoveTypes);
    LoadSpritePaletteInSlot(&(struct SpritePalette){ .data = gMoveTypes_Pal,      .tag = gSpriteTemplate_MoveTypes.paletteTag }, 13);
    LoadSpritePaletteInSlot(&(struct SpritePalette){ .data = gMoveTypes_Pal + 16, .tag = B_INFO_MOVE_TYPES_PAL_TAG_1 }, 14);
    LoadSpritePaletteInSlot(&(struct SpritePalette){ .data = gMoveTypes_Pal + 32, .tag = B_INFO_MOVE_TYPES_PAL_TAG_2 }, 15);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoDetailEffectsScrollbar);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoCursor);
    LoadIndicatorSpritesGfx();
    Overview_CreateWindows();
    sData->selectedCard = GetDefaultCard();
    Overview_Enter();
}

static void Overview_Exit(void)
{
    DestroySpriteById(&sData->cursorSpriteId);

    for (u32 i = 0; i < GetCardCount(); i++)
        DestroyOverviewCardSprites(&sData->cards[i]);

    Overview_ClearWindows();
}

static void Overview_CreateWindows(void)
{
    InitWindows(sBattleInfoMenuWindowTemplates);
    Overview_ClearWindows();
}

static void Detail_Enter(void)
{
    DestroySpriteById(&sData->cursorSpriteId);

    sData->page = B_INFO_PAGE_DETAIL;
    sData->iconSpriteId = SPRITE_NONE;
    sData->hpBarSpriteId = SPRITE_NONE;
    sData->statusSpriteId = SPRITE_NONE;
    sData->teraTypeSpriteId = SPRITE_NONE;
    sData->gimmickSpriteId = SPRITE_NONE;
    LoadBackdropAssets();
    BackdropLoadBaseTilemap();
    FillBgTilemapBufferRect(B_INFO_TEXT_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
    Detail_CreateWindows();
    Detail_DrawBoxRow();
    Detail_InitEffectsList();
    Detail_CreateStatPips();
    Detail_RefreshStatPips();
    Detail_RefreshHeader();
    Detail_RefreshItemAbilityWindow();
    Detail_RefreshStatsWindow();
    Detail_RefreshIcon();
    Detail_RefreshHpBar();
    Detail_RefreshStatusIcon();
    Detail_RefreshTypeIcons();
    ShowBg(B_INFO_BACKDROP_BG);
    ShowBg(B_INFO_ICON_BG);
    ShowBg(B_INFO_TEXT_BG);
}

static void Detail_Exit(void)
{
    Detail_DestroyWindows();
    Detail_DestroyHpBar();
    Detail_DestroyStatusIcon();
    Detail_DestroyTeraTypeIndicator();
    Detail_DestroyGimmickIndicator();
    Detail_DestroyTypeIcons();
    Detail_DestroyStatPips();
    DestroySpriteById(&sData->effectsScrollbarSpriteId);
    DestroySpriteById(&sData->cursorSpriteId);
    Detail_DestroyIconSprite();
    sData->activeEffectsCount = 0;
    sData->effectRowCount = 0;
    sData->effectsCursor = 0;
    sData->effectsScroll = 0;

    FillBgTilemapBufferRect(B_INFO_TEXT_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
    ClearIconRect(0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT);
    CopyBgTilemapBufferToVram(B_INFO_ICON_BG);
}

static void Detail_CreateWindows(void)
{
    for (u32 i = 0; i < WIN_DETAIL_COUNT; i++)
        sData->windowIds[i] = WINDOW_NONE;

    for (u32 i = 0; i < WIN_DETAIL_COUNT; i++)
    {
        if (i == WIN_DETAIL_ITEM_ABILITY)
            continue;

        sData->windowIds[i] = AddWindow(&sBattleInfoDetailWindowTemplates[i]);
        if (sData->windowIds[i] != WINDOW_NONE)
            Detail_ResetWithTransparentTextColor(sData->windowIds[i]);
    }

    sData->windowIds[WIN_DETAIL_ITEM_ABILITY] = sData->windowIds[WIN_DETAIL_HEADER];
}

static void Detail_DestroyWindows(void)
{
    u32 mergedInfoWindowId = sData->windowIds[WIN_DETAIL_HEADER];

    for (u32 i = 0; i < WIN_DETAIL_COUNT; i++)
    {
        u32 windowId = sData->windowIds[i];

        if (windowId == WINDOW_NONE)
            continue;

        if (i == WIN_DETAIL_ITEM_ABILITY && windowId == mergedInfoWindowId)
        {
            sData->windowIds[i] = WINDOW_NONE;
            continue;
        }

        FillWindowPixelBuffer(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_TRANSPARENT));
        ClearWindowTilemap(windowId);
        CopyWindowToVram(windowId, COPYWIN_GFX);
        RemoveWindow(windowId);
        sData->windowIds[i] = WINDOW_NONE;
    }

    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
}

static void Detail_DestroyHpBar(void)
{
    DestroySpriteById(&sData->hpBarSpriteId);

    DestroyHpBarEndcaps(&sData->hpBarLeftEndcapSpriteId, &sData->hpBarRightEndcapSpriteId);
    FreeSpriteTilesByTag(B_INFO_DETAIL_HP_BAR_TILE_TAG);
}

static void SetHpBarEndcapInvisible(u32 hpBarEndcap)
{
    if (hpBarEndcap == SPRITE_NONE)
        return;
    gSprites[hpBarEndcap].invisible = TRUE;
}

static void Detail_RefreshHpBar(void)
{
    enum BattlerId battler = GetSelectedBattler();
    u32 hp = gBattleMons[battler].hp;
    u32 maxHp = gBattleMons[battler].maxHP;
    struct Sprite *sprite;

    if (sData->hpBarSpriteId == SPRITE_NONE)
    {
        sData->hpBarSpriteId = CreateHpBarSprite(B_INFO_DETAIL_HP_BAR_TILE_TAG, 21, 70);
        CreateHpBarEndcaps(&sData->hpBarLeftEndcapSpriteId, &sData->hpBarRightEndcapSpriteId);
    }

    sprite = &gSprites[sData->hpBarSpriteId];
    sprite->x = 21;
    sprite->y = 70;

    if (maxHp <= 0)
    {
        sprite->invisible = TRUE;
        SetHpBarEndcapInvisible(sData->hpBarLeftEndcapSpriteId);
        SetHpBarEndcapInvisible(sData->hpBarRightEndcapSpriteId);
        return;
    }

    UpdateHpBarTilesWithWidth(
        sData->hpBarSpriteId, hp, maxHp,
        B_INFO_DETAIL_HEALTHBAR_PIXELS,
        B_INFO_DETAIL_HP_BAR_SEGMENTS
    );

    sprite->invisible = FALSE;
    UpdateHpBarEndcaps(
        sData->hpBarLeftEndcapSpriteId,
        sData->hpBarRightEndcapSpriteId,
        21, 70, B_INFO_DETAIL_HP_BAR_SEGMENTS
    );
}

static void Detail_DestroyStatusIcon(void)
{
    DestroySpriteById(&sData->statusSpriteId);
}

static void Detail_RefreshStatusIcon(void)
{
    u32 ailment = GetAilmentFromBattler(GetSelectedBattler());

    Detail_DestroyStatusIcon();

    if (ailment == AILMENT_NONE || ailment == AILMENT_PKRS)
        return;

    sData->statusSpriteId = CreateSprite(&gSpriteTemplate_StatusIcons, 46, 66, 0);
    StartSpriteAnim(&gSprites[sData->statusSpriteId], ailment - 1);
    gSprites[sData->statusSpriteId].oam.priority = 0;
}

static void Detail_DestroyTeraTypeIndicator(void)
{
    DestroySpriteById(&sData->teraTypeSpriteId);
    FreeSpriteTilesByTag(B_INFO_DETAIL_TERA_TYPE_TILE_TAG);
}

static void Detail_RefreshTeraTypeIndicator(void)
{
    u32 windowId = sData->windowIds[WIN_DETAIL_HEADER];
    struct SpriteSheet sheet;
    struct SpriteTemplate template = sSpriteTemplate_BattleInfoDetailGimmick;

    Detail_DestroyTeraTypeIndicator();

    if (!FlagGet(B_FLAG_TERA_ORB_CHARGED))
        return;

    enum Type teraType = GetBattlerTeraType(GetSelectedBattler());
    const u32 *indicatorData = GetTeraIndicatorSpriteSrc(teraType);
    if (indicatorData == NULL)
        return;

    sheet.data = (const u8 *)indicatorData;
    sheet.size = B_INFO_DETAIL_GIMMICK_GFX_SIZE;
    sheet.tag = B_INFO_DETAIL_TERA_TYPE_TILE_TAG;
    LoadSpriteSheet(&sheet);

    template.tileTag = B_INFO_DETAIL_TERA_TYPE_TILE_TAG;
    template.paletteTag = TAG_TERA_INDICATOR_PAL;

    u32 windowLeftPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT) * 8;
    u32 windowTopPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP) * 8;
    sData->teraTypeSpriteId = CreateSprite(&template, windowLeftPx + 24 + (B_INFO_DETAIL_GIMMICK_W / 2), windowTopPx + 23, 0);

    if (sData->teraTypeSpriteId != SPRITE_NONE)
        gSprites[sData->teraTypeSpriteId].oam.priority = 0;
}

static const u8 *GetGimmickIndicatorData(enum BattlerId battler, u32 *palTag)
{
    const u32 *indicatorData = GetIndicatorSpriteSrc(battler);

    *palTag = GetIndicatorPalTag(battler);
    if (indicatorData == NULL || *palTag == TAG_NONE)
        return NULL;

    return (const u8 *)indicatorData;
}

static void Detail_DestroyGimmickIndicator(void)
{
    DestroySpriteById(&sData->gimmickSpriteId);
    FreeSpriteTilesByTag(B_INFO_DETAIL_GIMMICK_TILE_TAG);
}

static void Detail_RefreshGimmickIndicator(void)
{
    u32 windowId = sData->windowIds[WIN_DETAIL_HEADER];
    struct SpriteTemplate template = sSpriteTemplate_BattleInfoDetailGimmick;

    Detail_DestroyGimmickIndicator();

    u32 palTag;
    const u8 *indicatorData = GetGimmickIndicatorData(GetSelectedBattler(), &palTag);
    if (indicatorData == NULL || palTag == 0)
        return;

    struct SpriteSheet sheet = {
        .data = indicatorData,
        .size = B_INFO_DETAIL_GIMMICK_GFX_SIZE,
        .tag = B_INFO_DETAIL_GIMMICK_TILE_TAG,
    };
    LoadSpriteSheet(&sheet);

    template.paletteTag = palTag;
    u32 windowLeftPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT) * 8;
    u32 windowTopPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP) * 8;
    u32 indicatorLeftPx = windowLeftPx + 2;
    u32 indicatorTopPx = windowTopPx + 33;

    sData->gimmickSpriteId = CreateSprite(&template, indicatorLeftPx + (B_INFO_DETAIL_GIMMICK_W / 2), indicatorTopPx + (B_INFO_DETAIL_GIMMICK_H / 2), 0);

    if (sData->gimmickSpriteId != SPRITE_NONE)
        gSprites[sData->gimmickSpriteId].oam.priority = 0;
}

static void Detail_RefreshHeader(void)
{
    u32 windowId = sData->windowIds[WIN_DETAIL_HEADER];
    struct Pokemon *mon = GetBattlerMon(GetSelectedBattler());

    Detail_ResetWithTransparentTextColor(windowId);
    s32 genderX = WindowWidthPx(windowId) - 2 - B_INFO_GENDER_W;
    u8 maxLevelText[2] = { CHAR_EXTRA_SYMBOL, CHAR_LV_2 };

    ConvertIntToDecimalStringN(maxLevelText + 2, 999, STR_CONV_MODE_LEFT_ALIGN, 3);

    s32 levelMaxWidth = GetStringWidth(FONT_SMALL, maxLevelText, 0);
    s32 levelX = genderX - 2 - levelMaxWidth;
    levelX = max(levelX, 2);

    struct PrintText text = {
        .windowId = windowId,
        .color = sTextColor_BattleInfo_Default,
        .speed = TEXT_SKIP_DRAW,
    };

    Detail_PrintMonName(text, mon, levelX);
    Detail_DisplayMonGender(text, mon, genderX);
    Detail_DisplayMonLevel(text, mon, levelX);
    Detail_DisplayGimmickIndicator(text);

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Detail_PrintMonName(struct PrintText text, struct Pokemon *mon, s32 levelX)
{
    u8 monName[POKEMON_NAME_LENGTH + 1];
    GetMonData(mon, MON_DATA_NICKNAME, monName);
    u32 maxNameWidth = max(levelX - 4, 16);
    text.font = GetFontIdToFit(monName, FONT_NORMAL, 0, maxNameWidth);
    text.left = 4;
    text.top = 2;
    text.string = monName;
    PrintTextOnWindow(&text);
}

static void Detail_DisplayMonGender(struct PrintText text, struct Pokemon *mon, s32 genderX)
{
    enum Gender gender = GetMonGender(mon);

    if (gender == MON_MALE || gender == MON_FEMALE)
    {
        text.color = (gender == MON_MALE) ? sTextColor_BattleInfo_Male : sTextColor_BattleInfo_Female;

        u8 genderSymbol[2];
        genderSymbol[0] = (gender == MON_MALE) ? CHAR_MALE : CHAR_FEMALE;
        genderSymbol[1] = EOS;
        text.font = FONT_SMALL;
        text.left = genderX;
        text.top = 2;
        text.string = genderSymbol;
        PrintTextOnWindow(&text);
    }
}

static void Detail_DisplayMonLevel(struct PrintText text, struct Pokemon *mon, s32 levelX)
{
    u32 level = GetMonData(mon, MON_DATA_LEVEL);
    u8 levelText[2] = { CHAR_EXTRA_SYMBOL, CHAR_LV_2 };
    ConvertIntToDecimalStringN(levelText + 2, level, STR_CONV_MODE_LEFT_ALIGN, 3);

    text.font = FONT_SMALL;
    text.left = levelX;
    text.top = 2;
    text.string = levelText;
    PrintTextOnWindow(&text);
}

static void Detail_DisplayGimmickIndicator(struct PrintText text)
{
    Detail_DestroyGimmickIndicator();

    if (FlagGet(B_FLAG_TERA_ORB_CHARGED) && IsOnPlayerSide(GetSelectedBattler()))
    {
        text.font = FONT_SMALL_NARROWER;
        text.left = 2;
        text.top = 14;
        text.string = COMPOUND_STRING("Tera\nType:");
        PrintTextOnWindow(&text);
        Detail_RefreshTeraTypeIndicator();
    }
    else
    {
        Detail_DestroyTeraTypeIndicator();
    }

    Detail_RefreshGimmickIndicator();
}

static void Detail_RefreshIcon(void)
{
    struct Pokemon *mon;
    enum Species species;
    u32 personality;

    Detail_DestroyIconSprite();

    mon = GetBattlerMon(GetSelectedBattler());
    species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);

    sData->iconSpriteId = CreateMonIcon(species, SpriteCB_MonIcon, 33, 52, 0, personality);
    if (sData->iconSpriteId != SPRITE_NONE)
        gSprites[sData->iconSpriteId].oam.priority = 0;
}

static void Detail_DestroyTypeIcons(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sData->typeIconSpriteIds); i++)
        DestroySpriteById(&sData->typeIconSpriteIds[i]);
}

static void Detail_RefreshTypeIcons(void)
{
    enum BattlerId battler = GetSelectedBattler();
    enum Type type1 = gBattleMons[battler].types[0];
    enum Type type2 = gBattleMons[battler].types[1];
    u32 windowId = sData->windowIds[WIN_DETAIL_HEADER];

    Detail_DestroyTypeIcons();

    if (GetActiveGimmick(battler) == GIMMICK_TERA)
    {
        type1 = GetBattlerTeraType(battler);
        type2 = type1;
    }

    // Project Jade (G24-h): a "?" until PROF. BIRCH has updated the POKéDEX
    if (!IsOnPlayerSide(battler) && !JadeBattle_HasTypeAnalysis())
        type1 = type2 = TYPE_MYSTERY;

    s32 windowLeftPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT) * 8;
    s32 windowTopPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP) * 8;

    s32 rightAlignedTypeRightPx = windowLeftPx + WindowWidthPx(windowId) - 2;
    s32 type2LeftPx = rightAlignedTypeRightPx - 32;
    s32 type1LeftPx = type2LeftPx - 33;

    u32 spriteId = CreateSprite(&gSpriteTemplate_MoveTypes, type1LeftPx + 16, windowTopPx + 25, 0);

    StartSpriteAnim(&gSprites[spriteId], type1);
    gSprites[spriteId].oam.paletteNum = gTypesInfo[type1].palette;
    gSprites[spriteId].oam.priority = 0;
    sData->typeIconSpriteIds[0] = spriteId;

    if (type2 == type1)
        return;

    spriteId = CreateSprite(&gSpriteTemplate_MoveTypes, type2LeftPx + 16, windowTopPx + 25, 0);

    StartSpriteAnim(&gSprites[spriteId], type2);
    gSprites[spriteId].oam.paletteNum = gTypesInfo[type2].palette;
    gSprites[spriteId].oam.priority = 0;
    sData->typeIconSpriteIds[1] = spriteId;
}

static void Detail_DrawBoxRow(void)
{
    enum BattleSide side = GetBattlerSide(GetSelectedBattler());
    u32 width = 15;

    if (side == B_SIDE_OPPONENT)
    {
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_OPPONENT_TOP_LEFT, B_INFO_BG_TILE_DETAIL_OPPONENT_TOP_EDGE, B_INFO_BG_TILE_DETAIL_OPPONENT_TOP_RIGHT, 0, 1, 0, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_OPPONENT_SIDE_LEFT, B_INFO_BG_TILE_DETAIL_OPPONENT_FILL, B_INFO_BG_TILE_DETAIL_OPPONENT_SIDE_RIGHT, 0, 1, 1, width);
        for (u32 i = 10; i < 19; i++)
            DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_OPPONENT_SIDE_LEFT, B_INFO_BG_TILE_DETAIL_OPPONENT_FILL, B_INFO_BG_TILE_DETAIL_OPPONENT_SIDE_RIGHT, 0, 1, i, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_OPPONENT_BOTTOM_LEFT, B_INFO_BG_TILE_DETAIL_OPPONENT_BOTTOM_EDGE, B_INFO_BG_TILE_DETAIL_OPPONENT_BOTTOM_RIGHT, 0, 1, 19, width);
    }
    else
    {
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_PLAYER_TOP_LEFT, B_INFO_BG_TILE_DETAIL_PLAYER_TOP_EDGE, B_INFO_BG_TILE_DETAIL_PLAYER_TOP_RIGHT, 0, 1, 0, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_PLAYER_SIDE_LEFT, B_INFO_BG_TILE_DETAIL_PLAYER_FILL, B_INFO_BG_TILE_DETAIL_PLAYER_SIDE_RIGHT, 0, 1, 1, width);
        for (u32 i = 10; i < 19; i++)
            DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_PLAYER_SIDE_LEFT, B_INFO_BG_TILE_DETAIL_PLAYER_FILL, B_INFO_BG_TILE_DETAIL_PLAYER_SIDE_RIGHT, 0, 1, i, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_PLAYER_BOTTOM_LEFT, B_INFO_BG_TILE_DETAIL_PLAYER_BOTTOM_EDGE, B_INFO_BG_TILE_DETAIL_PLAYER_BOTTOM_RIGHT, 0, 1, 19, width);
    }
}

static void Detail_SetStatPipSpriteGraphic(u32 spriteId, u32 tileTag)
{
    u32 tileStart;

    if (spriteId == SPRITE_NONE)
        return;

    tileStart = GetSpriteTileStartByTag(tileTag);

    if (tileStart == 0xFFFF)
        return;

    gSprites[spriteId].oam.tileNum = tileStart;
}

static void Detail_CreateStatPips(void)
{
    u32 windowId = sData->windowIds[WIN_DETAIL_STATS];

    Detail_DestroyStatPips();

    LoadSpritePaletteInSlot(&(struct SpritePalette){
        .data = gBattleInfoTextPalette,
        .tag = B_INFO_DETAIL_STAT_PIP_PAL_TAG,
    }, B_INFO_DETAIL_STAT_PIP_PAL_NUM);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoDetailStatPipDot);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoDetailStatPipUp);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoDetailStatPipDown);

    s32 windowLeftPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT) * 8;
    s32 windowTopPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP) * 8;

    for (u32 row = 0; row < B_INFO_DETAIL_STAT_ROW_COUNT; row++)
    {
        s32 rowY = windowTopPx + Detail_GetStatRowTextY(row) + 8;

        for (u32 col = 0; col < B_INFO_DETAIL_STAT_PIPS_PER_ROW; col++)
        {
            u32 spriteId = CreateSprite(&sSpriteTemplate_BattleInfoDetailStatPip,
                                       windowLeftPx + 48 + col * 8,
                                       rowY, 0);
            sData->statPipSpriteIds[row][col] = spriteId;

            if (spriteId == SPRITE_NONE)
                continue;

            gSprites[spriteId].invisible = FALSE;
            gSprites[spriteId].oam.priority = 0;
        }
    }
}

static void Detail_DestroyStatPips(void)
{
    for (u32 row = 0; row < B_INFO_DETAIL_STAT_ROW_COUNT; row++)
    {
        for (u32 col = 0; col < B_INFO_DETAIL_STAT_PIPS_PER_ROW; col++)
        {
            u32 spriteId = sData->statPipSpriteIds[row][col];

            if (spriteId == SPRITE_NONE)
                continue;
            DestroySprite(&gSprites[spriteId]);
            sData->statPipSpriteIds[row][col] = SPRITE_NONE;
        }
    }

    FreeSpriteTilesByTag(B_INFO_DETAIL_STAT_PIP_DOT_TILE_TAG);
    FreeSpriteTilesByTag(B_INFO_DETAIL_STAT_PIP_UP_TILE_TAG);
    FreeSpriteTilesByTag(B_INFO_DETAIL_STAT_PIP_DOWN_TILE_TAG);
    FreeSpritePaletteByTag(B_INFO_DETAIL_STAT_PIP_PAL_TAG);
}

static void Detail_RefreshStatPips(void)
{
    enum BattlerId battler = GetSelectedBattler();

    for (u32 row = 0; row < B_INFO_DETAIL_STAT_ROW_COUNT; row++)
    {
        s32 delta = gBattleMons[battler].statStages[sBattleInfoDetailStatIds[row]] - DEFAULT_STAT_STAGE;
        u32 absDelta = (delta >= 0) ? delta : -delta;
        u32 tileTag = B_INFO_DETAIL_STAT_PIP_DOT_TILE_TAG;

        if (absDelta > B_INFO_DETAIL_STAT_PIPS_PER_ROW)
            absDelta = B_INFO_DETAIL_STAT_PIPS_PER_ROW;

        if (delta > 0)
            tileTag = B_INFO_DETAIL_STAT_PIP_UP_TILE_TAG;
        else if (delta < 0)
            tileTag = B_INFO_DETAIL_STAT_PIP_DOWN_TILE_TAG;

        for (u32 col = 0; col < B_INFO_DETAIL_STAT_PIPS_PER_ROW; col++)
        {
            u32 spriteId = sData->statPipSpriteIds[row][col];
            u32 currentTag = (col < absDelta) ? tileTag : B_INFO_DETAIL_STAT_PIP_DOT_TILE_TAG;

            Detail_SetStatPipSpriteGraphic(spriteId, currentTag);
        }
    }
}

static void Detail_CycleBattler(s32 direction)
{
    Detail_DestroyGimmickIndicator();
    Detail_DestroyTeraTypeIndicator();

    if (direction < 0)
        Detail_PreviousBattler();
    else
        Detail_NextBattler();

    Detail_RefreshIcon();
    Detail_RefreshHpBar();
    Detail_RefreshStatusIcon();
    Detail_RefreshTypeIcons();
    Detail_RefreshHeader();
    Detail_DrawBoxRow();
    Detail_RefreshItemAbilityWindow();
    Detail_RefreshStatPips();
    Detail_RefreshStatsWindow();
    Detail_InitEffectsList();
}

static void Detail_PreviousBattler(void)
{
    do {
        if (sData->selectedCard == 0)
            sData->selectedCard = GetCardCount() - 1;
        else
            sData->selectedCard--;
    } while (!CanViewCard(GetSelectedBattler()));
}

static void Detail_NextBattler(void)
{
    do {
        sData->selectedCard++;
        if (sData->selectedCard >= GetCardCount())
            sData->selectedCard = 0;
    } while (!CanViewCard(GetSelectedBattler()));
}

static void TryAddActiveWeather(enum BattleInfoLabels label, enum BattleSide side)
{
    if (gBattleStruct->weatherDuration > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = gBattleStruct->weatherDurationTotal,
            .remaining = gBattleStruct->weatherDuration,
        };

        if (ShouldShowIncreasedDuration(gBattleStruct->weatherSide))
        {
            TryAddActiveStatusTimer(label, timer.remaining, timer.extendedTotal, side);
        }
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveStatusTimer(label, timer.remaining, timer.baseTotal, side);
        }
    }
    else
    {
        TryAddActiveStatus(label, PERMANENT_STATUS, side);
    }
}

static void TryAddActiveTerrain(enum BattleInfoLabels status, enum BattleSide side)
{
    if (gFieldTimers.terrainTimer > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = gFieldTimers.terrainTimerTotal,
            .remaining = gFieldTimers.terrainTimer,
        };

        if (ShouldShowIncreasedDuration(gFieldTimers.terrainSide))
        {
            TryAddActiveStatusTimer(status, timer.remaining, timer.extendedTotal, side);
        }
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveStatusTimer(status, timer.remaining, timer.baseTotal, side);
        }
    }
    else
    {
        TryAddActiveStatus(status, PERMANENT_STATUS, side);
    }
}

static void TryAddActiveScreen(enum BattleInfoLabels label, u32 sideStatus, u32 remaining, u32 extendedTotal, enum BattleSide side)
{
    if (remaining > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = extendedTotal,
            .remaining = remaining,
        };

        if (ShouldShowIncreasedDuration(side))
        {
            TryAddActiveStatusTimer(label, timer.remaining, timer.extendedTotal, side);
        }
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveSideStatus(label, sideStatus, timer.remaining, timer.baseTotal, side);
        }
    }
    else
    {
        TryAddActiveSideStatus(label, sideStatus, PERMANENT_STATUS, 0, side);
    }
}

static bool32 ShouldShowIncreasedDuration(enum BattleSide side)
{
    if (side == B_SIDE_PLAYER)
        return TRUE;

    if (B_INFO_ALWAYS_SHOW_ACCURATE_DURATION)
        return TRUE;

    return FALSE;
}

static void SetRemainingDuration(struct DisplayTimer *timer)
{
    if (timer->extendedTotal == timer->baseTotal)
        return;

    s32 durationDifference = timer->extendedTotal - timer->baseTotal;

    if (timer->remaining == durationDifference)
        timer->baseTotal = timer->extendedTotal;
    else
        timer->remaining = timer->remaining - durationDifference;
}

static void TryAddActiveFieldStatus(enum BattleInfoLabels label, u32 fieldStatus, u32 timer, u32 totalTimer, enum BattleSide side)
{
    if ((gFieldStatuses & fieldStatus) == 0)
        return;

    if (timer > 0)
        TryAddActiveStatusTimer(label, timer, totalTimer, side);
    else
        TryAddActiveStatus(label, PERMANENT_STATUS, side);
}

static void TryAddActiveSideStatus(enum BattleInfoLabels label, u32 sideStatus, u32 timer, u32 totalTimer, enum BattleSide side)
{
    if (!sideStatus)
        return;

    if (timer > 0)
        TryAddActiveStatusTimer(label, timer, totalTimer, side);
    else
        TryAddActiveStatus(label, PERMANENT_STATUS, side);
}

static void TryAddActiveStatus(enum BattleInfoLabels label, u32 timerOrFlag, enum BattleSide side)
{
    bool32 isNotTimer = FALSE;
    TryAddActiveStatusInternal(label, timerOrFlag, 0, side, isNotTimer);
}

static void TryAddActiveStatusTimer(enum BattleInfoLabels label, u32 remaining, u32 baseTotal, enum BattleSide side)
{
    bool32 isTimer = TRUE;
    TryAddActiveStatusInternal(label, remaining, baseTotal, side, isTimer);
}

static void TryAddActiveStatusInternal(enum BattleInfoLabels label, u32 timerOrFlag, u32 baseTotal, enum BattleSide side, bool32 isTimer)
{
    if (label == INFO_NONE)
        return;

    if (timerOrFlag == 0)
        return;

    if (sData->activeEffectsCount >= B_INFO_DETAIL_MAX_ACTIVE_EFFECTS)
        return;

    if (baseTotal == 0)
        baseTotal = timerOrFlag;

    struct BattleInfo entry = {0};

    if (isTimer)
    {
        entry.durationRemaining = timerOrFlag;
        entry.baseTotalDuration = baseTotal;
        entry.durationKnown = TRUE;
    }

    entry.label = label;
    entry.setterSide = side;
    entry.group = sData->buildGroup;

    sData->activeEffects[sData->activeEffectsCount++] = entry;
}

static enum BattleInfoLabels GetStatusEffectFromWeather(void)
{
    switch (GetBattleWeather(gBattleWeather))
    {
    case BATTLE_WEATHER_NONE:          return INFO_NONE;
    case BATTLE_WEATHER_RAIN:          return INFO_RAIN;
    case BATTLE_WEATHER_RAIN_DOWNPOUR: return INFO_RAIN;
    case BATTLE_WEATHER_RAIN_PRIMAL:   return INFO_HEAVY_RAIN;
    case BATTLE_WEATHER_SUN:           return INFO_HARSH_SUNLIGHT;
    case BATTLE_WEATHER_SUN_PRIMAL:    return INFO_EXTREMELY_HARSH_SUNLIGHT;
    case BATTLE_WEATHER_SANDSTORM:     return INFO_SANDSTORM;
    case BATTLE_WEATHER_HAIL:          return INFO_SNOW;
    case BATTLE_WEATHER_SNOW:          return INFO_SNOW;
    case BATTLE_WEATHER_FOG:           return INFO_FOG;
    case BATTLE_WEATHER_STRONG_WINDS:  return INFO_STRONG_WINDS;
    case BATTLE_WEATHER_COUNT:         return INFO_NONE;
    }

    return INFO_NONE;
}

static enum BattleInfoLabels GetStatusEffectFromTerrain(void)
{
    switch (gFieldTimers.terrain)
    {
    case B_TERRAIN_ELECTRIC: return INFO_ELECTRIC_TERRAIN;
    case B_TERRAIN_GRASSY:   return INFO_GRASSY_TERRAIN;
    case B_TERRAIN_MISTY:    return INFO_MISTY_TERRAIN;
    case B_TERRAIN_PSYCHIC:  return INFO_PSYCHIC_TERRAIN;
    case B_TERRAIN_NONE:     return INFO_NONE;
    case B_TERRAIN_COUNT:    return INFO_NONE;
    }

    return INFO_NONE;
}

static enum BattleInfoLabels GetInfoFromSemiInvulnerableState(u32 semiInvulnerable)
{
    switch (semiInvulnerable)
    {
    case STATE_UNDERGROUND:       return INFO_UNDERGROUND;
    case STATE_UNDERWATER:        return INFO_SUBMERGED;
    case STATE_ON_AIR:            return INFO_SKY_HIGH;
    case STATE_PHANTOM_FORCE:     return INFO_CONCEALED;
    case STATE_SKY_DROP_ATTACKER: return INFO_SKY_HIGH;
    case STATE_SKY_DROP_TARGET:   return INFO_SKY_HIGH;
    }

    return INFO_NONE;
}

static void TryAddActiveDamageNonTypes(enum BattleSide side)
{
    if (!(gSideStatuses[side] & SIDE_STATUS_DAMAGE_NON_TYPES))
        return;

    switch (gSideTimers[side].damageNonTypesType)
    {
    case TYPE_FIRE:
        TryAddActiveStatus(INFO_G_MAX_WILDFIRE, PERMANENT_STATUS, side);
        break;
    case TYPE_ROCK:
        TryAddActiveStatus(INFO_G_MAX_VOLCALITH, PERMANENT_STATUS, side);
        break;
    case TYPE_GRASS:
        TryAddActiveStatus(INFO_G_MAX_VINE_LASH, PERMANENT_STATUS, side);
        break;
    case TYPE_WATER:
        TryAddActiveStatus(INFO_G_MAX_CANNONADE, PERMANENT_STATUS, side);
        break;
    default:
        break;
    }
}

static void TryAddActiveThirdType(enum BattlerId battler, enum BattleSide side)
{
    enum Type types[3];
    GetBattlerTypes(battler, FALSE, types);
    switch (types[2])
    {
    case TYPE_GHOST:
        TryAddActiveStatus(INFO_TRICK_OR_TREAT, TRUE, side);
        break;
    case TYPE_GRASS:
        TryAddActiveStatus(INFO_FORESTS_CURSE, TRUE, side);
        break;
    default:
        break;
    }
}

static void Detail_CopyTextToFit(u8 *dst, const u8 *src, u32 fontId, u32 maxWidth)
{
    const u8 *in = src;
    u8 *out = dst;

    if (maxWidth == 0)
    {
        dst[0] = EOS;
        return;
    }

    while (*in != EOS)
    {
        *out = *in;
        out[1] = EOS;
        if (GetStringWidth(fontId, dst, 0) > maxWidth)
        {
            *out = EOS;
            break;
        }
        out++;
        in++;
    }
    *out = EOS;
}

static void Detail_SetDescriptionPlaceholder(enum BattleInfoLabels label)
{
    gStringVar1[0] = EOS;
    switch (label)
    {
    case INFO_ENCORE:
        StringCopy(gStringVar1, COMPOUND_STRING("its last move"));
        break;
    case INFO_MOVE_DISABLED:
        StringCopy(gStringVar1, COMPOUND_STRING("A move"));
        break;
    case INFO_G_MAX_WILDFIRE:
        StringCopy(gStringVar1, COMPOUND_STRING("Fire"));
        break;
    case INFO_G_MAX_VOLCALITH:
        StringCopy(gStringVar1, COMPOUND_STRING("Rock"));
        break;
    case INFO_G_MAX_VINE_LASH:
        StringCopy(gStringVar1, COMPOUND_STRING("Grass"));
        break;
    case INFO_G_MAX_CANNONADE:
        StringCopy(gStringVar1, COMPOUND_STRING("Water"));
        break;
    default:
        StringCopy(gStringVar1, COMPOUND_STRING(""));
        break;
    }
}

static void Detail_ClampTextLines(u8 *text, u32 maxLines)
{
    u32 line = 1;

    while (*text != EOS)
    {
        if (*text == CHAR_NEWLINE)
        {
            line++;
            if (line > maxLines)
            {
                *text = EOS;
                return;
            }
        }
        text++;
    }
}

static void Detail_RefreshDescriptionWindow(void)
{
    u32 windowId = sData->windowIds[WIN_DETAIL_DESCRIPTION];
    u32 descFont = FONT_SMALL_NARROWER;

    u8 descriptionBuffer[512] = {0};
    enum BattleInfoLabels label = (sData->effectRowCount == 0) ? INFO_NONE
                                : sData->activeEffects[sData->effectRows[sData->effectsCursor]].label;
    const u8 *desc = sBattleInfoEffects[label].description;

    Detail_ResetWithTransparentTextColor(windowId);

    if (sData->activeEffectsCount == 0 || label == INFO_NONE || desc == NULL)
    {
        descriptionBuffer[0] = EOS;
    }
    else
    {
        Detail_SetDescriptionPlaceholder(label);
        StringExpandPlaceholders(descriptionBuffer, desc);
    }

    u32 wrapWidth = WindowWidthPx(windowId) - (2 * 2) - 2;
    wrapWidth = max(wrapWidth, 8);

    u32 windowHeightPx = GetWindowAttribute(windowId, WINDOW_HEIGHT) * 8;
    u32 availableHeight = (windowHeightPx > 2 + 1) ? windowHeightPx - 2 - 1 : 1;

    u32 lineHeight = GetFontAttribute(descFont, FONTATTR_MAX_LETTER_HEIGHT) + GetFontAttribute(descFont, FONTATTR_LINE_SPACING);
    lineHeight = max(lineHeight, 1);

    u32 maxLines = availableHeight / lineHeight;
    maxLines = max(maxLines, 1);

    BreakStringAutomatic(descriptionBuffer, wrapWidth, maxLines, descFont, HIDE_SCROLL_PROMPT);

    u8 *end = descriptionBuffer + StringLength(descriptionBuffer);
    WrapFontIdToFit(descriptionBuffer, end, descFont, wrapWidth);
    Detail_ClampTextLines(descriptionBuffer, maxLines);

    if (descriptionBuffer[0] != EOS)
    {
        AddTextPrinterParameterized4(windowId, descFont, 4, 2, 0, 0,
                                     sTextColor_BattleInfo_Default, TEXT_SKIP_DRAW, descriptionBuffer);
    }

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Detail_RefreshEffectsSection(void)
{
    Detail_RefreshEffectsWindow();
    Detail_RefreshDescriptionWindow();
}

static void Detail_DestroyIconSprite(void)
{
    if (sData->iconSpriteId == SPRITE_NONE)
        return;
    FreeAndDestroyMonIconSprite(&gSprites[sData->iconSpriteId]);
    sData->iconSpriteId = SPRITE_NONE;
}

static void Detail_ResetWithTransparentTextColor(u32 windowId)
{
    FillWindowPixelBuffer(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_TRANSPARENT));
}

static void CreateGimmickIndicator(struct BattleInfoCard *card, u32 iconCenterY)
{
    u32 gimmickIndicatorPalTag;
    const u8 *gimmickIndicatorData = GetGimmickIndicatorData(card->battler, &gimmickIndicatorPalTag);

    if (gimmickIndicatorData == NULL || gimmickIndicatorPalTag == TAG_NONE)
        return;

    card->gimmickSpriteId = SPRITE_NONE;
    u32 gimmickTileTag = B_INFO_OVERVIEW_GIMMICK_TILE_TAG_BASE + card->battler;

    struct SpriteTemplate gimmickTemplate;
    gimmickTemplate = sSpriteTemplate_BattleInfoDetailGimmick;
    gimmickTemplate.tileTag = gimmickTileTag;
    gimmickTemplate.paletteTag = gimmickIndicatorPalTag;

    struct SpriteSheet gimmickSheet;
    gimmickSheet.data = gimmickIndicatorData;
    gimmickSheet.size = B_INFO_DETAIL_GIMMICK_GFX_SIZE;
    gimmickSheet.tag = gimmickTileTag;
    LoadSpriteSheet(&gimmickSheet);

    u32 x = card->x + (B_INFO_DETAIL_GIMMICK_W / 2) + 5;
    u32 y = iconCenterY - (B_INFO_DETAIL_GIMMICK_H / 2) - 3;
    card->gimmickSpriteId = CreateSprite(&gimmickTemplate, x, y, 0);

    if (card->gimmickSpriteId != SPRITE_NONE)
        gSprites[card->gimmickSpriteId].oam.priority = 0;
}

static void Overview_SetBgTile(s32 x, u32 y, u32 tileNum, u32 attrs)
{
    sData->bg1Tilemap[y * B_INFO_TILEMAP_WIDTH + x] = tileNum | attrs;
}

static void LoadBackdropAssets(void)
{
    LoadBgTiles(B_INFO_BACKDROP_BG, sBattleInfoMenuBgTiles, sizeof(sBattleInfoMenuBgTiles), 0);
    LoadPalette(sBattleInfoMenuBgPalette, BG_PLTT_ID(0), sizeof(sBattleInfoMenuBgPalette));
}

static void BackdropLoadBaseTilemap(void)
{
    u32 mode = B_INFO_TILEMAP_WIDTH * B_INFO_TILEMAP_HEIGHT * sizeof(u16);
    CpuCopy16(sBattleInfoMenuDetailsBaseTilemap, sData->bg1Tilemap, mode);
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);
}

static void DrawHeaderBoxRow(u32 cornerLeftTile, u32 fillTile, u32 cornerRightTile, u32 baseAttrs, s32 x, u32 y, u32 width)
{
    Overview_SetBgTile(x, y, cornerLeftTile, baseAttrs);
    Overview_SetBgTile(x + width - 1, y, cornerRightTile, baseAttrs);
    for (u32 xi = x + 1; xi < x + width - 1; xi++)
        Overview_SetBgTile(xi, y, fillTile, baseAttrs);
}

static const u8 *GetTrainerNameForBattler(enum BattlerId battler)
{
    if (HasAnyBattleFlags(BATTLE_TYPE_LINK))
    {
        return gLinkPlayers[GetBattlerMultiplayerId(battler)].name;
    }

    if (IsOnPlayerSide(battler))
    {
        if (GetBattlerPosition(battler) == B_POSITION_PLAYER_RIGHT && (HasAnyBattleFlags(BATTLE_TYPE_INGAME_PARTNER)))
        {
            static u8 trainerName[TRAINER_NAME_LENGTH + 1];
            GetFrontierTrainerName(trainerName, gPartnerTrainerId);
            return trainerName;
        }

        return gSaveBlock2Ptr->playerName;
    }

    u32 trainerId = (GetBattlerPosition(battler) == B_POSITION_OPPONENT_RIGHT && GetOpponentTrainerCount() >= 2)
                   ? TRAINER_BATTLE_PARAM.opponentB
                   : TRAINER_BATTLE_PARAM.opponentA;

    return GetTrainerNameFromId(trainerId);
}

static bool32 ShouldShowTrainerNames(void)
{
    switch (B_INFO_SHOW_TRAINER_NAMES)
    {
    case B_INFO_SHOW_TRAINER_NAMES_BLANK:  return FALSE;
    case B_INFO_SHOW_TRAINER_NAMES_LINK:   return HasAnyBattleFlags(BATTLE_TYPE_LINK);
    case B_INFO_SHOW_TRAINER_NAMES_ALWAYS: return TRUE;
    }

    return FALSE;
}

static u32 GetOpponentTrainerCount(void)
{
    if (!IsTrainerBattle())
        return 0;

    if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS | BATTLE_TYPE_MULTI) && !IsMultiVsOneOpponentBattle())
        return 2;

    return 1;
}

static void DestroyOverviewCardSprites(struct BattleInfoCard *card)
{
    DestroyHpBarEndcaps(&card->hpBarLeftEndcapSpriteId, &card->hpBarRightEndcapSpriteId);
    DestroySpriteById(&card->statusSpriteId);
    DestroySpriteById(&card->updateSpriteId);

    if (card->monIconSpriteId != SPRITE_NONE)
    {
        FreeAndDestroyMonIconSprite(&gSprites[card->monIconSpriteId]);
        card->monIconSpriteId = SPRITE_NONE;
    }

    if (card->gimmickSpriteId != SPRITE_NONE)
    {
        DestroySpriteAndFreeResources(&gSprites[card->gimmickSpriteId]);
        card->gimmickSpriteId = SPRITE_NONE;
    }

    if (card->hpBarSpriteId != SPRITE_NONE)
    {
        DestroySpriteAndFreeResources(&gSprites[card->hpBarSpriteId]);
        card->hpBarSpriteId = SPRITE_NONE;
    }
}

static void BattleInfoDestroy(void)
{
    DestroySpriteById(&sData->cursorSpriteId);
    Detail_DestroyWindows();
    Detail_DestroyHpBar();
    Detail_DestroyStatusIcon();
    Detail_DestroyTeraTypeIndicator();
    Detail_DestroyGimmickIndicator();
    Detail_DestroyTypeIcons();
    Detail_DestroyStatPips();
    DestroySpriteById(&sData->effectsScrollbarSpriteId);
    Detail_DestroyIconSprite();

    for (u32 i = 0; i < GetCardCount(); i++)
        DestroyOverviewCardSprites(&sData->cards[i]);

    for (u32 i = 0; i < WIN_OV_COUNT; i++)
        RemoveWindow(i);

    FreeSpritePaletteByTag(B_INFO_HP_BAR_PAL_TAG);
    FreeSpritePaletteByTag(B_INFO_HP_BAR_ENDCAP_PAL_TAG);
    FreeSpriteTilesByTag(B_INFO_HP_BAR_ENDCAP_LEFT_TILE_TAG);
    FreeSpriteTilesByTag(B_INFO_HP_BAR_ENDCAP_RIGHT_TILE_TAG);
    FreeSpriteTilesByTag(B_INFO_UPDATE_ICON_TILE_TAG);
    FreeSpriteTilesByTag(B_INFO_CURSOR_TILE_TAG);
    FreeSpriteTilesByTag(B_INFO_DETAIL_EFFECTS_SCROLLBAR_TILE_TAG);
    FreeSpritePaletteByTag(gSpriteTemplate_MoveTypes.paletteTag);
    FreeSpritePaletteByTag(B_INFO_MOVE_TYPES_PAL_TAG_1);
    FreeSpritePaletteByTag(B_INFO_MOVE_TYPES_PAL_TAG_2);
    FreeSpriteTilesByTag(TAG_STATUS_ICONS);
    FreeSpritePaletteByTag(TAG_STATUS_ICONS);
    FreeMonIconPalettes();

    FREE_AND_SET_NULL(sData);
}

static u32 CreateHpBarSprite(u32 tileTag, u32 x, u32 y)
{
    struct SpriteSheet sheet = {
        sBattleInfoHpBarTiles, sizeof(sBattleInfoHpBarTiles), tileTag
    };

    struct SpriteTemplate template = sSpriteTemplate_BattleInfoHpBar;
    u32 spriteId;

    LoadSpriteSheet(&sheet);
    template.tileTag = tileTag;
    spriteId = CreateSprite(&template, x, y, 0);

    if (spriteId != SPRITE_NONE)
    {
        SetSubspriteTables(&gSprites[spriteId], sBattleInfoHpBarSubspriteTable);
        gSprites[spriteId].subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
        gSprites[spriteId].invisible = TRUE;
        gSprites[spriteId].oam.priority = 0;
    }

    return spriteId;
}

static void DestroyHpBarEndcaps(u8 *leftEndcapSpriteId, u8 *rightEndcapSpriteId)
{
    DestroySpriteById(leftEndcapSpriteId);
    DestroySpriteById(rightEndcapSpriteId);
}

static void CreateHpBarEndcaps(u8 *leftEndcapSpriteId, u8 *rightEndcapSpriteId)
{
    DestroyHpBarEndcaps(leftEndcapSpriteId, rightEndcapSpriteId);
    CreateEndCapSprite(&sSpriteTemplate_BattleInfoHpBarLeftEndcap, leftEndcapSpriteId);
    CreateEndCapSprite(&sSpriteTemplate_BattleInfoHpBarRightEndcap, rightEndcapSpriteId);
}

static void CreateEndCapSprite(const struct SpriteTemplate *template, u8 *endcapSpriteId)
{
    *endcapSpriteId = CreateSprite(template, 0, 0, 0);
    if (*endcapSpriteId == SPRITE_NONE)
        return;
    gSprites[*endcapSpriteId].oam.priority = 0;
    gSprites[*endcapSpriteId].invisible = TRUE;
}

static void UpdateHpBarEndcaps(u32 leftEndCapSpriteId, u32 rightEndCapSpriteId, u32 barCenterX, u32 barY, u32 segmentCount)
{
    u32 leftEdge = barCenterX - 32;
    UpdateEndcapsSprites(leftEndCapSpriteId, leftEdge, barY);

    u32 rightEndcapStart = leftEdge + 8 + (segmentCount * 8);
    UpdateEndcapsSprites(rightEndCapSpriteId, rightEndcapStart, barY);
}

static void UpdateEndcapsSprites(u32 endcapSpriteId, u32 x, u32 y)
{
    if (endcapSpriteId == SPRITE_NONE)
        return;
    gSprites[endcapSpriteId].x = x + 20;
    gSprites[endcapSpriteId].y = y + 4;
    gSprites[endcapSpriteId].invisible = FALSE;
}

static void UpdateHpBarTilesWithWidth(u32 spriteId, u32 hp, u32 maxHp, u32 totalPixels, u32 segmentCount)
{
    u32 array[B_INFO_HP_BAR_SEGMENTS];
    u32 filledPixels = GetScaledHPFraction(hp, maxHp, totalPixels);
    u32 barElementId = GetBarGfxId(hp, maxHp);

    for (u32 i = 0; i < B_INFO_HP_BAR_SEGMENTS; i++)
        array[i] = 0;

    if (filledPixels == 0 && hp > 0)
        filledPixels = 1;

    for (u32 i = 0; i < segmentCount; i++)
    {
        if (filledPixels >= 8)
        {
            array[i] = 8;
            filledPixels -= 8;
        }
        else
        {
            array[i] = filledPixels;
            filledPixels = 0;
        }
    }

    u32 tileNum = gSprites[spriteId].oam.tileNum;
    for (u32 segment = 0; segment < B_INFO_HP_BAR_SEGMENTS; segment++)
    {
        void *dst = (void *)(OBJ_VRAM0 + (tileNum + 1 + segment) * TILE_SIZE_4BPP);

        if (segment >= segmentCount)
            CpuFill16(0, dst, TILE_SIZE_4BPP);
        else
            CpuCopy32(&gHealthboxElementsGfxTable[barElementId][array[segment] * TILE_SIZE_4BPP], dst, TILE_SIZE_4BPP);
    }
}

static u32 GetBarGfxId(u32 hp, u32 maxHp)
{
    switch (GetHPBarLevel(hp, maxHp))
    {
    case HP_BAR_GREEN:
    case HP_BAR_FULL:
        return HEALTHBOX_GFX_HP_BAR_GREEN;
    case HP_BAR_YELLOW:
        return HEALTHBOX_GFX_HP_BAR_YELLOW;
    case HP_BAR_RED:
    default:
        return HEALTHBOX_GFX_HP_BAR_RED;
    }

    return HEALTHBOX_GFX_HP_BAR_RED;
}

static u32 GetAilmentFromBattler(enum BattlerId battler)
{
    if (!IsBattlerAlive(battler))
        return AILMENT_FNT;
    return GetAilmentFromStatus(gBattleMons[battler].status1);
}

static void Task_BattleMenuStatus_HandleInput(u8 taskId)
{
    if (sData->page == B_INFO_PAGE_OVERVIEW)
        Overview_HandleInput(taskId);
    else
        Detail_HandleInput(taskId);
}

static void Overview_HandleInput(u8 taskId)
{
    if (JOY_NEW(DPAD_LEFT))
    {
        Overview_TryMoveCursor(B_INFO_CURSOR_LEFT);
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        Overview_TryMoveCursor(B_INFO_CURSOR_RIGHT);
    }
    else if (JOY_NEW(DPAD_UP))
    {
        Overview_TryMoveCursor(B_INFO_CURSOR_UP);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        Overview_TryMoveCursor(B_INFO_CURSOR_DOWN);
    }
    else if (JOY_NEW(A_BUTTON) && CanViewCard(GetSelectedBattler()))
    {
        PlaySE(SE_SELECT);
        sData->menuState = B_INFO_STATE_CLEAR_PAGE;
        sData->page = B_INFO_PAGE_DETAIL;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sData->menuState = B_INFO_STATE_EXIT;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
}

static void Detail_HandleInput(u8 taskId)
{
    s32 scrollDir = 0;

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sData->menuState = B_INFO_STATE_CLEAR_PAGE;
        sData->page = B_INFO_PAGE_OVERVIEW;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
    else if (JOY_NEW(L_BUTTON))
    {
        PlaySE(SE_SELECT);
        Detail_CycleBattler(-1);
    }
    else if (JOY_NEW(R_BUTTON))
    {
        PlaySE(SE_SELECT);
        Detail_CycleBattler(1);
    }
    else
    {
        if (JOY_REPEAT(DPAD_UP))
            scrollDir = -1;
        else if (JOY_REPEAT(DPAD_DOWN))
            scrollDir = 1;

        if (scrollDir != 0 && Detail_TryMoveEffectCursor(scrollDir))
        {
            PlaySE(SE_SELECT);
            Detail_RefreshEffectsSection();
        }
    }
}

static u32 GetCardCount(void)
{
    return gBattlersCount;
}

static bool32 CanViewCard(enum BattlerId battler)
{
    return IsBattlerAlive(battler);
}

static enum BattlerId GetSelectedBattler(void)
{
    return sData->cards[sData->selectedCard].battler;
}

static enum BattlerId GetBattlerFromSlot(u32 slot)
{
    if (IsDoubleBattle())
    {
        switch (slot)
        {
        case 0: return B_BATTLER_3;
        case 1: return B_BATTLER_1;
        case 2: return B_BATTLER_0;
        case 3: return B_BATTLER_2;
        }
    }
    else
    {
        switch (slot)
        {
        case 0: return B_BATTLER_1;
        case 1: return B_BATTLER_0;
        }
    }

    return B_BATTLER_1;
}

static void PrintTextOnWindow(struct PrintText *text)
{
    AddTextPrinterParameterized4(
        text->windowId,
        text->font,
        text->left,
        text->top,
        text->letterSpacing,
        text->lineSpacing,
        text->color,
        text->speed,
        text->string
    );
}

// ---------------------------------------------------------------------------------------------------------
// Jade: the redesigned overview and the reworked parts of the detail page.
// Overview: a field bar on top (weather, terrain, rooms...), then per side a strip of the side's conditions
// (screens, hazards: once per side) and its cards (name, level, HP, status, the Pokémon's own conditions);
// the panel on the right follows the cursor: owner, ability, item, stat multipliers. A foe's ability and item
// read ??? until the battle has shown them; a consumed item is struck through.
// ---------------------------------------------------------------------------------------------------------

bool32 BattleInfo_IsAbilityKnown(u32 battler)
{
    if (IsOnPlayerSide(battler) || B_INFO_OPPOSING_INFORMATION)
        return TRUE;
    return GetBattlerPartyState(battler)->abilityShown;
}

enum BattleInfoItemReveal BattleInfo_GetShownItem(u32 battler, u32 *item)
{
    struct PartyState *state = GetBattlerPartyState(battler);
    enum Item held = gBattleMons[battler].item;

    *item = held;
    if (held == ITEM_NONE && state->usedHeldItem != ITEM_NONE)
    {
        *item = state->usedHeldItem;
        return B_INFO_ITEM_USED;
    }
    if (!IsOnPlayerSide(battler) && !B_INFO_OPPOSING_INFORMATION && !state->itemShown)
        return B_INFO_ITEM_HIDDEN;
    return (held == ITEM_NONE) ? B_INFO_ITEM_NONE : B_INFO_ITEM_HELD;
}

// The multiplier text for a stat stage (0..12, 6 neutral): "×1.5", "×0.67"; "" at the neutral stage
const u8 *BattleInfo_GetStageMultiplierText(u32 stat, u32 stage)
{
    if (stage > MAX_STAT_STAGE)
        stage = MAX_STAT_STAGE;
    return (stat == STAT_ACC || stat == STAT_EVASION) ? sAccuracyStageMultipliers[stage] : sStatStageMultipliers[stage];
}

struct Pokemon *BattleInfo_GetDisplayMon(enum BattlerId battler)
{
    return GetDisplayMon(battler);
}

static struct Pokemon *GetDisplayMon(enum BattlerId battler)
{
    // A foe's Illusion shows the Pokémon it imitates
    // (read the state directly: GetIllusionMonPtr would set it up as a side effect)
    if (!IsOnPlayerSide(battler) && gBattleStruct->illusion[battler].state == ILLUSION_ON
     && gBattleStruct->illusion[battler].mon != NULL)
        return gBattleStruct->illusion[battler].mon;
    return GetBattlerMon(battler);
}

// --- BG helpers -------------------------------------------------------------------------------------------

enum
{
    CHROME_INK,
    CHROME_TOP_LEFT,
};

static void DrawChromeBox(u32 x, u32 y, u32 width, u32 height, u32 chromePal)
{
    u32 attr = (B_INFO_CHROME_PAL_BASE + chromePal) << 12;

    for (u32 yi = 0; yi < height; yi++)
    {
        u32 row = (yi == 0) ? 0 : (yi == height - 1) ? 2 : 1;
        for (u32 xi = 0; xi < width; xi++)
        {
            u32 col = (xi == 0) ? 0 : (xi == width - 1) ? 2 : 1;
            sData->bg1Tilemap[(y + yi) * B_INFO_TILEMAP_WIDTH + x + xi] = (B_INFO_CHROME_TILE_BASE + CHROME_TOP_LEFT + row * 3 + col) | attr;
        }
    }
}

static void FillChromeInk(u32 x, u32 y, u32 width, u32 height)
{
    u32 attr = B_INFO_CHROME_PAL_BASE << 12;

    for (u32 yi = y; yi < y + height; yi++)
        for (u32 xi = x; xi < x + width; xi++)
            sData->bg1Tilemap[yi * B_INFO_TILEMAP_WIDTH + xi] = (B_INFO_CHROME_TILE_BASE + CHROME_INK) | attr;
}

static void SetIconBlock(u32 x, u32 y, enum BattleInfoIcon icon)
{
    const struct BattleInfoIconGfx *gfx = &sBattleInfoIconGfx[icon];
    u32 attr = gfx->palette << 12;
    u16 *map = sData->bg2Tilemap;

    if (x + 1 >= B_INFO_TILEMAP_WIDTH || y + 1 >= B_INFO_TILEMAP_HEIGHT)
        return;
    map[y * B_INFO_TILEMAP_WIDTH + x] = (gfx->tile + 0) | attr;
    map[y * B_INFO_TILEMAP_WIDTH + x + 1] = (gfx->tile + 1) | attr;
    map[(y + 1) * B_INFO_TILEMAP_WIDTH + x] = (gfx->tile + 2) | attr;
    map[(y + 1) * B_INFO_TILEMAP_WIDTH + x + 1] = (gfx->tile + 3) | attr;
}

static void ClearIconRect(u32 x, u32 y, u32 width, u32 height)
{
    for (u32 yi = y; yi < y + height && yi < B_INFO_TILEMAP_HEIGHT; yi++)
        for (u32 xi = x; xi < x + width && xi < B_INFO_TILEMAP_WIDTH; xi++)
            sData->bg2Tilemap[yi * B_INFO_TILEMAP_WIDTH + xi] = 0;
}

static enum BattleInfoIcon GetEntryIcon(const struct BattleInfo *entry)
{
    u32 layers = max(1, entry->durationRemaining);

    switch (entry->label)
    {
    case INFO_SPIKES:
        return BINFO_ICON_SPIKES1 + min(layers, 3) - 1;
    case INFO_TOXIC_SPIKES:
        return BINFO_ICON_TOXICSPIKES1 + min(layers, 2) - 1;
    default:
        break;
    }

    if (entry->label >= INFO_COUNT)
        return BINFO_ICON_GENERIC;
    return sBattleInfoLabelIcon[entry->label];
}

// "3 left", "2 layers", "×2" (Stockpile); empty when the effect has no count to show
static void BuildEffectText(u8 *dst, const struct BattleInfo *entry)
{
    u8 *str = dst;

    *dst = EOS;
    if (!entry->durationKnown || entry->durationRemaining == 0)
        return;

    switch (entry->label)
    {
    case INFO_SPIKES:
    case INFO_TOXIC_SPIKES:
        str = ConvertIntToDecimalStringN(str, entry->durationRemaining, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringCopy(str, entry->durationRemaining == 1 ? COMPOUND_STRING(" layer") : COMPOUND_STRING(" layers"));
        break;
    case INFO_STOCKPILING:
        *(str++) = CHAR_MULT_SIGN;
        ConvertIntToDecimalStringN(str, entry->durationRemaining, STR_CONV_MODE_LEFT_ALIGN, 1);
        break;
    default:
        str = ConvertIntToDecimalStringN(str, entry->durationRemaining, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringCopy(str, COMPOUND_STRING(" left"));
        break;
    }
}

// The bare number for the overview: turns left, Stockpile count. Layers show in the icon itself.
static void BuildTurnsText(u8 *dst, const struct BattleInfo *entry)
{
    *dst = EOS;
    if (!entry->durationKnown || entry->durationRemaining == 0)
        return;
    if (entry->label == INFO_SPIKES || entry->label == INFO_TOXIC_SPIKES)
        return;
    ConvertIntToDecimalStringN(dst, entry->durationRemaining, STR_CONV_MODE_LEFT_ALIGN, 2);
}

static void PrintStruckText(struct PrintText *text)
{
    PrintTextOnWindow(text);
    s32 width = GetStringWidth(text->font, text->string, text->letterSpacing);
    FillWindowPixelRect(text->windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_RED), text->left, text->top + 7, width + 1, 1);
}

static void PrintAbilityValue(struct PrintText text, enum BattlerId battler, u32 maxWidth)
{
    enum Ability ability = gBattleMons[battler].ability;

    if (!BattleInfo_IsAbilityKnown(battler))
        text.string = COMPOUND_STRING("???");
    else if (ability == ABILITY_NONE)
        text.string = COMPOUND_STRING("None");
    else
        text.string = gAbilitiesInfo[ability].name;
    text.font = GetFontIdToFit(text.string, text.font, 0, maxWidth);
    PrintTextOnWindow(&text);
}

static void PrintItemValue(struct PrintText text, enum BattlerId battler, u32 maxWidth)
{
    u32 item;
    enum BattleInfoItemReveal reveal = BattleInfo_GetShownItem(battler, &item);

    switch (reveal)
    {
    case B_INFO_ITEM_HIDDEN:
        text.string = COMPOUND_STRING("???");
        break;
    case B_INFO_ITEM_NONE:
        text.string = COMPOUND_STRING("None");
        break;
    default:
        text.string = GetItemName(item);
        break;
    }
    text.font = GetFontIdToFit(text.string, text.font, 0, maxWidth);
    if (reveal == B_INFO_ITEM_USED)
        PrintStruckText(&text);
    else
        PrintTextOnWindow(&text);
}

// Six arrows a row like the detail page's pips: blue up for raises, red down for drops, dots for the rest
static void DrawStageArrows(u32 windowId, u32 x, u32 y, s32 stage, u32 step)
{
    for (s32 i = 0; i < B_INFO_DETAIL_STAT_PIPS_PER_ROW; i++)
    {
        u32 px = x + i * step;
        if (stage > i)
        {
            FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_LIGHT_BLUE), px + 2, y, 1, 1);
            FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_LIGHT_BLUE), px + 1, y + 1, 3, 1);
            FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_BLUE), px, y + 2, 5, 1);
        }
        else if (stage < -i)
        {
            FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_PINK), px, y, 5, 1);
            FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_PINK), px + 1, y + 1, 3, 1);
            FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_DARK_PINK), px + 2, y + 2, 1, 1);
        }
        else
        {
            FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_LIGHT_GRAY), px + 2, y + 2, 1, 1);
        }
    }
}

static void PrintStatMultiplier(u32 windowId, u32 font, u32 rightX, u32 y, u32 row, s32 stage)
{
    if (stage == 0)
        return;

    u32 index = stage + DEFAULT_STAT_STAGE;
    const u8 *str = (sBattleInfoDetailStatIds[row] == STAT_ACC || sBattleInfoDetailStatIds[row] == STAT_EVASION)
                  ? sAccuracyStageMultipliers[index] : sStatStageMultipliers[index];
    AddTextPrinterParameterized4(windowId, font, rightX - GetStringWidth(font, str, 0), y, 0, 0,
                                 stage > 0 ? sTextColor_BattleInfo_Up : sTextColor_BattleInfo_Down, TEXT_SKIP_DRAW, str);
}

// --- effect lists -----------------------------------------------------------------------------------------

static void BuildFieldEffects(void)
{
    enum BattleSide side = B_SIDE_PLAYER;
    struct FieldTimer *fieldStatus = &gFieldTimers;

    sData->buildGroup = B_INFO_GROUP_FIELD;
    TryAddActiveWeather(GetStatusEffectFromWeather(), side);
    TryAddActiveTerrain(GetStatusEffectFromTerrain(), side);
    TryAddActiveFieldStatus(INFO_SPACE_TERRAIN, STATUS_FIELD_JADE_SPACE, 0, 0, side); // Jade: permanent
    TryAddActiveFieldStatus(INFO_SPACE_TERRAIN_MOVES, STATUS_FIELD_JADE_SPACE, 0, 0, side);
    TryAddActiveFieldStatus(INFO_SPACE_TERRAIN_AIM, STATUS_FIELD_JADE_SPACE, 0, 0, side);
    TryAddActiveFieldStatus(INFO_TRICK_ROOM, STATUS_FIELD_TRICK_ROOM, fieldStatus->trickRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_MAGIC_ROOM, STATUS_FIELD_MAGIC_ROOM, fieldStatus->magicRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_WONDER_ROOM, STATUS_FIELD_WONDER_ROOM, fieldStatus->wonderRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_GRAVITY, STATUS_FIELD_GRAVITY, fieldStatus->gravityTimer, 5, side);
    TryAddActiveFieldStatus(INFO_MUD_SPORT, STATUS_FIELD_MUDSPORT, fieldStatus->mudSportTimer, 5, side);
    TryAddActiveFieldStatus(INFO_WATER_SPORT, STATUS_FIELD_WATERSPORT, fieldStatus->waterSportTimer, 5, side);
    TryAddActiveFieldStatus(INFO_FAIRY_LOCK, STATUS_FIELD_FAIRY_LOCK, fieldStatus->fairyLockTimer, 2, side);
}

static void BuildSideEffects(enum BattleSide side)
{
    struct SideTimer *sideStatus = &gSideTimers[side];

    sData->buildGroup = B_INFO_GROUP_SIDE;
    #define SIDE_STATUS(s) (gSideStatuses[side] & s) != 0
    TryAddActiveScreen(INFO_LIGHT_SCREEN, SIDE_STATUS(SIDE_STATUS_LIGHTSCREEN), sideStatus->lightscreenTimer, sideStatus->lightscreenTimerTotal, side);
    TryAddActiveScreen(INFO_REFLECT, SIDE_STATUS(SIDE_STATUS_REFLECT), sideStatus->reflectTimer, sideStatus->reflectTimerTotal, side);
    TryAddActiveScreen(INFO_AURORA_VEIL, SIDE_STATUS(SIDE_STATUS_AURORA_VEIL), sideStatus->auroraVeilTimer, sideStatus->auroraVeilTimerTotal, side);
    TryAddActiveSideStatus(INFO_MIST, SIDE_STATUS(SIDE_STATUS_MIST), sideStatus->mistTimer, 5, side);
    TryAddActiveSideStatus(INFO_SAFEGUARD, SIDE_STATUS(SIDE_STATUS_SAFEGUARD), sideStatus->safeguardTimer, 5, side);
    TryAddActiveSideStatus(INFO_LUCKY_CHANT, SIDE_STATUS(SIDE_STATUS_LUCKY_CHANT), sideStatus->luckyChantTimer, 5, side);
    TryAddActiveSideStatus(INFO_TAILWIND, SIDE_STATUS(SIDE_STATUS_TAILWIND), sideStatus->tailwindTimer, (GetConfig(B_TAILWIND_TURNS) >= GEN_5 ? 4 : 3), side);
    TryAddActiveSideStatus(INFO_RAINBOW, SIDE_STATUS(SIDE_STATUS_RAINBOW), sideStatus->rainbowTimer, 4, side);
    TryAddActiveSideStatus(INFO_SWAMP, SIDE_STATUS(SIDE_STATUS_SWAMP), sideStatus->swampTimer, 4, side);
    TryAddActiveSideStatus(INFO_SEA_OF_FIRE, SIDE_STATUS(SIDE_STATUS_SEA_OF_FIRE), sideStatus->seaOfFireTimer, 4, side);
    #undef SIDE_STATUS
    TryAddActiveSideStatus(INFO_STEALTH_ROCK, IsHazardOnSide(side, HAZARDS_STEALTH_ROCK), 0, 0, side);
    TryAddActiveSideStatus(INFO_SPIKES, IsHazardOnSide(side, HAZARDS_SPIKES), sideStatus->spikesAmount, 0, side);
    TryAddActiveSideStatus(INFO_TOXIC_SPIKES, IsHazardOnSide(side, HAZARDS_TOXIC_SPIKES), sideStatus->toxicSpikesAmount, 0, side);
    TryAddActiveSideStatus(INFO_STICKY_WEB, IsHazardOnSide(side, HAZARDS_STICKY_WEB), 0, 0, side);
    TryAddActiveSideStatus(INFO_G_MAX_STEELSURGE, IsHazardOnSide(side, HAZARDS_STEELSURGE), 0, 0, side);
    TryAddActiveDamageNonTypes(side);
}

static void BuildPersonalEffects(enum BattlerId battler)
{
    enum BattleSide side = GetBattlerSide(battler);
    struct Volatiles *vol = &gBattleMons[battler].volatiles;

    sData->buildGroup = B_INFO_GROUP_PERSONAL;
    TryAddActiveStatus(GetInfoFromSemiInvulnerableState(vol->semiInvulnerable), vol->semiInvulnerable, side);
    TryAddActiveStatus(INFO_INFATUATION, vol->infatuation, side);
    TryAddActiveStatus(INFO_NIGHTMARE, vol->nightmare, side);
    TryAddActiveStatus(INFO_TORMENT, vol->torment, side);
    TryAddActiveStatus(INFO_GRUDGE, vol->grudge, side);
    TryAddActiveStatus(INFO_LOCK_ON, vol->lockOn, side);
    TryAddActiveStatus(INFO_INGRAIN, vol->root, side);
    TryAddActiveStatus(INFO_AQUA_RING, vol->aquaRing, side);
    TryAddActiveStatus(INFO_CURSE, vol->cursed, side);
    TryAddActiveStatus(INFO_DESTINY_BOND, vol->destinyBond, side);
    TryAddActiveStatus(INFO_AUTOTOMIZE, vol->autotomizeCount, side);
    TryAddActiveStatus(INFO_TAR_SHOT, vol->tarShot, side);
    TryAddActiveStatus(INFO_OCTOLOCK, vol->octolock, side);
    TryAddActiveStatus(INFO_WIDE_OPEN, vol->glaiveRush, side);
    TryAddActiveStatus(INFO_ATK_DEF_SWAPPED, vol->powerTrick, side);
    TryAddActiveStatus(INFO_SMACK_DOWN, vol->smackDown, side);
    TryAddActiveStatus(INFO_SALT_CURE, vol->saltCure, side);
    TryAddActiveStatus(INFO_TAUNT, vol->tauntTimer, side);
    TryAddActiveStatus(INFO_CHARGE, vol->chargeTimer, side);
    TryAddActiveStatus(INFO_BOUND, vol->wrapTurns, side);
    TryAddActiveStatus(INFO_RAMPAGING, vol->rampageTurns, side);
    TryAddActiveStatus(INFO_CONFUSION, vol->confusionTimer, side);
    TryAddActiveStatus(INFO_CANT_ESCAPE, vol->escapePrevention, side);
    TryAddActiveStatus(INFO_CRITICAL_HIT_BOOST, vol->criticalHitBoost, side);
    TryAddActiveStatus(INFO_IDENTIFIED, vol->foresight, side);
    TryAddActiveStatus(INFO_IDENTIFIED, vol->miracleEye, side);
    TryAddActiveStatus(INFO_NO_ABILITY, vol->gastroAcid, side);
    TryAddActiveStatus(INFO_IMPRISON, vol->imprison, side);
    TryAddActiveStatus(INFO_LEECH_SEED, vol->leechSeed, side);
    TryAddActiveStatus(INFO_MINIMIZED, vol->minimize, side);
    TryAddActiveStatus(INFO_RECHARGING, vol->rechargeTimer, side);
    TryAddActiveStatus(INFO_FLASH_FIRE, vol->flashFireBoosted, side);
    TryAddActiveStatus(INFO_CHARGING, gBattleMons[battler].volatiles.chargeTurn, side);
    TryAddActiveStatus(INFO_MICLE_BERRY, gBattleStruct->battlerState[battler].usedMicleBerry, side);
    TryAddActiveStatusTimer(INFO_DROWSY, vol->yawn, 2, side);
    TryAddActiveStatusTimer(INFO_HEALING_PREVENTED, vol->healBlockTimer, B_HEAL_BLOCK_TIMER, side);
    TryAddActiveStatusTimer(INFO_EMBARGO, vol->embargoTimer, B_EMBARGO_TIMER, side);
    TryAddActiveStatusTimer(INFO_TELEKINESIS, vol->telekinesisTimer, B_TELEKINESIS_TIMER, side);
    TryAddActiveStatusTimer(INFO_MAGNET_RISE, vol->magnetRiseTimer, B_MAGNET_RISE_TIMER, side);
    TryAddActiveStatusTimer(INFO_BIDE, vol->bideTurns, 2, side);
    TryAddActiveStatusTimer(INFO_FUTURE_ATTACK, gBattleStruct->futureSight[battler].counter, 3, side);
    TryAddActiveStatusTimer(INFO_THROAT_CHOP, vol->throatChopTimer, B_THROAT_CHOP_TIMER, side);
    TryAddActiveStatusTimer(INFO_LASER_FOCUS, vol->laserFocusTimer, B_LASER_FOCUS_TIMER, side);
    TryAddActiveStatusTimer(INFO_SLOW_START, vol->slowStartTimer, B_SLOW_START_TIMER, side);
    TryAddActiveStatusTimer(INFO_SYRUPY, vol->syrupBombTimer, B_SYRUP_BOMB_TIMER, side);
    TryAddActiveStatusTimer(INFO_WISH, gBattleStruct->wish[battler].counter, 2, side);
    TryAddActiveStatusTimer(INFO_PERISHING, vol->perishSongTimer, 3, side);
    TryAddActiveStatusTimer(INFO_STOCKPILING, vol->stockpileCounter, 3, side);

    TryAddActiveThirdType(battler, side);

    if (B_DISABLE_TURNS >= GEN_5)
        TryAddActiveStatusTimer(INFO_MOVE_DISABLED, vol->disableTimer, B_DISABLE_TIMER, side);
    else
        TryAddActiveStatus(INFO_MOVE_DISABLED, vol->disableTimer, side);

    if (B_UPROAR_TURNS >= GEN_5)
        TryAddActiveStatusTimer(INFO_UPROAR, vol->uproarTurns, B_UPROAR_TURN_COUNT - 2, side);
    else
        TryAddActiveStatus(INFO_UPROAR, vol->uproarTurns, side);

    if (B_ENCORE_TURNS >= GEN_5)
        TryAddActiveStatusTimer(INFO_ENCORE, vol->encoreTimer, B_ENCORE_TIMER, side);
    else
        TryAddActiveStatus(INFO_ENCORE, vol->encoreTimer, side);
}

// --- overview ---------------------------------------------------------------------------------------------

static u32 GetDefaultCard(void)
{
    u32 slot = IsDoubleBattle() ? 2 : 1; // the player's (left) Pokémon

    if (CanViewCard(GetBattlerFromSlot(slot)))
        return slot;
    for (slot = 0; slot < GetCardCount(); slot++)
    {
        if (CanViewCard(GetBattlerFromSlot(slot)))
            return slot;
    }
    return 0;
}

static void Overview_Enter(void)
{
    sData->page = B_INFO_PAGE_OVERVIEW;
    LoadBackdropAssets();
    Overview_ClearWindows();
    Overview_InitCardValues();
    Overview_DrawBackground();
    Overview_DrawFieldBar();
    Overview_DrawSideStrip(B_SIDE_OPPONENT);
    Overview_DrawSideStrip(B_SIDE_PLAYER);
    Overview_DrawCards();
    Overview_DrawPanel();
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);
    CopyBgTilemapBufferToVram(B_INFO_ICON_BG);
    ShowBg(B_INFO_BACKDROP_BG);
    ShowBg(B_INFO_ICON_BG);
    ShowBg(B_INFO_TEXT_BG);
}

static void Overview_ClearWindows(void)
{
    for (u32 i = 0; i < WIN_OV_COUNT; i++)
    {
        FillWindowPixelBuffer(i, PIXEL_FILL(B_INFO_TEXT_COLOR_TRANSPARENT));
        ClearWindowTilemap(i);
        CopyWindowToVram(i, COPYWIN_GFX);
    }

    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
    ClearIconRect(0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT);
    CopyBgTilemapBufferToVram(B_INFO_ICON_BG);
}

static void Overview_InitCardValues(void)
{
    for (u32 i = 0; i < GetCardCount(); i++)
    {
        struct BattleInfoCard *card = &sData->cards[i];
        u32 tileX = IsDoubleBattle() ? (i & 1) * B_INFO_CARD_TILE_W : (B_INFO_OV_ROW_W - B_INFO_CARD_TILE_W) / 2;

        card->battler = GetBattlerFromSlot(i);
        card->x = tileX * 8;
        card->y = (IsOnPlayerSide(card->battler) ? B_INFO_OV_PLAYER_CARD_Y : B_INFO_OV_FOE_CARD_Y) * 8;
    }
}

static void Overview_DrawCardChrome(u32 slot)
{
    const struct BattleInfoCard *card = &sData->cards[slot];
    bool32 selected = (slot == sData->selectedCard);
    u32 pal;

    if (IsOnPlayerSide(card->battler))
        pal = selected ? BINFO_CHROME_PLAYER_SEL : BINFO_CHROME_PLAYER;
    else
        pal = selected ? BINFO_CHROME_FOE_SEL : BINFO_CHROME_FOE;
    DrawChromeBox(card->x / 8, card->y / 8, B_INFO_CARD_TILE_W, B_INFO_CARD_TILE_H, pal);
}

static void Overview_DrawBackground(void)
{
    FillBgTilemapBufferRect(B_INFO_BACKDROP_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    FillChromeInk(0, 0, B_INFO_OV_SCREEN_W, DISPLAY_HEIGHT / 8);
    for (u32 i = 0; i < GetCardCount(); i++)
        Overview_DrawCardChrome(i);
}

static void Overview_DrawFieldBar(void)
{
    u32 windowId = WIN_OV_FIELD;
    u8 turns[8];

    FillWindowPixelBuffer(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_TRANSPARENT));
    sData->activeEffectsCount = 0;
    BuildFieldEffects();

    struct PrintText text = {
        .windowId = windowId,
        .font = FONT_SMALL_NARROW,
        .top = 2,
        .speed = TEXT_SKIP_DRAW,
    };

    if (sData->activeEffectsCount == 0)
    {
        text.left = 6;
        text.color = sTextColor_BattleInfo_DimOnInk;
        text.string = COMPOUND_STRING("No field effects");
        PrintTextOnWindow(&text);
    }
    else
    {
        // Names when everything fits in one line, else only the icons and turns
        u32 total = 0;
        for (u32 i = 0; i < sData->activeEffectsCount; i++)
        {
            BuildTurnsText(turns, &sData->activeEffects[i]);
            total += 16 + 2 + GetStringWidth(FONT_SMALL_NARROW, sBattleInfoEffects[sData->activeEffects[i].label].name, 0) + 3
                   + GetStringWidth(FONT_SMALL_NARROW, turns, 0) + 8;
        }
        bool32 withNames = (total <= DISPLAY_WIDTH - 4);

        u32 col = 0;
        for (u32 i = 0; i < sData->activeEffectsCount && col + 2 <= B_INFO_OV_SCREEN_W; i++)
        {
            const struct BattleInfo *entry = &sData->activeEffects[i];
            u32 x = (col + 2) * 8 + 1;

            SetIconBlock(col, B_INFO_OV_FIELD_Y, GetEntryIcon(entry));
            if (withNames)
            {
                text.left = x;
                text.color = sTextColor_BattleInfo_OnInk;
                text.string = sBattleInfoEffects[entry->label].name;
                PrintTextOnWindow(&text);
                x += GetStringWidth(FONT_SMALL_NARROW, text.string, 0) + 3;
            }
            BuildTurnsText(turns, entry);
            if (turns[0] != EOS)
            {
                text.left = x;
                text.color = sTextColor_BattleInfo_GoldOnInk;
                text.string = turns;
                PrintTextOnWindow(&text);
                x += GetStringWidth(FONT_SMALL_NARROW, turns, 0);
            }
            col = (x + 6 + 7) / 8;
        }
    }

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Overview_DrawSideStrip(enum BattleSide side)
{
    u32 windowId = (side == B_SIDE_PLAYER) ? WIN_OV_PLAYER_STRIP : WIN_OV_FOE_STRIP;
    u32 tileY = (side == B_SIDE_PLAYER) ? B_INFO_OV_PLAYER_STRIP_Y : B_INFO_OV_FOE_STRIP_Y;
    u8 turns[8];

    FillWindowPixelBuffer(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_TRANSPARENT));

    struct PrintText text = {
        .windowId = windowId,
        .font = FONT_SMALL_NARROW,
        .left = 6,
        .top = 2,
        .color = sTextColor_BattleInfo_LabelOnInk,
        .speed = TEXT_SKIP_DRAW,
        .string = (side == B_SIDE_PLAYER) ? COMPOUND_STRING("Your side") : COMPOUND_STRING("Foe's side"),
    };
    PrintTextOnWindow(&text);
    u32 col = (text.left + GetStringWidth(text.font, text.string, 0) + 6 + 7) / 8;

    sData->activeEffectsCount = 0;
    BuildSideEffects(side);

    if (sData->activeEffectsCount == 0)
    {
        text.left = col * 8;
        text.color = sTextColor_BattleInfo_DimOnInk;
        text.string = COMPOUND_STRING("No effects");
        PrintTextOnWindow(&text);
    }

    for (u32 i = 0; i < sData->activeEffectsCount; i++)
    {
        const struct BattleInfo *entry = &sData->activeEffects[i];
        BuildTurnsText(turns, entry);
        u32 width = 2 + (turns[0] != EOS ? 1 : 0);
        bool32 last = (i == sData->activeEffectsCount - 1);

        if (col + width + (last ? 0 : 2) > B_INFO_OV_ROW_W)
        {
            u8 more[6] = {CHAR_PLUS};
            ConvertIntToDecimalStringN(more + 1, sData->activeEffectsCount - i, STR_CONV_MODE_LEFT_ALIGN, 2);
            text.left = col * 8 + 2;
            text.color = sTextColor_BattleInfo_OnInk;
            text.string = more;
            PrintTextOnWindow(&text);
            break;
        }

        SetIconBlock(col, tileY, GetEntryIcon(entry));
        col += 2;
        if (turns[0] != EOS)
        {
            text.left = col * 8;
            text.color = sTextColor_BattleInfo_GoldOnInk;
            text.string = turns;
            PrintTextOnWindow(&text);
            col += (GetStringWidth(FONT_SMALL_NARROW, turns, 0) + 2 + 7) / 8;
        }
    }

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Overview_DrawCards(void)
{
    for (u32 row = WIN_OV_FOE_ROW; row <= WIN_OV_PLAYER_ROW; row++)
        FillWindowPixelBuffer(row, PIXEL_FILL(B_INFO_TEXT_COLOR_TRANSPARENT));

    for (u32 i = 0; i < GetCardCount(); i++)
        Overview_DrawCard(i);

    for (u32 row = WIN_OV_FOE_ROW; row <= WIN_OV_PLAYER_ROW; row++)
    {
        PutWindowTilemap(row);
        CopyWindowToVram(row, COPYWIN_FULL);
    }
}

#define CARD_HP_BAR_X        38   // first HP segment, from the card's left
#define CARD_HP_BAR_Y        14
#define CARD_HP_BAR_SEGMENTS 4

static void Overview_DrawCard(u32 slot)
{
    struct BattleInfoCard *card = &sData->cards[slot];
    enum BattlerId battler = card->battler;
    u32 windowId = IsOnPlayerSide(battler) ? WIN_OV_PLAYER_ROW : WIN_OV_FOE_ROW;
    u32 x = card->x;
    u8 buffer[24];

    struct PrintText text = {
        .windowId = windowId,
        .color = sTextColor_BattleInfo_Default,
        .speed = TEXT_SKIP_DRAW,
    };

    if (!CanViewCard(battler))
    {
        text.font = FONT_SMALL_NARROW;
        text.string = COMPOUND_STRING("Fainted");
        text.left = x + (B_INFO_CARD_W - GetStringWidth(text.font, text.string, 0)) / 2;
        text.top = 22;
        text.color = sTextColor_BattleInfo_Label;
        PrintTextOnWindow(&text);
        return;
    }

    struct Pokemon *mon = GetDisplayMon(battler);
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 gender = GetMonGender(mon);
    bool32 hasGender = (gender == MON_MALE || gender == MON_FEMALE);

    // level, right-aligned; name and gender in what is left
    buffer[0] = CHAR_EXTRA_SYMBOL;
    buffer[1] = CHAR_LV_2;
    ConvertIntToDecimalStringN(buffer + 2, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
    u32 levelWidth = GetStringWidth(FONT_SMALL_NARROW, buffer, 0);
    text.font = FONT_SMALL_NARROW;
    text.left = x + B_INFO_CARD_W - 5 - levelWidth;
    text.top = 2;
    text.string = buffer;
    PrintTextOnWindow(&text);

    u8 name[POKEMON_NAME_LENGTH + 1];
    GetMonData(mon, MON_DATA_NICKNAME, name);
    u32 maxNameWidth = B_INFO_CARD_W - 4 - 5 - levelWidth - 3 - (hasGender ? B_INFO_GENDER_W : 0);
    text.font = GetFontIdToFit(name, FONT_SMALL, 0, maxNameWidth);
    text.left = x + 4;
    text.top = 1;
    text.string = name;
    PrintTextOnWindow(&text);

    if (hasGender)
    {
        u8 genderSymbol[2] = {(gender == MON_MALE) ? CHAR_MALE : CHAR_FEMALE, EOS};
        text.left = x + 4 + GetStringWidth(text.font, name, 0) + 1;
        text.font = FONT_SMALL;
        text.color = (gender == MON_MALE) ? sTextColor_BattleInfo_Male : sTextColor_BattleInfo_Female;
        text.string = genderSymbol;
        PrintTextOnWindow(&text);
        text.color = sTextColor_BattleInfo_Default;
    }

    // HP: numbers for your own, a percentage for foes
    u32 hp = gBattleMons[battler].hp;
    u32 maxHp = max(1, gBattleMons[battler].maxHP);
    if (IsOnPlayerSide(battler))
    {
        u8 *str = ConvertIntToDecimalStringN(buffer, hp, STR_CONV_MODE_LEFT_ALIGN, 4);
        *(str++) = CHAR_SLASH;
        ConvertIntToDecimalStringN(str, maxHp, STR_CONV_MODE_LEFT_ALIGN, 4);
    }
    else
    {
        u32 percent = (hp == 0) ? 0 : max(1, (hp * 100) / maxHp);
        u8 *str = ConvertIntToDecimalStringN(buffer, percent, STR_CONV_MODE_LEFT_ALIGN, 3);
        *(str++) = CHAR_PERCENT;
        *str = EOS;
    }
    text.font = FONT_SMALL_NARROW;
    text.left = x + B_INFO_CARD_W - 5 - GetStringWidth(text.font, buffer, 0);
    text.top = 21;
    text.string = buffer;
    PrintTextOnWindow(&text);

    u32 hpBarX = card->x + CARD_HP_BAR_X + 8;
    u32 hpBarY = card->y + CARD_HP_BAR_Y;
    card->hpBarSpriteId = CreateHpBarSprite(B_INFO_HP_BAR_TILE_TAG_BASE + battler, hpBarX, hpBarY);
    if (card->hpBarSpriteId != SPRITE_NONE)
    {
        CreateHpBarEndcaps(&card->hpBarLeftEndcapSpriteId, &card->hpBarRightEndcapSpriteId);
        UpdateHpBarTilesWithWidth(card->hpBarSpriteId, hp, maxHp, CARD_HP_BAR_SEGMENTS * 8, CARD_HP_BAR_SEGMENTS);
        UpdateHpBarEndcaps(card->hpBarLeftEndcapSpriteId, card->hpBarRightEndcapSpriteId, hpBarX, hpBarY, CARD_HP_BAR_SEGMENTS);
        gSprites[card->hpBarSpriteId].invisible = FALSE;
    }

    // the Pokémon, its status and its gimmick
    card->monIconSpriteId = CreateMonIcon(species, SpriteCB_MonIcon, card->x + 19, card->y + 24, 0, GetMonData(mon, MON_DATA_PERSONALITY));
    if (card->monIconSpriteId != SPRITE_NONE)
        gSprites[card->monIconSpriteId].oam.priority = 0;

    u32 ailment = GetAilmentFromBattler(battler);
    if (ailment != AILMENT_NONE && ailment != AILMENT_PKRS)
    {
        card->statusSpriteId = CreateSprite(&gSpriteTemplate_StatusIcons, card->x + CARD_HP_BAR_X + 16, card->y + 36, 0);
        if (card->statusSpriteId != SPRITE_NONE)
        {
            StartSpriteAnim(&gSprites[card->statusSpriteId], ailment - 1);
            gSprites[card->statusSpriteId].oam.priority = 0;
        }
    }
    CreateGimmickIndicator(card, card->y + 30);

    // its own conditions, a row of icons along the bottom
    sData->activeEffectsCount = 0;
    BuildPersonalEffects(battler);
    u32 count = sData->activeEffectsCount;
    u32 shown = (count > B_INFO_OV_CARD_ICONS) ? B_INFO_OV_CARD_ICONS - 1 : count;
    for (u32 i = 0; i < shown; i++)
        SetIconBlock(card->x / 8 + 1 + i * 2, card->y / 8 + 5, GetEntryIcon(&sData->activeEffects[i]));
    if (count > shown)
    {
        buffer[0] = CHAR_PLUS;
        ConvertIntToDecimalStringN(buffer + 1, count - shown, STR_CONV_MODE_LEFT_ALIGN, 2);
        text.font = FONT_SMALL_NARROW;
        text.left = x + (1 + shown * 2) * 8 + 3;
        text.top = 5 * 8 + 3;
        text.string = buffer;
        PrintTextOnWindow(&text);
    }
}

#undef CARD_HP_BAR_X
#undef CARD_HP_BAR_Y
#undef CARD_HP_BAR_SEGMENTS

static void GetOwnerText(u8 *dst, enum BattlerId battler)
{
    if (!IsOnPlayerSide(battler) && !IsTrainerBattle())
    {
        StringCopy(dst, COMPOUND_STRING("Wild Pokémon"));
    }
    else if (!ShouldShowTrainerNames())
    {
        StringCopy(dst, IsOnPlayerSide(battler) ? COMPOUND_STRING("Your Pokémon") : COMPOUND_STRING("Foe's Pokémon"));
    }
    else
    {
        u8 *str = StringCopy(dst, GetTrainerNameForBattler(battler));
        StringCopy(str, COMPOUND_STRING("'s Pokémon"));
    }
}

#define PANEL_RIGHT 75

static void Overview_DrawPanel(void)
{
    enum BattlerId battler = GetSelectedBattler();
    u32 windowId = WIN_OV_PANEL;
    u8 owner[TRAINER_NAME_LENGTH + 16];

    DrawChromeBox(B_INFO_OV_PANEL_X, B_INFO_OV_PANEL_Y, B_INFO_OV_PANEL_W, B_INFO_OV_PANEL_H,
                  IsOnPlayerSide(battler) ? BINFO_CHROME_PANEL_PLAYER : BINFO_CHROME_PANEL_FOE);
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_TRANSPARENT));

    struct PrintText text = {
        .windowId = windowId,
        .left = 4,
        .color = sTextColor_BattleInfo_Default,
        .speed = TEXT_SKIP_DRAW,
    };

    GetOwnerText(owner, battler);
    text.font = GetFontIdToFit(owner, FONT_SMALL_NARROW, 0, PANEL_RIGHT - text.left);
    text.top = 3;
    text.string = owner;
    PrintTextOnWindow(&text);

    if (!CanViewCard(battler))
    {
        text.font = FONT_SMALL_NARROW;
        text.top = 20;
        text.color = sTextColor_BattleInfo_Label;
        text.string = COMPOUND_STRING("Fainted");
        PrintTextOnWindow(&text);
    }
    else
    {
        text.font = FONT_SMALL_NARROW;
        text.color = sTextColor_BattleInfo_Label;
        text.top = 15;
        text.string = COMPOUND_STRING("Ability");
        PrintTextOnWindow(&text);
        text.top = 37;
        text.string = COMPOUND_STRING("Item");
        PrintTextOnWindow(&text);

        text.color = sTextColor_BattleInfo_Default;
        text.font = FONT_SMALL;
        text.left = 5;
        text.top = 23;
        PrintAbilityValue(text, battler, PANEL_RIGHT - text.left);
        text.top = 45;
        PrintItemValue(text, battler, PANEL_RIGHT - text.left);

        FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_LIGHT_GRAY), 4, 59, PANEL_RIGHT - 4, 1);

        for (u32 row = 0; row < B_INFO_DETAIL_STAT_ROW_COUNT; row++)
        {
            u32 y = 62 + row * 9;
            s32 stage = gBattleMons[battler].statStages[sBattleInfoDetailStatIds[row]] - DEFAULT_STAT_STAGE;

            AddTextPrinterParameterized4(windowId, FONT_SMALL_NARROW, 4, y, 0, 0,
                                         stage != 0 ? sTextColor_BattleInfo_Default : sTextColor_BattleInfo_Label,
                                         TEXT_SKIP_DRAW, sBattleInfoShortStatLabels[row]);
            DrawStageArrows(windowId, 20, y + 4, stage, 6);
            PrintStatMultiplier(windowId, FONT_SMALL_NARROW, PANEL_RIGHT + 1, y, row, stage);
        }
    }

    text.font = FONT_SMALL_NARROW;
    text.left = 4;
    text.top = 130;
    text.color = sTextColor_BattleInfo_Default;
    text.string = CanViewCard(battler) ? COMPOUND_STRING("{A_BUTTON}Details {B_BUTTON}Back") : COMPOUND_STRING("{B_BUTTON}Back");
    PrintTextOnWindow(&text);

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

#undef PANEL_RIGHT

static void Overview_TryMoveCursor(u32 direction)
{
    u32 oldCard = sData->selectedCard;
    u32 newCard = oldCard;

    if (IsDoubleBattle())
    {
        if (direction == B_INFO_CURSOR_LEFT || direction == B_INFO_CURSOR_RIGHT)
        {
            newCard = oldCard ^ 1;
        }
        else
        {
            newCard = oldCard ^ 2;
            if (!CanViewCard(GetBattlerFromSlot(newCard)))
                newCard ^= 1;
        }
    }
    else if (direction == B_INFO_CURSOR_UP || direction == B_INFO_CURSOR_DOWN)
    {
        newCard = oldCard ^ 1;
    }

    if (newCard == oldCard || newCard >= GetCardCount() || !CanViewCard(GetBattlerFromSlot(newCard)))
        return;

    PlaySE(SE_SELECT);
    sData->selectedCard = newCard;
    Overview_DrawCardChrome(oldCard);
    Overview_DrawCardChrome(newCard);
    Overview_DrawPanel();
}

// --- detail page ------------------------------------------------------------------------------------------

static s32 Detail_GetStatRowTextY(u32 row)
{
    u32 y = 7 + row * 9;

    if (row >= 5)
        y += 3;

    return y;
}

#define STATS_RIGHT 116

// The lower box: the L / R hints along the top, then the stat rows (labels; pips are sprites; multipliers)
static void Detail_RefreshStatsWindow(void)
{
    enum BattlerId battler = GetSelectedBattler();
    u32 windowId = sData->windowIds[WIN_DETAIL_STATS];

    Detail_ResetWithTransparentTextColor(windowId);

    struct PrintText text = {
        .windowId = windowId,
        .font = FONT_SHORT_NARROW,
        .top = 0,
        .color = sTextColor_BattleInfo_Default,
        .speed = TEXT_SKIP_DRAW,
    };

    text.left = 1;
    text.string = sText_BattleInfo_DetailLButtonGlyph;
    PrintTextOnWindow(&text);
    text.string = sText_BattleInfo_DetailRButtonGlyph;
    text.left = WindowWidthPx(windowId) - GetStringWidth(text.font, text.string, 0) - 2;
    PrintTextOnWindow(&text);

    for (u32 row = 0; row < B_INFO_DETAIL_STAT_ROW_COUNT; row++)
    {
        s32 stage = gBattleMons[battler].statStages[sBattleInfoDetailStatIds[row]] - DEFAULT_STAT_STAGE;
        AddTextPrinterParameterized4(windowId, FONT_SMALL_NARROW, 4, Detail_GetStatRowTextY(row), 0, 0,
                                     sTextColor_BattleInfo_Default, TEXT_SKIP_DRAW, sBattleInfoDetailStatLabels[row]);
        PrintStatMultiplier(windowId, FONT_SMALL_NARROW, STATS_RIGHT, Detail_GetStatRowTextY(row), row, stage);
    }

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

#undef STATS_RIGHT

static void Detail_RefreshItemAbilityWindow(void)
{
    enum BattlerId battler = GetSelectedBattler();
    u32 windowId = sData->windowIds[WIN_DETAIL_HEADER];
    u32 maxWidth = WindowWidthPx(windowId) - 50 - 4;

    struct PrintText text = {
        .windowId = windowId,
        .font = FONT_SHORT_NARROW,
        .color = sTextColor_BattleInfo_Default,
        .speed = TEXT_SKIP_DRAW,
        .left = 50,
    };

    text.top = 33;
    text.string = COMPOUND_STRING("Ability");
    PrintTextOnWindow(&text);
    text.top = 56;
    text.string = COMPOUND_STRING("Held Item");
    PrintTextOnWindow(&text);

    text.font = FONT_SMALL;
    text.top = 43;
    PrintAbilityValue(text, battler, maxWidth);
    text.top = 66;
    PrintItemValue(text, battler, maxWidth);

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Detail_InitEffectsList(void)
{
    DestroySpriteById(&sData->effectsScrollbarSpriteId);
    sData->activeEffectsCount = 0;
    sData->effectRowCount = 0;
    sData->effectsCursor = 0;
    sData->effectsScroll = 0;
    Detail_BuildActiveEffectsForBattler();
    Detail_RefreshEffectsSection();
}

// This Pokémon, then its side, then the field; each group headed by a row the cursor skips
static void Detail_BuildActiveEffectsForBattler(void)
{
    enum BattlerId battler = GetSelectedBattler();
    u32 lastGroup = 0xFF;

    BuildPersonalEffects(battler);
    BuildSideEffects(GetBattlerSide(battler));
    BuildFieldEffects();

    sData->effectRowCount = 0;
    for (u32 i = 0; i < sData->activeEffectsCount; i++)
    {
        if (sData->activeEffects[i].group != lastGroup)
        {
            lastGroup = sData->activeEffects[i].group;
            sData->effectRows[sData->effectRowCount++] = B_INFO_ROW_HEADER | lastGroup;
        }
        sData->effectRows[sData->effectRowCount++] = i;
    }
    sData->effectsCursor = (sData->effectRowCount > 1) ? 1 : 0;
}

static bool32 Detail_TryMoveEffectCursor(s32 direction)
{
    s32 row = sData->effectsCursor;

    if (sData->activeEffectsCount == 0 || direction == 0)
        return FALSE;

    do {
        row += direction;
        if (row < 0 || row >= sData->effectRowCount)
            return FALSE;
    } while (sData->effectRows[row] & B_INFO_ROW_HEADER);

    sData->effectsCursor = row;

    // keep the cursor on screen, with the header above it when it is the group's first entry
    u32 top = row;
    if (row > 0 && (sData->effectRows[row - 1] & B_INFO_ROW_HEADER))
        top = row - 1;
    if (top < sData->effectsScroll)
        sData->effectsScroll = top;
    else if (row >= sData->effectsScroll + B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS)
        sData->effectsScroll = row - B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS + 1;

    return TRUE;
}

static void Detail_DisplayRow(u32 windowId, u32 row, u32 rowIndex)
{
    u32 top = row * B_INFO_DETAIL_EFFECT_ROW_H;
    u32 value = sData->effectRows[rowIndex];
    u32 iconX = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT) + 1;
    u32 iconY = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP) + row * 2;
    u32 rowRight = WindowWidthPx(windowId) - 9;

    struct PrintText text = {
        .windowId = windowId,
        .color = sTextColor_BattleInfo_Default,
        .speed = TEXT_SKIP_DRAW,
    };

    if (value & B_INFO_ROW_HEADER)
    {
        switch (value & ~B_INFO_ROW_HEADER)
        {
        case B_INFO_GROUP_PERSONAL:
            text.string = COMPOUND_STRING("This Pokémon");
            break;
        case B_INFO_GROUP_SIDE:
            text.string = IsOnPlayerSide(GetSelectedBattler()) ? COMPOUND_STRING("Your side") : COMPOUND_STRING("Foe's side");
            break;
        default:
            text.string = COMPOUND_STRING("Field");
            break;
        }
        text.font = FONT_SMALL_NARROW;
        text.left = 5;
        text.top = top + 3;
        text.color = sTextColor_BattleInfo_Gold;
        PrintTextOnWindow(&text);
        FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_GOLD), 4, top + 14, rowRight - 4, 1);
        return;
    }

    const struct BattleInfo *entry = &sData->activeEffects[value];
    const struct BattleInfoEffectData *effectData = &sBattleInfoEffects[entry->label];

    assertf(effectData->name != NULL, "missing info label name/description for %d", entry->label)
    {
        return;
    }

    SetIconBlock(iconX, iconY, GetEntryIcon(entry));

    if (rowIndex == sData->effectsCursor)
    {
        FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_WHITE), 2, top, rowRight - 2, 1);
        FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_WHITE), 2, top + 15, rowRight - 2, 1);
        FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_WHITE), 2, top, 1, 16);
        FillWindowPixelRect(windowId, PIXEL_FILL(B_INFO_TEXT_COLOR_WHITE), rowRight - 1, top, 1, 16);
    }

    u8 countText[16];
    u8 nameBuffer[64];
    s32 nameLeft = 27;
    BuildEffectText(countText, entry);
    s32 countWidth = GetStringWidth(FONT_SMALL_NARROW, countText, 0);
    s32 maxNameWidth = rowRight - 3 - nameLeft - (countWidth ? countWidth + 3 : 0);
    if (countWidth && GetStringWidth(GetFontIdToFit(effectData->name, FONT_SMALL_NARROW, 0, max(maxNameWidth, 8)), effectData->name, 0) > maxNameWidth)
    {
        // a long name keeps its room: "4" instead of "4 left"; hazards drop "2 layers" (their icon shows the layers)
        BuildTurnsText(countText, entry);
        countWidth = GetStringWidth(FONT_SMALL_NARROW, countText, 0);
        maxNameWidth = rowRight - 3 - nameLeft - (countWidth ? countWidth + 3 : 0);
    }

    text.font = GetFontIdToFit(effectData->name, FONT_SMALL_NARROW, 0, max(maxNameWidth, 8));
    Detail_CopyTextToFit(nameBuffer, effectData->name, text.font, max(maxNameWidth, 8));
    text.left = nameLeft;
    text.top = top + 3;
    text.string = nameBuffer;
    PrintTextOnWindow(&text);

    if (countWidth)
    {
        text.font = FONT_SMALL_NARROW;
        text.left = rowRight - 3 - countWidth;
        text.color = sTextColor_BattleInfo_Gold;
        text.string = countText;
        PrintTextOnWindow(&text);
    }
}

static void Detail_RefreshEffectsWindow(void)
{
    u32 windowId = sData->windowIds[WIN_DETAIL_EFFECTS];

    Detail_ResetWithTransparentTextColor(windowId);
    ClearIconRect(GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT), GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP),
                  B_INFO_DETAIL_EFFECTS_WIN_W, B_INFO_DETAIL_EFFECTS_WIN_H);

    if (sData->activeEffectsCount == 0)
    {
        AddTextPrinterParameterized4(windowId, FONT_SMALL_NARROW, 6, 4, 0, 0, sTextColor_BattleInfo_Label,
                                     TEXT_SKIP_DRAW, COMPOUND_STRING("No active effects"));
    }
    else
    {
        for (u32 row = 0; row < B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS; row++)
        {
            u32 rowIndex = sData->effectsScroll + row;

            if (rowIndex >= sData->effectRowCount)
                break;

            Detail_DisplayRow(windowId, row, rowIndex);
        }
    }

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
    CopyBgTilemapBufferToVram(B_INFO_ICON_BG);
    Detail_RefreshEffectsScrollbar();
    DestroySpriteById(&sData->cursorSpriteId);
}

static void Detail_RefreshEffectsScrollbar(void)
{
    if (sData->effectRowCount <= B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS)
    {
        Detail_UpdateScrollbarLane(FALSE);
        DestroySpriteById(&sData->effectsScrollbarSpriteId);
        return;
    }

    Detail_UpdateScrollbarLane(TRUE);

    u32 windowId = sData->windowIds[WIN_DETAIL_EFFECTS];
    u32 windowLeftPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT) * 8;
    u32 windowTopPx = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP) * 8;
    u32 scrollbarX = windowLeftPx + WindowWidthPx(windowId) - 5;
    u32 scrollbarMinY = windowTopPx + 8 + 7;
    u32 scrollbarMaxY = windowTopPx + B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS * B_INFO_DETAIL_EFFECT_ROW_H - 10;
    u32 maxScroll = sData->effectRowCount - B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS;

    if (sData->effectsScroll > maxScroll)
        sData->effectsScroll = maxScroll;

    u32 spriteId;
    if (sData->effectsScrollbarSpriteId == SPRITE_NONE)
    {
        spriteId = CreateSprite(&sSpriteTemplate_BattleInfoDetailEffectsScrollbar, scrollbarX, scrollbarMinY, 0);
        if (spriteId == SPRITE_NONE)
            return;
        sData->effectsScrollbarSpriteId = spriteId;
        gSprites[spriteId].oam.priority = 0;
    }

    spriteId = sData->effectsScrollbarSpriteId;
    gSprites[spriteId].x = scrollbarX;
    gSprites[spriteId].y = scrollbarMinY + (sData->effectsScroll * (scrollbarMaxY - scrollbarMinY) + (maxScroll / 2)) / maxScroll;
    gSprites[spriteId].invisible = FALSE;
}

static void Detail_UpdateScrollbarLane(bool32 hasScrollbar)
{
    u32 windowId = sData->windowIds[WIN_DETAIL_EFFECTS];
    s32 laneX = GetWindowAttribute(windowId, WINDOW_TILEMAP_LEFT) + (WindowWidthPx(windowId) - 6) / 8;
    s32 topTileY = GetWindowAttribute(windowId, WINDOW_TILEMAP_TOP) + 1;
    s32 laneTileCount = (B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS * B_INFO_DETAIL_EFFECT_ROW_H) / 8 - 2;

    if (laneX < 0 || laneX >= B_INFO_TILEMAP_WIDTH)
        return;

    for (s32 i = 0; i <= laneTileCount; i++)
    {
        s32 tileY = topTileY + i;
        u32 index = tileY * B_INFO_TILEMAP_WIDTH + laneX;
        u32 tile = (i == 0) ? B_INFO_BG_TILE_SCROLLBAR_TOP : B_INFO_BG_TILE_SCROLLBAR_LANE;

        if (tileY < 0 || tileY >= B_INFO_TILEMAP_HEIGHT)
            continue;

        if (hasScrollbar)
            sData->bg1Tilemap[index] = (sData->bg1Tilemap[index] & 0xFC00) | tile;
        else
            sData->bg1Tilemap[index] = sBattleInfoMenuDetailsBaseTilemap[index];
    }

    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);
}

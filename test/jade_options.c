#include "global.h"
#include "difficulty.h"
#include "event_data.h"
#include "battle.h"
#include "pokedex.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "m4a.h"
#include "jade_evolve.h"
#include "jade_game_options.h"
#include "new_game.h"
#include "pokemon.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "string_util.h"
#include "text.h"
#include "constants/map_types.h"
#include "test/test.h"

// Project Jade, goal 24: the Options menu's pages.

static const struct JadeOption *FindOption(enum JadeOptionsPage page, const u8 *label)
{
    u32 i;

    for (i = 0; i < JadeOptions_GetCount(page); i++)
    {
        if (StringCompare(JadeOptions_Get(page, i)->label, label) == 0)
            return JadeOptions_Get(page, i);
    }
    return NULL;
}

TEST("Options menu: every label, value and help line fits its place (G24-b)")
{
    u32 page, i, value;
    u8 text[32];

    for (page = 0; page < JADE_OPTIONS_PAGE_COUNT; page++)
    {
        EXPECT_GT(JadeOptions_GetCount(page), 0);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, JadeOptions_GetPageName(page), 0), 70);
        for (i = 0; i < JadeOptions_GetCount(page); i++)
        {
            const struct JadeOption *option = JadeOptions_Get(page, i);

            EXPECT_LE(GetStringWidth(FONT_NORMAL, option->label, 0), JADE_OPTION_LABEL_WIDTH);
            if (option->lockedHelp != NULL)
            {
                EXPECT_LE(GetStringWidth(FONT_NORMAL, option->lockedHelp[0], 0), JADE_OPTION_HELP_WIDTH);
                EXPECT_LE(GetStringWidth(FONT_NORMAL, option->lockedHelp[1], 0), JADE_OPTION_HELP_WIDTH);
            }
            for (value = 0; value < option->count; value++)
            {
                const u8 *const *help = option->help[option->oneHelp ? 0 : value];

                JadeOptions_GetValueText(option, value, text);
                EXPECT_LE(GetStringWidth(FONT_NORMAL, text, 0), JADE_OPTION_VALUE_WIDTH);
                EXPECT_LE(GetStringWidth(FONT_NORMAL, help[0], 0), JADE_OPTION_HELP_WIDTH);
                EXPECT_LE(GetStringWidth(FONT_NORMAL, help[1], 0), JADE_OPTION_HELP_WIDTH);
            }
        }
    }
}

TEST("Options menu: every setting steps through all its choices and wraps, except the run's (G24-b)")
{
    struct SaveBlock2 *save = gSaveBlock2Ptr;
    u32 page, i, n;

    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    FlagSet(FLAG_JADE_TYPE_ANALYSIS);
    AddBagItem(ITEM_MACH_BIKE, 1);
    ASSUME(JadeBike_CanChange());
    for (page = 0; page < JADE_OPTIONS_PAGE_COUNT; page++)
    {
        for (i = 0; i < JadeOptions_GetCount(page); i++)
        {
            const struct JadeOption *option = JadeOptions_Get(page, i);
            u32 start = option->get();

            EXPECT_EQ(JadeOptions_IsLocked(option), page == JADE_OPTIONS_PAGE_RUN);
            if (JadeOptions_IsLocked(option))
            {
                EXPECT(!JadeOptions_Change(option, 1));
                EXPECT_EQ(option->get(), start);
                continue;
            }
            if (option->isVolume) // stops at both ends
            {
                option->set(option->count - 1);
                EXPECT(!JadeOptions_Change(option, 1));
                for (n = option->count - 1; n > 0; n--)
                {
                    EXPECT(JadeOptions_Change(option, -1));
                    EXPECT_EQ(option->get(), n - 1);
                }
                EXPECT(!JadeOptions_Change(option, -1));
                option->set(start);
                continue;
            }
            for (n = 1; n <= option->count; n++)
            {
                EXPECT(JadeOptions_Change(option, 1));
                EXPECT_EQ(option->get(), (start + n) % option->count);
            }
            EXPECT(JadeOptions_Change(option, -1));
            EXPECT_EQ(option->get(), (start + option->count - 1) % option->count);
            option->set(start);
        }
    }
    EXPECT(save == gSaveBlock2Ptr);
    RemoveBagItem(ITEM_MACH_BIKE, 1);
    FlagClear(FLAG_JADE_TYPE_ANALYSIS);
}

TEST("Options menu: ANIMATIONS OFF keeps the last speed (goal 1)")
{
    const struct JadeOption *option = FindOption(JADE_OPTIONS_PAGE_BATTLE, COMPOUND_STRING("ANIMATIONS"));

    ASSUME(option != NULL);
    option->set(OPTIONS_ANIM_SPEED_X8);
    EXPECT(!gSaveBlock2Ptr->optionsBattleSceneOff);
    EXPECT(JadeOptions_Change(option, 1));
    EXPECT(gSaveBlock2Ptr->optionsBattleSceneOff);
    EXPECT(gSaveBlock2Ptr->optionsAnimSpeed == OPTIONS_ANIM_SPEED_X8);
    option->set(OPTIONS_ANIM_SPEED_X1);
    EXPECT(!gSaveBlock2Ptr->optionsBattleSceneOff);
}

TEST("Options menu: HARD and RADICAL lock BATTLE STYLE to SET (goal 5)")
{
    enum DifficultyLevel tier = DIFFICULTY_NORMAL;
    const struct JadeOption *option = FindOption(JADE_OPTIONS_PAGE_BATTLE, COMPOUND_STRING("BATTLE STYLE"));
    bool32 forced;

    PARAMETRIZE { tier = DIFFICULTY_EASY; }
    PARAMETRIZE { tier = DIFFICULTY_NORMAL; }
    PARAMETRIZE { tier = DIFFICULTY_HARD; }
    PARAMETRIZE { tier = DIFFICULTY_RADICAL; }

    ASSUME(option != NULL);
    forced = (tier == DIFFICULTY_HARD || tier == DIFFICULTY_RADICAL);
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    SetCurrentDifficultyLevel(tier);
    EXPECT_EQ(JadeOptions_IsLocked(option), forced);
    EXPECT_EQ(option->get(), forced ? OPTIONS_BATTLE_STYLE_SET : OPTIONS_BATTLE_STYLE_SHIFT);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Options menu: the GAME page's settings start as the game was before them (G24-f)")
{
    static const u8 *const sBefore[] = {COMPOUND_STRING("ON"), COMPOUND_STRING("ASK"), COMPOUND_STRING("ASK"), COMPOUND_STRING("ON"), COMPOUND_STRING("OFF")};
    u8 text[32];
    u32 i;

    EXPECT_EQ(offsetof(struct SaveBlock2, pokedex), 0x18); // the new bits are old padding
    EXPECT_EQ(JadeOptions_GetCount(JADE_OPTIONS_PAGE_GAME), ARRAY_COUNT(sBefore));
    for (i = 0; i < ARRAY_COUNT(sBefore); i++)
    {
        JadeOptions_GetValueText(JadeOptions_Get(JADE_OPTIONS_PAGE_GAME, i), 0, text);
        EXPECT_EQ(StringCompare(text, sBefore[i]), 0);
    }
}

TEST("NICKNAMES SKIP drops the question after a catch, except in a NUZLOCKE run (G24-f)")
{
    gSaveBlock2Ptr->optionsNicknamesSkip = FALSE;
    EXPECT(!JadeGame_SkipsCatchNickname());
    gSaveBlock2Ptr->optionsNicknamesSkip = TRUE;
    EXPECT(JadeGame_SkipsCatchNickname());
    FlagSet(FLAG_JADE_NUZLOCKE);
    EXPECT(!JadeGame_SkipsCatchNickname());
    FlagClear(FLAG_JADE_NUZLOCKE);
    gSaveBlock2Ptr->optionsNicknamesSkip = FALSE;
}

TEST("REPEL AUTO needs another one in the BAG (G24-f)")
{
    ClearBag();
    VarSet(VAR_REPEL_STEP_COUNT, 0);
    gSaveBlock2Ptr->optionsRepelAuto = TRUE;
    JadeGame_CheckAutoRepel();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    AddBagItem(ITEM_SUPER_REPEL, 1);
    JadeGame_CheckAutoRepel();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSaveBlock2Ptr->optionsRepelAuto = FALSE;
    JadeGame_CheckAutoRepel();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    ClearBag();
}

TEST("EVOLVE NOTICE OFF queues no notice (G24-f)")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    ZeroPlayerPartyMons();
    JadeEvolve_ClearNotices();
    CreateMon(mon, SPECIES_BULBASAUR, 16, 1, OTID_STRUCT_RANDOM_NO_SHINY);
    gSaveBlock2Ptr->optionsEvolveNoticeOff = TRUE;
    JadeEvolve_QueueNotice(mon);
    EXPECT_EQ(JadeEvolve_PendingNoticeCount(), 0);
    EXPECT(JadeEvolve_CanEvolve(mon)); // the party menu's EVOLVE is still there
    gSaveBlock2Ptr->optionsEvolveNoticeOff = FALSE;
    JadeEvolve_QueueNotice(mon);
    EXPECT_EQ(JadeEvolve_PendingNoticeCount(), 1);
    JadeEvolve_ClearNotices();
    ZeroPlayerPartyMons();
}

TEST("AUTOSAVE waits for a standing player and never makes a new game's first save (G24-f)")
{
    u32 savedState = gPlayerAvatar.tileTransitionState;
    bool32 savedDifferent = gDifferentSaveFile;

    JadeAutosave_Cancel();
    gSaveBlock2Ptr->optionsAutosave = FALSE;
    JadeAutosave_Request();
    EXPECT(!JadeAutosave_IsPending());

    gSaveBlock2Ptr->optionsAutosave = TRUE;
    JadeAutosave_Request();
    EXPECT(JadeAutosave_IsPending());
    gPlayerAvatar.tileTransitionState = T_TILE_TRANSITION;
    EXPECT(!JadeAutosave_TryStart());
    EXPECT(JadeAutosave_IsPending());

    gPlayerAvatar.tileTransitionState = T_NOT_MOVING;
    gDifferentSaveFile = TRUE;
    EXPECT(!JadeAutosave_TryStart());
    EXPECT(!JadeAutosave_IsPending()); // dropped, not kept for later

    gSaveBlock2Ptr->optionsAutosave = FALSE;
    gDifferentSaveFile = savedDifferent;
    gPlayerAvatar.tileTransitionState = savedState;
}

TEST("Options menu: the BATTLE page's new settings start as the game was before them (G24-g)")
{
    static const u8 *const sBefore[][2] =
    {
        {COMPOUND_STRING("BATTLE TEXT"), COMPOUND_STRING("NORMAL")},
        {COMPOUND_STRING("EFFECTIVENESS"), COMPOUND_STRING("SEEN")},
        {COMPOUND_STRING("TYPE ICONS"), COMPOUND_STRING("OFF")},
        {COMPOUND_STRING("FOE HP"), COMPOUND_STRING("BAR")},
    };
    u8 text[32];
    u32 i;

    FlagSet(FLAG_JADE_TYPE_ANALYSIS);
    gSaveBlock2Ptr->optionsFastBattleText = 0;
    gSaveBlock2Ptr->optionsEffectiveness = 0;
    gSaveBlock2Ptr->optionsTypeIcons = 0;
    gSaveBlock2Ptr->optionsFoeHpPercent = 0;
    for (i = 0; i < ARRAY_COUNT(sBefore); i++)
    {
        const struct JadeOption *option = FindOption(JADE_OPTIONS_PAGE_BATTLE, sBefore[i][0]);

        EXPECT(option != NULL);
        JadeOptions_GetValueText(option, option->get(), text);
        EXPECT_EQ(StringCompare(text, sBefore[i][1]), 0);
    }
    FlagClear(FLAG_JADE_TYPE_ANALYSIS);
}

TEST("EFFECTIVENESS and TYPE ICONS follow the POKéDEX (G24-g)")
{
    u32 state, dexNum = SpeciesToNationalPokedexNum(SPECIES_WURMPLE);

    ResetPokedex();
    FlagSet(FLAG_JADE_TYPE_ANALYSIS);
    for (state = 0; state < 3; state++) // unknown, seen, caught
    {
        if (state >= 1)
            GetSetPokedexFlag(dexNum, FLAG_SET_SEEN);
        if (state == 2)
            GetSetPokedexFlag(dexNum, FLAG_SET_CAUGHT);
        gSaveBlock2Ptr->optionsEffectiveness = JADE_EFFECTIVENESS_SEEN;
        EXPECT_EQ(!!JadeBattle_ShowsEffectiveness(SPECIES_WURMPLE), state >= 1);
        gSaveBlock2Ptr->optionsEffectiveness = JADE_EFFECTIVENESS_ALWAYS;
        EXPECT(JadeBattle_ShowsEffectiveness(SPECIES_WURMPLE));
        gSaveBlock2Ptr->optionsEffectiveness = JADE_EFFECTIVENESS_OFF;
        EXPECT(!JadeBattle_ShowsEffectiveness(SPECIES_WURMPLE));

        gSaveBlock2Ptr->optionsTypeIcons = JADE_TYPE_ICONS_OFF;
        EXPECT(!JadeBattle_ShowsTypes(SPECIES_WURMPLE));
        gSaveBlock2Ptr->optionsTypeIcons = JADE_TYPE_ICONS_CAUGHT;
        EXPECT_EQ(!!JadeBattle_ShowsTypes(SPECIES_WURMPLE), state == 2);
        gSaveBlock2Ptr->optionsTypeIcons = JADE_TYPE_ICONS_SEEN;
        EXPECT_EQ(!!JadeBattle_ShowsTypes(SPECIES_WURMPLE), state >= 1);
        gSaveBlock2Ptr->optionsTypeIcons = JADE_TYPE_ICONS_ALWAYS;
        EXPECT(JadeBattle_ShowsTypes(SPECIES_WURMPLE));
    }
    gSaveBlock2Ptr->optionsEffectiveness = 0;
    gSaveBlock2Ptr->optionsTypeIcons = 0;
    FlagClear(FLAG_JADE_TYPE_ANALYSIS);
    ResetPokedex();
}

TEST("BATTLE TEXT FAST halves message waits, but not short pauses or link battles (G24-g)")
{
    u32 savedFlags = gBattleTypeFlags;

    gBattleTypeFlags = 0;
    gSaveBlock2Ptr->optionsFastBattleText = FALSE;
    EXPECT_EQ(JadeBattle_GetMessageWait(B_WAIT_TIME_LONG), B_WAIT_TIME_LONG);
    gSaveBlock2Ptr->optionsFastBattleText = TRUE;
    EXPECT_EQ(JadeBattle_GetMessageWait(B_WAIT_TIME_LONG), B_WAIT_TIME_LONG / 2);
    EXPECT_EQ(JadeBattle_GetMessageWait(10), 10);
    EXPECT_EQ(JadeBattle_GetMessageWait(0), 0);
    gBattleTypeFlags = BATTLE_TYPE_LINK;
    EXPECT_EQ(JadeBattle_GetMessageWait(B_WAIT_TIME_LONG), B_WAIT_TIME_LONG);
    gBattleTypeFlags = savedFlags;
    gSaveBlock2Ptr->optionsFastBattleText = FALSE;
}

TEST("Type analysis: off and locked until PROF. BIRCH's update, and the choices are kept (G24-h)")
{
    const struct JadeOption *effectiveness = FindOption(JADE_OPTIONS_PAGE_BATTLE, COMPOUND_STRING("EFFECTIVENESS"));
    const struct JadeOption *typeIcons = FindOption(JADE_OPTIONS_PAGE_BATTLE, COMPOUND_STRING("TYPE ICONS"));

    FlagClear(FLAG_JADE_TYPE_ANALYSIS);
    gSaveBlock2Ptr->optionsEffectiveness = JADE_EFFECTIVENESS_ALWAYS;
    gSaveBlock2Ptr->optionsTypeIcons = JADE_TYPE_ICONS_ALWAYS;
    EXPECT(!JadeBattle_ShowsEffectiveness(SPECIES_WURMPLE));
    EXPECT(!JadeBattle_ShowsTypes(SPECIES_WURMPLE));
    EXPECT(JadeOptions_IsLocked(effectiveness));
    EXPECT(JadeOptions_IsLocked(typeIcons));
    EXPECT_EQ(effectiveness->get(), 0); // OFF
    EXPECT_EQ(typeIcons->get(), 0);

    FlagSet(FLAG_JADE_TYPE_ANALYSIS);
    EXPECT(JadeBattle_ShowsEffectiveness(SPECIES_WURMPLE));
    EXPECT(JadeBattle_ShowsTypes(SPECIES_WURMPLE));
    EXPECT(!JadeOptions_IsLocked(effectiveness));
    EXPECT(!JadeOptions_IsLocked(typeIcons));
    EXPECT_EQ(effectiveness->get(), 2); // ALWAYS
    EXPECT_EQ(typeIcons->get(), JADE_TYPE_ICONS_ALWAYS);

    FlagClear(FLAG_JADE_TYPE_ANALYSIS);
    gSaveBlock2Ptr->optionsEffectiveness = 0;
    gSaveBlock2Ptr->optionsTypeIcons = 0;
}

TEST("Type analysis: PROF. BIRCH calls outdoors after the first BADGE, once (G24-h)")
{
    u32 i, savedType = gMapHeader.mapType;
    bool32 hadBadge = FlagGet(FLAG_BADGE01_GET);

    FlagClear(FLAG_JADE_TYPE_ANALYSIS);
    FlagClear(FLAG_BADGE01_GET);
    gMapHeader.mapType = MAP_TYPE_CITY;
    for (i = 0; i < 10; i++)
        EXPECT(JadeTypeAnalysis_GetStepScript() == NULL);

    FlagSet(FLAG_BADGE01_GET);
    gMapHeader.mapType = MAP_TYPE_INDOOR; // still in the GYM
    for (i = 0; i < 10; i++)
        EXPECT(JadeTypeAnalysis_GetStepScript() == NULL);

    gMapHeader.mapType = MAP_TYPE_CITY;
    for (i = 0; i < 10 && JadeTypeAnalysis_GetStepScript() == NULL; i++)
        ;
    EXPECT_EQ(i, 2); // the third step

    FlagSet(FLAG_JADE_TYPE_ANALYSIS); // the script does
    for (i = 0; i < 10; i++)
        EXPECT(JadeTypeAnalysis_GetStepScript() == NULL);

    FlagClear(FLAG_JADE_TYPE_ANALYSIS);
    if (!hadBadge)
        FlagClear(FLAG_BADGE01_GET);
    gMapHeader.mapType = savedType;
}

TEST("BIKE changes the bike in the BAG and the registered one, but not while riding (G24-i)")
{
    const struct JadeOption *option = FindOption(JADE_OPTIONS_PAGE_CONTROLS, COMPOUND_STRING("BIKE"));
    u32 savedFlags = gPlayerAvatar.flags, savedRegistered = gSaveBlock1Ptr->registeredItem;
    u8 text[32];

    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_ON_FOOT;
    EXPECT(JadeOptions_IsLocked(option)); // no bike yet
    JadeOptions_GetValueText(option, option->get(), text);
    EXPECT_EQ(StringCompare(text, COMPOUND_STRING("NONE")), 0);

    AddBagItem(ITEM_MACH_BIKE, 1);
    gSaveBlock1Ptr->registeredItem = ITEM_MACH_BIKE;
    EXPECT(JadeOptions_Change(option, 1));
    EXPECT(CheckBagHasItem(ITEM_ACRO_BIKE, 1));
    EXPECT(!CheckBagHasItem(ITEM_MACH_BIKE, 1));
    EXPECT_EQ(gSaveBlock1Ptr->registeredItem, ITEM_ACRO_BIKE);

    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_ACRO_BIKE;
    EXPECT(!JadeOptions_Change(option, 1));
    EXPECT(CheckBagHasItem(ITEM_ACRO_BIKE, 1));

    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_ON_FOOT;
    gSaveBlock1Ptr->registeredItem = ITEM_DOWSING_MACHINE; // something else stays registered
    EXPECT(JadeOptions_Change(option, 1));
    EXPECT(CheckBagHasItem(ITEM_MACH_BIKE, 1));
    EXPECT_EQ(gSaveBlock1Ptr->registeredItem, ITEM_DOWSING_MACHINE);

    RemoveBagItem(ITEM_MACH_BIKE, 1);
    gSaveBlock1Ptr->registeredItem = savedRegistered;
    gPlayerAvatar.flags = savedFlags;
}

TEST("B IN BATTLE and R IN BATTLE start as the game was before them (G24-i)")
{
    gSaveBlock2Ptr->optionsBMovesToRun = 0;
    gSaveBlock2Ptr->optionsLastBallOff = 0;
    EXPECT(!JadeBattle_BMovesToRun());
    EXPECT(JadeBattle_RThrowsBall());
    FindOption(JADE_OPTIONS_PAGE_CONTROLS, COMPOUND_STRING("B IN BATTLE"))->set(1);
    FindOption(JADE_OPTIONS_PAGE_CONTROLS, COMPOUND_STRING("R IN BATTLE"))->set(1);
    EXPECT(JadeBattle_BMovesToRun());
    EXPECT(!JadeBattle_RThrowsBall());
    gSaveBlock2Ptr->optionsBMovesToRun = 0;
    gSaveBlock2Ptr->optionsLastBallOff = 0;
}

TEST("AUTO TEXT: off never goes on by itself; on goes on after its wait, every time (G24-j)")
{
    u32 i, n;

    gSaveBlock2Ptr->optionsAutoText = FALSE;
    JadeAutoText_ResetWait();
    for (i = 0; i < JADE_AUTO_TEXT_FRAMES * 2; i++)
        EXPECT(!JadeAutoText_IsWaitOver());

    gSaveBlock2Ptr->optionsAutoText = TRUE;
    for (n = 0; n < 2; n++)
    {
        for (i = 1; i < JADE_AUTO_TEXT_FRAMES; i++)
            EXPECT(!JadeAutoText_IsWaitOver());
        EXPECT(JadeAutoText_IsWaitOver());
    }
    gSaveBlock2Ptr->optionsAutoText = FALSE;
}

TEST("DAY TINT: FULL changes nothing, SOFT halves the night's tint, OFF looks like the day (G24-j)")
{
    struct TimeBlendSettings night = {gTimeOfDayBlend[TIME_NIGHT], gTimeOfDayBlend[TIME_NIGHT], 256, 0};
    struct TimeBlendSettings blend = night;
    u32 savedTime = gTimeOfDay, shift;

    gTimeOfDay = TIME_NIGHT;
    gSaveBlock2Ptr->optionsDayTint = JADE_DAY_TINT_FULL;
    JadeDayTint_Apply(&blend);
    EXPECT(blend.startBlend.blendColor == night.startBlend.blendColor);
    EXPECT_EQ(blend.altWeight, 0);
    EXPECT_EQ(JadeDayTint_GetDrawnTime(), TIME_NIGHT);

    gSaveBlock2Ptr->optionsDayTint = JADE_DAY_TINT_SOFT;
    JadeDayTint_Apply(&blend);
    for (shift = 0; shift < 24; shift += 8)
        EXPECT_EQ((blend.startBlend.blendColor >> shift) & 0xFF, 128 + ((night.startBlend.blendColor >> shift) & 0xFF) / 2);
    EXPECT(blend.endBlend.blendColor == blend.startBlend.blendColor);
    EXPECT(blend.startBlend.isTint);

    blend = night;
    gSaveBlock2Ptr->optionsDayTint = JADE_DAY_TINT_OFF;
    JadeDayTint_Apply(&blend);
    EXPECT(!blend.startBlend.isTint);
    EXPECT(blend.startBlend.coeff == 0);
    EXPECT_EQ(blend.altWeight, 256);
    EXPECT_EQ(JadeDayTint_GetDrawnTime(), TIME_DAY);
    EXPECT_EQ(gTimeOfDay, TIME_NIGHT); // encounters and evolutions

    gSaveBlock2Ptr->optionsDayTint = JADE_DAY_TINT_FULL;
    gTimeOfDay = savedTime;
}

TEST("MUSIC and SOUND EFFECTS start at full volume and each scales its own players (G24-k)")
{
    gSaveBlock2Ptr->optionsMusicDown = 0;
    gSaveBlock2Ptr->optionsEffectsDown = 0;
    EXPECT_EQ(FindOption(JADE_OPTIONS_PAGE_SOUND, COMPOUND_STRING("MUSIC"))->get(), JADE_VOLUME_MAX);
    EXPECT_EQ(FindOption(JADE_OPTIONS_PAGE_SOUND, COMPOUND_STRING("SOUND EFFECTS"))->get(), JADE_VOLUME_MAX);
    EXPECT_EQ(JadeSound_ScaleVolume(&gMPlayInfo_BGM, 200), 200);

    JadeSound_SetMusicVolume(5);
    EXPECT_EQ(JadeSound_ScaleVolume(&gMPlayInfo_BGM, 200), 100);
    EXPECT_EQ(JadeSound_ScaleVolume(&gMPlayInfo_SE1, 200), 200);
    EXPECT_EQ(JadeSound_ScaleVolume(&gPokemonCryMusicPlayers[0], 200), 200);

    JadeSound_SetMusicVolume(JADE_VOLUME_MAX);
    JadeSound_SetEffectsVolume(0);
    EXPECT_EQ(JadeSound_ScaleVolume(&gMPlayInfo_BGM, 200), 200);
    EXPECT_EQ(JadeSound_ScaleVolume(&gMPlayInfo_SE3, 200), 0);
    EXPECT_EQ(JadeSound_ScaleVolume(&gPokemonCryMusicPlayers[1], 200), 0);
    JadeSound_SetEffectsVolume(JADE_VOLUME_MAX);
}

TEST("The SOUND page's bytes don't move the save block (G24-k)")
{
    EXPECT_EQ(offsetof(struct SaveBlock2, localTimeOffset), 0x98);
    EXPECT_EQ(offsetof(struct SaveBlock2, pokedex), 0x18);
}

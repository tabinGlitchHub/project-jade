#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "battle_util.h"
#include "caps.h"
#include "data.h"
#include "difficulty.h"
#include "event_data.h"
#include "jade_difficulty.h"
#include "jade_run_settings.h"
#include "pokemon.h"
#include "text.h"
#include "trainer_util.h"
#include "constants/battle_ai.h"

// Project Jade, goal 5: difficulty tiers and the new-game settings screen.
// Trainers 4 and 5 come from test/battle/trainer_control.party: 4 has only a Normal team (Mewtwo Lv5),
// 5 has Normal (Mewtwo Lv50), Easy (Metapod Lv1) and Hard (Arceus Lv99) teams but no Radical one.

static void SetBadges(u32 count)
{
    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
    {
        if (flag - FLAG_BADGE01_GET < count)
            FlagSet(flag);
        else
            FlagClear(flag);
    }
    FlagClear(FLAG_IS_CHAMPION);
}

TEST("Difficulty: a save from before goal 5 (var 0) plays on Normal, and every tier round-trips")
{
    VarSet(B_VAR_DIFFICULTY, 0);
    EXPECT_EQ(GetCurrentDifficultyLevel(), DIFFICULTY_NORMAL);
    for (u32 tier = DIFFICULTY_EASY; tier <= DIFFICULTY_RADICAL; tier++)
    {
        SetCurrentDifficultyLevel(tier);
        EXPECT_EQ(GetCurrentDifficultyLevel(), tier);
    }
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    EXPECT_EQ(VarGet(B_VAR_DIFFICULTY), 0);
}

TEST("Difficulty: tier level changes round to the nearest level")
{
    EXPECT_EQ(JadeTier_AdjustLevel(15, DIFFICULTY_EASY + 1), 13);
    EXPECT_EQ(JadeTier_AdjustLevel(15, DIFFICULTY_HARD + 1), 17);
    EXPECT_EQ(JadeTier_AdjustLevel(15, DIFFICULTY_RADICAL + 1), 18);
    EXPECT_EQ(JadeTier_AdjustLevel(58, DIFFICULTY_HARD + 1), 64);
    EXPECT_EQ(JadeTier_AdjustLevel(1, DIFFICULTY_EASY + 1), 1);
    EXPECT_EQ(JadeTier_AdjustLevel(95, DIFFICULTY_RADICAL + 1), MAX_LEVEL);
    EXPECT_EQ(JadeTier_AdjustLevel(15, JADE_TIER_BOOST_NONE), 15);
}

TEST("Difficulty: only opponents without a team for the tier get its boost")
{
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    EXPECT_EQ(JadeTier_GetTrainerBoost(4), JADE_TIER_BOOST_NONE);
    SetCurrentDifficultyLevel(DIFFICULTY_HARD);
    EXPECT_EQ(JadeTier_GetTrainerBoost(4), DIFFICULTY_HARD + 1);
    EXPECT_EQ(JadeTier_GetTrainerBoost(5), JADE_TIER_BOOST_NONE); // has a Hard team
    EXPECT_EQ(JadeTier_GetTrainerBoost(TRAINER_PARTNER(1)), JADE_TIER_BOOST_NONE);
    SetCurrentDifficultyLevel(DIFFICULTY_RADICAL);
    EXPECT_EQ(JadeTier_GetTrainerBoost(5), DIFFICULTY_RADICAL + 1); // no Radical team
    SetCurrentDifficultyLevel(DIFFICULTY_EASY);
    EXPECT_EQ(JadeTier_GetTrainerBoost(5), JADE_TIER_BOOST_NONE); // has an Easy team
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

static void GenerateFirstMon(struct Pokemon *mon, u16 trainerId, u32 boost)
{
    const struct Trainer *trainer = GetTrainerStructFromId(trainerId);
    struct TrainerGenerator gen;

    MakeTrainerGenerator(&gen, trainer);
    gen.jadeBoostTier = boost;
    GenerateMonFromTrainerMon(mon, &trainer->party[0], &gen);
}

TEST("Difficulty: Radical boosts a Normal team: +20% levels, IVs 31, EVs in the two best stats")
{
    struct Pokemon mon;

    SetCurrentDifficultyLevel(DIFFICULTY_RADICAL);
    GenerateFirstMon(&mon, 5, JadeTier_GetTrainerBoost(5));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_MEWTWO);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 60);
    for (u32 i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV + i), MAX_PER_STAT_IVS);
    // Mewtwo: Sp. Atk 154 and Speed 130 first, then Attack 110.
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPATK_EV), MAX_PER_STAT_EVS);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED_EV), MAX_PER_STAT_EVS);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK_EV), MAX_TOTAL_EVS - 2 * MAX_PER_STAT_EVS);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), 0);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty: Hard raises levels 10% with IVs 31; Easy lowers them 10% with IVs 0; Normal is vanilla")
{
    struct Pokemon mon;

    GenerateFirstMon(&mon, 4, DIFFICULTY_HARD + 1);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 6);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED_IV), MAX_PER_STAT_IVS);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPATK_EV), 0);

    GenerateFirstMon(&mon, 5, DIFFICULTY_EASY + 1); // the Normal Mewtwo Lv50, weakened
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 45);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV), 0);

    GenerateFirstMon(&mon, 4, JADE_TIER_BOOST_NONE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 5);
}

TEST("Difficulty: level cap is off on Easy/Normal, vanilla on Radical, the leader's Hard ace on Hard")
{
    SetBadges(0);
    SetCurrentDifficultyLevel(DIFFICULTY_EASY);
    EXPECT_EQ(GetCurrentLevelCap(), MAX_LEVEL);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    EXPECT_EQ(GetCurrentLevelCap(), MAX_LEVEL);

    SetCurrentDifficultyLevel(DIFFICULTY_RADICAL);
    EXPECT_EQ(GetCurrentLevelCap(), 15);
    SetBadges(1);
    EXPECT_EQ(GetCurrentLevelCap(), 19);
    SetBadges(8);
    EXPECT_EQ(GetCurrentLevelCap(), 58);
    FlagSet(FLAG_IS_CHAMPION);
    EXPECT_EQ(GetCurrentLevelCap(), MAX_LEVEL);

    // The test build has no gym leader data, so Hard falls back to the vanilla level there; the ace
    // level itself is checked on a test trainer.
    SetCurrentDifficultyLevel(DIFFICULTY_HARD);
    SetBadges(0);
    EXPECT_EQ(GetCurrentLevelCap(), 15);
    EXPECT_EQ(JadeTier_GetTrainerAceLevel(4), 6);   // Normal team Lv5, +10%
    EXPECT_EQ(JadeTier_GetTrainerAceLevel(5), 99);  // its own Hard team, as written

    SetBadges(0);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty: Hard and Radical add smart AI (Radical with prediction), never for partners")
{
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    EXPECT(JadeTier_GetExtraAiFlags(4) == (0));
    SetCurrentDifficultyLevel(DIFFICULTY_EASY);
    EXPECT(JadeTier_GetExtraAiFlags(4) == (0));
    SetCurrentDifficultyLevel(DIFFICULTY_HARD);
    EXPECT(JadeTier_GetExtraAiFlags(4) == (AI_FLAG_SMART_TRAINER));
    EXPECT(JadeTier_GetExtraAiFlags(TRAINER_PARTNER(1)) == 0);
    SetCurrentDifficultyLevel(DIFFICULTY_RADICAL);
    EXPECT(JadeTier_GetExtraAiFlags(4) == (AI_FLAG_SMART_TRAINER | AI_FLAG_PREDICTION));
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty: Hard and Radical force Set style and block the bag in trainer battles only")
{
    u32 savedFlags = gBattleTypeFlags;

    for (u32 tier = DIFFICULTY_EASY; tier <= DIFFICULTY_RADICAL; tier++)
    {
        bool32 strict = (tier == DIFFICULTY_HARD || tier == DIFFICULTY_RADICAL);

        SetCurrentDifficultyLevel(tier);
        EXPECT_EQ(JadeTier_ForcesSetStyle(), strict);
        gBattleTypeFlags = BATTLE_TYPE_TRAINER;
        EXPECT_EQ(IsAllowedToUseBag(), !strict);
        gBattleTypeFlags = 0;
        EXPECT(IsAllowedToUseBag());
    }
    gBattleTypeFlags = savedFlags;
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Settings screen: the chosen difficulty and Nuzlocke are applied once, after the new-game wipe")
{
    JadeRunSettings_SetPending(DIFFICULTY_RADICAL, TRUE, TRUE);
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    JadeRunSettings_ApplyPending();
    EXPECT_EQ(GetCurrentDifficultyLevel(), DIFFICULTY_RADICAL);
    EXPECT(JadeRun_IsNuzlocke());
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsBattleStyle, OPTIONS_BATTLE_STYLE_SET);

    // Nothing pending (the dev boot-into-battle ROM skips the screen): nothing changes.
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    JadeRunSettings_ApplyPending();
    EXPECT_EQ(GetCurrentDifficultyLevel(), DIFFICULTY_NORMAL);

    JadeRunSettings_SetPending(DIFFICULTY_EASY, FALSE, TRUE);
    JadeRunSettings_ApplyPending();
    EXPECT_EQ(GetCurrentDifficultyLevel(), DIFFICULTY_EASY);
    EXPECT(!JadeRun_IsNuzlocke());
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Settings screen: every help line fits its box")
{
    const u32 maxWidth = 26 * 8 - 8; // window width minus the left margin
    const struct JadeRunSettingsHelp *help;

    for (u32 tier = DIFFICULTY_EASY; tier <= DIFFICULTY_RADICAL; tier++)
    {
        help = JadeRunSettings_GetHelp(JADE_RUN_ROW_DIFFICULTY, tier);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, help->line1, 0), maxWidth);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, help->line2, 0), maxWidth);
    }
    for (u32 on = 0; on < 2; on++)
    {
        help = JadeRunSettings_GetHelp(JADE_RUN_ROW_NUZLOCKE, on);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, help->line1, 0), maxWidth);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, help->line2, 0), maxWidth);
    }
    for (u32 value = 0; value <= JADE_DEXNAV_HELP_ALWAYS_ON; value++) // off, on, on without Nuzlocke (G14)
    {
        help = JadeRunSettings_GetHelp(JADE_RUN_ROW_DEXNAV, value);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, help->line1, 0), maxWidth);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, help->line2, 0), maxWidth);
    }
    for (u32 nextRun = 0; nextRun < 2; nextRun++) // a new game, or the run after a lost one (goal 5b)
    {
        help = JadeRunSettings_GetHelp(JADE_RUN_ROW_START, nextRun);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, help->line1, 0), maxWidth);
        EXPECT_LE(GetStringWidth(FONT_NORMAL, help->line2, 0), maxWidth);
    }
}

// A dialogue box message: every line fits the 27-tile box with room for the down arrow after it, and
// no page has more than two lines. Returns the number of pages.
static u32 ExpectMessageFitsBox(const u8 *text)
{
    u8 line[64];
    u32 length = 0, linesOnPage = 1, pages = 1;

    for (;; text++)
    {
        if (*text == CHAR_NEWLINE || *text == CHAR_PROMPT_CLEAR || *text == EOS)
        {
            line[length] = EOS;
            EXPECT_LE(GetStringWidth(FONT_NORMAL, line, 0), 27 * 8 - 8);
            length = 0;
            if (*text == EOS)
                break;
            if (*text == CHAR_NEWLINE)
            {
                linesOnPage++;
                EXPECT_LE(linesOnPage, 2);
            }
            else
            {
                linesOnPage = 1;
                pages++;
            }
        }
        else if (length < ARRAY_COUNT(line) - 1)
        {
            line[length++] = *text;
        }
        else
        {
            EXPECT(FALSE); // a line far too long for the box
            break;
        }
    }
    return pages;
}

TEST("Options menu: the read-only rows fit, and A's dialogue box fits for every tier and Nuzlocke")
{
    u8 message[0x3E8];

    for (u32 tier = DIFFICULTY_EASY; tier <= DIFFICULTY_RADICAL; tier++)
    {
        EXPECT_LE(GetStringWidth(FONT_NORMAL, JadeRun_GetDifficultyName(tier), 0), 198 - 104); // right-aligned value
        SetCurrentDifficultyLevel(tier);
        JadeRun_BuildSettingMessage(message, JADE_RUN_ROW_DIFFICULTY);
        EXPECT_EQ(ExpectMessageFitsBox(message), 2); // "This run's difficulty is X.", then the tier's help
    }
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);

    FlagClear(FLAG_JADE_NUZLOCKE);
    JadeRun_BuildSettingMessage(message, JADE_RUN_ROW_NUZLOCKE);
    EXPECT_EQ(ExpectMessageFitsBox(message), 1);

    FlagSet(FLAG_JADE_NUZLOCKE);
    JadeRun_BuildSettingMessage(message, JADE_RUN_ROW_NUZLOCKE);
    EXPECT_GT(ExpectMessageFitsBox(message), 5); // an intro page, then the rules
    FlagClear(FLAG_JADE_NUZLOCKE);

    // Goal 14: DEXNAV, on (with how to use it) or off.
    FlagClear(FLAG_JADE_DEXNAV_OFF);
    JadeRun_BuildSettingMessage(message, JADE_RUN_ROW_DEXNAV);
    EXPECT_GT(ExpectMessageFitsBox(message), 5);
    FlagSet(FLAG_JADE_DEXNAV_OFF);
    JadeRun_BuildSettingMessage(message, JADE_RUN_ROW_DEXNAV);
    EXPECT_EQ(ExpectMessageFitsBox(message), 1);
    FlagClear(FLAG_JADE_DEXNAV_OFF);
}

TEST("Settings screen: DexNav can only be switched off in a Nuzlocke run (G14)")
{
    JadeRunSettings_SetPending(DIFFICULTY_NORMAL, TRUE, FALSE);
    JadeRunSettings_ApplyPending();
    EXPECT(FlagGet(FLAG_JADE_DEXNAV_OFF));

    JadeRunSettings_SetPending(DIFFICULTY_NORMAL, TRUE, TRUE);
    JadeRunSettings_ApplyPending();
    EXPECT(!FlagGet(FLAG_JADE_DEXNAV_OFF));

    JadeRunSettings_SetPending(DIFFICULTY_NORMAL, FALSE, FALSE); // the row shows ON without Nuzlocke
    JadeRunSettings_ApplyPending();
    EXPECT(!FlagGet(FLAG_JADE_DEXNAV_OFF));
    FlagClear(FLAG_JADE_NUZLOCKE);
}

TEST("Difficulty: a weak trainer (G5-n) gets IVs 10 and no EVs on Hard, IVs 31 on Radical")
{
    struct Pokemon mon;

    GenerateFirstMon(&mon, 4, (DIFFICULTY_HARD + 1) | JADE_TIER_BOOST_WEAK);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 6);   // the level boost is the same
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV + i), JADE_WEAK_HARD_IVS);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV + i), 0);
    }
    GenerateFirstMon(&mon, 4, (DIFFICULTY_RADICAL + 1) | JADE_TIER_BOOST_WEAK);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED_IV), MAX_PER_STAT_IVS);
    EXPECT_EQ(JadeTier_AdjustLevel(15, (DIFFICULTY_HARD + 1) | JADE_TIER_BOOST_WEAK), 17);
}

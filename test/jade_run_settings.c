#include "global.h"
#include "caps.h"
#include "difficulty.h"
#include "event_data.h"
#include "jade_difficulty.h"
#include "jade_run_settings.h"
#include "option_menu.h"
#include "string_util.h"
#include "text.h"
#include "test/battle.h"
#include "test/test.h"

// Project Jade, goal 24 (G24-c): the new-game settings in steps, and the five run settings that came with them.

static const struct JadeRunSettings sNormal = {.difficulty = DIFFICULTY_NORMAL};

TEST("New-game steps: every name, value, help line and hint fits (G24-c)")
{
    u32 row, value, step, line;
    u8 text[32];

    *JadeRunSettings_GetChoices() = sNormal;
    for (row = 0; row < JADE_RUN_ROW_COUNT; row++)
    {
        const struct JadeOption *option = JadeRunSettings_GetOption(row);
        u32 label = GetStringWidth(FONT_SMALL, option->label, 0);

        EXPECT_LE(GetStringWidth(FONT_NORMAL, option->label, 0), JADE_OPTION_LABEL_WIDTH);
        for (value = 0; value < option->count; value++)
        {
            JadeOptions_GetValueText(option, value, text);
            EXPECT_LE(GetStringWidth(FONT_NORMAL, text, 0), JADE_OPTION_VALUE_WIDTH);
            EXPECT_LE(label + 4 + GetStringWidth(FONT_SMALL, text, 0), 104); // a column of the summary
            EXPECT_LE(GetStringWidth(FONT_NORMAL, option->help[value][0], 0), JADE_OPTION_HELP_WIDTH);
            EXPECT_LE(GetStringWidth(FONT_NORMAL, option->help[value][1], 0), JADE_OPTION_HELP_WIDTH);
        }
    }
    for (step = 0; step < JADE_RUN_STEP_COUNT; step++)
    {
        EXPECT_LE(GetStringWidth(FONT_NORMAL, JadeRunSettings_GetStepName(step), 0), 140); // up to the progress marks
        EXPECT_LE(GetStringWidth(FONT_SMALL, JadeRunSettings_GetStepHints(step), 0), JADE_OPTION_HELP_WIDTH);
    }
    for (line = 0; line < 4; line++)
        EXPECT_LE(GetStringWidth(FONT_NORMAL, JadeRunSettings_GetReadyHelp(line / 2)[line % 2], 0), JADE_OPTION_HELP_WIDTH);
}

TEST("New-game steps: every setting is asked once, DEXNAV only with NUZLOCKE on (G24-c)")
{
    u8 rows[JADE_RUN_ROW_COUNT];
    u32 nuzlocke, step, i, count, seen;

    for (nuzlocke = 0; nuzlocke < 2; nuzlocke++)
    {
        *JadeRunSettings_GetChoices() = sNormal;
        JadeRunSettings_GetChoices()->nuzlocke = nuzlocke;
        seen = 0;
        for (step = 0; step < JADE_RUN_STEP_READY; step++)
        {
            count = JadeRunSettings_GetStepRows(step, rows);
            EXPECT_GT(count, 0);
            EXPECT_LE(count, 3); // what the screen has room for
            for (i = 0; i < count; i++)
            {
                EXPECT(!(seen & (1 << rows[i])));
                seen |= 1 << rows[i];
            }
        }
        EXPECT_EQ(seen, ((1 << JADE_RUN_ROW_COUNT) - 1) & ~(nuzlocke ? 0 : 1 << JADE_RUN_ROW_DEXNAV));
        EXPECT_EQ(JadeRunSettings_GetStepRows(JADE_RUN_STEP_READY, rows), 0);
    }
}

TEST("New-game steps: HARD and RADICAL force the level cap and no battle items, but keep the player's choice (G24-c)")
{
    struct JadeRunSettings *choices = JadeRunSettings_GetChoices();
    const struct JadeOption *cap = JadeRunSettings_GetOption(JADE_RUN_ROW_LEVEL_CAP);
    const struct JadeOption *items = JadeRunSettings_GetOption(JADE_RUN_ROW_BATTLE_ITEMS);
    u8 rows[JADE_RUN_ROW_COUNT];
    u32 tier, step, i, count, unlocked;

    *choices = sNormal;
    for (tier = DIFFICULTY_EASY; tier <= DIFFICULTY_RADICAL; tier++)
    {
        bool32 strict = (tier == DIFFICULTY_HARD || tier == DIFFICULTY_RADICAL);

        choices->difficulty = tier;
        EXPECT_EQ(JadeOptions_IsLocked(cap), strict);
        EXPECT_EQ(JadeOptions_IsLocked(items), strict);
        EXPECT_EQ(cap->get(), strict);
        EXPECT_EQ(items->get(), strict);
        EXPECT_EQ(JadeOptions_Change(cap, 1), !strict);
        EXPECT_EQ(cap->get(), TRUE);
        choices->levelCap = FALSE;
        for (step = 0; step < JADE_RUN_STEP_READY; step++) // the cursor always has a row to stand on
        {
            count = JadeRunSettings_GetStepRows(step, rows);
            for (i = 0, unlocked = 0; i < count; i++)
                unlocked += !JadeOptions_IsLocked(JadeRunSettings_GetOption(rows[i]));
            EXPECT_GT(unlocked, 0);
        }
    }
    choices->difficulty = DIFFICULTY_NORMAL;
    EXPECT_EQ(cap->get(), FALSE);
    EXPECT_EQ(items->get(), FALSE);
}

TEST("New-game steps: each run setting reaches the save, reads back, and shows on the RUN page (G24-c)")
{
    struct JadeRunSettings current;
    struct JadeRunSettings chosen = {.difficulty = DIFFICULTY_EASY, .nuzlocke = TRUE, .dexNavOff = TRUE};
    u32 which, n, on;

    for (which = 0; which < 5; which++)
    {
        on = 0;
        chosen.levelCap = (which == 0);
        chosen.partyExp = (which == 1);
        chosen.noBattleItems = (which == 2);
        chosen.sleepClause = (which == 3);
        chosen.inverseTypes = (which == 4);
        chosen.textSpeed = which % 4 + 1;  // the SPEED step (G24-m): these two always read back from the save
        chosen.animations = which + 1;
        JadeRunSettings_SetPending(&chosen);
        JadeRunSettings_ApplyPending();
        JadeRunSettings_GetCurrent(&current);
        EXPECT_EQ(current.difficulty, chosen.difficulty);
        EXPECT_EQ(current.nuzlocke, chosen.nuzlocke);
        EXPECT_EQ(current.dexNavOff, chosen.dexNavOff);
        EXPECT_EQ(current.levelCap, chosen.levelCap);
        EXPECT_EQ(current.partyExp, chosen.partyExp);
        EXPECT_EQ(current.noBattleItems, chosen.noBattleItems);
        EXPECT_EQ(current.sleepClause, chosen.sleepClause);
        EXPECT_EQ(current.inverseTypes, chosen.inverseTypes);
        EXPECT_EQ(current.textSpeed, chosen.textSpeed);
        EXPECT_EQ(current.animations, chosen.animations);

        // The RUN page: DIFFICULTY, NUZLOCKE, DEXNAV, then these five in the same order.
        EXPECT_EQ(JadeOptions_GetCount(JADE_OPTIONS_PAGE_RUN), JADE_RUN_RULE_ROWS);
        for (n = 0; n < JADE_RUN_RULE_ROWS; n++)
        {
            const struct JadeOption *option = JadeOptions_Get(JADE_OPTIONS_PAGE_RUN, n);

            EXPECT_EQ(StringCompare(option->label, JadeRunSettings_GetOption(n)->label), 0);
            if (n >= JADE_RUN_ROW_LEVEL_CAP)
            {
                EXPECT_EQ(option->get(), n - JADE_RUN_ROW_LEVEL_CAP == which);
                on += option->get();
            }
        }
        EXPECT_EQ(on, 1);

        JadeRunSettings_SetPending(&sNormal);
        JadeRunSettings_ApplyPending();
        memset(&current, 0, sizeof(current)); // the struct's padding too
        JadeRunSettings_GetCurrent(&current);
        current.textSpeed = current.animations = 0; // untouched speeds stay as they are (the next test)
        EXPECT_EQ(memcmp(&current, &sNormal, sizeof(current)), 0);
    }
}

TEST("LEVEL CAP gives EASY and NORMAL a cap by badge (G24-c)")
{
    u32 i;

    for (i = 0; i < NUM_BADGES; i++)
        FlagClear(FLAG_BADGE01_GET + i);
    FlagClear(FLAG_IS_CHAMPION);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    EXPECT_EQ(GetCurrentLevelCap(), MAX_LEVEL);
    FlagSet(FLAG_JADE_LEVEL_CAP);
    EXPECT_EQ(GetCurrentLevelCap(), 15); // the test build has no gym leaders: the vanilla levels
    FlagSet(FLAG_BADGE01_GET);
    EXPECT_EQ(GetCurrentLevelCap(), 19);
    FlagSet(FLAG_IS_CHAMPION);
    for (i = 0; i < NUM_BADGES; i++)
        FlagSet(FLAG_BADGE01_GET + i);
    EXPECT_EQ(GetCurrentLevelCap(), MAX_LEVEL);
    for (i = 0; i < NUM_BADGES; i++)
        FlagClear(FLAG_BADGE01_GET + i);
    FlagClear(FLAG_IS_CHAMPION);
    FlagClear(FLAG_JADE_LEVEL_CAP);
}

TEST("BATTLE ITEMS OFF closes the bag in trainer battles only (G24-c)")
{
    u32 savedFlags = gBattleTypeFlags;

    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    FlagSet(FLAG_JADE_NO_BATTLE_ITEMS);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT(!IsAllowedToUseBag());
    gBattleTypeFlags = 0;
    EXPECT(IsAllowedToUseBag());
    FlagClear(FLAG_JADE_NO_BATTLE_ITEMS);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    EXPECT(IsAllowedToUseBag());
    gBattleTypeFlags = savedFlags;
}

WILD_BATTLE_TEST("PARTY EXP. gives Exp. Points to POKéMON that didn't battle (G24-c)")
{
    bool32 on = FALSE;

    PARAMETRIZE { on = FALSE; }
    PARAMETRIZE { on = TRUE; }

    GIVEN {
        if (on)
            FLAG_SET(FLAG_JADE_PARTY_EXP);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { Level(40); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("The wild Caterpie fainted!");
        if (on)
            MESSAGE("The rest of your team gained Exp. Points!");
        else
            NOT MESSAGE("The rest of your team gained Exp. Points!");
    } THEN {
        u32 start = gExperienceTables[gSpeciesInfo[SPECIES_WYNAUT].growthRate][40];

        if (on)
            EXPECT_GT(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), start);
        else
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP), start);
    }
}

WILD_BATTLE_TEST("PARTY EXP. and a held Exp. Share don't stack (G24-e)", s32 battler, s32 benched)
{
    bool32 partyExp = FALSE;
    enum Item item = ITEM_NONE;

    PARAMETRIZE { partyExp = FALSE; item = ITEM_EXP_SHARE; }
    PARAMETRIZE { partyExp = TRUE;  item = ITEM_NONE; }
    PARAMETRIZE { partyExp = TRUE;  item = ITEM_EXP_SHARE; }

    GIVEN {
        if (partyExp)
            FLAG_SET(FLAG_JADE_PARTY_EXP);
        PLAYER(SPECIES_WOBBUFFET) { Level(40); }
        PLAYER(SPECIES_WYNAUT) { Level(40); Item(item); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("The wild Caterpie fainted!");
    } THEN {
        results[i].battler = GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_EXP) - gExperienceTables[gSpeciesInfo[SPECIES_WOBBUFFET].growthRate][40];
        results[i].benched = GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_EXP) - gExperienceTables[gSpeciesInfo[SPECIES_WYNAUT].growthRate][40];
    } FINALLY {
        EXPECT_GT(results[0].benched, 0);
        EXPECT_EQ(results[1].benched, results[0].benched);
        EXPECT_EQ(results[2].benched, results[0].benched);
        EXPECT_EQ(results[1].battler, results[0].battler);
        EXPECT_EQ(results[2].battler, results[0].battler);
    }
}

SINGLE_BATTLE_TEST("INVERSE TYPES turns the type chart around in every battle (G24-c)", s16 damage)
{
    bool32 inverse = FALSE;

    PARAMETRIZE { inverse = FALSE; }
    PARAMETRIZE { inverse = TRUE; }

    GIVEN {
        ASSUME(GetMoveType(MOVE_EMBER) == TYPE_FIRE);
        ASSUME(GetSpeciesType(SPECIES_SQUIRTLE, 0) == TYPE_WATER);
        if (inverse)
            FLAG_SET(FLAG_JADE_INVERSE_RUN);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SQUIRTLE);
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(4.0), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("INVERSE TYPES lets Ground moves hit Flying types (G24-c)")
{
    GIVEN {
        ASSUME(GetMoveType(MOVE_MUD_SHOT) == TYPE_GROUND);
        FLAG_SET(FLAG_JADE_INVERSE_RUN);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PIDGEY);
    } WHEN {
        TURN { MOVE(player, MOVE_MUD_SHOT); }
    } SCENE {
        HP_BAR(opponent);
    }
}

TEST("New-game steps: the SPEED step sets TEXT SPEED and ANIMATIONS, and leaves them as they were when untouched (G24-m)")
{
    struct JadeRunSettings *choices = JadeRunSettings_GetChoices();
    const struct JadeOption *text = JadeRunSettings_GetOption(JADE_RUN_ROW_TEXT_SPEED);
    const struct JadeOption *anim = JadeRunSettings_GetOption(JADE_RUN_ROW_ANIMATIONS);

    *choices = sNormal;
    EXPECT_EQ(text->get(), OPTIONS_TEXT_SPEED_MID); // the new game's own defaults
    EXPECT_EQ(anim->get(), OPTIONS_ANIM_SPEED_X1);
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_SLOW;
    gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X2;
    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
    JadeRunSettings_SetPending(choices);
    JadeRunSettings_ApplyPending();
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsTextSpeed, (u32)OPTIONS_TEXT_SPEED_SLOW);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsAnimSpeed, (u32)OPTIONS_ANIM_SPEED_X2);

    text->set(OPTIONS_TEXT_SPEED_INSTANT);
    anim->set(OPTIONS_ANIM_SPEED_X8);
    JadeRunSettings_SetPending(choices);
    JadeRunSettings_ApplyPending();
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsTextSpeed, (u32)OPTIONS_TEXT_SPEED_INSTANT);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsAnimSpeed, (u32)OPTIONS_ANIM_SPEED_X8);
    EXPECT(!gSaveBlock2Ptr->optionsBattleSceneOff);

    anim->set(BATTLE_SCENE_CHOICE_OFF); // OFF keeps the last speed for when it's turned back on
    JadeRunSettings_SetPending(choices);
    JadeRunSettings_ApplyPending();
    EXPECT(gSaveBlock2Ptr->optionsBattleSceneOff);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsAnimSpeed, (u32)OPTIONS_ANIM_SPEED_X8);
    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
}

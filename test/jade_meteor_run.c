#include "global.h"
#include "test/test.h"
#include "jade_meteor_run.h"

// Project Jade (G10-k, Theta chapter T5b): the meteor run's rules apart from its screen (src/jade_meteor_run.c,
// THETA_CHAPTER.md §8b): it lasts about a minute, hits cost HP by size, meteors carry Nuggets, the HP lost carries
// over to Theta-Deoxys on Radical only, and its fixed wave table is sane.

#include "constants/difficulty.h"

#define FRAMES_PER_SECOND 60

static u32 FramesToFinish(bool32 rushing)
{
    struct JadeMeteorRunProgress p = {0};
    u32 frames = 0;

    while (frames < 60 * 60 * FRAMES_PER_SECOND)
    {
        frames++;
        if (JadeMeteorRun_Advance(&p, rushing))
            return frames;
    }
    return frames;
}

TEST("Meteor run: it lasts about two minutes, and Dragon Rush flies twice as far (T5b)")
{
    u32 clean = FramesToFinish(FALSE);

    EXPECT_GE(clean, 110 * FRAMES_PER_SECOND);          // 120 s (was 70; user, 2026-12-26)
    EXPECT_LE(clean, 130 * FRAMES_PER_SECOND);
    EXPECT_LT(FramesToFinish(TRUE), clean);
}

TEST("Meteor run: small, medium and big meteors cost 10, 20 and 30 HP, out of 200, 150 or 130 by difficulty (T5b)")
{
    EXPECT_EQ(JadeMeteorRun_Damage(16), 10);
    EXPECT_EQ(JadeMeteorRun_Damage(32), 20);
    EXPECT_EQ(JadeMeteorRun_Damage(64), 30);
    EXPECT_EQ(JadeMeteorRun_MaxHp(DIFFICULTY_NORMAL), 200);
    EXPECT_EQ(JadeMeteorRun_MaxHp(DIFFICULTY_EASY), 200);
    EXPECT_EQ(JadeMeteorRun_MaxHp(DIFFICULTY_HARD), 150);
    EXPECT_EQ(JadeMeteorRun_MaxHp(DIFFICULTY_RADICAL), 130);
}

TEST("Meteor run: 30% of medium meteors hold a Nugget, 10% of big a Big Nugget, 5% of all are gold (T5b)")
{
    u32 roll, size, counts[3][4] = {0};

    for (size = 0; size < 3; size++)
    {
        for (roll = 0; roll < 100; roll++)
            counts[size][JadeMeteorRun_RollLoot(16 << size, roll)]++;
    }
    // 16
    EXPECT_EQ(counts[0][METEOR_LOOT_GOLD], 5);
    EXPECT_EQ(counts[0][METEOR_LOOT_NUGGET], 0);
    EXPECT_EQ(counts[0][METEOR_LOOT_BIG_NUGGET], 0);
    // 32
    EXPECT_EQ(counts[1][METEOR_LOOT_GOLD], 5);
    EXPECT_EQ(counts[1][METEOR_LOOT_NUGGET], 30);
    EXPECT_EQ(counts[1][METEOR_LOOT_BIG_NUGGET], 0);
    // 64
    EXPECT_EQ(counts[2][METEOR_LOOT_GOLD], 5);
    EXPECT_EQ(counts[2][METEOR_LOOT_NUGGET], 0);
    EXPECT_EQ(counts[2][METEOR_LOOT_BIG_NUGGET], 10);
    EXPECT_EQ(METEOR_GOLD_BIG_NUGGETS, 10);
}

TEST("Meteor run: the HP lost carries over to Theta-Deoxys's battle on Radical only (T5b)")
{
    EXPECT_EQ(JadeMeteorRun_CarryOverHp(200, 200, 30, DIFFICULTY_RADICAL), 140);
    EXPECT_EQ(JadeMeteorRun_CarryOverHp(200, 200, 30, DIFFICULTY_NORMAL), 200);
    EXPECT_EQ(JadeMeteorRun_CarryOverHp(200, 200, 30, DIFFICULTY_HARD), 200);
    EXPECT_EQ(JadeMeteorRun_CarryOverHp(200, 200, 30, DIFFICULTY_EASY), 200);
    EXPECT_EQ(JadeMeteorRun_CarryOverHp(200, 200, 0, DIFFICULTY_RADICAL), 200);
    EXPECT_EQ(JadeMeteorRun_CarryOverHp(50, 50, 100, DIFFICULTY_RADICAL), 1);     // never faints from it
    EXPECT_EQ(JadeMeteorRun_CarryOverHp(100, 200, 30, DIFFICULTY_RADICAL), 100);  // already lower: no more
}

TEST("Meteor run: the wave table is in order, on screen, and never crowds the rock pool (T5b)")
{
    u32 i, j, n = JadeMeteorRun_NumWaves();

    EXPECT_GE(n, 40);
    for (i = 0; i < n; i++)
    {
        const struct MeteorRunWave *w = JadeMeteorRun_GetWave(i);
        u32 near = 0;
        EXPECT(w->size == 16 || w->size == 32 || w->size == 64);
        EXPECT_GE(w->x, 0);
        EXPECT_LE(w->x, DISPLAY_WIDTH);
        EXPECT_GT(JadeMeteorRun_RockRadius(w->size, w->frame), 0);
        if (i > 0)
            EXPECT_GE(w->at, JadeMeteorRun_GetWave(i - 1)->at);
        // rocks fall at least 1.25 px a frame, so one is gone 200 frames after it appears: at most 12 at a time
        for (j = i; j < n && JadeMeteorRun_GetWave(j)->at < w->at + 200; j++)
            near++;
        EXPECT_LE(near, 12);
    }
    EXPECT_LT(JadeMeteorRun_GetWave(n - 1)->at, JadeMeteorRun_Goal());
}

#include "global.h"
#include "contest.h"
#include "contest_effect.h"
#include "move.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "test/test.h"

// Project Jade: Lisia and Ali as a Master Rank Beauty contest opponent (src/data/contest_opponents.h).

extern const struct ContestPokemon gContestOpponents[];
extern const u32 gContestOpponentsCount;

static const struct ContestPokemon *FindLisia(u32 *count)
{
    static const u8 sLisia[] = _("LISIA");
    const struct ContestPokemon *found = NULL;
    u32 i;

    *count = 0;
    for (i = 0; i < gContestOpponentsCount; i++)
    {
        if (StringCompare(gContestOpponents[i].trainerName, sLisia) == 0)
        {
            found = &gContestOpponents[i];
            (*count)++;
        }
    }
    return found;
}

static bool32 AltariaLearnsByLevel(enum Move move)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_ALTARIA);
    u32 i;

    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move)
            return TRUE;
    }
    return FALSE;
}

TEST("Contest: Lisia enters Master Rank Beauty contests only, with her own sprite")
{
    u32 count;
    const struct ContestPokemon *lisia = FindLisia(&count);

    EXPECT_EQ(count, 1);
    EXPECT(lisia != NULL);
    EXPECT_EQ(lisia->species, SPECIES_ALTARIA);
    EXPECT(lisia->whichRank == CONTEST_RANK_MASTER);
    EXPECT(lisia->aiPool_Beauty);
    EXPECT(!lisia->aiPool_Cool);
    EXPECT(!lisia->aiPool_Cute);
    EXPECT(!lisia->aiPool_Smart);
    EXPECT(!lisia->aiPool_Tough);
    // trainerGfxId was a u8; OBJ_EVENT_GFX_LISIA is past 255 and would have been cut down to another sprite.
    EXPECT_GT(OBJ_EVENT_GFX_LISIA, 255);
    EXPECT_EQ(lisia->trainerGfxId, OBJ_EVENT_GFX_LISIA);
}

TEST("Contest: Lisia's Altaria only uses Beauty moves that Altaria can learn")
{
    u32 count, i;
    const struct ContestPokemon *lisia = FindLisia(&count);

    ASSUME(lisia != NULL);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = lisia->moves[i];
        EXPECT_NE(move, MOVE_NONE);
        EXPECT_EQ(GetMoveContestCategory(move), CONTEST_CATEGORY_BEAUTY);
        EXPECT(CanLearnTeachableMove(SPECIES_ALTARIA, move) || AltariaLearnsByLevel(move));
    }
}

TEST("Contest: Sunny Day sets up Lisia's Flamethrower combo")
{
    u32 count;
    const struct ContestPokemon *lisia = FindLisia(&count);

    ASSUME(lisia != NULL);
    EXPECT(AreMovesContestCombo(MOVE_SUNNY_DAY, MOVE_FLAMETHROWER));
}

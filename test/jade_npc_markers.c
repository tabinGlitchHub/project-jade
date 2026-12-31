#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "jade_npc_markers.h"
#include "jade_quests.h"
#include "constants/flags.h"
#include "constants/jade_quests.h"
#include "constants/maps.h"

// Project Jade (user 2026-12-31): the bubbles over quest and gift givers (src/jade_npc_markers.c, the people from
// src/data/jade_npc_markers.h). Route 104's local id 32 is the Bullet Seed boy, Route 101's 7 the hiding boy.

TEST("NPC bubbles: a gift giver shows the ball bubble until the gift's flag is set")
{
    FlagClear(FLAG_RECEIVED_TM_BULLET_SEED);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_ROUTE104, 32), JADE_MARKER_GIFT);
    FlagSet(FLAG_RECEIVED_TM_BULLET_SEED);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_ROUTE104, 32), JADE_MARKER_NONE);
}

TEST("NPC bubbles: a quest giver shows the quest bubble while the quest is not taken")
{
    EXPECT_EQ(JadeQuests_GetStatus(QUEST_STILL_HIDING), JQS_NONE);
    EXPECT(JadeQuests_IsOffered(QUEST_STILL_HIDING));
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_ROUTE101, 7), JADE_MARKER_QUEST);
}

TEST("NPC bubbles: people with nothing to give show none")
{
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_ROUTE101, 200), JADE_MARKER_NONE);
}

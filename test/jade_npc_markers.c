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
    // his script offers it only once the player has a Pokémon (G19-v: the bubble follows the script's path)
    FlagClear(FLAG_SYS_POKEMON_GET);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_ROUTE101, 7), JADE_MARKER_NONE);
    FlagSet(FLAG_SYS_POKEMON_GET);
    EXPECT(JadeQuests_IsOffered(QUEST_STILL_HIDING));
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_ROUTE101, 7), JADE_MARKER_QUEST);
}

TEST("NPC bubbles: people with nothing to give show none")
{
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_ROUTE101, 200), JADE_MARKER_NONE);
}

// User 2027-01-01: a gift shows its bubble only when the person's script would give it now. Mr. Stone (local id 1)
// gives the Exp. Share only after Steven's letter, and the Upgrade after the Exp. Share.
TEST("NPC bubbles: Mr. Stone shows the gift bubble only once his gift can be given")
{
    FlagClear(FLAG_DELIVERED_STEVEN_LETTER);
    FlagClear(FLAG_RECEIVED_EXP_SHARE);
    FlagClear(FLAG_JADE_GIFT_UPGRADE);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_RUSTBORO_CITY_DEVON_CORP_3F, 1), JADE_MARKER_NONE);
    FlagSet(FLAG_DELIVERED_STEVEN_LETTER);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_RUSTBORO_CITY_DEVON_CORP_3F, 1), JADE_MARKER_GIFT);
    FlagSet(FLAG_RECEIVED_EXP_SHARE);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_RUSTBORO_CITY_DEVON_CORP_3F, 1), JADE_MARKER_GIFT); // the Upgrade
    FlagSet(FLAG_JADE_GIFT_UPGRADE);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_RUSTBORO_CITY_DEVON_CORP_3F, 1), JADE_MARKER_NONE);
}

TEST("NPC bubbles: the engineer's quest bubble waits for the first badge")
{
    FlagClear(FLAG_BADGE01_GET);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_RUSTBORO_CITY_HOUSE4, 1), JADE_MARKER_NONE);
    FlagSet(FLAG_BADGE01_GET);
    EXPECT_EQ(JadeNpcMarkers_GetKind(MAP_RUSTBORO_CITY_HOUSE4, 1), JADE_MARKER_QUEST);
}

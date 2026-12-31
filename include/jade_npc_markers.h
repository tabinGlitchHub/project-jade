#ifndef GUARD_JADE_NPC_MARKERS_H
#define GUARD_JADE_NPC_MARKERS_H

// Project Jade (user 2026-12-31, flow 85): a floating speech bubble over people who have something for the player:
// yellow with "!" while they would give a quest, yellow with a Poké Ball while they have a gift left. Called every
// overworld frame (DoCB1_Overworld).

enum JadeNpcMarkerKind
{
    JADE_MARKER_NONE,
    JADE_MARKER_QUEST,
    JADE_MARKER_GIFT,
};

void JadeNpcMarkers_Update(void);
enum JadeNpcMarkerKind JadeNpcMarkers_GetKind(u16 map, u8 localId); // what the person would show now

#endif // GUARD_JADE_NPC_MARKERS_H

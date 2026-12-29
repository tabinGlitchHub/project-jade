#ifndef GUARD_JADE_GIVERS_H
#define GUARD_JADE_GIVERS_H

// Project Jade (G25-d, G25-e; flow 85): the quest givers' quests (jade/docs/design/QUEST_DRAFTS.md §6):
// Still hiding, The pond sketchbook, The ball that wouldn't close, Letters in bottles, The wave that went back.
// Scripts in data/scripts/jade_givers.inc.

extern u8 gJadeGiversWalk[];

// A step that starts a scene: the hiding boy's seeker on Route 101, the Wailord seen from Route 118's islet at night.
const u8 *JadeGivers_GetStepScript(void); // from JadeRogueReports_GetStepScript

// specialvar: TRUE if a Pokémon of today's page's family is in the party. STR_VAR_1 = that species, STR_VAR_2 = the
// page number (1-12), from QUEST_POND_SKETCHBOOK's stage.
void JadeGivers_SketchCheck(void);
// special: VAR_0x8004 an object's local id, VAR_0x8005/6 a tile. gJadeGiversWalk becomes a walk there, row then
// column or column then row, whichever doesn't cross the player (else one row aside first).
void JadeGivers_BuildWalk(void);

#endif // GUARD_JADE_GIVERS_H

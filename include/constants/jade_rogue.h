#ifndef GUARD_CONSTANTS_JADE_ROGUE_H
#define GUARD_CONSTANTS_JADE_ROGUE_H

// Project Jade, goal 10 (G10-a): the rogue Zorua story. VAR_JADE_ROGUE_ZORUA holds the stage.
#define JADE_ROGUE_NONE       0 // not met yet
#define JADE_ROGUE_STOLEN     1 // a "Mew" took the TM case on Route 102 (the TM pocket is hidden)
#define JADE_ROGUE_PETALBURG  2 // it was seen again in Petalburg, after Scott left
#define JADE_ROGUE_WOODS      3 // it ran off inside Petalburg Woods; it waits at 38,35
#define JADE_ROGUE_RETURNED   4 // it was Zorua: after the chase battle it fled and left the TM case
// Meeting 2 (G10-d): Granite Cave.
#define JADE_ROGUE_SPOON      5 // it dropped a Twisted Spoon at Granite Cave's entrance; the spoon's Kadabra waits on B1F
#define JADE_ROGUE_KADABRA    6 // the Kadabra was beaten or caught; Zorua giggled and ran off
// Meeting 3 (G10-e): Slateport's pier, once the Devon Parts are delivered.
#define JADE_ROGUE_NET        7 // the player beat the Aqua grunt's Tentacool that had Zorua wrapped up; Zorua ran off
// Meeting 4 (G10-f): Meteor Falls, after the Magma/Aqua scene.
#define JADE_ROGUE_VISION     8 // only during the scene: the vision at Sky Pillar and the warp back to Meteor Falls
#define JADE_ROGUE_STAR       9 // the player talked to the second Prof. Cozmo, saw the vision; Zorua left a Star Piece
// Meeting 5 (G10-g): the Weather Institute's 2F while Team Aqua holds it. Plays from NET or STAR (meeting 4 is optional).
#define JADE_ROGUE_SHELLY    10 // a fake Shelly sent the two grunts by the stairs to Mt. Pyre; it was Zorua

#endif // GUARD_CONSTANTS_JADE_ROGUE_H

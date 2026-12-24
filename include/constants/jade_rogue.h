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
// Meeting 6 (G10-h): the Magma Hideout 4F, Tabitha's fair double battle with Zorua in the party for it.
#define JADE_ROGUE_FAIR      11 // Tabitha was beaten side by side with Zorua; "???" (Zinnia) dropped her disguise
// Meeting 7 (G10-i): Sky Pillar's summit. The real Rayquaza, hurt by the invader, can't wake; Zorua flies to
// Sootopolis in its shape, with its power. The real one sleeps on: no battle until the Theta-Deoxys story.
#define JADE_ROGUE_STANDIN   12 // Zorua went to Sootopolis as Rayquaza; the real Rayquaza sleeps on the summit
// Meeting 8 (G10-j): Sootopolis, as soon as vanilla's Rayquaza scene ends (the player back at the Pokémon Center's
// door). Zorua drops out of the sky, its glow hardens into the Condensed Will, and it goes into its own Moon Ball.
#define JADE_ROGUE_WAITING   13 // only if the party and every box were full: Zorua waits by the Pokémon Center; talk to it
#define JADE_ROGUE_JOINED    14 // Zorua is the player's (Lv40, the Condensed Will); later quests use it from the party

// special JadeRogue_ObjectEmote's emotions (VAR_0x8005): the followers' emote sheet, enum FollowerEmotion in
// include/follower_helper.h (checked in src/jade_rogue.c).
#define JADE_EMOTE_PENSIVE    5 // "..."
#define JADE_EMOTE_LOVE       6 // a heart
#define JADE_EMOTE_MUSIC      9 // a music note

#endif // GUARD_CONSTANTS_JADE_ROGUE_H

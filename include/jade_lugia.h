#ifndef GUARD_JADE_LUGIA_H
#define GUARD_JADE_LUGIA_H

// Project Jade (G19-s, QUEST_DRAFTS 7d): The Guardian of the Seas. When the three soaring birds are done (caught, or
// defeated in a Nuzlocke run: JadeSoar_IsBirdDone), something answers from the deep. The first dive on Route 126 after
// that: a huge dark shape glides over the diver towards a dead-end trench in the seaweed north of Sootopolis
// (FLAG_JADE_LUGIA_SHADOW_SEEN). Lugia then rests in that trench until caught; a defeat brings it back after 500 steps,
// never in a Nuzlocke run (JADE_LEGEND_LUGIA, FLAG_JADE_DEFEATED_LUGIA). data/maps/Underwater_Route126.

#define JADE_LUGIA_LEVEL 70
#define JADE_LUGIA_TRENCH_X 41  // Lugia rests here, at the trench's dead end
#define JADE_LUGIA_TRENCH_Y 18

enum {
    JADE_LUGIA_ASLEEP,   // the birds aren't all done yet
    JADE_LUGIA_SHADOW,   // the next dive on Route 126 shows its shadow
    JADE_LUGIA_IN_TRENCH,
    JADE_LUGIA_GONE,     // caught, or defeated and not back yet
};

bool32 JadeLugia_HasAwoken(void);  // all three birds done
u32 JadeLugia_GetState(void);      // JADE_LUGIA_*; also a special (VAR_RESULT)
void JadeLugia_ShadowPass(void);   // special, follow with waitstate: the shadow glides over the player to the trench

#endif // GUARD_JADE_LUGIA_H

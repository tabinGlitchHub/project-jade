#ifndef GUARD_JADE_ABSOL_STORM_H
#define GUARD_JADE_ABSOL_STORM_H

// Project Jade (G19-e): The Bad Omen's lightning strike. See src/jade_absol_storm.c.
void JadeAbsolStorm_Strike(void);      // special: a bolt on tile (VAR_0x8004, VAR_0x8005), then waitstate; leaves a scorch
void JadeAbsolStorm_ClearScorch(void); // special: takes the scorch away
bool8 JadeAbsolStorm_CoupleOutside(void); // specialvar: the treehouse couple wait on Fortree's walkway
bool8 JadeAbsolStorm_CoupleAway(void);    // specialvar: their FortreeCity_House5 objects are hidden
bool8 JadeAbsolStorm_IsStormHere(void);   // specialvar: on Route 120 while the storm rages (stages 1-2)
const u8 *JadeAbsolStorm_GetStepScript(void); // the Route 120 scenes by the player's position, or NULL

#endif // GUARD_JADE_ABSOL_STORM_H

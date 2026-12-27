#ifndef GUARD_JADE_SURF_H
#define GUARD_JADE_SURF_H

// Project Jade, goal 16 (G18-a): Surf mounts.
//
// The blue blob is replaced by the Pokémon that used Surf, half submerged, with the player on its back (behind its head when it
// faces down) and a ring of foam at the waterline. The sprites come from jade/tools/surf_mounts.py (src/data/jade_surf_mounts.h).
// It rides on the blob's own logic (field_effect_helpers.c): the mount is a surf blob sprite with other pictures, and
// UpdateSurfBlobFieldEffect calls JadeSurf_UpdateMount for it. A Pokémon with no mount sprite, and the underwater maps,
// keep the old blob.

#include "sprite.h"

struct ObjectEvent;

struct JadeSurfMount
{
    u16 species;
    u8 size;            // frame size in pixels: 32 or 64
    u8 frames;          // 3: down, up, left (right is the left frame flipped); 4: right has its own frame
    u8 foamW[4];        // the foam's width in pixels, per direction (the body's width at the waterline, 2 px more on each side)
    s8 riderDy[4];      // how far the player's sprite moves from its usual place, per direction: down, up, left, right
    s8 riderDx[4];      // sideways, to the right on screen (the mount moves the other way so the rider's own sprite is left alone)
    u8 waterline[4];    // row of the frame where the water cuts the Pokémon
    s8 foamDx[4];       // where the foam's centre is, from the frame's centre (right of it on screen; the right view as shown)
    u8 foamIdx[2];      // palette indices the foam draws in: foam white, foam light blue
    u8 foamOver;        // bit 0 / 1: that index is unused by the frames, so the foam colour is written there (else: borrowed colour)
    const u32 *gfx;     // the frames one after the other, in 8x8-tile blocks: two pictures per direction, the foam's two phases (it is part of the picture)
};

// The Pokémon that used Surf is remembered in VAR_JADE_SURF_MON (species, bit 15 = shiny) so the mount comes back after a save
// or a map change.
void JadeSurf_RememberMount(u32 partySlot);
const struct JadeSurfMount *JadeSurf_Find(enum Species species);
const struct JadeSurfMount *JadeSurf_GetCurrent(enum Species *species, bool32 *shiny);

// Called by FldEff_SurfBlob: the mount sprite (and its foam), or MAX_SPRITES to use the old blob.
u32 JadeSurf_CreateMount(s16 x, s16 y);
bool32 JadeSurf_IsMountSprite(struct Sprite *sprite);
// Called by UpdateSurfBlobFieldEffect after the blob's own update, for a mount sprite.
// hasPlayerOffset: fishing froze the player's offset (SetSurfBlob_PlayerOffset), which already holds the rider's seat.
void JadeSurf_UpdateMount(struct Sprite *mount, struct Sprite *playerSprite, u8 bobState, bool32 hasPlayerOffset);

// For the tests: the table's size and its entries.
u32 JadeSurf_GetMountCount(void);
const struct JadeSurfMount *JadeSurf_GetMountAt(u32 index);

extern const struct OamData gOamData_AffineOff_ObjNormal_32x8;

void UpdateSurfBlobFieldEffect(struct Sprite *sprite);

#endif // GUARD_JADE_SURF_H

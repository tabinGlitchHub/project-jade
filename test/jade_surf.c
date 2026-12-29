#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "field_weather.h"
#include "jade_surf.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_object_movement.h"
#include "pokemon.h"

// Project Jade, goal 16 (G18-a): the Surf mounts (src/jade_surf.c, flows/90-surf-mounts.md).

static bool32 CanBeAMount(enum Species species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];

    // The test build switches every species on, but this game has Gen 1-3 (and their regional forms) and a few later relatives
    // (Mantyke...), so only National Dex 1-386 is checked here; jade/tools/surf_mounts.py makes the table from the real pool.
    // A battle form can't be in the party outside a battle.
    // The other forms (Pikachu's costumes, Unown's letters...) are not in the pool either: the base species and the regional forms.
    if ((species > SPECIES_CHIMECHO && !info->isAlolanForm && !info->isGalarianForm && !info->isHisuianForm && !info->isPaldeanForm)
     || info->natDexNum > 386 || info->overworldPalette == NULL || info->isMegaEvolution || info->isPrimalReversion || info->isUltraBurst
     || info->isGigantamax || info->isTeraForm || info->isTotem)
        return FALSE;
    return CanLearnTeachableMove(species, MOVE_SURF);
}

TEST("Surf mounts: every Pokémon that can learn Surf has a mount sprite (G18-a)")
{
    enum Species species = SPECIES_NONE;

    for (u32 i = SPECIES_NONE + 1; i < NUM_SPECIES; i++)
    {
        if (CanBeAMount(i))
            PARAMETRIZE_LABEL("%S", GetSpeciesName(i)) { species = i; }
    }
    EXPECT(JadeSurf_Find(species) != NULL);
}

TEST("Surf mounts: the later relatives that are in this game have one too (G18-a)")
{
    EXPECT(JadeSurf_Find(SPECIES_MANTYKE) != NULL);
    EXPECT(JadeSurf_Find(SPECIES_LICKILICKY) != NULL);
    EXPECT(JadeSurf_Find(SPECIES_PIPLUP) == NULL);   // Gen 4, not in this game
}

TEST("Surf mounts: the Pokémon that used Surf is remembered with its shininess (G18-a)")
{
    enum Species species;
    bool32 shiny;

    VarSet(VAR_JADE_SURF_MON, SPECIES_LAPRAS);
    EXPECT(JadeSurf_GetCurrent(&species, &shiny) != NULL);
    EXPECT_EQ(species, SPECIES_LAPRAS);
    EXPECT(!shiny);

    VarSet(VAR_JADE_SURF_MON, SPECIES_LAPRAS | 0x8000);
    EXPECT(JadeSurf_GetCurrent(&species, &shiny) != NULL);
    EXPECT_EQ(species, SPECIES_LAPRAS);
    EXPECT(shiny);

    // nobody yet, or a Pokémon with no mount sprite: the old blob
    VarSet(VAR_JADE_SURF_MON, 0);
    EXPECT(JadeSurf_GetCurrent(&species, &shiny) == NULL);
    VarSet(VAR_JADE_SURF_MON, SPECIES_AERODACTYL);
    EXPECT(JadeSurf_GetCurrent(&species, &shiny) == NULL);
    VarSet(VAR_JADE_SURF_MON, 0);
}

TEST("Surf mounts: remembering takes the species of the Pokémon in that party slot (G18-a)")
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WAILMER, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_LAPRAS, 20, 32, OTID_STRUCT_RANDOM_NO_SHINY);

    JadeSurf_RememberMount(1);
    EXPECT_EQ(VarGet(VAR_JADE_SURF_MON) & 0x7FFF, SPECIES_LAPRAS);
    JadeSurf_RememberMount(0);
    EXPECT_EQ(VarGet(VAR_JADE_SURF_MON) & 0x7FFF, SPECIES_WAILMER);
    VarSet(VAR_JADE_SURF_MON, 0);
}

TEST("Surf mounts: the table is well formed (G18-a)")
{
    u32 count = JadeSurf_GetMountCount();

    EXPECT_GT(count, 100);
    for (u32 i = 0; i < count; i++)
    {
        const struct JadeSurfMount *m = JadeSurf_GetMountAt(i);

        EXPECT(m->size == 32 || m->size == 64);
        EXPECT(m->frames == 3 || m->frames == 4);
        EXPECT_GT(m->foamW[0], 0);
        EXPECT_LE(m->foamW[2], m->size + 4);
        EXPECT(m->gfx != NULL);
        for (u32 d = 0; d < 4; d++)
        {
            EXPECT_LT(m->waterline[d], m->size);
            EXPECT_GE(m->riderDy[d], -30);
            EXPECT_LE(m->riderDy[d], 25);   // the big (64x64) Pokémon sit lower: Wailord +21
        }
        for (u32 j = i + 1; j < count; j++)
            EXPECT(m->species != JadeSurf_GetMountAt(j)->species);
    }
}

u32 FldEff_SurfBlob(void);

TEST("Surf mounts: fishing while surfing keeps the rider where it sits (G18-a)")
{
    static const u16 sPalette[16] = {0};
    struct Sprite *player, *mount;
    u32 playerId, mountId;
    s32 seat, frozen;

    ResetSpriteData();
    FreeAllSpritePalettes();
    // The mount takes its palette once the weather has its own (src/jade_surf.c, TryLoadPalettes).
    LoadSpritePalette(&(struct SpritePalette){ .data = sPalette, .tag = PALTAG_WEATHER });
    VarSet(VAR_JADE_SURF_MON, SPECIES_LAPRAS);
    playerId = CreateSprite(&gDummySpriteTemplate, 100, 100, 0);
    gPlayerAvatar.objectEventId = 0;
    gObjectEvents[0].spriteId = playerId;
    gObjectEvents[0].movementDirection = DIR_SOUTH;
    gObjectEvents[0].currentCoords.x = 10;
    gObjectEvents[0].currentCoords.y = 10;
    gFieldEffectArguments[0] = 10;
    gFieldEffectArguments[1] = 10;
    gFieldEffectArguments[2] = 0;
    mountId = FldEff_SurfBlob();
    ASSUME(mountId != MAX_SPRITES);
    EXPECT(JadeSurf_IsMountSprite(&gSprites[mountId]));
    ASSUME(IndexOfSpritePaletteTag(PALTAG_WEATHER) != 0xFF);
    SetSurfBlob_BobState(mountId, BOB_PLAYER_AND_MON);
    player = &gSprites[playerId];
    mount = &gSprites[mountId];
    seat = JadeSurf_Find(SPECIES_LAPRAS)->riderDy[0];

    // Surfing: the rider bobs with the Pokémon, at its seat.
    for (u32 i = 0; i < 40; i++)
    {
        mount->callback(mount);
        EXPECT_EQ(player->y2, mount->y2 + seat);
    }
    // Casting the rod (fishing.c) freezes the player's offset where it is; the seat is already in it.
    frozen = player->y2;
    SetSurfBlob_PlayerOffset(mountId, TRUE, frozen);
    for (u32 i = 0; i < 40; i++)
    {
        mount->callback(mount);
        EXPECT_EQ(player->y2, frozen + mount->y2);
    }
    // Reeling in: back to the seat.
    SetSurfBlob_PlayerOffset(mountId, FALSE, 0);
    for (u32 i = 0; i < 40; i++)
    {
        mount->callback(mount);
        EXPECT_EQ(player->y2, mount->y2 + seat);
    }
    EXPECT(!mount->invisible);
    DestroySprite(mount);
    DestroySprite(player);
    // Landing destroys the mount: its watcher gives the palette slot back and ends.
    RunTasks();
    EXPECT_EQ(IndexOfSpritePaletteTag(0xD7A1), 0xFF);
}

TEST("Surf speed: 1x at Speed 80, 0.8x at 40 or less, 2x at 280 or more (G18-d)")
{
    EXPECT_EQ(JadeSurf_FramesPerTile(1), 10);
    EXPECT_EQ(JadeSurf_FramesPerTile(40), 10);
    EXPECT_EQ(JadeSurf_FramesPerTile(80), 8);    // the vanilla surf speed
    EXPECT_EQ(JadeSurf_FramesPerTile(180), 5);   // 1.5x: 5.33 frames
    EXPECT_EQ(JadeSurf_FramesPerTile(280), 4);
    EXPECT_EQ(JadeSurf_FramesPerTile(999), 4);
    // faster Pokémon never swim slower
    for (u32 speed = 1; speed < 400; speed++)
        EXPECT_LE(JadeSurf_FramesPerTile(speed + 1), JadeSurf_FramesPerTile(speed));
}

TEST("Surf speed: every step moves exactly one tile (G18-d)")
{
    for (u32 frames = 4; frames <= 10; frames++)
    {
        u32 total = 0;
        for (u32 i = 0; i < frames; i++)
        {
            EXPECT_GE(JadeSurf_StepPixels(frames, i), 1);
            total += JadeSurf_StepPixels(frames, i);
        }
        EXPECT_EQ(total, 16);
    }
}

TEST("Surf speed: the surfing Pokémon's real Speed counts, not its base Speed (G18-d)")
{
    u32 speed;

    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WAILMER, 50, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_LAPRAS, 50, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    speed = MAX_PER_STAT_IVS;
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPEED_IV, &speed);
    speed = MAX_PER_STAT_EVS;
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPEED_EV, &speed);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][1]);

    // nobody remembered: the vanilla speed
    VarSet(VAR_JADE_SURF_MON, 0);
    EXPECT_EQ(JadeSurf_GetSurferSpeed(), 0);
    EXPECT_EQ(JadeSurf_GetStepFrames(), 8);

    VarSet(VAR_JADE_SURF_MON, SPECIES_LAPRAS);
    speed = JadeSurf_GetSurferSpeed();
    EXPECT_EQ(speed, GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPEED));
    EXPECT_GT(speed, 90);   // base 60 at level 50 with 31 IVs and 252 EVs: above the base stat
    EXPECT_EQ(JadeSurf_GetStepFrames(), JadeSurf_FramesPerTile(speed));

    // a surfer no longer in the party (or of another shininess): the vanilla speed
    VarSet(VAR_JADE_SURF_MON, SPECIES_LAPRAS | 0x8000);
    EXPECT_EQ(JadeSurf_GetSurferSpeed(), 0);
    VarSet(VAR_JADE_SURF_MON, SPECIES_TENTACOOL);
    EXPECT_EQ(JadeSurf_GetStepFrames(), 8);
    VarSet(VAR_JADE_SURF_MON, 0);
}

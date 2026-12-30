#include "global.h"
#include "battle_anim.h"
#include "event_object_movement.h"
#include "jade_size.h"
#include "pokemon.h"
#include "sprite.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/event_objects.h"

// Project Jade, goal 23: Pokémon sizes (src/jade_size.c). Only the sprites change; what these tests can see is the
// stored size, the rules for the drawn size and the scales, and the sprite table that carries a scale.

static u32 MonSize(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_JADE_SIZE);
}

TEST("A new Pokémon's size comes from its personality, the same every time (G23)")
{
    struct Pokemon mon;
    u32 personality;

    for (personality = 0; personality < 2000; personality += 97)
    {
        CreateMon(&mon, SPECIES_ZIGZAGOON, 5, personality, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(MonSize(&mon), JadeSize_FromPersonality(personality));
    }
}

TEST("Sizes come 15% S, 55% M, 20% L, 10% XL (G23-b)")
{
    u32 counts[JADE_SIZE_COUNT] = {0};
    u32 i;

    for (i = 0; i < 20000; i++)
        counts[JadeSize_FromPersonality(i * 2246822519u + 3266489917u)]++;
    // within 1.5 points of the odds
    EXPECT(counts[JADE_SIZE_S] > 2700 && counts[JADE_SIZE_S] < 3300);
    EXPECT(counts[JADE_SIZE_M] > 10700 && counts[JADE_SIZE_M] < 11300);
    EXPECT(counts[JADE_SIZE_L] > 3700 && counts[JADE_SIZE_L] < 4300);
    EXPECT(counts[JADE_SIZE_XL] > 1700 && counts[JADE_SIZE_XL] < 2300);
}

TEST("The size has its own bits: the catch id and experience beside it are untouched, 0 is M for old saves (G23)")
{
    struct Pokemon mon;
    u32 catchId = 201, size, exp;

    CreateMon(&mon, SPECIES_ZIGZAGOON, 30, 0x12345678, OTID_STRUCT_PLAYER_ID);
    exp = GetMonData(&mon, MON_DATA_EXP);
    SetMonData(&mon, MON_DATA_JADE_CATCH_ID, &catchId);
    for (size = 0; size < JADE_SIZE_COUNT; size++)
    {
        SetMonData(&mon, MON_DATA_JADE_SIZE, &size);
        EXPECT_EQ(MonSize(&mon), size);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_JADE_CATCH_ID), 201);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_EXP), exp);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_ZIGZAGOON);
    }
    EXPECT_EQ(JADE_SIZE_M, 0);
}

TEST("Legendaries and mythicals with a base stat total of 600 or more are always drawn L, Theta Deoxys always M (G23-c)")
{
    gSaveBlock2Ptr->optionsSizesOff = FALSE;
    EXPECT(JadeSize_IsLockedL(SPECIES_RAYQUAZA));
    EXPECT(JadeSize_IsLockedL(SPECIES_KYOGRE));
    EXPECT(JadeSize_IsLockedL(SPECIES_LATIOS));       // 600
    EXPECT(JadeSize_IsLockedL(SPECIES_MEW));          // mythical, 600
    EXPECT(JadeSize_IsLockedL(SPECIES_DEOXYS_NORMAL)); // mythical, 600
    EXPECT(!JadeSize_IsLockedL(SPECIES_REGIROCK));    // 580
    EXPECT(!JadeSize_IsLockedL(SPECIES_SLAKING));     // 670, not a legendary
    EXPECT(!JadeSize_IsLockedL(SPECIES_DEOXYS_THETA));
    EXPECT(!JadeSize_IsLockedL(SPECIES_DEOXYS_THETA_ATTACK));
    EXPECT(!JadeSize_IsLockedL(SPECIES_DEOXYS_THETA_DEFENSE));
    EXPECT(!JadeSize_IsLockedL(SPECIES_DEOXYS_THETA_SPEED));

    EXPECT_EQ(JadeSize_Shown(SPECIES_RAYQUAZA, JADE_SIZE_S), JADE_SIZE_L);
    EXPECT_EQ(JadeSize_Shown(SPECIES_RAYQUAZA, JADE_SIZE_XL), JADE_SIZE_L);
    EXPECT_EQ(JadeSize_Shown(SPECIES_DEOXYS_THETA, JADE_SIZE_XL), JADE_SIZE_M);
    EXPECT_EQ(JadeSize_Shown(SPECIES_DEOXYS_THETA_ATTACK, JADE_SIZE_S), JADE_SIZE_M);
    EXPECT_EQ(JadeSize_Shown(SPECIES_DEOXYS_THETA_DEFENSE, JADE_SIZE_L), JADE_SIZE_M);
    EXPECT_EQ(JadeSize_Shown(SPECIES_DEOXYS_THETA_SPEED, JADE_SIZE_XL), JADE_SIZE_M);
    EXPECT(JadeSize_IsLockedM(SPECIES_DEOXYS_THETA));
    EXPECT(!JadeSize_IsLockedM(SPECIES_DEOXYS_NORMAL));
}

TEST("Legendaries and mythicals under 600 are never drawn S, at least M (G23-g)")
{
    gSaveBlock2Ptr->optionsSizesOff = FALSE;
    EXPECT_EQ(JadeSize_Shown(SPECIES_ARTICUNO, JADE_SIZE_S), JADE_SIZE_M);
    EXPECT_EQ(JadeSize_Shown(SPECIES_REGIROCK, JADE_SIZE_S), JADE_SIZE_M);
    EXPECT_EQ(JadeSize_Shown(SPECIES_CELEBI, JADE_SIZE_S), JADE_SIZE_L);     // mythical, 600: locked L
    EXPECT_EQ(JadeSize_Shown(SPECIES_ARTICUNO, JADE_SIZE_M), JADE_SIZE_M);
    EXPECT_EQ(JadeSize_Shown(SPECIES_ARTICUNO, JADE_SIZE_L), JADE_SIZE_L);
    EXPECT_EQ(JadeSize_Shown(SPECIES_ARTICUNO, JADE_SIZE_XL), JADE_SIZE_XL);
    EXPECT_EQ(JadeSize_Shown(SPECIES_ZIGZAGOON, JADE_SIZE_S), JADE_SIZE_S);
}

TEST("Options > POKéMON SIZES OFF draws every Pokémon M (G23)")
{
    gSaveBlock2Ptr->optionsSizesOff = TRUE;
    EXPECT(!JadeSize_AreOn());
    EXPECT_EQ(JadeSize_Shown(SPECIES_ZIGZAGOON, JADE_SIZE_XL), JADE_SIZE_M);
    EXPECT_EQ(JadeSize_Shown(SPECIES_RAYQUAZA, JADE_SIZE_S), JADE_SIZE_M);
    gSaveBlock2Ptr->optionsSizesOff = FALSE;
    EXPECT(JadeSize_AreOn());
    EXPECT_EQ(JadeSize_Shown(SPECIES_ZIGZAGOON, JADE_SIZE_XL), JADE_SIZE_XL);
}

TEST("Scales S 0.8, M 1, L 1.1, XL 1.15, in battle and on the field (G23-a)")
{
    EXPECT_EQ(JadeSize_BattleScale(JADE_SIZE_S), 205);
    EXPECT_EQ(JadeSize_BattleScale(JADE_SIZE_M), 256);
    EXPECT_EQ(JadeSize_BattleScale(JADE_SIZE_L), 282);
    EXPECT_EQ(JadeSize_BattleScale(JADE_SIZE_XL), 294);
    EXPECT_EQ(JadeSize_FieldScale(JADE_SIZE_S), 205);
    EXPECT_EQ(JadeSize_FieldScale(JADE_SIZE_M), 256);
    EXPECT_EQ(JadeSize_FieldScale(JADE_SIZE_L), 282);
    EXPECT_EQ(JadeSize_FieldScale(JADE_SIZE_XL), 294);
}

TEST("A visible wild Pokémon's size follows its spawn, so the battle shows the size seen on the map (G23)")
{
    struct ObjectEvent owe = {0};
    struct Pokemon mon;
    u32 first;

    owe.graphicsId = SPECIES_ZIGZAGOON + OBJ_EVENT_MON;
    owe.trainerRange_berryTreeId = 4;
    owe.localId = 250;
    owe.initialCoords.x = 12;
    owe.initialCoords.y = 9;
    first = JadeSize_ForOverworldEncounter(&owe);
    owe.currentCoords.x = 20; // wandering off doesn't change it
    EXPECT_EQ(JadeSize_ForOverworldEncounter(&owe), first);

    CreateMon(&mon, SPECIES_ZIGZAGOON, 4, 0, OTID_STRUCT_PLAYER_ID);
    JadeSize_SetFromOverworldEncounter(&mon, &owe);
    EXPECT_EQ(MonSize(&mon), first);

    JadeSize_SetPendingWild(JADE_SIZE_XL); // the park's battle
    JadeSize_ApplyPendingWild(&mon);
    EXPECT_EQ(MonSize(&mon), JADE_SIZE_XL);
    first = JADE_SIZE_S;
    SetMonData(&mon, MON_DATA_JADE_SIZE, &first);
    JadeSize_ApplyPendingWild(&mon); // used once
    EXPECT_EQ(MonSize(&mon), JADE_SIZE_S);
}

TEST("A sprite's scale and mark go with the sprite: a new sprite in its slot starts at its own size (G23)")
{
    u32 spriteId;

    ResetSpriteData();
    spriteId = CreateSprite(&gDummySpriteTemplate, 0, 0, 0);

    EXPECT_EQ(GetSpriteJadeScale(spriteId), 256);
    SetSpriteJadeScale(spriteId, 320, -4);
    JadeSize_MarkBattlerSprite(spriteId, 2);
    EXPECT_EQ(GetSpriteJadeScale(spriteId), 320);
    EXPECT_EQ(GetSpriteJadeMark(spriteId), 3);
    DestroySprite(&gSprites[spriteId]);
    EXPECT_EQ(GetSpriteJadeScale(spriteId), 256);
    EXPECT_EQ(GetSpriteJadeMark(spriteId), 0);
}

TEST("A move animation's copy of a Pokémon is drawn at its size, unmarked (G23)")
{
    u32 spriteId, copyId;

    ResetSpriteData();
    spriteId = CreateSprite(&gDummySpriteTemplate, 0, 0, 0);
    SetSpriteJadeScale(spriteId, 320, -4);
    JadeSize_MarkBattlerSprite(spriteId, 0);

    copyId = CreateInvisibleSpriteCopy(0, spriteId, SPECIES_AGGRON);
    EXPECT_NE(copyId, spriteId);
    EXPECT_EQ(GetSpriteJadeScale(copyId), 320);
    EXPECT_EQ(GetSpriteJadeMark(copyId), 0);
    DestroySprite(&gSprites[copyId]);
    EXPECT_EQ(GetSpriteJadeScale(copyId), 256);
    EXPECT_EQ(GetSpriteJadeScale(spriteId), 320);
}

TEST("The sizes test boot gives its party fixed sizes (G23)")
{
    ZeroPlayerPartyMons();

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeSizesTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 6);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_AGGRON);
    EXPECT_EQ(MonSize(&gParties[B_TRAINER_PLAYER][0]), JADE_SIZE_XL);
    EXPECT_EQ(MonSize(&gParties[B_TRAINER_PLAYER][1]), JADE_SIZE_S);
    EXPECT_EQ(MonSize(&gParties[B_TRAINER_PLAYER][2]), JADE_SIZE_L);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_SPECIES), SPECIES_RAYQUAZA);
    EXPECT_EQ(MonSize(&gParties[B_TRAINER_PLAYER][3]), JADE_SIZE_S);
    EXPECT_EQ(JadeSize_Shown(SPECIES_RAYQUAZA, MonSize(&gParties[B_TRAINER_PLAYER][3])), JADE_SIZE_L);
    EXPECT_EQ(MonSize(&gParties[B_TRAINER_PLAYER][5]), JADE_SIZE_XL);
}

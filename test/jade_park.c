#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "event_data.h"
#include "jade_nuzlocke.h"
#include "jade_park.h"
#include "fieldmap.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "safari_zone.h"
#include "script_pokemon_util.h"
#include "wild_encounter_ow.h"
#include "event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/vars.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"
#include "constants/region_map_sections.h"

// Project Jade, goal 5b: the Littleroot park (jade/docs/design/NUZLOCKE.md §5) and the starter's slot (build
// step 5). The battle hooks are called directly, the way the Safari battle code calls them. The Park Ball's
// catch is tested in test/battle/jade_park.c.

#define SLOT_LOCALID(slot) (LOCALID_OW_ENCOUNTER_END - (slot)) // the local ID of a generated OWE spawn slot

// A park list from an old save: species only (hasStats FALSE).
static void SetPark(const u16 *species, u32 count)
{
    memset(gSaveBlock3Ptr->jadePark, 0, sizeof(gSaveBlock3Ptr->jadePark));
    for (u32 i = 0; i < count; i++)
        gSaveBlock3Ptr->jadePark[i].species = species[i];
    gSaveBlock3Ptr->jadeParkCount = count;
}

// A park entry with stats: every IV the same.
static void SetParkEntry(u32 index, u32 species, u32 nature, u32 iv, bool32 isShiny)
{
    gSaveBlock3Ptr->jadePark[index] = (struct JadeParkMon) {
        .species = species,
        .nature = nature,
        .hpIV = iv, .attackIV = iv, .defenseIV = iv, .speedIV = iv, .spAttackIV = iv, .spDefenseIV = iv,
        .isShiny = isShiny,
        .hasStats = TRUE,
    };
    if (gSaveBlock3Ptr->jadeParkCount <= index)
        gSaveBlock3Ptr->jadeParkCount = index + 1;
}

static void ClearParty(void)
{
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
}

static bool32 IsInList(const u16 *list, u32 count, u32 species)
{
    for (u32 i = 0; i < count; i++)
    {
        if (list[i] == species)
            return TRUE;
    }
    return FALSE;
}

TEST("Park: Pokémon appear only in a Nuzlocke run whose park list isn't empty and that hasn't taken one")
{
    static const u16 park[] = {SPECIES_ZIGZAGOON, SPECIES_WURMPLE};

    SetPark(park, ARRAY_COUNT(park));
    EXPECT(!JadePark_CreateSpawnMon(SLOT_LOCALID(0))); // not a Nuzlocke run (Q-c)
    EXPECT(!JadePark_IsOpen());

    FlagSet(FLAG_JADE_NUZLOCKE);
    EXPECT(JadePark_CreateSpawnMon(SLOT_LOCALID(0)));
    EXPECT(JadePark_IsOpen());

    FlagSet(FLAG_JADE_PARK_PICKED);
    EXPECT(!JadePark_CreateSpawnMon(SLOT_LOCALID(0)));
    EXPECT(!JadePark_IsOpen());

    FlagClear(FLAG_JADE_PARK_PICKED);
    SetPark(park, 0); // a Nuzlocke run from a fresh New Game
    EXPECT(!JadePark_CreateSpawnMon(SLOT_LOCALID(0)));
}

TEST("Park: only the park map spawns park Pokémon")
{
    struct WarpData saved = gSaveBlock1Ptr->location;

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_LITTLEROOT_PARK);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_LITTLEROOT_PARK);
    EXPECT(JadePark_IsParkMap());
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_LITTLEROOT_TOWN);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_LITTLEROOT_TOWN);
    EXPECT(!JadePark_IsParkMap());
    gSaveBlock1Ptr->location = saved;
}

TEST("Park: a spawn is a fresh Lv5 of a listed species with the player's OT and its natural moves")
{
    static const u16 park[] = {SPECIES_ZIGZAGOON, SPECIES_WURMPLE, SPECIES_POOCHYENA};
    struct Pokemon *wildMon = &gParties[B_TRAINER_OPPONENT_A][0];

    FlagSet(FLAG_JADE_NUZLOCKE);
    SetPark(park, ARRAY_COUNT(park));
    gSaveBlock2Ptr->playerTrainerId[0] = 0x12;
    gSaveBlock2Ptr->playerTrainerId[3] = 0x34;
    for (u32 i = 0; i < 20; i++)
    {
        EXPECT(JadePark_CreateSpawnMon(SLOT_LOCALID(i % OWE_SPAWNS_MAX)));
        EXPECT(IsInList(park, ARRAY_COUNT(park), GetMonData(wildMon, MON_DATA_SPECIES)));
        EXPECT_EQ(GetMonData(wildMon, MON_DATA_LEVEL), JADE_PARK_MON_LEVEL);
        EXPECT_EQ(GetMonData(wildMon, MON_DATA_OT_ID), READ_OTID_FROM_SAVE); // obeys, like a catch of its own
        EXPECT_NE(GetMonData(wildMon, MON_DATA_MOVE1), MOVE_NONE); // its natural Lv5 moveset
    }
}

TEST("Park: every species of a long park list gets its turn, more than fit on the map at once")
{
    u16 park[30];
    bool8 seen[ARRAY_COUNT(park)] = {0};
    u32 seenCount = 0;

    for (u32 i = 0; i < ARRAY_COUNT(park); i++)
        park[i] = SPECIES_BULBASAUR + i;
    FlagSet(FLAG_JADE_NUZLOCKE);
    SetPark(park, ARRAY_COUNT(park));
    for (u32 spawn = 0; spawn < 400 && seenCount < ARRAY_COUNT(park); spawn++)
    {
        u32 index;

        EXPECT(JadePark_CreateSpawnMon(SLOT_LOCALID(spawn % OWE_SPAWNS_MAX)));
        index = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES) - SPECIES_BULBASAUR;
        EXPECT_LT(index, ARRAY_COUNT(park));
        if (!seen[index])
            seenCount++;
        seen[index] = TRUE;
    }
    EXPECT_EQ(seenCount, ARRAY_COUNT(park));
}

TEST("Park: entries that aren't real species never spawn")
{
    static const u16 park[] = {SPECIES_NONE, NUM_SPECIES + 3};

    FlagSet(FLAG_JADE_NUZLOCKE);
    SetPark(park, ARRAY_COUNT(park));
    EXPECT(!JadePark_CreateSpawnMon(SLOT_LOCALID(0)));
}

TEST("Park: a park Pokémon has the nature, IVs and shininess its entry kept from the lost run (N-10)")
{
    struct Pokemon mon;
    struct JadeParkMon record = {
        .species = SPECIES_RALTS, .nature = NATURE_MODEST,
        .hpIV = 31, .attackIV = 0, .defenseIV = 12, .speedIV = 30, .spAttackIV = 31, .spDefenseIV = 7,
        .isShiny = TRUE, .hasStats = TRUE,
    };
    static const u8 ivs[NUM_STATS] = {31, 0, 12, 30, 31, 7};
    u32 gender = MON_MALE;

    PARAMETRIZE { gender = MON_MALE; }
    PARAMETRIZE { gender = MON_FEMALE; }

    JadePark_CreateMon(&mon, &record, gender);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), SPECIES_RALTS);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), JADE_PARK_MON_LEVEL);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HIDDEN_NATURE), NATURE_MODEST);
    EXPECT_EQ(GetNatureFromPersonality(GetMonData(&mon, MON_DATA_PERSONALITY)), NATURE_MODEST); // not a mint
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV + stat), ivs[stat]);
    EXPECT(GetMonData(&mon, MON_DATA_IS_SHINY));
    EXPECT_EQ(GetMonGender(&mon), gender == MON_MALE ? MON_MALE : MON_FEMALE); // the gender the map showed
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), GetMonData(&mon, MON_DATA_MAX_HP)); // stats from those IVs
}

TEST("Park: a Pokémon on the map is the entry it was made from, even with the same species listed twice")
{
    struct Pokemon *wildMon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 shown[OWE_SPAWNS_MAX];

    FlagSet(FLAG_JADE_NUZLOCKE);
    gSaveBlock3Ptr->jadeParkCount = 0;
    SetParkEntry(0, SPECIES_ZIGZAGOON, NATURE_HARDY, 1, FALSE);
    SetParkEntry(1, SPECIES_ZIGZAGOON, NATURE_BOLD, 2, FALSE);
    SetParkEntry(2, SPECIES_ZIGZAGOON, NATURE_CALM, 3, TRUE);

    for (u32 slot = 0; slot < OWE_SPAWNS_MAX; slot++)
    {
        EXPECT(JadePark_CreateSpawnMon(SLOT_LOCALID(slot)));
        shown[slot] = GetMonData(wildMon, MON_DATA_HP_IV) - 1; // the entry index, from its IVs
        EXPECT_LT(shown[slot], 3);
        EXPECT_EQ(GetMonData(wildMon, MON_DATA_IS_SHINY), (u32)(shown[slot] == 2));
    }
    for (u32 slot = 0; slot < OWE_SPAWNS_MAX; slot++)
        EXPECT_EQ(JadePark_GetEntryForOWE(SLOT_LOCALID(slot), SPECIES_ZIGZAGOON, shown[slot] == 2), shown[slot]);

    // Without a spawn behind it (a save made in the park): the first entry of the species that looks the same.
    EXPECT_EQ(JadePark_GetEntryForOWE(LOCALID_NONE, SPECIES_ZIGZAGOON, FALSE), 0);
    EXPECT_EQ(JadePark_GetEntryForOWE(LOCALID_NONE, SPECIES_ZIGZAGOON, TRUE), 2);
    EXPECT_EQ(JadePark_GetEntryForOWE(LOCALID_NONE, SPECIES_WURMPLE, FALSE), JADE_PARK_NO_ENTRY);
}

TEST("Park battle: outside the area rule and the dupes clause; nobody dies")
{
    static const u16 park[] = {SPECIES_ZIGZAGOON, SPECIES_WURMPLE};
    struct Pokemon *wildMon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 savedMapsec = gMapHeader.regionMapSectionId;

    gBattleOutcome = 0;
    JadePark_EndBattle(); // RAM outside the save blocks isn't reset between tests
    ClearParty(); // the park can come before the starter
    FlagSet(FLAG_JADE_NUZLOCKE);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    SetPark(park, ARRAY_COUNT(park));
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_LINOONE), FLAG_SET_CAUGHT); // Zigzagoon's family
    gMapHeader.regionMapSectionId = MAPSEC_LITTLEROOT_TOWN;
    gBattleTypeFlags = BATTLE_TYPE_SAFARI;

    // A Safari Zone battle keeps both rules: its Zigzagoon is blocked by the dupes clause.
    CreateMon(wildMon, SPECIES_ZIGZAGOON, 5, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    JadeNuzlocke_OnBattleStart();
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_BLOCKED_DUPE);
    EXPECT(!JadePark_IsParkBattle());

    // The park battle (JadePark_StartBattle made the Lv5 before starting it).
    ZeroEnemyPartyMons();
    JadePark_CreateMon(wildMon, JadeNuzlocke_GetParkMon(0), MON_GENDER_RANDOM);
    JadePark_SetBattleEntry(0);
    EXPECT(JadePark_IsParkBattle());
    EXPECT_EQ(GetSafariActions(), SAFARI_ACTIONS_JADE_PARK);

    JadeNuzlocke_OnBattleStart();
    EXPECT_EQ(JadeNuzlocke_GetCatchRule(), JADE_CATCH_ALLOWED);
    EXPECT(!JadeNuzlocke_IsAreaUsed(MAPSEC_LITTLEROOT_TOWN));
    EXPECT(!JadeNuzlocke_BattleCanKill());

    // Run: nothing is used up, and an empty party isn't a loss.
    gBattleOutcome = B_OUTCOME_RAN;
    JadeNuzlocke_OnBattleEnd();
    EXPECT_EQ(gBattleOutcome, B_OUTCOME_RAN);
    JadePark_EndBattle();
    EXPECT(!JadePark_IsParkBattle());
    EXPECT(!FlagGet(FLAG_JADE_PARK_PICKED));
    EXPECT_EQ(JadeNuzlocke_GetParkCount(), 2);
    EXPECT_EQ(GetSafariActions(), SAFARI_ACTIONS_RSE);

    gMapHeader.regionMapSectionId = savedMapsec;
    gBattleTypeFlags = 0;
}

TEST("Park battle: a catch is logged with its stats, leaves the park list and uses up the run's one pick")
{
    struct Pokemon *wildMon = &gParties[B_TRAINER_OPPONENT_A][0];

    ClearParty();
    FlagSet(FLAG_JADE_NUZLOCKE);
    gSaveBlock3Ptr->jadeParkCount = 0;
    SetParkEntry(0, SPECIES_ZIGZAGOON, NATURE_HARDY, 1, FALSE);
    SetParkEntry(1, SPECIES_WURMPLE, NATURE_HARDY, 2, FALSE);
    SetParkEntry(2, SPECIES_ZIGZAGOON, NATURE_BOLD, 3, FALSE);
    gBattleTypeFlags = BATTLE_TYPE_SAFARI;
    JadePark_CreateMon(wildMon, JadeNuzlocke_GetParkMon(2), MON_GENDER_RANDOM);
    JadePark_SetBattleEntry(2);
    JadeNuzlocke_OnBattleStart();
    gBattleOutcome = B_OUTCOME_CAUGHT;
    JadeNuzlocke_LogCatch(wildMon); // Cmd_givecaughtmon
    JadeNuzlocke_OnBattleEnd();
    JadePark_EndBattle();

    EXPECT_EQ(JadeNuzlocke_GetCatchLogCount(), 1); // goes back to the park if this run is lost
    EXPECT_EQ(JadeNuzlocke_GetCatchLogSpecies(0), SPECIES_ZIGZAGOON);
    EXPECT_EQ((u32)JadeNuzlocke_GetCatchLogMon(0)->nature, NATURE_BOLD); // with what it had in the park
    EXPECT_EQ(JadeNuzlocke_GetRecordIV(JadeNuzlocke_GetCatchLogMon(0), STAT_SPEED), 3);
    EXPECT(FlagGet(FLAG_JADE_PARK_PICKED));
    EXPECT_EQ(JadeNuzlocke_GetParkCount(), 2); // that entry leaves, not the other Zigzagoon
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(0), SPECIES_ZIGZAGOON);
    EXPECT_EQ((u32)JadeNuzlocke_GetParkMon(0)->hpIV, 1);
    EXPECT_EQ(JadeNuzlocke_GetParkSpecies(1), SPECIES_WURMPLE);
    EXPECT(!JadePark_IsOpen());
    EXPECT(!JadePark_CreateSpawnMon(SLOT_LOCALID(0))); // no more park Pokémon appear this run
    gBattleTypeFlags = 0;
}

TEST("Starter: a park Pokémon taken before it moves behind it, so the starter fights Birch's battle")
{
    bool32 parkFirst = FALSE;

    PARAMETRIZE { parkFirst = FALSE; }
    PARAMETRIZE { parkFirst = TRUE; }

    ClearParty();
    if (parkFirst)
    {
        CreateRandomMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WURMPLE, JADE_PARK_MON_LEVEL);
        CalculatePlayerPartyCount();
    }
    EXPECT_EQ(ScriptGiveMon(SPECIES_TREECKO, 5, ITEM_NONE), MON_GIVEN_TO_PARTY); // as CB2_GiveStarter does
    JadePark_PutStarterFirst();

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_TREECKO);
    if (parkFirst)
    {
        EXPECT_EQ(CalculatePlayerPartyCount(), 2);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_WURMPLE);
    }
    else
    {
        EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    }
}

static const struct MapHeader *GetHeader(u32 mapGroup, u32 mapNum)
{
    return Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum);
}

static u16 GetBlock(const struct MapHeader *header, s32 x, s32 y)
{
    return header->mapLayout->map[x + y * header->mapLayout->width];
}

static u32 GetBehavior(const struct MapHeader *header, s32 x, s32 y)
{
    const struct MapLayout *layout = header->mapLayout;
    u32 metatile = UNPACK_METATILE(GetBlock(header, x, y));

    if (metatile < NUM_METATILES_IN_PRIMARY)
        return layout->primaryTileset->metatileAttributes[metatile] & METATILE_ATTR_BEHAVIOR_MASK;
    return layout->secondaryTileset->metatileAttributes[metatile - NUM_METATILES_IN_PRIMARY] & METATILE_ATTR_BEHAVIOR_MASK;
}

static bool32 IsObjectAt(const struct MapHeader *header, s32 x, s32 y)
{
    u32 i;

    for (i = 0; i < header->events->objectEventCount; i++)
    {
        if (header->events->objectEvents[i].x == x && header->events->objectEvents[i].y == y)
            return TRUE;
    }
    return FALSE;
}

static const struct WarpEvent *FindWarpTo(const struct MapHeader *header, u32 mapGroup, u32 mapNum, s32 x, s32 y)
{
    u32 i;

    for (i = 0; i < header->events->warpCount; i++)
    {
        const struct WarpEvent *warp = &header->events->warps[i];
        if (warp->mapGroup == mapGroup && warp->mapNum == mapNum && (x < 0 || (warp->x == x && warp->y == y)))
            return warp;
    }
    return NULL;
}

// The entrance (user, 2026-12-14): a house the user painted west of Littleroot, on its own 8x20 map joined to
// Littleroot's west edge (at least MAP_OFFSET wide: a west connection copies 7 columns). Its door (5,12) leads into the park, out of the park's own red-roofed house door (18,6)
// (user, 2026-12-30: the old gate hut didn't look like a house); walking into that door leads back out of the
// entrance's. Littleroot has no gate or warp to the park any more.
TEST("Park entrance: Littleroot's west edge joins the entrance map, with no gate of its own")
{
    const struct MapHeader *town = GetHeader(MAP_GROUP(MAP_LITTLEROOT_TOWN), MAP_NUM(MAP_LITTLEROOT_TOWN));
    const struct MapHeader *entrance = GetHeader(MAP_GROUP(MAP_LITTLEROOT_PARK_ENTRANCE), MAP_NUM(MAP_LITTLEROOT_PARK_ENTRANCE));
    bool32 joined = FALSE;
    s32 x, y;
    u32 i;

    for (i = 0; i < town->connections->count; i++)
    {
        const struct MapConnection *c = &town->connections->connections[i];
        if (c->direction == CONNECTION_WEST && c->mapGroup == MAP_GROUP(MAP_LITTLEROOT_PARK_ENTRANCE)
         && c->mapNum == MAP_NUM(MAP_LITTLEROOT_PARK_ENTRANCE) && c->offset == 0)
            joined = TRUE;
    }
    EXPECT(joined);
    EXPECT_EQ(entrance->regionMapSectionId, MAPSEC_LITTLEROOT_TOWN);
    EXPECT_EQ(entrance->mapLayout->height, town->mapLayout->height);
    EXPECT_GE(entrance->mapLayout->width, MAP_OFFSET); // narrower, Littleroot's west edge shows tiles of the row above
    EXPECT(FindWarpTo(town, MAP_GROUP(MAP_LITTLEROOT_PARK), MAP_NUM(MAP_LITTLEROOT_PARK), -1, -1) == NULL);
    // where the gate stood is open ground now
    for (y = 15; y <= 18; y++)
        for (x = 0; x <= 2; x++)
            EXPECT_EQ(UNPACK_COLLISION(GetBlock(town, x, y)), 0);
}

TEST("Park entrance: the house door and the park's house door lead to each other")
{
    const struct MapHeader *entrance = GetHeader(MAP_GROUP(MAP_LITTLEROOT_PARK_ENTRANCE), MAP_NUM(MAP_LITTLEROOT_PARK_ENTRANCE));
    const struct MapHeader *park = GetHeader(MAP_GROUP(MAP_LITTLEROOT_PARK), MAP_NUM(MAP_LITTLEROOT_PARK));
    const struct WarpEvent *door, *arrive, *exit;

    door = FindWarpTo(entrance, MAP_GROUP(MAP_LITTLEROOT_PARK), MAP_NUM(MAP_LITTLEROOT_PARK), 5, 12);
    ASSUME(door != NULL);
    EXPECT_EQ(GetBehavior(entrance, 5, 12), MB_ANIMATED_DOOR);
    EXPECT_EQ(UNPACK_COLLISION(GetBlock(entrance, 5, 13)), 0);   // the step out of the door

    // Arriving through the entrance's door, the player comes out of the park house's door and steps down.
    ASSUME(door->warpId < park->events->warpCount);
    arrive = &park->events->warps[door->warpId];
    EXPECT_EQ(arrive->x, 18);
    EXPECT_EQ(arrive->y, 6);
    EXPECT_EQ(GetBehavior(park, 18, 6), MB_ANIMATED_DOOR);
    EXPECT_EQ(UNPACK_COLLISION(GetBlock(park, 18, 7)), 0);
    EXPECT(!IsObjectAt(park, 18, 7));

    exit = FindWarpTo(park, MAP_GROUP(MAP_LITTLEROOT_PARK_ENTRANCE), MAP_NUM(MAP_LITTLEROOT_PARK_ENTRANCE), 18, 6);
    ASSUME(exit != NULL);
    ASSUME(exit->warpId < entrance->events->warpCount);
    EXPECT(&entrance->events->warps[exit->warpId] == door);
}

TEST("Park house: the rest of the park's house is solid, the attendant beside its path")
{
    const struct MapHeader *park = GetHeader(MAP_GROUP(MAP_LITTLEROOT_PARK), MAP_NUM(MAP_LITTLEROOT_PARK));
    s32 x, y;

    for (y = 3; y <= 6; y++)
    {
        for (x = 16; x <= 20; x++)
        {
            if (x != 18 || y != 6)
                EXPECT_NE(UNPACK_COLLISION(GetBlock(park, x, y)), 0);
        }
    }
    EXPECT(IsObjectAt(park, 19, 7));
}

// Outside a Nuzlocke run the park is where the party comes out to play (N-12, user 2026-12-30).
static void MakePlayParty(void)
{
    u32 isEgg = TRUE, hp = 0;

    FlagClear(FLAG_JADE_NUZLOCKE); // other tests of this file leave it set
    ClearParty();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_TREECKO, 10, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_ZIGZAGOON, 10, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][2], SPECIES_WURMPLE, 10, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    CreateMon(&gParties[B_TRAINER_PLAYER][3], SPECIES_PIKACHU, 5, 0, OTID_STRUCT_RANDOM_NO_SHINY);
    SetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_IS_EGG, &isEgg);
    for (u32 slot = 0; slot < 4; slot++) // CreateMon leaves the stats, and so the HP, at 0
        CalculateMonStats(&gParties[B_TRAINER_PLAYER][slot]);
    SetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_HP, &hp);      // fainted: stays in its ball
    CalculatePlayerPartyCount();
}

TEST("Park play: outside a Nuzlocke run the party's Pokémon come out, once a day +10 friendship")
{
    u32 friendship = 100;

    MakePlayParty();
    for (u32 slot = 0; slot < 4; slot++)
        SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_FRIENDSHIP, &friendship);
    FlagClear(FLAG_DAILY_JADE_PARK_PLAY);
    EXPECT(JadePark_IsPlayPark());
    EXPECT(!FlagGet(FLAG_DAILY_JADE_PARK_PLAY));

    JadePark_SetupPlay();
    EXPECT(!FlagGet(FLAG_TEMP_11));
    EXPECT(FlagGet(FLAG_DAILY_JADE_PARK_PLAY));
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT(FlagGet(FLAG_TEMP_HIDE_FOLLOWER));
    EXPECT(!FlagGet(FLAG_TEMP_11));
    EXPECT(!FlagGet(FLAG_TEMP_12));
    EXPECT(FlagGet(FLAG_TEMP_13)); // fainted
    EXPECT(FlagGet(FLAG_TEMP_14)); // egg
    EXPECT(FlagGet(FLAG_TEMP_15)); // empty
    EXPECT(FlagGet(FLAG_TEMP_16));
    EXPECT_EQ(VarGet(VAR_OBJ_GFX_ID_0), GetGraphicsIdForMon(SPECIES_TREECKO, FALSE, GetMonGender(&gParties[B_TRAINER_PLAYER][0]) == MON_FEMALE));
    EXPECT_EQ(VarGet(VAR_OBJ_GFX_ID_1), GetGraphicsIdForMon(SPECIES_ZIGZAGOON, FALSE, GetMonGender(&gParties[B_TRAINER_PLAYER][1]) == MON_FEMALE));
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FRIENDSHIP), 110);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FRIENDSHIP), 110);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_FRIENDSHIP), 100);

    // the same day again: they come out, no more friendship
    JadePark_SetupPlay();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT(!FlagGet(FLAG_TEMP_11));
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FRIENDSHIP), 110);
}

TEST("Park play: in a Nuzlocke run the party stays in its balls")
{
    u32 friendship = 100;

    MakePlayParty();
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FRIENDSHIP, &friendship);
    FlagClear(FLAG_DAILY_JADE_PARK_PLAY);
    FlagSet(FLAG_JADE_NUZLOCKE);
    EXPECT(!JadePark_IsPlayPark());

    JadePark_SetupPlay();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT(!FlagGet(FLAG_TEMP_HIDE_FOLLOWER));
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
        EXPECT(FlagGet(FLAG_TEMP_11 + slot));
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FRIENDSHIP), 100);
}

TEST("Park play: talking to a party Pokémon gives it +2 friendship, up to the most")
{
    u32 friendship = 254;

    MakePlayParty();
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FRIENDSHIP, &friendship);
    gSpecialVar_LastTalked = LOCALID_LITTLEROOT_PARK_MON_1;
    JadePark_PrepareTalk(NULL);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_FRIENDSHIP), MAX_FRIENDSHIP);
    EXPECT_EQ(gSpecialVar_0x8005, SPECIES_ZIGZAGOON);
    EXPECT(JadePark_GetTalkMon() == &gParties[B_TRAINER_PLAYER][1]);
    EXPECT(JadePark_GetTalkEndScript() == LittlerootPark_EventScript_PartyMonEnd);
    JadePark_EndTalk();
    EXPECT(JadePark_GetTalkMon() == NULL);
    EXPECT(JadePark_GetTalkEndScript() == NULL);

    friendship = 50;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FRIENDSHIP, &friendship);
    gSpecialVar_LastTalked = LOCALID_LITTLEROOT_PARK_MON_0;
    JadePark_PrepareTalk(NULL);
    JadePark_EndTalk();
    JadePark_PrepareTalk(NULL);
    JadePark_EndTalk();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_FRIENDSHIP), 54);
    EXPECT_EQ(JadePark_GetPlaySlot(LOCALID_LITTLEROOT_PARK_ATTENDANT), PARTY_SIZE);
}

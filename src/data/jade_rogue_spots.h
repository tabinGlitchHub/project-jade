// Project Jade (G19-l, flow 85): the 9 rogue spots, their spawn tiles and their 10 rogues each (1 tier I, 3 each of
// II, III, IV). Draft: jade/docs/design/QUEST_DRAFTS.md §8. Each map named here has one rogue object
// (JadeRogueReport_EventScript_Rogue) in its map.json; JadeRogueReports_OnMapLoad moves it to the spawn tile and sets its
// sprite. Spawn tiles were picked on clear, reachable ground (jade/tools/mapview.py tile_info), sea spots on open water.

#define ROGUE(sp, t) { .species = SPECIES_##sp, .tier = JADE_ROGUE_TIER_##t }
#define SPAWN(m, xx, yy, el) { .map = MAP_##m, .x = xx, .y = yy, .elevation = el }

static const struct JadeRogueSpot sJadeRogueSpots[JADE_ROGUE_SPOT_COUNT] =
{
    [JADE_ROGUE_SPOT_DESERT] =
    {
        .name = COMPOUND_STRING("the ROUTE 111 desert"),
        .quest = QUEST_ROGUE_DESERT,
        .spawns = { SPAWN(ROUTE111, 22, 69, 3), SPAWN(ROUTE111, 32, 37, 3), SPAWN(ROUTE111, 31, 100, 3) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(TYRANITAR, I),
            ROGUE(FLYGON, II), ROGUE(RHYPERIOR, II), ROGUE(GLISCOR, II),
            ROGUE(CACTURNE, III), ROGUE(CLAYDOL, III), ROGUE(SANDSLASH, III),
            ROGUE(DUGTRIO, IV), ROGUE(MAROWAK, IV), ROGUE(GOLEM, IV),
        },
    },
    [JADE_ROGUE_SPOT_FIERY] =
    {
        .name = COMPOUND_STRING("FIERY PATH and JAGGED PASS"),
        .quest = QUEST_ROGUE_FIERY,
        .spawns = { SPAWN(FIERY_PATH, 20, 19, 3), SPAWN(JAGGED_PASS, 15, 21, 3), SPAWN(JAGGED_PASS, 10, 34, 3) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(ARCANINE, I),
            ROGUE(MAGMORTAR, II), ROGUE(CAMERUPT, II), ROGUE(HOUNDOOM, II),
            ROGUE(TORKOAL, III), ROGUE(MAGCARGO, III), ROGUE(NINETALES, III),
            ROGUE(RAPIDASH, IV), ROGUE(WEEZING, IV), ROGUE(FLAREON, IV),
        },
    },
    [JADE_ROGUE_SPOT_JUNGLE] =
    {
        .name = COMPOUND_STRING("ROUTE 119"),
        .quest = QUEST_ROGUE_JUNGLE,
        .spawns = { SPAWN(ROUTE119, 13, 67, 3), SPAWN(ROUTE119, 33, 130, 3), SPAWN(ROUTE119, 33, 8, 3) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(KLEAVOR, I),
            ROGUE(HERACROSS, II), ROGUE(SCIZOR, II), ROGUE(TANGROWTH, II),
            ROGUE(YANMEGA, III), ROGUE(BRELOOM, III), ROGUE(TROPIUS, III),
            ROGUE(LUDICOLO, IV), ROGUE(VENOMOTH, IV), ROGUE(NINJASK, IV),
        },
    },
    [JADE_ROGUE_SPOT_PYRE] =
    {
        .name = COMPOUND_STRING("MT. PYRE"),
        .quest = QUEST_ROGUE_PYRE,
        .spawns = { SPAWN(MT_PYRE_4F, 2, 7, 3), SPAWN(MT_PYRE_5F, 10, 7, 3), SPAWN(MT_PYRE_SUMMIT, 24, 20, 3) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(GENGAR, I),
            ROGUE(DUSKNOIR, II), ROGUE(MISMAGIUS, II), ROGUE(BANETTE, II),
            ROGUE(HONCHKROW, III), ROGUE(MAROWAK_ALOLA, III), ROGUE(CURSOLA, III),
            ROGUE(DUSCLOPS, IV), ROGUE(CHIMECHO, IV), ROGUE(HYPNO, IV),
        },
    },
    [JADE_ROGUE_SPOT_SHOAL] =
    {
        .name = COMPOUND_STRING("SHOAL CAVE and ROUTE 125"),
        .quest = QUEST_ROGUE_SHOAL,
        .spawns = { SPAWN(ROUTE125, 41, 22, 1), SPAWN(ROUTE125, 6, 6, 1), SPAWN(SHOAL_CAVE_LOW_TIDE_LOWER_ROOM, 8, 5, 3) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(MAMOSWINE, I),
            ROGUE(WEAVILE, II), ROGUE(FROSLASS, II), ROGUE(LAPRAS, II),
            ROGUE(WALREIN, III), ROGUE(GLALIE, III), ROGUE(CLOYSTER, III),
            ROGUE(DEWGONG, IV), ROGUE(JYNX, IV), ROGUE(DELIBIRD, IV),
        },
    },
    [JADE_ROGUE_SPOT_VICTORY] =
    {
        .name = COMPOUND_STRING("VICTORY ROAD"),
        .quest = QUEST_ROGUE_VICTORY,
        .spawns = { SPAWN(VICTORY_ROAD_1F, 22, 23, 3), SPAWN(VICTORY_ROAD_B1F, 12, 17, 3), SPAWN(VICTORY_ROAD_B2F, 23, 20, 4) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(METAGROSS, I),
            ROGUE(MACHAMP, II), ROGUE(ANNIHILAPE, II), ROGUE(URSALUNA, II),
            ROGUE(GALLADE, III), ROGUE(MEDICHAM, III), ROGUE(SNEASLER, III),
            ROGUE(HARIYAMA, IV), ROGUE(EXPLOUD, IV), ROGUE(CROBAT, IV),
        },
    },
    [JADE_ROGUE_SPOT_SEA] =
    {
        .name = COMPOUND_STRING("the open sea, ROUTES 129 to 131"),
        .quest = QUEST_ROGUE_SEA,
        .spawns = { SPAWN(ROUTE129, 40, 20, 1), SPAWN(ROUTE130, 38, 20, 1), SPAWN(ROUTE131, 27, 18, 1) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(MILOTIC, I),
            ROGUE(KINGDRA, II), ROGUE(SHARPEDO, II), ROGUE(STARMIE, II),
            ROGUE(WAILORD, III), ROGUE(LANTURN, III), ROGUE(TENTACRUEL, III),
            ROGUE(PELIPPER, IV), ROGUE(MANTINE, IV), ROGUE(OVERQWIL, IV),
        },
    },
    [JADE_ROGUE_SPOT_GRANITE] =
    {
        .name = COMPOUND_STRING("GRANITE CAVE and ROUTE 106"),
        .quest = QUEST_ROGUE_GRANITE,
        .spawns = { SPAWN(GRANITE_CAVE_B1F, 19, 13, 3), SPAWN(GRANITE_CAVE_B2F, 20, 13, 3), SPAWN(ROUTE106, 53, 16, 3) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(AGGRON, I),
            ROGUE(STEELIX, II), ROGUE(KABUTOPS, II), ROGUE(AERODACTYL, II),
            ROGUE(OMASTAR, III), ROGUE(ARMALDO, III), ROGUE(CRADILY, III),
            ROGUE(SABLEYE, IV), ROGUE(MAWILE, IV), ROGUE(PROBOPASS, IV),
        },
    },
    [JADE_ROGUE_SPOT_MAUVILLE] =
    {
        .name = COMPOUND_STRING("NEW MAUVILLE and ROUTE 110"),
        .quest = QUEST_ROGUE_MAUVILLE,
        .spawns = { SPAWN(NEW_MAUVILLE_INSIDE, 21, 22, 3), SPAWN(NEW_MAUVILLE_INSIDE, 27, 3, 3), SPAWN(ROUTE110, 20, 40, 3) },
        .numSpawns = 3,
        .rogues =
        {
            ROGUE(ELECTIVIRE, I),
            ROGUE(MAGNEZONE, II), ROGUE(AMPHAROS, II), ROGUE(PORYGON_Z, II),
            ROGUE(MANECTRIC, III), ROGUE(JOLTEON, III), ROGUE(RAICHU_ALOLA, III),
            ROGUE(ELECTRODE, IV), ROGUE(MAGNETON, IV), ROGUE(MINUN, IV),
        },
    },
};

#undef ROGUE
#undef SPAWN

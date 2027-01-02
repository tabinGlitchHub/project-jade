// Project Jade (G19-a): the quests. Written by `jade.py quests apply` from jade/input/quests.json (the page
// `jade.py quests`) and jade/tools/quest_apply.py. Do not edit by hand. Included by src/jade_quests.c.

static const struct JadeQuestCond sQ0_S0_Ok[] = {{JQC_FLAG, 0, FLAG_ADVENTURE_STARTED, 1}};
static const struct JadeQuestCond sQ0_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RESCUED_BIRCH, 1}};
static const struct JadeQuestCond sQ0_S2_Ok[] = {{JQC_FLAG, 0, FLAG_SYS_POKEMON_GET, 1}};
static const struct JadeQuestStage sQ0_Stages[] =
{
    {COMPOUND_STRING("Meet the neighbours next door"), {sQ0_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
    {COMPOUND_STRING("Save Prof. Birch on Route 101"), {sQ0_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_101},
    {COMPOUND_STRING("Choose your first Pokémon"), {sQ0_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
};

static const struct JadeQuestCond sQ1_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_01_NEW_HOME, 0}};
static const struct JadeQuestCond sQ1_S0_Ok[] = {{JQC_FLAG, 0, FLAG_DEFEATED_RIVAL_ROUTE103, 1}};
static const struct JadeQuestCond sQ1_S1_Ok[] = {{JQC_FLAG, 0, FLAG_SYS_POKEDEX_GET, 1}};
static const struct JadeQuestCond sQ1_S2_Ok[] = {{JQC_VAR, 1, VAR_LITTLEROOT_TOWN_STATE, 4}};
static const struct JadeQuestStage sQ1_Stages[] =
{
    {COMPOUND_STRING("Battle your rival on Route 103"), {sQ1_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_103},
    {COMPOUND_STRING("Get the Pokédex from Prof. Birch"), {sQ1_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
    {COMPOUND_STRING("Say goodbye to Mom in Littleroot"), {sQ1_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
};
static const struct JadeQuestReward sQ1_Items[] = {{ITEM_POKE_BALL, 5}};

static const struct JadeQuestCond sQ2_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_02_RIVAL, 0}};
static const struct JadeQuestCond sQ2_S0_Ok[] = {{JQC_FLAG, 0, FLAG_HIDE_PETALBURG_CITY_WALLY, 1}};
static const struct JadeQuestCond sQ2_S1_Ok[] = {{JQC_VAR, 1, VAR_PETALBURG_CITY_STATE, 3}};
static const struct JadeQuestStage sQ2_Stages[] =
{
    {COMPOUND_STRING("Visit Dad at the Petalburg Gym"), {sQ2_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_CITY},
    {COMPOUND_STRING("Help Wally catch his first Pokémon"), {sQ2_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
};

static const struct JadeQuestCond sQ3_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_03_DAD, 0}};
static const struct JadeQuestCond sQ3_S0_Ok[] = {{JQC_FLAG, 0, FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT, 1}};
static const struct JadeQuestCond sQ3_S1_Ok[] = {{JQC_FLAG, 0, FLAG_BADGE01_GET, 1}};
static const struct JadeQuestStage sQ3_Stages[] =
{
    {COMPOUND_STRING("Help the Devon researcher in Petalburg Woods"), {sQ3_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_WOODS},
    {COMPOUND_STRING("Beat Roxanne at the Rustboro Gym"), {sQ3_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
};
static const struct JadeQuestReward sQ3_Items[] = {{ITEM_TM_ROCK_TOMB, 1}};

static const struct JadeQuestCond sQ4_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_04_STONE_BADGE, 0}};
static const struct JadeQuestCond sQ4_S0_Ok[] = {{JQC_FLAG, 0, FLAG_RECOVERED_DEVON_GOODS, 1}};
static const struct JadeQuestCond sQ4_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RETURNED_DEVON_GOODS, 1}};
static const struct JadeQuestCond sQ4_S2_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_POKENAV, 1}};
static const struct JadeQuestStage sQ4_Stages[] =
{
    {COMPOUND_STRING("Chase the thief into Rusturf Tunnel"), {sQ4_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTURF_TUNNEL},
    {COMPOUND_STRING("Return the goods to the Devon researcher"), {sQ4_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
    {COMPOUND_STRING("Meet the president of Devon"), {sQ4_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
};
static const struct JadeQuestReward sQ4_Items[] = {{ITEM_GREAT_BALL, 1}};

static const struct JadeQuestCond sQ5_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_05_DEVON_GOODS, 0}};
static const struct JadeQuestCond sQ5_S0_Ok[] = {{JQC_FLAG, 0, FLAG_MR_BRINEY_SAILING_INTRO, 1}};
static const struct JadeQuestCond sQ5_S1_Ok[] = {{JQC_FLAG, 0, FLAG_BADGE02_GET, 1}};
static const struct JadeQuestCond sQ5_S2_Ok[] = {{JQC_FLAG, 0, FLAG_DELIVERED_STEVEN_LETTER, 1}};
static const struct JadeQuestStage sQ5_Stages[] =
{
    {COMPOUND_STRING("Sail to Dewford with Mr. Briney"), {sQ5_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_DEWFORD_TOWN},
    {COMPOUND_STRING("Beat Brawly at the Dewford Gym"), {sQ5_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_DEWFORD_TOWN},
    {COMPOUND_STRING("Give the letter to Steven in Granite Cave"), {sQ5_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_GRANITE_CAVE},
};
static const struct JadeQuestReward sQ5_Items[] = {{ITEM_TM_STEEL_WING, 1}, {ITEM_TM_POWER_UP_PUNCH, 1}};

static const struct JadeQuestCond sQ6_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_06_LETTER, 0}};
static const struct JadeQuestCond sQ6_S0_Ok[] = {{JQC_FLAG, 0, FLAG_DELIVERED_DEVON_GOODS, 1}};
static const struct JadeQuestCond sQ6_S1_Ok[] = {{JQC_VAR, 1, VAR_ROUTE110_STATE, 1}};
static const struct JadeQuestStage sQ6_Stages[] =
{
    {COMPOUND_STRING("Deliver the parts at the Oceanic Museum"), {sQ6_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
    {COMPOUND_STRING("Battle your rival on Route 110"), {sQ6_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
};
static const struct JadeQuestReward sQ6_Items[] = {{ITEM_DOWSING_MACHINE, 1}};

static const struct JadeQuestCond sQ7_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_07_DEVON_PARTS, 0}};
static const struct JadeQuestCond sQ7_S0_Ok[] = {{JQC_FLAG, 0, FLAG_DEFEATED_WALLY_MAUVILLE, 1}};
static const struct JadeQuestCond sQ7_S1_Ok[] = {{JQC_FLAG, 0, FLAG_BADGE03_GET, 1}};
static const struct JadeQuestStage sQ7_Stages[] =
{
    {COMPOUND_STRING("Battle Wally outside the Mauville Gym"), {sQ7_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAUVILLE_CITY},
    {COMPOUND_STRING("Beat Wattson at the Mauville Gym"), {sQ7_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAUVILLE_CITY},
};
static const struct JadeQuestReward sQ7_Items[] = {{ITEM_TM_SHOCK_WAVE, 1}};

static const struct JadeQuestCond sQ8_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_08_DYNAMO_BADGE, 0}};
static const struct JadeQuestCond sQ8_S0_Ok[] = {{JQC_FLAG, 0, FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA, 1}};
static const struct JadeQuestCond sQ8_S1_Ok[] = {{JQC_FLAG, 0, FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, 1}};
static const struct JadeQuestCond sQ8_S2_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_METEORITE, 1}};
static const struct JadeQuestStage sQ8_Stages[] =
{
    {COMPOUND_STRING("Follow Team Magma to Meteor Falls"), {sQ8_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
    {COMPOUND_STRING("Stop Maxie at the top of Mt. Chimney"), {sQ8_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_CHIMNEY},
    {COMPOUND_STRING("Take the meteorite from the machine"), {sQ8_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_CHIMNEY},
};
static const struct JadeQuestReward sQ8_Items[] = {{ITEM_METEORITE, 1}};

static const struct JadeQuestCond sQ9_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_09_CHIMNEY, 0}};
static const struct JadeQuestCond sQ9_S0_Ok[] = {{JQC_FLAG, 0, FLAG_BADGE04_GET, 1}};
static const struct JadeQuestCond sQ9_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_GO_GOGGLES, 1}};
static const struct JadeQuestStage sQ9_Stages[] =
{
    {COMPOUND_STRING("Beat Flannery at the Lavaridge Gym"), {sQ9_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LAVARIDGE_TOWN},
    {COMPOUND_STRING("Get the Go-Goggles from your rival"), {sQ9_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LAVARIDGE_TOWN},
};
static const struct JadeQuestReward sQ9_Items[] = {{ITEM_TM_OVERHEAT, 1}, {ITEM_GO_GOGGLES, 1}};

static const struct JadeQuestCond sQ10_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_10_HEAT_BADGE, 0}};
static const struct JadeQuestCond sQ10_S0_Ok[] = {{JQC_FLAG, 0, FLAG_BADGE05_GET, 1}};
static const struct JadeQuestCond sQ10_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_HM_SURF, 1}};
static const struct JadeQuestStage sQ10_Stages[] =
{
    {COMPOUND_STRING("Beat Dad at the Petalburg Gym"), {sQ10_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_CITY},
    {COMPOUND_STRING("Visit Wally's family"), {sQ10_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_CITY},
};
static const struct JadeQuestReward sQ10_Items[] = {{ITEM_TM_FACADE, 1}};

static const struct JadeQuestCond sQ11_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_11_BALANCE_BADGE, 0}};
static const struct JadeQuestCond sQ11_S0_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_CASTFORM, 1}};
static const struct JadeQuestCond sQ11_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_HM_FLY, 1}};
static const struct JadeQuestStage sQ11_Stages[] =
{
    {COMPOUND_STRING("Drive Team Aqua out of the Weather Institute"), {sQ11_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_119},
    {COMPOUND_STRING("Battle your rival on Route 119"), {sQ11_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_119},
};
static const u16 sQ11_Mons[] = {SPECIES_CASTFORM};

static const struct JadeQuestCond sQ12_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_12_WEATHER, 0}};
static const struct JadeQuestCond sQ12_S0_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_DEVON_SCOPE, 1}};
static const struct JadeQuestCond sQ12_S1_Ok[] = {{JQC_FLAG, 0, FLAG_KECLEON_FLED_FORTREE, 1}};
static const struct JadeQuestCond sQ12_S2_Ok[] = {{JQC_FLAG, 0, FLAG_BADGE06_GET, 1}};
static const struct JadeQuestStage sQ12_Stages[] =
{
    {COMPOUND_STRING("Find Steven on Route 120"), {sQ12_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_120},
    {COMPOUND_STRING("Reveal the Kecleon in Fortree"), {sQ12_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
    {COMPOUND_STRING("Beat Winona at the Fortree Gym"), {sQ12_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
};
static const struct JadeQuestReward sQ12_Items[] = {{ITEM_TM_AERIAL_ACE, 1}, {ITEM_DEVON_SCOPE, 1}};

static const struct JadeQuestCond sQ13_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_13_FEATHER_BADGE, 0}};
static const struct JadeQuestCond sQ13_S0_Ok[] = {{JQC_FLAG, 0, FLAG_MET_RIVAL_LILYCOVE, 1}};
static const struct JadeQuestCond sQ13_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_RED_OR_BLUE_ORB, 1}};
static const struct JadeQuestStage sQ13_Stages[] =
{
    {COMPOUND_STRING("Meet your rival in Lilycove"), {sQ13_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
    {COMPOUND_STRING("Reach the summit of Mt. Pyre"), {sQ13_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_PYRE},
};
static const struct JadeQuestReward sQ13_Items[] = {{ITEM_MAGMA_EMBLEM, 1}};

static const struct JadeQuestCond sQ14_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_14_ORBS, 0}};
static const struct JadeQuestCond sQ14_S0_Ok[] = {{JQC_FLAG, 0, FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS, 1}};
static const struct JadeQuestCond sQ14_S1_Ok[] = {{JQC_FLAG, 0, FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, 1}};
static const struct JadeQuestStage sQ14_Stages[] =
{
    {COMPOUND_STRING("Find the hideout on Jagged Pass"), {sQ14_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_JAGGED_PASS},
    {COMPOUND_STRING("Reach Groudon before Maxie does"), {sQ14_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAGMA_HIDEOUT},
};

static const struct JadeQuestCond sQ15_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_15_MAGMA_HIDEOUT, 0}};
static const struct JadeQuestCond sQ15_S0_Ok[] = {{JQC_FLAG, 0, FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, 1}};
static const struct JadeQuestStage sQ15_Stages[] =
{
    {COMPOUND_STRING("Search the Aqua Hideout"), {sQ15_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_AQUA_HIDEOUT},
};

static const struct JadeQuestCond sQ16_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_16_AQUA_HIDEOUT, 0}};
static const struct JadeQuestCond sQ16_S0_Ok[] = {{JQC_FLAG, 0, FLAG_BADGE07_GET, 1}};
static const struct JadeQuestCond sQ16_S1_Ok[] = {{JQC_FLAG, 0, FLAG_DEFEATED_MAGMA_SPACE_CENTER, 1}};
static const struct JadeQuestCond sQ16_S2_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_HM_DIVE, 1}};
static const struct JadeQuestStage sQ16_Stages[] =
{
    {COMPOUND_STRING("Beat Tate and Liza at the Mossdeep Gym"), {sQ16_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MOSSDEEP_CITY},
    {COMPOUND_STRING("Stop Team Magma at the Space Center"), {sQ16_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MOSSDEEP_CITY},
    {COMPOUND_STRING("Visit Steven at home"), {sQ16_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MOSSDEEP_CITY},
};
static const struct JadeQuestReward sQ16_Items[] = {{ITEM_TM_CALM_MIND, 1}};

static const struct JadeQuestCond sQ17_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_17_MIND_BADGE, 0}};
static const struct JadeQuestCond sQ17_S0_Ok[] = {{JQC_FLAG, 0, FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, 1}};
static const struct JadeQuestStage sQ17_Stages[] =
{
    {COMPOUND_STRING("Dive into the Seafloor Cavern"), {sQ17_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SEAFLOOR_CAVERN},
};

static const struct JadeQuestCond sQ18_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_18_SEAFLOOR, 0}};
static const struct JadeQuestCond sQ18_S0_Ok[] = {{JQC_FLAG, 0, FLAG_LEGENDARIES_IN_SOOTOPOLIS, 1}};
static const struct JadeQuestCond sQ18_S1_Ok[] = {{JQC_FLAG, 0, FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE, 1}};
static const struct JadeQuestCond sQ18_S2_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_HM_WATERFALL, 1}};
static const struct JadeQuestStage sQ18_Stages[] =
{
    {COMPOUND_STRING("Go to Sootopolis City"), {sQ18_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
    {COMPOUND_STRING("Climb Sky Pillar"), {sQ18_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SKY_PILLAR},
    {COMPOUND_STRING("Talk to Wallace in Sootopolis"), {sQ18_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
};

static const struct JadeQuestCond sQ19_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_19_SOOTOPOLIS, 0}};
static const struct JadeQuestCond sQ19_S0_Ok[] = {{JQC_FLAG, 0, FLAG_BADGE08_GET, 1}};
static const struct JadeQuestStage sQ19_Stages[] =
{
    {COMPOUND_STRING("Beat Juan at the Sootopolis Gym"), {sQ19_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
};
static const struct JadeQuestReward sQ19_Items[] = {{ITEM_TM_WATER_PULSE, 1}};

static const struct JadeQuestCond sQ20_Unlock[] = {{JQC_QUEST, 2, QUEST_MAIN_20_RAIN_BADGE, 0}};
static const struct JadeQuestCond sQ20_S0_Ok[] = {{JQC_FLAG, 0, FLAG_DEFEATED_WALLY_VICTORY_ROAD, 1}};
static const struct JadeQuestCond sQ20_S1_Ok[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}};
static const struct JadeQuestStage sQ20_Stages[] =
{
    {COMPOUND_STRING("Battle Wally in Victory Road"), {sQ20_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_VICTORY_ROAD},
    {COMPOUND_STRING("Beat the Elite Four and the Champion"), {sQ20_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_EVER_GRANDE_CITY},
};

static const struct JadeQuestCond sQ21_Unlock[] = {{JQC_FLAG, 0, FLAG_RECEIVED_METEORITE, 1}};
static const struct JadeQuestCond sQ21_S0_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_TM_RETURN, 1}};
static const struct JadeQuestStage sQ21_Stages[] =
{
    {COMPOUND_STRING("Give the meteorite to Prof. Cozmo in Fallarbor Town"), {sQ21_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FALLARBOR_TOWN},
};
static const struct JadeQuestReward sQ21_Items[] = {{ITEM_TM_RETURN, 1}, {ITEM_MOON_STONE, 1}};

static const struct JadeQuestCond sQ22_Unlock[] = {{JQC_FLAG, 0, FLAG_RECOVERED_DEVON_GOODS, 1}};
static const struct JadeQuestCond sQ22_S0_Ok[] = {{JQC_FLAG, 0, FLAG_RUSTURF_TUNNEL_OPENED, 1}};
static const struct JadeQuestCond sQ22_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_HM_STRENGTH, 1}};
static const struct JadeQuestStage sQ22_Stages[] =
{
    {COMPOUND_STRING("Smash the boulder in Rusturf Tunnel"), {sQ22_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTURF_TUNNEL},
    {COMPOUND_STRING("See Wanda and her boyfriend reunited"), {sQ22_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTURF_TUNNEL},
};
static const struct JadeQuestReward sQ22_Items[] = {{ITEM_TM_STRENGTH, 1}, {ITEM_DESTINY_KNOT, 1}};

static const struct JadeQuestCond sQ23_Unlock[] = {{JQC_FLAG, 0, FLAG_BADGE05_GET, 1}};
static const struct JadeQuestCond sQ23_S0_Ok[] = {{JQC_VAR, 1, VAR_NEW_MAUVILLE_STATE, 2}};
static const struct JadeQuestCond sQ23_S1_Ok[] = {{JQC_FLAG, 0, FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, 1}};
static const struct JadeQuestStage sQ23_Stages[] =
{
    {COMPOUND_STRING("Switch off the generator in New Mauville"), {sQ23_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NEW_MAUVILLE},
    {COMPOUND_STRING("Tell Wattson"), {sQ23_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAUVILLE_CITY},
};
static const struct JadeQuestReward sQ23_Items[] = {{ITEM_TM_THUNDERBOLT, 1}, {ITEM_ELECTIRIZER, 1}};

static const struct JadeQuestCond sQ24_Unlock[] = {{JQC_FLAG, 0, FLAG_LANDMARK_TRICK_HOUSE, 1}};
static const struct JadeQuestCond sQ24_S0_Ok[] = {{JQC_VAR, 1, VAR_TRICK_HOUSE_LEVEL, 1}};
static const struct JadeQuestCond sQ24_S1_Ok[] = {{JQC_VAR, 1, VAR_TRICK_HOUSE_LEVEL, 2}};
static const struct JadeQuestCond sQ24_S2_Ok[] = {{JQC_VAR, 1, VAR_TRICK_HOUSE_LEVEL, 3}};
static const struct JadeQuestCond sQ24_S3_Ok[] = {{JQC_VAR, 1, VAR_TRICK_HOUSE_LEVEL, 4}};
static const struct JadeQuestCond sQ24_S4_Ok[] = {{JQC_VAR, 1, VAR_TRICK_HOUSE_LEVEL, 5}};
static const struct JadeQuestCond sQ24_S5_Ok[] = {{JQC_VAR, 1, VAR_TRICK_HOUSE_LEVEL, 6}};
static const struct JadeQuestCond sQ24_S6_Ok[] = {{JQC_VAR, 1, VAR_TRICK_HOUSE_LEVEL, 7}};
static const struct JadeQuestCond sQ24_S7_Ok[] = {{JQC_VAR, 1, VAR_TRICK_HOUSE_LEVEL, 8}};
static const struct JadeQuestStage sQ24_Stages[] =
{
    {COMPOUND_STRING("Solve Trick House puzzle 1"), {sQ24_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
    {COMPOUND_STRING("Solve Trick House puzzle 2"), {sQ24_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
    {COMPOUND_STRING("Solve Trick House puzzle 3"), {sQ24_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
    {COMPOUND_STRING("Solve Trick House puzzle 4"), {sQ24_S3_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
    {COMPOUND_STRING("Solve Trick House puzzle 5"), {sQ24_S4_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
    {COMPOUND_STRING("Solve Trick House puzzle 6"), {sQ24_S5_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
    {COMPOUND_STRING("Solve Trick House puzzle 7"), {sQ24_S6_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
    {COMPOUND_STRING("Solve Trick House puzzle 8"), {sQ24_S7_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_110},
};
static const struct JadeQuestReward sQ24_Items[] = {{ITEM_RARE_CANDY, 1}, {ITEM_TIMER_BALL, 1}, {ITEM_HARD_STONE, 1}, {ITEM_SMOKE_BALL, 1}, {ITEM_TM_TAUNT, 1}, {ITEM_MAGNET, 1}, {ITEM_PP_MAX, 1}};

static const struct JadeQuestCond sQ25_S0_Ok[] = {{JQC_FLAG, 0, FLAG_DEFEATED_SEASHORE_HOUSE, 1}};
static const struct JadeQuestCond sQ25_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_6_SODA_POP, 1}};
static const struct JadeQuestStage sQ25_Stages[] =
{
    {COMPOUND_STRING("Beat the three trainers"), {sQ25_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_109},
    {COMPOUND_STRING("Talk to the owner"), {sQ25_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_109},
};
static const struct JadeQuestReward sQ25_Items[] = {{ITEM_SODA_POP, 6}};

static const struct JadeQuestCond sQ26_S0_Ok[] = {{JQC_FLAG, 0, FLAG_WINGULL_DELIVERED_MAIL, 1}};
static const struct JadeQuestCond sQ26_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_MENTAL_HERB, 1}};
static const struct JadeQuestStage sQ26_Stages[] =
{
    {COMPOUND_STRING("Find the Wingull in Mossdeep"), {sQ26_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MOSSDEEP_CITY},
    {COMPOUND_STRING("Tell the boy in Fortree"), {sQ26_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
};
static const struct JadeQuestReward sQ26_Items[] = {{ITEM_MENTAL_HERB, 1}};

static const struct JadeQuestCond sQ27_S0_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_COIN_CASE, 1}};
static const struct JadeQuestStage sQ27_Stages[] =
{
    {COMPOUND_STRING("Bring her a Harbor Mail"), {sQ27_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAUVILLE_CITY},
};
static const struct JadeQuestReward sQ27_Items[] = {{ITEM_COIN_CASE, 1}};

static const struct JadeQuestCond sQ28_S0_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_TM_GIGA_DRAIN, 1}};
static const struct JadeQuestStage sQ28_Stages[] =
{
    {COMPOUND_STRING("Show her a Grass-type Pokémon in your party"), {sQ28_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_123},
};
static const struct JadeQuestReward sQ28_Items[] = {{ITEM_TM_GIGA_DRAIN, 1}};

static const struct JadeQuestCond sQ29_S0_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_RED_SCARF, 1}};
static const struct JadeQuestCond sQ29_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_BLUE_SCARF, 1}};
static const struct JadeQuestCond sQ29_S2_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_PINK_SCARF, 1}};
static const struct JadeQuestCond sQ29_S3_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_GREEN_SCARF, 1}};
static const struct JadeQuestCond sQ29_S4_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_YELLOW_SCARF, 1}};
static const struct JadeQuestCond sQ29_S5_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_SOOTHE_BELL, 1}};
static const struct JadeQuestStage sQ29_Stages[] =
{
    {COMPOUND_STRING("Show a Pokémon with high Cool condition"), {sQ29_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
    {COMPOUND_STRING("Show a Pokémon with high Beauty condition"), {sQ29_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
    {COMPOUND_STRING("Show a Pokémon with high Cute condition"), {sQ29_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
    {COMPOUND_STRING("Show a Pokémon with high Smart condition"), {sQ29_S3_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
    {COMPOUND_STRING("Show a Pokémon with high Tough condition"), {sQ29_S4_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
    {COMPOUND_STRING("Show the woman a Pokémon that loves you"), {sQ29_S5_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
};
static const struct JadeQuestReward sQ29_Items[] = {{ITEM_RED_SCARF, 1}, {ITEM_BLUE_SCARF, 1}, {ITEM_PINK_SCARF, 1}, {ITEM_GREEN_SCARF, 1}, {ITEM_YELLOW_SCARF, 1}, {ITEM_SOOTHE_BELL, 1}};

static const struct JadeQuestCond sQ30_S0_Ok[] = {{JQC_HAS_ITEM, 0, ITEM_SHOAL_SALT, 4}};
static const struct JadeQuestCond sQ30_S1_Ok[] = {{JQC_HAS_ITEM, 0, ITEM_SHOAL_SHELL, 4}};
static const struct JadeQuestCond sQ30_S2_Ok[] = {{JQC_HAS_ITEM, 0, ITEM_SHELL_BELL, 1}};
static const struct JadeQuestStage sQ30_Stages[] =
{
    {COMPOUND_STRING("Collect 4 Shoal Salt"), {sQ30_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SHOAL_CAVE},
    {COMPOUND_STRING("Collect 4 Shoal Shells"), {sQ30_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SHOAL_CAVE},
    {COMPOUND_STRING("Bring them to the old man"), {sQ30_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SHOAL_CAVE},
};
static const struct JadeQuestReward sQ30_Items[] = {{ITEM_SHELL_BELL, 1}};

static const struct JadeQuestCond sQ31_S0_Ok[] = {{JQC_FLAG, 0, FLAG_COOL_PAINTING_MADE, 1}};
static const struct JadeQuestCond sQ31_S1_Ok[] = {{JQC_FLAG, 0, FLAG_BEAUTY_PAINTING_MADE, 1}};
static const struct JadeQuestCond sQ31_S2_Ok[] = {{JQC_FLAG, 0, FLAG_CUTE_PAINTING_MADE, 1}};
static const struct JadeQuestCond sQ31_S3_Ok[] = {{JQC_FLAG, 0, FLAG_SMART_PAINTING_MADE, 1}};
static const struct JadeQuestCond sQ31_S4_Ok[] = {{JQC_FLAG, 0, FLAG_TOUGH_PAINTING_MADE, 1}};
static const struct JadeQuestCond sQ31_S5_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_GLASS_ORNAMENT, 1}};
static const struct JadeQuestStage sQ31_Stages[] =
{
    {COMPOUND_STRING("Win a Master Rank Cool contest"), {sQ31_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
    {COMPOUND_STRING("Win a Master Rank Beauty contest"), {sQ31_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
    {COMPOUND_STRING("Win a Master Rank Cute contest"), {sQ31_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
    {COMPOUND_STRING("Win a Master Rank Smart contest"), {sQ31_S3_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
    {COMPOUND_STRING("Win a Master Rank Tough contest"), {sQ31_S4_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
    {COMPOUND_STRING("Visit the museum curator"), {sQ31_S5_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
};
static const struct JadeQuestReward sQ31_Items[] = {{ITEM_POKEBLOCK_CASE, 1}};

static const struct JadeQuestCond sQ32_Unlock[] = {{JQC_FLAG, 0, FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_2_SCANNER, 1}};
static const struct JadeQuestCond sQ32_S0_Ok[] = {{JQC_FLAG, 0, FLAG_EXCHANGED_SCANNER, 1}};
static const struct JadeQuestStage sQ32_Stages[] =
{
    {COMPOUND_STRING("Give it to Capt. Stern at Slateport Harbor"), {sQ32_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
};

static const struct JadeQuestCond sQ33_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_POKEDEX_GET, 1}};
static const struct JadeQuestCond sQ33_S0_Ok[] = {{JQC_CHECK, 0, JQCHECK_HOENN_DEX, 0}};
static const struct JadeQuestCond sQ33_S1_Ok[] = {{JQC_NEVER, 0, 0, 0}};
static const struct JadeQuestStage sQ33_Stages[] =
{
    {COMPOUND_STRING("Catch all the Hoenn Pokémon"), {sQ33_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
    {COMPOUND_STRING("Visit the game designer in Lilycove's Cove Lily Motel"), {sQ33_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
};

static const struct JadeQuestCond sQ34_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}};
static const struct JadeQuestCond sQ34_S0_Ok[] = {{JQC_FLAG, 0, FLAG_DEFEATED_KYOGRE, 1}, {JQC_DEX_CAUGHT, 0, SPECIES_KYOGRE, 0}};
static const struct JadeQuestCond sQ34_S1_Ok[] = {{JQC_FLAG, 0, FLAG_DEFEATED_GROUDON, 1}, {JQC_DEX_CAUGHT, 0, SPECIES_GROUDON, 0}};
static const struct JadeQuestStage sQ34_Stages[] =
{
    {COMPOUND_STRING("Find Kyogre in the Marine Cave"), {sQ34_S0_Ok, 2, TRUE}, {NULL, 0, FALSE}, MAPSEC_MARINE_CAVE},
    {COMPOUND_STRING("Find Groudon in the Terra Cave"), {sQ34_S1_Ok, 2, TRUE}, {NULL, 0, FALSE}, MAPSEC_TERRA_CAVE},
};

static const struct JadeQuestCond sQ35_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}};
static const struct JadeQuestCond sQ35_S0_Ok[] = {{JQC_ON_MAP, 0, MAP_BATTLE_FRONTIER_SCOTTS_HOUSE, 0}};
static const struct JadeQuestCond sQ35_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_SILVER_SHIELD, 1}};
static const struct JadeQuestCond sQ35_S2_Ok[] = {{JQC_FLAG, 0, FLAG_RECEIVED_GOLD_SHIELD, 1}};
static const struct JadeQuestStage sQ35_Stages[] =
{
    {COMPOUND_STRING("Visit Scott at the Battle Frontier"), {sQ35_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_BATTLE_FRONTIER},
    {COMPOUND_STRING("Earn all seven silver symbols"), {sQ35_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_BATTLE_FRONTIER},
    {COMPOUND_STRING("Earn all seven gold symbols"), {sQ35_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_BATTLE_FRONTIER},
};
static const struct JadeQuestReward sQ35_Items[] = {{ITEM_LANSAT_BERRY, 1}, {ITEM_STARF_BERRY, 1}};

static const struct JadeQuestCond sQ36_S0_Ok[] = {{JQC_HAS_MON, 1, SPECIES_RALTS, 0}};
static const struct JadeQuestCond sQ36_S1_Ok[] = {{JQC_FLAG, 0, FLAG_RUSTBORO_NPC_TRADE_COMPLETED, 1}};
static const struct JadeQuestStage sQ36_Stages[] =
{
    {COMPOUND_STRING("Catch a Ralts"), {sQ36_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
    {COMPOUND_STRING("Make the trade"), {sQ36_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
};

static const struct JadeQuestCond sQ37_S0_Ok[] = {{JQC_HAS_MON, 1, SPECIES_VOLBEAT, 0}};
static const struct JadeQuestCond sQ37_S1_Ok[] = {{JQC_FLAG, 0, FLAG_FORTREE_NPC_TRADE_COMPLETED, 1}};
static const struct JadeQuestStage sQ37_Stages[] =
{
    {COMPOUND_STRING("Catch a Volbeat"), {sQ37_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
    {COMPOUND_STRING("Make the trade"), {sQ37_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
};

static const struct JadeQuestCond sQ38_S0_Ok[] = {{JQC_HAS_MON, 1, SPECIES_BAGON, 0}};
static const struct JadeQuestCond sQ38_S1_Ok[] = {{JQC_FLAG, 0, FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED, 1}};
static const struct JadeQuestStage sQ38_Stages[] =
{
    {COMPOUND_STRING("Catch a Bagon"), {sQ38_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
    {COMPOUND_STRING("Make the trade"), {sQ38_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_PACIFIDLOG_TOWN},
};

static const struct JadeQuestCond sQ39_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}};
static const struct JadeQuestCond sQ39_S0_Ok[] = {{JQC_HAS_MON, 1, SPECIES_SKITTY, 0}};
static const struct JadeQuestCond sQ39_S1_Ok[] = {{JQC_FLAG, 0, FLAG_BATTLE_FRONTIER_TRADE_DONE, 1}};
static const struct JadeQuestStage sQ39_Stages[] =
{
    {COMPOUND_STRING("Catch a Skitty"), {sQ39_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
    {COMPOUND_STRING("Make the trade"), {sQ39_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_BATTLE_FRONTIER},
};

static const struct JadeQuestCond sQ40_S0_Ok[] = {{JQC_VAR, 1, VAR_GLASS_WORKSHOP_STATE, 10}};
static const struct JadeQuestStage sQ40_Stages[] =
{
    {COMPOUND_STRING("Collect ash and trade it for glass"), {sQ40_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_113},
};

static const struct JadeQuestCond sQ41_S0_Ok[] = {{JQC_CHECK, 0, JQCHECK_LOTAD_RECORD, 0}};
static const struct JadeQuestCond sQ41_S1_Ok[] = {{JQC_CHECK, 0, JQCHECK_SEEDOT_RECORD, 0}};
static const struct JadeQuestStage sQ41_Stages[] =
{
    {COMPOUND_STRING("Show a Lotad bigger than the record"), {sQ41_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
    {COMPOUND_STRING("Show a Seedot bigger than the record"), {sQ41_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
};
static const struct JadeQuestReward sQ41_Items[] = {{ITEM_ELIXIR, 2}};

static const struct JadeQuestCond sQ42_S0_Ok[] = {{JQC_CHECK, 0, JQCHECK_FAVOR_LADY, 0}};
static const struct JadeQuestStage sQ42_Stages[] =
{
    {COMPOUND_STRING("Bring her an item she likes"), {sQ42_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
};

static const struct JadeQuestCond sQ43_Unlock[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 1}};
static const struct JadeQuestCond sQ43_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 4}};
static const struct JadeQuestStage sQ43_Stages[] =
{
    {COMPOUND_STRING("Chase the thief from Route 102 to Petalburg Woods"), {sQ43_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_WOODS},
};

static const struct JadeQuestCond sQ44_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}};
static const struct JadeQuestCond sQ44_S0_Ok[] = {{JQC_CHAMPION, 0, 0, 1}};
static const struct JadeQuestStage sQ44_Stages[] =
{
    {COMPOUND_STRING("Hold the champion title"), {sQ44_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestCond sQ45_Unlock[] = {{JQC_ON_MAP, 0, MAP_SEALED_CHAMBER_OUTER_ROOM, 0}};
static const struct JadeQuestCond sQ45_S0_Ok[] = {{JQC_FLAG, 0, FLAG_REGI_DOORS_OPENED, 1}};
static const struct JadeQuestCond sQ45_S1_Ok[] = {{JQC_FLAG, 0, FLAG_SYS_REGIROCK_PUZZLE_COMPLETED, 1}};
static const struct JadeQuestCond sQ45_S2_Ok[] = {{JQC_FLAG, 0, FLAG_SYS_BRAILLE_REGICE_COMPLETED, 1}};
static const struct JadeQuestCond sQ45_S3_Ok[] = {{JQC_FLAG, 0, FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED, 1}};
static const struct JadeQuestStage sQ45_Stages[] =
{
    {COMPOUND_STRING("Open the doors in the Sealed Chamber"), {sQ45_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SEALED_CHAMBER},
    {COMPOUND_STRING("Solve the Desert Ruins puzzle"), {sQ45_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_DESERT_RUINS},
    {COMPOUND_STRING("Solve the Island Cave puzzle"), {sQ45_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ISLAND_CAVE},
    {COMPOUND_STRING("Solve the Ancient Tomb puzzle"), {sQ45_S3_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ANCIENT_TOMB},
};

static const struct JadeQuestStage sQ46_Stages[] =
{
    {COMPOUND_STRING("Show the fisherman a MAGIKARP bigger than his"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_DEWFORD_TOWN},
};
static const struct JadeQuestReward sQ46_Items[] = {{ITEM_GYARADOSITE, 1}};

static const struct JadeQuestCond sQ47_Unlock[] = {{JQC_BADGES, 1, 0, 4}, {JQC_VAR, 1, VAR_JADE_HOT_DELIVERY_STEPS, 200}};
static const struct JadeQuestStage sQ47_Stages[] =
{
    {COMPOUND_STRING("Give the Day-Care man a POKéMON with MAGMA ARMOR or FLAME BODY"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_117},
};
static const struct JadeQuestReward sQ47_Items[] = {{ITEM_INCUBATOR, 1}};

static const struct JadeQuestCond sQ48_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ48_S0_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_GENGARITE, 1}};
static const struct JadeQuestCond sQ48_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_BANETTITE, 1}};
static const struct JadeQuestCond sQ48_S2_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_CHIMECHITE, 1}};
static const struct JadeQuestStage sQ48_Stages[] =
{
    {COMPOUND_STRING("Find GENGARITE on MT. PYRE's slopes"), {sQ48_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_PYRE},
    {COMPOUND_STRING("Find BANETTITE among MT. PYRE's graves"), {sQ48_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_PYRE},
    {COMPOUND_STRING("Find CHIMECHITE at MT. PYRE's summit"), {sQ48_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_PYRE},
};

static const struct JadeQuestCond sQ49_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ49_S0_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_ABSOLITE, 1}};
static const struct JadeQuestCond sQ49_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_ABSOLITE_Z, 1}};
static const struct JadeQuestCond sQ49_S2_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_CAMERUPTITE, 1}};
static const struct JadeQuestCond sQ49_S3_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_GLALITITE, 1}};
static const struct JadeQuestCond sQ49_S4_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_FROSLASSITE, 1}};
static const struct JadeQuestStage sQ49_Stages[] =
{
    {COMPOUND_STRING("Find ABSOLITE in ROUTE 120's rain"), {sQ49_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_120},
    {COMPOUND_STRING("Find ABSOLITE Z north of the INSTITUTE"), {sQ49_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_119},
    {COMPOUND_STRING("Find CAMERUPTITE in JAGGED PASS"), {sQ49_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_JAGGED_PASS},
    {COMPOUND_STRING("Find GLALITITE in SHOAL CAVE's ice"), {sQ49_S3_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SHOAL_CAVE},
    {COMPOUND_STRING("Find FROSLASSITE deep in SHOAL CAVE"), {sQ49_S4_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SHOAL_CAVE},
};

static const struct JadeQuestCond sQ50_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ50_S0_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_VICTREEBELITE, 1}};
static const struct JadeQuestCond sQ50_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_PINSIRITE, 1}};
static const struct JadeQuestCond sQ50_S2_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_HERACRONITE, 1}};
static const struct JadeQuestCond sQ50_S3_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_KANGASKHANITE, 1}};
static const struct JadeQuestCond sQ50_S4_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_BEEDRILLITE, 1}};
static const struct JadeQuestStage sQ50_Stages[] =
{
    {COMPOUND_STRING("Find VICTREEBELITE, SAFARI northwest"), {sQ50_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SAFARI_ZONE},
    {COMPOUND_STRING("Find PINSIRITE, SAFARI north"), {sQ50_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SAFARI_ZONE},
    {COMPOUND_STRING("Find HERACRONITE, SAFARI northeast"), {sQ50_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SAFARI_ZONE},
    {COMPOUND_STRING("Find KANGASKHANITE, SAFARI southwest"), {sQ50_S3_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SAFARI_ZONE},
    {COMPOUND_STRING("Find BEEDRILLITE, SAFARI southeast"), {sQ50_S4_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SAFARI_ZONE},
};

static const struct JadeQuestCond sQ51_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ51_S0_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_SLOWBRONITE, 1}};
static const struct JadeQuestCond sQ51_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_STARMINITE, 1}};
static const struct JadeQuestCond sQ51_S2_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_SHARPEDONITE, 1}};
static const struct JadeQuestStage sQ51_Stages[] =
{
    {COMPOUND_STRING("Find SLOWBRONITE, ROUTE 124 sandbar"), {sQ51_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_124},
    {COMPOUND_STRING("Find STARMINITE on ROUTE 127's shore"), {sQ51_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_127},
    {COMPOUND_STRING("Find SHARPEDONITE on ROUTE 133's beach"), {sQ51_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_133},
};

static const struct JadeQuestCond sQ52_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ52_S0_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_MANECTITE, 1}};
static const struct JadeQuestCond sQ52_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_AMPHAROSITE, 1}};
static const struct JadeQuestCond sQ52_S2_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_RAICHUNITE_X, 1}};
static const struct JadeQuestCond sQ52_S3_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_RAICHUNITE_Y, 1}};
static const struct JadeQuestStage sQ52_Stages[] =
{
    {COMPOUND_STRING("Find MANECTITE in NEW MAUVILLE"), {sQ52_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NEW_MAUVILLE},
    {COMPOUND_STRING("Find AMPHAROSITE in NEW MAUVILLE"), {sQ52_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NEW_MAUVILLE},
    {COMPOUND_STRING("Find RAICHUNITE X by the generator"), {sQ52_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NEW_MAUVILLE},
    {COMPOUND_STRING("Find RAICHUNITE Y in the storerooms"), {sQ52_S3_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NEW_MAUVILLE},
};

static const struct JadeQuestCond sQ53_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ53_S0_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_PIDGEOTITE, 1}};
static const struct JadeQuestCond sQ53_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_SKARMORITE, 1}};
static const struct JadeQuestStage sQ53_Stages[] =
{
    {COMPOUND_STRING("Find PIDGEOTITE in FORTREE's treetops"), {sQ53_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
    {COMPOUND_STRING("Find SKARMORITE on ROUTE 119's cliffs"), {sQ53_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_119},
};

static const struct JadeQuestCond sQ54_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ54_S0_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_AERODACTYLITE, 1}};
static const struct JadeQuestCond sQ54_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_HOUNDOOMINITE, 1}};
static const struct JadeQuestCond sQ54_S2_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_TYRANITARITE, 1}};
static const struct JadeQuestStage sQ54_Stages[] =
{
    {COMPOUND_STRING("Find AERODACTYLITE in ROUTE 111's sand"), {sQ54_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
    {COMPOUND_STRING("Find HOUNDOOMINITE in ROUTE 111's sand"), {sQ54_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
    {COMPOUND_STRING("Find TYRANITARITE in DESERT UNDERPASS"), {sQ54_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_DESERT_UNDERPASS},
};

static const struct JadeQuestCond sQ55_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ55_S0_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_ALAKAZITE, 1}};
static const struct JadeQuestCond sQ55_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_MEDICHAMITE, 1}};
static const struct JadeQuestCond sQ55_S2_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_GALLADITE, 1}};
static const struct JadeQuestStage sQ55_Stages[] =
{
    {COMPOUND_STRING("Find ALAKAZITE in SOOTOPOLIS CITY"), {sQ55_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
    {COMPOUND_STRING("Find MEDICHAMITE in SOOTOPOLIS CITY"), {sQ55_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
    {COMPOUND_STRING("Find GALLADITE in the CAVE OF ORIGIN"), {sQ55_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_CAVE_OF_ORIGIN},
};

static const struct JadeQuestCond sQ56_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ56_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_MEGA_MET_TRAVELLER, 1}};
static const struct JadeQuestCond sQ56_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_VENUSAURITE, 1}, {JQC_HAS_ITEM, 1, ITEM_CHARIZARDITE_X, 1}, {JQC_HAS_ITEM, 1, ITEM_CHARIZARDITE_Y, 1}, {JQC_HAS_ITEM, 1, ITEM_BLASTOISINITE, 1}, {JQC_HAS_ITEM, 1, ITEM_MEGANIUMITE, 1}, {JQC_HAS_ITEM, 1, ITEM_FERALIGITE, 1}};
static const struct JadeQuestStage sQ56_Stages[] =
{
    {COMPOUND_STRING("Talk to the traveller at the LEAGUE"), {sQ56_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_EVER_GRANDE_CITY},
    {COMPOUND_STRING("Show him the POKéMON he asks for"), {sQ56_S1_Ok, 6, FALSE}, {NULL, 0, FALSE}, MAPSEC_EVER_GRANDE_CITY},
};

static const struct JadeQuestCond sQ57_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ57_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_MEGA_MET_BIRCH, 1}};
static const struct JadeQuestCond sQ57_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_SCEPTILITE, 1}, {JQC_HAS_ITEM, 1, ITEM_BLAZIKENITE, 1}, {JQC_HAS_ITEM, 1, ITEM_SWAMPERTITE, 1}};
static const struct JadeQuestStage sQ57_Stages[] =
{
    {COMPOUND_STRING("Talk to PROF. BIRCH in his lab"), {sQ57_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
    {COMPOUND_STRING("Show PROF. BIRCH what he asks for"), {sQ57_S1_Ok, 3, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
};

static const struct JadeQuestCond sQ58_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ58_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_MEGA_MET_STEVEN, 1}};
static const struct JadeQuestCond sQ58_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_METAGROSSITE, 1}, {JQC_HAS_ITEM, 1, ITEM_AGGRONITE, 1}, {JQC_HAS_ITEM, 1, ITEM_STEELIXITE, 1}, {JQC_HAS_ITEM, 1, ITEM_MAWILITE, 1}, {JQC_HAS_ITEM, 1, ITEM_SABLENITE, 1}, {JQC_HAS_ITEM, 1, ITEM_SCIZORITE, 1}};
static const struct JadeQuestStage sQ58_Stages[] =
{
    {COMPOUND_STRING("Talk to STEVEN deep in METEOR FALLS"), {sQ58_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
    {COMPOUND_STRING("Show STEVEN the POKéMON he asks for"), {sQ58_S1_Ok, 6, FALSE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
};

static const struct JadeQuestCond sQ59_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ59_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_MEGA_MET_ELDER, 1}};
static const struct JadeQuestCond sQ59_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_SALAMENCITE, 1}, {JQC_HAS_ITEM, 1, ITEM_ALTARIANITE, 1}, {JQC_HAS_ITEM, 1, ITEM_DRAGONINITE, 1}};
static const struct JadeQuestStage sQ59_Stages[] =
{
    {COMPOUND_STRING("Talk to the elder in METEOR FALLS"), {sQ59_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
    {COMPOUND_STRING("Show the elder the dragons she wants"), {sQ59_S1_Ok, 3, FALSE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
};

static const struct JadeQuestCond sQ60_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ60_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_MEGA_MET_COZMO, 1}};
static const struct JadeQuestCond sQ60_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_CLEFABLITE, 1}};
static const struct JadeQuestStage sQ60_Stages[] =
{
    {COMPOUND_STRING("Talk to PROF. COZMO in FALLARBOR"), {sQ60_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FALLARBOR_TOWN},
    {COMPOUND_STRING("Show PROF. COZMO a CLEFABLE"), {sQ60_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FALLARBOR_TOWN},
};

static const struct JadeQuestCond sQ61_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_MEGA_RING, 1}};
static const struct JadeQuestCond sQ61_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_MEGA_MET_MR_STONE, 1}};
static const struct JadeQuestCond sQ61_S1_Ok[] = {{JQC_HAS_ITEM, 1, ITEM_LATIASITE, 1}, {JQC_HAS_ITEM, 1, ITEM_LATIOSITE, 1}, {JQC_HAS_ITEM, 1, ITEM_MEWTWONITE_X, 1}, {JQC_HAS_ITEM, 1, ITEM_MEWTWONITE_Y, 1}};
static const struct JadeQuestStage sQ61_Stages[] =
{
    {COMPOUND_STRING("Talk to MR. STONE at DEVON"), {sQ61_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
    {COMPOUND_STRING("Show MR. STONE what he asks for"), {sQ61_S1_Ok, 4, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
};

static const struct JadeQuestStage sQ62_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ63_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ64_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ65_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ66_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ67_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ68_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ69_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ70_Stages[] =
{
    {COMPOUND_STRING("Stop the Rogue POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestStage sQ71_Stages[] =
{
    {COMPOUND_STRING("Go to PETALBURG WOODS"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_104},
    {COMPOUND_STRING("Follow the noise in PETALBURG WOODS"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_WOODS},
    {COMPOUND_STRING("Stop the Rogue VIGOROTH"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_WOODS},
    {COMPOUND_STRING("Tell the SLAKOTH keeper"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_104},
};
static const struct JadeQuestReward sQ71_Items[] = {{ITEM_LEFTOVERS, 1}};

static const struct JadeQuestStage sQ72_Stages[] =
{
    {COMPOUND_STRING("Find out where NURSE JOY went"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
    {COMPOUND_STRING("Get past the NUZLEAF"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_120},
    {COMPOUND_STRING("Follow the NUZLEAF into the great tree"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_120},
    {COMPOUND_STRING("Get through the NUZLEAF"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_120},
    {COMPOUND_STRING("Stop the Rogue SHIFTRY"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_120},
    {COMPOUND_STRING("Back at the POKéMON CENTER"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
};
static const struct JadeQuestReward sQ72_Items[] = {{ITEM_LEAF_STONE, 1}, {ITEM_LUM_BERRY, 3}};

static const struct JadeQuestStage sQ73_Stages[] =
{
    {COMPOUND_STRING("Hear what the treehouse couple are worried about"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
    {COMPOUND_STRING("Follow the couple onto ROUTE 120"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_120},
    {COMPOUND_STRING("Catch up with the couple in the storm"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_120},
    {COMPOUND_STRING("Go to the couple's treehouse"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
};
static const struct JadeQuestReward sQ73_Items[] = {{ITEM_SCOPE_LENS, 1}};

static const struct JadeQuestStage sQ74_Stages[] =
{
    {COMPOUND_STRING("Visit the old TREECKO in its house"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_TREECKO_VILLAGE},
    {COMPOUND_STRING("Read the small TREECKO's tail in the jungle"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_LILYCOVE_JUNGLE},
    {COMPOUND_STRING("Follow the small TREECKO into the fog"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_LILYCOVE_JUNGLE},
    {COMPOUND_STRING("Find the CASTFORM at the forest lake"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_LILYCOVE_JUNGLE},
    {COMPOUND_STRING("Return to TREECKO VILLAGE"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_TREECKO_VILLAGE},
};

static const struct JadeQuestCond sQ75_Unlock[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 5}};
static const struct JadeQuestCond sQ75_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 6}};
static const struct JadeQuestStage sQ75_Stages[] =
{
    {COMPOUND_STRING("Face the raging KADABRA in GRANITE CAVE"), {sQ75_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_GRANITE_CAVE},
};

static const struct JadeQuestCond sQ76_Unlock[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 7}};
static const struct JadeQuestCond sQ76_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 7}};
static const struct JadeQuestStage sQ76_Stages[] =
{
    {COMPOUND_STRING("Free ZORUA on SLATEPORT's pier"), {sQ76_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
};

static const struct JadeQuestCond sQ77_Unlock[] = {{JQC_VAR, 0, VAR_JADE_ROGUE_ZORUA, 8}, {JQC_VAR, 0, VAR_JADE_ROGUE_ZORUA, 9}, {JQC_FLAG, 0, FLAG_JADE_METEOR_STAR_PIECE, 1}};
static const struct JadeQuestCond sQ77_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 8}, {JQC_FLAG, 0, FLAG_JADE_METEOR_STAR_PIECE, 1}};
static const struct JadeQuestStage sQ77_Stages[] =
{
    {COMPOUND_STRING("Talk to the second PROF. COZMO"), {sQ77_S0_Ok, 2, TRUE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
};
static const struct JadeQuestReward sQ77_Items[] = {{ITEM_STAR_PIECE, 1}};

static const struct JadeQuestCond sQ78_Unlock[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 10}};
static const struct JadeQuestCond sQ78_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 10}};
static const struct JadeQuestStage sQ78_Stages[] =
{
    {COMPOUND_STRING("Get through the WEATHER INSTITUTE"), {sQ78_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_119},
};

static const struct JadeQuestCond sQ79_Unlock[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 11}};
static const struct JadeQuestCond sQ79_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 11}};
static const struct JadeQuestStage sQ79_Stages[] =
{
    {COMPOUND_STRING("Beat TABITHA in a fair fight"), {sQ79_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAGMA_HIDEOUT},
};

static const struct JadeQuestCond sQ80_Unlock[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 12}};
static const struct JadeQuestCond sQ80_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 12}};
static const struct JadeQuestStage sQ80_Stages[] =
{
    {COMPOUND_STRING("Wake RAYQUAZA at the top of SKY PILLAR"), {sQ80_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SKY_PILLAR},
};

static const struct JadeQuestCond sQ81_Unlock[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 13}};
static const struct JadeQuestCond sQ81_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_ROGUE_ZORUA, 14}};
static const struct JadeQuestStage sQ81_Stages[] =
{
    {COMPOUND_STRING("Find ZORUA by SOOTOPOLIS's POKéMON CENTER"), {sQ81_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
};
static const struct JadeQuestReward sQ81_Items[] = {{ITEM_CONDENSED_WILL, 1}};

static const struct JadeQuestCond sQ82_Unlock[] = {{JQC_VAR, 1, VAR_JADE_THETA, 1}};
static const struct JadeQuestCond sQ82_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_THETA, 2}};
static const struct JadeQuestCond sQ82_S1_Ok[] = {{JQC_HAS_ITEM, 0, ITEM_METEOR_SAMPLE, 1}, {JQC_VAR, 1, VAR_JADE_THETA, 4}};
static const struct JadeQuestCond sQ82_S2_Ok[] = {{JQC_VAR, 1, VAR_JADE_THETA, 4}};
static const struct JadeQuestStage sQ82_Stages[] =
{
    {COMPOUND_STRING("Meet PROF. COZMO in METEOR FALLS"), {sQ82_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
    {COMPOUND_STRING("Find the last sample behind the waterfall"), {sQ82_S1_Ok, 2, TRUE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
    {COMPOUND_STRING("Bring the sample to PROF. COZMO"), {sQ82_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
};

static const struct JadeQuestCond sQ83_Unlock[] = {{JQC_VAR, 1, VAR_JADE_THETA, 4}};
static const struct JadeQuestCond sQ83_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_THETA, 5}};
static const struct JadeQuestCond sQ83_S1_Ok[] = {{JQC_VAR, 1, VAR_JADE_THETA, 6}};
static const struct JadeQuestCond sQ83_S2_Ok[] = {{JQC_VAR, 1, VAR_JADE_THETA, 7}};
static const struct JadeQuestStage sQ83_Stages[] =
{
    {COMPOUND_STRING("Take the sample to the SPACE CENTER"), {sQ83_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MOSSDEEP_CITY},
    {COMPOUND_STRING("Wait for the SPACE CENTER's call"), {sQ83_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
    {COMPOUND_STRING("Hurry back to the SPACE CENTER"), {sQ83_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MOSSDEEP_CITY},
};
static const struct JadeQuestReward sQ83_Items[] = {{ITEM_SPACE_SUIT, 1}};

static const struct JadeQuestCond sQ84_Unlock[] = {{JQC_VAR, 1, VAR_JADE_THETA, 7}};
static const struct JadeQuestCond sQ84_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_THETA, 8}};
static const struct JadeQuestCond sQ84_S1_Ok[] = {{JQC_VAR, 1, VAR_JADE_THETA, 9}};
static const struct JadeQuestStage sQ84_Stages[] =
{
    {COMPOUND_STRING("Meet ZINNIA at the top of SKY PILLAR"), {sQ84_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SKY_PILLAR},
    {COMPOUND_STRING("Ride with RAYQUAZA and stop the meteor"), {sQ84_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};
static const struct JadeQuestReward sQ84_Items[] = {{ITEM_MEGA_RING, 1}, {ITEM_MASTER_BALL, 1}};

static const struct JadeQuestCond sQ85_Unlock[] = {{JQC_VAR, 1, VAR_JADE_THETA, 10}};
static const struct JadeQuestCond sQ85_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_THETA, 11}};
static const struct JadeQuestStage sQ85_Stages[] =
{
    {COMPOUND_STRING("Answer the call at the top of SKY PILLAR"), {sQ85_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SKY_PILLAR},
};

static const struct JadeQuestStage sQ86_Stages[] =
{
    {COMPOUND_STRING("Find the other players in OLDALE TOWN"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_OLDALE_TOWN},
    {COMPOUND_STRING("Go back to the hiding boy"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_101},
};
static const struct JadeQuestReward sQ86_Items[] = {{ITEM_SMOKE_BALL, 1}};

static const struct JadeQuestStage sQ87_Stages[] =
{
    {COMPOUND_STRING("Show her a LOTAD (page 1)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a MARILL (page 2)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a SURSKIT (page 3)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a WINGULL (page 4)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a GOLDEEN (page 5)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a MAGIKARP (page 6)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a CORPHISH (page 7)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a BARBOACH (page 8)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a TENTACOOL (page 9)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a WAILMER (page 10)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a CLAMPERL (page 11)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Show her a LUVDISC (page 12)"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
};
static const struct JadeQuestReward sQ87_Items[] = {{ITEM_NET_BALL, 6}, {ITEM_DIVE_BALL, 6}};

static const struct JadeQuestStage sQ88_Stages[] =
{
    {COMPOUND_STRING("Follow the trail of stones on ROUTE 116"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_116},
    {COMPOUND_STRING("Find what leaves the stones"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_116},
    {COMPOUND_STRING("Tell the engineer in RUSTBORO"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
    {COMPOUND_STRING("Collect the polished stone after the 5th Badge"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
};

static const struct JadeQuestStage sQ89_Stages[] =
{
    {COMPOUND_STRING("Find the 3 bottles on the beaches"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_DEWFORD_TOWN},
    {COMPOUND_STRING("Bring the letters to the old woman"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
    {COMPOUND_STRING("Find her brother in PACIFIDLOG TOWN"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PACIFIDLOG_TOWN},
    {COMPOUND_STRING("Bring LETTER No. 5 to SLATEPORT"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
};
static const struct JadeQuestReward sQ89_Items[] = {{ITEM_MYSTIC_WATER, 1}, {ITEM_RARE_CANDY, 3}};

static const struct JadeQuestStage sQ90_Stages[] =
{
    {COMPOUND_STRING("Watch the bay from the islet at night"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_118},
    {COMPOUND_STRING("Search the hidden channel"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_118},
    {COMPOUND_STRING("Tell the hermit"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAUVILLE_CITY},
};
static const struct JadeQuestReward sQ90_Items[] = {{ITEM_SPLASH_PLATE, 1}};

static const struct JadeQuestCond sQ91_Unlock[] = {{JQC_CHECK, 0, JQCHECK_THREE_REGIS, 0}};
static const struct JadeQuestCond sQ91_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_ATLAS_CAVE_OPEN, 1}};
static const struct JadeQuestCond sQ91_S2_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_ATLAS_WALL_OPEN, 1}};
static const struct JadeQuestCond sQ91_S3_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_DEFEATED_REGIGIGAS, 1}};
static const struct JadeQuestStage sQ91_Stages[] =
{
    {COMPOUND_STRING("Find the island no road reaches"), {sQ91_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_PACIFIDLOG_LILYCOVE_ROCK},
    {COMPOUND_STRING("Read the wall in the cave"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ATLAS_LAIR},
    {COMPOUND_STRING("Bring the three REGIS, and three who have fallen"), {sQ91_S2_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ATLAS_LAIR},
    {COMPOUND_STRING("Face REGIGIGAS"), {sQ91_S3_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ATLAS_LAIR},
};

static const struct JadeQuestCond sQ92_Unlock[] = {{JQC_FLAG, 0, FLAG_JADE_HEARD_FORGOTTEN_REGIS, 1}};
static const struct JadeQuestCond sQ92_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_STORM_CAVE_FOUND, 1}};
static const struct JadeQuestCond sQ92_S1_Ok[] = {{JQC_CHECK, 0, JQCHECK_FORGOTTEN_REGIS, 0}};
static const struct JadeQuestStage sQ92_Stages[] =
{
    {COMPOUND_STRING("Find the cave in the fast water by SLATEPORT"), {sQ92_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_134},
    {COMPOUND_STRING("Wake the forgotten REGIS"), {sQ92_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_PACIFIDLOG_CAVE},
};

static const struct JadeQuestCond sQ93_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}};
static const struct JadeQuestCond sQ93_S0_Ok[] = {{JQC_CHECK, 0, JQCHECK_THREE_BIRDS, 0}};
static const struct JadeQuestStage sQ93_Stages[] =
{
    {COMPOUND_STRING("Catch ARTICUNO, ZAPDOS and MOLTRES"), {sQ93_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_125},
};

static const struct JadeQuestCond sQ94_Unlock[] = {{JQC_FLAG, 0, FLAG_JADE_LUGIA_STIRRED, 1}};
static const struct JadeQuestCond sQ94_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_LUGIA_SHADOW_SEEN, 1}};
static const struct JadeQuestCond sQ94_S1_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_DEFEATED_LUGIA, 1}};
static const struct JadeQuestStage sQ94_Stages[] =
{
    {COMPOUND_STRING("Dive near SOOTOPOLIS and look for the guardian"), {sQ94_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_UNDERWATER_126},
    {COMPOUND_STRING("Follow the shadow"), {sQ94_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_UNDERWATER_126},
};

static const struct JadeQuestCond sQ95_Unlock[] = {{JQC_CHECK, 0, JQCHECK_THREE_BEASTS, 0}};
static const struct JadeQuestStage sQ95_Stages[] =
{
    {COMPOUND_STRING("Race the POKéFAN to the top of MT. CHIMNEY"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_CHIMNEY},
    {COMPOUND_STRING("Follow him to the summit of MT. PYRE"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_PYRE},
    {COMPOUND_STRING("Stay with him at SKITTY's grave"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_PYRE},
};

static const struct JadeQuestCond sQ96_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}, {JQC_QUEST, 2, QUEST_ROGUE_SHIFTRY, 0}, {JQC_QUEST, 2, QUEST_ABSOL_OMEN, 0}};
static const struct JadeQuestCond sQ96_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_STATIC_19_HIDE, 1}};
static const struct JadeQuestStage sQ96_Stages[] =
{
    {COMPOUND_STRING("Look for the forest's guardian in the CAVE OF ORIGIN"), {sQ96_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_CAVE_OF_ORIGIN},
};

static const struct JadeQuestCond sQ97_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}};
static const struct JadeQuestCond sQ97_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_STATIC_5_HIDE, 1}};
static const struct JadeQuestStage sQ97_Stages[] =
{
    {COMPOUND_STRING("Find the wishing star in METEOR FALLS"), {sQ97_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_METEOR_FALLS},
};

static const struct JadeQuestCond sQ98_Unlock[] = {{JQC_FLAG, 0, FLAG_JADE_SURF_RACE_TRIED, 1}};
static const struct JadeQuestCond sQ98_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_SURF_RACE_WINS, 1}};
static const struct JadeQuestStage sQ98_Stages[] =
{
    {COMPOUND_STRING("Win the SURF RACE once"), {sQ98_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_109},
};
static const struct JadeQuestReward sQ98_Items[] = {{ITEM_MYSTIC_WATER, 1}};

static const struct JadeQuestCond sQ99_Unlock[] = {{JQC_QUEST, 2, QUEST_SURF_RACE_1, 0}};
static const struct JadeQuestCond sQ99_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_SURF_RACE_WINS, 3}};
static const struct JadeQuestStage sQ99_Stages[] =
{
    {COMPOUND_STRING("Win the SURF RACE 3 times"), {sQ99_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_109},
    {COMPOUND_STRING("Collect the CHOICE SCARF with 6 Badges"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_109},
};
static const struct JadeQuestReward sQ99_Items[] = {{ITEM_CHOICE_SCARF, 1}};

static const struct JadeQuestCond sQ100_Unlock[] = {{JQC_QUEST, 2, QUEST_SURF_RACE_3, 0}};
static const struct JadeQuestCond sQ100_S0_Ok[] = {{JQC_VAR, 1, VAR_JADE_SURF_RACE_WINS, 10}};
static const struct JadeQuestStage sQ100_Stages[] =
{
    {COMPOUND_STRING("Win the SURF RACE 10 times"), {sQ100_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_109},
    {COMPOUND_STRING("Collect the 3 LUCKY EGGS with 8 Badges"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_109},
};
static const struct JadeQuestReward sQ100_Items[] = {{ITEM_LUCKY_EGG, 3}};

static const struct JadeQuestCond sQ101_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_RAINBOW_WING, 1}};
static const struct JadeQuestCond sQ101_S0_Ok[] = {{JQC_CHECK, 0, JQCHECK_HO_OH, 0}};
static const struct JadeQuestStage sQ101_Stages[] =
{
    {COMPOUND_STRING("Walk in the rain, then soar over MT. PYRE"), {sQ101_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_PYRE},
};

static const struct JadeQuestCond sQ102_Unlock[] = {{JQC_FLAG, 0, FLAG_CAUGHT_MEW, 1}};
static const struct JadeQuestCond sQ102_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_MIRAGE_MEWTWO_MET, 1}};
static const struct JadeQuestStage sQ102_Stages[] =
{
    {COMPOUND_STRING("Soar to a far island and find the strong presence"), {sQ102_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_NONE},
};

static const struct JadeQuestCond sQ103_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_POKEDEX_GET, 1}};
static const struct JadeQuestCond sQ103_S0_Ok[] = {{JQC_CHECK, 0, JQCHECK_FIELD_NOTES_1, 0}};
static const struct JadeQuestStage sQ103_Stages[] =
{
    {COMPOUND_STRING("See 6 kinds of POKéMON on ROUTES 101-103"), {sQ103_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_102},
    {COMPOUND_STRING("Report to PROF. BIRCH's aide"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
};
static const struct JadeQuestReward sQ103_Items[] = {{ITEM_POKE_BALL, 5}, {ITEM_REPEL, 3}};

static const struct JadeQuestCond sQ104_Unlock[] = {{JQC_QUEST, 2, QUEST_FIELD_NOTES, 0}, {JQC_BADGES, 1, 0, 3}};
static const struct JadeQuestCond sQ104_S0_Ok[] = {{JQC_CHECK, 0, JQCHECK_FIELD_NOTES_2, 0}};
static const struct JadeQuestStage sQ104_Stages[] =
{
    {COMPOUND_STRING("See 4 kinds of POKéMON in the desert or the ash grass"), {sQ104_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
    {COMPOUND_STRING("Report to PROF. BIRCH's aide"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
};
static const struct JadeQuestReward sQ104_Items[] = {{ITEM_EXP_CANDY_M, 2}};

static const struct JadeQuestCond sQ105_Unlock[] = {{JQC_QUEST, 2, QUEST_FIELD_NOTES_2, 0}, {JQC_BADGES, 1, 0, 6}};
static const struct JadeQuestCond sQ105_S0_Ok[] = {{JQC_CHECK, 0, JQCHECK_FIELD_NOTES_3, 0}};
static const struct JadeQuestStage sQ105_Stages[] =
{
    {COMPOUND_STRING("See 5 kinds of POKéMON in the SAFARI ZONE"), {sQ105_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_SAFARI_ZONE},
    {COMPOUND_STRING("Report to PROF. BIRCH's aide"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_LITTLEROOT_TOWN},
};
static const struct JadeQuestReward sQ105_Items[] = {{ITEM_EXP_CANDY_L, 2}};

static const struct JadeQuestCond sQ106_S0_Ok[] = {{JQC_HAS_ITEM, 0, ITEM_TINY_MUSHROOM, 3}};
static const struct JadeQuestStage sQ106_Stages[] =
{
    {COMPOUND_STRING("Find 3 TINY MUSHROOMS on the woods' west side"), {sQ106_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_WOODS},
    {COMPOUND_STRING("Bring them and a SHROOMISH to the mycologist"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_WOODS},
};
static const struct JadeQuestReward sQ106_Items[] = {{ITEM_BIG_MUSHROOM, 1}, {ITEM_CHESTO_BERRY, 3}};

static const struct JadeQuestCond sQ107_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_POKEDEX_GET, 1}};
static const struct JadeQuestCond sQ107_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_PAGE_2, 1}, {JQC_FLAG, 0, FLAG_JADE_P2_PAGE_3, 1}};
static const struct JadeQuestStage sQ107_Stages[] =
{
    {COMPOUND_STRING("Find the other two pages"), {sQ107_S0_Ok, 2, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
    {COMPOUND_STRING("Bring the pages to the student outside the POKéMON SCHOOL"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
};
static const struct JadeQuestReward sQ107_Items[] = {{ITEM_EXP_CANDY_S, 3}};

static const struct JadeQuestStage sQ108_Stages[] =
{
    {COMPOUND_STRING("Show the boys a BEAUTIFLY or a DUSTOX"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_104},
    {COMPOUND_STRING("Show them the other one too"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_104},
};
static const struct JadeQuestReward sQ108_Items[] = {{ITEM_SILVER_POWDER, 1}, {ITEM_HONEY, 3}};

static const struct JadeQuestCond sQ109_Unlock[] = {{JQC_BADGES, 1, 0, 1}};
static const struct JadeQuestCond sQ109_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_GLINT_1, 1}, {JQC_FLAG, 0, FLAG_JADE_P2_GLINT_2, 1}, {JQC_FLAG, 0, FLAG_JADE_P2_GLINT_3, 1}};
static const struct JadeQuestCond sQ109_S1_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_SABLEYE, 1}};
static const struct JadeQuestStage sQ109_Stages[] =
{
    {COMPOUND_STRING("Follow the glints on GRANITE CAVE B1F"), {sQ109_S0_Ok, 3, FALSE}, {NULL, 0, FALSE}, MAPSEC_GRANITE_CAVE},
    {COMPOUND_STRING("Catch or beat the SABLEYE"), {sQ109_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_GRANITE_CAVE},
    {COMPOUND_STRING("Tell the gem collector in DEWFORD"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_DEWFORD_TOWN},
};
static const struct JadeQuestReward sQ109_Items[] = {{ITEM_STAR_PIECE, 1}, {ITEM_NUGGET, 1}};

static const struct JadeQuestStage sQ110_Stages[] =
{
    {COMPOUND_STRING("Bring a WHISMUR, a WINGULL and a ZUBAT"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_116},
};
static const struct JadeQuestReward sQ110_Items[] = {{ITEM_EXP_CANDY_S, 3}};

static const struct JadeQuestCond sQ111_Unlock[] = {{JQC_HAS_ITEM, 0, ITEM_LETTER, 1}};
static const struct JadeQuestCond sQ111_S0_Ok[] = {{JQC_FLAG, 0, FLAG_DELIVERED_STEVEN_LETTER, 1}};
static const struct JadeQuestStage sQ111_Stages[] =
{
    {COMPOUND_STRING("Give STEVEN the fan letter with the LETTER"), {sQ111_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_GRANITE_CAVE},
    {COMPOUND_STRING("Tell DEVON's receptionist"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
};
static const struct JadeQuestReward sQ111_Items[] = {{ITEM_GREAT_BALL, 5}};

static const struct JadeQuestCond sQ112_Unlock[] = {{JQC_QUEST, 2, QUEST_FAN_MAIL, 0}, {JQC_BADGES, 1, 0, 7}};
static const struct JadeQuestStage sQ112_Stages[] =
{
    {COMPOUND_STRING("Visit DEVON's receptionist"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTBORO_CITY},
};
static const struct JadeQuestReward sQ112_Items[] = {{ITEM_RARE_CANDY, 1}, {ITEM_HARD_STONE, 1}};

static const struct JadeQuestCond sQ113_Unlock[] = {{JQC_FLAG, 0, FLAG_RECEIVED_BIKE, 1}};
static const struct JadeQuestCond sQ113_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_PARCEL_DAYCARE, 1}, {JQC_FLAG, 0, FLAG_JADE_P2_PARCEL_VERDANTURF, 1}, {JQC_FLAG, 0, FLAG_JADE_P2_PARCEL_SLATEPORT, 1}};
static const struct JadeQuestCond sQ113_S0_Fail[] = {{JQC_STEPS, 1, 0, 600}};
static const struct JadeQuestStage sQ113_Stages[] =
{
    {COMPOUND_STRING("Deliver the 3 parcels within 600 steps"), {sQ113_S0_Ok, 3, FALSE}, {sQ113_S0_Fail, 1, TRUE}, MAPSEC_ROUTE_117},
    {COMPOUND_STRING("Report to RYDEL"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAUVILLE_CITY},
};
static const struct JadeQuestReward sQ113_Items[] = {{ITEM_EXP_CANDY_M, 2}};

static const struct JadeQuestCond sQ114_Unlock[] = {{JQC_QUEST, 2, QUEST_RYDEL_RUSH, 0}, {JQC_BADGES, 1, 0, 5}};
static const struct JadeQuestCond sQ114_S1_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_PARCEL_FORTREE, 1}};
static const struct JadeQuestCond sQ114_S1_Fail[] = {{JQC_STEPS, 1, 0, 900}};
static const struct JadeQuestStage sQ114_Stages[] =
{
    {COMPOUND_STRING("Pick up the parcel at RYDEL's"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAUVILLE_CITY},
    {COMPOUND_STRING("Deliver it to FORTREE's MART within 900 steps"), {sQ114_S1_Ok, 1, FALSE}, {sQ114_S1_Fail, 1, TRUE}, MAPSEC_FORTREE_CITY},
    {COMPOUND_STRING("Report to RYDEL"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_MAUVILLE_CITY},
};
static const struct JadeQuestReward sQ114_Items[] = {{ITEM_QUICK_CLAW, 1}};

static const struct JadeQuestStage sQ115_Stages[] =
{
    {COMPOUND_STRING("Show her a POKéMON that adores you"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_VERDANTURF_TOWN},
};
static const struct JadeQuestReward sQ115_Items[] = {{ITEM_PECHA_BERRY, 5}};

static const struct JadeQuestCond sQ116_Unlock[] = {{JQC_QUEST, 2, QUEST_FIRST_RIBBON, 0}, {JQC_BADGES, 1, 0, 6}};
static const struct JadeQuestStage sQ116_Stages[] =
{
    {COMPOUND_STRING("Watch her first contest"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
};
static const struct JadeQuestReward sQ116_Items[] = {{ITEM_HEART_SCALE, 2}};

static const struct JadeQuestCond sQ117_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_SPINDA_FOUND, 1}};
static const struct JadeQuestStage sQ117_Stages[] =
{
    {COMPOUND_STRING("Find the SPINDA with her spots"), {sQ117_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_113},
    {COMPOUND_STRING("Tell her"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_113},
};
static const struct JadeQuestReward sQ117_Items[] = {{ITEM_EXP_CANDY_M, 2}, {ITEM_PERSIM_BERRY, 3}};

static const struct JadeQuestCond sQ118_S1_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_EMBER, 1}};
static const struct JadeQuestStage sQ118_Stages[] =
{
    {COMPOUND_STRING("Bring her a CHARCOAL"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_LAVARIDGE_TOWN},
    {COMPOUND_STRING("Find an ember behind FIERY PATH's boulders (STRENGTH)"), {sQ118_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_FIERY_PATH},
    {COMPOUND_STRING("Bring the ember to the old woman"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_LAVARIDGE_TOWN},
};
static const struct JadeQuestReward sQ118_Items[] = {{ITEM_LAVA_COOKIE, 3}, {ITEM_HEAT_ROCK, 1}};

static const struct JadeQuestCond sQ119_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_PHOTO, 1}};
static const struct JadeQuestStage sQ119_Stages[] =
{
    {COMPOUND_STRING("Stand at the crater's edge with a NUMEL"), {sQ119_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_MT_CHIMNEY},
    {COMPOUND_STRING("Bring the photo to the photographer"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_JAGGED_PASS},
};
static const struct JadeQuestReward sQ119_Items[] = {{ITEM_EXP_CANDY_M, 3}};

static const struct JadeQuestCond sQ120_Unlock[] = {{JQC_FLAG, 0, FLAG_RECEIVED_GO_GOGGLES, 1}};
static const struct JadeQuestCond sQ120_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_TRAPINCH, 1}};
static const struct JadeQuestStage sQ120_Stages[] =
{
    {COMPOUND_STRING("Find VIVI in the desert"), {sQ120_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
    {COMPOUND_STRING("Talk to VIVI"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
    {COMPOUND_STRING("Tell VICTORIA"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
};
static const struct JadeQuestReward sQ120_Items[] = {{ITEM_SOFT_SAND, 1}, {ITEM_CHERI_BERRY, 3}};

static const struct JadeQuestCond sQ121_Unlock[] = {{JQC_QUEST, 2, QUEST_SANDSTORM, 0}};
static const struct JadeQuestCond sQ121_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_DIG_SITE_FOSSIL, 1}};
static const struct JadeQuestStage sQ121_Stages[] =
{
    {COMPOUND_STRING("Find the FOSSIL at the back of the dig site"), {sQ121_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
    {COMPOUND_STRING("Show it to the palaeontologist"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
};
static const struct JadeQuestReward sQ121_Items[] = {{ITEM_STAR_PIECE, 1}};

static const struct JadeQuestStage sQ122_Stages[] =
{
    {COMPOUND_STRING("Show the organiser an XL CORPHISH"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_CITY},
};
static const struct JadeQuestReward sQ122_Items[] = {{ITEM_BIG_PEARL, 1}, {ITEM_DIVE_BALL, 5}};

static const struct JadeQuestCond sQ123_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_LOUDRED, 1}};
static const struct JadeQuestStage sQ123_Stages[] =
{
    {COMPOUND_STRING("Find the roar in RUSTURF TUNNEL at night"), {sQ123_S0_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_RUSTURF_TUNNEL},
    {COMPOUND_STRING("Tell the camper in VERDANTURF"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_VERDANTURF_TOWN},
};
static const struct JadeQuestReward sQ123_Items[] = {{ITEM_SILK_SCARF, 1}, {ITEM_CHESTO_BERRY, 3}};

static const struct JadeQuestCond sQ124_Unlock[] = {{JQC_FLAG, 0, FLAG_BADGE05_GET, 1}};
static const struct JadeQuestStage sQ124_Stages[] =
{
    {COMPOUND_STRING("Beat HOLT outside PETALBURG GYM"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_CITY},
};
static const struct JadeQuestReward sQ124_Items[] = {{ITEM_BLACK_BELT, 1}};

static const struct JadeQuestCond sQ125_Unlock[] = {{JQC_QUEST, 2, QUEST_OLD_RIVAL, 0}, {JQC_BADGES, 1, 0, 7}};
static const struct JadeQuestStage sQ125_Stages[] =
{
    {COMPOUND_STRING("Beat HOLT outside SOOTOPOLIS GYM"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_SOOTOPOLIS_CITY},
};
static const struct JadeQuestReward sQ125_Items[] = {{ITEM_EXPERT_BELT, 1}};

static const struct JadeQuestCond sQ126_S0_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_LOG_1, 1}, {JQC_FLAG, 0, FLAG_JADE_P2_LOG_2, 1}, {JQC_FLAG, 0, FLAG_JADE_P2_LOG_3, 1}, {JQC_FLAG, 0, FLAG_JADE_P2_LOG_4, 1}};
static const struct JadeQuestCond sQ126_S1_Ok[] = {{JQC_FLAG, 0, FLAG_JADE_P2_BANETTE, 1}};
static const struct JadeQuestStage sQ126_Stages[] =
{
    {COMPOUND_STRING("Find the log's other pages on the ship"), {sQ126_S0_Ok, 4, FALSE}, {NULL, 0, FALSE}, MAPSEC_ABANDONED_SHIP},
    {COMPOUND_STRING("Dive to the captain's flooded cabin"), {sQ126_S1_Ok, 1, FALSE}, {NULL, 0, FALSE}, MAPSEC_ABANDONED_SHIP},
};
static const struct JadeQuestReward sQ126_Items[] = {{ITEM_SPELL_TAG, 1}, {ITEM_RARE_CANDY, 2}, {ITEM_CLEANSE_TAG, 1}};

static const struct JadeQuestStage sQ127_Stages[] =
{
    {COMPOUND_STRING("Reach the stranded fisherman"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_133},
    {COMPOUND_STRING("Talk to him in PACIFIDLOG"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PACIFIDLOG_TOWN},
};
static const struct JadeQuestReward sQ127_Items[] = {{ITEM_DAMP_ROCK, 1}, {ITEM_BIG_PEARL, 1}};

static const struct JadeQuestStage sQ128_Stages[] =
{
    {COMPOUND_STRING("Bring him today's BERRY"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_OLDALE_TOWN},
};

static const struct JadeQuestStage sQ129_Stages[] =
{
    {COMPOUND_STRING("Beat him with today's type leading"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_106},
};

static const struct JadeQuestStage sQ130_Stages[] =
{
    {COMPOUND_STRING("Bring this week's item"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
};

static const struct JadeQuestStage sQ131_Stages[] =
{
    {COMPOUND_STRING("Show her a POKéMON hatched from an EGG"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_VERDANTURF_TOWN},
};

static const struct JadeQuestStage sQ132_Stages[] =
{
    {COMPOUND_STRING("Show her a POKéMON that knows this week's move"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FALLARBOR_TOWN},
};
static const struct JadeQuestReward sQ132_Items[] = {{ITEM_HEART_SCALE, 2}};

static const struct JadeQuestStage sQ133_Stages[] =
{
    {COMPOUND_STRING("Show him this week's small or huge POKéMON"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_111},
};

static const struct JadeQuestCond sQ134_Unlock[] = {{JQC_FLAG, 0, FLAG_BADGE05_GET, 1}};
static const struct JadeQuestStage sQ134_Stages[] =
{
    {COMPOUND_STRING("Beat the trainee under today's rule"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PETALBURG_CITY},
};

static const struct JadeQuestStage sQ135_Stages[] =
{
    {COMPOUND_STRING("Be on the named route in the named weather"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_119},
    {COMPOUND_STRING("Report to the WEATHER INSTITUTE"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_ROUTE_119},
};

static const struct JadeQuestCond sQ136_Unlock[] = {{JQC_QUEST, 1, QUEST_ABSOL_OMEN, 0}, {JQC_QUEST, 2, QUEST_ABSOL_OMEN, 0}};
static const struct JadeQuestStage sQ136_Stages[] =
{
    {COMPOUND_STRING("Bring this week's materials"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_FORTREE_CITY},
};

static const struct JadeQuestStage sQ137_Stages[] =
{
    {COMPOUND_STRING("Bring this week's POKéBLOCK"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_LILYCOVE_CITY},
};

static const struct JadeQuestStage sQ138_Stages[] =
{
    {COMPOUND_STRING("Dive for the crate at the marked spot"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_PACIFIDLOG_TOWN},
};

static const struct JadeQuestCond sQ139_Unlock[] = {{JQC_FLAG, 0, FLAG_SYS_GAME_CLEAR, 1}, {JQC_HAS_ITEM, 0, ITEM_EON_FLUTE, 1}};
static const struct JadeQuestStage sQ139_Stages[] =
{
    {COMPOUND_STRING("Soar the parcel to the hidden place today"), {NULL, 0, FALSE}, {NULL, 0, FALSE}, MAPSEC_SLATEPORT_CITY},
};

static const struct JadeQuestInfo sJadeQuests[JADE_QUEST_COUNT] =
{
    [QUEST_MAIN_01_NEW_HOME] =
    {
        .title = COMPOUND_STRING("A new home"),
        .summary = COMPOUND_STRING("Move into Littleroot and meet Prof. Birch."),
        .description = COMPOUND_STRING("You've just moved to Littleroot Town. Say hello to the neighbours, then find the professor."),
        .rewardNote = COMPOUND_STRING("Your first Pokémon"),
        .stages = sQ0_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_02_RIVAL] =
    {
        .title = COMPOUND_STRING("The professor's child"),
        .summary = COMPOUND_STRING("Battle your rival on Route 103."),
        .description = COMPOUND_STRING("Prof. Birch's child is out on Route 103. Go and find them."),
        .rewardNote = COMPOUND_STRING("Pokédex"),
        .stages = sQ1_Stages,
        .unlock = {sQ1_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ1_Items,
        .numRewardItems = 1,
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_03_DAD] =
    {
        .title = COMPOUND_STRING("Dad's Gym"),
        .summary = COMPOUND_STRING("Visit Dad at the Petalburg Gym."),
        .description = COMPOUND_STRING("Your father Norman runs the Petalburg City Gym. Go and see him."),
        .rewardNote = COMPOUND_STRING("Dad's advice: get four badges before challenging him"),
        .stages = sQ2_Stages,
        .unlock = {sQ2_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_04_STONE_BADGE] =
    {
        .title = COMPOUND_STRING("The Stone Badge"),
        .summary = COMPOUND_STRING("Challenge Roxanne in Rustboro City."),
        .description = COMPOUND_STRING("Head through Petalburg Woods to Rustboro City and its Gym."),
        .rewardNote = COMPOUND_STRING("Stone Badge"),
        .stages = sQ3_Stages,
        .unlock = {sQ3_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ3_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_05_DEVON_GOODS] =
    {
        .title = COMPOUND_STRING("The stolen Devon Goods"),
        .summary = COMPOUND_STRING("Get the Devon Goods back from Team Aqua."),
        .description = COMPOUND_STRING("A Team Aqua grunt stole a Devon researcher's package and ran toward Rusturf Tunnel."),
        .rewardNote = COMPOUND_STRING("PokéNav; two errands from Mr. Stone (chapters 6 and 7)"),
        .stages = sQ4_Stages,
        .unlock = {sQ4_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ4_Items,
        .numRewardItems = 1,
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_06_LETTER] =
    {
        .title = COMPOUND_STRING("A letter for Steven"),
        .summary = COMPOUND_STRING("Take Mr. Stone's letter to Steven in Dewford."),
        .description = COMPOUND_STRING("Mr. Stone's son Steven is exploring Granite Cave near Dewford Town. Mr. Briney can sail you there."),
        .rewardNote = COMPOUND_STRING("Knuckle Badge"),
        .stages = sQ5_Stages,
        .unlock = {sQ5_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ5_Items,
        .numRewardItems = 2,
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_07_DEVON_PARTS] =
    {
        .title = COMPOUND_STRING("Parts for Capt. Stern"),
        .summary = COMPOUND_STRING("Deliver the Devon Parts in Slateport."),
        .description = COMPOUND_STRING("Capt. Stern at Slateport's Oceanic Museum is waiting for Devon's parts."),
        .stages = sQ6_Stages,
        .unlock = {sQ6_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ6_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_08_DYNAMO_BADGE] =
    {
        .title = COMPOUND_STRING("The Dynamo Badge"),
        .summary = COMPOUND_STRING("Challenge Wattson in Mauville City."),
        .description = COMPOUND_STRING("Mauville City's Gym Leader Wattson is next."),
        .rewardNote = COMPOUND_STRING("Dynamo Badge"),
        .stages = sQ7_Stages,
        .unlock = {sQ7_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ7_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_09_CHIMNEY] =
    {
        .title = COMPOUND_STRING("Trouble at Mt. Chimney"),
        .summary = COMPOUND_STRING("Stop Team Magma's plan for the volcano."),
        .description = COMPOUND_STRING("Team Magma took Prof. Cozmo's meteorite. They're heading for Mt. Chimney."),
        .rewardNote = COMPOUND_STRING("Return it to Prof. Cozmo: QUEST_SIDE_COZMO"),
        .stages = sQ8_Stages,
        .unlock = {sQ8_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ8_Items,
        .numRewardItems = 1,
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_10_HEAT_BADGE] =
    {
        .title = COMPOUND_STRING("The Heat Badge"),
        .summary = COMPOUND_STRING("Challenge Flannery in Lavaridge Town."),
        .description = COMPOUND_STRING("Down the mountain, Lavaridge Town's Gym is run by Flannery."),
        .rewardNote = COMPOUND_STRING("Heat Badge; the desert is open"),
        .stages = sQ9_Stages,
        .unlock = {sQ9_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ9_Items,
        .numRewardItems = 2,
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_11_BALANCE_BADGE] =
    {
        .title = COMPOUND_STRING("Dad's challenge"),
        .summary = COMPOUND_STRING("Challenge Norman in Petalburg City."),
        .description = COMPOUND_STRING("With four badges, Dad will accept your challenge."),
        .rewardNote = COMPOUND_STRING("Balance Badge; Surf"),
        .stages = sQ10_Stages,
        .unlock = {sQ10_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ10_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_12_WEATHER] =
    {
        .title = COMPOUND_STRING("The Weather Institute"),
        .summary = COMPOUND_STRING("Team Aqua has taken over the Weather Institute."),
        .description = COMPOUND_STRING("North on Route 119, Team Aqua is after the Weather Institute's research."),
        .rewardNote = COMPOUND_STRING("Castform; Fly"),
        .stages = sQ11_Stages,
        .unlock = {sQ11_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardMons = sQ11_Mons,
        .numRewardMons = 1,
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_13_FEATHER_BADGE] =
    {
        .title = COMPOUND_STRING("The Feather Badge"),
        .summary = COMPOUND_STRING("Get past the invisible Pokémon in Fortree."),
        .description = COMPOUND_STRING("Something invisible blocks the way to Fortree's Gym. Steven may know what it is."),
        .rewardNote = COMPOUND_STRING("Feather Badge"),
        .stages = sQ12_Stages,
        .unlock = {sQ12_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ12_Items,
        .numRewardItems = 2,
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_14_ORBS] =
    {
        .title = COMPOUND_STRING("The orbs of Mt. Pyre"),
        .summary = COMPOUND_STRING("Team Aqua and Team Magma want Mt. Pyre's orbs."),
        .description = COMPOUND_STRING("In Lilycove, Team Aqua blocks a cave. Both teams are heading for Mt. Pyre."),
        .stages = sQ13_Stages,
        .unlock = {sQ13_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ13_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_15_MAGMA_HIDEOUT] =
    {
        .title = COMPOUND_STRING("Team Magma's hideout"),
        .summary = COMPOUND_STRING("Stop Maxie from waking Groudon."),
        .description = COMPOUND_STRING("The Magma Emblem opens a hidden way on Jagged Pass."),
        .stages = sQ14_Stages,
        .unlock = {sQ14_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_16_AQUA_HIDEOUT] =
    {
        .title = COMPOUND_STRING("Team Aqua's hideout"),
        .summary = COMPOUND_STRING("Raid Team Aqua's base in Lilycove."),
        .description = COMPOUND_STRING("With the guards gone, Team Aqua's cave in Lilycove is open."),
        .rewardNote = COMPOUND_STRING("The Master Ball is hidden here"),
        .stages = sQ15_Stages,
        .unlock = {sQ15_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_17_MIND_BADGE] =
    {
        .title = COMPOUND_STRING("The Mind Badge"),
        .summary = COMPOUND_STRING("Challenge Tate and Liza in Mossdeep City."),
        .description = COMPOUND_STRING("Mossdeep City's twin leaders, and trouble at the Space Center."),
        .rewardNote = COMPOUND_STRING("Mind Badge; Dive"),
        .stages = sQ16_Stages,
        .unlock = {sQ16_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ16_Items,
        .numRewardItems = 1,
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_18_SEAFLOOR] =
    {
        .title = COMPOUND_STRING("The Seafloor Cavern"),
        .summary = COMPOUND_STRING("Stop Archie from waking Kyogre."),
        .description = COMPOUND_STRING("Team Aqua's submarine went down near Route 128."),
        .stages = sQ17_Stages,
        .unlock = {sQ17_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_19_SOOTOPOLIS] =
    {
        .title = COMPOUND_STRING("Sootopolis in crisis"),
        .summary = COMPOUND_STRING("Groudon and Kyogre are fighting in Sootopolis."),
        .description = COMPOUND_STRING("The weather has gone wild. Steven and Wallace are in Sootopolis City."),
        .stages = sQ18_Stages,
        .unlock = {sQ18_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_20_RAIN_BADGE] =
    {
        .title = COMPOUND_STRING("The Rain Badge"),
        .summary = COMPOUND_STRING("Challenge Juan in Sootopolis City."),
        .description = COMPOUND_STRING("The last Gym is open again."),
        .rewardNote = COMPOUND_STRING("Rain Badge"),
        .stages = sQ19_Stages,
        .unlock = {sQ19_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ19_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MAIN_21_LEAGUE] =
    {
        .title = COMPOUND_STRING("The Pokémon League"),
        .summary = COMPOUND_STRING("Cross Victory Road and challenge the League."),
        .description = COMPOUND_STRING("Ever Grande City's Pokémon League is the last step."),
        .rewardNote = COMPOUND_STRING("Champion title; the post-game"),
        .stages = sQ20_Stages,
        .unlock = {sQ20_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_COZMO] =
    {
        .title = COMPOUND_STRING("Deliver the meteorite"),
        .summary = COMPOUND_STRING("Take the meteorite back to Prof. Cozmo in Fallarbor Town."),
        .description = COMPOUND_STRING("You took the meteorite out of Team Magma's machine on Mt. Chimney. It belongs to Prof. Cozmo, who lives in Fallarbor Town."),
        .stages = sQ21_Stages,
        .unlock = {sQ21_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ21_Items,
        .numRewardItems = 2,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_PEEKO_TUNNEL] =
    {
        .title = COMPOUND_STRING("Wanda's boyfriend"),
        .summary = COMPOUND_STRING("Help clear Rusturf Tunnel."),
        .description = COMPOUND_STRING("Wanda's boyfriend is digging Rusturf Tunnel through by hand to reach her in Verdanturf."),
        .stages = sQ22_Stages,
        .unlock = {sQ22_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ22_Items,
        .numRewardItems = 2,
        .giverMap = MAP_RUSTURF_TUNNEL,
        .giverLocalId = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_NEW_MAUVILLE] =
    {
        .title = COMPOUND_STRING("The generator under Mauville"),
        .summary = COMPOUND_STRING("Turn off New Mauville's generator."),
        .description = COMPOUND_STRING("Wattson's old generator under the city is running wild. He gives you the key."),
        .stages = sQ23_Stages,
        .unlock = {sQ23_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ23_Items,
        .numRewardItems = 2,
        .giverMap = MAP_MAUVILLE_CITY,
        .giverLocalId = 8,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_TRICK_HOUSE] =
    {
        .title = COMPOUND_STRING("The Trick House"),
        .summary = COMPOUND_STRING("Solve the Trick Master's eight puzzles."),
        .description = COMPOUND_STRING("The Trick Master on Route 110 hides a new puzzle every time you earn a badge."),
        .rewardNote = COMPOUND_STRING("Puzzle 8: a tent decoration"),
        .stages = sQ24_Stages,
        .unlock = {sQ24_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ24_Items,
        .numRewardItems = 7,
        .giverMap = MAP_ROUTE110_TRICK_HOUSE_ENTRANCE,
        .giverLocalId = 1,
        .numStages = 8,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_SEASHORE_HOUSE] =
    {
        .title = COMPOUND_STRING("The Seashore House"),
        .summary = COMPOUND_STRING("Beat the three trainers in the Seashore House."),
        .description = COMPOUND_STRING("The owner of the Seashore House on Route 109 rewards anyone who beats his three regulars."),
        .stages = sQ25_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ25_Items,
        .numRewardItems = 1,
        .giverMap = MAP_ROUTE109_SEASHORE_HOUSE,
        .giverLocalId = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_WINGULL_MAIL] =
    {
        .title = COMPOUND_STRING("Wingull's errand"),
        .summary = COMPOUND_STRING("See whether the Wingull delivered its letter."),
        .description = COMPOUND_STRING("A boy in Fortree sent his Wingull to Mossdeep with a letter."),
        .stages = sQ26_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ26_Items,
        .numRewardItems = 1,
        .giverMap = MAP_FORTREE_CITY_HOUSE4,
        .giverLocalId = 2,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_COIN_CASE] =
    {
        .title = COMPOUND_STRING("Harbor Mail for a Coin Case"),
        .summary = COMPOUND_STRING("Bring a Harbor Mail to the woman in Mauville."),
        .description = COMPOUND_STRING("A woman in Mauville wants a Harbor Mail and will trade her Coin Case for it."),
        .stages = sQ27_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ27_Items,
        .numRewardItems = 1,
        .giverMap = MAP_MAUVILLE_CITY_HOUSE2,
        .giverLocalId = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_GIGA_DRAIN] =
    {
        .title = COMPOUND_STRING("A Grass-type lover"),
        .summary = COMPOUND_STRING("Show the girl on Route 123 a Grass-type Pokémon."),
        .description = COMPOUND_STRING("A girl on Route 123 loves Grass-type Pokémon."),
        .stages = sQ28_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ28_Items,
        .numRewardItems = 1,
        .giverMap = MAP_ROUTE123,
        .giverLocalId = 22,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_FAN_CLUB] =
    {
        .title = COMPOUND_STRING("The Fan Club chairman"),
        .summary = COMPOUND_STRING("Impress the Pokémon Fan Club chairman."),
        .description = COMPOUND_STRING("The chairman of Slateport's Pokémon Fan Club gives scarves to Pokémon in great condition, and a bell to a Pokémon that loves its trainer."),
        .stages = sQ29_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ29_Items,
        .numRewardItems = 6,
        .giverMap = MAP_SLATEPORT_CITY_POKEMON_FAN_CLUB,
        .giverLocalId = 5,
        .numStages = 6,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_SHELL_BELL] =
    {
        .title = COMPOUND_STRING("Salt and shells"),
        .summary = COMPOUND_STRING("Bring 4 Shoal Salt and 4 Shoal Shells to the old man."),
        .description = COMPOUND_STRING("An old man in Shoal Cave makes Shell Bells from the cave's salt and shells. The deep rooms only open at low tide."),
        .stages = sQ30_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ30_Items,
        .numRewardItems = 1,
        .giverMap = MAP_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM,
        .giverLocalId = 2,
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_CONTESTS] =
    {
        .title = COMPOUND_STRING("Contest star"),
        .summary = COMPOUND_STRING("Win the Master Rank in every contest category."),
        .description = COMPOUND_STRING("Lilycove's Contest Hall runs contests in five categories, from Normal Rank up to Master Rank. Win a Master Rank contest and the museum asks for your Pokémon's portrait."),
        .rewardNote = COMPOUND_STRING("Glass Ornament decoration"),
        .stages = sQ31_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ31_Items,
        .numRewardItems = 1,
        .giverMap = MAP_LILYCOVE_CITY_LILYCOVE_MUSEUM_1F,
        .giverLocalId = 2,
        .numStages = 6,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_ABANDONED_SHIP] =
    {
        .title = COMPOUND_STRING("The Scanner"),
        .summary = COMPOUND_STRING("Bring the Abandoned Ship's Scanner to Capt. Stern."),
        .description = COMPOUND_STRING("You found a Scanner in the Abandoned Ship's flooded rooms. Capt. Stern would like to see it."),
        .rewardNote = COMPOUND_STRING("Deep Sea Tooth or Deep Sea Scale (your choice)"),
        .stages = sQ32_Stages,
        .unlock = {sQ32_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_HOENN_DEX] =
    {
        .title = COMPOUND_STRING("Complete the Hoenn Pokédex"),
        .summary = COMPOUND_STRING("Catch every Pokémon of the Hoenn Pokédex."),
        .description = COMPOUND_STRING("Prof. Birch rates your Pokédex. Someone in Lilycove has a prize for a complete one."),
        .rewardNote = COMPOUND_STRING("Diploma"),
        .stages = sQ33_Stages,
        .unlock = {sQ33_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_WEATHER_LEGENDS] =
    {
        .title = COMPOUND_STRING("Abnormal weather"),
        .summary = COMPOUND_STRING("Find Groudon and Kyogre again."),
        .description = COMPOUND_STRING("After the League, the Weather Institute tracks strange weather around Hoenn: the sign of Groudon or Kyogre."),
        .stages = sQ34_Stages,
        .unlock = {sQ34_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .giverMap = MAP_ROUTE119_WEATHER_INSTITUTE_2F,
        .giverLocalId = 5,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_FRONTIER] =
    {
        .title = COMPOUND_STRING("The Battle Frontier"),
        .summary = COMPOUND_STRING("Earn the Frontier Brains' symbols."),
        .description = COMPOUND_STRING("Scott invites you to the Battle Frontier. He rewards trainers who earn the Brains' symbols."),
        .rewardNote = COMPOUND_STRING("Silver and Gold Shield decorations"),
        .stages = sQ35_Stages,
        .unlock = {sQ35_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ35_Items,
        .numRewardItems = 2,
        .giverMap = MAP_BATTLE_FRONTIER_SCOTTS_HOUSE,
        .giverLocalId = 1,
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_TRADE_SEEDOT] =
    {
        .title = COMPOUND_STRING("Ralts for Seedot"),
        .summary = COMPOUND_STRING("Trade Ralts with a man in Rustboro."),
        .description = COMPOUND_STRING("A man in Rustboro would trade their Seedot (DOTS) for a Ralts."),
        .rewardNote = COMPOUND_STRING("Seedot (DOTS)"),
        .stages = sQ36_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .giverMap = MAP_RUSTBORO_CITY_HOUSE1,
        .giverLocalId = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_TRADE_PLUSLE] =
    {
        .title = COMPOUND_STRING("Volbeat for Plusle"),
        .summary = COMPOUND_STRING("Trade Volbeat with a girl in Fortree."),
        .description = COMPOUND_STRING("A girl in Fortree would trade their Plusle (PLUSES) for a Volbeat."),
        .rewardNote = COMPOUND_STRING("Plusle (PLUSES)"),
        .stages = sQ37_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .giverMap = MAP_FORTREE_CITY_HOUSE1,
        .giverLocalId = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_TRADE_HORSEA] =
    {
        .title = COMPOUND_STRING("Bagon for Horsea"),
        .summary = COMPOUND_STRING("Trade Bagon with a man in Pacifidlog."),
        .description = COMPOUND_STRING("A man in Pacifidlog would trade their Horsea (SEASOR) for a Bagon."),
        .rewardNote = COMPOUND_STRING("Horsea (SEASOR)"),
        .stages = sQ38_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .giverMap = MAP_PACIFIDLOG_TOWN_HOUSE3,
        .giverLocalId = 2,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_TRADE_MEOWTH] =
    {
        .title = COMPOUND_STRING("Skitty for Meowth"),
        .summary = COMPOUND_STRING("Trade Skitty with a woman at the Battle Frontier."),
        .description = COMPOUND_STRING("A woman at the Battle Frontier would trade their Meowth (MEOWOW) for a Skitty."),
        .rewardNote = COMPOUND_STRING("Meowth (MEOWOW)"),
        .stages = sQ39_Stages,
        .unlock = {sQ39_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .giverMap = MAP_BATTLE_FRONTIER_LOUNGE6,
        .giverLocalId = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_GLASS_WORKSHOP] =
    {
        .title = COMPOUND_STRING("Ash for the glassblower"),
        .summary = COMPOUND_STRING("Collect volcanic ash on Route 113 for glass."),
        .description = COMPOUND_STRING("The glassblower on Route 113 turns volcanic ash into flutes and furniture. Collect ash in his Soot Sack by walking through the ashy grass."),
        .rewardNote = COMPOUND_STRING("Blue/Yellow/Red/White/Black Flute, glass decorations"),
        .stages = sQ40_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .giverMap = MAP_ROUTE113_GLASS_WORKSHOP,
        .giverLocalId = 1,
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_BIG_LOTAD] =
    {
        .title = COMPOUND_STRING("The biggest Lotad"),
        .summary = COMPOUND_STRING("Show the Sootopolis brothers a bigger Lotad or Seedot."),
        .description = COMPOUND_STRING("Two brothers in Sootopolis keep records of the biggest Lotad and Seedot they've seen."),
        .stages = sQ41_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ41_Items,
        .numRewardItems = 1,
        .giverMap = MAP_SOOTOPOLIS_CITY_LOTAD_AND_SEEDOT_HOUSE,
        .giverLocalId = 1,
        .numStages = 2,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_LILYCOVE_LADY] =
    {
        .title = COMPOUND_STRING("The favour lady"),
        .summary = COMPOUND_STRING("Find the item the lady in Lilycove's Pokémon Center wants."),
        .description = COMPOUND_STRING("When she is the favour lady, the lady in Lilycove's Pokémon Center asks for an item of a certain kind. Her wish changes after you help."),
        .rewardNote = COMPOUND_STRING("Depends on the wish"),
        .stages = sQ42_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .giverMap = MAP_LILYCOVE_CITY_POKEMON_CENTER_1F,
        .giverLocalId = 4,
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_ZORUA] =
    {
        .title = COMPOUND_STRING("The fox who steals"),
        .summary = COMPOUND_STRING("Get the TM case back from the thief."),
        .description = COMPOUND_STRING("Something that looks like Mew stole your TM case on Route 102."),
        .rewardNote = COMPOUND_STRING("the TM case"),
        .stages = sQ43_Stages,
        .unlock = {sQ43_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_JADE_CHAMPION] =
    {
        .title = COMPOUND_STRING("Champion duties"),
        .summary = COMPOUND_STRING("Defend your title."),
        .description = COMPOUND_STRING("As champion, the League calls you back to face challengers, and rogue reports come in."),
        .rewardNote = COMPOUND_STRING("Champion perks"),
        .stages = sQ44_Stages,
        .unlock = {sQ44_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SIDE_REGIS] =
    {
        .title = COMPOUND_STRING("The Sealed Chamber"),
        .summary = COMPOUND_STRING("Solve the braille puzzles and wake the three giants."),
        .description = COMPOUND_STRING("Underwater off Route 134, the Sealed Chamber's walls are written in braille."),
        .rewardNote = COMPOUND_STRING("Regirock, Regice and Registeel can be met"),
        .stages = sQ45_Stages,
        .unlock = {sQ45_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 4,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_THERE_S_ALWAYS_BIGGER_MAGIKARP] =
    {
        .title = COMPOUND_STRING("There's always a bigger MAGIKARP"),
        .summary = COMPOUND_STRING("Show the fisherman a MAGIKARP bigger than his"),
        .description = COMPOUND_STRING("A fisherman in Dewford Town is proud of the big MAGIKARP sitting next to him. He'll give a prize to anyone who shows him a MAGIKARP even bigger than his."),
        .stages = sQ46_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ46_Items,
        .numRewardItems = 1,
        .giverMap = MAP_DEWFORD_TOWN,
        .giverLocalId = 6,
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_A_HOT_DELIVERY] =
    {
        .title = COMPOUND_STRING("A Hot delivery"),
        .summary = COMPOUND_STRING("Bring the Day-Care man a warm POKéMON"),
        .description = COMPOUND_STRING("The Day-Care man on Route 117 keeps his customers' EGGS warm, but his old bones aren't as warm as they used to be. He wants a POKéMON with MAGMA ARMOR or FLAME BODY to come and live at the DAY-CARE."),
        .rewardNote = COMPOUND_STRING("He also keeps up to four of your EGGS warm."),
        .stages = sQ47_Stages,
        .unlock = {sQ47_Unlock, 2, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ47_Items,
        .numRewardItems = 1,
        .giverMap = MAP_ROUTE117,
        .giverLocalId = 3,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NPC,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_MT_PYRE] =
    {
        .title = COMPOUND_STRING("Glimmers on Mt. Pyre"),
        .summary = COMPOUND_STRING("Mega Stones rest on MT. PYRE."),
        .description = COMPOUND_STRING("Mourners on MT. PYRE say the spirits there guard glittering stones: one on the misty slopes outside, one among the graves within, and one by the shrine at the summit."),
        .rewardNote = COMPOUND_STRING("The stones themselves"),
        .stages = sQ48_Stages,
        .unlock = {sQ48_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_STORM_CHASER] =
    {
        .title = COMPOUND_STRING("Storm Chaser"),
        .summary = COMPOUND_STRING("Glints where the weather runs wild."),
        .description = COMPOUND_STRING("The WEATHER INSTITUTE has spotted strange glints wherever the weather runs wild: in ROUTE 120's rain, in the storms on ROUTE 119, in the ash of JAGGED PASS, and in the ice of SHOAL CAVE at low tide."),
        .rewardNote = COMPOUND_STRING("The stones themselves"),
        .stages = sQ49_Stages,
        .unlock = {sQ49_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 5,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_SAFARI] =
    {
        .title = COMPOUND_STRING("Safari Census"),
        .summary = COMPOUND_STRING("Mega Stones in the SAFARI ZONE."),
        .description = COMPOUND_STRING("The SAFARI ZONE's rangers keep finding odd stones while they count the POKéMON, one in each of the outer areas: northwest, north, northeast, southwest and southeast."),
        .rewardNote = COMPOUND_STRING("The stones themselves"),
        .stages = sQ50_Stages,
        .unlock = {sQ50_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 5,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_DEEP_SEA] =
    {
        .title = COMPOUND_STRING("Deep Sea Survey"),
        .summary = COMPOUND_STRING("Stones washed up on Hoenn's islets."),
        .description = COMPOUND_STRING("The OCEANIC MUSEUM says the sea has been washing glittering stones onto lonely sand: a sandbar on ROUTE 124, a shore on ROUTE 127 and a beach far out on ROUTE 133."),
        .rewardNote = COMPOUND_STRING("The stones themselves"),
        .stages = sQ51_Stages,
        .unlock = {sQ51_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_NEW_MAUVILLE] =
    {
        .title = COMPOUND_STRING("New Mauville Upgrade"),
        .summary = COMPOUND_STRING("Four stones in NEW MAUVILLE."),
        .description = COMPOUND_STRING("Since the generator was fixed, the electric POKéMON of NEW MAUVILLE have been gathering around stones that hum with power. Four lie in its halls."),
        .rewardNote = COMPOUND_STRING("The stones themselves"),
        .stages = sQ52_Stages,
        .unlock = {sQ52_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 4,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_FORTREE] =
    {
        .title = COMPOUND_STRING("Fortree Heights"),
        .summary = COMPOUND_STRING("Stones where the birds rest."),
        .description = COMPOUND_STRING("FORTREE's bird keepers say their POKéMON keep bringing back shiny stones: one up in the treetop city itself, one on the cliffs of southern ROUTE 119."),
        .rewardNote = COMPOUND_STRING("The stones themselves"),
        .stages = sQ53_Stages,
        .unlock = {sQ53_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_DESERT] =
    {
        .title = COMPOUND_STRING("The Sandstorm Beast"),
        .summary = COMPOUND_STRING("Stones under the desert sand."),
        .description = COMPOUND_STRING("Travellers tell of a beast in ROUTE 111's sandstorm. Its tracks lead past two buried stones in the desert, and a third waits in the DESERT UNDERPASS."),
        .rewardNote = COMPOUND_STRING("The stones themselves"),
        .stages = sQ54_Stages,
        .unlock = {sQ54_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_SOOTOPOLIS] =
    {
        .title = COMPOUND_STRING("Mind and Body"),
        .summary = COMPOUND_STRING("Stones in SOOTOPOLIS."),
        .description = COMPOUND_STRING("SOOTOPOLIS's people say the city's calm water reflects the stars into stones of mind and body: two in the city, and one in the CAVE OF ORIGIN."),
        .rewardNote = COMPOUND_STRING("The stones themselves"),
        .stages = sQ55_Stages,
        .unlock = {sQ55_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_TRAVELLER] =
    {
        .title = COMPOUND_STRING("Stones from Afar"),
        .summary = COMPOUND_STRING("A traveller in the LEAGUE's lobby."),
        .description = COMPOUND_STRING("A traveller from KANTO and JOHTO waits in the POKéMON LEAGUE's lobby with MEGA STONES. Talk to him to learn more."),
        .rewardNote = COMPOUND_STRING("The stones, handed over one per Pokémon shown"),
        .stages = sQ56_Stages,
        .unlock = {sQ56_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_BIRCH] =
    {
        .title = COMPOUND_STRING("Birch's Fieldwork"),
        .summary = COMPOUND_STRING("PROF. BIRCH found something."),
        .description = COMPOUND_STRING("PROF. BIRCH turned up a few MEGA STONES on his fieldwork. Talk to him in his LITTLEROOT lab to learn more."),
        .rewardNote = COMPOUND_STRING("The stones, handed over one per Pokémon shown"),
        .stages = sQ57_Stages,
        .unlock = {sQ57_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_STEVEN] =
    {
        .title = COMPOUND_STRING("Steven's Collection"),
        .summary = COMPOUND_STRING("STEVEN's rare stones."),
        .description = COMPOUND_STRING("STEVEN's rare stone collection holds MEGA STONES. He is somewhere deep in METEOR FALLS. Find him and talk to him to learn more."),
        .rewardNote = COMPOUND_STRING("The stones, handed over one per Pokémon shown"),
        .stages = sQ58_Stages,
        .unlock = {sQ58_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_ELDER] =
    {
        .title = COMPOUND_STRING("The Dragons' Stones"),
        .summary = COMPOUND_STRING("An elder in METEOR FALLS."),
        .description = COMPOUND_STRING("An elder of ZINNIA's people keeps the stones of the dragons just inside METEOR FALLS, by the way in from ROUTE 114. Talk to her to learn more."),
        .rewardNote = COMPOUND_STRING("The stones, handed over one per Pokémon shown"),
        .stages = sQ59_Stages,
        .unlock = {sQ59_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_COZMO] =
    {
        .title = COMPOUND_STRING("A Stone from the Stars"),
        .summary = COMPOUND_STRING("PROF. COZMO's meteorite."),
        .description = COMPOUND_STRING("PROF. COZMO in FALLARBOR TOWN found a MEGA STONE inside a meteorite. Talk to him to learn more."),
        .rewardNote = COMPOUND_STRING("The stones, handed over one per Pokémon shown"),
        .stages = sQ60_Stages,
        .unlock = {sQ60_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEGA_MR_STONE] =
    {
        .title = COMPOUND_STRING("Last Requests"),
        .summary = COMPOUND_STRING("DEVON's rarest stones."),
        .description = COMPOUND_STRING("DEVON's president, MR. STONE, keeps the rarest MEGA STONES of all. Talk to him at DEVON CORPORATION in RUSTBORO to learn more."),
        .rewardNote = COMPOUND_STRING("The stones, handed over one per Pokémon shown"),
        .stages = sQ61_Stages,
        .unlock = {sQ61_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_DESERT] =
    {
        .title = COMPOUND_STRING("Rogue report: Desert"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at ROUTE 111's desert."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in the sands of ROUTE 111's desert. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ62_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_FIERY] =
    {
        .title = COMPOUND_STRING("Rogue report: Fiery Path"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at FIERY PATH."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in FIERY PATH and JAGGED PASS. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ63_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_JUNGLE] =
    {
        .title = COMPOUND_STRING("Rogue report: Route 119"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at ROUTE 119."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in the jungle and river of ROUTE 119. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ64_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_PYRE] =
    {
        .title = COMPOUND_STRING("Rogue report: Mt. Pyre"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at MT. PYRE."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in MT. PYRE, inside or on its summit. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ65_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_SHOAL] =
    {
        .title = COMPOUND_STRING("Rogue report: Shoal Cave"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at SHOAL CAVE."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in SHOAL CAVE or the waters of ROUTE 125. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ66_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_VICTORY] =
    {
        .title = COMPOUND_STRING("Rogue report: Victory Road"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at VICTORY ROAD."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in VICTORY ROAD. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ67_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_SEA] =
    {
        .title = COMPOUND_STRING("Rogue report: Open Sea"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at the open sea."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in the open sea of ROUTES 129 to 131. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ68_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_GRANITE] =
    {
        .title = COMPOUND_STRING("Rogue report: Granite Cave"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at GRANITE CAVE."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in GRANITE CAVE or ROUTE 106. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ69_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_MAUVILLE] =
    {
        .title = COMPOUND_STRING("Rogue report: New Mauville"),
        .summary = COMPOUND_STRING("A Rogue POKéMON at NEW MAUVILLE."),
        .description = COMPOUND_STRING("PROF. BIRCH reported a Rogue POKéMON in NEW MAUVILLE or ROUTE 110. Rogues glow with a strange aura and are far stronger than wild POKéMON. Defeat it or catch it."),
        .rewardNote = COMPOUND_STRING("Exp. Candies, an item and money from PROF. BIRCH; mints from tier III up. Stronger tiers give more."),
        .stages = sQ70_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_AFTER_DONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_VIGOROTH] =
    {
        .title = COMPOUND_STRING("The Sleepless Woods"),
        .summary = COMPOUND_STRING("Something is keeping PETALBURG WOODS awake."),
        .description = COMPOUND_STRING("PROF. BIRCH passed on a Rogue report: the SLAKOTH of PETALBURG WOODS are fleeing onto ROUTE 104, and hikers have seen a huge, glowing VIGOROTH rampaging in the woods day and night."),
        .rewardNote = COMPOUND_STRING("From the SLAKOTH keeper."),
        .stages = sQ71_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ71_Items,
        .numRewardItems = 1,
        .numStages = 4,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ROGUE_SHIFTRY] =
    {
        .title = COMPOUND_STRING("The Thousand-Year Tree"),
        .summary = COMPOUND_STRING("FORTREE's NURSE JOY never came back from the forest."),
        .description = COMPOUND_STRING("A Rogue report from FORTREE: NURSE JOY went into ROUTE 120's old forest for herbs and hasn't returned. Hikers saw a huge, glowing SHIFTRY near the oldest trees."),
        .rewardNote = COMPOUND_STRING("The Leaf Stone from the tree's hollow, the Lum Berries from NURSE JOY."),
        .stages = sQ72_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ72_Items,
        .numRewardItems = 2,
        .numStages = 6,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ABSOL_OMEN] =
    {
        .title = COMPOUND_STRING("The Bad Omen"),
        .summary = COMPOUND_STRING("A couple in FORTREE want to drive off an ABSOL."),
        .description = COMPOUND_STRING("The people of FORTREE say an ABSOL brings disaster wherever it goes. A couple from the treehouses set out onto ROUTE 120 to chase it away, just as a storm rolls in."),
        .rewardNote = COMPOUND_STRING("From the man. Afterwards the ABSOL waits on ROUTE 120 to be caught."),
        .stages = sQ73_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ73_Items,
        .numRewardItems = 1,
        .numStages = 4,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_WEATHER_TAIL] =
    {
        .title = COMPOUND_STRING("The Weather Tail"),
        .summary = COMPOUND_STRING("The old TREECKO's weather tail is always wrong."),
        .description = COMPOUND_STRING("Every TREECKO feels the coming weather in its tail, and the oldest one in the hidden village was never wrong. Now nobody listens to him anymore, except his grandchild."),
        .rewardNote = COMPOUND_STRING("The small TREECKO (Lv30, Unburden, Miracle Seed). Afterwards the old TREECKO foretells tomorrow's weather for a town or route, and the CASTFORM can change it once."),
        .stages = sQ74_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 5,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ZORUA_2] =
    {
        .title = COMPOUND_STRING("The Kadabra's spoon"),
        .summary = COMPOUND_STRING("Someone left a TWISTED SPOON in GRANITE CAVE."),
        .description = COMPOUND_STRING("A TWISTED SPOON turned up at the entrance of GRANITE CAVE, and its owner, a raging KADABRA, wants it back."),
        .rewardNote = COMPOUND_STRING("the TWISTED SPOON"),
        .stages = sQ75_Stages,
        .unlock = {sQ75_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ZORUA_3] =
    {
        .title = COMPOUND_STRING("Caught in the net"),
        .summary = COMPOUND_STRING("A ZORUA was tangled up on SLATEPORT's pier."),
        .description = COMPOUND_STRING("A TEAM AQUA grunt's TENTACOOL had the ZORUA wrapped up on the pier by STERN's SHIPYARD."),
        .stages = sQ76_Stages,
        .unlock = {sQ76_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ZORUA_4] =
    {
        .title = COMPOUND_STRING("The second COZMO"),
        .summary = COMPOUND_STRING("There were two PROF. COZMOs in METEOR FALLS."),
        .description = COMPOUND_STRING("After TEAM MAGMA and TEAM AQUA left METEOR FALLS, a second PROF. COZMO stayed behind, and showed you a vision of SKY PILLAR."),
        .stages = sQ77_Stages,
        .unlock = {sQ77_Unlock, 3, TRUE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ77_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ZORUA_5] =
    {
        .title = COMPOUND_STRING("The wrong SHELLY"),
        .summary = COMPOUND_STRING("A SHELLY at the WEATHER INSTITUTE wasn't SHELLY."),
        .description = COMPOUND_STRING("At the WEATHER INSTITUTE, a SHELLY sent two TEAM AQUA grunts away to MT. PYRE. Then the real SHELLY walked in."),
        .stages = sQ78_Stages,
        .unlock = {sQ78_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ZORUA_6] =
    {
        .title = COMPOUND_STRING("Side by side"),
        .summary = COMPOUND_STRING("TABITHA wanted a fair fight. Someone offered to even it."),
        .description = COMPOUND_STRING("Deep in TEAM MAGMA's hideout, TABITHA challenged you to a fair double battle, and one of his grunts wasn't what it seemed."),
        .stages = sQ79_Stages,
        .unlock = {sQ79_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ZORUA_7] =
    {
        .title = COMPOUND_STRING("RAYQUAZA's stand-in"),
        .summary = COMPOUND_STRING("RAYQUAZA couldn't wake, so someone went in its place."),
        .description = COMPOUND_STRING("At the top of SKY PILLAR, RAYQUAZA lay hurt and asleep. ZORUA took its shape, and its power, and flew to SOOTOPOLIS."),
        .stages = sQ80_Stages,
        .unlock = {sQ80_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_ZORUA_8] =
    {
        .title = COMPOUND_STRING("It chooses you"),
        .summary = COMPOUND_STRING("ZORUA came back to SOOTOPOLIS for you."),
        .description = COMPOUND_STRING("When the sky over SOOTOPOLIS cleared, ZORUA dropped down, its glow hardened into the CONDENSED WILL, and it chose you as its trainer."),
        .rewardNote = COMPOUND_STRING("ZORUA joins you"),
        .stages = sQ81_Stages,
        .unlock = {sQ81_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ81_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_JADE_THETA_1] =
    {
        .title = COMPOUND_STRING("Falling stars"),
        .summary = COMPOUND_STRING("PROF. COZMO needs a guard in METEOR FALLS."),
        .description = COMPOUND_STRING("Meteorites keep falling all over HOENN. PROF. COZMO wants samples from METEOR FALLS, and its deep caves are no place for a scientist."),
        .stages = sQ82_Stages,
        .unlock = {sQ82_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_JADE_THETA_2] =
    {
        .title = COMPOUND_STRING("Written in the stars"),
        .summary = COMPOUND_STRING("Take PROF. COZMO's sample to the SPACE CENTER."),
        .description = COMPOUND_STRING("PROF. COZMO's meteorite sample is like nothing he's seen. The MOSSDEEP SPACE CENTER can analyse it."),
        .stages = sQ83_Stages,
        .unlock = {sQ83_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ83_Items,
        .numRewardItems = 1,
        .numStages = 3,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_JADE_THETA_3] =
    {
        .title = COMPOUND_STRING("The Dragon Lord"),
        .summary = COMPOUND_STRING("ZINNIA waits at the top of SKY PILLAR."),
        .description = COMPOUND_STRING("A meteor carrying something alive is falling toward HOENN. ZINNIA of the Draconids says only RAYQUAZA can stop it."),
        .rewardNote = COMPOUND_STRING("THETA-DEOXYS"),
        .stages = sQ84_Stages,
        .unlock = {sQ84_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ84_Items,
        .numRewardItems = 2,
        .numStages = 2,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_JADE_THETA_4] =
    {
        .title = COMPOUND_STRING("A distant roar"),
        .summary = COMPOUND_STRING("Something calls from the top of SKY PILLAR."),
        .description = COMPOUND_STRING("With KYOGRE and GROUDON caught, a roar from the sky calls you back to SKY PILLAR."),
        .rewardNote = COMPOUND_STRING("RAYQUAZA"),
        .stages = sQ85_Stages,
        .unlock = {sQ85_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_MAIN,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_STILL_HIDING] =
    {
        .title = COMPOUND_STRING("Still hiding"),
        .summary = COMPOUND_STRING("A boy on ROUTE 101 has been hiding all day."),
        .description = COMPOUND_STRING("A boy in ROUTE 101's west clearing is sure he's winning at hide-and-seek. Nobody has come looking for him since the morning."),
        .stages = sQ86_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ86_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_POND_SKETCHBOOK] =
    {
        .title = COMPOUND_STRING("The pond sketchbook"),
        .summary = COMPOUND_STRING("Show the artist on ROUTE 102 a POKéMON of the water."),
        .description = COMPOUND_STRING("A girl by ROUTE 102's pond is drawing every POKéMON that lives in or by the water, but they all dive before she can draw them. One that sits still with its trainer would do. She draws one page a day."),
        .rewardNote = COMPOUND_STRING("a SMEARGLE EGG when the book is full"),
        .stages = sQ87_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ87_Items,
        .numRewardItems = 2,
        .numStages = 12,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_OPEN_BALL] =
    {
        .title = COMPOUND_STRING("The ball that wouldn't close"),
        .summary = COMPOUND_STRING("Where do the stones on the old engineer's doorstep come from?"),
        .description = COMPOUND_STRING("A retired DEVON engineer in RUSTBORO built his first POKé BALL thirty-one years ago. It never shut, and the POKéMON he tested it on wandered off. Yet pretty stones keep turning up on his doorstep."),
        .rewardNote = COMPOUND_STRING("a FIRE, WATER or THUNDER STONE, after the 5th Badge"),
        .stages = sQ88_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 4,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_BOTTLE_LETTERS] =
    {
        .title = COMPOUND_STRING("Letters in bottles"),
        .summary = COMPOUND_STRING("An old woman's brother wrote to her in bottles."),
        .description = COMPOUND_STRING("An old woman in SLATEPORT's harbor row got letter number 4 from her brother, washed up last week. Numbers 1 to 3 must be on some beach. Read in order, they may tell where he went."),
        .stages = sQ89_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ89_Items,
        .numRewardItems = 2,
        .numStages = 4,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_WRONG_WAVE] =
    {
        .title = COMPOUND_STRING("The wave that went back"),
        .summary = COMPOUND_STRING("The hermit's waves are going the wrong way."),
        .description = COMPOUND_STRING("A hermit lives in MAUVILLE's yellow building, reached only by ROUTE 118's hidden channel. He has counted the waves for eleven years. Last night, one went by the wrong way."),
        .rewardNote = COMPOUND_STRING("a BIG PEARL on the islet, one night"),
        .stages = sQ90_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ90_Items,
        .numRewardItems = 1,
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REGIGIGAS] =
    {
        .title = COMPOUND_STRING("Atlas' Lair"),
        .summary = COMPOUND_STRING("Something old sleeps on a lone island."),
        .description = COMPOUND_STRING("REGIROCK, REGICE and REGISTEEL were made by a giant older than HOENN. With all three found, an island far out at sea, where no road goes, has opened up."),
        .rewardNote = COMPOUND_STRING("REGIGIGAS, if caught"),
        .stages = sQ91_Stages,
        .unlock = {sQ91_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 4,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REGI_FORGOTTEN] =
    {
        .title = COMPOUND_STRING("The Forgotten Regis"),
        .summary = COMPOUND_STRING("Two lost Regis wake in the storm."),
        .description = COMPOUND_STRING("The giant made two more children, then lost them: one of lightning and one of dragons. They wait where the sea runs fast, and wake only in a thunderstorm."),
        .rewardNote = COMPOUND_STRING("REGIELEKI and REGIDRAGO, if caught"),
        .stages = sQ92_Stages,
        .unlock = {sQ92_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_LEGEND_BIRDS] =
    {
        .title = COMPOUND_STRING("Wings of the Seasons"),
        .summary = COMPOUND_STRING("Three legendary birds circle the skies."),
        .description = COMPOUND_STRING("Sailors and pilots speak of three great birds that fly over HOENN, each in its own season: ARTICUNO in winter, MOLTRES in summer and ZAPDOS in autumn."),
        .rewardNote = COMPOUND_STRING("ARTICUNO, ZAPDOS and MOLTRES, if caught"),
        .stages = sQ93_Stages,
        .unlock = {sQ93_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_LUGIA] =
    {
        .title = COMPOUND_STRING("The Guardian of the Seas"),
        .summary = COMPOUND_STRING("Something answers the birds from the deep."),
        .description = COMPOUND_STRING("When the three birds fight, the guardian of the seas rises to calm them. Divers near SOOTOPOLIS say a huge silver shadow has been seen under the waves."),
        .rewardNote = COMPOUND_STRING("LUGIA, if caught"),
        .stages = sQ94_Stages,
        .unlock = {sQ94_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_HO_OH] =
    {
        .title = COMPOUND_STRING("The Rainbow Wing"),
        .summary = COMPOUND_STRING("A POKéFAN races you for HO-OH."),
        .description = COMPOUND_STRING("A POKéFAN in LAVARIDGE wants HO-OH, and badly, but he won't say why. He says it was last seen at the top of MT. CHIMNEY."),
        .rewardNote = COMPOUND_STRING("the RAINBOW WING"),
        .stages = sQ95_Stages,
        .unlock = {sQ95_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_CELEBI] =
    {
        .title = COMPOUND_STRING("Voice of the Forest"),
        .summary = COMPOUND_STRING("The great tree once had a guardian."),
        .description = COMPOUND_STRING("A man in FORTREE says the great tree on ROUTE 120 once had a guardian, the voice of the forest. One day it slipped through time, to the cave where all things began."),
        .stages = sQ96_Stages,
        .unlock = {sQ96_Unlock, 3, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_JIRACHI] =
    {
        .title = COMPOUND_STRING("The Wishing Star"),
        .summary = COMPOUND_STRING("A star that grants wishes sleeps somewhere."),
        .description = COMPOUND_STRING("PROF. COZMO in FALLARBOR told an old tale: a star that grants wishes fell long ago, and sleeps where the meteors fell, behind the falling water."),
        .stages = sQ97_Stages,
        .unlock = {sQ97_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SURF_RACE_1] =
    {
        .title = COMPOUND_STRING("Riding the waves"),
        .summary = COMPOUND_STRING("Win a SURF RACE."),
        .description = COMPOUND_STRING("The SURF RACE runs from SLATEPORT's beach to the far end of ROUTE 108 and back. Come in first!"),
        .stages = sQ98_Stages,
        .unlock = {sQ98_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ98_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SURF_RACE_3] =
    {
        .title = COMPOUND_STRING("Making waves"),
        .summary = COMPOUND_STRING("Win three SURF RACES."),
        .description = COMPOUND_STRING("One win could be luck. The organiser on SLATEPORT's beach has a prize for three."),
        .stages = sQ99_Stages,
        .unlock = {sQ99_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ99_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SURF_RACE_10] =
    {
        .title = COMPOUND_STRING("Master of the waves"),
        .summary = COMPOUND_STRING("Win ten SURF RACES."),
        .description = COMPOUND_STRING("Ten wins would make you the champion of SLATEPORT's waters."),
        .stages = sQ100_Stages,
        .unlock = {sQ100_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ100_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_HO_OH_SKY] =
    {
        .title = COMPOUND_STRING("After the Rain"),
        .summary = COMPOUND_STRING("The RAINBOW WING stirs when the rain stops."),
        .description = COMPOUND_STRING("The POKéFAN left you the RAINBOW WING. It brought him to HO-OH; maybe it will take you somewhere too. Some say HO-OH flies where a rainbow follows the rain."),
        .rewardNote = COMPOUND_STRING("HO-OH, if caught"),
        .stages = sQ101_Stages,
        .unlock = {sQ101_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_NONE,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_MEWTWO] =
    {
        .title = COMPOUND_STRING("A Strong Presence"),
        .summary = COMPOUND_STRING("Something strong rests on a far island."),
        .description = COMPOUND_STRING("A SAILOR in LILYCOVE saw your MEW and told of an island far out at sea that shows itself only on some days. Something strong rests there, far from people."),
        .rewardNote = COMPOUND_STRING("MEWTWO, if caught"),
        .stages = sQ102_Stages,
        .unlock = {sQ102_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_FIELD_NOTES] =
    {
        .title = COMPOUND_STRING("Field notes"),
        .summary = COMPOUND_STRING("PROF. BIRCH's aide is filling the professor's notebook."),
        .description = COMPOUND_STRING("PROF. BIRCH's aide wants the notebook's first pages filled: which POKéMON live on the first routes out of LITTLEROOT. Seeing them is enough."),
        .stages = sQ103_Stages,
        .unlock = {sQ103_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ103_Items,
        .numRewardItems = 2,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_FIELD_NOTES_2] =
    {
        .title = COMPOUND_STRING("Field notes II"),
        .summary = COMPOUND_STRING("The aide wants notes on the desert and the ash."),
        .description = COMPOUND_STRING("PROF. BIRCH's aide called: the notebook needs the POKéMON of ROUTE 111's desert and ROUTE 113's ash grass."),
        .stages = sQ104_Stages,
        .unlock = {sQ104_Unlock, 2, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ104_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_FIELD_NOTES_3] =
    {
        .title = COMPOUND_STRING("Field notes III"),
        .summary = COMPOUND_STRING("The aide wants notes on the SAFARI ZONE."),
        .description = COMPOUND_STRING("PROF. BIRCH's aide called again: the last pages are for the SAFARI ZONE's POKéMON."),
        .stages = sQ105_Stages,
        .unlock = {sQ105_Unlock, 2, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ105_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SPORES] =
    {
        .title = COMPOUND_STRING("Spores in the woods"),
        .summary = COMPOUND_STRING("A mycologist in PETALBURG WOODS is short of mushrooms."),
        .description = COMPOUND_STRING("A mycologist on PETALBURG WOODS' west path studies the spores of the woods. She needs three TINY MUSHROOMS from around her path, and to see a SHROOMISH up close."),
        .stages = sQ106_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ106_Items,
        .numRewardItems = 2,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_HOMEWORK] =
    {
        .title = COMPOUND_STRING("The wind took my homework"),
        .summary = COMPOUND_STRING("Homework pages are blowing around RUSTBORO."),
        .description = COMPOUND_STRING("A page of homework blew to your feet in RUSTBORO. Its owner must be missing the rest."),
        .stages = sQ107_Stages,
        .unlock = {sQ107_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ107_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_WHICH_WAY] =
    {
        .title = COMPOUND_STRING("Which way will it grow?"),
        .summary = COMPOUND_STRING("Two boys on ROUTE 104 argue about WURMPLE."),
        .description = COMPOUND_STRING("Two boys on ROUTE 104's south shore can't agree: does a WURMPLE grow into BEAUTIFLY or DUSTOX? One of each would settle it."),
        .rewardNote = COMPOUND_STRING("SILVER POWDER for the first; 3 HONEY for both"),
        .stages = sQ108_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ108_Items,
        .numRewardItems = 2,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SABLEYE_STASH] =
    {
        .title = COMPOUND_STRING("The Sableye's stash"),
        .summary = COMPOUND_STRING("A SABLEYE snatched a gem in GRANITE CAVE."),
        .description = COMPOUND_STRING("A glint in GRANITE CAVE turned out to be a gem, and a SABLEYE snatched it from under your nose. Its trail of dropped gems leads deeper."),
        .stages = sQ109_Stages,
        .unlock = {sQ109_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ109_Items,
        .numRewardItems = 2,
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_TUNNEL_ECHO] =
    {
        .title = COMPOUND_STRING("The tunnel's echo"),
        .summary = COMPOUND_STRING("A musician records echoes in RUSTURF TUNNEL's rest house."),
        .description = COMPOUND_STRING("A young musician in ROUTE 116's TUNNELER'S REST HOUSE is making a song from the tunnel's echoes. He needs three voices: a WHISMUR's, a WINGULL's and a ZUBAT's."),
        .stages = sQ110_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ110_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_FAN_MAIL] =
    {
        .title = COMPOUND_STRING("Fan mail for STEVEN"),
        .summary = COMPOUND_STRING("DEVON's receptionist wrote STEVEN a fan letter."),
        .description = COMPOUND_STRING("DEVON's receptionist heard you're taking MR. STONE's LETTER to STEVEN. Her own fan letter could go along with it."),
        .stages = sQ111_Stages,
        .unlock = {sQ111_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ111_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_FAN_MAIL_2] =
    {
        .title = COMPOUND_STRING("Fan mail for STEVEN II"),
        .summary = COMPOUND_STRING("STEVEN came by DEVON."),
        .description = COMPOUND_STRING("DEVON's receptionist called: STEVEN came by DEVON, and she has something for you."),
        .stages = sQ112_Stages,
        .unlock = {sQ112_Unlock, 2, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ112_Items,
        .numRewardItems = 2,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_RYDEL_RUSH] =
    {
        .title = COMPOUND_STRING("Rydel's rush"),
        .summary = COMPOUND_STRING("RYDEL has three parcels that must go out fast."),
        .description = COMPOUND_STRING("RYDEL of MAUVILLE's bike shop has three parcels that must be delivered within 600 steps. A new bike's the perfect test."),
        .stages = sQ113_Stages,
        .unlock = {sQ113_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ113_Items,
        .numRewardItems = 1,
        .rewardMoney = 3000,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_END,
        .failable = TRUE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_RYDEL_RUSH_2] =
    {
        .title = COMPOUND_STRING("Rydel's rush II"),
        .summary = COMPOUND_STRING("RYDEL has a parcel for FORTREE."),
        .description = COMPOUND_STRING("RYDEL called: a parcel has to reach FORTREE's MART within 900 steps of leaving the shop."),
        .stages = sQ114_Stages,
        .unlock = {sQ114_Unlock, 2, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ114_Items,
        .numRewardItems = 1,
        .rewardMoney = 6000,
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_QUEST,
        .failable = TRUE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_FIRST_RIBBON] =
    {
        .title = COMPOUND_STRING("A first ribbon"),
        .summary = COMPOUND_STRING("A shy girl in VERDANTURF dreams of contests."),
        .description = COMPOUND_STRING("A shy girl outside VERDANTURF's BATTLE TENT dreams of entering a POKéMON CONTEST one day. First she wants to see how a POKéMON that truly loves its trainer looks."),
        .rewardNote = COMPOUND_STRING("a CUTE POSTER"),
        .stages = sQ115_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ115_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_FIRST_RIBBON_2] =
    {
        .title = COMPOUND_STRING("A first ribbon II"),
        .summary = COMPOUND_STRING("The shy girl is in LILYCOVE for her first contest."),
        .description = COMPOUND_STRING("The girl from VERDANTURF made it to LILYCOVE's CONTEST HALL. Her first contest is today."),
        .rewardNote = COMPOUND_STRING("a GLITTER MAT"),
        .stages = sQ116_Stages,
        .unlock = {sQ116_Unlock, 2, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ116_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_LOST_IN_ASH] =
    {
        .title = COMPOUND_STRING("Lost in the ash"),
        .summary = COMPOUND_STRING("A girl lost her SPINDA in ROUTE 113's ash."),
        .description = COMPOUND_STRING("A girl on ROUTE 113 lost her SPINDA in the ash grass. Every SPINDA's spots are different, and she knows hers by heart."),
        .stages = sQ117_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ117_Items,
        .numRewardItems = 2,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_TORKOAL_SMOKE] =
    {
        .title = COMPOUND_STRING("The Torkoal's smoke"),
        .summary = COMPOUND_STRING("An old woman's TORKOAL has lost its smoke."),
        .description = COMPOUND_STRING("The old woman by LAVARIDGE's hot springs says her old TORKOAL can't puff smoke any more. It needs a spark."),
        .rewardNote = COMPOUND_STRING("3 LAVA COOKIES for the CHARCOAL; a HEAT ROCK and a TORKOAL EGG for the ember"),
        .stages = sQ118_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ118_Items,
        .numRewardItems = 2,
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SUMMIT_PHOTO] =
    {
        .title = COMPOUND_STRING("The summit photo"),
        .summary = COMPOUND_STRING("A photographer wants a NUMEL at MT. CHIMNEY's crater."),
        .description = COMPOUND_STRING("A photographer on JAGGED PASS dreams of one picture: a NUMEL at MT. CHIMNEY's crater edge, with the lava behind it."),
        .stages = sQ119_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ119_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SANDSTORM] =
    {
        .title = COMPOUND_STRING("Lost in the sandstorm"),
        .summary = COMPOUND_STRING("VIVI WINSTRATE ran into the desert."),
        .description = COMPOUND_STRING("VICTORIA WINSTRATE says her youngest, VIVI, ran into ROUTE 111's desert after a TRAPINCH and hasn't come back."),
        .stages = sQ120_Stages,
        .unlock = {sQ120_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ120_Items,
        .numRewardItems = 2,
        .numStages = 3,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_OTHER_FOSSIL] =
    {
        .title = COMPOUND_STRING("The other fossil"),
        .summary = COMPOUND_STRING("A palaeontologist camps by the desert."),
        .description = COMPOUND_STRING("A palaeontologist camping at the desert's edge says the buried dig site by MIRAGE TOWER holds a second FOSSIL, the one you didn't take."),
        .rewardNote = COMPOUND_STRING("and the FOSSIL"),
        .stages = sQ121_Stages,
        .unlock = {sQ121_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ121_Items,
        .numRewardItems = 1,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_POND_DERBY] =
    {
        .title = COMPOUND_STRING("The pond derby"),
        .summary = COMPOUND_STRING("A poster: PETALBURG's pond derby wants an XL CORPHISH."),
        .description = COMPOUND_STRING("A poster in PETALBURG's POKéMON CENTER: the pond derby is looking for a CORPHISH of record size. Show it to the organiser by the pond."),
        .stages = sQ122_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ122_Items,
        .numRewardItems = 2,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_NOISE_AFTER_DARK] =
    {
        .title = COMPOUND_STRING("Noise after dark"),
        .summary = COMPOUND_STRING("Something roars in RUSTURF TUNNEL at night."),
        .description = COMPOUND_STRING("A camper in VERDANTURF can't sleep: every night a roar comes out of RUSTURF TUNNEL."),
        .stages = sQ123_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ123_Items,
        .numRewardItems = 2,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_OLD_RIVAL] =
    {
        .title = COMPOUND_STRING("Dad's old rival"),
        .summary = COMPOUND_STRING("An old trainer stopped you outside PETALBURG GYM."),
        .description = COMPOUND_STRING("An old trainer named HOLT lost to your father years ago. He wants to see what NORMAN's child is made of."),
        .stages = sQ124_Stages,
        .unlock = {sQ124_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ124_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_OLD_RIVAL_2] =
    {
        .title = COMPOUND_STRING("Dad's old rival II"),
        .summary = COMPOUND_STRING("HOLT wants a rematch in SOOTOPOLIS."),
        .description = COMPOUND_STRING("HOLT called: he's waiting outside SOOTOPOLIS GYM for a rematch."),
        .stages = sQ125_Stages,
        .unlock = {sQ125_Unlock, 2, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ125_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_SHIPS_LOG] =
    {
        .title = COMPOUND_STRING("The ship's log"),
        .summary = COMPOUND_STRING("A torn page of the ABANDONED SHIP's log."),
        .description = COMPOUND_STRING("A torn logbook page on the ABANDONED SHIP. The captain's last entries are scattered through the ship."),
        .rewardNote = COMPOUND_STRING("a SPELL TAG with the last page; 2 RARE CANDIES and a CLEANSE TAG in the cabin"),
        .stages = sQ126_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ126_Items,
        .numRewardItems = 3,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_RAFT] =
    {
        .title = COMPOUND_STRING("The raft that drifted"),
        .summary = COMPOUND_STRING("A fisherman is stranded on ROUTE 133."),
        .description = COMPOUND_STRING("A PACIFIDLOG fisherman's raft drifted off in the currents of ROUTE 133. He's stuck on a shoal, calling for help."),
        .stages = sQ127_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ127_Items,
        .numRewardItems = 2,
        .numStages = 2,
        .category = JADE_QUEST_SIDE,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_BERRY_CART] =
    {
        .title = COMPOUND_STRING("Berries for the cart"),
        .summary = COMPOUND_STRING("A berry cart in OLDALE wants one kind a day."),
        .description = COMPOUND_STRING("The old man with the berry cart by OLDALE's MART wants one BERRY of a different kind each day."),
        .rewardNote = COMPOUND_STRING("2 POKé BALLS or 2 POTIONS"),
        .stages = sQ128_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_APPRENTICE_SPAR] =
    {
        .title = COMPOUND_STRING("The apprentice's spar"),
        .summary = COMPOUND_STRING("RIKI's apprentice spars once a day."),
        .description = COMPOUND_STRING("RIKI's apprentice outside the coast house on ROUTE 106 names a type each day. Beat his POKéMON with one of that type leading."),
        .rewardNote = COMPOUND_STRING("3 FEATHERS of the day's stat"),
        .stages = sQ129_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_WEEKS_WANTED] =
    {
        .title = COMPOUND_STRING("This week's wanted"),
        .summary = COMPOUND_STRING("A SLATEPORT stall wants one item a week."),
        .description = COMPOUND_STRING("A stall keeper at SLATEPORT's market wants one item each week, and pays twice its price."),
        .rewardNote = COMPOUND_STRING("twice the item's price"),
        .stages = sQ130_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_EGGS_ON_ORDER] =
    {
        .title = COMPOUND_STRING("Eggs on order"),
        .summary = COMPOUND_STRING("A breeder in VERDANTURF wants hatched POKéMON."),
        .description = COMPOUND_STRING("A breeder in VERDANTURF's house wants to see a POKéMON hatched from an EGG, of a different kind each week."),
        .rewardNote = COMPOUND_STRING("EXP. CANDIES; now and then an EVERSTONE"),
        .stages = sQ131_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_SHOW_MOVE] =
    {
        .title = COMPOUND_STRING("Show me that move"),
        .summary = COMPOUND_STRING("The move relearner's granddaughter wants to see a move."),
        .description = COMPOUND_STRING("The move relearner's granddaughter in FALLARBOR wants to see a POKéMON that knows a certain move, a new one each week."),
        .stages = sQ132_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardItems = sQ132_Items,
        .numRewardItems = 1,
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_BIGGER_SMALLER] =
    {
        .title = COMPOUND_STRING("Bigger and smaller"),
        .summary = COMPOUND_STRING("A size collector in ROUTE 111's rest house."),
        .description = COMPOUND_STRING("A collector in ROUTE 111's rest house records POKéMON of unusual size. Each week he wants a small or a huge one of a named kind."),
        .rewardNote = COMPOUND_STRING("a BIG PEARL, STARDUST or a STAR PIECE"),
        .stages = sQ133_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_GYM_SPARRING] =
    {
        .title = COMPOUND_STRING("Gym sparring"),
        .summary = COMPOUND_STRING("A PETALBURG GYM trainee spars under a rule."),
        .description = COMPOUND_STRING("A trainee at PETALBURG GYM's entrance spars once a day under the day's rule: one POKéMON, one type, or a level limit."),
        .rewardNote = COMPOUND_STRING("sometimes an EXP. CANDY M"),
        .stages = sQ134_Stages,
        .unlock = {sQ134_Unlock, 1, FALSE},
        .pause = {NULL, 0, FALSE},
        .rewardMoney = 2000,
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_WEATHER_WATCH] =
    {
        .title = COMPOUND_STRING("Weather watch"),
        .summary = COMPOUND_STRING("The WEATHER INSTITUTE wants a weather report."),
        .description = COMPOUND_STRING("A scientist at the WEATHER INSTITUTE names a route and the season's weather each day. Be there while that weather holds."),
        .rewardNote = COMPOUND_STRING("a weather ROCK, then HONEY"),
        .stages = sQ135_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 2,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_TREEHOUSE] =
    {
        .title = COMPOUND_STRING("Treehouse supplies"),
        .summary = COMPOUND_STRING("FORTREE's carpenter needs materials."),
        .description = COMPOUND_STRING("FORTREE's carpenter needs materials for the treehouses, something new each week."),
        .rewardNote = COMPOUND_STRING("a FORTREE-made chair"),
        .stages = sQ136_Stages,
        .unlock = {sQ136_Unlock, 2, TRUE},
        .pause = {NULL, 0, FALSE},
        .rewardMoney = 1500,
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_POKEBLOCK_TASTING] =
    {
        .title = COMPOUND_STRING("Pokéblock tasting"),
        .summary = COMPOUND_STRING("The CONTEST HALL's assistant tastes POKéBLOCKS."),
        .description = COMPOUND_STRING("The judges' assistant in LILYCOVE's CONTEST HALL wants a POKéBLOCK of a certain colour and level each week."),
        .rewardNote = COMPOUND_STRING("a HEART SCALE and a scarf"),
        .stages = sQ137_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_SALVAGE] =
    {
        .title = COMPOUND_STRING("Deep-sea salvage"),
        .summary = COMPOUND_STRING("A PACIFIDLOG salvager marks a crate each day."),
        .description = COMPOUND_STRING("A salvager on PACIFIDLOG's rafts marks one of five spots on the sea floor each day. Dive for the crate."),
        .rewardNote = COMPOUND_STRING("PEARLS, a HEART SCALE or a NUGGET; rarely a DEEP SEA TOOTH or SCALE"),
        .stages = sQ138_Stages,
        .unlock = {NULL, 0, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
    [QUEST_REQ_SKY_COURIER] =
    {
        .title = COMPOUND_STRING("Sky courier"),
        .summary = COMPOUND_STRING("STERN's intern needs a parcel flown."),
        .description = COMPOUND_STRING("CAPT. STERN's intern in SLATEPORT's shipyard has a parcel each day for a hidden place. Soar there before the day is out."),
        .rewardNote = COMPOUND_STRING("FEATHERS and a GEM; rarely a BOTTLE CAP or ABILITY PATCH"),
        .stages = sQ139_Stages,
        .unlock = {sQ139_Unlock, 2, FALSE},
        .pause = {NULL, 0, FALSE},
        .numStages = 1,
        .category = JADE_QUEST_REQUEST,
        .giver = JADE_GIVER_SCRIPT,
        .repeat = JADE_REPEAT_NONE,
        .onFail = JADE_ONFAIL_RESTART_STAGE,
        .failable = FALSE,
        .redo = TRUE,
        .cooldownDays = 0,
    },
};

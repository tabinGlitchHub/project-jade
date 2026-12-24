#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "item.h"
#include "money.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "jade_champion.h"
#include "constants/jade_rogue.h"
#include "constants/opponents.h"

// Project Jade: the "Jade battle test" debug script (data/scripts/debug.inc) sets up a quick
// in-game battle test. Its setup part must give the party, all 8 badges (so the Lv50 party obeys:
// battle_util.c GetAttackerObedienceForAction; tests can't show it, recorded battles always obey),
// balls and fast options, and only once.

TEST("Jade battle test setup gives the test party, badges, balls and fast options once")
{
    ZeroPlayerPartyMons();

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeBattleTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_ALAKAZAM);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 50);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1), MOVE_PSYCHIC);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MOVE2), MOVE_EARTHQUAKE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_MOVE4), MOVE_TOXIC);
    EXPECT(CheckBagHasItem(ITEM_ULTRA_BALL, 20));
    EXPECT(FlagGet(FLAG_SYS_POKEMON_GET));
    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
        EXPECT(FlagGet(flag));
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsTextSpeed, (u32)OPTIONS_TEXT_SPEED_INSTANT);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsAnimSpeed, (u32)OPTIONS_ANIM_SPEED_X8);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsBattleSceneOff, (u32)FALSE);

    // A second run with a party already present changes nothing, so the player's own option
    // choices survive repeated tests.
    gSaveBlock2Ptr->optionsAnimSpeed = OPTIONS_ANIM_SPEED_X2;
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeBattleTest_Setup;
    );
    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ((u32)gSaveBlock2Ptr->optionsAnimSpeed, (u32)OPTIONS_ANIM_SPEED_X2);
}

// Project Jade (G10-a): the rogue Zorua test ROM (`jade.py play --rogue`) starts at Oldale's west exit with
// this setup: the vanilla story state just after the Pokédex and Running Shoes, Petalburg untouched.
TEST("Jade rogue test setup leaves the vanilla state after the Pokédex, with Petalburg and the Zorua untouched")
{
    ZeroPlayerPartyMons();
    gSaveBlock2Ptr->playerGender = MALE;

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeRogueTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MUDKIP);
    EXPECT(FlagGet(FLAG_SYS_POKEDEX_GET));
    EXPECT(FlagGet(FLAG_ADVENTURE_STARTED));
    EXPECT(FlagGet(FLAG_SYS_B_DASH));
    // The trucks in front of the houses are gone, as after the intro.
    EXPECT(FlagGet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK));
    EXPECT(FlagGet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK));
    EXPECT_EQ(VarGet(VAR_BIRCH_LAB_STATE), 5);
    EXPECT_EQ(VarGet(VAR_LITTLEROOT_TOWN_STATE), 4);
    EXPECT(CheckBagHasItem(ITEM_POKE_BALL, 5));
    EXPECT(CheckBagHasItem(ITEM_TM09, 1));
    // Petalburg as in a new game: Norman and Wally first, then Scott; the rogue Zorua not met.
    EXPECT_EQ(VarGet(VAR_PETALBURG_CITY_STATE), 0);
    EXPECT_EQ(VarGet(VAR_PETALBURG_GYM_STATE), 0);
    EXPECT_EQ(VarGet(VAR_SCOTT_PETALBURG_ENCOUNTER), 0);
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_NONE);
}

// Project Jade (G11): `jade.py play --soar` and `--lati` start from this setup, holding the title;
// the debug menu's champion scripts call the dev tools in src/jade_champion.c.
TEST("Jade champion test setup holds the title after the game is cleared, and its dev tools work")
{
    ZeroPlayerPartyMons();
    gSaveBlock2Ptr->playerGender = MALE;

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeChampionTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), PARTY_SIZE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 75);
    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
        EXPECT(FlagGet(flag));
    EXPECT(FlagGet(FLAG_SYS_GAME_CLEAR));
    EXPECT(FlagGet(FLAG_ENTERED_ELITE_FOUR));
    EXPECT(FlagGet(FLAG_SYS_POKENAV_GET));
    EXPECT(FlagGet(FLAG_JADE_CHAMPION));
    EXPECT(FlagGet(FLAG_JADE_CHAMPION_ONCE));
    EXPECT(FlagGet(FLAG_ENABLE_LEAGUE_MATCH_CALL));
    EXPECT(!FlagGet(FLAG_JADE_LEAGUE_PENDING));
    EXPECT_EQ(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_WALLACE);
    EXPECT(CheckBagHasItem(ITEM_FULL_RESTORE, 30));

    JadeChampion_DevQueueChallenger(NULL);
    EXPECT(FlagGet(FLAG_JADE_LEAGUE_PENDING));
    EXPECT_GE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_WALLACE);
    EXPECT_LT(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_COUNT);
    JadeChampion_DevAbsenceSoon(NULL);
    EXPECT_EQ(VarGet(VAR_JADE_LEAGUE_STEPS), JADE_LEAGUE_ABSENCE_STEPS - 10);

    JadeChampion_DevPromoteEliteFour(NULL);
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION));
    EXPECT(!FlagGet(FLAG_JADE_LEAGUE_PENDING));
    EXPECT_GE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_FIRST_E4);
    EXPECT_NE(JadeChampion_GetStandIn(VarGet(VAR_JADE_CHAMPION) - JADE_CHAMP_FIRST_E4), JADE_E4_ORIGINAL);

    JadeChampion_DevNeverChampion(NULL);
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION_ONCE));
    EXPECT(!FlagGet(FLAG_JADE_CHAMPION_FIXED));
    EXPECT_EQ(VarGet(VAR_JADE_E4_LINEUP), 0);
    JadeChampion_PickChampion();
    EXPECT_LE(VarGet(VAR_JADE_CHAMPION), JADE_CHAMP_LAST_FTC);

    JadeChampion_DevNeverChampion(NULL);
    VarSet(VAR_JADE_CHAMPION, JADE_CHAMP_NONE);
}

// Project Jade (G12): `jade.py play --riki` starts on Route 106 at Riki's door with this setup: the vanilla
// story state just after Mr. Briney's first sail to Dewford, with Riki not met yet.
TEST("Jade Riki test setup leaves the vanilla state after the first sail to Dewford")
{
    ZeroPlayerPartyMons();
    gSaveBlock2Ptr->playerGender = MALE;

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeRikiTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 4);
    EXPECT(FlagGet(FLAG_BADGE01_GET));
    EXPECT(!FlagGet(FLAG_BADGE02_GET));
    EXPECT(FlagGet(FLAG_SYS_POKENAV_GET));
    EXPECT(FlagGet(FLAG_RECOVERED_DEVON_GOODS));
    EXPECT(!FlagGet(FLAG_DEVON_GOODS_STOLEN));
    EXPECT(!FlagGet(FLAG_DELIVERED_STEVEN_LETTER));
    EXPECT(!FlagGet(FLAG_DELIVERED_DEVON_GOODS));
    EXPECT(CheckBagHasItem(ITEM_LETTER, 1));
    EXPECT(CheckBagHasItem(ITEM_DEVON_PARTS, 1));
    EXPECT_EQ(VarGet(VAR_PETALBURG_GYM_STATE), 3);
    EXPECT_EQ(VarGet(VAR_RUSTBORO_CITY_STATE), 8);
    EXPECT_EQ(VarGet(VAR_BOARD_BRINEY_BOAT_STATE), 0);
    // Mr. Briney waits at Dewford's dock, not at his house or on Route 104.
    EXPECT(!FlagGet(FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN));
    EXPECT(FlagGet(FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY));
    EXPECT(FlagGet(FLAG_HIDE_ROUTE_104_MR_BRINEY));
    EXPECT(!FlagGet(FLAG_JADE_RIKI_MET));
    EXPECT(!HasTrainerBeenFought(TRAINER_JADE_RIKI));
    EXPECT_GE(GetMoney(&gSaveBlock1Ptr->money), 20000);
}

// Project Jade (goal 7): `jade.py play --lisia` starts in Slateport below the north exit with this setup: the
// vanilla story just after the Devon Parts went to Capt. Stern and Scott's talk outside the museum.
TEST("Jade Lisia test setup leaves the vanilla state after the Devon Parts are delivered")
{
    ZeroPlayerPartyMons();
    gSaveBlock2Ptr->playerGender = MALE;

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeLisiaTest_Setup;
    );

    EXPECT(FlagGet(FLAG_BADGE01_GET));
    EXPECT(FlagGet(FLAG_BADGE02_GET));
    EXPECT(!FlagGet(FLAG_BADGE03_GET));
    EXPECT(FlagGet(FLAG_DELIVERED_STEVEN_LETTER));
    EXPECT(FlagGet(FLAG_DELIVERED_DEVON_GOODS));
    EXPECT(!CheckBagHasItem(ITEM_LETTER, 1));
    EXPECT(!CheckBagHasItem(ITEM_DEVON_PARTS, 1));
    EXPECT_EQ(VarGet(VAR_PETALBURG_GYM_STATE), 4);
    EXPECT_EQ(VarGet(VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE), 2);
    EXPECT_EQ(VarGet(VAR_SCOTT_STATE), 2);
    // Mr. Briney waits on Route 109, not in Dewford.
    EXPECT(FlagGet(FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN));
    EXPECT(!FlagGet(FLAG_HIDE_ROUTE_109_MR_BRINEY));
    EXPECT(!FlagGet(FLAG_JADE_GIFT_TM_DAZZLING_GLEAM));
    EXPECT(!CheckBagHasItem(ITEM_TM_DAZZLING_GLEAM, 1));
}

TEST("Jade Shelly test setup is the Meteor boot's story with rogue Zorua meeting 4 done and Aqua in the Weather Institute (G10-g)")
{
    ZeroPlayerPartyMons(); // the setups add to the party; another test may have left it full
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeShellyTest_Setup;
    );

    EXPECT(FlagGet(FLAG_DELIVERED_DEVON_GOODS));
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_STAR);
    EXPECT_EQ(VarGet(VAR_WEATHER_INSTITUTE_STATE), 0);
    EXPECT(!FlagGet(FLAG_HIDE_ROUTE_119_TEAM_AQUA));
    EXPECT_EQ(GetMonData(&gPlayerParty[CalculatePlayerPartyCount() - 1], MON_DATA_SPECIES), SPECIES_MANECTRIC);
}

TEST("Jade Hideout test setup is the Shelly boot's story with rogue Zorua meeting 5 done and Tabitha unbeaten (G10-h)")
{
    ZeroPlayerPartyMons(); // the setups add to the party; another test may have left it full
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeHideoutTest_Setup;
    );

    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_SHELLY);
    EXPECT(FlagGet(FLAG_HIDE_ROUTE_119_TEAM_AQUA));
    EXPECT(!FlagGet(FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS));
    EXPECT(!HasTrainerBeenFought(TRAINER_TABITHA_MAGMA_HIDEOUT));
    // Six Pokémon, all at Tabitha's level, so choosing three (Normal) to five (Radical) is a real choice.
    EXPECT_EQ(CalculatePlayerPartyCount(), PARTY_SIZE);
    for (u32 i = 0; i < PARTY_SIZE; i++)
        EXPECT_GE(GetMonData(&gPlayerParty[i], MON_DATA_LEVEL), 32);
}

TEST("Jade Pillar test setup is the Hideout boot's story with meeting 6 done and Rayquaza still asleep (G10-i)")
{
    ZeroPlayerPartyMons(); // the setups add to the party; another test may have left it full
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadePillarTest_Setup;
    );

    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_FAIR);
    EXPECT(HasTrainerBeenFought(TRAINER_TABITHA_MAGMA_HIDEOUT));
    // Vanilla's summit trigger is armed: Wallace opened the pillar, Rayquaza hasn't been woken.
    EXPECT_EQ(VarGet(VAR_SOOTOPOLIS_CITY_STATE), 4);
    EXPECT_EQ(VarGet(VAR_SKY_PILLAR_STATE), 0);
    EXPECT_EQ(VarGet(VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE), 0);
    EXPECT(FlagGet(FLAG_BADGE07_GET));
    EXPECT(!FlagGet(FLAG_BADGE08_GET));
    for (u32 i = 0; i < CalculatePlayerPartyCount(); i++)
        EXPECT_GE(GetMonData(&gPlayerParty[i], MON_DATA_LEVEL), 45);
}

TEST("Jade Sootopolis test setup is the Pillar boot's story with meeting 7 and vanilla's Rayquaza scene done (G10-j)")
{
    ZeroPlayerPartyMons(); // the setups add to the party; another test may have left it full
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeSootoTest_Setup;
    );

    // SootopolisCity_OnFrame's meeting 8 entry is armed: the stage, and vanilla's Rayquaza entry done.
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_STANDIN);
    EXPECT_EQ(VarGet(VAR_SKY_PILLAR_STATE), 3);
    EXPECT_EQ(VarGet(VAR_SOOTOPOLIS_CITY_STATE), 5);
    EXPECT_NE(VarGet(VAR_SOOTOPOLIS_CITY_STATE), 1);
    EXPECT(!FlagGet(FLAG_LEGENDARIES_IN_SOOTOPOLIS));
    EXPECT(FlagGet(FLAG_HIDE_SOOTOPOLIS_CITY_RAYQUAZA));
    EXPECT(!FlagGet(FLAG_BADGE08_GET));
    // Room for Zorua in the party.
    EXPECT_EQ(CalculatePlayerPartyCount(), 5);
}

TEST("Jade Meteor test setup is the Net boot's story with rogue Zorua meeting 3 done (G10-f)")
{
    ZeroPlayerPartyMons(); // the setups add to the party; another test may have left it full
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeMeteorTest_Setup;
    );

    EXPECT(FlagGet(FLAG_DELIVERED_DEVON_GOODS));
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_NET);
    EXPECT_EQ(VarGet(VAR_METEOR_FALLS_STATE), 0);
    EXPECT(!FlagGet(FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA));
    EXPECT(!FlagGet(FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO));
}

TEST("Jade Net test setup is the Lisia boot's story with rogue Zorua meeting 2 done (G10-e)")
{
    ZeroPlayerPartyMons(); // the setups add to the party; another test may have left it full
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeNetTest_Setup;
    );

    EXPECT(FlagGet(FLAG_BADGE02_GET));
    EXPECT(FlagGet(FLAG_DELIVERED_DEVON_GOODS));
    EXPECT_EQ(VarGet(VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE), 2);
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_KADABRA);
    EXPECT_EQ(GetMonData(&gPlayerParty[CalculatePlayerPartyCount() - 1], MON_DATA_SPECIES), SPECIES_MIGHTYENA);
}

TEST("Jade Granite test setup is the Riki boot's story with rogue Zorua meeting 1 done (G10-d)")
{
    ZeroPlayerPartyMons(); // the setups add to the party; another test may have left it full
    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeGraniteTest_Setup;
    );

    EXPECT(FlagGet(FLAG_BADGE01_GET));
    EXPECT(!FlagGet(FLAG_BADGE02_GET));
    EXPECT(!FlagGet(FLAG_DELIVERED_STEVEN_LETTER));
    EXPECT(CheckBagHasItem(ITEM_LETTER, 1));
    EXPECT_EQ(VarGet(VAR_JADE_ROGUE_ZORUA), JADE_ROGUE_RETURNED);
    EXPECT(!CheckBagHasItem(ITEM_TWISTED_SPOON, 1));
    EXPECT(CheckBagHasItem(ITEM_POKE_BALL, 10));
    EXPECT_EQ(GetMonData(&gPlayerParty[CalculatePlayerPartyCount() - 1], MON_DATA_SPECIES), SPECIES_MIGHTYENA);
}

// Project Jade (G6-f): the Cosmic Reversion test (`jade.py play --deoxys`, R+Start > Scripts > Jade Deoxys test) needs
// a Deoxys holding the Cosmic Rune up front (Theta Deoxys in battle), the partner that takes the ability beside it,
// and the Neutralizing Gas holder and a Deoxys without the rune (Protean) in the back. Every species it gives must
// be enabled in the real game (Gen 1-3): a disabled one hangs `givemon` there, which this test ROM (every species on)
// wouldn't show.
TEST("Jade Deoxys test setup gives a Cosmic Rune Deoxys and the partners that take its ability away")
{
    ZeroPlayerPartyMons();

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeDeoxysTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 4);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_DEOXYS_NORMAL);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_COSMIC_RUNE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1), MOVE_COSMIC_POWER);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MOVE1), MOVE_GASTRO_ACID);
    EXPECT_EQ(GetMonAbility(&gParties[B_TRAINER_PLAYER][2]), ABILITY_NEUTRALIZING_GAS);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_SPECIES), SPECIES_DEOXYS_NORMAL);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT_EQ(GetMonAbility(&gParties[B_TRAINER_PLAYER][3]), ABILITY_PROTEAN);
    for (u32 i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        EXPECT_LE((u32)gSpeciesInfo[species].natDexNum, (u32)NATIONAL_DEX_DEOXYS); // Gen 1-3, enabled in the real game
    }
    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
        EXPECT(FlagGet(flag));
}

// Project Jade (G21): the bag's party panel boot (`jade.py play --bag`) needs six party slots with an egg, a TM a
// party member already knows, and berries. Gen 1-3 species only.
TEST("Jade bag test setup gives a varied party, an egg, TMs and berries")
{
    ZeroPlayerPartyMons();

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeBagTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 6);
    EXPECT(GetMonData(&gParties[B_TRAINER_PLAYER][5], MON_DATA_IS_EGG));
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_MOVE1), MOVE_SHADOW_BALL);
    EXPECT(CheckBagHasItem(ITEM_TM_SHADOW_BALL, 1));
    EXPECT(CheckBagHasItem(ITEM_OCCA_BERRY, 1));
    for (u32 i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        EXPECT_LE((u32)gSpeciesInfo[species].natDexNum, (u32)NATIONAL_DEX_DEOXYS);
    }
}

// Project Jade (G21-d): the evolve boot (`jade.py play --evolve`) needs Bulbasaur and Charmander one experience
// point short of Lv16, Charmander holding the Exp. Share so both level up from one Wurmple.
TEST("Jade evolve test setup leaves Bulbasaur and Charmander one point short of Lv16")
{
    ZeroPlayerPartyMons();

    RUN_OVERWORLD_SCRIPT(
        call Debug_EventScript_JadeEvolveTest_Setup;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    for (u32 i = 0; i < 2; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 15);
        EXPECT_EQ(GetMonData(mon, MON_DATA_EXP), gExperienceTables[gSpeciesInfo[species].growthRate][16] - 1);
    }
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_EXP_SHARE);
}

Debug_MessageEnd:
	waitmessage
	waitbuttonpress
	releaseall
	end

Debug_ShowFieldMessageStringVar4::
	special ShowFieldMessageStringVar4
	goto Debug_MessageEnd

Debug_CheatStart::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_ADVENTURE_STARTED
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setvar VAR_BIRCH_LAB_STATE, 2
	setvar VAR_ROUTE101_STATE, 3
	givemon SPECIES_TREECKO, 20, ITEM_NONE
	givemon SPECIES_TORCHIC, 20, ITEM_NONE
	givemon SPECIES_MUDKIP, 20, ITEM_NONE
	givemon SPECIES_WAILMER, 20, ITEM_NONE, move1 = MOVE_SURF, move2 = MOVE_WATERFALL, move3 = MOVE_DIVE, move4 = MOVE_STRENGTH
	givemon SPECIES_TROPIUS, 20, ITEM_NONE, move1 = MOVE_FLY, move2 = MOVE_CUT, move3 = MOVE_ROCK_SMASH, move4 = MOVE_FLASH
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 2
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setvar VAR_LITTLEROOT_TOWN_STATE, 4 @ 4: Received Running Shoes
	setvar VAR_LITTLEROOT_INTRO_STATE, 7 @ 7: Told to go meet rival
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2 @ 2: Met Rival's Mom (and is corresponding gender)
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2 @ 2: Met Rival's Mom (and is corresponding gender)
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4 @ 4: Received Pokedex
	setflag FLAG_RECEIVED_BIKE
	additem ITEM_ACRO_BIKE
	setvar VAR_BRINEY_HOUSE_STATE, 1
	setvar VAR_ROUTE116_STATE, 2
	setflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_VISITED_LITTLEROOT_TOWN
	setflag FLAG_VISITED_OLDALE_TOWN
	setflag FLAG_VISITED_DEWFORD_TOWN
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	setflag FLAG_VISITED_PETALBURG_CITY
	setflag FLAG_VISITED_SLATEPORT_CITY
	setflag FLAG_VISITED_MAUVILLE_CITY
	setflag FLAG_VISITED_RUSTBORO_CITY
	setflag FLAG_VISITED_FORTREE_CITY
	setflag FLAG_VISITED_LILYCOVE_CITY
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	release
	end

Debug_CheatStartFrlg::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_PALLET_LADY_NOT_BLOCKING_SIGN
	setflag FLAG_OPENED_START_MENU
	setflag FLAG_VISITED_OAKS_LAB
	setflag FLAG_BEAT_RIVAL_IN_OAKS_LAB
	givemon SPECIES_BULBASAUR, 20, ITEM_NONE
	givemon SPECIES_CHARMANDER, 20, ITEM_NONE
	givemon SPECIES_SQUIRTLE, 20, ITEM_NONE
	givemon SPECIES_PSYDUCK, 20, ITEM_NONE, move1 = MOVE_SURF, move2 = MOVE_WATERFALL, move3 = MOVE_STRENGTH, move4 = MOVE_ROCK_SMASH
	givemon SPECIES_FARFETCHD, 20, ITEM_NONE, move1 = MOVE_FLY, move2 = MOVE_CUT, move3 = MOVE_FLASH, move4 = MOVE_FURY_ATTACK
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	setflag FLAG_HIDE_RIVAL_IN_LAB
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 1 @ prevents Oak scene when trying to enter Route 1
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6 @ state after handing in parcel and getting pokedex
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 2
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1
	setvar VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 1
	setvar VAR_MAP_SCENE_ROUTE22, 1
	setvar VAR_MAP_SCENE_POKEMON_CENTER_TEALA, 1 @ end
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_SYS_B_DASH
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_GOT_BIKE_VOUCHER
	setflag FLAG_GOT_BICYCLE
	additem ITEM_BICYCLE
	setflag FLAG_WORLD_MAP_PALLET_TOWN
	setflag FLAG_WORLD_MAP_VIRIDIAN_CITY
	setflag FLAG_WORLD_MAP_PEWTER_CITY
	setflag FLAG_WORLD_MAP_ROUTE4_POKEMON_CENTER_1F
	setflag FLAG_WORLD_MAP_CERULEAN_CITY
	setflag FLAG_WORLD_MAP_VERMILION_CITY
	setflag FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F
	setflag FLAG_WORLD_MAP_LAVENDER_TOWN
	setflag FLAG_WORLD_MAP_CELADON_CITY
	setflag FLAG_WORLD_MAP_FUCHSIA_CITY
	setflag FLAG_WORLD_MAP_SAFFRON_CITY
	setflag FLAG_WORLD_MAP_CINNABAR_ISLAND
	setflag FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR
	setflag FLAG_WORLD_MAP_ONE_ISLAND
	setflag FLAG_WORLD_MAP_TWO_ISLAND
	setflag FLAG_WORLD_MAP_THREE_ISLAND
	setflag FLAG_WORLD_MAP_FOUR_ISLAND
	setflag FLAG_WORLD_MAP_FIVE_ISLAND
	setflag FLAG_WORLD_MAP_SIX_ISLAND
	setflag FLAG_WORLD_MAP_SEVEN_ISLAND
	release
	end

Debug_FlagsNotSetOverworldConfigMessage::
	message Debug_FlagsNotSetOverworldConfigMessage_Text
	goto Debug_MessageEnd

Debug_FlagsNotSetOverworldConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable flag in:\l"
	.string "'include/config/overworld.h'!$"

Debug_FlagsNotSetBattleConfigMessage::
	message Debug_FlagsNotSetBattleConfigMessage_Text
	goto Debug_MessageEnd

Debug_FlagsNotSetBattleConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable flag in:\l"
	.string "'include/config/battle.h'!$"

Debug_VarsNotSetBattleConfigMessage::
	message Debug_VarsNotSetBattleConfigMessage_Text
	goto Debug_MessageEnd

Debug_VarsNotSetBattleConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable var in:\l"
	.string "'include/config/battle.h'!$"

Debug_BoxFilledMessage::
	message Debug_BoxFilledMessage_Text
	goto Debug_MessageEnd

Debug_BoxFilledMessage_Text:
	.string "Storage boxes filled!$"

Debug_EventScript_CheckEVs::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_CheckEVs_End
	callnative Script_GetChosenMonOffensiveEVs
	msgbox Debug_EventScript_Text_OffensiveEVs, MSGBOX_DEFAULT
	callnative Script_GetChosenMonDefensiveEVs
	msgbox Debug_EventScript_Text_DefensiveEVs, MSGBOX_DEFAULT
Debug_EventScript_CheckEVs_End::
	releaseall
	end

Debug_EventScript_Text_OffensiveEVs:
	.string "ATK EVs: {STR_VAR_1}, SPATK EVs: {STR_VAR_2}, SPEED EVs: {STR_VAR_3}$"

Debug_EventScript_Text_DefensiveEVs:
	.string "HP EVs: {STR_VAR_1}, DEF EVs: {STR_VAR_2}, SPDEF EVs: {STR_VAR_3}$"

Debug_EventScript_CheckIVs::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_CheckIVs_End
	callnative Script_GetChosenMonOffensiveIVs
	msgbox Debug_EventScript_Text_OffensiveIVs, MSGBOX_DEFAULT
	callnative Script_GetChosenMonDefensiveIVs
	msgbox Debug_EventScript_Text_DefensiveIVs, MSGBOX_DEFAULT
Debug_EventScript_CheckIVs_End::
	releaseall
	end

Debug_EventScript_Text_OffensiveIVs:
	.string "ATK IVs: {STR_VAR_1}, SPATK IVs: {STR_VAR_2}, SPEED IVs: {STR_VAR_3}$"

Debug_EventScript_Text_DefensiveIVs:
	.string "HP IVs: {STR_VAR_1}, DEF IVs: {STR_VAR_2}, SPDEF IVs: {STR_VAR_3}$"

@ Project Jade: quick battle test. Debug menu (R+Start) > Scripts > Jade battle test.
@ First run (empty party, e.g. right after Quickstart): gives a Lv50 test party with flashy moves,
@ 20 Ultra Balls, and sets Text Speed INSTANT + Battle Scene x8. Every run: heals the party and
@ starts a wild battle. Change the speed in Options to compare; later runs keep your choice.
Debug_EventScript_Script_1::
	call Debug_EventScript_JadeBattleTest_Setup
	special HealPlayerParty
	setwildbattle SPECIES_SNORLAX, 40
	dowildbattle
	release
	end

@ Test party, balls and fast options, only when the party is empty. test/jade_debug_battle_test.c
Debug_EventScript_JadeBattleTest_Setup::
	getpartysize
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_JadeBattleTest_SetupDone
	givemon SPECIES_ALAKAZAM, 50, move1=MOVE_PSYCHIC, move2=MOVE_THUNDER_PUNCH, move3=MOVE_CALM_MIND, move4=MOVE_RECOVER
	givemon SPECIES_GYARADOS, 50, move1=MOVE_SURF, move2=MOVE_EARTHQUAKE, move3=MOVE_DRAGON_DANCE, move4=MOVE_HYPER_BEAM
	givemon SPECIES_GARDEVOIR, 50, move1=MOVE_MOONBLAST, move2=MOVE_THUNDERBOLT, move3=MOVE_WILL_O_WISP, move4=MOVE_TOXIC
	setflag FLAG_SYS_POKEMON_GET
	@ All 8 badges: with B_OBEDIENCE_MECHANICS GEN_LATEST even the player's own Pokemon disobey above
	@ the badge level cap (by met level), so a Lv50 test party needs every badge to obey.
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	additem ITEM_ULTRA_BALL, 20
	callnative Debug_JadeSetFastOptions
Debug_EventScript_JadeBattleTest_SetupDone:
	return

@ Project Jade (G10-a): the rogue Zorua test ROM (`jade.py play --rogue`, src/jade_dev.c) runs this once at
@ Oldale Town's west exit. The story state is what the vanilla scripts leave set after the intro, Birch's
@ rescue, the rival on Route 103, the Pokédex, Mom's Running Shoes and Oldale's Potion, in that order (each
@ block names its source). Petalburg is untouched: Norman, Wally and Scott come as in a normal game. Extras
@ for the test, not story: a Lv10 party, a few Potions and TM09 (to see the TM pocket go and come back).
Debug_EventScript_JadeRogueTest::
	call Debug_EventScript_JadeRogueTest_Setup
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeRogueTest_Setup::
	@ The intro: truck, Mom, wall clock, the rival's house (jade_nuzlocke.inc, the same as a run's skipped intro)
	call EventScript_JadeSkipIntro_SetState
	@ Route101_EventScript_BirchsBag (the starter) and the Running Shoes talk's bedroom flags
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	givemon SPECIES_MUDKIP, 10, ITEM_NONE
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setvar VAR_ROUTE101_STATE, 3
	call_if_eq VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2, Route101_EventScript_HideMayInBedroom
	call_if_eq VAR_LITTLEROOT_HOUSES_STATE_MAY, 2, Route101_EventScript_HideBrendanInBedroom
	@ Birch's lab: "go see your rival"
	clearflag FLAG_HIDE_ROUTE_101_BOY
	@ Littleroot on the way out (VAR_LITTLEROOT_RIVAL_STATE 3)
	setflag FLAG_RIVAL_LEFT_FOR_ROUTE103
	@ Route103_EventScript_RivalEnd
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setflag FLAG_DEFEATED_RIVAL_ROUTE103
	@ Birch's lab: the Pokédex and the rival's Poké Balls
	setvar VAR_BIRCH_LAB_STATE, 5
	setflag FLAG_ADVENTURE_STARTED
	setvar VAR_OLDALE_TOWN_STATE, 1
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4
	additem ITEM_POKE_BALL, 5
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 1
	@ Littleroot: Mom's Running Shoes; the rival is no longer waiting in Oldale
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setvar VAR_LITTLEROOT_TOWN_STATE, 4
	setvar VAR_OLDALE_RIVAL_STATE, 2
	setflag FLAG_HIDE_OLDALE_TOWN_RIVAL
	@ Oldale: the Mart employee's Potion
	setflag FLAG_RECEIVED_POTION_OLDALE
	additem ITEM_POTION
	@ Test extras
	givemon SPECIES_ZIGZAGOON, 10, ITEM_ORAN_BERRY
	additem ITEM_POTION, 4
	additem ITEM_TM09
	special HealPlayerParty
	return

@ `jade.py play --riki` (src/jade_dev.c): Route 106 at Riki's door (G12), the story just after Mr. Briney's
@ first sail to Dewford. Each block repeats what the named vanilla script sets, in story order.
Debug_EventScript_JadeRikiTest::
	call Debug_EventScript_JadeRikiTest_Setup
	msgbox Debug_Text_JadeRikiTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_riki.c
Debug_EventScript_JadeRikiTest_Setup::
	call Debug_EventScript_JadeRogueTest_Setup
	@ Route101_EventScript_BirchsBag: the starter is Mudkip
	setvar VAR_STARTER_MON, 2
	@ PetalburgCity_Gym_EventScript_BeginWallyTutorial, PetalburgCity_EventScript_WallyTutorial and
	@ PetalburgCity_Gym_EventScript_ReturnFromWallyTutorial
	setflag FLAG_VISITED_PETALBURG_CITY
	setflag FLAG_HIDE_PETALBURG_CITY_WALLYS_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setvar VAR_PETALBURG_CITY_STATE, 3
	setflag FLAG_HIDE_PETALBURG_CITY_WALLY
	setflag FLAG_HIDE_PETALBURG_GYM_WALLY
	setvar VAR_PETALBURG_GYM_STATE, 2
	@ PetalburgCity_EventScript_Scott
	setvar VAR_SCOTT_STATE, 1
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
	@ Petalburg Woods: the Aqua grunt and the Devon researcher's Great Ball
	settrainerflag TRAINER_GRUNT_PETALBURG_WOODS
	setflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	setflag FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE
	setvar VAR_PETALBURG_WOODS_STATE, 1
	additem ITEM_GREAT_BALL
	@ RustboroCity_Gym_EventScript_RoxanneDefeated, RustboroCity_Gym_EventScript_RegisterRoxanne
	setflag FLAG_VISITED_RUSTBORO_CITY
	settrainerflag TRAINER_ROXANNE_1
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setvar VAR_RUSTBORO_CITY_STATE, 1
	addvar VAR_PETALBURG_GYM_STATE, 1
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	additem ITEM_TM_ROCK_TOMB
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	@ Rustboro: the Devon Goods are stolen; Mr. Briney on Route 116
	setflag FLAG_DEVON_GOODS_STOLEN
	setflag FLAG_INTERACTED_WITH_DEVON_EMPLOYEE_GOODS_STOLEN
	setvar VAR_RUSTBORO_CITY_STATE, 3
	setflag FLAG_HIDE_RUSTBORO_CITY_AQUA_GRUNT
	setvar VAR_ROUTE116_STATE, 2
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	@ RusturfTunnel: the grunt returns the goods
	settrainerflag TRAINER_GRUNT_RUSTURF_TUNNEL
	setvar VAR_RUSTURF_TUNNEL_STATE, 3
	setflag FLAG_HIDE_RUSTURF_TUNNEL_AQUA_GRUNT
	setflag FLAG_HIDE_RUSTURF_TUNNEL_BRINEY
	setflag FLAG_HIDE_RUSTURF_TUNNEL_PEEKO
	additem ITEM_DEVON_PARTS
	clearflag FLAG_DEVON_GOODS_STOLEN
	setflag FLAG_RECOVERED_DEVON_GOODS
	setvar VAR_RUSTBORO_CITY_STATE, 4
	setvar VAR_BRINEY_HOUSE_STATE, 1
	setflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	@ Rustboro: the goods back to the Devon employee
	setflag FLAG_RETURNED_DEVON_GOODS
	setflag FLAG_HIDE_RUSTBORO_CITY_DEVON_EMPLOYEE_1
	setvar VAR_RUSTBORO_CITY_STATE, 5
	additem ITEM_GREAT_BALL
	@ RustboroCity_DevonCorp_3F: the Letter and the PokéNav
	additem ITEM_LETTER
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HIDE_RUSTBORO_CITY_POKEMON_SCHOOL_SCOTT
	setflag FLAG_HIDE_ROUTE_116_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_WANDA
	setvar VAR_BRINEY_LOCATION, 1
	setvar VAR_DEVON_CORP_3F_STATE, 1
	@ Rustboro: the scientist's Match Call
	setvar VAR_ROUTE104_STATE, 1
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_HIDE_RUSTBORO_CITY_SCIENTIST
	setvar VAR_RUSTBORO_CITY_STATE, 7
	@ Route 104: May (the player picked Mudkip)
	settrainerflag TRAINER_MAY_RUSTBORO_MUDKIP
	setflag FLAG_REGISTER_RIVAL_POKENAV
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	setflag FLAG_DEFEATED_RIVAL_ROUTE_104
	@ Route104_MrBrineysHouse: the sailing intro
	setflag FLAG_LANDMARK_MR_BRINEY_HOUSE
	setflag FLAG_MR_BRINEY_SAILING_INTRO
	setvar VAR_RUSTBORO_CITY_STATE, 8
	setvar VAR_ROUTE104_STATE, 2
	setflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	setflag FLAG_HIDE_ROUTE_104_RIVAL
	@ Route104_EventScript_SailToDewfordDadCalls and Route104_EventScript_ArriveInDewford
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY
	setflag FLAG_ENABLE_NORMAN_MATCH_CALL
	clearflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	clearflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	setflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 0
	setflag FLAG_VISITED_DEWFORD_TOWN
	setrespawn HEAL_LOCATION_DEWFORD_TOWN
	@ Test extras: a team around Dewford's level, money for Riki's paid training
	givemon SPECIES_WINGULL, 15, ITEM_NONE
	givemon SPECIES_SHROOMISH, 16, ITEM_NONE
	additem ITEM_SUPER_POTION, 3
	addmoney 20000
	special HealPlayerParty
	return

@ Project Jade (G11): champion test actions (R+Start > Scripts). src/jade_champion.c "dev tools".
Debug_EventScript_Script_2::
	callnative JadeChampion_DevQueueChallenger
	goto_if_eq VAR_RESULT, FALSE, Debug_EventScript_JadeNotChampion
	goto JadeChampion_EventScript_LeagueCall
	end

Debug_EventScript_Script_3::
	callnative JadeChampion_DevAbsenceSoon
	goto_if_eq VAR_RESULT, FALSE, Debug_EventScript_JadeNoChallenger
	msgbox Debug_Text_JadeAbsenceSoon, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_Script_4::
	callnative JadeChampion_DevPromoteEliteFour
	special JadeChampion_BufferName
	msgbox Debug_Text_JadeE4Promoted, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_Script_5::
	callnative JadeChampion_DevNeverChampion
	msgbox Debug_Text_JadeNeverChampion, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_JadeNotChampion:
	msgbox Debug_Text_JadeNotChampion, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_JadeNoChallenger:
	msgbox Debug_Text_JadeNoChallenger, MSGBOX_DEFAULT
	release
	end

@ `jade.py play --dexnav` (src/jade_dev.c, goal 14): Route 102's middle patch of tall grass, 12 grass species.
@ The story is the rogue test's (just after the Pokédex) with Route 102's trainers beaten and its rogue Zorua
@ scene past, so nothing gets in the way. Every species of the route is seen, with search levels 0, 2, 3, 7 and
@ 100 in turn (DexNav_DebugPrepareArea), so the search window shows each of its levels.
Debug_EventScript_JadeDexNavTest::
	call Debug_EventScript_JadeDexNavTest_Setup
	msgbox Debug_Text_JadeDexNavTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_dexnav.c
Debug_EventScript_JadeDexNavTest_Setup::
	call Debug_EventScript_JadeRogueTest_Setup
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_RETURNED
	settrainerflag TRAINER_CALVIN_1
	settrainerflag TRAINER_RICK
	settrainerflag TRAINER_TIANA
	settrainerflag TRAINER_ALLEN
	@ Obedience up to Lv20
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	givemon SPECIES_SMEARGLE, 15, move1=MOVE_FALSE_SWIPE, move2=MOVE_SPORE, move3=MOVE_THUNDER_WAVE, move4=MOVE_QUICK_ATTACK
	additem ITEM_POKE_BALL, 25
	additem ITEM_GREAT_BALL, 10
	additem ITEM_SUPER_POTION, 10
	additem ITEM_MACH_BIKE
	clearflag FLAG_JADE_DEXNAV_OFF
	callnative DexNav_DebugPrepareArea
	callnative Debug_JadeSetFastOptions
	special HealPlayerParty
	return

Debug_Text_JadeDexNavTest:
	.string "DexNav test: START > DEXNAV, pick\n"
	.string "a POKéMON and press A to search.\p"
	.string "Search levels are 0, 2, 3, 7 or 100\n"
	.string "by species: the menu shows each.\p"
	.string "Walk up to it. Running, or the MACH\n"
	.string "BIKE from the bag, makes it flee.$"

@ `jade.py play --surf` (src/jade_dev.c, goal 16): Route 119's pool below the first waterfall (19,25-28) with all eight badges and six Pokémon with a mount sprite.
@ The first one that can learn Surf is the mount when the player faces the water and presses A; any other can be picked
@ from its party menu (SURF), so reordering the party is not needed. Lapras, Vaporeon, Tauros, Kingler, Wailord, Gyarados.
Debug_EventScript_JadeSurfTest::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	givemon SPECIES_LAPRAS, 40, move1=MOVE_ICE_BEAM, move2=MOVE_SURF, move3=MOVE_PSYCHIC, move4=MOVE_THUNDERBOLT
	givemon SPECIES_VAPOREON, 40, move1=MOVE_SURF, move2=MOVE_ICE_BEAM, move3=MOVE_SHADOW_BALL, move4=MOVE_ACID_ARMOR
	givemon SPECIES_TAUROS, 40, move1=MOVE_EARTHQUAKE, move2=MOVE_BODY_SLAM, move3=MOVE_ROCK_SLIDE, move4=MOVE_IRON_HEAD
	givemon SPECIES_KINGLER, 40, move1=MOVE_LIQUIDATION, move2=MOVE_X_SCISSOR, move3=MOVE_ROCK_SMASH, move4=MOVE_SWORDS_DANCE
	givemon SPECIES_WAILORD, 40, move1=MOVE_SURF, move2=MOVE_WATER_SPOUT, move3=MOVE_ICE_BEAM, move4=MOVE_REST
	givemon SPECIES_GYARADOS, 40, move1=MOVE_WATERFALL, move2=MOVE_DRAGON_DANCE, move3=MOVE_EARTHQUAKE, move4=MOVE_ICE_FANG
	additem ITEM_REPEL, 5
	setvar VAR_REPEL_STEP_COUNT, 250   @ no wild battles while testing
	callnative UpdateFollowingPokemon   @ the party did not exist when the map loaded, so the follower was never made
	callnative Debug_JadeSetFastOptions
	special HealPlayerParty
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	msgbox Debug_Text_JadeSurfTest, MSGBOX_DEFAULT
	release
	end

Debug_Text_JadeSurfTest:
	.string "Surf mount test. You are already\n"
	.string "surfing on the first POKéMON.\p"
	.string "To try another one, open its party\n"
	.string "menu and pick SURF. Swim north to\n"
	.string "the waterfall and press A.\p"
	.string "Check: the foam, bobbing, the rider\n"
	.string "in all four directions, landing, a\l"
	.string "save and reload while surfing.$"

@ `jade.py play --soar` (src/jade_dev.c, goal 13): the champion setup in Ever Grande, every place visited.
Debug_EventScript_JadeSoarTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	msgbox Debug_Text_JadeSoarTest, MSGBOX_DEFAULT
	release
	end

@ Goal 13: after the cleared game of the champion test, what a full playthrough leaves for soaring: every
@ town, route and special place visited, the Eon Flute, and the Lati partner (a Latios) in the party.
Debug_EventScript_JadeSoarTest_Setup::
	setflag FLAG_VISITED_LITTLEROOT_TOWN
	setflag FLAG_VISITED_OLDALE_TOWN
	setflag FLAG_VISITED_DEWFORD_TOWN
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	setflag FLAG_VISITED_PETALBURG_CITY
	setflag FLAG_VISITED_SLATEPORT_CITY
	setflag FLAG_VISITED_MAUVILLE_CITY
	setflag FLAG_VISITED_RUSTBORO_CITY
	setflag FLAG_VISITED_FORTREE_CITY
	setflag FLAG_VISITED_LILYCOVE_CITY
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setflag FLAG_JADE_VISITED_ROUTE101
	setflag FLAG_JADE_VISITED_ROUTE102
	setflag FLAG_JADE_VISITED_ROUTE103
	setflag FLAG_JADE_VISITED_ROUTE104
	setflag FLAG_JADE_VISITED_ROUTE105
	setflag FLAG_JADE_VISITED_ROUTE106
	setflag FLAG_JADE_VISITED_ROUTE107
	setflag FLAG_JADE_VISITED_ROUTE108
	setflag FLAG_JADE_VISITED_ROUTE109
	setflag FLAG_JADE_VISITED_ROUTE110
	setflag FLAG_JADE_VISITED_ROUTE111
	setflag FLAG_JADE_VISITED_ROUTE112
	setflag FLAG_JADE_VISITED_ROUTE113
	setflag FLAG_JADE_VISITED_ROUTE114
	setflag FLAG_JADE_VISITED_ROUTE115
	setflag FLAG_JADE_VISITED_ROUTE116
	setflag FLAG_JADE_VISITED_ROUTE117
	setflag FLAG_JADE_VISITED_ROUTE118
	setflag FLAG_JADE_VISITED_ROUTE119
	setflag FLAG_JADE_VISITED_ROUTE120
	setflag FLAG_JADE_VISITED_ROUTE121
	setflag FLAG_JADE_VISITED_ROUTE122
	setflag FLAG_JADE_VISITED_ROUTE123
	setflag FLAG_JADE_VISITED_ROUTE124
	setflag FLAG_JADE_VISITED_ROUTE125
	setflag FLAG_JADE_VISITED_ROUTE126
	setflag FLAG_JADE_VISITED_ROUTE127
	setflag FLAG_JADE_VISITED_ROUTE128
	setflag FLAG_JADE_VISITED_ROUTE129
	setflag FLAG_JADE_VISITED_ROUTE130
	setflag FLAG_JADE_VISITED_ROUTE131
	setflag FLAG_JADE_VISITED_ROUTE132
	setflag FLAG_JADE_VISITED_ROUTE133
	setflag FLAG_JADE_VISITED_ROUTE134
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	setflag FLAG_LANDMARK_SOUTHERN_ISLAND
	setflag FLAG_LANDMARK_SKY_PILLAR
	special JadeSoar_DebugPartnerInParty
	additem ITEM_EON_FLUTE
	setflag FLAG_JADE_LATI_CHOSEN
	clearflag FLAG_JADE_PARTNER_LATIAS
	return

@ Project Jade (G10-k, Theta chapter T1): `jade.py play --cozmo` starts on Route 114 two steps below Meteor Falls'
@ door, with the champion test's cleared game (Swampert has Surf and Waterfall) and the chapter's step counter one
@ short of Prof. Cozmo's call. Meteor Falls' story (the Magma scene, rogue Zorua) is set as done.
Debug_EventScript_JadeCozmoTest::
	call Debug_EventScript_JadeCozmoTest_Setup
	msgbox Debug_Text_JadeCozmoTest, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_JadeCozmoTest_Setup::
	call Debug_EventScript_JadeChampionTest_Setup
	setvar VAR_METEOR_FALLS_STATE, 1
	setflag FLAG_MET_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_TEAM_AQUA
	setflag FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_JOINED
	setflag FLAG_JADE_METEOR_STAR_PIECE
	setvar VAR_JADE_THETA, JADE_THETA_NONE
	setvar VAR_JADE_THETA_STEPS, JADE_THETA_COZMO_CALL_STEPS - 1
	additem ITEM_ULTRA_BALL, 10
	return

@ G10-k T2/T3: `play --spacecenter` and `play --briefing`, in the Space Center 1F below the stairs (src/jade_dev.c).
Debug_EventScript_JadeSpaceCenterTest::
	call Debug_EventScript_JadeCozmoTest_Setup
	setvar VAR_JADE_THETA, JADE_THETA_DELIVER
	additem ITEM_METEOR_SAMPLE
	msgbox Debug_Text_JadeSpaceCenterTest, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_JadeBriefingTest::
	call Debug_EventScript_JadeCozmoTest_Setup
	setvar VAR_JADE_THETA, JADE_THETA_URGENT
	msgbox Debug_Text_JadeBriefingTest, MSGBOX_DEFAULT
	release
	end

@ G10-k T4: `play --zinnia`, on Sky Pillar 5F below the stairs up (src/jade_dev.c). Sky Pillar as after Sootopolis.
Debug_EventScript_JadeZinniaTest::
	call Debug_EventScript_JadeCozmoTest_Setup
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setvar VAR_SKY_PILLAR_STATE, 3
	setvar VAR_JADE_THETA, JADE_THETA_TO_PILLAR
	additem ITEM_SPACE_SUIT
	msgbox Debug_Text_JadeZinniaTest, MSGBOX_DEFAULT
	release
	end

@ G10-k T5: `play --ride`, from the same place: Zinnia's battle won, then onto the summit below her (the full party
@ of the cleared game, so the PC choice comes up).
Debug_EventScript_JadeRideTest::
	call Debug_EventScript_JadeCozmoTest_Setup
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setvar VAR_SKY_PILLAR_STATE, 3
	setvar VAR_JADE_THETA, JADE_THETA_PROVEN
	additem ITEM_SPACE_SUIT
	additem ITEM_MEGA_RING
	msgbox Debug_Text_JadeRideTest, MSGBOX_DEFAULT
	closemessage
	warpsilent MAP_SKY_PILLAR_TOP, 14, 10
	waitstate
	end

Debug_Text_JadeRideTest:
	.string "Theta chapter test: ZINNIA beaten.\n"
	.string "Talk to her on the summit to fly.$"

@ G10-k T7: `play --theta`, on Sky Pillar 5F with the cleared game: Rayquaza lent (the sixth Pokémon to the PC), then
@ the space cutscene and the Theta-Deoxys battle (special JadeTheta_StartSpaceBattle). The bag's balls can be
@ emptied first to try the Cherish Ball. After the catch: another go, or Rayquaza leaves.
Debug_EventScript_JadeThetaTest::
	call Debug_EventScript_JadeCozmoTest_Setup
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setvar VAR_SKY_PILLAR_STATE, 3
	setvar VAR_JADE_THETA, JADE_THETA_PROVEN
	additem ITEM_SPACE_SUIT
	additem ITEM_MEGA_RING
	getpartysize
	goto_if_lt VAR_RESULT, PARTY_SIZE, Debug_EventScript_JadeThetaTest_Join
	setvar VAR_0x8004, PARTY_SIZE - 1
	special JadeTheta_SendChosenMonToPC
Debug_EventScript_JadeThetaTest_Join::
	special JadeTheta_RayquazaJoins
	msgbox Debug_Text_JadeThetaNoBalls, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Debug_EventScript_JadeThetaTest_Go
	removeitem ITEM_ULTRA_BALL, 10
	special JadeTheta_GiveCherishBallIfNoBalls
	msgbox Debug_Text_JadeThetaCherish, MSGBOX_DEFAULT
Debug_EventScript_JadeThetaTest_Go::
	closemessage
	special JadeTheta_StartSpaceBattle
	msgbox Debug_Text_JadeThetaAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeThetaTest_Go
	special JadeTheta_RayquazaLeaves
	releaseall
	end

@ G10-k T8: `play --home`, on Sky Pillar's summit at 14,8 at PROVEN (src/jade_dev.c sets the vars before the warp):
@ the cleared game, Rayquaza lent, the field as the take-off leaves it (Rayquaza and the player hidden, Zinnia at 14,10
@ looking up), the meteor run's loot (3 Nuggets, 1 Big Nugget), then the way home on black and the home scene.
Debug_EventScript_JadeHomeTest::
	lockall
	call Debug_EventScript_JadeCozmoTest_Setup
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setvar VAR_SKY_PILLAR_STATE, 3
	setvar VAR_JADE_THETA, JADE_THETA_PROVEN
	additem ITEM_SPACE_SUIT
	additem ITEM_MEGA_RING
	getpartysize
	goto_if_lt VAR_RESULT, PARTY_SIZE, Debug_EventScript_JadeHomeTest_Join
	setvar VAR_0x8004, PARTY_SIZE - 1
	special JadeTheta_SendChosenMonToPC
Debug_EventScript_JadeHomeTest_Join::
	special JadeTheta_RayquazaJoins
	hideobjectat LOCALID_RAYQUAZA_SLEEPING, MAP_SKY_PILLAR_TOP
	applymovement LOCALID_PLAYER, Debug_Movement_JadeHomeHidePlayer
	waitmovement 0
	call JadeTheta_EventScript_HomePlaceZinnia
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 1
	special JadeTheta_ShowHomeText
	goto JadeTheta_EventScript_Home

Debug_Movement_JadeHomeHidePlayer:
	set_invisible
	step_end

Debug_Text_JadeThetaNoBalls:
	.string "Theta-Deoxys test. Empty the bag's\n"
	.string "balls first (for the CHERISH BALL)?$"

Debug_Text_JadeThetaCherish:
	.string "The bag now holds one CHERISH BALL.$"

Debug_Text_JadeThetaAgain:
	.string "Caught! Space scene and battle again?$"

@ G10-k T9: `play --roar`, the same place, the chapter over and Kyogre and Groudon caught (the PC: givemon).
Debug_EventScript_JadeRoarTest::
	call Debug_EventScript_JadeCozmoTest_Setup
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setvar VAR_SKY_PILLAR_STATE, 3
	setvar VAR_JADE_THETA, JADE_THETA_DONE
	additem ITEM_MEGA_RING
	givemon SPECIES_KYOGRE, 70
	givemon SPECIES_GROUDON, 70
	setflag FLAG_DEFEATED_KYOGRE
	setflag FLAG_DEFEATED_GROUDON
	msgbox Debug_Text_JadeRoarTest, MSGBOX_DEFAULT
	release
	end

Debug_Text_JadeRoarTest:
	.string "Theta chapter test: KYOGRE and\n"
	.string "GROUDON caught. Take a step.$"

Debug_Text_JadeZinniaTest:
	.string "Theta chapter test: ZINNIA waits\n"
	.string "on the summit. Go upstairs.$"

Debug_Text_JadeSpaceCenterTest:
	.string "Theta chapter test: go upstairs and\n"
	.string "give the sample to the DIRECTOR.$"

Debug_Text_JadeBriefingTest:
	.string "Theta chapter test: the SPACE\n"
	.string "CENTER called. Go upstairs.$"

Debug_Text_JadeCozmoTest:
	.string "Theta chapter test: one step for\n"
	.string "PROF. COZMO's call, then METEOR\l"
	.string "FALLS. The Shelgon's den is in B1F.$"

Debug_Text_JadeSoarTest:
	.string "Soaring test: every place visited.\p"
	.string "Use the EON FLUTE from the bag (or\n"
	.string "register it for SELECT) to fly.$"

@ Goal 13: the Lati scene. The champion test's cleared game, on Route 118 below Steven's ledge, with his
@ scene not seen yet (the champion setup never sets VAR_ROUTE118_STATE): walk up to meet Steven and the Latis.
@ Not a vanilla state for this point of the story (the scene comes at about badge 5); it only shows the scene.
Debug_EventScript_JadeLatiTest::
	call Debug_EventScript_JadeChampionTest_Setup
	setvar VAR_ROUTE118_STATE, 0
	clearflag FLAG_HIDE_ROUTE_118_STEVEN
	clearflag FLAG_JADE_LATI_CHOSEN
	clearflag FLAG_JADE_PARTNER_LATIAS
	msgbox Debug_Text_JadeLatiTest, MSGBOX_DEFAULT
	release
	end

Debug_Text_JadeLatiTest:
	.string "Lati scene test: walk up to\n"
	.string "meet STEVEN on the ledge.$"

@ The cleared game holding the champion title, for --soar and --lati. test/jade_debug_battle_test.c
Debug_EventScript_JadeChampionTest_Setup::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	setflag FLAG_ENTERED_ELITE_FOUR
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_IS_CHAMPION
	setrespawn HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE
	givemon SPECIES_METAGROSS, 75, move1=MOVE_METEOR_MASH, move2=MOVE_EARTHQUAKE, move3=MOVE_ZEN_HEADBUTT, move4=MOVE_BULLET_PUNCH
	givemon SPECIES_SALAMENCE, 75, move1=MOVE_DRAGON_DANCE, move2=MOVE_OUTRAGE, move3=MOVE_EARTHQUAKE, move4=MOVE_FIRE_FANG
	givemon SPECIES_SWAMPERT, 75, move1=MOVE_WATERFALL, move2=MOVE_EARTHQUAKE, move3=MOVE_ICE_PUNCH, move4=MOVE_STEALTH_ROCK
	givemon SPECIES_GARDEVOIR, 75, move1=MOVE_MOONBLAST, move2=MOVE_PSYCHIC, move3=MOVE_THUNDERBOLT, move4=MOVE_CALM_MIND
	givemon SPECIES_BLAZIKEN, 75, move1=MOVE_FLARE_BLITZ, move2=MOVE_CLOSE_COMBAT, move3=MOVE_THUNDER_PUNCH, move4=MOVE_SWORDS_DANCE
	givemon SPECIES_TYRANITAR, 75, move1=MOVE_STONE_EDGE, move2=MOVE_CRUNCH, move3=MOVE_EARTHQUAKE, move4=MOVE_DRAGON_DANCE
	additem ITEM_FULL_RESTORE, 30
	additem ITEM_MAX_REVIVE, 15
	additem ITEM_MAX_ELIXIR, 10
	setvar VAR_JADE_CHAMPION, JADE_CHAMP_WALLACE
	setflag FLAG_JADE_CHAMPION
	setflag FLAG_JADE_CHAMPION_ONCE
	setflag FLAG_ENABLE_LEAGUE_MATCH_CALL
	callnative Debug_JadeSetFastOptions
	return

Debug_Text_JadeRikiTest:
	.string "Riki test: Route 106, at RIKI's door.\n"
	.string "The story is just after the first\l"
	.string "sail to DEWFORD. ¥20,000 for paid\l"
	.string "training.$"

@ Project Jade (G10-d): `jade.py play --granite` starts on Route 106, one step below Granite Cave's door, with the
@ Riki boot's story (just after the first sail to Dewford) and rogue Zorua meeting 1 done: walk up for meeting 2.
@ A Mightyena (Psychic can't touch it) and Poké Balls to try both endings of the Kadabra battle.
Debug_EventScript_JadeGraniteTest::
	call Debug_EventScript_JadeGraniteTest_Setup
	msgbox Debug_Text_JadeGraniteTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_rogue.c
Debug_EventScript_JadeGraniteTest_Setup::
	call Debug_EventScript_JadeRikiTest_Setup
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_RETURNED
	givemon SPECIES_MIGHTYENA, 20, move1=MOVE_BITE, move2=MOVE_TACKLE, move3=MOVE_HOWL, move4=MOVE_SAND_ATTACK
	additem ITEM_POKE_BALL, 10
	special HealPlayerParty
	return

@ Project Jade (G10-e): `jade.py play --net` starts in Slateport below the museum's door, with the Lisia boot's story
@ (the Devon Parts delivered, Scott's talk done) and rogue Zorua meeting 2 done. The story is set after the map
@ loaded, so Slateport's setups run again: meeting 3's sailor calls as soon as this message closes.
Debug_EventScript_JadeNetTest::
	call Debug_EventScript_JadeNetTest_Setup
	call JadeLisia_EventScript_SlateportSetup
	call JadeRogue_EventScript_SlateportSetup
	msgbox Debug_Text_JadeNetTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeNetTest_Setup::
	call Debug_EventScript_JadeLisiaTest_Setup
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_KADABRA
	givemon SPECIES_MIGHTYENA, 20, move1=MOVE_BITE, move2=MOVE_TACKLE, move3=MOVE_HOWL, move4=MOVE_SAND_ATTACK
	special HealPlayerParty
	return

Debug_Text_JadeNetTest:
	.string "Net test: SLATEPORT, the DEVON PARTS\n"
	.string "delivered, ZORUA's second meeting\l"
	.string "done. The third starts now.$"

@ Project Jade (G10-f): `jade.py play --meteor` starts in Meteor Falls 1F two steps east of the Magma/Aqua scene's
@ trigger, with the Net boot's story and rogue Zorua meeting 3 done. Walk left: the vanilla scene, then Cozmo leaves
@ and the second Cozmo waits in the north-east nook under the light (24,13).
Debug_EventScript_JadeMeteorTest::
	call Debug_EventScript_JadeMeteorTest_Setup
	msgbox Debug_Text_JadeMeteorTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeMeteorTest_Setup::
	call Debug_EventScript_JadeNetTest_Setup
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NET
	setflag FLAG_JADE_METEOR_STAR_PIECE
	special HealPlayerParty
	return

Debug_Text_JadeMeteorTest:
	.string "Meteor test: METEOR FALLS. ZORUA's\n"
	.string "third meeting is done. Walk left for\l"
	.string "TEAM MAGMA, then find the fourth.$"

@ Project Jade (G10-g): `jade.py play --shelly` starts in the Weather Institute 1F below the stairs, Team Aqua still
@ inside (VAR_WEATHER_INSTITUTE_STATE 0), rogue Zorua meeting 4 done. Only the Institute is set up: the story outside
@ is the Meteor boot's. A Lv35 Manectric is added for Shelly's battle.
Debug_EventScript_JadeShellyTest::
	call Debug_EventScript_JadeShellyTest_Setup
	msgbox Debug_Text_JadeShellyTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeShellyTest_Setup::
	call Debug_EventScript_JadeMeteorTest_Setup
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STAR
	setvar VAR_WEATHER_INSTITUTE_STATE, 0
	clearflag FLAG_HIDE_ROUTE_119_TEAM_AQUA
	givemon SPECIES_MANECTRIC, 35, move1=MOVE_THUNDERBOLT, move2=MOVE_BITE, move3=MOVE_QUICK_ATTACK, move4=MOVE_THUNDER_WAVE
	special HealPlayerParty
	return

Debug_Text_JadeShellyTest:
	.string "Shelly test: WEATHER INSTITUTE.\n"
	.string "ZORUA's fourth meeting is done.\l"
	.string "Go upstairs for the fifth.$"

@ Project Jade (G10-h): `jade.py play --hideout` starts in the Magma Hideout 4F on the corridor below Tabitha. The
@ map's setup ran before the boot set the story, so it runs again here and the two disguised grunts are added.
Debug_EventScript_JadeHideoutTest::
	call Debug_EventScript_JadeHideoutTest_Setup
	call JadeRogue_EventScript_MagmaSetup
	addobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_GRUNT
	addobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_TRAVELLER
	msgbox Debug_Text_JadeHideoutTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeHideoutTest_Setup::
	call Debug_EventScript_JadeShellyTest_Setup
	@ Meeting 5 done; Team Aqua gone from the Institute.
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SHELLY
	setvar VAR_WEATHER_INSTITUTE_STATE, 1
	setflag FLAG_HIDE_ROUTE_119_TEAM_AQUA
	@ The party is already six (the boot story's gifts); raise them to Tabitha's level instead of adding more.
	callnative Debug_JadeRaisePartyLevel
	.byte 32
	special HealPlayerParty
	return

Debug_Text_JadeHideoutTest:
	.string "Hideout test: MAGMA HIDEOUT 4F.\n"
	.string "ZORUA's fifth meeting is done.\l"
	.string "Walk left and up for the sixth.$"

@ Project Jade (G10-i): `jade.py play --pillar` starts on Sky Pillar's summit, one step below vanilla's Rayquaza
@ trigger (14,9), with the vanilla story just after Wallace opened the pillar (Kyogre and Groudon in Sootopolis),
@ seven badges and rogue Zorua meeting 6 done. The map loaded before the story was set; its clean layout and
@ hidden objects already match. The scene ends in Sootopolis, for vanilla's Rayquaza scene.
Debug_EventScript_JadePillarTest::
	call Debug_EventScript_JadePillarTest_Setup
	msgbox Debug_Text_JadePillarTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadePillarTest_Setup::
	call Debug_EventScript_JadeHideoutTest_Setup
	@ Meeting 6 done: Tabitha beaten in the fair fight.
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_FAIR
	settrainerflag TRAINER_TABITHA_MAGMA_HIDEOUT
	@ Vanilla, Seafloor Cavern: Kyogre awakened, Groudon and Kyogre fighting over Sootopolis.
	setvar VAR_SOOTOPOLIS_CITY_STATE, 1
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_ARCHIE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAXIE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setflag FLAG_LEGENDARIES_IN_SOOTOPOLIS
	setflag FLAG_SYS_WEATHER_CTRL
	setflag FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN
	setflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN
	setvar VAR_SEAFLOOR_CAVERN_STATE, 1
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_ARCHIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAXIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAGMA_GRUNTS
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_AQUA_GRUNTS
	@ Cave of Origin, then Sky Pillar's door: Wallace opened it and went back to Sootopolis.
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setvar VAR_SOOTOPOLIS_CITY_STATE, 4
	setflag FLAG_HIDE_SKY_PILLAR_WALLACE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	callnative Debug_JadeRaisePartyLevel
	.byte 45
	special HealPlayerParty
	return

Debug_Text_JadePillarTest:
	.string "Pillar test: SKY PILLAR's summit.\n"
	.string "ZORUA's sixth meeting is done.\l"
	.string "Walk up for the seventh.$"

@ Project Jade (G10-j): `jade.py play --sooto` starts in Sootopolis with the Pillar boot's story, meeting 7 done and
@ vanilla's Rayquaza scene just over (its last commands: the states, flags and the white-fade warp to the Pokémon
@ Center's door), five Pokémon in the party: meeting 8 starts when the warp ends. The warp is the scene's own, so
@ Sootopolis loads with the story set (Wallace and the others outside the gym).
Debug_EventScript_JadeSootoTest::
	call Debug_EventScript_JadeSootoTest_Setup
	msgbox Debug_Text_JadeSootoTest, MSGBOX_DEFAULT
	closemessage
	warpwhitefade MAP_SOOTOPOLIS_CITY, 43, 32
	waitstate
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeSootoTest_Setup::
	call Debug_EventScript_JadePillarTest_Setup
	@ Meeting 7 done (JadeRogue_EventScript_SkyStandIn's end), then vanilla's SootopolisCity_EventScript_RayquazaSceneFromPokeCenter.
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STANDIN
	setvar VAR_SOOTOPOLIS_CITY_STATE, 5
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setvar VAR_SKY_PILLAR_STATE, 3
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RAYQUAZA
	clearflag FLAG_SYS_WEATHER_CTRL
	clearflag FLAG_LEGENDARIES_IN_SOOTOPOLIS
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	callnative Debug_JadeKeepPartyMons
	.byte 5
	return

Debug_Text_JadeSootoTest:
	.string "Sootopolis test: RAYQUAZA's scene\n"
	.string "just ended. ZORUA's eighth meeting\l"
	.string "starts after the warp.$"

@ Project Jade (goal 7): `jade.py play --lisia` starts in Slateport, one step below the north exit's Lisia trigger
@ (x 16-20, y 5), with the vanilla story just after the Devon Parts were delivered and Scott's talk outside the
@ museum. The story flags are set after the map loaded, so Slateport's setup is run again to arm the trigger.
Debug_EventScript_JadeLisiaTest::
	call Debug_EventScript_JadeLisiaTest_Setup
	call JadeLisia_EventScript_SlateportSetup
	msgbox Debug_Text_JadeLisiaTest, MSGBOX_DEFAULT
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeLisiaTest_Setup::
	call Debug_EventScript_JadeRikiTest_Setup
	@ DewfordTown_Gym_EventScript_BrawlyDefeated
	settrainerflag TRAINER_BRAWLY_1
	setflag FLAG_DEFEATED_DEWFORD_GYM
	setflag FLAG_BADGE02_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	setvar VAR_0x8008, 2
	call Common_EventScript_SetGymTrainers
	additem ITEM_TM_POWER_UP_PUNCH
	setflag FLAG_RECEIVED_TM_BULK_UP
	setflag FLAG_ENABLE_BRAWLY_MATCH_CALL
	setvar VAR_ROXANNE_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	@ GraniteCave_StevensRoom_EventScript_Steven
	removeitem ITEM_LETTER
	setflag FLAG_DELIVERED_STEVEN_LETTER
	additem ITEM_TM_STEEL_WING
	setflag FLAG_REGISTERED_STEVEN_POKENAV
	setflag FLAG_HIDE_GRANITE_CAVE_STEVEN
	@ DewfordTown_EventScript_SailToSlateport: Mr. Briney waits on Route 109
	setflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	clearflag FLAG_HIDE_ROUTE_109_MR_BRINEY
	clearflag FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT
	setflag FLAG_VISITED_SLATEPORT_CITY
	setrespawn HEAL_LOCATION_SLATEPORT_CITY
	@ SlateportCity_SternsShipyard_1F: Dock sends the player to the museum
	setflag FLAG_DOCK_REJECTED_DEVON_GOODS
	setflag FLAG_HIDE_SLATEPORT_CITY_TEAM_AQUA
	@ SlateportCity_OceanicMuseum_2F: the two grunts, Archie, the Devon Parts to Capt. Stern
	settrainerflag TRAINER_GRUNT_MUSEUM_1
	settrainerflag TRAINER_GRUNT_MUSEUM_2
	setflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_AQUA_GRUNTS
	removeitem ITEM_DEVON_PARTS
	setflag FLAG_HIDE_ROUTE_110_TEAM_AQUA
	setvar VAR_REGISTER_BIRCH_STATE, 1
	setflag FLAG_DELIVERED_DEVON_GOODS
	clearflag FLAG_HIDE_ROUTE_116_DEVON_EMPLOYEE
	setflag FLAG_HIDE_RUSTBORO_CITY_DEVON_CORP_3F_EMPLOYEE
	@ SlateportCity_EventScript_ScottScene, outside the museum
	setflag FLAG_ENABLE_SCOTT_MATCH_CALL
	setvar VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 2
	addvar VAR_SCOTT_STATE, 1
	special HealPlayerParty
	return

Debug_Text_JadeGraniteTest:
	.string "Granite test: ROUTE 106, below\n"
	.string "GRANITE CAVE. ZORUA's first meeting\l"
	.string "is done. Walk up for the second.$"

Debug_Text_JadeLisiaTest:
	.string "Lisia test: SLATEPORT, below the\n"
	.string "north exit. The DEVON PARTS are\l"
	.string "delivered. Walk up for LISIA's show.$"

Debug_Text_JadeAbsenceSoon:
	.string "The challenger takes the title\n"
	.string "in 10 steps outside.$"

Debug_Text_JadeE4Promoted:
	.string "{STR_VAR_1} is CHAMPION now.\n"
	.string "A gym leader fills their room.$"

Debug_Text_JadeNeverChampion:
	.string "Reset to before the first title.\n"
	.string "Beat DRAKE for a first-time pick.$"

Debug_Text_JadeNotChampion:
	.string "You don't hold the title.$"

Debug_Text_JadeNoChallenger:
	.string "No challenger is waiting.\n"
	.string "Use League call now first.$"

@ Project Jade (G6-f): Cosmic Reversion test. Debug menu (R+Start) > Scripts > Jade Deoxys test, and the boot ROM
@ `jade.py play --deoxys` (src/jade_dev.c). A double battle, so the player controls both Deoxys and the partner
@ that takes its ability: Smeargle's Gastro Acid / Worry Seed / Simple Beam / Entrainment on its ally, Deoxys's own
@ Skill Swap, Weezing switched in (Neutralizing Gas), and the Deoxys-Speed in the back, which enters in Normal
@ Forme. Two Lv50 Blissey take the hits. Only Gen 1-3 species: a disabled one (Cofagrigus) hangs `givemon`, and
@ the test ROM (every species on) doesn't show it. No Jade species has Mummy, Lingering Aroma or Wandering Spirit.
Debug_EventScript_Script_6::
Debug_EventScript_JadeDeoxysTest::
	call Debug_EventScript_JadeDeoxysTest_Setup
	special HealPlayerParty
	setwildbattle SPECIES_BLISSEY, 50, ITEM_NONE, SPECIES_BLISSEY, 50
	dowildbattle
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeDeoxysTest_Setup::
	getpartysize
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_JadeDeoxysTest_SetupDone
	@ Project Jade (G6-f): the rune holder becomes Theta Deoxys on entry; the last Deoxys has no rune (Protean).
	givemon SPECIES_DEOXYS_NORMAL, 50, item=ITEM_COSMIC_RUNE, move1=MOVE_COSMIC_POWER, move2=MOVE_ZEN_HEADBUTT, move3=MOVE_PSYCHO_BOOST, move4=MOVE_SKILL_SWAP
	givemon SPECIES_SMEARGLE, 50, move1=MOVE_GASTRO_ACID, move2=MOVE_WORRY_SEED, move3=MOVE_SIMPLE_BEAM, move4=MOVE_ENTRAINMENT
	givemon SPECIES_WEEZING, 50, abilityNum=1, move1=MOVE_PROTECT, move2=MOVE_HAZE, move3=MOVE_SLUDGE_BOMB, move4=MOVE_WILL_O_WISP
	givemon SPECIES_DEOXYS_NORMAL, 50, move1=MOVE_COSMIC_POWER, move2=MOVE_ZEN_HEADBUTT, move3=MOVE_PSYCHO_BOOST, move4=MOVE_RECOVER
	setflag FLAG_SYS_POKEMON_GET
	@ All 8 badges, so the Lv50 party obeys (see Debug_EventScript_JadeBattleTest_Setup)
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	callnative Debug_JadeSetFastOptions
Debug_EventScript_JadeDeoxysTest_SetupDone:
	return

@ Project Jade (goal 23): Pokémon sizes. The boot ROM `jade.py play --sizes` (src/jade_dev.c) runs this on Route 101:
@ a party of fixed sizes (Debug_JadeSizesSetParty: Aggron XL, Shellder S, Natu L, Rayquaza stored S but drawn L as a
@ locked legendary, Diglett M, Wailord XL), then a double wild battle against an XL Aggron and an S Natu. Afterwards
@ the XL Aggron follows; the route's visible wild Pokémon show their sizes. Options > POKéMON SIZES turns them off.
@ Gen 1-3 species only (a disabled one hangs `givemon`).
Debug_EventScript_JadeSizesTest::
	call Debug_EventScript_JadeSizesTest_Setup
	special HealPlayerParty
	setwildbattle SPECIES_AGGRON, 50, ITEM_NONE, SPECIES_NATU, 50
	callnative Debug_JadeSizesSetFoes
	dowildbattle
	release
	end

@ test/jade_size.c
Debug_EventScript_JadeSizesTest_Setup::
	getpartysize
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_JadeSizesTest_SetupDone
	givemon SPECIES_AGGRON, 50
	givemon SPECIES_SHELLDER, 50
	givemon SPECIES_NATU, 50
	givemon SPECIES_RAYQUAZA, 50
	givemon SPECIES_DIGLETT, 50
	givemon SPECIES_WAILORD, 50
	callnative Debug_JadeSizesSetParty
	setflag FLAG_SYS_POKEMON_GET
	@ All 8 badges, so the Lv50 party obeys (see Debug_EventScript_JadeBattleTest_Setup)
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	callnative Debug_JadeSetFastOptions
Debug_EventScript_JadeSizesTest_SetupDone:
	return

@ Project Jade (G22): `jade.py play --mail`.
Debug_EventScript_JadeMailTest::
	call Debug_EventScript_JadeBagTest_Setup
	additem ITEM_MAIL_BOX
	setflag FLAG_JADE_MAIL_BOX
	release
	end

@ Project Jade (G19-a): `jade.py play --quests`. The early story done up to the PokéNav, so the log has quests; then,
@ after the quests have caught up silently, three changes that each bring a pop-up once the script ends.
Debug_EventScript_JadeQuestTest::
	call Debug_EventScript_JadeBagTest_Setup
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setvar VAR_LITTLEROOT_TOWN_STATE, 4
	setflag FLAG_BADGE01_GET
	setflag FLAG_RECOVERED_DEVON_GOODS
	special JadeQuest_DebugCatchUp
	setflag FLAG_RECEIVED_METEORITE
	setflag FLAG_DEFEATED_RIVAL_ROUTE103
	quest_start QUEST_THERE_S_ALWAYS_BIGGER_MAGIKARP
	release
	end

@ Project Jade (G19-i): `jade.py play --karp`, below the Dewford fisherman.
Debug_EventScript_JadeKarpTest::
	getpartysize
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_JadeKarpTest_Done
	givemon SPECIES_ZIGZAGOON, 20
	givemon SPECIES_MAGIKARP, 15
	givemon SPECIES_MAGIKARP, 18
	givemon SPECIES_MAGIKARP, 22, shinyMode=SHINY_MODE_ALWAYS
	callnative Debug_JadeKarpSetParty
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_BADGE01_GET
	special JadeQuest_DebugCatchUp
Debug_EventScript_JadeKarpTest_Done::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ Project Jade (goal 28, G28-i): `jade.py play --triple`, one step right of Route 121's dark triple grass.
Debug_EventScript_JadeTripleTest::
	getpartysize
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_JadeTripleTest_Done
	givemon SPECIES_COMBUSKEN, 32
	givemon SPECIES_KIRLIA, 32
	givemon SPECIES_MARSHTOMP, 32
	givemon SPECIES_SWELLOW, 32
	additem ITEM_POKE_BALL, 10
	additem ITEM_POTION, 5
	setvar VAR_ROUTE121_STATE, 1
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
Debug_EventScript_JadeTripleTest_Done::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	release
	end

@ Project Jade (G19-i): `jade.py play --daycare`, below the Day-Care man on Route 117.
Debug_EventScript_JadeDaycareTest::
	getpartysize
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_JadeDaycareTest_Done
	givemon SPECIES_ZIGZAGOON, 30
	givemon SPECIES_SLUGMA, 30, item=ITEM_CHARCOAL, abilityNum=1
	givemon SPECIES_TORCHIC, 1, isEgg=TRUE
	callnative Debug_JadeDaycareSetParty
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	special JadeQuest_DebugCatchUp
	addmoney 5000
Debug_EventScript_JadeDaycareTest_Done::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ Project Jade (G19-j): `jade.py play --megastones`. The champion boot's save with every place visited (FLY), the Theta
@ chapter done and the Mega Ring: the Mega Stones are out and their quests in the log. The warp brings the twinkles in.
Debug_EventScript_JadeMegaStonesTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	setvar VAR_JADE_THETA, JADE_THETA_DONE
	additem ITEM_MEGA_RING
	call JadeStatics_EventScript_OnMegaRing
	special JadeQuest_UpdateSilently
	warpsilent MAP_ROUTE120, 38, 65
	waitstate
	end

@ Project Jade (G19-k): `jade.py play --storm`. Route 134 three steps below the storm cave's rock, its storm and the lightning
@ scene at once; Swampert knows Surf, the Eon Flute for the way home.
Debug_EventScript_JadeStormTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	clearflag FLAG_JADE_NUZLOCKE
	setmonmove 2, 0, MOVE_SURF
	additem ITEM_ULTRA_BALL, 30
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ Project Jade (G13-j): `jade.py play --clouds`. The soar boot's save outside a Nuzlocke run with Ultra Balls; the first
@ rustling cloud comes at once, just ahead on the right, when soaring.
Debug_EventScript_JadeCloudsTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	clearflag FLAG_JADE_NUZLOCKE
	additem ITEM_ULTRA_BALL, 30
	callnative JadeSoar_DebugCloudSoon
	release
	end

@ Project Jade (G13-o): `jade.py play --sky`. The clouds boot's save; soaring, today's two Sky Trainers are just
@ ahead, one on the right and one on the left: fly into one. The boot asks
@ whether to leave the flyers in the PC, to see a Sky Trainer turn the player down.
Debug_EventScript_JadeSkyTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	clearflag FLAG_JADE_NUZLOCKE
	callnative JadeSoar_DebugSkySoon
	msgbox Debug_Text_JadeSkyGrounded, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Debug_EventScript_JadeSkyDone
	callnative JadeSky_DebugGroundParty
Debug_EventScript_JadeSkyDone::
	release
	end

Debug_Text_JadeSkyGrounded:
	.string "Leave the POKéMON that fly\nin the PC?$"

@ Project Jade (G13-f): `jade.py play --mirage`. The clouds boot's save; the boot asks which type's Mirage spot is out today
@ (the one nearest Ever Grande of each type). Soar to it, land, and meet its Pokémon at the champion's levels.
Debug_EventScript_JadeMirageTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	clearflag FLAG_JADE_NUZLOCKE
	additem ITEM_ULTRA_BALL, 30
	setvar VAR_0x8004, 19 @ the starter island, Route 124 (JADE_MIRAGE_STARTER_SPOT)
	msgbox Debug_Text_JadeMirageStarters, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeMirageDone
	setvar VAR_0x8004, 23 @ island, east of Shoal Cave
	msgbox Debug_Text_JadeMirageIsland, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeMirageDone
	setvar VAR_0x8004, 10 @ forest, east of Mossdeep
	msgbox Debug_Text_JadeMirageForest, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeMirageDone
	setvar VAR_0x8004, 26 @ mountain, south-east
	msgbox Debug_Text_JadeMirageMountain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeMirageDone
	setvar VAR_0x8004, 4 @ cave, south-east
Debug_EventScript_JadeMirageDone::
	callnative Debug_JadeMirageSpot
	release
	end

Debug_Text_JadeMirageStarters:
	.string "Today's MIRAGE spot: the STARTER\nISLAND, on ROUTE 124?$"

Debug_Text_JadeMirageIsland:
	.string "The ISLAND,\neast of SHOAL CAVE?$"

Debug_Text_JadeMirageForest:
	.string "The FOREST, east of MOSSDEEP?$"

Debug_Text_JadeMirageMountain:
	.string "The MOUNTAIN, south-east?\n(NO: the CAVE, south-east)$"

@ Project Jade (G19-s): `jade.py play --lugia`. Underwater Route 126 as champion outside a Nuzlocke run, the three soaring
@ birds caught (src/jade_dev.c), Swampert with Surf and Dive, Ultra Balls. Lugia's shadow passes as the map opens.
Debug_EventScript_JadeLugiaTest::
	call Debug_EventScript_JadeChampionTest_Setup
	clearflag FLAG_JADE_NUZLOCKE
	setmonmove 2, 0, MOVE_SURF
	setmonmove 2, 1, MOVE_DIVE
	additem ITEM_ULTRA_BALL, 30
	release
	end

@ Project Jade (G19-r): `jade.py play --birds`. Route 125 in winter as champion outside a Nuzlocke run, the Eon Flute and
@ Ultra Balls; the first YES stays for Articuno over Shoal Cave, the others move to Zapdos's autumn or Moltres's summer.
Debug_EventScript_JadeBirdsTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	clearflag FLAG_JADE_NUZLOCKE
	additem ITEM_ULTRA_BALL, 30
	msgbox Debug_Text_JadeBirdsArticuno, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeBirdsDone
	msgbox Debug_Text_JadeBirdsZapdos, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeBirdsZapdos
	setvar VAR_0x8004, 1 @ JADE_SUMMER
	callnative Debug_JadeBirdsSeason
	warp MAP_LAVARIDGE_TOWN, 9, 7
	waitstate
	end

Debug_EventScript_JadeBirdsZapdos::
	setvar VAR_0x8004, 2 @ JADE_AUTUMN
	callnative Debug_JadeBirdsSeason
	warp MAP_ROUTE110, 19, 40
	waitstate
	end

Debug_EventScript_JadeBirdsDone::
	release
	end

Debug_Text_JadeBirdsArticuno:
	.string "ARTICUNO: winter, over SHOAL CAVE?$"

Debug_Text_JadeBirdsZapdos:
	.string "ZAPDOS: autumn, over NEW MAUVILLE?\n(NO: MOLTRES, summer, MT. CHIMNEY)$"

@ Project Jade (G13-m): `jade.py play --hooh`. Route 120 in the rain as champion with the Eon Flute and the Rainbow Wing,
@ outside a Nuzlocke run: one step in the rain, then the Eon Flute; Ho-Oh circles Mt. Pyre under a rainbow.
Debug_EventScript_JadeHoOhTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	clearflag FLAG_JADE_NUZLOCKE
	additem ITEM_ULTRA_BALL, 30
	additem ITEM_RAINBOW_WING
	setweather WEATHER_RAIN
	doweather
	msgbox Debug_Text_JadeHoOh, MSGBOX_DEFAULT
	release
	end

Debug_Text_JadeHoOh:
	.string "Take a step in the rain, then use\n"
	.string "the EON FLUTE: HO-OH over MT. PYRE.$"

@ Project Jade (G19-k): `jade.py play --lair`. Atlas' Lair two steps below the braille wall, with the party it asks for
@ outside a Nuzlocke run; the Eon Flute for the way home.
Debug_EventScript_JadeLairTest::
	call Debug_EventScript_JadeChampionTest_Setup
	call Debug_EventScript_JadeSoarTest_Setup
	clearflag FLAG_JADE_NUZLOCKE
	callnative Debug_JadeLairSetParty
	additem ITEM_ULTRA_BALL, 30
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ Project Jade (G19-f): `jade.py play --woods`. Four badges (set before the warp), the PokéNav, the Zorua chase and the
@ woods' Devon scene done, Cindy beaten (she stands in the way to the woods), a party in its 30s. Birch's Sleepless Woods
@ call rings after 3 steps; the keeper and her Slakoth appear with it.
Debug_EventScript_JadeWoodsTest::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE
	setflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	setvar VAR_PETALBURG_WOODS_STATE, 1
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STAR
	settrainerflag TRAINER_CINDY_1
	givemon SPECIES_COMBUSKEN, 34, move1=MOVE_DOUBLE_KICK, move2=MOVE_FLAME_CHARGE, move3=MOVE_PECK, move4=MOVE_BULK_UP
	givemon SPECIES_BRELOOM, 32, move1=MOVE_MACH_PUNCH, move2=MOVE_MEGA_DRAIN, move3=MOVE_HEADBUTT, move4=MOVE_STUN_SPORE
	givemon SPECIES_LOMBRE, 31, move1=MOVE_WATER_PULSE, move2=MOVE_FAKE_OUT, move3=MOVE_MEGA_DRAIN, move4=MOVE_BUBBLE
	additem ITEM_ULTRA_BALL, 10
	additem ITEM_SUPER_POTION, 5
	setvar VAR_JADE_ROGUE_STEPS, 3
	special JadeQuest_DebugCatchUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ Project Jade (G19-b): `jade.py play --tree`. The champion boot's save with a Zorua in the last slot, in Fortree two
@ steps below the Pokémon Center's door; Birch's Thousand-Year Tree call rings after 3 steps.
Debug_EventScript_JadeTreeTest::
	call Debug_EventScript_JadeChampionTest_Setup
	createmon 0, 5, SPECIES_ZORUA, 45, nature=NATURE_NAUGHTY, move1=MOVE_FOUL_PLAY, move2=MOVE_NASTY_PLOT, move3=MOVE_SHADOW_CLAW, move4=MOVE_U_TURN
	setflag FLAG_VISITED_FORTREE_CITY
	setvar VAR_JADE_ROGUE_STEPS, 3
	special JadeQuest_DebugCatchUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ Project Jade (G25-d/e): `jade.py play --givers`. Route 101, five steps right of the hiding boy.
Debug_EventScript_JadeGiversTest::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_JADE_TYPE_ANALYSIS
	givemon SPECIES_MARSHTOMP, 36, move1=MOVE_SURF, move2=MOVE_STRENGTH, move3=MOVE_PROTECT, move4=MOVE_MUD_SHOT
	givemon SPECIES_SWELLOW, 34, move1=MOVE_FLY, move2=MOVE_QUICK_ATTACK, move3=MOVE_ENDEAVOR, move4=MOVE_DOUBLE_TEAM
	givemon SPECIES_LOTAD, 20, move1=MOVE_ABSORB, move2=MOVE_WATER_GUN, move3=MOVE_GROWL, move4=MOVE_MIST
	additem ITEM_ULTRA_BALL, 10
	additem ITEM_SUPER_POTION, 5
	special JadeQuest_DebugCatchUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	release
	end

@ Project Jade (G30): `jade.py play --surfrace`, set up in src/jade_dev.c (JADE_DEV_BOOT_SURFRACE). The surf race organiser
@ stands right below the player. Starmie (fast, about 1.6x), Sharpedo (about 1.14x) and Lapras (slow, about 0.89x) can ride;
@ Swellow can't Surf.
@ Project Jade (G3-p): `jade.py play --bushes`, Route 117 below the thicket hollow's bush with 2 badges (the Kecleon's
@ level is then 24, Wattson's cap). Linoone can use Secret Power; the rest are there to fight the Kecleon.
Debug_EventScript_JadeBushesTest::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	givemon SPECIES_LINOONE, 24, move1=MOVE_HEADBUTT, move2=MOVE_SECRET_POWER, move3=MOVE_PIN_MISSILE, move4=MOVE_BELLY_DRUM
	givemon SPECIES_COMBUSKEN, 24, move1=MOVE_DOUBLE_KICK, move2=MOVE_FLAME_CHARGE, move3=MOVE_QUICK_ATTACK, move4=MOVE_BULK_UP
	givemon SPECIES_BRELOOM, 24, move1=MOVE_MACH_PUNCH, move2=MOVE_MEGA_DRAIN, move3=MOVE_SPORE, move4=MOVE_HEADBUTT
	givemon SPECIES_MAGNETON, 24, move1=MOVE_SPARK, move2=MOVE_THUNDER_WAVE, move3=MOVE_SONIC_BOOM, move4=MOVE_METAL_SOUND
	additem ITEM_ULTRA_BALL, 20
	callnative Debug_JadeSetFastOptions
	special JadeQuest_DebugCatchUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

Debug_EventScript_JadeSurfRaceTest::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	givemon SPECIES_STARMIE, 60, move1=MOVE_SURF, move2=MOVE_PSYCHIC, move3=MOVE_THUNDERBOLT, move4=MOVE_RECOVER
	givemon SPECIES_SHARPEDO, 45, move1=MOVE_SURF, move2=MOVE_CRUNCH, move3=MOVE_ICE_FANG, move4=MOVE_AQUA_JET
	givemon SPECIES_LAPRAS, 35, move1=MOVE_SURF, move2=MOVE_ICE_BEAM, move3=MOVE_BODY_SLAM, move4=MOVE_SING
	givemon SPECIES_SWELLOW, 40, move1=MOVE_FLY, move2=MOVE_FACADE, move3=MOVE_AERIAL_ACE, move4=MOVE_QUICK_ATTACK
	addmoney 10000
	callnative Debug_JadeSetFastOptions
	special JadeQuest_DebugCatchUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	release
	end

@ Project Jade (G19-t): `jade.py play --rainbow`, set up in src/jade_dev.c (JADE_DEV_BOOT_RAINBOW). The fan stands right
@ above the player; talk to him for The Rainbow Wing, then go to Mt. Chimney (Fly to Lavaridge, Route 112's cable car).
Debug_EventScript_JadeRainbowTest::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_JADE_TYPE_ANALYSIS
	givemon SPECIES_BLAZIKEN, 55, move1=MOVE_BLAZE_KICK, move2=MOVE_SKY_UPPERCUT, move3=MOVE_ROCK_SLIDE, move4=MOVE_BULK_UP
	givemon SPECIES_GARDEVOIR, 52, move1=MOVE_PSYCHIC, move2=MOVE_MOONBLAST, move3=MOVE_CALM_MIND, move4=MOVE_THUNDERBOLT
	givemon SPECIES_SWELLOW, 50, move1=MOVE_FLY, move2=MOVE_FACADE, move3=MOVE_AERIAL_ACE, move4=MOVE_QUICK_ATTACK
	additem ITEM_SUPER_POTION, 5
	special JadeQuest_DebugCatchUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ For captures of the quest givers' quests (G25-d/e): warps beside each scene.
Debug_EventScript_JadeGiversToOldale::
	lockall
	warpsilent MAP_OLDALE_TOWN, 16, 9
	waitstate
	end

Debug_EventScript_JadeGiversToRoute101::
	lockall
	warpsilent MAP_ROUTE101, 7, 24
	waitstate
	end

Debug_EventScript_JadeGiversToRustboro::
	lockall
	warpsilent MAP_RUSTBORO_CITY_HOUSE4, 7, 6
	waitstate
	end

Debug_EventScript_JadeGiversToRoute116::
	lockall
	warpsilent MAP_ROUTE116, 5, 11
	waitstate
	end

Debug_EventScript_JadeGiversToRoute116North::
	lockall
	warpsilent MAP_ROUTE116, 14, 5
	waitstate
	end

Debug_EventScript_JadeGiversToRoute102::
	lockall
	warpsilent MAP_ROUTE102, 41, 5
	waitstate
	end

Debug_EventScript_JadeGiversToDewford::
	lockall
	warpsilent MAP_DEWFORD_TOWN, 17, 14
	waitstate
	end

Debug_EventScript_JadeGiversToRoute109::
	lockall
	warpsilent MAP_ROUTE109, 32, 11
	waitstate
	end

Debug_EventScript_JadeGiversToRoute104::
	lockall
	warpsilent MAP_ROUTE104, 16, 59
	waitstate
	end

Debug_EventScript_JadeGiversToSlateport::
	lockall
	warpsilent MAP_SLATEPORT_CITY_HOUSE2, 4, 6
	waitstate
	end

Debug_EventScript_JadeGiversToPacifidlog::
	lockall
	warpsilent MAP_PACIFIDLOG_TOWN, 3, 16
	waitstate
	end

Debug_EventScript_JadeGiversToIslet::
	lockall
	warpsilent MAP_ROUTE118, 42, 13
	waitstate
	end

Debug_EventScript_JadeGiversToChannel::
	lockall
	warpsilent MAP_ROUTE118, 8, 18
	waitstate
	end

Debug_EventScript_JadeGiversToMauville::
	lockall
	warpsilent MAP_MAUVILLE_CITY_HOUSE3, 2, 5
	waitstate
	end

@ Project Jade (G25-j): `jade.py play --weathertail`. Treecko Village, 6 steps below its square; walk up.
Debug_EventScript_JadeWeatherTailTest::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_VISITED_FORTREE_CITY
	setflag FLAG_RECEIVED_CASTFORM
	givemon SPECIES_CASTFORM_NORMAL, 25, ITEM_MYSTIC_WATER
	givemon SPECIES_MARSHTOMP, 36, move1=MOVE_MUDDY_WATER, move2=MOVE_TAKE_DOWN, move3=MOVE_PROTECT, move4=MOVE_MUD_SHOT
	givemon SPECIES_SWELLOW, 34, move1=MOVE_AERIAL_ACE, move2=MOVE_QUICK_ATTACK, move3=MOVE_ENDEAVOR, move4=MOVE_DOUBLE_TEAM
	givemon SPECIES_KIRLIA, 33, move1=MOVE_PSYCHIC, move2=MOVE_CALM_MIND, move3=MOVE_DRAINING_KISS, move4=MOVE_TELEPORT
	additem ITEM_ULTRA_BALL, 10
	additem ITEM_SUPER_POTION, 5
	special JadeQuest_DebugCatchUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ Project Jade (G19-e): `jade.py play --omen`. 5 badges, in Fortree below the treehouse's ladder, beside the couple at
@ its foot (10,17 and 11,17): left once, then face up and talk to the man.
Debug_EventScript_JadeOmenTest::
	call EventScript_JadeSkipIntro_SetState
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_JADE_TYPE_ANALYSIS
	settrainerflag TRAINER_COLIN
	givemon SPECIES_MARSHTOMP, 36, move1=MOVE_MUDDY_WATER, move2=MOVE_TAKE_DOWN, move3=MOVE_PROTECT, move4=MOVE_MUD_SHOT
	givemon SPECIES_SWELLOW, 34, move1=MOVE_AERIAL_ACE, move2=MOVE_QUICK_ATTACK, move3=MOVE_ENDEAVOR, move4=MOVE_DOUBLE_TEAM
	givemon SPECIES_KIRLIA, 33, move1=MOVE_PSYCHIC, move2=MOVE_CALM_MIND, move3=MOVE_DRAINING_KISS, move4=MOVE_TELEPORT
	additem ITEM_ULTRA_BALL, 10
	additem ITEM_SUPER_POTION, 5
	special JadeQuest_DebugCatchUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ For captures: onto Route 120, two steps above the path's row 19 where the Absol crosses.
Debug_EventScript_JadeOmenRoute::
	lockall
	warpsilent MAP_ROUTE120, 4, 17
	waitstate
	end

@ For captures: onto Route 120 at the Absol's ledge after the quest.
Debug_EventScript_JadeOmenLedge::
	lockall
	warpsilent MAP_ROUTE120, 2, 27
	waitstate
	end

@ For captures: onto Route 120, two steps above the forest's edge east of the great tree.
Debug_EventScript_JadeTreeEdge::
	lockall
	warpsilent MAP_ROUTE120, 12, 73
	waitstate
	end

@ For captures: back into Fortree's Pokémon Center.
Debug_EventScript_JadeTreeBack::
	lockall
	warpsilent MAP_FORTREE_CITY_POKEMON_CENTER_1F, 7, 4
	waitstate
	end

@ For captures (`c` line in a shot steps file): into Petalburg Woods' north part, west of the north-east strip.
Debug_EventScript_JadeWoodsEnter::
	lockall
	warpsilent MAP_PETALBURG_WOODS, 34, 10
	waitstate
	end

@ For captures: back onto Route 104 below the Slakoth keeper.
Debug_EventScript_JadeWoodsBack::
	lockall
	warpsilent MAP_ROUTE104, 20, 43
	waitstate
	end

@ Project Jade (G19-l): `jade.py play --rogues`. The champion boot's save; a report is open on Route 119 (slot 1:
@ spot JUNGLE + 1, rogue 2 = Scizor, tier II, spawn 2 = 33,8) and Birch's next report rings after 3 steps. The warp
@ reloads the map so the rogue stands on its tile.
Debug_EventScript_JadeRoguesTest::
	call Debug_EventScript_JadeChampionTest_Setup
	setvar VAR_JADE_ROGUE_SLOT_0, 0x223
	setvar VAR_JADE_ROGUE_SLOT_1, 0
	setvar VAR_JADE_ROGUE_STEPS, 4
	quest_complete QUEST_ROGUE_SHIFTRY @ G19-b: the champion's first report, long done here
	quest_start QUEST_ROGUE_JUNGLE
	warpsilent MAP_ROUTE119, 33, 10
	waitstate
	end

@ Project Jade (G22-e): `jade.py play --holiday`.
Debug_EventScript_JadeHolidayTest::
	call Debug_EventScript_JadeBagTest_Setup
	release
	end

@ Project Jade (G21): the bag's party panel. Debug menu (R+Start) > Scripts isn't wired; the boot ROM
@ `jade.py play --bag` (src/jade_dev.c) runs this on Route 101, then the player opens the bag. A varied party with an
@ egg; TMs that everyone, some or no one can learn, and Shadow Ball, which Gengar already knows; berries for the
@ Berries pocket. Gen 1-3 species only (a disabled one hangs `givemon`).
Debug_EventScript_JadeBagTest::
	call Debug_EventScript_JadeBagTest_Setup
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeBagTest_Setup::
	getpartysize
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_JadeBagTest_SetupDone
	givemon SPECIES_PIKACHU, 30
	givemon SPECIES_GEODUDE, 30
	givemon SPECIES_GYARADOS, 30
	givemon SPECIES_GENGAR, 40, move1=MOVE_SHADOW_BALL, move2=MOVE_HYPNOSIS, move3=MOVE_SLUDGE_BOMB, move4=MOVE_DESTINY_BOND
	givemon SPECIES_BLAZIKEN, 40
	giveegg SPECIES_TOGEPI
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	additem ITEM_TM_PROTECT
	additem ITEM_TM_THUNDERBOLT
	additem ITEM_TM_ICE_BEAM
	additem ITEM_TM_FLAMETHROWER
	additem ITEM_TM_SHADOW_BALL
	additem ITEM_TM_EARTHQUAKE
	additem ITEM_TM_SWORDS_DANCE
	additem ITEM_TM_SURF
	additem ITEM_ORAN_BERRY, 3
	additem ITEM_SITRUS_BERRY, 3
	additem ITEM_CHERI_BERRY, 3
	additem ITEM_RAWST_BERRY, 3
	additem ITEM_PECHA_BERRY, 3
	additem ITEM_FIGY_BERRY, 3
	additem ITEM_POMEG_BERRY, 3
	additem ITEM_RAZZ_BERRY, 3
	additem ITEM_OCCA_BERRY, 3
	additem ITEM_PASSHO_BERRY, 3
	additem ITEM_RINDO_BERRY, 3
	additem ITEM_CHILAN_BERRY, 3
	additem ITEM_LIECHI_BERRY, 3
	additem ITEM_POTION, 5
	callnative Debug_JadeSetFastOptions
Debug_EventScript_JadeBagTest_SetupDone:
	return

@ Project Jade (G10-k, Theta chapter T5b): the meteor run. The boot ROM `jade.py play --meteorrun` (src/jade_dev.c) runs
@ this on Route 101: the run at once (special JadeMeteorRun_Start), then the damage taken (VAR_RESULT, %) and the
@ restarts (VAR_0x8006), the Big Nuggets (VAR_0x8005) and Nuggets (VAR_0x8004) picked up, and another go.
Debug_EventScript_JadeMeteorRunTest::
	lockall
	special JadeMeteorRun_Start
	buffernumberstring STR_VAR_1, VAR_RESULT
	buffernumberstring STR_VAR_2, VAR_0x8006
	msgbox Debug_Text_JadeMeteorRunDone, MSGBOX_DEFAULT
	call JadeTheta_EventScript_GiveRunLoot
	msgbox Debug_Text_JadeMeteorRunAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeMeteorRunTest
	releaseall
	end

Debug_Text_JadeMeteorRunDone:
	.string "Meteor run over: {STR_VAR_1}% damage taken\n"
	.string "(kept for Deoxys on RADICAL), {STR_VAR_2} restarts.$"

Debug_Text_JadeMeteorRunAgain:
	.string "Fly it again?$"

@ Project Jade (G10-k, Theta chapter T6): the space cutscene. The boot ROM `jade.py play --space` (src/jade_dev.c)
@ runs this on Route 101: the cutscene at once (special JadeThetaSpace_Start), then another go.
Debug_EventScript_JadeSpaceTest::
	lockall
	special JadeThetaSpace_Start
	msgbox Debug_Text_JadeSpaceAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_JadeSpaceTest
	releaseall
	end

Debug_Text_JadeSpaceAgain:
	.string "Watch the space scene again?$"

@ Project Jade (G21-d): evolving from the party menu. The boot ROM `jade.py play --evolve` (src/jade_dev.c) runs this
@ on Route 101: a Lv2 wild Wurmple; Bulbasaur and Charmander (holding an Exp. Share) are one point short of Lv16, so
@ both reach the level they evolve at. After the battle a banner says each can evolve; the party menu has EVOLVE.
Debug_EventScript_JadeEvolveTest::
	call Debug_EventScript_JadeEvolveTest_Setup
	special HealPlayerParty
	setwildbattle SPECIES_WURMPLE, 2
	dowildbattle
	release
	end

@ test/jade_debug_battle_test.c
Debug_EventScript_JadeEvolveTest_Setup::
	getpartysize
	goto_if_ne VAR_RESULT, 0, Debug_EventScript_JadeEvolveTest_SetupDone
	givemon SPECIES_BULBASAUR, 15
	givemon SPECIES_CHARMANDER, 15, ITEM_EXP_SHARE
	givemon SPECIES_PIDGEY, 10
	callnative Debug_JadeSetExpToNextLevel
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_BADGE01_GET
	setflag FLAG_JADE_TYPE_ANALYSIS
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	additem ITEM_RARE_CANDY, 5
	callnative Debug_JadeSetFastOptions
Debug_EventScript_JadeEvolveTest_SetupDone:
	return

Debug_EventScript_Script_7::
	release
	end

Debug_EventScript_Script_8::
	release
	end

Debug_CheckSaveBlock::
	callnative CheckSaveBlock1Size
	msgbox Debug_SaveBlock1Size, MSGBOX_DEFAULT
	callnative CheckSaveBlock2Size
	msgbox Debug_SaveBlock2Size, MSGBOX_DEFAULT
	callnative CheckSaveBlock3Size
	msgbox Debug_SaveBlock3Size, MSGBOX_DEFAULT
	callnative CheckPokemonStorageSize
	msgbox Debug_PokemonStorageSize, MSGBOX_DEFAULT
	release
	end

Debug_SaveBlock1Size::
	.string "SaveBlock1 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_SaveBlock2Size::
	.string "SaveBlock2 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_SaveBlock3Size::
	.string "SaveBlock3 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_PokemonStorageSize::
	.string "{PKMN}Storage size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_CheckROMSpace::
	callnative CheckROMSize
	msgbox Debug_ROMSize, MSGBOX_DEFAULT
	release
	end

Debug_ROMSize::
	.string "ROM size: {STR_VAR_1}MB/32MB.\n"
	.string "Free space: {STR_VAR_2}MB.$"

Debug_HatchAnEgg::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_HatchAnEgg_End
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_ne VAR_RESULT, SPECIES_EGG, DebugScript_HatchAnEgg_CantForceHatch
	special EggHatch
Debug_HatchAnEgg_End::
	releaseall
	end

Debug_NoPokemon::
	msgbox DebugScript_Text_EmptyParty, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_HatchAnEgg_CantForceHatch::
	msgbox DebugScript_HatchAnEgg_Text_NotAnEgg, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_Text_EmptyParty::
	.string "You have no Pokémon nor Eggs.$"

DebugScript_HatchAnEgg_Text_NotAnEgg::
	.string "That's not a Pokémon Egg.$"

DebugScript_ZeroDaycareMons::
	msgbox DebugText_DaycareNoPokemon, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_OneDaycareMons::
	msgbox DebugText_DaycareOnePokemon, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_DaycareMonsNotCompatible::
	msgbox DebugText_DaycarePokemonNotCompatible, MSGBOX_DEFAULT
	releaseall
	end

DebugText_DaycareNoPokemon:
	.string "You have no Pokémon at Daycare.$"

DebugText_DaycareOnePokemon:
	.string "You have only one Pokémon at Daycare.$"

DebugText_DaycarePokemonNotCompatible:
	.string "Your Pokémon at Daycare can't\nhave babies together!$"

Debug_ShowExpansionVersion::
	callnative BufferExpansionVersion
	msgbox Debug_ExpansionVersion, MSGBOX_DEFAULT
	release
	end

Debug_ExpansionVersion:
	.string "pokeemerald-expansion {STR_VAR_1}$"

Debug_Follower_NPC_Not_Enabled::
	msgbox Debug_Enable_To_Use_Follower_NPCs, MSGBOX_DEFAULT
	release
	end

Debug_Enable_To_Use_Follower_NPCs:
	.string "Feature unavailable.\nSet FNPC_ENABLE_NPC_FOLLOWERS to\lTRUE in 'include/config/follower_npc.h'.$"

Debug_Follower_NPC_Event_Script::
	lock
	facefollowernpc
	msgbox Debug_Follower_NPC_Test_Message, MSGBOX_DEFAULT
	releaseall
	end

Debug_Follower_NPC_Test_Message:
	.string "This is a Follower NPC test.$"

Debug_EventScript_Mining_Minigame::
	fadescreen FADE_TO_BLACK
	special StartMining
	release
	end

Debug_EventScript_Steven_Multi::
	call MossdeepCity_SpaceCenter_2F_EventScript_ChoosePartyForMultiBattle
	release
	end

Debug_EventScript_WallyTutorial::
	special SavePlayerParty
	special LoadWallyZigzagoon
	special StartWallyTutorialBattle
	special LoadPlayerParty
	release
	end

Debug_BerryPestsDisabled::
	msgbox DebugText_BerryPestsDisabled, MSGBOX_DEFAULT
	release
	end

DebugText_BerryPestsDisabled:
	.string "OW_BERRY_PESTS is disabled.\n"
	.string "Unable to force pests onto berry trees.$"

Debug_BerryWeedsDisabled::
	msgbox DebugText_BerryWeedsDisabled, MSGBOX_DEFAULT
	release
	end

DebugText_BerryWeedsDisabled:
	.string "OW_BERRY_WEEDS is disabled.\n"
	.string "Unable to force weeds onto berry trees.$"

Debug_EventScript_InflictStatus1::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	dynmultipush Debug_EventScript_InflictStatus1_Text_Single, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_PartyWide, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 2
	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Single
	case 1, Debug_EventScript_InflictStatus1_Party
	case 2, Debug_EventScript_InflictStatus1_Close
Debug_EventScript_InflictStatus1_Close:
	releaseall
	end

Debug_EventScript_InflictStatus1_Single:
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	dynmultipush Debug_EventScript_InflictStatus1_Text_Poison, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_Paralysis, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Sleep, 2
	dynmultipush Debug_EventScript_InflictStatus1_Text_Burn, 3
	dynmultipush Debug_EventScript_InflictStatus1_Text_Freeze, 4
	dynmultipush Debug_EventScript_InflictStatus1_Text_Frostbite, 5
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 6
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Single_Poison
	case 1, Debug_EventScript_InflictStatus1_Single_Paralysis
	case 2, Debug_EventScript_InflictStatus1_Single_Sleep
	case 3, Debug_EventScript_InflictStatus1_Single_Burn
	case 4, Debug_EventScript_InflictStatus1_Single_Freeze
	case 5, Debug_EventScript_InflictStatus1_Single_Frostbite
	case 6, Debug_EventScript_InflictStatus1_Close
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	releaseall
	end

Debug_EventScript_KoPokemon::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	setko VAR_0x8004
	releaseall
	end

Debug_EventScript_SetHiddenNature::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	dynmultipush Debug_EventScript_ChangeNature_Text_Hardy, 0
	dynmultipush Debug_EventScript_ChangeNature_Text_Lonely, 1
	dynmultipush Debug_EventScript_ChangeNature_Text_Brave, 2
	dynmultipush Debug_EventScript_ChangeNature_Text_Adamant, 3
	dynmultipush Debug_EventScript_ChangeNature_Text_Naughty, 4
	dynmultipush Debug_EventScript_ChangeNature_Text_Bold, 5
	dynmultipush Debug_EventScript_ChangeNature_Text_Docile, 6
	dynmultipush Debug_EventScript_ChangeNature_Text_Relaxed, 7
	dynmultipush Debug_EventScript_ChangeNature_Text_Impish, 8
	dynmultipush Debug_EventScript_ChangeNature_Text_Lax, 9
	dynmultipush Debug_EventScript_ChangeNature_Text_Timid, 10
	dynmultipush Debug_EventScript_ChangeNature_Text_Hasty, 11
	dynmultipush Debug_EventScript_ChangeNature_Text_Serious, 12
	dynmultipush Debug_EventScript_ChangeNature_Text_Jolly, 13
	dynmultipush Debug_EventScript_ChangeNature_Text_Naive, 14
	dynmultipush Debug_EventScript_ChangeNature_Text_Modest, 15
	dynmultipush Debug_EventScript_ChangeNature_Text_Mild, 16
	dynmultipush Debug_EventScript_ChangeNature_Text_Quiet, 17
	dynmultipush Debug_EventScript_ChangeNature_Text_Bashful, 18
	dynmultipush Debug_EventScript_ChangeNature_Text_Rash, 19
	dynmultipush Debug_EventScript_ChangeNature_Text_Calm, 20
	dynmultipush Debug_EventScript_ChangeNature_Text_Gentle, 21
	dynmultipush Debug_EventScript_ChangeNature_Text_Sassy, 22
	dynmultipush Debug_EventScript_ChangeNature_Text_Careful, 23
	dynmultipush Debug_EventScript_ChangeNature_Text_Quirky, 24
	dynmultistack 0, 0, TRUE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	special SetHiddenNature
	releaseall
	end

Debug_EventScript_SetAbility::
	special ChoosePartyMon
	callnative DebugNative_GetAbilityNames
	dynmultipush gStringVar1, 0
	dynmultipush gStringVar2, 1
	dynmultipush gStringVar3, 2
	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, Debug_EventScript_SetAbilityClose
	special SetAbility
Debug_EventScript_SetAbilityClose:
	releaseall
	end

Debug_EventScript_SetFriendship::
	special ChoosePartyMon
	callnative DebugNative_Party_SetFriendship
	releaseall
	end

Debug_EventScript_GivePokerus::
	special ChoosePartyMon
	callnative DebugNative_Party_SetPokerus
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Poison:
	setstatus1 STATUS1_POISON, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Paralysis:
	setstatus1 STATUS1_PARALYSIS, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Sleep:
	setstatus1 STATUS1_SLEEP, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Burn:
	setstatus1 STATUS1_BURN, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Freeze:
	setstatus1 STATUS1_FREEZE, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Frostbite:
	setstatus1 STATUS1_FROSTBITE, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Party:
	dynmultipush Debug_EventScript_InflictStatus1_Text_Poison, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_Paralysis, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Sleep, 2
	dynmultipush Debug_EventScript_InflictStatus1_Text_Burn, 3
	dynmultipush Debug_EventScript_InflictStatus1_Text_Freeze, 4
	dynmultipush Debug_EventScript_InflictStatus1_Text_Frostbite, 5
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 6
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Party_Poison
	case 1, Debug_EventScript_InflictStatus1_Party_Paralysis
	case 2, Debug_EventScript_InflictStatus1_Party_Sleep
	case 3, Debug_EventScript_InflictStatus1_Party_Burn
	case 4, Debug_EventScript_InflictStatus1_Party_Freeze
	case 5, Debug_EventScript_InflictStatus1_Party_Frostbite
	case 6, Debug_EventScript_InflictStatus1_Close
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Poison:
	setstatus1 STATUS1_POISON, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Paralysis:
	setstatus1 STATUS1_PARALYSIS, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Sleep:
	setstatus1 STATUS1_SLEEP, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Burn:
	setstatus1 STATUS1_BURN, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Freeze:
	setstatus1 STATUS1_FREEZE, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Frostbite:
	setstatus1 STATUS1_FROSTBITE, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Text_Single:
	.string "Single$"

Debug_EventScript_InflictStatus1_Text_PartyWide:
	.string "Party-wide$"

Debug_EventScript_InflictStatus1_Text_Close:
	.string "Close$"

Debug_EventScript_InflictStatus1_Text_Poison:
	.string "Poison$"

Debug_EventScript_InflictStatus1_Text_Paralysis:
	.string "Paralysis$"

Debug_EventScript_InflictStatus1_Text_Sleep:
	.string "Sleep$"

Debug_EventScript_InflictStatus1_Text_Burn:
	.string "Burn$"

Debug_EventScript_InflictStatus1_Text_Freeze:
	.string "Freeze$"

Debug_EventScript_InflictStatus1_Text_Frostbite:
	.string "Frostbite$"

Debug_EventScript_InflictStatus1_Text_KO:
	.string "KO$"

Debug_EventScript_ChangeNature_Text_Hardy:
	.string "Hardy$"
Debug_EventScript_ChangeNature_Text_Lonely:
	.string "Lonely$"
Debug_EventScript_ChangeNature_Text_Brave:
	.string "Brave$"
Debug_EventScript_ChangeNature_Text_Adamant:
	.string "Adamant$"
Debug_EventScript_ChangeNature_Text_Naughty:
	.string "Naughty$"
Debug_EventScript_ChangeNature_Text_Bold:
	.string "Bold$"
Debug_EventScript_ChangeNature_Text_Docile:
	.string "Docile$"
Debug_EventScript_ChangeNature_Text_Relaxed:
	.string "Relaxed$"
Debug_EventScript_ChangeNature_Text_Impish:
	.string "Impish$"
Debug_EventScript_ChangeNature_Text_Lax:
	.string "Lax$"
Debug_EventScript_ChangeNature_Text_Timid:
	.string "Timid$"
Debug_EventScript_ChangeNature_Text_Hasty:
	.string "Hasty$"
Debug_EventScript_ChangeNature_Text_Serious:
	.string "Serious$"
Debug_EventScript_ChangeNature_Text_Jolly:
	.string "Jolly$"
Debug_EventScript_ChangeNature_Text_Naive:
	.string "Naive$"
Debug_EventScript_ChangeNature_Text_Modest:
	.string "Modest$"
Debug_EventScript_ChangeNature_Text_Mild:
	.string "Mild$"
Debug_EventScript_ChangeNature_Text_Quiet:
	.string "Quiet$"
Debug_EventScript_ChangeNature_Text_Bashful:
	.string "Bashful$"
Debug_EventScript_ChangeNature_Text_Rash:
	.string "Rash$"
Debug_EventScript_ChangeNature_Text_Calm:
	.string "Calm$"
Debug_EventScript_ChangeNature_Text_Gentle:
	.string "Gentle$"
Debug_EventScript_ChangeNature_Text_Sassy:
	.string "Sassy$"
Debug_EventScript_ChangeNature_Text_Careful:
	.string "Careful$"
Debug_EventScript_ChangeNature_Text_Quirky:
	.string "Quirky$"

Debug_EventScript_EWRAMCounters::
	callnative CheckEWRAMCounters
	msgbox Debug_EventScript_EWRAMCounters_Text, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_EWRAMCounters_Text::
	.string "Follower Steps: {STR_VAR_1}.\n"
	.string "Fishing Chain: {STR_VAR_2}.$"

Debug_EventScript_FontTest_Text_1::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Angel Adept Blind Bodice Clique\n"
	.string "Coast Dunce Docile Enact Eosin\l"
	.string "Furlong Focal Gnome Gondola Human\l"
	.string "Hoist Inlet Iodine Justin Jocose\l"
	.string "Knoll Koala Linden Loads Milliner\l"
	.string "Modal Number Nodule Onset Oddball\l"
	.string "Pneumo Poncho Quanta Qophs Rhone\l"
	.string "Roman Snout Sodium Tundra Tocsin\l"
	.string "Uncle Udder Vulcan Vocal Whale\l"
	.string "Woman Xmas Xenon Yunnan Young\l"
	.string "Zloty Zodiac.$"

Debug_EventScript_FontTest_Text_2::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Angel angel adept for the nuance loads\n"
	.string "of the arena cocoa and quaalude. Blind\l"
	.string "blind bodice for the submit oboe of the\l"
	.string "club snob and abbot. Clique clique\l"
	.string "coast for the pouch loco of the franc\l"
	.string "assoc and accede. Dunce dunce docile\l"
	.string "for the loudness mastodon of the\l"
	.string "loud statehood and huddle.$"

Debug_EventScript_FontTest_Text_3::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Enact enact eosin for the quench coed\n"
	.string "of the pique canoe and bleep. Furlong\l"
	.string "furlong focal for the genuflect\l"
	.string "profound of the motif aloof and offers.\l"
	.string "Gnome gnome gondola for the impugn\l"
	.string "logos of the unplug analog and smuggle.\l"
	.string "Human human hoist for the buddhist\l"
	.string "alcohol of the riyadh caliph and\l"
	.string "bathhouse.$"

Debug_EventScript_FontTest_Text_4::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Inlet inlet iodine for the quince\n"
	.string "champion of the ennui scampi and shiite.\l"
	.string "Justin justin jocose for the djibouti\l"
	.string "sojourn of the oranj raj and hajjis.\l"
	.string "Knoll knoll koala for the banknote\l"
	.string "lookout of the dybbuk outlook and\l"
	.string "trekked. Linden linden loads for the\l"
	.string "ulna monolog of the consul menthol and\l"
	.string "shallot.$"

Debug_EventScript_FontTest_Text_5::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Milliner milliner modal for the alumna\n"
	.string "solomon of the album custom and summon.\l"
	.string "Number number nodule for the unmade\l"
	.string "economic of the shotgun bison and\l"
	.string "tunnel. Onset onset oddball for the\l"
	.string "abandon podium of the antiquo tempo\l"
	.string "and moonlit. Pneumo pneumo poncho for\l"
	.string "the dauphin opossum of the holdup\l"
	.string "bishop and supplies.$"

Debug_EventScript_FontTest_Text_6::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Quanta quanta qophs for the inquest\n"
	.string "sheqel of the cinq coq and suqqu. Rhone\l"
	.string "rhone roman for the burnt porous of the\l"
	.string "lemur clamor and carrot. Snout snout\l"
	.string "sodium for the ensnare bosom of the\l"
	.string "genus pathos and missing. Tundra\l"
	.string "tundra tocsin for the nutmeg isotope\l"
	.string "of the peasant ingot and ottoman.$"

Debug_EventScript_FontTest_Text_7::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Uncle uncle udder for the dunes cloud\n"
	.string "of the hindu thou and continuum. Vulcan\l"
	.string "vulcan vocal for the alluvial ovoid of\l"
	.string "the yugoslav chekhov and revved. Whale\l"
	.string "whale woman for the meanwhile blowout\l"
	.string "of the forepaw meadow and glowworm.\l"
	.string "Xmas xmas xenon for the bauxite\l"
	.string "doxology of the tableaux equinox and\l"
	.string "exxon.$"

Debug_EventScript_FontTest_Text_8::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Yunnan yunnan young for the dynamo\n"
	.string "coyote of the obloquy employ and\l"
	.string "sayyid. Zloty zloty zodiac for the gizmo\l"
	.string "ozone of the franz laissez and buzzing.$"


Debug_EventScript_FontTest_Text_9::                 @ Special thanks to Nintendo for this nice pangram to test other glyphs
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "42 × 138 = 5796.\n"
	.string "Mr Jock, TV quiz PhD: bags 20% fewer\l"
	.string "lynx at a café; voilà, they're “worth”\l"
	.string "♂1/♀1 = ¥1. That's 10 + 9 - 8 = 11\l"
	.string "Nintendo GBA can connect to a Nintendo\l"
	.string "GameCube console! He claimed-though I don't\l"
	.string "believe him-to have done so in an eyes-shut\l"
	.string "state…?$"

Debug_PrintFontTest::
	msgbox Debug_EventScript_FontTest_Text_1, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_2, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_3, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_4, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_5, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_6, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_7, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_8, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_9, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FontTest::
	lockall
	goto Debug_PrintFontTest
@	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
@	dynmultipush Debug_EventScript_InflictStatus1_Text_Single, 0
@	dynmultipush Debug_EventScript_InflictStatus1_Text_PartyWide, 1
@	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 2
@	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
@	switch VAR_RESULT
@	case 0, Debug_EventScript_InflictStatus1_Single
@	case 1, Debug_EventScript_InflictStatus1_Party
@	case 2, Debug_EventScript_InflictStatus1_Close
@Debug_EventScript_InflictStatus1_Close:
@	releaseall
@	end

Debug_EventScript_TellTheTime::
	callnative DebugMenu_CalculateTime
	msgbox Debug_EventScript_TellTheTime_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_PrintTimeOfDay::
	callnative DebugMenu_CalculateTimeOfDay
	msgbox DebugEventScript_PrintWeekday_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FakeRTCNotEnabled::
	msgbox Debug_EventScript_FakeRTCNotEnabled_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FakeRTCNotEnabled_Text_0:
	.string "You currently do not have Fake RTC\nenabled. Please enable it in include/\lconfig/overworld.h$"


Debug_EventScript_TellTheTime_Text_0:
	.string "Time and date:\n"
	.string "{STR_VAR_1}, {STR_VAR_2}:{STR_VAR_3}$"

DebugEventScript_PrintWeekday_Text_0:
	.string "Time of day: {STR_VAR_1}$"

@ Project Jade, goal 5b (N-6): the run after a lost Nuzlocke run starts in Littleroot Town as if the intro
@ were done: the truck, Mom, the wall clock (the lost run's time is kept), Dad on TV and meeting the rival.
@ Next is Birch's rescue on Route 101. The flags and vars are the ones the vanilla intro scripts leave set
@ (InsideOfTruck, LittlerootTown, players_house.inc, both houses). Run by RunScriptImmediately at the end of
@ the run reset (JadeNuzlocke_SkipIntroForNextRun); the player is then warped to the town's centre.
EventScript_JadeSkipIntro::
	call EventScript_JadeSkipIntro_SetState
	end

@ Also used by the rogue Zorua test ROM's setup (Debug_EventScript_JadeRogueTest_Setup).
EventScript_JadeSkipIntro_SetState::
	setflag FLAG_SET_WALL_CLOCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL
	setflag FLAG_MET_RIVAL_MOM
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, EventScript_JadeSkipIntroFemale
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	return

EventScript_JadeSkipIntroFemale:
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	return

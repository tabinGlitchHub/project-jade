@ Project Jade (goal 11): the champion system. The logic is in src/jade_champion.c; the maps that use these
@ scripts are the League lobby, the Elite Four rooms, the champion room and the Hall of Fame.
@
@ VAR_JADE_CHAMPION is the champion the player faces in the champion room, or (while the player holds the
@ title) the challenger they defend it against. trainerbattle takes a fixed trainer id, so each candidate has
@ its own branch.

@ ------------------------------------------------------------------ champion room: the player challenges
JadeChampion_EventScript_ChampionBattle::
	@ The room starts this battle itself, not by talking: trainerbattle's reveal moves VAR_LAST_TALKED.
	setvar VAR_LAST_TALKED, LOCALID_CHAMPIONS_ROOM_WALLACE
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	switch VAR_JADE_CHAMPION
	case JADE_CHAMP_LISIA, JadeChampion_EventScript_ChampLisia
	case JADE_CHAMP_SCOTT, JadeChampion_EventScript_ChampScott
	case JADE_CHAMP_VITO, JadeChampion_EventScript_ChampVito
	case JADE_CHAMP_WALLY, JadeChampion_EventScript_ChampWally
	case JADE_CHAMP_RED, JadeChampion_EventScript_ChampRed
	case JADE_CHAMP_LEAF, JadeChampion_EventScript_ChampLeaf
	case JADE_CHAMP_BLUE, JadeChampion_EventScript_ChampBlue
	case JADE_CHAMP_STEVEN, JadeChampion_EventScript_ChampSteven
	case JADE_CHAMP_SIDNEY, JadeChampion_EventScript_ChampSidney
	case JADE_CHAMP_PHOEBE, JadeChampion_EventScript_ChampPhoebe
	case JADE_CHAMP_GLACIA, JadeChampion_EventScript_ChampGlacia
	case JADE_CHAMP_DRAKE, JadeChampion_EventScript_ChampDrake
	case JADE_CHAMP_DRAKE_ORANGE, JadeChampion_EventScript_ChampDrakeOrange
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLACE, EverGrandeCity_ChampionsRoom_Text_Defeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampLisia:
	msgbox JadeChampion_Text_LisiaChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_LISIA, JadeChampion_Text_LisiaDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampScott:
	msgbox JadeChampion_Text_ScottChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_SCOTT, JadeChampion_Text_ScottDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampVito:
	msgbox JadeChampion_Text_VitoChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_VITO, JadeChampion_Text_VitoDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampWally:
	msgbox JadeChampion_Text_WallyChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_WALLY, JadeChampion_Text_WallyDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampRed:
	msgbox JadeChampion_Text_RedChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RED, JadeChampion_Text_RedDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampLeaf:
	msgbox JadeChampion_Text_LeafChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_LEAF, JadeChampion_Text_LeafDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampBlue:
	msgbox JadeChampion_Text_BlueChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_BLUE, JadeChampion_Text_BlueDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampSteven:
	msgbox JadeChampion_Text_StevenChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_STEVEN, JadeChampion_Text_StevenDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampSidney:
	msgbox JadeChampion_Text_SidneyChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_SIDNEY, JadeChampion_Text_SidneyDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampPhoebe:
	msgbox JadeChampion_Text_PhoebeChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_PHOEBE, JadeChampion_Text_PhoebeDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampGlacia:
	msgbox JadeChampion_Text_GlaciaChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_GLACIA, JadeChampion_Text_GlaciaDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampDrake:
	msgbox JadeChampion_Text_DrakeChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_DRAKE, JadeChampion_Text_DrakeDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

JadeChampion_EventScript_ChampDrakeOrange:
	msgbox JadeChampion_Text_DrakeOrangeChampIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_DRAKE_ORANGE, JadeChampion_Text_DrakeOrangeDefeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

@ Title won back (not the first time): no rival or Birch, the champion leads the player straight in.
JadeChampion_EventScript_MarkTitleRegained::
	setvar VAR_TEMP_5, 1
	return

JadeChampion_EventScript_StraightToHallOfFame::
	msgbox JadeChampion_Text_ComeWithMeAgain, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart
	waitmovement 0
	delay 20
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExit
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ champion room: a title defence
@ The player stands in the champion's place; the challenger walks in from the door. A player who came through
@ the Elite Four (from the door: VAR_TEMP_4 = 1) walks to the seat first and the challenger appears behind;
@ until then FLAG_TEMP_12 (the room's champion object) hides the challenger.
JadeChampion_EventScript_ChampionRoomSetup::
	goto_if_unset FLAG_JADE_CHAMPION, Common_EventScript_NopReturn
	goto_if_set FLAG_JADE_DEFENDING, Common_EventScript_NopReturn
	special JadeChampion_StartDefence
	return

JadeChampion_EventScript_DefenceSetup::
	setobjectxyperm LOCALID_CHAMPIONS_ROOM_WALLACE, 6, 12
	setobjectmovementtype LOCALID_CHAMPIONS_ROOM_WALLACE, MOVEMENT_TYPE_FACE_UP
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8005, 10, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 1
	setflag FLAG_TEMP_12
	return

JadeChampion_EventScript_TakeTheSeat:
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp4
	waitmovement 0
	delay 20
	applymovement LOCALID_PLAYER, JadeChampion_Movement_PlayerTakesSeat
	waitmovement 0
	delay 30
	msgbox JadeChampion_Text_ChallengerFollows, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_CHAMPIONS_ROOM_WALLACE
	return

JadeChampion_Movement_PlayerTakesSeat:
	walk_up
	walk_up
	walk_up
	face_down
	step_end

JadeChampion_EventScript_Defence::
	lockall
	setvar VAR_TEMP_1, 1
	call_if_eq VAR_TEMP_4, 1, JadeChampion_EventScript_TakeTheSeat
	delay 30
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, JadeChampion_Movement_ChallengerApproach
	waitmovement 0
	setvar VAR_LAST_TALKED, LOCALID_CHAMPIONS_ROOM_WALLACE
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	switch VAR_JADE_CHAMPION
	case JADE_CHAMP_LISIA, JadeChampion_EventScript_DefLisia
	case JADE_CHAMP_SCOTT, JadeChampion_EventScript_DefScott
	case JADE_CHAMP_VITO, JadeChampion_EventScript_DefVito
	case JADE_CHAMP_WALLY, JadeChampion_EventScript_DefWally
	case JADE_CHAMP_RED, JadeChampion_EventScript_DefRed
	case JADE_CHAMP_LEAF, JadeChampion_EventScript_DefLeaf
	case JADE_CHAMP_BLUE, JadeChampion_EventScript_DefBlue
	case JADE_CHAMP_STEVEN, JadeChampion_EventScript_DefSteven
	case JADE_CHAMP_SIDNEY, JadeChampion_EventScript_DefSidney
	case JADE_CHAMP_PHOEBE, JadeChampion_EventScript_DefPhoebe
	case JADE_CHAMP_GLACIA, JadeChampion_EventScript_DefGlacia
	case JADE_CHAMP_DRAKE, JadeChampion_EventScript_DefDrake
	case JADE_CHAMP_DRAKE_ORANGE, JadeChampion_EventScript_DefDrakeOrange
	msgbox JadeChampion_Text_WallaceChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLACE, JadeChampion_Text_WallaceChallengerDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefLisia:
	msgbox JadeChampion_Text_LisiaChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_LISIA, JadeChampion_Text_LisiaDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefScott:
	msgbox JadeChampion_Text_ScottChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_SCOTT, JadeChampion_Text_ScottDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefVito:
	msgbox JadeChampion_Text_VitoChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_VITO, JadeChampion_Text_VitoDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefWally:
	msgbox JadeChampion_Text_WallyChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_WALLY, JadeChampion_Text_WallyDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefRed:
	msgbox JadeChampion_Text_RedChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RED, JadeChampion_Text_RedDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefLeaf:
	msgbox JadeChampion_Text_LeafChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_LEAF, JadeChampion_Text_LeafDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefBlue:
	msgbox JadeChampion_Text_BlueChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_BLUE, JadeChampion_Text_BlueDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefSteven:
	msgbox JadeChampion_Text_StevenChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_STEVEN, JadeChampion_Text_StevenDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefSidney:
	msgbox JadeChampion_Text_SidneyChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_SIDNEY, JadeChampion_Text_SidneyDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefPhoebe:
	msgbox JadeChampion_Text_PhoebeChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_PHOEBE, JadeChampion_Text_PhoebeDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefGlacia:
	msgbox JadeChampion_Text_GlaciaChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_GLACIA, JadeChampion_Text_GlaciaDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefDrake:
	msgbox JadeChampion_Text_DrakeChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_DRAKE, JadeChampion_Text_DrakeDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefDrakeOrange:
	msgbox JadeChampion_Text_DrakeOrangeChallenge, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_CHAMP_DRAKE_ORANGE, JadeChampion_Text_DrakeOrangeDefeat
	goto JadeChampion_EventScript_DefenceWon
	end

JadeChampion_EventScript_DefenceWon::
	special JadeChampion_BufferName
	msgbox JadeChampion_Text_ChallengerLeaves, MSGBOX_DEFAULT
	closemessage
	special JadeChampion_OnChampionDefeated
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, JadeChampion_Movement_ChallengerLeave
	waitmovement 0
	playfanfare MUS_OBTAIN_BADGE
	msgbox JadeChampion_Text_TitleDefended, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	call EverGrandeCity_HallOfFame_EventScript_ResetEliteFour
	warp MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F, 9, 3
	waitstate
	releaseall
	end

JadeChampion_Movement_ChallengerApproach:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

JadeChampion_Movement_ChallengerLeave:
	face_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	set_invisible
	step_end

@ ------------------------------------------------------------------ Elite Four rooms: a gym leader stands in
@ The room's own script sets VAR_TEMP_2 to the room and calls JadeChampion_GetStandInState first.
JadeChampion_EventScript_StandIn::
	goto_if_eq VAR_RESULT, 2, JadeChampion_EventScript_StandInPostBattle
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	switch VAR_TEMP_3
	case JADE_E4_ROXANNE, JadeChampion_EventScript_StandInRoxanne
	case JADE_E4_BRAWLY, JadeChampion_EventScript_StandInBrawly
	case JADE_E4_WATTSON, JadeChampion_EventScript_StandInWattson
	case JADE_E4_FLANNERY, JadeChampion_EventScript_StandInFlannery
	case JADE_E4_NORMAN, JadeChampion_EventScript_StandInNorman
	case JADE_E4_WINONA, JadeChampion_EventScript_StandInWinona
	case JADE_E4_TATE_LIZA, JadeChampion_EventScript_StandInTateLiza
	case JADE_E4_JUAN, JadeChampion_EventScript_StandInJuan
	release
	end

JadeChampion_EventScript_StandInRoxanne:
	msgbox JadeChampion_Text_RoxanneE4Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_E4_ROXANNE, JadeChampion_Text_RoxanneE4Defeat
	goto JadeChampion_EventScript_StandInDefeated
	end

JadeChampion_EventScript_StandInBrawly:
	msgbox JadeChampion_Text_BrawlyE4Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_E4_BRAWLY, JadeChampion_Text_BrawlyE4Defeat
	goto JadeChampion_EventScript_StandInDefeated
	end

JadeChampion_EventScript_StandInWattson:
	msgbox JadeChampion_Text_WattsonE4Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_E4_WATTSON, JadeChampion_Text_WattsonE4Defeat
	goto JadeChampion_EventScript_StandInDefeated
	end

JadeChampion_EventScript_StandInFlannery:
	msgbox JadeChampion_Text_FlanneryE4Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_E4_FLANNERY, JadeChampion_Text_FlanneryE4Defeat
	goto JadeChampion_EventScript_StandInDefeated
	end

JadeChampion_EventScript_StandInNorman:
	msgbox JadeChampion_Text_NormanE4Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_E4_NORMAN, JadeChampion_Text_NormanE4Defeat
	goto JadeChampion_EventScript_StandInDefeated
	end

JadeChampion_EventScript_StandInWinona:
	msgbox JadeChampion_Text_WinonaE4Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_E4_WINONA, JadeChampion_Text_WinonaE4Defeat
	goto JadeChampion_EventScript_StandInDefeated
	end

JadeChampion_EventScript_StandInTateLiza:
	msgbox JadeChampion_Text_TateLizaE4Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_E4_TATE_AND_LIZA, JadeChampion_Text_TateLizaE4Defeat
	goto JadeChampion_EventScript_StandInDefeated
	end

JadeChampion_EventScript_StandInJuan:
	msgbox JadeChampion_Text_JuanE4Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_E4_JUAN, JadeChampion_Text_JuanE4Defeat
	goto JadeChampion_EventScript_StandInDefeated
	end

JadeChampion_EventScript_StandInDefeated::
	special JadeChampion_SetRoomDefeated
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	call_if_eq VAR_TEMP_2, JADE_E4_ROOM_DRAKE, JadeChampion_EventScript_LastRoomBeaten
	goto JadeChampion_EventScript_StandInPostBattle
	end

JadeChampion_EventScript_LastRoomBeaten:
	setvar VAR_0x8004, FANCOUNTER_DEFEATED_DRAKE
	special Script_TryGainNewFanFromCounter
	special JadeChampion_PickChampion
	return

JadeChampion_EventScript_StandInPostBattle::
	switch VAR_TEMP_3
	case JADE_E4_ROXANNE, JadeChampion_EventScript_PostRoxanne
	case JADE_E4_BRAWLY, JadeChampion_EventScript_PostBrawly
	case JADE_E4_WATTSON, JadeChampion_EventScript_PostWattson
	case JADE_E4_FLANNERY, JadeChampion_EventScript_PostFlannery
	case JADE_E4_NORMAN, JadeChampion_EventScript_PostNorman
	case JADE_E4_WINONA, JadeChampion_EventScript_PostWinona
	case JADE_E4_TATE_LIZA, JadeChampion_EventScript_PostTateLiza
	case JADE_E4_JUAN, JadeChampion_EventScript_PostJuan
	release
	end

JadeChampion_EventScript_PostRoxanne:
	msgbox JadeChampion_Text_RoxanneE4Post, MSGBOX_DEFAULT
	release
	end

JadeChampion_EventScript_PostBrawly:
	msgbox JadeChampion_Text_BrawlyE4Post, MSGBOX_DEFAULT
	release
	end

JadeChampion_EventScript_PostWattson:
	msgbox JadeChampion_Text_WattsonE4Post, MSGBOX_DEFAULT
	release
	end

JadeChampion_EventScript_PostFlannery:
	msgbox JadeChampion_Text_FlanneryE4Post, MSGBOX_DEFAULT
	release
	end

JadeChampion_EventScript_PostNorman:
	msgbox JadeChampion_Text_NormanE4Post, MSGBOX_DEFAULT
	release
	end

JadeChampion_EventScript_PostWinona:
	msgbox JadeChampion_Text_WinonaE4Post, MSGBOX_DEFAULT
	release
	end

JadeChampion_EventScript_PostTateLiza:
	msgbox JadeChampion_Text_TateLizaE4Post, MSGBOX_DEFAULT
	release
	end

JadeChampion_EventScript_PostJuan:
	msgbox JadeChampion_Text_JuanE4Post, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ League lobby
@ On transition VAR_TEMP_2 = JadeChampion_GetLeagueState: 2 = a challenger is waiting (the guide meets the
@ player). The guide is hidden by FLAG_TEMP_11 unless 2. A champion with nobody waiting may run the Elite Four
@ as usual and meets a random challenger in the champion room (user, 2026-12-11).
JadeChampion_EventScript_LeagueLobbySetup::
	special JadeChampion_GetLeagueState
	copyvar VAR_TEMP_2, VAR_RESULT
	setvar VAR_TEMP_3, 0
	goto_if_ne VAR_TEMP_2, 2, JadeChampion_EventScript_HideGuide
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8005, 9, JadeChampion_EventScript_GuideStaysPut
	@ Came in from outside: the guide waits two steps in front of the player.
	subvar VAR_0x8005, 2
	setobjectxyperm LOCALID_LEAGUE_GUIDE, VAR_0x8004, VAR_0x8005
	setvar VAR_TEMP_3, 1
	return

JadeChampion_EventScript_GuideStaysPut:
	return

JadeChampion_EventScript_HideGuide:
	setflag FLAG_TEMP_11
	return

JadeChampion_EventScript_LeagueIntercept::
	lockall
	setvar VAR_TEMP_2, 4
	playse SE_PIN
	applymovement LOCALID_LEAGUE_GUIDE, Common_Movement_ExclamationMark
	waitmovement 0
	special JadeChampion_BufferName
	msgbox JadeChampion_Text_GuideIntercept, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_3, 1, JadeChampion_EventScript_FollowGuide
	fadescreen FADE_TO_BLACK
	special HealPlayerParty
	special JadeChampion_StartDefence
	warp MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM, 6, 5
	waitstate
	releaseall
	end

JadeChampion_EventScript_FollowGuide:
	applymovement LOCALID_LEAGUE_GUIDE, JadeChampion_Movement_GuideLeads
	applymovement LOCALID_PLAYER, JadeChampion_Movement_PlayerFollows
	waitmovement 0
	return

JadeChampion_Movement_GuideLeads:
	face_up
	walk_up
	walk_up
	step_end

JadeChampion_Movement_PlayerFollows:
	delay_8
	walk_up
	walk_up
	step_end

JadeChampion_EventScript_Guide::
	lock
	faceplayer
	msgbox JadeChampion_Text_GuideGoGetEm, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ PokéNav calls (src/jade_champion.c)
JadeChampion_EventScript_LeagueCall::
	lockall
	special JadeChampion_BufferName
	pokenavcall JadeChampion_Text_LeagueCall
	waitmessage
	releaseall
	end

JadeChampion_EventScript_AbsenceCall::
	lockall
	special JadeChampion_LoseTitleForAbsence
	special JadeChampion_BufferName
	pokenavcall JadeChampion_Text_AbsenceCall
	waitmessage
	releaseall
	end

@ ------------------------------------------------------------------ texts: the League
JadeChampion_Text_LeagueAwaitsChallenge::
	.string "This is the POKéMON LEAGUE.\p"
	.string "The ELITE FOUR await your\n"
	.string "challenge in EVER GRANDE CITY.\p"
	.string "We look forward to seeing you!$"

JadeChampion_Text_LeagueNoChallengers::
	.string "This is the POKéMON LEAGUE.\n"
	.string "Welcome, {PLAYER_TITLE}!\p"
	.string "No challenger has made it past\n"
	.string "the ELITE FOUR yet.\p"
	.string "We'll call you the moment someone\n"
	.string "does. Or run the ELITE FOUR\l"
	.string "yourself: a challenger is sure\l"
	.string "to follow you in!$"

JadeChampion_Text_LeagueChallengerWaits::
	.string "This is the POKéMON LEAGUE!\n"
	.string "{PLAYER_TITLE}, a challenger is\l"
	.string "waiting in the CHAMPION's room!\p"
	.string "Please come to EVER GRANDE CITY\n"
	.string "as soon as you can!$"

JadeChampion_Text_LeagueCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "This is the POKéMON LEAGUE calling\n"
	.string "for {PLAYER_TITLE}!\p"
	.string "{STR_VAR_1} has beaten the ELITE FOUR\n"
	.string "and is waiting for you in the\l"
	.string "CHAMPION's room.\p"
	.string "Please come to the POKéMON LEAGUE\n"
	.string "in EVER GRANDE CITY right away!\p"
	.string "A CHAMPION who keeps a challenger\n"
	.string "waiting too long loses the title!$"

JadeChampion_Text_AbsenceCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "This is the POKéMON LEAGUE.\p"
	.string "{PLAYER}, you never came to face\n"
	.string "your challenger.\p"
	.string "By LEAGUE rules, a CHAMPION who\n"
	.string "doesn't answer a challenge loses\l"
	.string "the title.\p"
	.string "{STR_VAR_1} is now the CHAMPION.\p"
	.string "To win the title back, you must\n"
	.string "beat the ELITE FOUR once more.$"

JadeChampion_Text_GuideIntercept:
	.string "Yo! There you are,\n"
	.string "{PLAYER_TITLE}!\p"
	.string "{STR_VAR_1} beat the ELITE FOUR and\n"
	.string "is waiting in the CHAMPION's room!\p"
	.string "The nurse will patch up your\n"
	.string "POKéMON on the way. Follow me!$"

JadeChampion_Text_GuideGoGetEm:
	.string "Go show them who the CHAMPION is!$"

JadeChampion_Text_ComeWithMeAgain:
	.string "{STR_VAR_1}: {PLAYER}{KUN}…\p"
	.string "The title is yours once more.\n"
	.string "Welcome back, CHAMPION!\p"
	.string "Come with me.$"

JadeChampion_Text_ChallengerFollows:
	.string "Footsteps echo through the hall…\p"
	.string "A challenger followed you up\n"
	.string "to the CHAMPION's room!$"

JadeChampion_Text_ChallengerLeaves:
	.string "{STR_VAR_1} gave a respectful nod\n"
	.string "and left the CHAMPION's room.$"

JadeChampion_Text_TitleDefended:
	.string "{PLAYER} defended the title of\n"
	.string "CHAMPION!$"

@ ------------------------------------------------------------------ texts: candidates
@ ChampIntro: the candidate holds the title. Challenge: the player holds it. Defeat fits both.
JadeChampion_Text_WallaceChallenge:
	.string "WALLACE: {PLAYER}{KUN}.\n"
	.string "No, CHAMPION {PLAYER}.\p"
	.string "I gave you that title with a\n"
	.string "full heart. Now I've come to see\l"
	.string "if you wear it with elegance.\p"
	.string "Shall we dance once more?$"

JadeChampion_Text_WallaceChallengerDefeat:
	.string "Bravo!\n"
	.string "The title suits you perfectly.$"

JadeChampion_Text_LisiaChampIntro:
	.string "LISIA: Welcome, welcome!\n"
	.string "You made it all the way here!\p"
	.string "I'm LISIA, contest idol and,\n"
	.string "surprise, this region's CHAMPION!\p"
	.string "A battle should dazzle the crowd\n"
	.string "as much as any contest stage.\p"
	.string "So let's give them a show\n"
	.string "they'll never forget!$"

JadeChampion_Text_LisiaChallenge:
	.string "LISIA: CHAMPION {PLAYER}!\p"
	.string "I've been practicing a brand-new\n"
	.string "routine just for this stage.\p"
	.string "Win or lose, let's make it\n"
	.string "the most beautiful battle ever!$"

JadeChampion_Text_LisiaDefeat:
	.string "What a performance!\n"
	.string "The crowd is all yours!$"

JadeChampion_Text_ScottChampIntro:
	.string "SCOTT: Hey hey, {PLAYER}!\p"
	.string "Surprised? I've scouted strong\n"
	.string "TRAINERS for years.\p"
	.string "Along the way I built quite the\n"
	.string "team myself. Strong enough to\l"
	.string "sit in this chair!\p"
	.string "Now let me see if my eye for\n"
	.string "talent was right about you!$"

JadeChampion_Text_ScottChallenge:
	.string "SCOTT: CHAMPION {PLAYER}!\n"
	.string "I always knew you'd get here.\p"
	.string "But a scout has to test his\n"
	.string "picks personally. Here I come!$"

JadeChampion_Text_ScottDefeat:
	.string "Ha! My eye never lies.\n"
	.string "You're the real deal!$"

JadeChampion_Text_VitoChampIntro:
	.string "VITO: You remember me? VITO of\n"
	.string "the WINSTRATE family!\p"
	.string "I kept training after our family\n"
	.string "battles, and I didn't stop until\l"
	.string "I reached the very top.\p"
	.string "The WINSTRATES never back down.\n"
	.string "Let's go!$"

JadeChampion_Text_VitoChallenge:
	.string "VITO: CHAMPION {PLAYER}!\p"
	.string "The whole family is cheering\n"
	.string "for me back home.\p"
	.string "I can't let them down. Here I\n"
	.string "come with everything I've got!$"

JadeChampion_Text_VitoDefeat:
	.string "I gave it my all…\n"
	.string "You really are something else!$"

JadeChampion_Text_WallyChampIntro:
	.string "WALLY: {PLAYER}!\n"
	.string "I… I'm the CHAMPION now!\p"
	.string "I never could have believed it\n"
	.string "back when you helped me catch\l"
	.string "my very first POKéMON.\p"
	.string "This time, I'll show you how\n"
	.string "strong we've become together!$"

JadeChampion_Text_WallyChallenge:
	.string "WALLY: {PLAYER}!\n"
	.string "I mean, CHAMPION {PLAYER}!\p"
	.string "I trained every single day to\n"
	.string "stand here against you.\p"
	.string "I'm not going to hold back!$"

JadeChampion_Text_WallyDefeat:
	.string "You're still ahead of me…\n"
	.string "But I'll catch up someday!$"

JadeChampion_Text_RedChampIntro:
	.string "RED: …\p"
	.string "… … …\p"
	.string "RED is the CHAMPION.\n"
	.string "His eyes are fixed on yours.$"

JadeChampion_Text_RedChallenge:
	.string "RED: …\p"
	.string "… …!$"

JadeChampion_Text_RedDefeat:
	.string "…$"

JadeChampion_Text_LeafChampIntro:
	.string "LEAF: Hi there!\n"
	.string "I came all the way from KANTO.\p"
	.string "The HOENN LEAGUE looked like fun,\n"
	.string "so I decided to take its top seat.\p"
	.string "Let's see if you can take it\n"
	.string "back from me!$"

JadeChampion_Text_LeafChallenge:
	.string "LEAF: Hi, CHAMPION {PLAYER}!\p"
	.string "RED kept talking about the HOENN\n"
	.string "LEAGUE, so I had to come see it.\p"
	.string "Show me what HOENN's best can do!$"

JadeChampion_Text_LeafDefeat:
	.string "Wow, that was so much fun!\n"
	.string "You're amazing!$"

JadeChampion_Text_BlueChampIntro:
	.string "BLUE: Hey! So you're the one\n"
	.string "everybody keeps talking about.\p"
	.string "I've been a CHAMPION before,\n"
	.string "and I'm the CHAMPION here now.\p"
	.string "Smell ya later? Not today.\n"
	.string "Let's go!$"

JadeChampion_Text_BlueChallenge:
	.string "BLUE: Yo, CHAMPION {PLAYER}!\p"
	.string "That seat looks a lot comfier\n"
	.string "with me in it.\p"
	.string "Let me show you a real CHAMPION's\n"
	.string "battle!$"

JadeChampion_Text_BlueDefeat:
	.string "What?! Not bad at all…\n"
	.string "Smell ya later!$"

JadeChampion_Text_StevenChampIntro:
	.string "STEVEN: {PLAYER}{KUN}. I've returned\n"
	.string "to the seat I once held.\p"
	.string "I've been watching you grow since\n"
	.string "the day we met in GRANITE CAVE.\p"
	.string "Now, as the CHAMPION, I'll give you\n"
	.string "everything I have!$"

JadeChampion_Text_StevenChallenge:
	.string "STEVEN: CHAMPION {PLAYER}.\p"
	.string "I gave this title up once.\n"
	.string "Today, I'd like to earn it back.\p"
	.string "Shall we begin?$"

JadeChampion_Text_StevenDefeat:
	.string "Congratulations.\n"
	.string "You shine brighter than any stone.$"

JadeChampion_Text_SidneyChampIntro:
	.string "SIDNEY: Surprised to see me in\n"
	.string "here, huh?\p"
	.string "Last time you came through, I\n"
	.string "took you down. So the LEAGUE gave\l"
	.string "me the big chair!\p"
	.string "Let's make this one count!$"

JadeChampion_Text_SidneyChallenge:
	.string "SIDNEY: Hey, CHAMPION {PLAYER}!\p"
	.string "I got bored guarding the first\n"
	.string "room. Time to shake things up!$"

JadeChampion_Text_SidneyDefeat:
	.string "Heh, you got me again!\n"
	.string "That was fun!$"

JadeChampion_Text_PhoebeChampIntro:
	.string "PHOEBE: Ahaha! The spirits told\n"
	.string "me you'd come back.\p"
	.string "After I beat you, the LEAGUE made\n"
	.string "me CHAMPION. My POKéMON and I are\l"
	.string "closer than ever!\p"
	.string "Come on, let's battle!$"

JadeChampion_Text_PhoebeChallenge:
	.string "PHOEBE: CHAMPION {PLAYER}!\p"
	.string "The spirits whispered that today\n"
	.string "is my day. Let's find out!$"

JadeChampion_Text_PhoebeDefeat:
	.string "Oh, darn!\n"
	.string "The spirits were wrong this time!$"

JadeChampion_Text_GlaciaChampIntro:
	.string "GLACIA: So you've returned.\p"
	.string "Since our last battle, I've held\n"
	.string "the CHAMPION's title.\p"
	.string "Let us see if your passion can\n"
	.string "melt my ice this time.$"

JadeChampion_Text_GlaciaChallenge:
	.string "GLACIA: CHAMPION {PLAYER}.\p"
	.string "I have come to test whether your\n"
	.string "fire still burns hot enough.$"

JadeChampion_Text_GlaciaDefeat:
	.string "Your passion melted my ice\n"
	.string "once more. Splendid.$"

JadeChampion_Text_DrakeChampIntro:
	.string "DRAKE: The LEAGUE made me\n"
	.string "CHAMPION after I bested you.\p"
	.string "Have you learned what a TRAINER\n"
	.string "truly needs?\p"
	.string "Show me with your POKéMON!$"

JadeChampion_Text_DrakeChallenge:
	.string "DRAKE: CHAMPION {PLAYER}!\p"
	.string "An old sailor still has a storm\n"
	.string "or two left in him. Ready?$"

JadeChampion_Text_DrakeDefeat:
	.string "Superb!\n"
	.string "You've earned that title!$"

@ Drake of the Orange Islands (G20-b, user 2026-12-22): a match-call champion; his lines hint at where he
@ came from and that he travels the world looking for strong trainers.
JadeChampion_Text_DrakeOrangeChampIntro:
	.string "DRAKE: Not the DRAKE you were\n"
	.string "expecting, I'd bet.\p"
	.string "Back home, I held the top seat of\n"
	.string "a LEAGUE on islands far south,\l"
	.string "where the oranges grow.\p"
	.string "None of my challengers could win,\n"
	.string "so I set out across the world to\l"
	.string "find a TRAINER who could.\p"
	.string "This seat is just one more port\n"
	.string "on that voyage. Show me you're\l"
	.string "the one I've been looking for!$"

JadeChampion_Text_DrakeOrangeChallenge:
	.string "DRAKE: So you're HOENN's CHAMPION.\p"
	.string "Different DRAKE, before you ask.\n"
	.string "I've sailed a long way from my\l"
	.string "islands to get here.\p"
	.string "In every region I visit, I ask who\n"
	.string "the strongest TRAINER is.\p"
	.string "Here, the answer was you.\n"
	.string "Let's find out if it's true!$"

JadeChampion_Text_DrakeOrangeDefeat:
	.string "Ha! That's the battle I crossed\n"
	.string "the world for. Thank you!$"

@ ------------------------------------------------------------------ texts: gym leaders in the Elite Four
JadeChampion_Text_RoxanneE4Intro:
	.string "ROXANNE: Welcome, challenger.\p"
	.string "The LEAGUE asked me to fill in\n"
	.string "for the ELITE FOUR.\p"
	.string "I've studied hard for this.\n"
	.string "Let us begin!$"

JadeChampion_Text_RoxanneE4Defeat:
	.string "I still have so much\n"
	.string "to learn…$"

JadeChampion_Text_RoxanneE4Post:
	.string "ROXANNE: Go on ahead.\n"
	.string "The next room awaits you.$"

JadeChampion_Text_BrawlyE4Intro:
	.string "BRAWLY: Whoa, it's you!\p"
	.string "I'm riding the ELITE FOUR wave\n"
	.string "for a while. Hope you can keep\l"
	.string "your balance!$"

JadeChampion_Text_BrawlyE4Defeat:
	.string "Wiped out again!\n"
	.string "You're one big wave!$"

JadeChampion_Text_BrawlyE4Post:
	.string "BRAWLY: Keep riding that wave\n"
	.string "all the way to the top!$"

JadeChampion_Text_WattsonE4Intro:
	.string "WATTSON: Wahahahah!\p"
	.string "This old man's been called up to\n"
	.string "the ELITE FOUR! Shocking, eh?\p"
	.string "Let's see some sparks fly!$"

JadeChampion_Text_WattsonE4Defeat:
	.string "Wahahahah!\n"
	.string "Fine, I lost!$"

JadeChampion_Text_WattsonE4Post:
	.string "WATTSON: Go on, go on!\n"
	.string "Electrify the next room too!$"

JadeChampion_Text_FlanneryE4Intro:
	.string "FLANNERY: Hey! Bet you didn't\n"
	.string "expect me here!\p"
	.string "The LEAGUE wanted someone fiery\n"
	.string "in the ELITE FOUR. I'm all in!$"

JadeChampion_Text_FlanneryE4Defeat:
	.string "Burned out…\n"
	.string "You're way too hot!$"

JadeChampion_Text_FlanneryE4Post:
	.string "FLANNERY: Keep that fire burning\n"
	.string "in the next room!$"

JadeChampion_Text_NormanE4Intro:
	.string "NORMAN: {PLAYER}.\p"
	.string "The LEAGUE asked me to guard this\n"
	.string "room. I won't go easy on you just\l"
	.string "because you're my child.\p"
	.string "Show me how much you've grown!$"

JadeChampion_Text_NormanE4Defeat:
	.string "You've surpassed me again.\n"
	.string "I'm proud of you.$"

JadeChampion_Text_NormanE4Post:
	.string "NORMAN: Go on.\n"
	.string "Your mother will be proud.$"

JadeChampion_Text_WinonaE4Intro:
	.string "WINONA: Welcome.\p"
	.string "I've taken a seat among the ELITE\n"
	.string "FOUR for now.\p"
	.string "My bird POKéMON and I will soar\n"
	.string "higher than ever!$"

JadeChampion_Text_WinonaE4Defeat:
	.string "Never before have I seen a\n"
	.string "TRAINER fly so high.$"

JadeChampion_Text_WinonaE4Post:
	.string "WINONA: The sky ahead is yours.\n"
	.string "Go on.$"

JadeChampion_Text_TateLizaE4Intro:
	.string "TATE: Hehehe!\n"
	.string "Were you surprised?\p"
	.string "LIZA: Fufufu!\n"
	.string "We're the ELITE FOUR now!\p"
	.string "TATE: Can you beat our perfect\n"
	.string "combination?$"

JadeChampion_Text_TateLizaE4Defeat:
	.string "TATE: Our combination…\n"
	.string "LIZA: …lost again!$"

JadeChampion_Text_TateLizaE4Post:
	.string "TATE: Go on to the next room!\n"
	.string "LIZA: We'll be cheering!$"

JadeChampion_Text_JuanE4Intro:
	.string "JUAN: Ah, welcome.\p"
	.string "With the LEAGUE's blessing, I join\n"
	.string "the ELITE FOUR for a time.\p"
	.string "Let us dance, you and I!$"

JadeChampion_Text_JuanE4Defeat:
	.string "Ahahaha, excellent!\n"
	.string "You are the winner.$"

JadeChampion_Text_JuanE4Post:
	.string "JUAN: Go forth, with elegance.$"

@ Project Jade (G25-j, flow 85): The Weather Tail (QUEST_WEATHER_TAIL), Treecko Village's story; the draft with its later
@ changes is jade/docs/design/TREECKO_VILLAGE.md. VAR_JADE_WEATHER_TAIL holds the stage (JADE_TAIL_*).
@ Village: the elder (19,6) and the Castform (17,6) on the highest deck, the grandchild at (14,12) on the square; a scene
@ starts at the way up to the square (row 20, VAR_TEMP_1 = 1) and shows it from (16,11). FLAG_TEMP_11 elder, 12 grandchild,
@ 13 Castform. Jungle north: 11 the Shroomish and the Lotad, 12 and 13 the Castform west and at the pool, 14 the grandchild. The jungle's scenes start from JadeWeatherTail_OnStep (src/jade_weather_tail.c), which also makes the
@ weather by place; VAR_0x8004/8005 is then the tile the player walks to.

@ ---------------------------------------------------------------- map setups (ON_TRANSITION)

JadeTail_EventScript_VillageSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setvar VAR_TEMP_1, 0
	goto_if_ge VAR_JADE_WEATHER_TAIL, JADE_TAIL_FIRST_DROP, JadeTail_EventScript_VillageAfter
	goto_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_CALMED, JadeTail_EventScript_VillageFinale
	goto_if_ne VAR_JADE_WEATHER_TAIL, JADE_TAIL_NONE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_12
	goto_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, JadeTail_EventScript_VillageCalm
	setvar VAR_TEMP_1, 1
	setweather WEATHER_SUNNY
	return

JadeTail_EventScript_VillageCalm::
	clearflag FLAG_TEMP_11
	return

JadeTail_EventScript_VillageFinale::
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	setobjectxyperm LOCALID_TREECKO_VILLAGE_CASTFORM, 13, 11
	setvar VAR_TEMP_1, 1
	setweather WEATHER_SUNNY
	return

JadeTail_EventScript_VillageAfter::
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_13
	goto_if_ge VAR_JADE_WEATHER_TAIL, JADE_TAIL_JOINED, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_12
	setobjectxyperm LOCALID_TREECKO_VILLAGE_GRANDCHILD, 17, 7
	return

JadeTail_EventScript_HouseSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setvar VAR_TEMP_1, 0
	goto_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_NONE, Common_EventScript_NopReturn
	goto_if_ge VAR_JADE_WEATHER_TAIL, JADE_TAIL_CALMED, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	goto_if_ne VAR_JADE_WEATHER_TAIL, JADE_TAIL_WRONG, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_12
	setvar VAR_TEMP_1, 1
	return

JadeTail_EventScript_NorthSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	goto_if_lt VAR_JADE_WEATHER_TAIL, JADE_TAIL_SEARCH, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	goto_if_gt VAR_JADE_WEATHER_TAIL, JADE_TAIL_LAKE, Common_EventScript_NopReturn
	setweather WEATHER_SUNNY
	call_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_SEARCH, JadeTail_EventScript_NorthBoth
	call_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_POOL_DONE, JadeTail_EventScript_NorthWest
	call_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_WEST_DONE, JadeTail_EventScript_NorthPool
	call_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_BOTH_DONE, JadeTail_EventScript_NorthFog
	return

JadeTail_EventScript_NorthBoth::
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	return

JadeTail_EventScript_NorthWest::
	clearflag FLAG_TEMP_12
	return

JadeTail_EventScript_NorthPool::
	clearflag FLAG_TEMP_13
	return

JadeTail_EventScript_NorthFog::
	clearflag FLAG_TEMP_14
	return

JadeTail_EventScript_SouthSetup::
	setflag FLAG_TEMP_11
	goto_if_ne VAR_JADE_WEATHER_TAIL, JADE_TAIL_LAKE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	setweather WEATHER_SUNNY
	return

@ ---------------------------------------------------------------- scenes 1 and 5: the square

JadeTail_EventScript_Square::
	lockall
	hidefollower
	setvar VAR_TEMP_1, 0
	setvar VAR_0x8004, 16
	setvar VAR_0x8005, 11
	special JadeRogueReports_BuildPlayerPath
	applymovement OBJ_EVENT_ID_PLAYER, gJadeRogueApproach
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	delay 30
	call JadeTail_EventScript_ElderComesOut
	goto_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_CALMED, JadeTail_EventScript_FirstDrop
	goto JadeTail_EventScript_WrongForecast

JadeTail_EventScript_ElderComesOut::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, JadeTail_Movement_CameraUp
	waitmovement 0
	special RemoveCameraObject
	playse SE_DOOR
	setobjectxyperm LOCALID_TREECKO_VILLAGE_ELDER, 18, 5
	clearflag FLAG_TEMP_11
	addobject LOCALID_TREECKO_VILLAGE_ELDER
	applymovement LOCALID_TREECKO_VILLAGE_ELDER, JadeTail_Movement_ElderOut
	waitmovement 0
	copyobjectxytoperm LOCALID_TREECKO_VILLAGE_ELDER
	call JadeTail_EventScript_VillagersFaceUp
	delay 20
	return

@ The deck is out of sight from the square, so the view goes up to it, and back down to the player.
JadeTail_EventScript_ViewDown::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, JadeTail_Movement_CameraDown
	waitmovement 0
	special RemoveCameraObject
	return

JadeTail_EventScript_VillagersFaceUp::
	applymovement LOCALID_TREECKO_VILLAGE_1, Common_Movement_FaceUp
	applymovement LOCALID_TREECKO_VILLAGE_2, Common_Movement_FaceUp
	applymovement LOCALID_TREECKO_VILLAGE_3, Common_Movement_FaceUp
	applymovement LOCALID_TREECKO_VILLAGE_4, Common_Movement_FaceUp
	applymovement LOCALID_TREECKO_VILLAGE_5, Common_Movement_FaceUp
	applymovement LOCALID_TREECKO_VILLAGE_6, Common_Movement_FaceUp
	waitmovement 0
	return

JadeTail_EventScript_WrongForecast::
	msgbox JadeTail_Text_ElderStepsOutside, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_TREECKO, CRY_MODE_NORMAL
	applymovement LOCALID_TREECKO_VILLAGE_1, JadeTail_Movement_Startled
	applymovement LOCALID_TREECKO_VILLAGE_2, JadeTail_Movement_Startled
	applymovement LOCALID_TREECKO_VILLAGE_3, JadeTail_Movement_Startled
	applymovement LOCALID_TREECKO_VILLAGE_4, JadeTail_Movement_Startled
	applymovement LOCALID_TREECKO_VILLAGE_5, JadeTail_Movement_Startled
	applymovement LOCALID_TREECKO_VILLAGE_6, JadeTail_Movement_Startled
	waitmovement 0
	waitmoncry
	msgbox JadeTail_Text_RunForCover, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TREECKO_VILLAGE_1, JadeTail_Movement_Run1
	applymovement LOCALID_TREECKO_VILLAGE_2, JadeTail_Movement_Run2
	applymovement LOCALID_TREECKO_VILLAGE_3, JadeTail_Movement_Run3
	applymovement LOCALID_TREECKO_VILLAGE_4, JadeTail_Movement_Run4
	applymovement LOCALID_TREECKO_VILLAGE_5, JadeTail_Movement_Run5
	applymovement LOCALID_TREECKO_VILLAGE_6, JadeTail_Movement_Run6
	waitmovement LOCALID_TREECKO_VILLAGE_2
	waitmovement LOCALID_TREECKO_VILLAGE_5
	delay 120
	applymovement OBJ_EVENT_ID_PLAYER, JadeTail_Movement_LookAround
	waitmovement 0
	delay 60
	applymovement LOCALID_TREECKO_VILLAGE_1, JadeTail_Movement_Back1
	applymovement LOCALID_TREECKO_VILLAGE_2, JadeTail_Movement_Back2
	applymovement LOCALID_TREECKO_VILLAGE_3, JadeTail_Movement_Back3
	applymovement LOCALID_TREECKO_VILLAGE_4, JadeTail_Movement_Back4
	applymovement LOCALID_TREECKO_VILLAGE_5, JadeTail_Movement_Back5
	applymovement LOCALID_TREECKO_VILLAGE_6, JadeTail_Movement_Back6
	waitmovement LOCALID_TREECKO_VILLAGE_2
	waitmovement LOCALID_TREECKO_VILLAGE_5
	msgbox JadeTail_Text_SunIsShining, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_THUNDER2
	fadescreenswapbuffers FADE_TO_WHITE
	setweather WEATHER_RAIN_THUNDERSTORM
	doweather
	fadescreenswapbuffers FADE_FROM_WHITE
	delay 100
	msgbox JadeTail_Text_ThenItPours, MSGBOX_DEFAULT
	closemessage
	@ One by one they turn their backs on him.
	applymovement LOCALID_TREECKO_VILLAGE_1, Common_Movement_FaceLeft
	waitmovement 0
	delay 12
	applymovement LOCALID_TREECKO_VILLAGE_5, Common_Movement_FaceDown
	waitmovement 0
	delay 12
	applymovement LOCALID_TREECKO_VILLAGE_3, Common_Movement_FaceRight
	applymovement LOCALID_TREECKO_VILLAGE_4, Common_Movement_FaceDown
	waitmovement 0
	delay 12
	applymovement LOCALID_TREECKO_VILLAGE_2, Common_Movement_FaceDown
	applymovement LOCALID_TREECKO_VILLAGE_6, Common_Movement_FaceRight
	waitmovement 0
	delay 40
	msgbox JadeTail_Text_LooksAtItsTail, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TREECKO_VILLAGE_ELDER, JadeTail_Movement_ElderIn
	waitmovement 0
	playse SE_DOOR
	removeobject LOCALID_TREECKO_VILLAGE_ELDER
	delay 20
	call JadeTail_EventScript_ViewDown
	@ The grandchild glares them down.
	applymovement LOCALID_TREECKO_VILLAGE_GRANDCHILD, JadeTail_Movement_ChildToMiddle
	waitmovement 0
	msgbox JadeTail_Text_Glares, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TREECKO_VILLAGE_1, JadeTail_Movement_BackOffLeft
	applymovement LOCALID_TREECKO_VILLAGE_4, JadeTail_Movement_BackOffLeft
	applymovement LOCALID_TREECKO_VILLAGE_2, JadeTail_Movement_BackOffRight
	applymovement LOCALID_TREECKO_VILLAGE_3, JadeTail_Movement_BackOffRight
	applymovement LOCALID_TREECKO_VILLAGE_5, JadeTail_Movement_BackOffRight
	applymovement LOCALID_TREECKO_VILLAGE_6, JadeTail_Movement_BackOffRight
	waitmovement 0
	delay 30
	applymovement LOCALID_TREECKO_VILLAGE_GRANDCHILD, JadeTail_Movement_ChildToPlayer
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	delay 30
	playmoncry SPECIES_TREECKO, CRY_MODE_NORMAL
	msgbox JadeTail_Text_PullsYou, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_TREECKO_VILLAGE_GRANDCHILD, JadeTail_Movement_ChildToHouse
	waitmovement 0
	playse SE_DOOR
	removeobject LOCALID_TREECKO_VILLAGE_GRANDCHILD
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_WRONG
	quest_start QUEST_WEATHER_TAIL
	releaseall
	end

JadeTail_EventScript_FirstDrop::
	applymovement LOCALID_TREECKO_VILLAGE_ELDER, JadeTail_Movement_Hesitate
	waitmovement 0
	msgbox JadeTail_Text_LiftsItsTail, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_TREECKO_VILLAGE_1, Common_Movement_FaceLeft
	applymovement LOCALID_TREECKO_VILLAGE_3, Common_Movement_FaceRight
	applymovement LOCALID_TREECKO_VILLAGE_5, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeTail_Text_NobodyRuns, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TREECKO_VILLAGE_GRANDCHILD, JadeTail_Movement_ChildToElder
	waitmovement 0
	delay 20
	msgbox JadeTail_Text_SmallOneToo, MSGBOX_DEFAULT
	closemessage
	call JadeTail_EventScript_VillagersFaceUp
	delay 90
	msgbox JadeTail_Text_Silence, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_PUDDLE
	msgbox JadeTail_Text_Plip, MSGBOX_DEFAULT
	closemessage
	setweather WEATHER_RAIN
	doweather
	delay 150
	playmoncry SPECIES_TREECKO, CRY_MODE_NORMAL
	applymovement LOCALID_TREECKO_VILLAGE_1, JadeTail_Movement_Dance
	applymovement LOCALID_TREECKO_VILLAGE_2, JadeTail_Movement_DanceLater
	applymovement LOCALID_TREECKO_VILLAGE_3, JadeTail_Movement_Dance
	applymovement LOCALID_TREECKO_VILLAGE_4, JadeTail_Movement_DanceLater
	applymovement LOCALID_TREECKO_VILLAGE_5, JadeTail_Movement_Dance
	applymovement LOCALID_TREECKO_VILLAGE_6, JadeTail_Movement_DanceLater
	msgbox JadeTail_Text_DanceInTheRain, MSGBOX_DEFAULT
	closemessage
	waitmovement LOCALID_TREECKO_VILLAGE_6
	@ The Castform joins the two on the deck, and stays.
	setvar VAR_0x8004, LOCALID_TREECKO_VILLAGE_CASTFORM
	setvar VAR_0x8005, SPECIES_CASTFORM_RAINY
	special JadeWeatherTail_SetSpecies
	playmoncry SPECIES_CASTFORM, CRY_MODE_NORMAL
	applymovement LOCALID_TREECKO_VILLAGE_CASTFORM, JadeTail_Movement_CastformToElder
	waitmovement 0
	copyobjectxytoperm LOCALID_TREECKO_VILLAGE_CASTFORM
	msgbox JadeTail_Text_CastformStays, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_FIRST_DROP
	quest_complete QUEST_WEATHER_TAIL
	delay 30
	call JadeTail_EventScript_ViewDown
	@ Scene 6: the elder brings the grandchild down.
	applymovement LOCALID_TREECKO_VILLAGE_GRANDCHILD, JadeTail_Movement_ChildDown
	applymovement LOCALID_TREECKO_VILLAGE_ELDER, JadeTail_Movement_ElderDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox JadeTail_Text_GentlePush, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TREECKO_VILLAGE_GRANDCHILD, JadeTail_Movement_LooksBack
	waitmovement 0
	msgbox JadeTail_Text_AtYourSide, MSGBOX_DEFAULT
	applymovement LOCALID_TREECKO_VILLAGE_ELDER, JadeTail_Movement_ElderUp
	call JadeTail_EventScript_OfferTreecko
	waitmovement 0
	copyobjectxytoperm LOCALID_TREECKO_VILLAGE_ELDER
	goto_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_JOINED, JadeTail_EventScript_Release
	applymovement LOCALID_TREECKO_VILLAGE_GRANDCHILD, JadeTail_Movement_ChildWaits
	waitmovement 0
	copyobjectxytoperm LOCALID_TREECKO_VILLAGE_GRANDCHILD
JadeTail_EventScript_Release::
	releaseall
	end

@ Asks, and gives it. VAR_JADE_WEATHER_TAIL is JADE_TAIL_JOINED afterwards if it came along.
JadeTail_EventScript_OfferTreecko::
	msgbox JadeTail_Text_WantsToCome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTail_EventScript_Declined
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TREECKO
	givemon SPECIES_TREECKO, 30, ITEM_MIRACLE_SEED, nature=NATURE_TIMID, abilityNum=2, spAtkIv=31, speedIv=31, hpIv=31, move1=MOVE_SUNNY_DAY, move2=MOVE_SOLAR_BEAM, move3=MOVE_SYNTHESIS, move4=MOVE_GIGA_DRAIN
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, JadeTail_EventScript_ToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, JadeTail_EventScript_ToPC
	call JadeTail_EventScript_NoRoom
	return

JadeTail_EventScript_NoRoom::
	msgbox JadeTail_Text_NoRoom, MSGBOX_DEFAULT
	closemessage
	return

JadeTail_EventScript_Declined::
	msgbox JadeTail_Text_ItWillWait, MSGBOX_DEFAULT
	closemessage
	return

JadeTail_EventScript_ToParty::
	call JadeTail_EventScript_Joined
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTail_EventScript_JoinedEnd
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto JadeTail_EventScript_JoinedEnd

JadeTail_EventScript_ToPC::
	call JadeTail_EventScript_Joined
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTail_EventScript_SentToPC
	call Common_EventScript_NameReceivedBoxMon
JadeTail_EventScript_SentToPC::
	call Common_EventScript_TransferredToPC
JadeTail_EventScript_JoinedEnd::
	closemessage
	return

JadeTail_EventScript_Joined::
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_JOINED
	setflag FLAG_TEMP_12
	removeobject LOCALID_TREECKO_VILLAGE_GRANDCHILD
	playfanfare MUS_OBTAIN_ITEM
	message JadeTail_Text_TreeckoJoined
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES @ the nickname question names it
	return

@ ---------------------------------------------------------------- scene 2: the elder's house (ON_FRAME)

JadeTail_EventScript_ThreeSigns::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement OBJ_EVENT_ID_PLAYER, JadeTail_Movement_StepIn
	waitmovement 0
	msgbox JadeTail_Text_ThreeSigns, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TREECKO_ELDERS_HOUSE_ELDER, JadeTail_Movement_LooksSouth
	waitmovement 0
	msgbox JadeTail_Text_NothingWrong, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TREECKO_ELDERS_HOUSE_ELDER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_TREECKO_ELDERS_HOUSE_GRANDCHILD, JadeTail_Movement_Nod
	waitmovement 0
	msgbox JadeTail_Text_SmallOneGoes, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TREECKO_ELDERS_HOUSE_GRANDCHILD, JadeTail_Movement_ChildOut
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_TREECKO_ELDERS_HOUSE_GRANDCHILD
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_SEARCH
	quest_setstage QUEST_WEATHER_TAIL, 1
	releaseall
	end

JadeTail_EventScript_ElderInHouse::
	lock
	faceplayer
	playmoncry SPECIES_TREECKO, CRY_MODE_NORMAL
	msgbox JadeTail_Text_SignsAgain, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ ---------------------------------------------------------------- scene 3: reading the tail

JadeTail_EventScript_WalkUp::
	hidefollower
	special JadeRogueReports_BuildPlayerPath
	applymovement OBJ_EVENT_ID_PLAYER, gJadeRogueApproach
	waitmovement 0
	return

JadeTail_EventScript_WestClearing::
	lockall
	call JadeTail_EventScript_WalkUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox JadeTail_Text_SnowInTheJungle, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_JUNGLE_GRANDCHILD, 16, 7
	clearflag FLAG_TEMP_14
	addobject LOCALID_JUNGLE_GRANDCHILD
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_ChildToWest
	waitmovement 0
	delay 20
	msgbox JadeTail_Text_TailRises, MSGBOX_DEFAULT
JadeTail_EventScript_WestAsk::
	message JadeTail_Text_WhatIsComing
	waitmessage
	dynmultichoice 0, 0, TRUE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeTail_Text_Sun, JadeTail_Text_Rain, JadeTail_Text_Snow
	goto_if_eq VAR_RESULT, 0, JadeTail_EventScript_WestRight
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_ShakeHead
	waitmovement 0
	msgbox JadeTail_Text_StillUp, MSGBOX_DEFAULT
	goto JadeTail_EventScript_WestAsk

JadeTail_EventScript_WestRight::
	closemessage
	setweather WEATHER_SUNNY
	doweather
	setvar VAR_0x8004, LOCALID_JUNGLE_CASTFORM_WEST
	setvar VAR_0x8005, SPECIES_CASTFORM_SUNNY
	call JadeTail_EventScript_ChangeForm
	msgbox JadeTail_Text_SnowMelts, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	applymovement LOCALID_JUNGLE_SHROOMISH, JadeTail_Movement_Dance
	waitmovement 0
	waitmoncry
	applymovement LOCALID_JUNGLE_CASTFORM_WEST, JadeTail_Movement_CastformFleesWest
	waitmovement 0
	removeobject LOCALID_JUNGLE_CASTFORM_WEST
	msgbox JadeTail_Text_CastformFlees, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_ChildFollowsWest
	waitmovement 0
	removeobject LOCALID_JUNGLE_GRANDCHILD
	goto_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_POOL_DONE, JadeTail_EventScript_BothDone
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_WEST_DONE
	releaseall
	end

JadeTail_EventScript_BothDone::
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_BOTH_DONE
	quest_setstage QUEST_WEATHER_TAIL, 2
	setobjectxyperm LOCALID_JUNGLE_GRANDCHILD, 23, 41
	clearflag FLAG_TEMP_14
	releaseall
	end

@ VAR_0x8004 the Castform's local id, VAR_0x8005 its new form.
JadeTail_EventScript_ChangeForm::
	applymovement VAR_0x8004, JadeTail_Movement_Spin
	waitmovement 0
	playse SE_M_REFLECT
	special JadeWeatherTail_SetSpecies
	delay 40
	return

JadeTail_EventScript_Pool::
	lockall
	call JadeTail_EventScript_WalkUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	playmoncry SPECIES_LOTAD, CRY_MODE_WEAK
	msgbox JadeTail_Text_LotadDriedOut, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setobjectxyperm LOCALID_JUNGLE_GRANDCHILD, 20, 17
	clearflag FLAG_TEMP_14
	addobject LOCALID_JUNGLE_GRANDCHILD
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_ChildToPool
	waitmovement 0
	delay 20
	msgbox JadeTail_Text_TailCurls, MSGBOX_DEFAULT
JadeTail_EventScript_PoolAsk::
	message JadeTail_Text_WhatIsComing
	waitmessage
	dynmultichoice 0, 0, TRUE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeTail_Text_Sun, JadeTail_Text_Rain, JadeTail_Text_Snow
	goto_if_eq VAR_RESULT, 1, JadeTail_EventScript_PoolRight
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_ShakeHead
	waitmovement 0
	msgbox JadeTail_Text_StillCurled, MSGBOX_DEFAULT
	goto JadeTail_EventScript_PoolAsk

JadeTail_EventScript_PoolRight::
	closemessage
	setweather WEATHER_RAIN
	doweather
	setvar VAR_0x8004, LOCALID_JUNGLE_CASTFORM_POOL
	setvar VAR_0x8005, SPECIES_CASTFORM_RAINY
	call JadeTail_EventScript_ChangeForm
	delay 60
	msgbox JadeTail_Text_HeavyDrops, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_LOTAD, CRY_MODE_NORMAL
	applymovement LOCALID_JUNGLE_LOTAD, JadeTail_Movement_Dance
	waitmovement 0
	waitmoncry
	applymovement LOCALID_JUNGLE_CASTFORM_POOL, JadeTail_Movement_CastformFleesPool
	waitmovement 0
	removeobject LOCALID_JUNGLE_CASTFORM_POOL
	msgbox JadeTail_Text_CastformFlees, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_ChildFollowsPool
	waitmovement 0
	removeobject LOCALID_JUNGLE_GRANDCHILD
	goto_if_eq VAR_JADE_WEATHER_TAIL, JADE_TAIL_WEST_DONE, JadeTail_EventScript_BothDone
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_POOL_DONE
	releaseall
	end

JadeTail_EventScript_Fog::
	lockall
	copyvar VAR_TEMP_2, VAR_0x8004
	call JadeTail_EventScript_WalkUp
	call_if_eq VAR_TEMP_2, 22, JadeTail_EventScript_FogFaceRight
	call_if_ne VAR_TEMP_2, 22, JadeTail_EventScript_FogFaceLeft
	msgbox JadeTail_Text_TailGoesUpAndDown, MSGBOX_DEFAULT
JadeTail_EventScript_FogAsk::
	message JadeTail_Text_WhatIsComing
	waitmessage
	dynmultichoice 0, 0, TRUE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeTail_Text_Sun, JadeTail_Text_Rain, JadeTail_Text_Snow, JadeTail_Text_AllOfThem
	goto_if_eq VAR_RESULT, 3, JadeTail_EventScript_FogRight
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_ShakeHead
	waitmovement 0
	msgbox JadeTail_Text_StillRestless, MSGBOX_DEFAULT
	goto JadeTail_EventScript_FogAsk

JadeTail_EventScript_FogFaceRight::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_JUNGLE_GRANDCHILD, Common_Movement_FaceLeft
	waitmovement 0
	return

JadeTail_EventScript_FogFaceLeft::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_JUNGLE_GRANDCHILD, Common_Movement_FaceRight
	waitmovement 0
	return

JadeTail_EventScript_FogRight::
	msgbox JadeTail_Text_AllAtOnce, MSGBOX_DEFAULT
	closemessage
	playse SE_THUNDER2
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_LooksSouth
	waitmovement 0
	msgbox JadeTail_Text_LightningOverTheLake, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JUNGLE_GRANDCHILD, JadeTail_Movement_ChildToLake
	waitmovement 0
	removeobject LOCALID_JUNGLE_GRANDCHILD
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_LAKE
	quest_setstage QUEST_WEATHER_TAIL, 3
	releaseall
	end

@ ---------------------------------------------------------------- scene 4: the lake

JadeTail_EventScript_Lake::
	lockall
	copyvar VAR_TEMP_2, VAR_0x8004
	call JadeTail_EventScript_WalkUp
	call_if_eq VAR_TEMP_2, 33, JadeTail_EventScript_LakeFaceRight
	call_if_ne VAR_TEMP_2, 33, JadeTail_EventScript_LakeFaceLeft
	setvar VAR_0x8004, LOCALID_LAKE_CASTFORM
	setvar VAR_0x8005, SPECIES_CASTFORM_SNOWY
	setvar VAR_TEMP_3, WEATHER_SNOW
	call JadeTail_EventScript_LakeWeather
	setvar VAR_0x8005, SPECIES_CASTFORM_SUNNY
	setvar VAR_TEMP_3, WEATHER_DROUGHT
	call JadeTail_EventScript_LakeWeather
	setvar VAR_0x8005, SPECIES_CASTFORM_RAINY
	setvar VAR_TEMP_3, WEATHER_RAIN_THUNDERSTORM
	call JadeTail_EventScript_LakeWeather
	msgbox JadeTail_Text_InAPanic, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAKE_GRANDCHILD, JadeTail_Movement_StepCloser
	waitmovement 0
	delay 20
	playmoncry SPECIES_CASTFORM, CRY_MODE_ENCOUNTER
	playse SE_M_GUST
	call JadeRogueStory_EventScript_ShakeSmall
	applymovement LOCALID_LAKE_GRANDCHILD, JadeTail_Movement_BlownBack
	waitmovement 0
	waitmoncry
	msgbox JadeTail_Text_BlownBack, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_LAKE_GRANDCHILD, JadeTail_Movement_StepCloserSlowly
	waitmovement 0
	msgbox JadeTail_Text_SitsDown, MSGBOX_DEFAULT
	closemessage
	delay 60
	setweather WEATHER_SUNNY
	doweather
	msgbox JadeTail_Text_LooksAtTheTail, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAKE_CASTFORM, Common_Movement_FaceLeft
	waitmovement 0
	setvar VAR_TEMP_4, 0
	call JadeTail_EventScript_WaitForSky
	setvar VAR_0x8004, LOCALID_LAKE_CASTFORM
	setvar VAR_0x8005, SPECIES_CASTFORM_NORMAL
	special JadeWeatherTail_SetSpecies
	delay 40
	msgbox JadeTail_Text_SkyClears, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAKE_CASTFORM, JadeTail_Movement_Dance
	waitmovement 0
	msgbox JadeTail_Text_LittleTag, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAKE_GRANDCHILD, JadeTail_Movement_HomeFirst
	applymovement LOCALID_LAKE_CASTFORM, JadeTail_Movement_HomeSecond
	waitmovement 0
	delay 20
	msgbox JadeTail_Text_RunAhead, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_LAKE_GRANDCHILD
	removeobject LOCALID_LAKE_CASTFORM
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_JADE_WEATHER_TAIL, JADE_TAIL_CALMED
	quest_setstage QUEST_WEATHER_TAIL, 4
	releaseall
	end

@ Until the new weather is there, 8 seconds at most.
JadeTail_EventScript_WaitForSky::
	delay 8
	addvar VAR_TEMP_4, 1
	goto_if_ge VAR_TEMP_4, 60, Common_EventScript_NopReturn
	specialvar VAR_RESULT, IsWeatherChangeComplete
	goto_if_eq VAR_RESULT, FALSE, JadeTail_EventScript_WaitForSky
	return

JadeTail_EventScript_LakeFaceRight::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return

JadeTail_EventScript_LakeFaceLeft::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	return

@ The Castform's form VAR_0x8005 and the weather VAR_TEMP_3, in a flash.
JadeTail_EventScript_LakeWeather::
	playse SE_THUNDER2
	fadescreenswapbuffers FADE_TO_WHITE
	special JadeWeatherTail_SetSpecies
	setweather VAR_TEMP_3
	doweather
	fadescreenswapbuffers FADE_FROM_WHITE
	applymovement LOCALID_LAKE_CASTFORM, JadeTail_Movement_Spin
	waitmovement 0
	delay 50
	return

@ ---------------------------------------------------------------- talks

JadeTail_EventScript_Villager::
	lock
	faceplayer
	playmoncry SPECIES_TREECKO, CRY_MODE_NORMAL
	goto_if_ge VAR_JADE_WEATHER_TAIL, JADE_TAIL_FIRST_DROP, JadeTail_EventScript_VillagerFriendly
	goto_if_ne VAR_JADE_WEATHER_TAIL, JADE_TAIL_NONE, JadeTail_EventScript_VillagerGrumbles
	msgbox JadeTail_Text_VillagerShy, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JadeTail_EventScript_VillagerGrumbles::
	msgbox JadeTail_Text_VillagerGrumbles, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JadeTail_EventScript_VillagerFriendly::
	specialvar VAR_RESULT, JadeWeatherTail_LeadsTreecko
	goto_if_eq VAR_RESULT, TRUE, JadeTail_EventScript_VillagerGreets
	msgbox JadeTail_Text_VillagerFriendly, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JadeTail_EventScript_VillagerGreets::
	waitmoncry
	applymovement VAR_LAST_TALKED, ContestHall_Movement_Heart
	waitmovement 0
	msgbox JadeTail_Text_VillagerGreets, MSGBOX_DEFAULT
	release
	end

@ The grandchild: on the square while the village is calm, on the deck if the player said no.
JadeTail_EventScript_Grandchild::
	lock
	faceplayer
	playmoncry SPECIES_TREECKO, CRY_MODE_NORMAL
	waitmoncry
	goto_if_ge VAR_JADE_WEATHER_TAIL, JADE_TAIL_FIRST_DROP, JadeTail_EventScript_GrandchildWaits
	msgbox JadeTail_Text_GrandchildCalm, MSGBOX_DEFAULT
	release
	end

JadeTail_EventScript_GrandchildWaits::
	call JadeTail_EventScript_OfferTreecko
	release
	end

@ The elder on his deck: dozing before the trouble, forecasts after the story.
JadeTail_EventScript_Elder::
	lock
	goto_if_ge VAR_JADE_WEATHER_TAIL, JADE_TAIL_FIRST_DROP, JadeTail_EventScript_Forecast
	msgbox JadeTail_Text_ElderDozes, MSGBOX_DEFAULT
	release
	end

JadeTail_EventScript_Forecast::
	faceplayer
	playmoncry SPECIES_TREECKO, CRY_MODE_NORMAL
	waitmoncry
	specialvar VAR_RESULT, JadeForecast_Tell
	copyvar VAR_TEMP_2, VAR_RESULT
	msgbox JadeTail_Text_ScratchesAShape, MSGBOX_DEFAULT
	msgbox JadeTail_Text_Sign, MSGBOX_DEFAULT
	msgbox JadeTail_Text_Tomorrow, MSGBOX_DEFAULT
	goto_if_eq VAR_TEMP_2, FALSE, JadeTail_EventScript_Release1
	msgbox JadeTail_Text_LooksAtCastform, MSGBOX_DEFAULT
JadeTail_EventScript_Release1::
	release
	end

@ The Castform changes tomorrow's weather, once a forecast.
JadeTail_EventScript_Castform::
	lock
	faceplayer
	playmoncry SPECIES_CASTFORM, CRY_MODE_NORMAL
	waitmoncry
	specialvar VAR_RESULT, JadeForecast_GetState
	goto_if_eq VAR_RESULT, 0, JadeTail_EventScript_CastformContent
	goto_if_eq VAR_RESULT, 2, JadeTail_EventScript_CastformTired
	msgbox JadeTail_Text_AskCastform, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTail_EventScript_CastformNo
	message JadeTail_Text_WhichWeather
	waitmessage
	dynmultichoice 0, 0, FALSE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeTail_Text_ClearSky, JadeTail_Text_HarshSun, JadeTail_Text_Rain, JadeTail_Text_Snow
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, JadeTail_EventScript_CastformNo
	switch VAR_RESULT
	case 0, JadeTail_EventScript_PickClear
	case 1, JadeTail_EventScript_PickSun
	case 2, JadeTail_EventScript_PickRain
	case 3, JadeTail_EventScript_PickSnow
	goto JadeTail_EventScript_CastformNo

JadeTail_EventScript_PickClear::
	setvar VAR_0x8004, JADE_SKY_CLEAR
	setvar VAR_0x8005, SPECIES_CASTFORM_NORMAL
	goto JadeTail_EventScript_CastformChanges

JadeTail_EventScript_PickSun::
	setvar VAR_0x8004, JADE_SKY_SUN
	setvar VAR_0x8005, SPECIES_CASTFORM_SUNNY
	goto JadeTail_EventScript_CastformChanges

JadeTail_EventScript_PickRain::
	setvar VAR_0x8004, JADE_SKY_RAIN
	setvar VAR_0x8005, SPECIES_CASTFORM_RAINY
	goto JadeTail_EventScript_CastformChanges

JadeTail_EventScript_PickSnow::
	setvar VAR_0x8004, JADE_SKY_SNOW
	setvar VAR_0x8005, SPECIES_CASTFORM_SNOWY
JadeTail_EventScript_CastformChanges::
	closemessage
	specialvar VAR_RESULT, JadeForecast_Change
	goto_if_eq VAR_RESULT, FALSE, JadeTail_EventScript_CastformContent
	setvar VAR_0x8004, LOCALID_TREECKO_VILLAGE_CASTFORM
	call JadeTail_EventScript_ChangeForm
	msgbox JadeTail_Text_CastformChanged, MSGBOX_DEFAULT
	release
	end

JadeTail_EventScript_CastformNo::
	msgbox JadeTail_Text_CastformNods, MSGBOX_DEFAULT
	release
	end

JadeTail_EventScript_CastformContent::
	msgbox JadeTail_Text_CastformContent, MSGBOX_DEFAULT
	release
	end

JadeTail_EventScript_CastformTired::
	msgbox JadeTail_Text_CastformTired, MSGBOX_DEFAULT
	release
	end

JadeTail_EventScript_Shroomish::
	lock
	faceplayer
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	msgbox JadeTail_Text_Shroomish, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JadeTail_EventScript_Lotad::
	lock
	faceplayer
	playmoncry SPECIES_LOTAD, CRY_MODE_NORMAL
	msgbox JadeTail_Text_Lotad, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ From EventScript_Follower: the player's own weather tail (JadeWeatherTail_FollowerSign has buffered the texts).
JadeTail_EventScript_FollowerSign::
	waitmoncry
	faceplayer
	msgbox JadeTail_Text_Sign, MSGBOX_DEFAULT
	msgbox JadeTail_Text_ComingHere, MSGBOX_DEFAULT
	release
	end

@ From the Weather Institute's scientist (2F), after he has handed over a Castform.
JadeTail_EventScript_Scientist::
	goto_if_set FLAG_JADE_WEATHER_TAIL_TOLD, Common_EventScript_NopReturn
	goto_if_ge VAR_JADE_WEATHER_TAIL, JADE_TAIL_FIRST_DROP, JadeTail_EventScript_ScientistThanks
	msgbox JadeTail_Text_OneIsGone, MSGBOX_DEFAULT
	return

JadeTail_EventScript_ScientistThanks::
	msgbox JadeTail_Text_ScientistThanks, MSGBOX_DEFAULT
	setflag FLAG_JADE_WEATHER_TAIL_TOLD
	return

@ From the explorer in the gorge's house, once the player has found the cove.
JadeTail_EventScript_ExplorerSecret::
	msgbox JadeTail_Text_DidYouFindIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTail_EventScript_ExplorerNo
	msgbox JadeTail_Text_DontTellMe, MSGBOX_DEFAULT
	release
	end

JadeTail_EventScript_ExplorerNo::
	msgbox JadeTail_Text_LeafInYourHair, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- movements

JadeTail_Movement_CameraUp:
	walk_up
	walk_up
	step_end

JadeTail_Movement_CameraDown:
	walk_down
	walk_down
	step_end

JadeTail_Movement_Startled:
	emote_exclamation_mark
	step_end

JadeTail_Movement_ElderOut:
	walk_slow_down
	walk_slow_right
	face_down
	step_end

JadeTail_Movement_ElderIn:
	walk_slow_left
	walk_slow_up
	step_end

@ The villagers run out of sight (2 and 5 over the ladder and the bridge) and come back the same way.
JadeTail_Movement_Run1:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

JadeTail_Movement_Back1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	step_end

JadeTail_Movement_Run2:
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

JadeTail_Movement_Back2:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_down
	walk_down
	face_up
	step_end

JadeTail_Movement_Run3:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

JadeTail_Movement_Back3:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

JadeTail_Movement_Run4:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

JadeTail_Movement_Back4:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	step_end

JadeTail_Movement_Run5:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

JadeTail_Movement_Back5:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	face_up
	step_end

JadeTail_Movement_Run6:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

JadeTail_Movement_Back6:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

JadeTail_Movement_LookAround:
	face_left
	delay_16
	delay_16
	face_right
	delay_16
	delay_16
	face_up
	step_end

JadeTail_Movement_BackOffLeft:
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

JadeTail_Movement_BackOffRight:
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

@ From (14,12) to (17,12), below and right of the player.
JadeTail_Movement_ChildToMiddle:
	walk_right
	walk_right
	walk_right
	face_down
	delay_16
	face_left
	delay_16
	face_right
	delay_16
	step_end

JadeTail_Movement_ChildToPlayer:
	face_up
	walk_up
	face_left
	step_end

@ From (17,11) up the ladder to the door (18,5).
JadeTail_Movement_ChildToHouse:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

JadeTail_Movement_Hesitate:
	face_left
	delay_16
	delay_16
	face_right
	delay_16
	delay_16
	face_down
	delay_16
	step_end

@ From (14,12) up the ladder to (18,6), beside the elder.
JadeTail_Movement_ChildToElder:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	face_down
	step_end

@ From (13,11) up the ladder to (17,6).
JadeTail_Movement_CastformToElder:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	face_down
	step_end

@ From (18,6) to (17,11), beside the player.
JadeTail_Movement_ChildDown:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

@ From (19,6) to (18,11), behind the grandchild.
JadeTail_Movement_ElderDown:
	delay_16
	delay_16
	walk_down
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	face_left
	step_end

JadeTail_Movement_LooksBack:
	face_right
	delay_16
	delay_16
	delay_16
	face_left
	jump_in_place_left
	step_end

JadeTail_Movement_ElderUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_right
	face_down
	step_end

@ From (17,11) to (17,7) on the deck.
JadeTail_Movement_ChildWaits:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	face_down
	step_end

JadeTail_Movement_Dance:
	jump_in_place_down
	delay_4
	jump_in_place_down
	delay_4
	jump_in_place_left_right
	jump_in_place_down
	step_end

JadeTail_Movement_DanceLater:
	delay_16
	jump_in_place_down
	delay_4
	jump_in_place_right_left
	jump_in_place_down
	delay_4
	jump_in_place_down
	step_end

JadeTail_Movement_StepIn:
	walk_up
	face_right
	step_end

JadeTail_Movement_LooksSouth:
	face_down
	delay_16
	delay_16
	delay_16
	step_end

JadeTail_Movement_Nod:
	jump_in_place_left
	face_left
	step_end

@ From (6,3) to the door (4,5).
JadeTail_Movement_ChildOut:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	step_end

JadeTail_Movement_ShakeHead:
	face_left
	delay_4
	face_right
	delay_4
	face_left
	delay_4
	face_right
	delay_8
	step_end

@ From (16,7) to (13,13), right of the player at (12,13).
JadeTail_Movement_ChildToWest:
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	step_end

@ The Castform from (9,12) south out of sight (row 18 is its last tile).
JadeTail_Movement_CastformFleesWest:
	emote_exclamation_mark
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_right
	walk_faster_down
	walk_faster_right
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

@ After it, from (13,13) to (12,19).
JadeTail_Movement_ChildFollowsWest:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ From (20,17) to (29,16), below the Lotad and beside the player at (28,15).
JadeTail_Movement_ChildToPool:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

@ From (31,15) south.
JadeTail_Movement_CastformFleesPool:
	emote_exclamation_mark
	walk_faster_down
	walk_faster_down
	walk_faster_left
	walk_faster_down
	walk_faster_left
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

@ From (29,16) south.
JadeTail_Movement_ChildFollowsPool:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

JadeTail_Movement_Spin:
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_4
	step_end

@ From (23,41) down and west to the path out of the clearing (20,46).
JadeTail_Movement_ChildToLake:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	step_end

@ From (35,8) towards the Castform at (36,10), and beside it at last.
JadeTail_Movement_StepCloser:
	walk_down
	step_end

JadeTail_Movement_StepCloserSlowly:
	walk_slow_down
	walk_slow_down
	face_right
	step_end

JadeTail_Movement_BlownBack:
	lock_facing_direction
	jump_up
	unlock_facing_direction
	delay_16
	delay_16
	step_end

@ West along the shore, the grandchild from (35,10), the Castform from (36,10).
JadeTail_Movement_HomeFirst:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

JadeTail_Movement_HomeSecond:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ ---------------------------------------------------------------- texts
JadeTail_Text_ElderStepsOutside:
	.string "An old, old TREECKO steps outside.\n"
	.string "The whole village looks up at it.\p"
	.string "Its tail curls around its feet.$"

JadeTail_Text_RunForCover:
	.string "TREECKO: Trrk! Trrk!\p"
	.string "They all run for cover!$"

JadeTail_Text_SunIsShining:
	.string "The sun is shining.\n"
	.string "There isn't a cloud in sight.$"

JadeTail_Text_ThenItPours:
	.string "…And then it pours.\p"
	.string "TREECKO: Trrrk…$"

JadeTail_Text_LooksAtItsTail:
	.string "One by one, they turn away.\p"
	.string "The old TREECKO looks at its tail,\n"
	.string "then goes back inside.$"

JadeTail_Text_Glares:
	.string "A tiny TREECKO with a twig in its\n"
	.string "mouth glares at them all.\p"
	.string "One by one, they look away.$"

JadeTail_Text_PullsYou:
	.string "It takes hold of your sleeve\n"
	.string "and pulls you towards the ladder.$"

JadeTail_Text_ThreeSigns:
	.string "The old TREECKO holds out its tail.\n"
	.string "It can't keep it still.\p"
	.string "Straight up, as if for sun.\n"
	.string "Around its feet, as if for rain.\p"
	.string "Wrapped tight and shivering,\n"
	.string "as if for snow.\p"
	.string "Then all three, over and over.$"

JadeTail_Text_NothingWrong:
	.string "There's nothing wrong with the tail.\n"
	.string "It feels every weather at once.\p"
	.string "Something out in the jungle must be\n"
	.string "changing it, again and again.$"

JadeTail_Text_SmallOneGoes:
	.string "The small one will go with you.$"

JadeTail_Text_SignsAgain:
	.string "The old TREECKO shows you the signs.\p"
	.string "Tail straight up: sun.\n"
	.string "Tail around its feet: rain.\p"
	.string "Tail wrapped tight, shivering: snow.$"

JadeTail_Text_SnowInTheJungle:
	.string "It's snowing here, and only here.\p"
	.string "A SHROOMISH sits in it, half frozen.$"

JadeTail_Text_TailRises:
	.string "The small TREECKO closes its eyes.\n"
	.string "Slowly, its tail rises straight up.$"

JadeTail_Text_WhatIsComing:
	.string "What weather is coming?$"

JadeTail_Text_StillUp:
	.string "The small TREECKO shakes its head.\n"
	.string "Its tail points straight up.$"

JadeTail_Text_SnowMelts:
	.string "The clouds tear open!\n"
	.string "The snow melts in the warm light.$"

JadeTail_Text_CastformFlees:
	.string "The change scares the CASTFORM.\n"
	.string "It runs away!$"

JadeTail_Text_LotadDriedOut:
	.string "The LOTAD's leaf has dried out.\n"
	.string "It's too weak to move.$"

JadeTail_Text_TailCurls:
	.string "The small TREECKO sits beside it.\n"
	.string "Its tail curls around its feet.$"

JadeTail_Text_StillCurled:
	.string "The small TREECKO shakes its head.\n"
	.string "Its tail is curled around its feet.$"

JadeTail_Text_HeavyDrops:
	.string "Big, heavy drops begin to fall!\n"
	.string "The LOTAD lifts its leaf to them.$"

JadeTail_Text_TailGoesUpAndDown:
	.string "The small TREECKO's tail goes up…\n"
	.string "then curls… then it shivers…\p"
	.string "It looks frightened by its own tail.\n"
	.string "But it doesn't run.$"

JadeTail_Text_StillRestless:
	.string "The small TREECKO shakes its head.\n"
	.string "Its tail won't keep still.$"

JadeTail_Text_AllAtOnce:
	.string "All of them, just like the old one!\n"
	.string "The CASTFORM must be very close.$"

JadeTail_Text_LightningOverTheLake:
	.string "Lightning, over the forest lake!$"

JadeTail_Text_InAPanic:
	.string "The CASTFORM is in a panic.\n"
	.string "It can't stop the weather anymore!$"

JadeTail_Text_BlownBack:
	.string "A gust of wind throws the small\n"
	.string "TREECKO back!\p"
	.string "…It gets up again.$"

JadeTail_Text_SitsDown:
	.string "The small TREECKO sits down\n"
	.string "beside the CASTFORM.\p"
	.string "It doesn't glare. It doesn't move.\n"
	.string "It lifts its tail, straight up.$"

JadeTail_Text_LooksAtTheTail:
	.string "The CASTFORM looks at the tail…$"

JadeTail_Text_SkyClears:
	.string "…and the sky clears.$"

JadeTail_Text_LittleTag:
	.string "There's a little tag on its neck:\n"
	.string "“WEATHER INSTITUTE, ROUTE 119”\p"
	.string "It must have run away from there\n"
	.string "when TEAM AQUA broke in.$"

JadeTail_Text_RunAhead:
	.string "The two of them run ahead,\n"
	.string "back to the village!$"

JadeTail_Text_LiftsItsTail:
	.string "The old TREECKO lifts its tail…\n"
	.string "and curls it around its feet.$"

JadeTail_Text_NobodyRuns:
	.string "Nobody runs.\n"
	.string "A few of them turn away.$"

JadeTail_Text_SmallOneToo:
	.string "The small one curls its tail, too.\n"
	.string "Exactly the same way.$"

JadeTail_Text_Silence:
	.string "…$"

JadeTail_Text_Plip:
	.string "Plip.$"

JadeTail_Text_DanceInTheRain:
	.string "TREECKO: Trrk! Trrrrk!\p"
	.string "They dance in the rain, and cheer\n"
	.string "for the old one!$"

JadeTail_Text_CastformStays:
	.string "The CASTFORM snuggles up to the old\n"
	.string "TREECKO. It isn't trembling at all.\p"
	.string "It has found a home here.$"

JadeTail_Text_GentlePush:
	.string "The old TREECKO gives the small one\n"
	.string "a gentle push towards you.$"

JadeTail_Text_AtYourSide:
	.string "It looks back once. Then it plants\n"
	.string "itself at your side.$"

JadeTail_Text_WantsToCome:
	.string "The small TREECKO wants to come with\n"
	.string "you! Will you take it along?$"

JadeTail_Text_ItWillWait:
	.string "The small TREECKO will wait for you.$"

JadeTail_Text_NoRoom:
	.string "There's no room for it right now.\n"
	.string "The small TREECKO will wait for you.$"

JadeTail_Text_TreeckoJoined:
	.string "The small TREECKO came along!$"

JadeTail_Text_VillagerShy:
	.string "TREECKO: Trrk?\p"
	.string "It peeks at you and hides its face.$"

JadeTail_Text_VillagerGrumbles:
	.string "TREECKO: Trrrk…\p"
	.string "It keeps looking up at the sky.$"

JadeTail_Text_VillagerFriendly:
	.string "TREECKO: Trrk!\p"
	.string "It curls its tail around your leg.$"

JadeTail_Text_VillagerGreets:
	.string "The TREECKO sniffs at\n"
	.string "{STR_VAR_1}. They're friends!$"

JadeTail_Text_GrandchildCalm:
	.string "TREECKO: Trk!\p"
	.string "It's a tiny one, with a twig in its\n"
	.string "mouth. It isn't afraid of you.$"

JadeTail_Text_ElderDozes:
	.string "The old TREECKO is dozing.\n"
	.string "Its tail points straight up.$"

JadeTail_Text_ScratchesAShape:
	.string "The old TREECKO scratches a shape\n"
	.string "into the planks: {STR_VAR_1}!$"

JadeTail_Text_Sign:
	.string "{STR_VAR_2}$"

JadeTail_Text_Tomorrow:
	.string "Tomorrow there'll be {STR_VAR_3}\n"
	.string "in {STR_VAR_1}, all day long.$"

JadeTail_Text_LooksAtCastform:
	.string "If you'd like it to be different,\n"
	.string "maybe the CASTFORM can help.$"

JadeTail_Text_AskCastform:
	.string "{STR_VAR_1}: {STR_VAR_3}.\n"
	.string "Ask CASTFORM to change it?$"

JadeTail_Text_WhichWeather:
	.string "What should it be?$"

JadeTail_Text_CastformChanged:
	.string "The CASTFORM spins happily!\p"
	.string "Tomorrow there'll be {STR_VAR_3}\n"
	.string "in {STR_VAR_1}.$"

JadeTail_Text_CastformNods:
	.string "The CASTFORM nods. It stays the way\n"
	.string "the old TREECKO said.$"

JadeTail_Text_CastformContent:
	.string "The CASTFORM drifts beside the old\n"
	.string "TREECKO. It looks content.$"

JadeTail_Text_CastformTired:
	.string "The CASTFORM is tired. It changed\n"
	.string "tomorrow's weather once already.$"

JadeTail_Text_Shroomish:
	.string "The SHROOMISH is basking in the\n"
	.string "warm light.$"

JadeTail_Text_Lotad:
	.string "The LOTAD's leaf is fresh and green.\n"
	.string "There's still a drop of rain on it.$"

JadeTail_Text_ComingHere:
	.string "What's coming here: {STR_VAR_3}.$"

JadeTail_Text_OneIsGone:
	.string "One more thing. When TEAM AQUA broke\n"
	.string "in, our doors stood open for hours.\p"
	.string "We've counted our CASTFORM since.\n"
	.string "One of them is gone.\p"
	.string "It's a timid one. When it's scared,\n"
	.string "it changes the weather around it.\p"
	.string "If you ever see snow where no snow\n"
	.string "should be, please look for it!$"

JadeTail_Text_ScientistThanks:
	.string "You found our lost CASTFORM?\n"
	.string "It lives among friends now?\p"
	.string "Then it's where it should be.\n"
	.string "Thank you, {PLAYER}!$"

JadeTail_Text_DidYouFindIt:
	.string "You're back! Tell me, did you find\n"
	.string "the village of the TREECKO?$"

JadeTail_Text_DontTellMe:
	.string "…No, don't tell me where it is!\n"
	.string "Grandfather kept their secret.\p"
	.string "So will I. But one thing…\n"
	.string "Did you watch the old one's tail?$"

JadeTail_Text_LeafInYourHair:
	.string "No? There's a leaf in your hair,\n"
	.string "and you can't stop smiling.\p"
	.string "…I understand. My grandfather\n"
	.string "smiled just like that.$"

JadeTail_Text_Sun:
	.string "SUN$"

JadeTail_Text_Rain:
	.string "RAIN$"

JadeTail_Text_Snow:
	.string "SNOW$"

JadeTail_Text_AllOfThem:
	.string "ALL OF THEM$"

JadeTail_Text_ClearSky:
	.string "CLEAR SKY$"

JadeTail_Text_HarshSun:
	.string "HARSH SUN$"

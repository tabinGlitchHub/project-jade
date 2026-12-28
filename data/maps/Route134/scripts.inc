Route134_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route134_OnResume
	map_script MAP_SCRIPT_ON_LOAD, Route134_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, Route134_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route134_OnFrame
	.byte 0

@ Project Jade (G19-k §7b): the rock at 26,27 has a cave mouth that only a thunderstorm opens, once the lightning has shown it
@ (FLAG_JADE_STORM_CAVE_FOUND). Checks: src/jade_storm_cave.c.
Route134_OnLoad::
	specialvar VAR_RESULT, JadeStormCave_IsMouthOpen
	call_if_eq VAR_RESULT, TRUE, Route134_EventScript_OpenMouth
	end

Route134_EventScript_OpenMouth::
	setmetatile 26, 27, METATILE_General_CaveEntrance_Bottom, FALSE
	return

Route134_OnTransition::
	specialvar VAR_TEMP_9, JadeStormCave_IsLightningDue
	end

Route134_OnFrame::
	map_script_2 VAR_TEMP_9, TRUE, Route134_EventScript_LightningShowsTheWay
	.2byte 0

Route134_EventScript_LightningShowsTheWay::
	lockall
	setvar VAR_TEMP_9, FALSE
	delay 20
	playse SE_THUNDER
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 1
	special SpawnCameraObject
	setvar VAR_0x8004, 26
	setvar VAR_0x8005, 29
	call Route134_EventScript_MoveCamera
	delay 30
	playse SE_THUNDER
	fadescreenspeed FADE_TO_WHITE, 0
	call Route134_EventScript_OpenMouth
	special DrawWholeMapView
	fadescreenspeed FADE_FROM_WHITE, 2
	delay 30
	msgbox Route134_Text_LightningLitPassage, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JADE_STORM_CAVE_FOUND
	setvar VAR_0x8004, 0xFFFF @ back to the player
	call Route134_EventScript_MoveCamera
	special RemoveCameraObject
	releaseall
	end

@ One step at a time towards VAR_0x8004, VAR_0x8005 (or the player).
Route134_EventScript_MoveCamera::
	specialvar VAR_RESULT, JadeStormCave_CameraStep
	switch VAR_RESULT
	case DIR_NORTH, Route134_EventScript_CameraUp
	case DIR_SOUTH, Route134_EventScript_CameraDown
	case DIR_WEST, Route134_EventScript_CameraLeft
	case DIR_EAST, Route134_EventScript_CameraRight
	return

Route134_EventScript_CameraUp::
	applymovement OBJ_EVENT_ID_CAMERA, Route134_Movement_CameraUp
	waitmovement 0
	goto Route134_EventScript_MoveCamera

Route134_EventScript_CameraDown::
	applymovement OBJ_EVENT_ID_CAMERA, Route134_Movement_CameraDown
	waitmovement 0
	goto Route134_EventScript_MoveCamera

Route134_EventScript_CameraLeft::
	applymovement OBJ_EVENT_ID_CAMERA, Route134_Movement_CameraLeft
	waitmovement 0
	goto Route134_EventScript_MoveCamera

Route134_EventScript_CameraRight::
	applymovement OBJ_EVENT_ID_CAMERA, Route134_Movement_CameraRight
	waitmovement 0
	goto Route134_EventScript_MoveCamera

Route134_Movement_CameraUp:
	walk_faster_up
	step_end

Route134_Movement_CameraDown:
	walk_faster_down
	step_end

Route134_Movement_CameraLeft:
	walk_faster_left
	step_end

Route134_Movement_CameraRight:
	walk_faster_right
	step_end

Route134_EventScript_SealedRock::
	msgbox Route134_Text_SealedRock, MSGBOX_SIGN
	end

Route134_Text_SealedRock:
	.string "A crack runs through the rock.\n"
	.string "It's sealed tight.$"

Route134_Text_LightningLitPassage:
	.string "The lightning lit up a passage\n"
	.string "in the rock!$"

Route134_OnResume:
	setdivewarp MAP_UNDERWATER_ROUTE134, 8, 6
	end

Route134_EventScript_Jack::
	trainerbattle_single TRAINER_JACK, Route134_Text_JackIntro, Route134_Text_JackDefeat
	msgbox Route134_Text_JackPostBattle, MSGBOX_AUTOCLOSE
	end

Route134_EventScript_Laurel::
	trainerbattle_single TRAINER_LAUREL, Route134_Text_LaurelIntro, Route134_Text_LaurelDefeat
	msgbox Route134_Text_LaurelPostBattle, MSGBOX_AUTOCLOSE
	end

Route134_EventScript_Alex::
	trainerbattle_single TRAINER_ALEX, Route134_Text_AlexIntro, Route134_Text_AlexDefeat
	msgbox Route134_Text_AlexPostBattle, MSGBOX_AUTOCLOSE
	end

Route134_EventScript_Aaron::
	trainerbattle_single TRAINER_AARON, Route134_Text_AaronIntro, Route134_Text_AaronDefeat
	msgbox Route134_Text_AaronPostBattle, MSGBOX_AUTOCLOSE
	end

Route134_EventScript_Hitoshi::
	trainerbattle_single TRAINER_HITOSHI, Route134_Text_HitoshiIntro, Route134_Text_HitoshiDefeat
	msgbox Route134_Text_HitoshiPostBattle, MSGBOX_AUTOCLOSE
	end

Route134_EventScript_Hudson::
	trainerbattle_single TRAINER_HUDSON, Route134_Text_HudsonIntro, Route134_Text_HudsonDefeat
	msgbox Route134_Text_HudsonPostBattle, MSGBOX_AUTOCLOSE
	end

Route134_EventScript_Reyna::
	trainerbattle_single TRAINER_REYNA, Route134_Text_ReynaIntro, Route134_Text_ReynaDefeat
	msgbox Route134_Text_ReynaPostBattle, MSGBOX_AUTOCLOSE
	end

Route134_EventScript_Marley::
	trainerbattle_single TRAINER_MARLEY, Route134_Text_MarleyIntro, Route134_Text_MarleyDefeat
	msgbox Route134_Text_MarleyPostBattle, MSGBOX_AUTOCLOSE
	end

Route134_EventScript_Kelvin::
	trainerbattle_single TRAINER_KELVIN, Route134_Text_KelvinIntro, Route134_Text_KelvinDefeat
	msgbox Route134_Text_KelvinPostBattle, MSGBOX_AUTOCLOSE
	end


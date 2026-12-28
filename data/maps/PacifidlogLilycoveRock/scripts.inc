@ Project Jade: made in the map editor (jade.py mapedit), after MossdeepCity.
@ G25-l: plain rock until Regirock, Regice and Registeel have all been caught. The next time the player comes here the rock gives way
@ and the cave (AtlasLair) is open for good.

PacifidlogLilycoveRock_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PacifidlogLilycoveRock_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, PacifidlogLilycoveRock_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PacifidlogLilycoveRock_OnFrame
	.byte 0

PacifidlogLilycoveRock_OnLoad:
	call_if_set FLAG_JADE_ATLAS_CAVE_OPEN, PacifidlogLilycoveRock_EventScript_SetEntrance
	end

PacifidlogLilycoveRock_EventScript_SetEntrance::
	setmetatile 28, 24, METATILE_General_RockWall_CaveEntranceTop, TRUE
	setmetatile 28, 25, METATILE_General_CaveEntrance_Bottom, FALSE
	return

PacifidlogLilycoveRock_OnTransition:
	call_if_unset FLAG_JADE_ATLAS_CAVE_OPEN, PacifidlogLilycoveRock_EventScript_CheckRegis
	end

PacifidlogLilycoveRock_EventScript_CheckRegis::
	specialvar VAR_TEMP_1, JadeAtlasLair_HasCaughtRegis
	return

PacifidlogLilycoveRock_OnFrame:
	map_script_2 VAR_TEMP_1, TRUE, PacifidlogLilycoveRock_EventScript_RockGivesWay
	.2byte 0

PacifidlogLilycoveRock_EventScript_RockGivesWay::
	lockall
	setvar VAR_TEMP_1, 0
	delay 30
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 3  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	call PacifidlogLilycoveRock_EventScript_SetEntrance
	special DrawWholeMapView
	playse SE_M_ROCK_THROW
	setflag FLAG_JADE_ATLAS_CAVE_OPEN
	delay 30
	msgbox PacifidlogLilycoveRock_Text_CaveEntranceAppeared, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

PacifidlogLilycoveRock_Text_CaveEntranceAppeared:
	.string "The rock face crumbled away…\p"
	.string "A cave entrance appeared!$"

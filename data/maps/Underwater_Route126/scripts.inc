@ Project Jade (G19-s, QUEST_DRAFTS 7d): The Guardian of the Seas (src/jade_lugia.c). Once the three soaring birds are done, the first
@ dive here shows a huge dark shape gliding off to the dead-end trench in the seaweed north of Sootopolis (37-43, 12-20); Lugia then
@ rests at its end (41,18) and turns to the player when they swim into the trench (37-39,16). FLAG_JADE_DEFEATED_LUGIA: caught, or
@ defeated and not back yet (500 steps, never in a Nuzlocke run: src/jade_theta.c); FLAG_TEMP_11 only hides the object.
@ VAR_TEMP_1: JADE_LUGIA_* (0 asleep, 1 the shadow is due, 2 in the trench, 3 gone).

Underwater_Route126_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Underwater_Route126_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Underwater_Route126_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Underwater_Route126_OnFrame
	.byte 0

Underwater_Route126_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Underwater_Route126_EventScript_TryRemoveLugia
	end

Underwater_Route126_EventScript_TryRemoveLugia::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_UNDERWATER_126_LUGIA
	return

Underwater_Route126_OnTransition:
	specialvar VAR_TEMP_1, JadeLugia_GetState
	call_if_ne VAR_TEMP_1, 2, Underwater_Route126_EventScript_HideLugia
	end

Underwater_Route126_EventScript_HideLugia::
	setflag FLAG_TEMP_11
	return

Underwater_Route126_OnFrame:
	map_script_2 VAR_TEMP_1, 1, Underwater_Route126_EventScript_ShadowInTheDeep
	.2byte 0

@ A shadow in the deep: a tremble and a low rumble, the shape glides over the diver towards the trench.
Underwater_Route126_EventScript_ShadowInTheDeep::
	lockall
	delay 30
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ shakes
	setvar VAR_0x8007, 4  @ delay
	special ShakeCamera
	waitstate
	delay 20
	special JadeLugia_ShadowPass
	waitstate
	delay 20
	msgbox Underwater_Route126_Text_SomethingSwamPast, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JADE_LUGIA_SHADOW_SEEN
	clearflag FLAG_TEMP_11
	addobject LOCALID_UNDERWATER_126_LUGIA
	setvar VAR_TEMP_1, 2
	releaseall
	end

@ The guardian: swimming into the trench, Lugia turns to the player.
Underwater_Route126_EventScript_Guardian::
	lockall
	applymovement LOCALID_UNDERWATER_126_LUGIA, Common_Movement_FaceUp
	waitmovement 0
	delay 20
	goto Underwater_Route126_EventScript_LugiaBattle

Underwater_Route126_EventScript_Lugia::
	lock
	faceplayer
Underwater_Route126_EventScript_LugiaBattle::
	setvar VAR_LAST_TALKED, LOCALID_UNDERWATER_126_LUGIA
	waitse
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_LUGIA, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setvar VAR_TEMP_1, 3
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Underwater_Route126_EventScript_DefeatedLugia
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Underwater_Route126_EventScript_RanFromLugia
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Underwater_Route126_EventScript_RanFromLugia
	setflag FLAG_JADE_DEFEATED_LUGIA
	releaseall
	end

Underwater_Route126_EventScript_DefeatedLugia::
	setflag FLAG_JADE_DEFEATED_LUGIA
	setvar VAR_0x8004, SPECIES_LUGIA
	special JadeTheta_OnLegendDefeated
	goto Common_EventScript_RemoveStaticPokemon
	end

@ Ran or teleported: it swims off for now and is back in the trench the next time the map loads.
Underwater_Route126_EventScript_RanFromLugia::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_UNDERWATER_126_LUGIA
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Underwater_Route126_Text_LugiaSwamOff, MSGBOX_DEFAULT
	releaseall
	end

Underwater_Route126_Text_SomethingSwamPast:
	.string "Something enormous swam past…!$"

Underwater_Route126_Text_LugiaSwamOff:
	.string "Lugia vanished into the deep!$"

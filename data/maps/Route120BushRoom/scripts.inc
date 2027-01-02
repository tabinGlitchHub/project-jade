@ Project Jade (G3-p): behind a Secret Power bush, an empty room and a Kecleon (K4). Object 1 is the Kecleon, unseen until
@ the player is two steps in; object 2 is the item it throws, shown where it stood once it is beaten or caught.

Route120BushRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route120BushRoom_OnTransition
	.byte 0

Route120BushRoom_OnTransition:
	call_if_set FLAG_JADE_KECLEON_K4_DONE, JadeBush_EventScript_SetNoAmbush
	call_if_unset FLAG_JADE_KECLEON_K4_DONE, Route120BushRoom_EventScript_HideItem
	end

Route120BushRoom_EventScript_HideItem:
	setflag FLAG_JADE_KECLEON_K4_ITEM
	return

Route120BushRoom_EventScript_Ambush::
	setvar VAR_0x8004, 3
	call JadeBush_EventScript_KecleonAmbush
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Route120BushRoom_EventScript_Caught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Route120BushRoom_EventScript_Gone
	releaseall
	end

Route120BushRoom_EventScript_Caught:
	setvar VAR_0x8004, 3
	special JadeKecleon_TakeCaughtItem
Route120BushRoom_EventScript_Gone:
	setflag FLAG_JADE_KECLEON_K4_DONE
	clearflag FLAG_JADE_KECLEON_K4_ITEM
	goto JadeBush_EventScript_KecleonLeftItem

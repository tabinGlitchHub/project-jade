@ Project Jade, goal 10 (G10-a): the rogue Zorua side story, part 1 (jade/docs/ROADMAP.md goal 10).
@ VAR_JADE_ROGUE_ZORUA holds the stage (include/constants/jade_rogue.h). While the TM case is stolen the bag
@ has no TM pocket (src/jade_rogue.c). The cutscene Pokémon are map objects hidden by temp flags, which each
@ map's OnTransition sets here before objects spawn; addobject shows them anyway, removeobject hides them.

@ ---------------------------------------------------------------------------------------------------------
@ Beat 1, Route 102: walking in from Oldale (coord events at x 46, rows 8-13, stage NONE), a "Mew" runs in
@ from the left edge of the screen, circles the player and runs back. The TM case is gone.

JadeRogue_EventScript_Route102Setup::
	setflag FLAG_TEMP_1D
	return

JadeRogue_EventScript_Route102::
	lockall
	goto_if_ne VAR_SCOTT_PETALBURG_ENCOUNTER, 0, JadeRogue_EventScript_SkipPart1
	hidefollower
	getplayerxy VAR_0x8004, VAR_0x8005
	@ Rows 8 and 13 have trees where the Mew circles: the player steps to row 9 or 12 first.
	call_if_eq VAR_0x8005, 8, JadeRogue_EventScript_Route102StepDown
	call_if_eq VAR_0x8005, 13, JadeRogue_EventScript_Route102StepUp
	getplayerxy VAR_0x8004, VAR_0x8005
	setobjectxyperm LOCALID_ROUTE102_ROGUE_MEW, 39, VAR_0x8005
	addobject LOCALID_ROUTE102_ROGUE_MEW
	applymovement LOCALID_ROUTE102_ROGUE_MEW, JadeRogue_Movement_Route102MewRunIn
	waitmovement 0
	playse SE_BALL_BOUNCE_1
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE102_ROGUE_MEW, JadeRogue_Movement_MewCircle
	applymovement LOCALID_PLAYER, JadeRogue_Movement_PlayerWatchCircle
	waitmovement LOCALID_ROUTE102_ROGUE_MEW
	waitmovement LOCALID_PLAYER
	applymovement LOCALID_ROUTE102_ROGUE_MEW, JadeRogue_Movement_Route102MewRunOut
	waitmovement 0
	removeobject LOCALID_ROUTE102_ROGUE_MEW
	msgbox JadeRogue_Text_TmCaseGone, MSGBOX_DEFAULT
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STOLEN
	releaseall
	end

@ A save from before the story, already past Scott in Petalburg: part 1 is skipped (the TM case is never taken).
JadeRogue_EventScript_SkipPart1::
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_RETURNED
	releaseall
	end

JadeRogue_EventScript_Route102StepDown::
	applymovement LOCALID_PLAYER, JadeRogue_Movement_WalkDown
	waitmovement 0
	return

JadeRogue_EventScript_Route102StepUp::
	applymovement LOCALID_PLAYER, JadeRogue_Movement_WalkUp
	waitmovement 0
	return

@ ---------------------------------------------------------------------------------------------------------
@ Beat 2, Petalburg City: after Scott's first talk (PetalburgCity_EventScript_Scott, stage STOLEN), the Mew
@ shows up at the city's west edge and runs off west before the player can move.

JadeRogue_EventScript_PetalburgSetup::
	setflag FLAG_TEMP_1D
	return

JadeRogue_EventScript_Petalburg::
	getplayerxy VAR_0x8004, VAR_0x8005
	@ Rows 10 and 11 have trees at the west edge: the Mew uses row 12 then.
	setvar VAR_0x8006, 12
	call_if_ge VAR_0x8005, 12, JadeRogue_EventScript_PetalburgPlayerRow
	setobjectxyperm LOCALID_PETALBURG_ROGUE_MEW, 0, VAR_0x8006
	addobject LOCALID_PETALBURG_ROGUE_MEW
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	applymovement LOCALID_PETALBURG_ROGUE_MEW, JadeRogue_Movement_PetalburgMewPeek
	waitmovement 0
	applymovement LOCALID_PETALBURG_ROGUE_MEW, JadeRogue_Movement_PetalburgMewRunOff
	waitmovement 0
	removeobject LOCALID_PETALBURG_ROGUE_MEW
	msgbox JadeRogue_Text_ThatMewAgain, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_PETALBURG
	return

JadeRogue_EventScript_PetalburgPlayerRow::
	copyvar VAR_0x8006, VAR_0x8005
	return

@ ---------------------------------------------------------------------------------------------------------
@ Petalburg Woods. Beat 3: entering by the west door (coord events at 16,37 and 17,37, stage PETALBURG), a Mew
@ standing at 20,34 runs off east. Beat 4: the Mew at 38,35 (stages STOLEN to WOODS) is a Zorua; a chase
@ battle, then it flees and leaves the TM case.

JadeRogue_EventScript_WoodsSetup::
	setflag FLAG_TEMP_1D
	setflag FLAG_TEMP_1E
	setflag FLAG_TEMP_1F
	call_if_eq VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_PETALBURG, JadeRogue_EventScript_WoodsShowRunner
	goto_if_lt VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STOLEN, JadeRogue_EventScript_Return
	goto_if_gt VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_WOODS, JadeRogue_EventScript_Return
	clearflag FLAG_TEMP_1E
	return

JadeRogue_EventScript_WoodsShowRunner::
	clearflag FLAG_TEMP_1D
	return

JadeRogue_EventScript_Return::
	return

JadeRogue_EventScript_WoodsRunAway::
	lockall
	hidefollower
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WOODS_ROGUE_MEW_RUN, JadeRogue_Movement_WoodsMewRun
	waitmovement 0
	removeobject LOCALID_WOODS_ROGUE_MEW_RUN
	msgbox JadeRogue_Text_ItRanDeeper, MSGBOX_DEFAULT
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_WOODS
	releaseall
	end

JadeRogue_EventScript_WoodsMew::
	lock
	faceplayer
	msgbox JadeRogue_Text_Ellipsis, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 2
	removeobject LOCALID_WOODS_ROGUE_MEW
	addobject LOCALID_WOODS_ROGUE_ZORUA
	applymovement LOCALID_WOODS_ROGUE_ZORUA, Common_Movement_FacePlayer
	waitmovement 0
	fadescreenspeed FADE_FROM_WHITE, 2
	waitse
	playmoncry SPECIES_ZORUA, CRY_MODE_ENCOUNTER
	msgbox JadeRogue_Text_ItWasZorua, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setflag FLAG_JADE_CHASE_BATTLE
	setflag FLAG_JADE_NO_CATCHING @ WE_FLAG_NO_CATCHING (G12: its own flag now)
	setflag FLAG_JADE_NO_RUNNING
	setwildbattle SPECIES_ZORUA, 8
	createmon 1, 0, SPECIES_ZORUA, 8, nature=NATURE_NAUGHTY, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_SCRATCH, move2=MOVE_LEER, move3=MOVE_PURSUIT, move4=MOVE_THIEF
	dowildbattle
	clearflag FLAG_JADE_CHASE_BATTLE
	clearflag FLAG_JADE_NO_CATCHING
	clearflag FLAG_JADE_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, JadeRogue_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_DREW, JadeRogue_EventScript_Release
	@ It fled at its HP floor (or, if something got past the floor, fainted): either way it is gone.
	removeobject LOCALID_WOODS_ROGUE_ZORUA
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_RETURNED
	msgbox JadeRogue_Text_ItDroppedSomething, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message JadeRogue_Text_GotTmCaseBack
	waitmessage
	waitfanfare
	msgbox JadeRogue_Text_WhereDidItGo, MSGBOX_DEFAULT
	release
	end

JadeRogue_EventScript_Release::
	release
	end

@ ---------------------------------------------------------------------------------------------------------
@ Movements. Route 102: the player is at x 46; the left screen edge is x 39.

JadeRogue_Movement_Route102MewRunIn:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ From the tile left of the player, once around it.
JadeRogue_Movement_MewCircle:
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_up
	step_end

JadeRogue_Movement_PlayerWatchCircle:
	delay_8
	face_up
	delay_16
	face_right
	delay_16
	face_down
	delay_16
	face_left
	step_end

JadeRogue_Movement_Route102MewRunOut:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

JadeRogue_Movement_WalkDown:
	walk_down
	step_end

JadeRogue_Movement_WalkUp:
	walk_up
	step_end

JadeRogue_Movement_PetalburgMewPeek:
	face_right
	delay_16
	jump_in_place_right
	delay_16
	step_end

JadeRogue_Movement_PetalburgMewRunOff:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

JadeRogue_Movement_WoodsMewRun:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ ---------------------------------------------------------------------------------------------------------
@ Texts.

JadeRogue_Text_TmCaseGone:
	.string "Whoa! That POKéMON bumped right\n"
	.string "into you and dashed off!\p"
	.string "{PLAYER} checked the BAG…\p"
	.string "The TM CASE is gone!\n"
	.string "That MEW must have taken it!$"

JadeRogue_Text_ThatMewAgain:
	.string "That was the MEW that took\n"
	.string "the TM CASE!\p"
	.string "It ran off west…\n"
	.string "Toward PETALBURG WOODS?$"

JadeRogue_Text_ItRanDeeper:
	.string "It's that MEW!\n"
	.string "It ran deeper into the woods!$"

JadeRogue_Text_Ellipsis:
	.string "…$"

JadeRogue_Text_ItWasZorua:
	.string "The MEW was a ZORUA in disguise!$"

JadeRogue_Text_ItDroppedSomething:
	.string "The ZORUA dropped something\n"
	.string "as it fled…$"

JadeRogue_Text_GotTmCaseBack:
	.string "{PLAYER} got the TM CASE back!$"

JadeRogue_Text_WhereDidItGo:
	.string "That ZORUA got away…\n"
	.string "Will it turn up again?$"

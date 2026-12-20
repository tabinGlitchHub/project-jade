@ Project Jade, goal 5b: the Littleroot park (src/jade_park.c, jade/docs/design/NUZLOCKE.md §5).
@ A placeholder map, to be redesigned in Porymap (jade/docs/PARK_MAP.md). Its Pokémon are generated
@ overworld encounters: they appear on its tall grass, so the map needs no objects for them. The way in is
@ the house door on MAP_LITTLEROOT_PARK_ENTRANCE (west of Littleroot, user-painted 2026-12-14), which puts the
@ player on (14,6) beside the gate; walking right into the gate's open side (15,6) leads back out of that door.
@ The attendant stands beside it.

LittlerootPark_MapScripts::
	.byte 0

@ Run for every park Pokémon the player talks to or bumps into, instead of InteractWithOverworldWildEncounter
@ (wild_encounter_ow.c: GetGeneratedOWEScript). tryoverworldwildencounter starts the park battle.
LittlerootPark_EventScript_ParkMon::
	lock
	overworldwildencounterapproach
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	facetogether
	getoverworldwildencounterspecies VAR_0x8005
	playmoncry VAR_0x8005, CRY_MODE_DOUBLES
	waitmoncry
	tryoverworldwildencounter
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, LittlerootPark_EventScript_Picked
	release
	end

@ The run's one pick is used up (JadePark_EndBattle): the others leave, and no more appear.
LittlerootPark_EventScript_Picked:
	special JadePark_ClearSpawns
	msgbox LittlerootPark_Text_OthersLeave, MSGBOX_DEFAULT
	release
	end

LittlerootPark_Text_OthersLeave::
	.string "The other POKéMON went back\n"
	.string "into the tall grass.$"

@ Tells the player whether the park has Pokémon this run, or that this run already took one.
LittlerootPark_EventScript_Attendant::
	lock
	faceplayer
	goto_if_set FLAG_JADE_PARK_PICKED, LittlerootPark_EventScript_AttendantPicked
	specialvar VAR_RESULT, JadePark_IsOpen
	goto_if_eq VAR_RESULT, TRUE, LittlerootPark_EventScript_Open
	msgbox LittlerootPark_Text_Quiet, MSGBOX_DEFAULT
	release
	end

LittlerootPark_EventScript_Open:
	msgbox LittlerootPark_Text_Open, MSGBOX_DEFAULT
	release
	end

LittlerootPark_EventScript_AttendantPicked:
	msgbox LittlerootPark_Text_Picked, MSGBOX_DEFAULT
	release
	end

LittlerootPark_Text_Open:
	.string "Welcome to LITTLEROOT PARK!\p"
	.string "The POKéMON you caught on your\n"
	.string "last journey live in the park.\p"
	.string "You may take one of them with you.\n"
	.string "Look for them in the tall grass!$"

LittlerootPark_Text_Picked:
	.string "You already took a POKéMON from\n"
	.string "the park on this journey.\p"
	.string "The others are resting now.$"

LittlerootPark_Text_Quiet:
	.string "Welcome to LITTLEROOT PARK!\p"
	.string "It's quiet in the park right now.$"

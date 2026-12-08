@ Project Jade, goal 5b: the Littleroot park (src/jade_park.c, jade/docs/design/NUZLOCKE.md §5).
@ A placeholder map, to be redesigned in Porymap (jade/docs/PARK_MAP.md). Its Pokémon are generated
@ overworld encounters: they appear on its tall grass, so the map needs no objects for them. Its one
@ warp is the gatehouse door (LittlerootTown_ParkGate).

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

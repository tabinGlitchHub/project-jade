@ Project Jade, goal 5b: the Littleroot park (src/jade_park.c, jade/docs/design/NUZLOCKE.md §5).
@ Redrawn 2026-12-30 (jade/docs/PARK_MAP.md). Its Pokémon are generated overworld encounters: they appear
@ on its tall grass, so the map needs no objects for them. The way in is the house door on
@ MAP_LITTLEROOT_PARK_ENTRANCE (west of Littleroot, user-painted 2026-12-14), which leads out of the park
@ house's door (18,6); that door leads back. The attendant stands beside the path below it.

@ Outside a Nuzlocke run (N-12, user 2026-12-30) the party comes out to play instead: objects
@ LOCALID_LITTLEROOT_PARK_MON_0 to _5 show the party (src/jade_park.c: JadePark_SetupPlay), the follower stays in
@ its ball, talking to one plays the follower's lines for it. The day's first visit gives +10 friendship, each
@ talk +2.

LittlerootPark_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootPark_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootPark_OnFrame
	.byte 0

LittlerootPark_OnTransition:
	special JadePark_SetupPlay
	copyvar VAR_TEMP_1, VAR_RESULT
	end

LittlerootPark_OnFrame:
	map_script_2 VAR_TEMP_1, TRUE, LittlerootPark_EventScript_PlayBonus
	.2byte 0

@ The day's first visit: the party is a little fonder of the player.
LittlerootPark_EventScript_PlayBonus:
	lockall
	setvar VAR_TEMP_1, FALSE
	msgbox LittlerootPark_Text_PlayBonus, MSGBOX_DEFAULT
	releaseall
	end

@ A party Pokémon out in the park: +2 friendship, its cry, then the follower's lines for it (GetFollowerAction,
@ which ends at LittlerootPark_EventScript_PartyMonEnd while JadePark_TalkAction lets it stand in for the follower).
LittlerootPark_EventScript_PartyMon::
	lock
	callnative JadePark_PrepareTalk
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
	callnative JadePark_TalkAction
LittlerootPark_EventScript_PartyMonEnd::
	waitfieldeffect FLDEFF_EMOTE
	special JadePark_EndTalk
	release
	end

LittlerootPark_Text_PlayBonus:
	.string "Your POKéMON came out to play!\n"
	.string "They look happy to be in the park.$"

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
	specialvar VAR_RESULT, JadePark_IsPlayPark
	goto_if_eq VAR_RESULT, TRUE, LittlerootPark_EventScript_AttendantPlay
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

LittlerootPark_EventScript_AttendantPlay:
	msgbox LittlerootPark_Text_Play, MSGBOX_DEFAULT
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

LittlerootPark_Text_Play:
	.string "Welcome to LITTLEROOT PARK!\p"
	.string "Your POKéMON can stretch their\n"
	.string "legs here. Have a chat with them!\p"
	.string "A visit every day makes them\n"
	.string "fonder of you, too.$"

LittlerootPark_Text_Picked:
	.string "You already took a POKéMON from\n"
	.string "the park on this journey.\p"
	.string "The others are resting now.$"

LittlerootPark_Text_Quiet:
	.string "Welcome to LITTLEROOT PARK!\p"
	.string "It's quiet in the park right now.$"

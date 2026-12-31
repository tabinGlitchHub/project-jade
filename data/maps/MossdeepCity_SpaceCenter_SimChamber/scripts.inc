@ Project Jade (G34, user 2026-12-31): the Space Center's simulation chamber (flow 97 §C, src/jade_sim_chamber.c).
@ The player comes in from the door scientist on 1F with three chosen Pokémon (Lv50 at most, healed) and never has
@ control here: they walk in, and three of the five candidates, one after another, stand in a corner, speak and
@ battle; no healing between. A win pays (the class's prize money each battle) and gives a space item at the end; a
@ loss ends the run. Then the whole party comes back as it was (JadeSim_Restore) and the player is back on 1F.
@ VAR_TEMP_0: started; VAR_TEMP_1-3: the three candidates (0-4); VAR_TEMP_4: the round; VAR_TEMP_5: this candidate.

MossdeepCity_SpaceCenter_SimChamber_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SimChamber_OnFrame
	.byte 0

SimChamber_OnFrame:
	map_script_2 VAR_TEMP_0, 0, SimChamber_EventScript_Start
	.2byte 0

SimChamber_EventScript_Start::
	lockall
	setvar VAR_TEMP_0, 1
	setvar VAR_TEMP_4, 0
	special JadeSim_PickCandidates
	delay 20
	msgbox SimChamber_Text_Welcome, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, SimChamber_Movement_WalkIn
	waitmovement 0
SimChamber_EventScript_Round::
	specialvar VAR_TEMP_5, JadeSim_GetRoundCandidate
	call_if_eq VAR_TEMP_4, 1, SimChamber_EventScript_FaceRight
	call_if_ne VAR_TEMP_4, 1, SimChamber_EventScript_FaceLeft
	playse SE_PIN
	applymovement LOCALID_SIM_CHAMBER_CANDIDATE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SIM_CHAMBER_CANDIDATE, Common_Movement_Delay48
	waitmovement 0
	switch VAR_TEMP_5
	case 0, SimChamber_EventScript_Orion
	case 1, SimChamber_EventScript_Luna
	case 2, SimChamber_EventScript_Vega
	case 3, SimChamber_EventScript_Rigel
	case 4, SimChamber_EventScript_Nova
	goto SimChamber_EventScript_Exit

SimChamber_EventScript_FaceLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

SimChamber_EventScript_FaceRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

SimChamber_EventScript_Orion::
	msgbox SimChamber_Text_OrionIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_JADE_SIM_ORION
	trainerbattle_no_intro TRAINER_JADE_SIM_ORION, SimChamber_Text_OrionDefeat
	goto SimChamber_EventScript_AfterBattle

SimChamber_EventScript_Luna::
	msgbox SimChamber_Text_LunaIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_JADE_SIM_LUNA
	trainerbattle_no_intro TRAINER_JADE_SIM_LUNA, SimChamber_Text_LunaDefeat
	goto SimChamber_EventScript_AfterBattle

SimChamber_EventScript_Vega::
	msgbox SimChamber_Text_VegaIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_JADE_SIM_VEGA
	trainerbattle_no_intro TRAINER_JADE_SIM_VEGA, SimChamber_Text_VegaDefeat
	goto SimChamber_EventScript_AfterBattle

SimChamber_EventScript_Rigel::
	msgbox SimChamber_Text_RigelIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_JADE_SIM_RIGEL
	trainerbattle_no_intro TRAINER_JADE_SIM_RIGEL, SimChamber_Text_RigelDefeat
	goto SimChamber_EventScript_AfterBattle

SimChamber_EventScript_Nova::
	msgbox SimChamber_Text_NovaIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_JADE_SIM_NOVA
	trainerbattle_no_intro TRAINER_JADE_SIM_NOVA, SimChamber_Text_NovaDefeat
	goto SimChamber_EventScript_AfterBattle

SimChamber_EventScript_AfterBattle::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SimChamber_EventScript_Lost
	addvar VAR_TEMP_4, 1
	goto_if_ge VAR_TEMP_4, 3, SimChamber_EventScript_Won
	msgbox SimChamber_Text_NextCandidate, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	call_if_eq VAR_TEMP_4, 1, SimChamber_EventScript_PlaceRight
	call_if_ne VAR_TEMP_4, 1, SimChamber_EventScript_PlaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	fadescreen FADE_FROM_BLACK
	goto SimChamber_EventScript_Round

SimChamber_EventScript_PlaceRight::
	setobjectxy LOCALID_SIM_CHAMBER_CANDIDATE, 8, 2
	return

SimChamber_EventScript_PlaceLeft::
	setobjectxy LOCALID_SIM_CHAMBER_CANDIDATE, 1, 2
	return

SimChamber_EventScript_Won::
	msgbox SimChamber_Text_Complete, MSGBOX_DEFAULT
	specialvar VAR_RESULT, JadeSim_PickReward
	giveitem VAR_RESULT
	goto SimChamber_EventScript_Exit

SimChamber_EventScript_Lost::
	msgbox SimChamber_Text_Failed, MSGBOX_DEFAULT
SimChamber_EventScript_Exit::
	closemessage
	fadescreen FADE_TO_BLACK
	special JadeSim_Restore
	warp MAP_MOSSDEEP_CITY_SPACE_CENTER_1F, 5, 3
	waitstate
	releaseall
	end

SimChamber_Movement_WalkIn:
	walk_up
	walk_up
	walk_up
	step_end

SimChamber_Text_Welcome:
	.string "SIMULATION SYSTEM: Space conditions\n"
	.string "loaded. Three candidates await.\p"
	.string "Your POKéMON will not be healed\n"
	.string "between battles. Good luck!$"

SimChamber_Text_NextCandidate:
	.string "SIMULATION SYSTEM: Candidate defeated.\n"
	.string "Loading the next candidate…$"

SimChamber_Text_Complete:
	.string "SIMULATION SYSTEM: Simulation complete!\n"
	.string "All three candidates defeated.\p"
	.string "The SPACE CENTER sends you a reward\n"
	.string "for your training.$"

SimChamber_Text_Failed:
	.string "SIMULATION SYSTEM: Simulation ended.\n"
	.string "Your POKéMON have been restored.\p"
	.string "Come back and try again!$"

SimChamber_Text_OrionIntro:
	.string "ORION: Up here there are no clouds,\n"
	.string "only the sun. My POKéMON love it!$"

SimChamber_Text_OrionDefeat:
	.string "Eclipsed… You shine brighter.$"

SimChamber_Text_LunaIntro:
	.string "LUNA: In space, every splash turns\n"
	.string "to ice. Ready to freeze?$"

SimChamber_Text_LunaDefeat:
	.string "My ice melted… Nice work.$"

SimChamber_Text_VegaIntro:
	.string "VEGA: Psychic minds move faster up\n"
	.string "here. Can you keep up?$"

SimChamber_Text_VegaDefeat:
	.string "I didn't see that coming.\n"
	.string "Some psychic I am.$"

SimChamber_Text_RigelIntro:
	.string "RIGEL: Meteors are just rocks with\n"
	.string "ambition. Mine hit harder up here!$"

SimChamber_Text_RigelDefeat:
	.string "Crushed to stardust…$"

SimChamber_Text_NovaIntro:
	.string "NOVA: No gravity, no wind. Just us,\n"
	.string "floating out of reach!$"

SimChamber_Text_NovaDefeat:
	.string "You pulled me back down to earth!$"

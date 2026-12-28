@ Project Jade (G19-k §7b): the Forgotten Regis' cave in the rock on Route 134, open only in a thunderstorm (data/maps/Route134,
@ src/jade_storm_cave.c). An entrance room with two doors: Regidrago in the west chamber, Regieleki in the east one. Each is
@ hidden by its FLAG_JADE_DEFEATED_* once caught, or defeated and not back yet (500 steps, never in a Nuzlocke run: src/jade_theta.c).

SlateportPacifidlogCave_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SlateportPacifidlogCave_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportPacifidlogCave_OnTransition
	.byte 0

SlateportPacifidlogCave_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SlateportPacifidlogCave_EventScript_TryRemoveRegi
	end

SlateportPacifidlogCave_EventScript_TryRemoveRegi::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

SlateportPacifidlogCave_OnTransition::
	call_if_set FLAG_JADE_DEFEATED_REGIDRAGO, SlateportPacifidlogCave_EventScript_HideRegidrago
	call_if_set FLAG_JADE_DEFEATED_REGIELEKI, SlateportPacifidlogCave_EventScript_HideRegieleki
	end

SlateportPacifidlogCave_EventScript_HideRegidrago::
	setflag FLAG_TEMP_11
	return

SlateportPacifidlogCave_EventScript_HideRegieleki::
	setflag FLAG_TEMP_12
	return

SlateportPacifidlogCave_EventScript_Regidrago::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_REGIDRAGO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	call SlateportPacifidlogCave_EventScript_SetUpRegidrago
	setvar VAR_TEMP_1, SPECIES_REGIDRAGO
	goto SlateportPacifidlogCave_EventScript_Battle

SlateportPacifidlogCave_EventScript_Regieleki::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	call SlateportPacifidlogCave_EventScript_SetUpRegieleki
	setvar VAR_TEMP_1, SPECIES_REGIELEKI
	goto SlateportPacifidlogCave_EventScript_Battle

@ Their level-up sets at 70 with the signature move: Dragon Energy is among Regidrago's last four by level; Regieleki's last
@ four leave out Thunder Cage, so it replaces the oldest of them (Magnet Rise).
SlateportPacifidlogCave_EventScript_SetUpRegidrago::
	setwildbattle SPECIES_REGIDRAGO, 70
	createmon 1, 0, SPECIES_REGIDRAGO, 70, move1=MOVE_DRAGON_DANCE, move2=MOVE_THRASH, move3=MOVE_FOCUS_ENERGY, move4=MOVE_DRAGON_ENERGY
	return

SlateportPacifidlogCave_EventScript_SetUpRegieleki::
	setwildbattle SPECIES_REGIELEKI, 70
	createmon 1, 0, SPECIES_REGIELEKI, 70, move1=MOVE_THUNDER_CAGE, move2=MOVE_THRASH, move3=MOVE_LOCK_ON, move4=MOVE_ZAP_CANNON
	return

@ VAR_TEMP_1: the species (VAR_0x8004 is set from it after the battle). Caught: gone for good. Ran: back on the next visit. Defeated: back after 500 steps.
SlateportPacifidlogCave_EventScript_Battle::
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	copyvar VAR_0x8004, VAR_TEMP_1
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SlateportPacifidlogCave_EventScript_Defeated
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Common_EventScript_LegendaryFlewAway
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Common_EventScript_LegendaryFlewAway
	call SlateportPacifidlogCave_EventScript_SetDefeatedFlag
	release
	end

SlateportPacifidlogCave_EventScript_Defeated::
	call SlateportPacifidlogCave_EventScript_SetDefeatedFlag
	special JadeTheta_OnLegendDefeated
	goto Common_EventScript_RemoveStaticPokemon
	end

SlateportPacifidlogCave_EventScript_SetDefeatedFlag::
	call_if_eq VAR_TEMP_1, SPECIES_REGIDRAGO, SlateportPacifidlogCave_EventScript_SetRegidragoFlag
	call_if_eq VAR_TEMP_1, SPECIES_REGIELEKI, SlateportPacifidlogCave_EventScript_SetRegielekiFlag
	return

SlateportPacifidlogCave_EventScript_SetRegidragoFlag::
	setflag FLAG_JADE_DEFEATED_REGIDRAGO
	return

SlateportPacifidlogCave_EventScript_SetRegielekiFlag::
	setflag FLAG_JADE_DEFEATED_REGIELEKI
	return

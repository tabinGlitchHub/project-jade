@ Project Jade (G25-l): the cave on the Pacifidlog-Lilycove Rock, built like the caves of Regirock, Regice and Registeel: a braille wall
@ in the first room that becomes the door to the second. Checks: src/jade_atlas_lair.c.
@ Regigigas waits in the second room (G19-k). FLAG_JADE_DEFEATED_REGIGIGAS: caught, or defeated and not back yet (500 steps, never in a
@ Nuzlocke run: src/jade_theta.c); FLAG_TEMP_11 only hides the object while the map is loaded.
@ The small braille right of the door (11,20) tells of the Forgotten Regis (G19-k §7b): their cave on Route 134, data/maps/SlateportPacifidlogCave.

AtlasLair_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AtlasLair_OnResume
	map_script MAP_SCRIPT_ON_LOAD, AtlasLair_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, AtlasLair_OnTransition
	.byte 0

AtlasLair_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, AtlasLair_EventScript_TryRemoveRegigigas
	end

AtlasLair_EventScript_TryRemoveRegigigas::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

AtlasLair_OnTransition::
	call_if_set FLAG_JADE_DEFEATED_REGIGIGAS, AtlasLair_EventScript_HideRegigigas
	end

AtlasLair_EventScript_HideRegigigas::
	setflag FLAG_TEMP_11
	return

AtlasLair_OnLoad:
	call_if_unset FLAG_JADE_ATLAS_WALL_OPEN, AtlasLair_EventScript_HideDoor
	end

AtlasLair_EventScript_HideDoor::
	setmetatile 7, 19, METATILE_Cave_EntranceCover, TRUE
	setmetatile 8, 19, METATILE_Cave_EntranceCover, TRUE
	setmetatile 9, 19, METATILE_Cave_EntranceCover, TRUE
	setmetatile 7, 20, METATILE_Cave_SealedChamberBraille_Mid, TRUE
	setmetatile 8, 20, METATILE_Cave_SealedChamberBraille_Mid, TRUE
	setmetatile 9, 20, METATILE_Cave_SealedChamberBraille_Mid, TRUE
	return

AtlasLair_EventScript_WallMiddle::
	lockall
	goto_if_set FLAG_JADE_ATLAS_WALL_OPEN, AtlasLair_EventScript_BigHoleInWall
	goto AtlasLair_EventScript_ReadWall

AtlasLair_EventScript_BigHoleInWall::
	msgbox gText_BigHoleInTheWall, MSGBOX_DEFAULT
	releaseall
	end

AtlasLair_EventScript_Wall::
	lockall
	goto_if_set FLAG_JADE_ATLAS_WALL_OPEN, AtlasLair_EventScript_ShowBraille
AtlasLair_EventScript_ReadWall::
	call AtlasLair_EventScript_QuestReadWall
	specialvar VAR_RESULT, JadeAtlasLair_IsPartyRight
	goto_if_eq VAR_RESULT, TRUE, AtlasLair_EventScript_OpenWall
AtlasLair_EventScript_ShowBraille::
	braillemsgbox AtlasLair_Braille_BringHisChildren
	braillemsgbox AtlasLair_Braille_FatherWillAppear
	releaseall
	end

@ QUEST_REGIGIGAS (G19-k): reading the wall finishes "Read the wall in the cave".
AtlasLair_EventScript_QuestReadWall::
	quest_getstate QUEST_REGIGIGAS
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, Common_EventScript_NopReturn
	quest_getstage QUEST_REGIGIGAS
	goto_if_ne VAR_RESULT, 1, Common_EventScript_NopReturn
	quest_setstage QUEST_REGIGIGAS, 2
	return

AtlasLair_EventScript_OpenWall::
	playmoncry SPECIES_REGIROCK, CRY_MODE_ENCOUNTER
	waitmoncry
	playmoncry SPECIES_REGICE, CRY_MODE_ENCOUNTER
	waitmoncry
	playmoncry SPECIES_REGISTEEL, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	playse SE_TRUCK_MOVE
	special DoSealedChamberShakingEffect_Long
	setmetatile 7, 19, METATILE_Cave_SealedChamberEntrance_TopLeft, TRUE
	setmetatile 8, 19, METATILE_Cave_SealedChamberEntrance_TopMid, TRUE
	setmetatile 9, 19, METATILE_Cave_SealedChamberEntrance_TopRight, TRUE
	setmetatile 7, 20, METATILE_Cave_SealedChamberEntrance_BottomLeft, TRUE
	setmetatile 8, 20, METATILE_Cave_SealedChamberEntrance_BottomMid, FALSE
	setmetatile 9, 20, METATILE_Cave_SealedChamberEntrance_BottomRight, TRUE
	special DrawWholeMapView
	playse SE_BANG
	setflag FLAG_JADE_ATLAS_WALL_OPEN
	delay 40
	goto_if_set FLAG_JADE_DEFEATED_REGIGIGAS, AtlasLair_EventScript_WallOpened
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER @ from behind the door
	waitmoncry
AtlasLair_EventScript_WallOpened::
	releaseall
	end

AtlasLair_EventScript_Regigigas::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	call AtlasLair_EventScript_SetUpRegigigas
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AtlasLair_EventScript_DefeatedRegigigas
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, AtlasLair_EventScript_RanFromRegigigas
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, AtlasLair_EventScript_RanFromRegigigas
	setflag FLAG_JADE_DEFEATED_REGIGIGAS
	release
	end

@ Its level-up set at 70 with Crush Grip, which the last four moves by level leave out.
AtlasLair_EventScript_SetUpRegigigas::
	setwildbattle SPECIES_REGIGIGAS, 70
	createmon 1, 0, SPECIES_REGIGIGAS, 70, move1=MOVE_CRUSH_GRIP, move2=MOVE_ZEN_HEADBUTT, move3=MOVE_PAYBACK, move4=MOVE_REVENGE
	return

AtlasLair_EventScript_DefeatedRegigigas::
	setflag FLAG_JADE_DEFEATED_REGIGIGAS
	setvar VAR_0x8004, SPECIES_REGIGIGAS
	special JadeTheta_OnLegendDefeated
	goto Common_EventScript_RemoveStaticPokemon
	end

AtlasLair_EventScript_RanFromRegigigas::
	setvar VAR_0x8004, SPECIES_REGIGIGAS
	goto Common_EventScript_LegendaryFlewAway
	end

AtlasLair_EventScript_SmallBraille::
	lockall
	braillemsgbox AtlasLair_Braille_TwoMoreWereLost
	braillemsgbox AtlasLair_Braille_TheyWait
	setflag FLAG_JADE_HEARD_FORGOTTEN_REGIS
	releaseall
	end

@ A line holds 14 letters.
AtlasLair_Braille_BringHisChildren:
	brailleformat 3, 4, 27, 15, 5, 7
	.braille "BRING HIS\n"
	.braille "THREE CHILDREN\n"
	.braille "AND THREE WHO\n"
	.braille "HAVE FALLEN.$"

AtlasLair_Braille_FatherWillAppear:
	brailleformat 3, 4, 27, 15, 5, 7
	.braille "THEN THE\n"
	.braille "FATHER WILL\n"
	.braille "APPEAR.$"

AtlasLair_Braille_TwoMoreWereLost:
	brailleformat 3, 4, 27, 15, 5, 7
	.braille "TWO MORE WERE\n"
	.braille "LOST. ONE OF\n"
	.braille "LIGHTNING, ONE\n"
	.braille "OF DRAGONS.$"

AtlasLair_Braille_TheyWait:
	brailleformat 3, 4, 27, 15, 5, 7
	.braille "THEY WAIT\n"
	.braille "WHERE THE SEA\n"
	.braille "RUNS FAST, AND\n"
	.braille "WAKE IN STORMS$"

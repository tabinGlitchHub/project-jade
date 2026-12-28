@ Project Jade (G25-l): the cave on the Pacifidlog-Lilycove Rock, built like the caves of Regirock, Regice and Registeel: a braille wall
@ in the first room that becomes the door to the second. Checks: src/jade_atlas_lair.c. The second room is empty until Atlas' Lair
@ (G19-k) brings Regigigas, at 8,7.

AtlasLair_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, AtlasLair_OnLoad
	.byte 0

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
	specialvar VAR_RESULT, JadeAtlasLair_IsPartyRight
	goto_if_eq VAR_RESULT, TRUE, AtlasLair_EventScript_OpenWall
AtlasLair_EventScript_ShowBraille::
	braillemsgbox AtlasLair_Braille_BringHisChildren
	braillemsgbox AtlasLair_Braille_FatherWillAppear
	releaseall
	end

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
	waitstate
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

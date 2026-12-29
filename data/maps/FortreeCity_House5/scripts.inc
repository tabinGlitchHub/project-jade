FortreeCity_House5_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_House5_OnTransition @ Project Jade (G19-e)
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FortreeCity_House5_OnFrame
	.byte 0

@ Project Jade (G19-e): The Bad Omen. The couple are away while it runs; back home, their thanks.
FortreeCity_House5_OnTransition:
	call JadeOmen_EventScript_House5Setup
	end

FortreeCity_House5_OnFrame:
	map_script_2 VAR_TEMP_1, 1, JadeOmen_EventScript_Thanks
	.2byte 0

FortreeCity_House5_EventScript_PokefanF::
	msgbox FortreeCity_House5_Text_TreeHousesAreGreat, MSGBOX_NPC
	end

FortreeCity_House5_EventScript_Man::
	call JadeHints_EventScript_ForestVoice @ Project Jade (G19-t): Voice of the Forest
	call JadeOmen_EventScript_House5Man @ Project Jade (G19-e)
	msgbox FortreeCity_House5_Text_AdaptedToNature, MSGBOX_NPC
	end

FortreeCity_House5_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox FortreeCity_House5_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FortreeCity_House5_Text_TreeHousesAreGreat:
	.string "The tree houses of FORTREE are great!\p"
	.string "I think it's the number one town for\n"
	.string "living together with POKéMON.$"

FortreeCity_House5_Text_AdaptedToNature:
	.string "POKéMON and people have adapted to\n"
	.string "nature for survival.\p"
	.string "There's no need to make nature\n"
	.string "conform to the way we want to live.$"

FortreeCity_House5_Text_Zigzagoon:
	.string "ZIGZAGOON: Bufuu!$"


@ Project Jade (G25-d): a quest giver's house, behind a building that had no door.
RustboroCity_House4_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_House4_OnTransition
	.byte 0

RustboroCity_House4_OnTransition:
	call JadeGivers_EventScript_EngineerHouseSetup @ Project Jade (G25-d): The ball that wouldn't close
	end

RustboroCity_House4_EventScript_Engineer::
	goto JadeGivers_EventScript_Engineer

RustboroCity_House4_Text_Engineer:
	.string "I built POKé BALLS at DEVON for\n"
	.string "thirty-one years.\p"
	.string "One of them, my very first, never\n"
	.string "would stay shut. The POKéMON I\l"
	.string "tested it with just wandered off.\p"
	.string "And yet, some mornings, there is a\n"
	.string "pretty stone on my doorstep…$"

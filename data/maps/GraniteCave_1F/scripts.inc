GraniteCave_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GraniteCave_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GraniteCave_1F_OnFrame
	.byte 0

GraniteCave_1F_OnTransition:
	call JadeP2_EventScript_SetupGraniteCave1F @ Project Jade (G19-w)
	call JadeRogue_EventScript_GraniteSetup @ Project Jade (G10-d): rogue Zorua, meeting 2
	end

GraniteCave_1F_OnFrame:
	map_script_2 VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_RETURNED, JadeRogue_EventScript_GraniteEntrance @ Project Jade (G10-d)
	.2byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_TM_NATURAL_GIFT
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "That guy who came by earlier…\n"
	.string "STEVEN, I think it was.\p"
	.string "He knew how to use FLASH, so he ought\n"
	.string "to be all right, but…\p"
	.string "Any POKéMON that can learn FLASH will\n"
	.string "light up a cave for you, if you have\l"
	.string "the GYM BADGE from DEWFORD.\p"
	.string "Well, for us HIKERS, helping out those\n"
	.string "that we meet is our motto.\p"
	.string "Here, a TM I found while picking\n"
	.string "BERRIES on the trail. Take it.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "That TM is NATURAL GIFT.\p"
	.string "Its power and type change with the\n"
	.string "BERRY the POKéMON holds.$"


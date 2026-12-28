@ Project Jade (G25-j)
TreeckoVillage_EldersHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TreeckoVillage_EldersHouse_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TreeckoVillage_EldersHouse_OnFrame
	.byte 0

TreeckoVillage_EldersHouse_OnTransition:
	call JadeTail_EventScript_HouseSetup
	end

TreeckoVillage_EldersHouse_OnFrame:
	map_script_2 VAR_TEMP_1, 1, JadeTail_EventScript_ThreeSigns
	.2byte 0

@ Project Jade (G19-b): the hollow inside Route 120's great tree, the Rogue Shiftry's den (data/scripts/jade_rogue_story.inc).
Route120_GreatTree_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, JadeRogueStory_EventScript_GreatTreeSetup
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route120_GreatTree_OnFrame
	.byte 0

Route120_GreatTree_OnFrame:
	map_script_2 VAR_TEMP_1, 1, JadeRogueStory_EventScript_GreatTreeArrive
	.2byte 0

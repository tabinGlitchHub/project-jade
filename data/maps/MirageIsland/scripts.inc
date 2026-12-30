@ Project Jade (G13-f): a Mirage spot's island, reached only by soaring on the day its spot is out (src/jade_mirage.c).
@ Its wild Pokémon come from src/jade_mirage.c, not from its table in wild_encounters.json (that lists them for the DexNav).
@ G13-n: on Mewtwo's day, a message about its presence on landing (data/scripts/jade_mewtwo.inc).
MirageIsland_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MirageIsland_OnFrame
	.byte 0

MirageIsland_OnFrame:
	map_script_2 VAR_TEMP_1, 0, JadeMewtwo_EventScript_Presence
	.2byte 0

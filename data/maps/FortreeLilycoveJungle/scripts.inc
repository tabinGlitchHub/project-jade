@ Project Jade: made in the map editor (jade.py mapedit), after Route119.

FortreeLilycoveJungle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeLilycoveJungle_OnTransition
	.byte 0

FortreeLilycoveJungle_OnTransition:
	call JadeTail_EventScript_SouthSetup
	end

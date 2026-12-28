@ Project Jade: made in the map editor (jade.py mapedit), after Route119.

FortreeLilycoveJungleNorth_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeLilycoveJungleNorth_OnTransition
	.byte 0

FortreeLilycoveJungleNorth_OnTransition:
	call JadeTail_EventScript_NorthSetup
	end

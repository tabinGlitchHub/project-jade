GraniteCave_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CaveHole_CheckFallDownHole
	map_script MAP_SCRIPT_ON_TRANSITION, GraniteCave_B1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, GraniteCave_B1F_SetHoleWarp
	.byte 0

GraniteCave_B1F_OnTransition:
	call JadeP2_EventScript_SetupGraniteCaveB1F @ Project Jade (G19-w)
	call JadeRogue_EventScript_GraniteSetup @ Project Jade (G10-d): rogue Zorua, meeting 2
	goto CaveHole_FixCrackedGround

GraniteCave_B1F_SetHoleWarp:
	setstepcallback STEP_CB_CRACKED_FLOOR
	setholewarp MAP_GRANITE_CAVE_B2F
	end


@ Project Jade (G19-t): Mt. Chimney's summit, a hidden map above the crater (its cave opens in The Rainbow Wing).
@ Drawn from Jagged Pass's upper slopes. The scene: data/scripts/jade_rainbow_wing.inc.
MtChimney_Summit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtChimney_Summit_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, MtChimney_Summit_OnResume
	.byte 0

MtChimney_Summit_OnTransition:
	call JadeRainbowWing_EventScript_SummitSetup
	end

MtChimney_Summit_OnResume:
	setstepcallback STEP_CB_ASH
	end

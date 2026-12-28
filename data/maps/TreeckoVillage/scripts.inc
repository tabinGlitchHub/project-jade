@ Project Jade (G25-j): Treecko Village, hidden in the jungle south of Fortree.
TreeckoVillage_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, TreeckoVillage_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, TreeckoVillage_OnTransition
	.byte 0

TreeckoVillage_OnResume:
	setstepcallback STEP_CB_FORTREE_BRIDGE
	end

TreeckoVillage_OnTransition:
	call JadeTail_EventScript_VillageSetup
	end

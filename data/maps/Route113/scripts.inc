Route113_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route113_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Route113_OnTransition
	.byte 0

Route113_OnResume:
	setstepcallback STEP_CB_ASH
	end

Route113_OnTransition:
	call JadeP2_EventScript_SetupRoute113 @ Project Jade (G19-w)
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	call Route113_EventScript_CheckSetAshWeather
	end

Route113_EventScript_CheckSetAshWeather::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_notbetween VAR_TEMP_0, 19, 84, Route113_EventScript_DontSetAshWeather
	setweather WEATHER_VOLCANIC_ASH
	return

Route113_EventScript_DontSetAshWeather::
	return

Route113_EventScript_Gentleman::
	msgbox Route113_Text_AshCanBeFashionedIntoGlass, MSGBOX_NPC
	end

Route113_EventScript_NinjaBoy::
	msgbox Route113_Text_FunWalkingThroughAsh, MSGBOX_NPC
	end

Route113_EventScript_RouteSign111::
	msgbox Route113_Text_RouteSign111, MSGBOX_SIGN
	end

Route113_EventScript_RouteSignFallarbor::
	msgbox Route113_Text_RouteSignFallarbor, MSGBOX_SIGN
	end

Route113_EventScript_GlassWorkshopSign::
	msgbox Route113_Text_GlassWorkshopSign, MSGBOX_SIGN
	end

Route113_EventScript_TrainerTipsRegisterKeyItems::
	msgbox Route113_Text_TrainerTipsRegisterKeyItems, MSGBOX_SIGN
	end

Route113_EventScript_Jaylen::
	trainerbattle_single TRAINER_JAYLEN, Route113_Text_JaylenIntro, Route113_Text_JaylenDefeat
	msgbox Route113_Text_JaylenPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Dillon::
	trainerbattle_single TRAINER_DILLON, Route113_Text_DillonIntro, Route113_Text_DillonDefeat
	msgbox Route113_Text_DillonPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Madeline::
	trainerbattle_single TRAINER_MADELINE_1, Route113_Text_MadelineIntro, Route113_Text_MadelineDefeat, Route113_EventScript_RegisterMadeline
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route113_EventScript_RematchMadeline
	msgbox Route113_Text_MadelinePostBattle, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_RegisterMadeline::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route113_Text_MadelineRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_MADELINE_1
	release
	end

Route113_EventScript_RematchMadeline::
	trainerbattle_rematch TRAINER_MADELINE_1, Route113_Text_MadelineRematchIntro, Route113_Text_MadelineRematchDefeat
	msgbox Route113_Text_MadelinePostRematch, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lao::
	trainerbattle_single TRAINER_LAO_1, Route113_Text_LaoIntro, Route113_Text_LaoDefeat, Route113_EventScript_RegisterLao
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route113_EventScript_RematchLao
	msgbox Route113_Text_LaoPostBattle, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_RegisterLao::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route113_Text_LaoRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_LAO_1
	release
	end

Route113_EventScript_RematchLao::
	trainerbattle_rematch TRAINER_LAO_1, Route113_Text_LaoRematchIntro, Route113_Text_LaoRematchDefeat
	msgbox Route113_Text_LaoPostRematch, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lung::
	trainerbattle_single TRAINER_LUNG, Route113_Text_LungIntro, Route113_Text_LungDefeat
	msgbox Route113_Text_LungPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Tori::
	trainerbattle_double TRAINER_TORI_AND_TIA, Route113_Text_ToriIntro, Route113_Text_ToriDefeat, Route113_Text_ToriNotEnoughMons
	msgbox Route113_Text_ToriPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Tia::
	trainerbattle_double TRAINER_TORI_AND_TIA, Route113_Text_TiaIntro, Route113_Text_TiaDefeat, Route113_Text_TiaNotEnoughMons
	msgbox Route113_Text_TiaPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Sophie::
	trainerbattle_single TRAINER_SOPHIE, Route113_Text_SophieIntro, Route113_Text_SophieDefeat
	msgbox Route113_Text_SophiePostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Coby::
	trainerbattle_single TRAINER_COBY, Route113_Text_CobyIntro, Route113_Text_CobyDefeat
	msgbox Route113_Text_CobyPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lawrence::
	trainerbattle_single TRAINER_LAWRENCE, Route113_Text_LawrenceIntro, Route113_Text_LawrenceDefeat
	msgbox Route113_Text_LawrencePostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Wyatt::
	trainerbattle_single TRAINER_WYATT, Route113_Text_WyattIntro, Route113_Text_WyattDefeat
	msgbox Route113_Text_WyattPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_Text_AshCanBeFashionedIntoGlass:
	.string "Wahahaha! Today's technology is a\n"
	.string "wondrous thing!\p"
	.string "Take this volcanic ash here.\n"
	.string "It can be fashioned into glass.$"

Route113_Text_FunWalkingThroughAsh:
	.string "It's fun walking through the volcano's\n"
	.string "ashes on the ground and grass.\p"
	.string "You can see where you walked--it's\n"
	.string "really neat!$"

Route113_Text_RouteSign111:
	.string "ROUTE 113\n"
	.string "{RIGHT_ARROW} ROUTE 111$"

Route113_Text_RouteSignFallarbor:
	.string "ROUTE 113\n"
	.string "{LEFT_ARROW} FALLARBOR TOWN$"

Route113_Text_TrainerTipsRegisterKeyItems:
	.string "TRAINER TIPS\p"
	.string "You may register one of the KEY ITEMS\n"
	.string "in your BAG as SELECT.\p"
	.string "Simply press SELECT to use\n"
	.string "the registered item conveniently.$"

Route113_Text_GlassWorkshopSign:
	.string "GLASS WORKSHOP\n"
	.string "“Turning Volcanic Ash into Glass Items”$"

@ Project Jade (G3-g): a lost Cubone on Route 113 asks to come along. Not a battle: the player chooses YES
@ or NO. It is Lv24 with 31 Attack and Defense IVs and knows Power-Up Punch (not legal for Cubone; the user
@ chose it anyway), Rage, Bonemerang and Focus Energy. As a gift it uses up Route 113's Nuzlocke area if
@ that is still open (P-2).
Route113_EventScript_Cubone::
	lock
	faceplayer
	playmoncry SPECIES_CUBONE, CRY_MODE_NORMAL
	msgbox Route113_Text_LostCubone, MSGBOX_DEFAULT
	waitmoncry
	msgbox Route113_Text_TakeCubone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route113_EventScript_LeaveCubone
	call Route113_EventScript_GiveCubone
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Route113_EventScript_CuboneToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Route113_EventScript_CuboneToPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

@ Its own label so test/jade_route113_cubone.c gives exactly this Cubone. VAR_RESULT: MON_GIVEN_TO_PARTY,
@ MON_GIVEN_TO_PC or MON_CANT_GIVE.
Route113_EventScript_GiveCubone::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CUBONE
	givemon SPECIES_CUBONE, 24, atkIv = 31, defIv = 31, move1 = MOVE_POWER_UP_PUNCH, move2 = MOVE_RAGE, move3 = MOVE_BONEMERANG, move4 = MOVE_FOCUS_ENERGY
	return

Route113_EventScript_LeaveCubone::
	msgbox Route113_Text_CuboneLooksDown, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_CuboneToParty::
	call Route113_EventScript_CuboneFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route113_EventScript_CuboneDone
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Route113_EventScript_CuboneDone
	end

Route113_EventScript_CuboneToPC::
	call Route113_EventScript_CuboneFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route113_EventScript_CuboneTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto Route113_EventScript_CuboneTransferredToPC
	end

Route113_EventScript_CuboneTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto Route113_EventScript_CuboneDone
	end

Route113_EventScript_CuboneFanfare::
	bufferspeciesname STR_VAR_2, SPECIES_CUBONE
	setflag FLAG_HIDE_ROUTE113_CUBONE
	removeobject LOCALID_ROUTE113_CUBONE
	playfanfare MUS_OBTAIN_ITEM
	message Route113_Text_CuboneJoined
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_CUBONE
	return

Route113_EventScript_CuboneDone::
	release
	end

Route113_Text_LostCubone:
	.string "A CUBONE is sitting alone in the ash,\n"
	.string "holding its bone tightly.\p"
	.string "It seems to be lost…\n"
	.string "It's looking up at you.$"

Route113_Text_TakeCubone:
	.string "Will you take the CUBONE\n"
	.string "with you?$"

Route113_Text_CuboneLooksDown:
	.string "The CUBONE looked down at\n"
	.string "the ash…$"

Route113_Text_CuboneJoined:
	.string "The CUBONE joined {PLAYER}!$"

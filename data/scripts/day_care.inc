Route117_EventScript_DaycareMan::
	lock
	faceplayer
	call JadeP2_EventScript_ParcelDaycare @ Project Jade (G19-w): may end the talk itself
	call JadeGifts_EventScript_DaycareManOvalStone @ Project Jade (G3-j)
	call Route117_EventScript_JadeHotDelivery @ Project Jade (G19-i): may end the talk itself
	special GetDaycareMonNicknames
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_EGG_WAITING, Route117_EventScript_DaycareEggWaiting
	goto_if_eq VAR_RESULT, DAYCARE_ONE_MON, Route117_EventScript_CheckOnOneMon
	goto_if_eq VAR_RESULT, DAYCARE_TWO_MONS, Route117_EventScript_CheckOnTwoMons
	msgbox Route117_Text_SeeWifeIfYoudLikeMeToRaiseMon, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_DaycareEggWaiting::
	msgbox Route117_Text_DoYouWantEgg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_EventScript_DaycareAcceptEgg
	call Route117_EventScript_JadeOfferIncubateEgg @ Project Jade (G19-i)
	msgbox Route117_Text_IWillKeepDoYouWantIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_EventScript_DaycareAcceptEgg
	msgbox Route117_Text_IllKeepIt, MSGBOX_DEFAULT
	special RejectEggFromDayCare
	release
	end

Route117_EventScript_DaycareAcceptEgg::
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_ne VAR_RESULT, PARTY_SIZE, Route117_EventScript_DaycareReceiveEgg
	call Route117_EventScript_JadeOfferIncubateEgg @ Project Jade (G19-i)
	msgbox Route117_Text_YouHaveNoRoomForIt, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_DaycareReceiveEgg::
	message Route117_Text_ReceivedEgg
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	msgbox Route117_Text_TakeGoodCareOfIt, MSGBOX_DEFAULT
	special GiveEggFromDaycare
	release
	end

Route117_EventScript_CheckMonReceivedMail::
	specialvar VAR_RESULT, CheckDaycareMonReceivedMail
	call_if_eq VAR_RESULT, 1, Route117_EventScript_MonReceivedMail
	return

Route117_EventScript_MonReceivedMail::
	msgbox Route117_Text_FriendlyWithOtherTrainersMon, MSGBOX_DEFAULT
	return

Route117_EventScript_CheckOnOneMon::
	special GetDaycareMonNicknames
	msgbox Route117_Text_YourMonIsDoingFine, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	call Route117_EventScript_CheckMonReceivedMail
	release
	end

Route117_EventScript_CheckOnTwoMons::
	special GetDaycareMonNicknames
	msgbox Route117_Text_YourMonsAreDoingFine, MSGBOX_DEFAULT
	special SetDaycareCompatibilityString
	special ShowFieldMessageStringVar4
	waitmessage
	waitbuttonpress
	setvar VAR_0x8004, 0
	call Route117_EventScript_CheckMonReceivedMail
	setvar VAR_0x8004, 1
	call Route117_EventScript_CheckMonReceivedMail
	release
	end

Route117_PokemonDayCare_EventScript_DaycareWoman::
	lock
	faceplayer
	call JadeGifts_EventScript_DaycareLadyPlayRough @ Project Jade (G6-b): TM Play Rough
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_EGG_WAITING, Route117_PokemonDayCare_EventScript_EggWaiting
	goto_if_eq VAR_RESULT, DAYCARE_ONE_MON, Route117_PokemonDayCare_EventScript_OneMonInDaycare
	goto_if_eq VAR_RESULT, DAYCARE_TWO_MONS, Route117_PokemonDayCare_EventScript_TwoMonsInDaycare
	msgbox Route117_PokemonDayCare_Text_WouldYouLikeUsToRaiseAMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_PokemonDayCare_EventScript_GiveMonToRaise
	msgbox Route117_PokemonDayCare_Text_FineThenComeAgain, MSGBOX_DEFAULT
	release
	end

Route117_PokemonDayCare_EventScript_GiveMonToRaise::
	specialvar VAR_RESULT, CountPartyNonEggMons
	goto_if_eq VAR_RESULT, 1, Route117_PokemonDayCare_EventScript_OnlyOneMon
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_eq VAR_RESULT, 2, Route117_PokemonDayCare_EventScript_OnlyTwoAliveMons
	msgbox Route117_PokemonDayCare_Text_WhichMonShouldWeRaise, MSGBOX_DEFAULT
	chooseboxmon SELECT_PC_MON_DAYCARE
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, Route117_PokemonDayCare_EventScript_ComeAgain
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_eq VAR_RESULT, 0, Route117_PokemonDayCare_EventScript_OnlyOneAliveMon
	specialvar VAR_0x8005, GetSelectedMonNicknameAndSpecies
	waitse
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
	msgbox Route117_PokemonDayCare_Text_WellRaiseYourMon, MSGBOX_DEFAULT
	waitmoncry
	special StoreSelectedPokemonInDaycare
	callnative UpdateFollowingPokemon
	incrementgamestat GAME_STAT_USED_DAYCARE
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_ONE_MON, Route117_PokemonDayCare_EventScript_CanRaiseOneMore
	release
	end

Route117_PokemonDayCare_EventScript_ComeAgain::
	msgbox Route117_PokemonDayCare_Text_ComeAgain, MSGBOX_DEFAULT
	release
	end

Route117_PokemonDayCare_EventScript_CanRaiseOneMore::
	msgbox Route117_PokemonDayCare_Text_WeCanRaiseOneMore, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_PokemonDayCare_EventScript_GiveMonToRaise
	goto Route117_PokemonDayCare_EventScript_ComeAgain
	end

Route117_PokemonDayCare_EventScript_OnlyOneMon::
	msgbox Route117_PokemonDayCare_Text_YouHaveJustOneMon, MSGBOX_DEFAULT
	release
	end

Route117_PokemonDayCare_EventScript_OnlyOneAliveMon::
	msgbox Route117_PokemonDayCare_Text_WhatWillYouBattleWith, MSGBOX_DEFAULT
	release
	end

Route117_PokemonDayCare_EventScript_OnlyTwoAliveMons::
	msgbox Route117_PokemonDayCare_Text_YoullBeLeftWithJustOne, MSGBOX_DEFAULT
	release
	end

Route117_PokemonDayCare_EventScript_EggWaiting::
	msgbox Route117_PokemonDayCare_Text_HusbandWasLookingForYou, MSGBOX_DEFAULT
	release
	end

Route117_PokemonDayCare_EventScript_YourMonHasGrownXLevels::
	msgbox Route117_PokemonDayCare_Text_YourMonHasGrownXLevels, MSGBOX_DEFAULT
	return

Route117_PokemonDayCare_EventScript_DisplayLevelsGained::
	specialvar VAR_RESULT, GetNumLevelsGainedFromDaycare
	call_if_ne VAR_RESULT, 0, Route117_PokemonDayCare_EventScript_YourMonHasGrownXLevels
	return

Route117_PokemonDayCare_EventScript_OneMonInDaycare::
	msgbox Route117_PokemonDayCare_Text_GoodToSeeYou, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	call Route117_PokemonDayCare_EventScript_DisplayLevelsGained
	msgbox Route117_PokemonDayCare_Text_WeCanRaiseOneMore, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_PokemonDayCare_EventScript_GiveMonToRaise
	msgbox Route117_PokemonDayCare_Text_TakeYourMonBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_PokemonDayCare_EventScript_TryRetrieveMon
	goto Route117_PokemonDayCare_EventScript_ComeAgain
	end

Route117_PokemonDayCare_EventScript_TryRetrieveMon::
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_eq VAR_RESULT, PARTY_SIZE, Route117_PokemonDayCare_EventScript_NoRoom
	specialvar VAR_RESULT, GetDaycareState
	setvar VAR_0x8004, 0
	goto_if_eq VAR_RESULT, DAYCARE_ONE_MON, Route117_PokemonDayCare_EventScript_CostPrompt
	special ShowDaycareLevelMenu
	copyvar VAR_0x8004, VAR_RESULT
	goto_if_eq VAR_RESULT, DAYCARE_EXITED_LEVEL_MENU, Route117_PokemonDayCare_EventScript_ComeAgain
	goto Route117_PokemonDayCare_EventScript_CostPrompt
	end

Route117_PokemonDayCare_EventScript_CostPrompt::
	special GetDaycareCostAndPrepareString
	msgbox Route117_PokemonDayCare_Text_ItWillCostX, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_PokemonDayCare_EventScript_CheckEnoughMoney
	goto Route117_PokemonDayCare_EventScript_ComeAgain
	end

Route117_PokemonDayCare_EventScript_CheckEnoughMoney::
	specialvar VAR_RESULT, IsEnoughForCostInVar0x8005
	goto_if_eq VAR_RESULT, 1, Route117_PokemonDayCare_EventScript_RetrieveMon
	msgbox Route117_PokemonDayCare_Text_NotEnoughMoney, MSGBOX_DEFAULT
	release
	end

Route117_PokemonDayCare_EventScript_RetrieveMon::
	applymovement LOCALID_DAYCARE_LADY, Route117_PokemonDayCare_Movement_RetrieveDaycareMon
	waitmovement 0
	specialvar VAR_RESULT, TakePokemonFromDaycare
	special SubtractMoneyFromVar0x8005
	playse SE_SHOP
	msgbox Route117_PokemonDayCare_Text_HeresYourMon, MSGBOX_DEFAULT
	waitse
	playmoncry VAR_RESULT, CRY_MODE_NORMAL
	msgbox Route117_PokemonDayCare_Text_TookBackMon, MSGBOX_DEFAULT
	waitmoncry
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_ONE_MON, Route117_PokemonDayCare_EventScript_AskRetrieveOtherMon
	goto Route117_PokemonDayCare_EventScript_ComeAgain
	end

Route117_PokemonDayCare_EventScript_AskRetrieveOtherMon::
	msgbox Route117_PokemonDayCare_Text_TakeOtherOneBackToo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_PokemonDayCare_EventScript_TryRetrieveMon
	goto Route117_PokemonDayCare_EventScript_ComeAgain
	end

Route117_PokemonDayCare_EventScript_NoRoom::
	msgbox Route117_PokemonDayCare_Text_YourTeamIsFull, MSGBOX_DEFAULT
	release
	end

Route117_PokemonDayCare_Movement_RetrieveDaycareMon:
	delay_16
	delay_16
	face_left
	delay_16
	delay_16
	face_right
	delay_16
	delay_16
	face_up
	walk_slow_up
	set_invisible
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	face_down
	set_visible
	walk_slow_down
	step_end

@ Unused. Possibly a commented script, or a typo end added to the above Movement script
Route117_PokemonDayCare_EventScript_UnusedEnd::
	end

Route117_PokemonDayCare_EventScript_TwoMonsInDaycare::
	msgbox Route117_PokemonDayCare_Text_GoodToSeeYou, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	call Route117_PokemonDayCare_EventScript_DisplayLevelsGained
	setvar VAR_0x8004, 1
	call Route117_PokemonDayCare_EventScript_DisplayLevelsGained
	msgbox Route117_PokemonDayCare_Text_TakeYourMonBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route117_PokemonDayCare_EventScript_TryRetrieveMon
	msgbox Route117_PokemonDayCare_Text_ComeAgain, MSGBOX_DEFAULT
	release
	end

@ Unused
Route117_PokemonDayCare_EventScript_UnusedRetrieveMon::
	special ShowDaycareLevelMenu
	goto_if_eq VAR_RESULT, 2, Route117_PokemonDayCare_EventScript_ComeAgain
	copyvar VAR_0x8004, VAR_RESULT
	specialvar VAR_RESULT, TakePokemonFromDaycare
	msgbox Route117_PokemonDayCare_Text_HeresYourMon, MSGBOX_DEFAULT
	msgbox Route117_PokemonDayCare_Text_ComeAgain, MSGBOX_DEFAULT
	release
	end

EventScript_EggHatch::
	lockall
	msgbox Text_EggHatchHuh, MSGBOX_DEFAULT
	special EggHatch
	releaseall
	end

Route117_Text_SeeWifeIfYoudLikeMeToRaiseMon:
	.string "I'm the DAY-CARE MAN.\p"
	.string "I help take care of the precious\n"
	.string "POKéMON of TRAINERS.\p"
	.string "If you'd like me to raise your POKéMON,\n"
	.string "have a word with my wife.$"

Route117_Text_DoYouWantEgg:
	.string "Ah, it's you!\p"
	.string "We were raising your POKéMON,\n"
	.string "and my goodness, were we surprised!\p"
	.string "Your POKéMON had an EGG!\p"
	.string "We don't know how it got there,\n"
	.string "but your POKéMON had it.\p"
	.string "You do want it, yes?$"

Route117_Text_YourMonIsDoingFine:
	.string "Ah, it's you! Good to see you.\n"
	.string "Your {STR_VAR_1}'s doing fine.$"

Route117_Text_IllKeepIt:
	.string "Well then, I'll keep it.\n"
	.string "Thanks!$"

Route117_Text_YouHaveNoRoomForIt:
	.string "You have no room for it…\n"
	.string "Come back when you've made room.$"

Route117_Text_ReceivedEgg:
	.string "{PLAYER} received the EGG from\n"
	.string "the DAY-CARE MAN.$"

Route117_Text_TakeGoodCareOfIt:
	.string "Take good care of it.$"

Route117_Text_FriendlyWithOtherTrainersMon:
	.string "By the way, about your {STR_VAR_1},\n"
	.string "it seemed to be friendly with\l"
	.string "{STR_VAR_2}'s {STR_VAR_3}.\p"
	.string "I may even have seen it receiving\n"
	.string "a piece of MAIL.$"

@ Unused
Route117_Text_SeeWifeIfYouWantToPickUpMon:
	.string "If you want to pick up your POKéMON,\n"
	.string "have a word with my wife.$"

Route117_Text_YourMonsAreDoingFine:
	.string "Ah, it's you! Your {STR_VAR_1} and\n"
	.string "{STR_VAR_2} are doing fine.$"

Route117_Text_IWillKeepDoYouWantIt:
	.string "I really will keep it.\n"
	.string "You do want this, yes?$"

Route117_PokemonDayCare_Text_WouldYouLikeUsToRaiseAMon:
	.string "I'm the DAY-CARE LADY.\p"
	.string "We can raise POKéMON for you.\p"
	.string "Would you like us to raise one?$"

Route117_PokemonDayCare_Text_WhichMonShouldWeRaise:
	.string "Which POKéMON should we raise for\n"
	.string "you?$"

Route117_PokemonDayCare_Text_WellRaiseYourMon:
	.string "Fine, we'll raise your {STR_VAR_1}\n"
	.string "for a while.\p"
	.string "Come back for it later.$"

Route117_PokemonDayCare_Text_WeCanRaiseOneMore:
	.string "We can raise two of your POKéMON.\n"
	.string "Would you like us to raise one more?$"

Route117_PokemonDayCare_Text_HusbandWasLookingForYou:
	.string "My husband was looking for you.$"

Route117_PokemonDayCare_Text_FineThenComeAgain:
	.string "Oh, fine, then.\n"
	.string "Come again.$"

Route117_PokemonDayCare_Text_NotEnoughMoney:
	.string "You don't have enough money…$"

Route117_PokemonDayCare_Text_TakeOtherOneBackToo:
	.string "Will you take back the other one,\n"
	.string "too?$"

Route117_PokemonDayCare_Text_ComeAgain:
	.string "Fine.\n"
	.string "Come again.$"

Route117_PokemonDayCare_Text_GoodToSeeYou:
	.string "Ah, it's you! Good to see you.\n"
	.string "Your POKéMON can only be doing good!$"

Route117_PokemonDayCare_Text_YourMonHasGrownXLevels:
	.string "By level, your {STR_VAR_1} has\n"
	.string "grown by {STR_VAR_2}.$"

Route117_PokemonDayCare_Text_YourTeamIsFull:
	.string "Your POKéMON team is full.\n"
	.string "Make room, then come see me.$"

@ Unused
Route117_PokemonDayCare_Text_TakeBackWhichMon:
	.string "Which POKéMON will you take back?$"

Route117_PokemonDayCare_Text_ItWillCostX:
	.string "If you want your {STR_VAR_1} back,\n"
	.string "it will cost ¥{STR_VAR_2}.$"

Route117_PokemonDayCare_Text_HeresYourMon:
	.string "Perfect!\n"
	.string "Here's your POKéMON.$"

Route117_PokemonDayCare_Text_TookBackMon:
	.string "{PLAYER} took back {STR_VAR_1} from\n"
	.string "the DAY-CARE LADY.$"

Route117_PokemonDayCare_Text_YouHaveJustOneMon:
	.string "Oh? But you have just one\n"
	.string "POKéMON.\p"
	.string "Come back another time.$"

Route117_PokemonDayCare_Text_TakeYourMonBack:
	.string "Will you take your POKéMON back?$"

Route117_PokemonDayCare_Text_WhatWillYouBattleWith:
	.string "If you leave me that POKéMON,\n"
	.string "what will you battle with?\p"
	.string "Come back another time.$"

Text_EggHatchHuh:
	.string "Huh?$"

Route117_PokemonDayCare_Text_YoullBeLeftWithJustOne:
	.string "Huh?\n"
	.string "Now, now.\p"
	.string "If you leave that POKéMON with\n"
	.string "me, you'll be left with just one.\p"
	.string "You will be better off if you catch\n"
	.string "some more, I dare say.$"

@ Project Jade (G19-i): A Hot Delivery (src/jade_quest_npcs.c, flow 85). With 4 badges and a Pokémon left here once,
@ 200 steps later he waits outside the fence (Route117_EventScript_TryMoveDayCareMan) and asks for a Pokémon with
@ Magma Armor or Flame Body. He keeps it for good and gives the Incubator; from then on he keeps up to 4 eggs warm
@ (the player's, or one he found), 1000 for each hatched Pokémon taken home. He is the quest's giver: the log takes
@ it when a talk with him ends while it is open.
Route117_EventScript_JadeHotDelivery::
	specialvar VAR_RESULT, JadeDaycare_HotDeliveryState
	goto_if_eq VAR_RESULT, HOT_DELIVERY_REQUEST, Route117_EventScript_JadeWarmRequest
	goto_if_eq VAR_RESULT, HOT_DELIVERY_SERVICE, Route117_EventScript_JadeIncubatorService
	return

Route117_EventScript_JadeWarmRequest::
	quest_getstate QUEST_A_HOT_DELIVERY
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, Route117_EventScript_JadeWarmAsk
	msgbox Route117_Text_JadeWarmIntro, MSGBOX_DEFAULT
Route117_EventScript_JadeWarmAsk::
	msgbox Route117_Text_JadeWarmAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route117_EventScript_JadeWarmLater
	msgbox Route117_Text_JadeWarmWhich, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Route117_EventScript_JadeWarmLater
	specialvar VAR_RESULT, JadeDaycare_CheckWarmMon
	goto_if_eq VAR_RESULT, WARM_MON_EGG, Route117_EventScript_JadeWarmEgg
	goto_if_eq VAR_RESULT, WARM_MON_NO, Route117_EventScript_JadeWarmNo
	goto_if_eq VAR_RESULT, WARM_MON_LAST, Route117_EventScript_JadeWarmLast
	msgbox Route117_Text_JadeWarmConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route117_EventScript_JadeWarmLater
	specialvar VAR_0x8006, JadeDaycare_TakeWarmMon
	goto_if_eq VAR_0x8006, ITEM_NONE, Route117_EventScript_JadeWarmThanks
	bufferitemname STR_VAR_2, VAR_0x8006
	msgbox Route117_Text_JadeWarmHeldItem, MSGBOX_DEFAULT
Route117_EventScript_JadeWarmThanks::
	msgbox Route117_Text_JadeWarmThanks, MSGBOX_DEFAULT
	giveitem ITEM_INCUBATOR
	quest_complete QUEST_A_HOT_DELIVERY
	msgbox Route117_Text_JadeServiceIntro, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeWarmEgg::
	msgbox Route117_Text_JadeWarmEgg, MSGBOX_DEFAULT
	goto Route117_EventScript_JadeWarmLater
Route117_EventScript_JadeWarmNo::
	msgbox Route117_Text_JadeWarmNo, MSGBOX_DEFAULT
	goto Route117_EventScript_JadeWarmLater
Route117_EventScript_JadeWarmLast::
	msgbox Route117_Text_JadeWarmLast, MSGBOX_DEFAULT
Route117_EventScript_JadeWarmLater::
	msgbox Route117_Text_JadeWarmLater, MSGBOX_DEFAULT
	@ An egg waiting too: on to it. Otherwise the talk ends here.
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_EGG_WAITING, Route117_EventScript_JadeReturn
	release
	end

Route117_EventScript_JadeReturn::
	return

@ The incubator. An egg the Day-Care found is handled first (the vanilla talk, which offers the incubator); then a
@ hatched egg; then the menu, if there is an egg to leave or take back. Otherwise the vanilla talk goes on.
Route117_EventScript_JadeIncubatorService::
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_EGG_WAITING, Route117_EventScript_JadeReturn
	specialvar VAR_RESULT, JadeDaycare_IncubatorInfo
	goto_if_ne VAR_0x8006, 0, Route117_EventScript_JadeHatched
	goto_if_ne VAR_RESULT, 0, Route117_EventScript_JadeIncubatorMenu
	goto_if_eq VAR_0x8007, 0, Route117_EventScript_JadeReturn
Route117_EventScript_JadeIncubatorMenu::
	call_if_eq VAR_RESULT, 0, Route117_EventScript_JadeMenuMsgEmpty
	call_if_ne VAR_RESULT, 0, Route117_EventScript_JadeMenuMsgWarming
	dynmultichoice 0, 0, FALSE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, Route117_Text_JadeMenuLeave, Route117_Text_JadeMenuTakeBack, Route117_Text_JadeMenuNothing
	switch VAR_RESULT
	case 0, Route117_EventScript_JadeLeaveEgg
	case 1, Route117_EventScript_JadeTakeBack
	msgbox Route117_Text_JadeMenuBye, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeMenuMsgEmpty::
	message Route117_Text_JadeMenuEmpty
	waitmessage
	return

Route117_EventScript_JadeMenuMsgWarming::
	message Route117_Text_JadeMenuWarming
	waitmessage
	return

Route117_EventScript_JadeLeaveEgg::
	specialvar VAR_RESULT, JadeDaycare_IncubatorInfo
	goto_if_ge VAR_RESULT, JADE_INCUBATOR_SLOTS, Route117_EventScript_JadeIncubatorFull
	goto_if_eq VAR_0x8007, 0, Route117_EventScript_JadeNoEggs
	msgbox Route117_Text_JadeWhichEgg, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Route117_EventScript_JadeMenuEnd
	specialvar VAR_RESULT, JadeDaycare_LeaveEgg
	goto_if_eq VAR_RESULT, LEAVE_EGG_NOT_EGG, Route117_EventScript_JadeNotAnEgg
	goto_if_eq VAR_RESULT, LEAVE_EGG_FULL, Route117_EventScript_JadeIncubatorFull
	msgbox Route117_Text_JadeEggLeft, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeIncubatorFull::
	msgbox Route117_Text_JadeIncubatorFull, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeNoEggs::
	msgbox Route117_Text_JadeNoEggs, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeNotAnEgg::
	msgbox Route117_Text_JadeNotAnEgg, MSGBOX_DEFAULT
Route117_EventScript_JadeMenuEnd::
	release
	end

Route117_EventScript_JadeTakeBack::
	specialvar VAR_RESULT, JadeDaycare_IncubatorInfo
	goto_if_eq VAR_RESULT, 0, Route117_EventScript_JadeNothingToReturn
	@ One egg at a time: its share of the warming done, of 1000, rounded up to 50 (user, 2026-12-27).
	setvar VAR_0x8005, 0
	showmoneybox 0, 0
Route117_EventScript_JadeTakeBackNext::
	specialvar VAR_RESULT, JadeDaycare_NextUnhatched
	goto_if_ge VAR_RESULT, JADE_INCUBATOR_SLOTS, Route117_EventScript_JadeTakeBackDone
	call_if_eq VAR_0x8006, 0, Route117_EventScript_JadeAskFreeEgg
	call_if_ne VAR_0x8006, 0, Route117_EventScript_JadeAskPaidEgg
	goto_if_eq VAR_RESULT, NO, Route117_EventScript_JadeTakeBackSkip
	specialvar VAR_RESULT, JadeDaycare_TakeUnhatched
	goto_if_eq VAR_RESULT, RETURN_EGG_NO_ROOM, Route117_EventScript_JadeNoRoomToReturn
	goto_if_eq VAR_RESULT, RETURN_EGG_NO_MONEY, Route117_EventScript_JadeTakeBackNoMoney
	goto_if_ne VAR_RESULT, RETURN_EGG_DONE, Route117_EventScript_JadeTakeBackSkip
	call_if_ne VAR_0x8006, 0, Route117_EventScript_JadeTakeBackPaid
	msgbox Route117_Text_JadeEggReturned, MSGBOX_DEFAULT
Route117_EventScript_JadeTakeBackSkip::
	addvar VAR_0x8005, 1
	goto Route117_EventScript_JadeTakeBackNext

Route117_EventScript_JadeTakeBackNoMoney::
	msgbox Route117_Text_JadeTakeBackNoMoney, MSGBOX_DEFAULT
	goto Route117_EventScript_JadeTakeBackSkip

Route117_EventScript_JadeTakeBackDone::
	hidemoneybox
	msgbox Route117_Text_JadeMenuBye, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeAskFreeEgg::
	msgbox Route117_Text_JadeAskFreeEgg, MSGBOX_YESNO
	return

Route117_EventScript_JadeAskPaidEgg::
	msgbox Route117_Text_JadeAskPaidEgg, MSGBOX_YESNO
	return

Route117_EventScript_JadeTakeBackPaid::
	updatemoneybox
	playse SE_SHOP
	return

Route117_EventScript_JadeNothingToReturn::
	msgbox Route117_Text_JadeNothingToReturn, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeNoRoomToReturn::
	hidemoneybox
	msgbox Route117_Text_JadeNoRoomToReturn, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeHatched::
	showmoneybox 0, 0
	msgbox Route117_Text_JadeHatching, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route117_EventScript_JadeHatchLater
	checkmoney INCUBATOR_FEE
	goto_if_eq VAR_RESULT, FALSE, Route117_EventScript_JadeHatchNoMoney
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_eq VAR_RESULT, PARTY_SIZE, Route117_EventScript_JadeHatchNoRoom
	removemoney INCUBATOR_FEE
	updatemoneybox
	playse SE_SHOP
	msgbox Route117_Text_JadeHereItComes, MSGBOX_DEFAULT
	hidemoneybox
	specialvar VAR_RESULT, JadeDaycare_TakeHatched
	goto_if_eq VAR_RESULT, FALSE, Route117_EventScript_JadeMenuEnd
	special EggHatch
	specialvar VAR_RESULT, JadeDaycare_IncubatorInfo
	goto_if_ne VAR_0x8006, 0, Route117_EventScript_JadeHatched
	release
	end

Route117_EventScript_JadeHatchLater::
	hidemoneybox
	msgbox Route117_Text_JadeHatchLater, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeHatchNoMoney::
	hidemoneybox
	msgbox Route117_Text_JadeHatchNoMoney, MSGBOX_DEFAULT
	release
	end

Route117_EventScript_JadeHatchNoRoom::
	hidemoneybox
	msgbox Route117_Text_JadeHatchNoRoom, MSGBOX_DEFAULT
	release
	end

@ The egg the Day-Care found: into the incubator instead, if he has one going and room in it.
Route117_EventScript_JadeOfferIncubateEgg::
	specialvar VAR_RESULT, JadeDaycare_HotDeliveryState
	goto_if_ne VAR_RESULT, HOT_DELIVERY_SERVICE, Route117_EventScript_JadeReturn
	specialvar VAR_RESULT, JadeDaycare_IncubatorInfo
	goto_if_ge VAR_RESULT, JADE_INCUBATOR_SLOTS, Route117_EventScript_JadeReturn
	msgbox Route117_Text_JadeIncubateFoundEgg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route117_EventScript_JadeReturn
	specialvar VAR_RESULT, JadeDaycare_IncubateDaycareEgg
	goto_if_eq VAR_RESULT, FALSE, Route117_EventScript_JadeReturn
	msgbox Route117_Text_JadeFoundEggIncubated, MSGBOX_DEFAULT
	release
	end

Route117_Text_JadeWarmIntro:
	.string "Ah, {PLAYER}! Just the TRAINER I was\n"
	.string "hoping to see.\p"
	.string "We don't only raise POKéMON here,\n"
	.string "you know. We keep our customers'\l"
	.string "EGGS warm, too.\p"
	.string "But these old bones just aren't as\n"
	.string "warm as they used to be…\p"
	.string "What we need is a POKéMON with\n"
	.string "MAGMA ARMOR or FLAME BODY.\p"
	.string "One of those would keep the EGGS\n"
	.string "nice and toasty!\p"
	.string "If you could bring one to live with\n"
	.string "us, I'd make it worth your while.$"

Route117_Text_JadeWarmAsk:
	.string "Do you have a POKéMON like that\n"
	.string "with you?$"

Route117_Text_JadeWarmWhich:
	.string "Let's have a look, then!$"

Route117_Text_JadeWarmLater:
	.string "No hurry. Bring one by when you can.\p"
	.string "A POKéMON with MAGMA ARMOR or\n"
	.string "FLAME BODY, remember!$"

Route117_Text_JadeWarmEgg:
	.string "Ho ho, that's an EGG!\n"
	.string "It needs warming itself!$"

Route117_Text_JadeWarmNo:
	.string "Hmm… {STR_VAR_1} doesn't feel any\n"
	.string "warmer than I do.$"

Route117_Text_JadeWarmLast:
	.string "But {STR_VAR_1} is the only one\n"
	.string "keeping you safe out there!\p"
	.string "I couldn't take it from you.$"

Route117_Text_JadeWarmConfirm:
	.string "Oh my, {STR_VAR_1} is as warm as\n"
	.string "a hearth!\p"
	.string "It would live here at the DAY-CARE\n"
	.string "for good, looking after the EGGS.\p"
	.string "Will you let {STR_VAR_1} stay\n"
	.string "with us?$"

Route117_Text_JadeWarmHeldItem:
	.string "{STR_VAR_1} was holding\n"
	.string "{STR_VAR_2}. I've put it in your BAG.$"

Route117_Text_JadeWarmThanks:
	.string "Thank you kindly!\n"
	.string "{STR_VAR_1} will be happy here.\p"
	.string "This is for you. It keeps your EGGS\n"
	.string "as warm as FLAME BODY would!$"

Route117_Text_JadeServiceIntro:
	.string "And there's more! Now I can keep up\n"
	.string "to four of your EGGS warm, too.\p"
	.string "Leave your EGGS with me, and they'll\n"
	.string "hatch while you're out on your journey.\p"
	.string "It's ¥1,000 for each one when you\n"
	.string "come to take the POKéMON home.\p"
	.string "Want an EGG back before it hatches?\n"
	.string "You pay for the warming it's had.$"

Route117_Text_JadeMenuEmpty:
	.string "My incubator's nice and warm.\n"
	.string "What can I do for you?$"

Route117_Text_JadeMenuWarming:
	.string "{STR_VAR_1} of your EGGS are warming.\n"
	.string "What can I do for you?$"

Route117_Text_JadeMenuLeave:
	.string "LEAVE AN EGG$"

Route117_Text_JadeMenuTakeBack:
	.string "TAKE EGGS BACK$"

Route117_Text_JadeMenuNothing:
	.string "NOTHING$"

Route117_Text_JadeMenuBye:
	.string "Come by any time!$"

Route117_Text_JadeWhichEgg:
	.string "Which EGG shall I keep warm?$"

Route117_Text_JadeNotAnEgg:
	.string "That's not an EGG, my friend!$"

Route117_Text_JadeNoEggs:
	.string "You don't have any EGGS with you.$"

Route117_Text_JadeIncubatorFull:
	.string "My incubator's full up. Four EGGS\n"
	.string "is all it can hold.$"

Route117_Text_JadeEggLeft:
	.string "I'll keep it nice and warm.\p"
	.string "Come back when it's hatched.\n"
	.string "It's ¥1,000 when you take it home.$"

Route117_Text_JadeAskFreeEgg:
	.string "This EGG hasn't warmed up yet.\n"
	.string "It goes back free. Take it?$"

Route117_Text_JadeAskPaidEgg:
	.string "This EGG is {STR_VAR_2}% warmed.\n"
	.string "That's ¥{STR_VAR_1}. Take it back?$"

Route117_Text_JadeEggReturned:
	.string "Here you are, one EGG.$"

Route117_Text_JadeTakeBackNoMoney:
	.string "Oh dear, you're short on money.\n"
	.string "I'll keep that one warm.$"

Route117_Text_JadeNothingToReturn:
	.string "All your EGGS have hatched!\n"
	.string "Nothing left to give back.$"

Route117_Text_JadeNoRoomToReturn:
	.string "You've no room in your party for\n"
	.string "an EGG. Come back when you have.$"

Route117_Text_JadeHatching:
	.string "Ah, {PLAYER}! One of the EGGS in\n"
	.string "my incubator is hatching!\p"
	.string "That's ¥1,000 for keeping it warm.\n"
	.string "Will you take it home?$"

Route117_Text_JadeHereItComes:
	.string "Thank you! Here it comes!$"

Route117_Text_JadeHatchLater:
	.string "Very well. I'll keep it warm for you.$"

Route117_Text_JadeHatchNoMoney:
	.string "Oh dear, you're short on money.\n"
	.string "I'll keep it warm until you're not.$"

Route117_Text_JadeHatchNoRoom:
	.string "You've no room in your party for it.\n"
	.string "Come back when you've made room.$"

Route117_Text_JadeIncubateFoundEgg:
	.string "Or shall I put it in my incubator\n"
	.string "for you? You can take it home once\l"
	.string "it's hatched, for ¥1,000.$"

Route117_Text_JadeFoundEggIncubated:
	.string "Into the incubator it goes!\n"
	.string "I'll let you know when it hatches.$"

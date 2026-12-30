@ Project Jade G30: the surf race off Slateport's beach (src/jade_surf_race.c, flows/100-surf-race.md).
@ The organiser stands at the beach's southern tip (Route 109, 18,23): the rules once, then a menu (G30-j). Prizes are handed out
@ back on the beach (G30-i). Fee 500; prizes: 1st a PP Up, Rare Candy or Exp. Candy XL,
@ 2nd a Big Pearl, 3rd a Pearl. Wins (VAR_JADE_SURF_RACE_WINS) 1, 3 and 10 give a Mystic Water, a Choice Scarf and 3 Lucky Eggs
@ (the quests QUEST_SURF_RACE_1/3/10, shown once a race has been run: FLAG_JADE_SURF_RACE_TRIED).

	.set JADE_SURF_RACE_FEE, 500

JadeSurfRace_EventScript_Organiser::
	lock
	faceplayer
	special JadeSurfRace_CanEnter
	goto_if_eq VAR_RESULT, 1, JadeSurfRace_EventScript_NoBadge
	goto_if_eq VAR_RESULT, 2, JadeSurfRace_EventScript_NoSurfer
	goto_if_set FLAG_JADE_SURF_RACE_RULES, JadeSurfRace_EventScript_Welcome
	@ the rules, once (G30-j); after that HOW IT WORKS? tells them again
	msgbox JadeSurfRace_Text_Intro, MSGBOX_DEFAULT
	call JadeSurfRace_EventScript_Rules
	setflag FLAG_JADE_SURF_RACE_RULES
	goto JadeSurfRace_EventScript_Menu

JadeSurfRace_EventScript_Welcome:
	msgbox JadeSurfRace_Text_Welcome, MSGBOX_DEFAULT
JadeSurfRace_EventScript_Menu:
	message JadeSurfRace_Text_WhatWillItBe
	waitmessage
	dynmultichoice 0, 0, FALSE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeSurfRace_Text_MenuRace, JadeSurfRace_Text_MenuHow, JadeSurfRace_Text_MenuAttempts, JadeSurfRace_Text_MenuExit
	switch VAR_RESULT
	case 0, JadeSurfRace_EventScript_Ask
	case 1, JadeSurfRace_EventScript_How
	case 2, JadeSurfRace_EventScript_Attempts
	goto JadeSurfRace_EventScript_DeclinedNoBox

JadeSurfRace_EventScript_How:
	call JadeSurfRace_EventScript_Rules
	goto JadeSurfRace_EventScript_Menu

JadeSurfRace_EventScript_Rules:
	msgbox JadeSurfRace_Text_Rules, MSGBOX_DEFAULT
	return

JadeSurfRace_EventScript_Attempts:
	closemessage
	special JadeSurfRace_ShowRecords
	waitstate
	goto JadeSurfRace_EventScript_Menu

JadeSurfRace_EventScript_Ask:
	showmoneybox 0, 0
	msgbox JadeSurfRace_Text_Enter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeSurfRace_EventScript_Declined
	checkmoney JADE_SURF_RACE_FEE
	goto_if_eq VAR_RESULT, FALSE, JadeSurfRace_EventScript_NoMoney
	msgbox JadeSurfRace_Text_WhichMon, MSGBOX_DEFAULT
	hidemoneybox
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, JadeSurfRace_EventScript_DeclinedNoBox
	special JadeSurfRace_CheckChosenMon
	goto_if_eq VAR_RESULT, FALSE, JadeSurfRace_EventScript_CantSurf
	removemoney JADE_SURF_RACE_FEE
	playse SE_SHOP
	special JadeSurfRace_BufferStartSlot
	switch VAR_RESULT
	case 0, JadeSurfRace_EventScript_LineUpInside
	case 1, JadeSurfRace_EventScript_LineUpMiddle
	msgbox JadeSurfRace_Text_LineUpOutside, MSGBOX_DEFAULT
	goto JadeSurfRace_EventScript_Go
JadeSurfRace_EventScript_LineUpInside:
	msgbox JadeSurfRace_Text_LineUpInside, MSGBOX_DEFAULT
	goto JadeSurfRace_EventScript_Go
JadeSurfRace_EventScript_LineUpMiddle:
	msgbox JadeSurfRace_Text_LineUpMiddle, MSGBOX_DEFAULT
JadeSurfRace_EventScript_Go:
	closemessage
	special JadeSurfRace_Prepare
	waitstate
	end

JadeSurfRace_EventScript_NoBadge:
	msgbox JadeSurfRace_Text_NoBadge, MSGBOX_DEFAULT
	release
	end

JadeSurfRace_EventScript_NoSurfer:
	msgbox JadeSurfRace_Text_NoSurfer, MSGBOX_DEFAULT
	release
	end

JadeSurfRace_EventScript_NoMoney:
	msgbox JadeSurfRace_Text_NoMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

JadeSurfRace_EventScript_Declined:
	hidemoneybox
JadeSurfRace_EventScript_DeclinedNoBox:
	msgbox JadeSurfRace_Text_Declined, MSGBOX_DEFAULT
	release
	end

JadeSurfRace_EventScript_CantSurf:
	msgbox JadeSurfRace_Text_CantSurf, MSGBOX_DEFAULT
	goto JadeSurfRace_EventScript_Ask

@ START during the race
JadeSurfRace_EventScript_GiveUp::
	lockall
	msgbox JadeSurfRace_Text_GiveUp, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, JadeSurfRace_EventScript_GiveUpNo
	special JadeSurfRace_GiveUp
JadeSurfRace_EventScript_GiveUpNo:
	releaseall
	end

@ Over the line (VAR_RESULT = place), or out of the race (VAR_RESULT = 0): the result on the water, then back to the beach
JadeSurfRace_EventScript_Finish::
	lockall
	special JadeSurfRace_RecordFinish
	goto_if_eq VAR_RESULT, 0, JadeSurfRace_EventScript_Out
	goto_if_eq VAR_RESULT, 1, JadeSurfRace_EventScript_FinishedFirst
	msgbox JadeSurfRace_Text_Finished, MSGBOX_DEFAULT
	goto JadeSurfRace_EventScript_BackToBeach
JadeSurfRace_EventScript_FinishedFirst:
	playfanfare MUS_OBTAIN_SYMBOL
	msgbox JadeSurfRace_Text_FinishedFirst, MSGBOX_DEFAULT
	waitfanfare
	goto JadeSurfRace_EventScript_BackToBeach
JadeSurfRace_EventScript_Out:
	msgbox JadeSurfRace_Text_Out, MSGBOX_DEFAULT
JadeSurfRace_EventScript_BackToBeach:
	closemessage
	special JadeSurfRace_ReturnToBeach
	waitstate
	end

@ Back on the beach in front of the organiser (src/jade_surf_race.c FieldCB_SurfRaceReturn): the prizes (G30-i)
JadeSurfRace_EventScript_Prize::
	lockall
	special JadeSurfRace_LoadPrize
	goto_if_eq VAR_RESULT, 0, JadeSurfRace_EventScript_PrizeOut
	goto_if_eq VAR_RESULT, 1, JadeSurfRace_EventScript_PrizeWon
	goto_if_eq VAR_0x8004, ITEM_NONE, JadeSurfRace_EventScript_NoPrize
	msgbox JadeSurfRace_Text_Placed, MSGBOX_DEFAULT
	giveitem VAR_0x8004
	goto JadeSurfRace_EventScript_PrizeDone

JadeSurfRace_EventScript_PrizeWon:
	msgbox JadeSurfRace_Text_Won, MSGBOX_DEFAULT
	giveitem VAR_0x8004
	goto_if_eq VAR_0x8005, 1, JadeSurfRace_EventScript_FirstWin
	goto_if_eq VAR_0x8005, 3, JadeSurfRace_EventScript_ThirdWin
	goto_if_eq VAR_0x8005, 10, JadeSurfRace_EventScript_TenthWin
	goto JadeSurfRace_EventScript_PrizeDone

JadeSurfRace_EventScript_FirstWin:
	msgbox JadeSurfRace_Text_FirstWin, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
	goto JadeSurfRace_EventScript_PrizeDone

JadeSurfRace_EventScript_ThirdWin:
	msgbox JadeSurfRace_Text_ThirdWin, MSGBOX_DEFAULT
	giveitem ITEM_CHOICE_SCARF
	goto JadeSurfRace_EventScript_PrizeDone

JadeSurfRace_EventScript_TenthWin:
	msgbox JadeSurfRace_Text_TenthWin, MSGBOX_DEFAULT
	giveitem ITEM_LUCKY_EGG, 3
	goto JadeSurfRace_EventScript_PrizeDone

JadeSurfRace_EventScript_NoPrize:
	msgbox JadeSurfRace_Text_NoPrize, MSGBOX_DEFAULT
	goto JadeSurfRace_EventScript_PrizeDone

JadeSurfRace_EventScript_PrizeOut:
	msgbox JadeSurfRace_Text_PrizeOut, MSGBOX_DEFAULT
JadeSurfRace_EventScript_PrizeDone:
	releaseall
	end

JadeSurfRace_Text_Intro:
	.string "Ahoy! I run the SURF RACE.\n"
	.string "Here's how it works!$"

JadeSurfRace_Text_Rules:
	.string "Six riders start off this beach and\n"
	.string "swim down past the WEST ISLE, then\l"
	.string "along ROUTE 108 to the TURN BUOY.\p"
	.string "Then it's back past the rocks and\n"
	.string "home to this beach.\p"
	.string "Swim past every buoy in order, near\n"
	.string "or far, you don't have to touch it.\l"
	.string "The next one flashes, and the arrow\l"
	.string "at the top shows which way it is.\p"
	.string "The other riders' POKéMON are as\n"
	.string "strong as the next GYM's, so it's\l"
	.string "a fair race at any time.\p"
	.string "Where you start depends on your last\n"
	.string "race. Win, and you get the inside\l"
	.string "line on the far left next time!\p"
	.string "The top three get a prize from me\n"
	.string "back here on the beach, and the\l"
	.string "winner a special one.$"

JadeSurfRace_Text_Welcome:
	.string "Ahoy, {PLAYER}! Back for the waves?$"

JadeSurfRace_Text_WhatWillItBe:
	.string "What'll it be?$"

JadeSurfRace_Text_MenuRace:
	.string "Participate$"

JadeSurfRace_Text_MenuHow:
	.string "How it works?$"

JadeSurfRace_Text_MenuAttempts:
	.string "Attempts$"

JadeSurfRace_Text_MenuExit:
	.string "Exit$"

JadeSurfRace_Text_Enter:
	.string "Want to race? It's ¥500 to enter.$"

JadeSurfRace_Text_WhichMon:
	.string "Which POKéMON will you ride?$"

JadeSurfRace_Text_CantSurf:
	.string "{STR_VAR_1} can't SURF!\n"
	.string "Pick a POKéMON that can.$"

JadeSurfRace_Text_LineUpMiddle:
	.string "Paid up! It's your first race, so\n"
	.string "you start in the middle.\p"
	.string "Follow the arrow at the top.\n"
	.string "START gives up.$"

JadeSurfRace_Text_LineUpInside:
	.string "Paid up! You did well last time,\n"
	.string "so you start on the left: slot {STR_VAR_2}.\p"
	.string "Follow the arrow at the top.\n"
	.string "START gives up.$"

JadeSurfRace_Text_LineUpOutside:
	.string "Paid up! After last time you start\n"
	.string "on the right: slot {STR_VAR_2}.\p"
	.string "Follow the arrow at the top.\n"
	.string "START gives up.$"

JadeSurfRace_Text_NoBadge:
	.string "Ahoy! I run the SURF RACE.\p"
	.string "Come back once you can SURF in the\n"
	.string "open sea, young one!$"

JadeSurfRace_Text_NoSurfer:
	.string "Ahoy! I run the SURF RACE.\p"
	.string "But you'll need a POKéMON that can\n"
	.string "SURF to ride in it!$"

JadeSurfRace_Text_NoMoney:
	.string "You're short of the ¥500!$"

JadeSurfRace_Text_Declined:
	.string "Come back any time!$"

JadeSurfRace_Text_GiveUp:
	.string "Give up the race?$"

JadeSurfRace_Text_FinishedFirst:
	.string "{PLAYER} finished 1st in {STR_VAR_2}!\n"
	.string "The winner of the SURF RACE!$"

JadeSurfRace_Text_Finished:
	.string "{PLAYER} finished {STR_VAR_1}\n"
	.string "in {STR_VAR_2}!$"

JadeSurfRace_Text_Out:
	.string "{PLAYER} is out of the race.$"

JadeSurfRace_Text_Won:
	.string "What a race! 1st in {STR_VAR_2}!\n"
	.string "Here's the winner's prize!$"

JadeSurfRace_Text_Placed:
	.string "Welcome back! {STR_VAR_1} in {STR_VAR_2}.\n"
	.string "Here's your prize!$"

JadeSurfRace_Text_NoPrize:
	.string "Welcome back! {STR_VAR_1} in {STR_VAR_2}.\n"
	.string "Better luck next time!$"

JadeSurfRace_Text_PrizeOut:
	.string "No luck out there? Come and race\n"
	.string "again any time!$"

JadeSurfRace_Text_FirstWin:
	.string "Your first win! Take this too.$"

JadeSurfRace_Text_ThirdWin:
	.string "That's three wins! You've earned\n"
	.string "this.$"

JadeSurfRace_Text_TenthWin:
	.string "Ten wins! You're the champion of\n"
	.string "these waters. These are yours!$"

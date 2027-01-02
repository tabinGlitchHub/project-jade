@ Project Jade G30: the surf race off Slateport's beach (src/jade_surf_race.c, flows/100-surf-race.md).
@ The organiser stands at the beach's southern tip (Route 109, 18,23): the rules once, then a menu (G30-j). Prizes are handed out
@ back on the beach (G30-i). Fee 500; prizes: 1st a PP Up, Rare Candy or Exp. Candy XL,
@ 2nd a Big Pearl, 3rd a Pearl. Wins (VAR_JADE_SURF_RACE_WINS) 1, 3 and 10 give a Mystic Water, a Choice Scarf and 3 Lucky Eggs
@ (the quests QUEST_SURF_RACE_1/3/10, shown once a race has been run: FLAG_JADE_SURF_RACE_TRIED).
@ A7 (user, 2027-01-01): the 1st-place item once a day (FLAG_DAILY_JADE_SURF_RACE_PRIZE; later wins that day ¥5,000), and the
@ Scarf and the Lucky Eggs wait at the organiser until the player holds 6 and 8 Badges (JadeSurfRace_CheckMilestone).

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
	setvar VAR_0x8006, FALSE
	call JadeSurfRace_EventScript_Milestones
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
	goto_if_eq VAR_0x8004, ITEM_NONE, JadeSurfRace_EventScript_WonMoney
	msgbox JadeSurfRace_Text_Won, MSGBOX_DEFAULT
	giveitem VAR_0x8004
	goto JadeSurfRace_EventScript_AfterWin

@ A7: today's item prize is gone, money instead
JadeSurfRace_EventScript_WonMoney:
	msgbox JadeSurfRace_Text_WonMoney, MSGBOX_DEFAULT
	addmoney 5000
	playse SE_SHOP
	waitse
JadeSurfRace_EventScript_AfterWin:
	goto_if_eq VAR_0x8005, 1, JadeSurfRace_EventScript_FirstWin
	setvar VAR_0x8006, TRUE
	call JadeSurfRace_EventScript_Milestones
	goto JadeSurfRace_EventScript_PrizeDone

JadeSurfRace_EventScript_FirstWin:
	msgbox JadeSurfRace_Text_FirstWin, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
	goto JadeSurfRace_EventScript_PrizeDone

@ A7: the milestone prizes, handed over once the Badges are there. VAR_0x8006 TRUE (right after a win): a prize still waiting
@ for Badges is announced on the win that earns it (the 3rd or 10th, VAR_0x8005), not on every talk.
JadeSurfRace_EventScript_Milestones:
	special JadeSurfRace_CheckMilestone
	switch VAR_RESULT
	case 1, JadeSurfRace_EventScript_GiveScarf
	case 2, JadeSurfRace_EventScript_GiveEggs
	case 3, JadeSurfRace_EventScript_ScarfWaits
	case 4, JadeSurfRace_EventScript_EggsWaits
	return

JadeSurfRace_EventScript_GiveScarf:
	msgbox JadeSurfRace_Text_ThirdWin, MSGBOX_DEFAULT
	giveitem ITEM_CHOICE_SCARF
	goto_if_eq VAR_RESULT, FALSE, JadeSurfRace_EventScript_MilestonesEnd
	quest_complete QUEST_SURF_RACE_3
	goto JadeSurfRace_EventScript_Milestones

JadeSurfRace_EventScript_GiveEggs:
	msgbox JadeSurfRace_Text_TenthWin, MSGBOX_DEFAULT
	giveitem ITEM_LUCKY_EGG, 3
	goto_if_eq VAR_RESULT, FALSE, JadeSurfRace_EventScript_MilestonesEnd
	quest_complete QUEST_SURF_RACE_10
	return

JadeSurfRace_EventScript_ScarfWaits:
	goto_if_eq VAR_0x8006, FALSE, JadeSurfRace_EventScript_MilestonesEnd
	goto_if_ne VAR_0x8005, 3, JadeSurfRace_EventScript_MilestonesEnd
	msgbox JadeSurfRace_Text_ScarfWaits, MSGBOX_DEFAULT
	return

JadeSurfRace_EventScript_EggsWaits:
	goto_if_eq VAR_0x8006, FALSE, JadeSurfRace_EventScript_MilestonesEnd
	goto_if_ne VAR_0x8005, 10, JadeSurfRace_EventScript_MilestonesEnd
	msgbox JadeSurfRace_Text_EggsWaits, MSGBOX_DEFAULT
JadeSurfRace_EventScript_MilestonesEnd:
	return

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
	.string "Three wins, and the BADGES to go\n"
	.string "with them! You've earned this.$"

JadeSurfRace_Text_TenthWin:
	.string "Ten wins, and all eight BADGES!\n"
	.string "You're the champion of these waters.\p"
	.string "These are yours!$"

JadeSurfRace_Text_WonMoney:
	.string "1st again, in {STR_VAR_2}! Today's\n"
	.string "big prize is already gone, so here's\l"
	.string "¥5,000 instead. Come back tomorrow!$"

JadeSurfRace_Text_ScarfWaits:
	.string "That's three wins! I've a CHOICE\n"
	.string "SCARF for you, but it's a prize for\l"
	.string "a seasoned TRAINER.\p"
	.string "Come back when you hold six GYM\n"
	.string "BADGES, and it's yours.$"

JadeSurfRace_Text_EggsWaits:
	.string "Ten wins! The champion's prize is\n"
	.string "waiting for you: three LUCKY EGGS.\p"
	.string "I hand them only to a TRAINER with\n"
	.string "all eight BADGES. Come back then!$"

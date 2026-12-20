@ Project Jade (goal 15): the move tutors. Written by `py jade/tools/jade.py tutors apply` from jade/input/tutor.json.
@ Do not edit by hand. Each tutor has a talk script, a scrolling menu of their moves with prices, and a script per
@ move: a money check, the `move_tutor` macro (it picks the Pokémon and teaches the move) and the payment.
@ make_tutors.py scans the move_tutor lines below, so the build lets exactly the species that can learn a move be taught it.

JadeTutor_Text_WhichMon:
	.string "Which POKéMON should learn it?$"

JadeTutor_Text_Taught:
	.string "There. It's all yours.$"

JadeTutor_Text_NotEnoughMoney:
	.string "You don't have enough money for that.$"

JadeTutor_Text_Cancel:
	.string "CANCEL$"

@ ---- Tutor 1 (RustboroCity_House1), 14 moves

JadeTutor1_Text_Intro:
	.string "Hey, kid! I've picked up a few moves out on the trail.\pI'll show them to your POKéMON for a small fee.\nInterested?$"

JadeTutor1_Text_Bye:
	.string "Take care out there.$"

JadeTutor1_Text_Entry0:
	.string "KNOCK OFF  ¥3,000$"

JadeTutor1_Text_Offer0:
	.string "I can teach KNOCK OFF for ¥3,000.\nShall I?$"

JadeTutor1_Text_Entry1:
	.string "COUNTER  ¥2,000$"

JadeTutor1_Text_Offer1:
	.string "I can teach COUNTER for ¥2,000.\nShall I?$"

JadeTutor1_Text_Entry2:
	.string "ROCK SLIDE  ¥3,000$"

JadeTutor1_Text_Offer2:
	.string "I can teach ROCK SLIDE for ¥3,000.\nShall I?$"

JadeTutor1_Text_Entry3:
	.string "METAL CLAW  ¥2,000$"

JadeTutor1_Text_Offer3:
	.string "I can teach METAL CLAW for ¥2,000.\nShall I?$"

JadeTutor1_Text_Entry4:
	.string "ANCIENT POWER  ¥3,000$"

JadeTutor1_Text_Offer4:
	.string "I can teach ANCIENT POWER for ¥3,000.\nShall I?$"

JadeTutor1_Text_Entry5:
	.string "CHARGE BEAM  ¥2,000$"

JadeTutor1_Text_Offer5:
	.string "I can teach CHARGE BEAM for ¥2,000.\nShall I?$"

JadeTutor1_Text_Entry6:
	.string "OMINOUS WIND  ¥3,000$"

JadeTutor1_Text_Offer6:
	.string "I can teach OMINOUS WIND for ¥3,000.\nShall I?$"

JadeTutor1_Text_Entry7:
	.string "TWISTER  ¥2,000$"

JadeTutor1_Text_Offer7:
	.string "I can teach TWISTER for ¥2,000.\nShall I?$"

JadeTutor1_Text_Entry8:
	.string "PSYCH UP  ¥2,500$"

JadeTutor1_Text_Offer8:
	.string "I can teach PSYCH UP for ¥2,500.\nShall I?$"

JadeTutor1_Text_Entry9:
	.string "ENDURE  ¥2,500$"

JadeTutor1_Text_Offer9:
	.string "I can teach ENDURE for ¥2,500.\nShall I?$"

JadeTutor1_Text_Entry10:
	.string "SUBSTITUTE  ¥2,500$"

JadeTutor1_Text_Offer10:
	.string "I can teach SUBSTITUTE for ¥2,500.\nShall I?$"

JadeTutor1_Text_Entry11:
	.string "STEALTH ROCK  ¥2,500$"

JadeTutor1_Text_Offer11:
	.string "I can teach STEALTH ROCK for ¥2,500.\nShall I?$"

JadeTutor1_Text_Entry12:
	.string "HEADBUTT  ¥3,000$"

JadeTutor1_Text_Offer12:
	.string "I can teach HEADBUTT for ¥3,000.\nShall I?$"

JadeTutor1_Text_Entry13:
	.string "EARTH POWER  ¥4,000$"

JadeTutor1_Text_Offer13:
	.string "I can teach EARTH POWER for ¥4,000.\nShall I?$"

JadeTutor1_EventScript_Talk::
	lock
	faceplayer
	msgbox JadeTutor1_Text_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTutor1_EventScript_Done
	showmoneybox 0, 0
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Menu::
	dynmultipush JadeTutor1_Text_Entry0, 0
	dynmultipush JadeTutor1_Text_Entry1, 1
	dynmultipush JadeTutor1_Text_Entry2, 2
	dynmultipush JadeTutor1_Text_Entry3, 3
	dynmultipush JadeTutor1_Text_Entry4, 4
	dynmultipush JadeTutor1_Text_Entry5, 5
	dynmultipush JadeTutor1_Text_Entry6, 6
	dynmultipush JadeTutor1_Text_Entry7, 7
	dynmultipush JadeTutor1_Text_Entry8, 8
	dynmultipush JadeTutor1_Text_Entry9, 9
	dynmultipush JadeTutor1_Text_Entry10, 10
	dynmultipush JadeTutor1_Text_Entry11, 11
	dynmultipush JadeTutor1_Text_Entry12, 12
	dynmultipush JadeTutor1_Text_Entry13, 13
	dynmultipush JadeTutor_Text_Cancel, 14
	dynmultistack 12, 0, FALSE, 7, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, JadeTutor1_EventScript_Move0
	case 1, JadeTutor1_EventScript_Move1
	case 2, JadeTutor1_EventScript_Move2
	case 3, JadeTutor1_EventScript_Move3
	case 4, JadeTutor1_EventScript_Move4
	case 5, JadeTutor1_EventScript_Move5
	case 6, JadeTutor1_EventScript_Move6
	case 7, JadeTutor1_EventScript_Move7
	case 8, JadeTutor1_EventScript_Move8
	case 9, JadeTutor1_EventScript_Move9
	case 10, JadeTutor1_EventScript_Move10
	case 11, JadeTutor1_EventScript_Move11
	case 12, JadeTutor1_EventScript_Move12
	case 13, JadeTutor1_EventScript_Move13
	goto JadeTutor1_EventScript_Done

JadeTutor1_EventScript_Done::
	hidemoneybox
	msgbox JadeTutor1_Text_Bye, MSGBOX_DEFAULT
	release
	end

JadeTutor1_EventScript_NoMoney::
	msgbox JadeTutor_Text_NotEnoughMoney, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move0::
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_KNOCK_OFF, JadeTutor1_Text_Offer0, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught0

JadeTutor1_EventScript_Taught0::
	removemoney 3000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move1::
	checkmoney 2000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_COUNTER, JadeTutor1_Text_Offer1, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught1

JadeTutor1_EventScript_Taught1::
	removemoney 2000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move2::
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_ROCK_SLIDE, JadeTutor1_Text_Offer2, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught2

JadeTutor1_EventScript_Taught2::
	removemoney 3000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move3::
	checkmoney 2000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_METAL_CLAW, JadeTutor1_Text_Offer3, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught3

JadeTutor1_EventScript_Taught3::
	removemoney 2000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move4::
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_ANCIENT_POWER, JadeTutor1_Text_Offer4, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught4

JadeTutor1_EventScript_Taught4::
	removemoney 3000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move5::
	checkmoney 2000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_CHARGE_BEAM, JadeTutor1_Text_Offer5, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught5

JadeTutor1_EventScript_Taught5::
	removemoney 2000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move6::
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_OMINOUS_WIND, JadeTutor1_Text_Offer6, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught6

JadeTutor1_EventScript_Taught6::
	removemoney 3000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move7::
	checkmoney 2000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_TWISTER, JadeTutor1_Text_Offer7, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught7

JadeTutor1_EventScript_Taught7::
	removemoney 2000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move8::
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_PSYCH_UP, JadeTutor1_Text_Offer8, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught8

JadeTutor1_EventScript_Taught8::
	removemoney 2500
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move9::
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_ENDURE, JadeTutor1_Text_Offer9, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught9

JadeTutor1_EventScript_Taught9::
	removemoney 2500
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move10::
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_SUBSTITUTE, JadeTutor1_Text_Offer10, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught10

JadeTutor1_EventScript_Taught10::
	removemoney 2500
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move11::
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_STEALTH_ROCK, JadeTutor1_Text_Offer11, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught11

JadeTutor1_EventScript_Taught11::
	removemoney 2500
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move12::
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_HEADBUTT, JadeTutor1_Text_Offer12, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught12

JadeTutor1_EventScript_Taught12::
	removemoney 3000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

JadeTutor1_EventScript_Move13::
	checkmoney 4000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor1_EventScript_NoMoney
	move_tutor MOVE_EARTH_POWER, JadeTutor1_Text_Offer13, JadeTutor_Text_WhichMon, JadeTutor1_EventScript_Menu, JadeTutor1_EventScript_Taught13

JadeTutor1_EventScript_Taught13::
	removemoney 4000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor1_EventScript_Menu

@ ---- Tutor 2 (MauvilleCity_House2), 14 moves

JadeTutor2_Text_Intro:
	.string "Hmph. I teach strikes, the kind that\nget remembered.\pA fee, of course. Discipline costs.\nShall we?$"

JadeTutor2_Text_Bye:
	.string "Train hard.$"

JadeTutor2_Text_Entry0:
	.string "DRAIN PUNCH  ¥9,000$"

JadeTutor2_Text_Offer0:
	.string "I can teach DRAIN PUNCH for ¥9,000.\nShall I?$"

JadeTutor2_Text_Entry1:
	.string "SUCKER PUNCH  ¥9,000$"

JadeTutor2_Text_Offer1:
	.string "I can teach SUCKER PUNCH for ¥9,000.\nShall I?$"

JadeTutor2_Text_Entry2:
	.string "BULLET PUNCH  ¥9,000$"

JadeTutor2_Text_Offer2:
	.string "I can teach BULLET PUNCH for ¥9,000.\nShall I?$"

JadeTutor2_Text_Entry3:
	.string "SHADOW PUNCH  ¥7,000$"

JadeTutor2_Text_Offer3:
	.string "I can teach SHADOW PUNCH for ¥7,000.\nShall I?$"

JadeTutor2_Text_Entry4:
	.string "DYNAMIC PUNCH  ¥9,000$"

JadeTutor2_Text_Offer4:
	.string "I can teach DYNAMIC PUNCH for ¥9,000.\nShall I?$"

JadeTutor2_Text_Entry5:
	.string "MEGA PUNCH  ¥5,000$"

JadeTutor2_Text_Offer5:
	.string "I can teach MEGA PUNCH for ¥5,000.\nShall I?$"

JadeTutor2_Text_Entry6:
	.string "FOCUS PUNCH  ¥1,000$"

JadeTutor2_Text_Offer6:
	.string "I can teach FOCUS PUNCH for ¥1,000.\nShall I?$"

JadeTutor2_Text_Entry7:
	.string "THUNDER PUNCH  ¥9,000$"

JadeTutor2_Text_Offer7:
	.string "I can teach THUNDER PUNCH for ¥9,000.\nShall I?$"

JadeTutor2_Text_Entry8:
	.string "ICE PUNCH  ¥9,000$"

JadeTutor2_Text_Offer8:
	.string "I can teach ICE PUNCH for ¥9,000.\nShall I?$"

JadeTutor2_Text_Entry9:
	.string "FIRE PUNCH  ¥9,000$"

JadeTutor2_Text_Offer9:
	.string "I can teach FIRE PUNCH for ¥9,000.\nShall I?$"

JadeTutor2_Text_Entry10:
	.string "ICE FANG  ¥5,000$"

JadeTutor2_Text_Offer10:
	.string "I can teach ICE FANG for ¥5,000.\nShall I?$"

JadeTutor2_Text_Entry11:
	.string "FIRE FANG  ¥5,000$"

JadeTutor2_Text_Offer11:
	.string "I can teach FIRE FANG for ¥5,000.\nShall I?$"

JadeTutor2_Text_Entry12:
	.string "SUPER FANG  ¥5,000$"

JadeTutor2_Text_Offer12:
	.string "I can teach SUPER FANG for ¥5,000.\nShall I?$"

JadeTutor2_Text_Entry13:
	.string "THUNDER FANG  ¥5,000$"

JadeTutor2_Text_Offer13:
	.string "I can teach THUNDER FANG for ¥5,000.\nShall I?$"

JadeTutor2_EventScript_Talk::
	lock
	faceplayer
	msgbox JadeTutor2_Text_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTutor2_EventScript_Done
	showmoneybox 0, 0
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Menu::
	dynmultipush JadeTutor2_Text_Entry0, 0
	dynmultipush JadeTutor2_Text_Entry1, 1
	dynmultipush JadeTutor2_Text_Entry2, 2
	dynmultipush JadeTutor2_Text_Entry3, 3
	dynmultipush JadeTutor2_Text_Entry4, 4
	dynmultipush JadeTutor2_Text_Entry5, 5
	dynmultipush JadeTutor2_Text_Entry6, 6
	dynmultipush JadeTutor2_Text_Entry7, 7
	dynmultipush JadeTutor2_Text_Entry8, 8
	dynmultipush JadeTutor2_Text_Entry9, 9
	dynmultipush JadeTutor2_Text_Entry10, 10
	dynmultipush JadeTutor2_Text_Entry11, 11
	dynmultipush JadeTutor2_Text_Entry12, 12
	dynmultipush JadeTutor2_Text_Entry13, 13
	dynmultipush JadeTutor_Text_Cancel, 14
	dynmultistack 12, 0, FALSE, 7, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, JadeTutor2_EventScript_Move0
	case 1, JadeTutor2_EventScript_Move1
	case 2, JadeTutor2_EventScript_Move2
	case 3, JadeTutor2_EventScript_Move3
	case 4, JadeTutor2_EventScript_Move4
	case 5, JadeTutor2_EventScript_Move5
	case 6, JadeTutor2_EventScript_Move6
	case 7, JadeTutor2_EventScript_Move7
	case 8, JadeTutor2_EventScript_Move8
	case 9, JadeTutor2_EventScript_Move9
	case 10, JadeTutor2_EventScript_Move10
	case 11, JadeTutor2_EventScript_Move11
	case 12, JadeTutor2_EventScript_Move12
	case 13, JadeTutor2_EventScript_Move13
	goto JadeTutor2_EventScript_Done

JadeTutor2_EventScript_Done::
	hidemoneybox
	msgbox JadeTutor2_Text_Bye, MSGBOX_DEFAULT
	release
	end

JadeTutor2_EventScript_NoMoney::
	msgbox JadeTutor_Text_NotEnoughMoney, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move0::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_DRAIN_PUNCH, JadeTutor2_Text_Offer0, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught0

JadeTutor2_EventScript_Taught0::
	removemoney 9000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move1::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_SUCKER_PUNCH, JadeTutor2_Text_Offer1, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught1

JadeTutor2_EventScript_Taught1::
	removemoney 9000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move2::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_BULLET_PUNCH, JadeTutor2_Text_Offer2, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught2

JadeTutor2_EventScript_Taught2::
	removemoney 9000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move3::
	checkmoney 7000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_SHADOW_PUNCH, JadeTutor2_Text_Offer3, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught3

JadeTutor2_EventScript_Taught3::
	removemoney 7000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move4::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_DYNAMIC_PUNCH, JadeTutor2_Text_Offer4, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught4

JadeTutor2_EventScript_Taught4::
	removemoney 9000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move5::
	checkmoney 5000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_MEGA_PUNCH, JadeTutor2_Text_Offer5, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught5

JadeTutor2_EventScript_Taught5::
	removemoney 5000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move6::
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_FOCUS_PUNCH, JadeTutor2_Text_Offer6, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught6

JadeTutor2_EventScript_Taught6::
	removemoney 1000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move7::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_THUNDER_PUNCH, JadeTutor2_Text_Offer7, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught7

JadeTutor2_EventScript_Taught7::
	removemoney 9000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move8::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_ICE_PUNCH, JadeTutor2_Text_Offer8, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught8

JadeTutor2_EventScript_Taught8::
	removemoney 9000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move9::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_FIRE_PUNCH, JadeTutor2_Text_Offer9, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught9

JadeTutor2_EventScript_Taught9::
	removemoney 9000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move10::
	checkmoney 5000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_ICE_FANG, JadeTutor2_Text_Offer10, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught10

JadeTutor2_EventScript_Taught10::
	removemoney 5000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move11::
	checkmoney 5000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_FIRE_FANG, JadeTutor2_Text_Offer11, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught11

JadeTutor2_EventScript_Taught11::
	removemoney 5000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move12::
	checkmoney 5000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_SUPER_FANG, JadeTutor2_Text_Offer12, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught12

JadeTutor2_EventScript_Taught12::
	removemoney 5000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

JadeTutor2_EventScript_Move13::
	checkmoney 5000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor2_EventScript_NoMoney
	move_tutor MOVE_THUNDER_FANG, JadeTutor2_Text_Offer13, JadeTutor_Text_WhichMon, JadeTutor2_EventScript_Menu, JadeTutor2_EventScript_Taught13

JadeTutor2_EventScript_Taught13::
	removemoney 5000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor2_EventScript_Menu

@ ---- Tutor 3 (FortreeCity_House3), 14 moves

JadeTutor3_Text_Intro:
	.string "Ah, a TRAINER. I know a few forceful\ntechniques that are rarely taught.\pFor a fee, I can pass them on.\nAre you interested?$"

JadeTutor3_Text_Bye:
	.string "Use them wisely.$"

JadeTutor3_Text_Entry0:
	.string "DOUBLE-EDGE  ¥10,000$"

JadeTutor3_Text_Offer0:
	.string "I can teach DOUBLE-EDGE for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry1:
	.string "GIGA IMPACT  ¥10,000$"

JadeTutor3_Text_Offer1:
	.string "I can teach GIGA IMPACT for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry2:
	.string "TAKE DOWN  ¥9,000$"

JadeTutor3_Text_Offer2:
	.string "I can teach TAKE DOWN for ¥9,000.\nShall I?$"

JadeTutor3_Text_Entry3:
	.string "ENDEAVOR  ¥10$"

JadeTutor3_Text_Offer3:
	.string "I can teach ENDEAVOR for ¥10.\nShall I?$"

JadeTutor3_Text_Entry4:
	.string "CLOSE COMBAT  ¥10,000$"

JadeTutor3_Text_Offer4:
	.string "I can teach CLOSE COMBAT for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry5:
	.string "LEECH LIFE  ¥10,000$"

JadeTutor3_Text_Offer5:
	.string "I can teach LEECH LIFE for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry6:
	.string "BRAVE BIRD  ¥10,000$"

JadeTutor3_Text_Offer6:
	.string "I can teach BRAVE BIRD for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry7:
	.string "OUTRAGE  ¥10,000$"

JadeTutor3_Text_Offer7:
	.string "I can teach OUTRAGE for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry8:
	.string "SUPERPOWER  ¥10,000$"

JadeTutor3_Text_Offer8:
	.string "I can teach SUPERPOWER for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry9:
	.string "WILD CHARGE  ¥10,000$"

JadeTutor3_Text_Offer9:
	.string "I can teach WILD CHARGE for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry10:
	.string "EXPLOSION  ¥1,000$"

JadeTutor3_Text_Offer10:
	.string "I can teach EXPLOSION for ¥1,000.\nShall I?$"

JadeTutor3_Text_Entry11:
	.string "SKY ATTACK  ¥10,000$"

JadeTutor3_Text_Offer11:
	.string "I can teach SKY ATTACK for ¥10,000.\nShall I?$"

JadeTutor3_Text_Entry12:
	.string "BATON PASS  ¥2,500$"

JadeTutor3_Text_Offer12:
	.string "I can teach BATON PASS for ¥2,500.\nShall I?$"

JadeTutor3_Text_Entry13:
	.string "FLARE BLITZ  ¥4,000$"

JadeTutor3_Text_Offer13:
	.string "I can teach FLARE BLITZ for ¥4,000.\nShall I?$"

JadeTutor3_EventScript_Talk::
	lock
	faceplayer
	msgbox JadeTutor3_Text_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTutor3_EventScript_Done
	showmoneybox 0, 0
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Menu::
	dynmultipush JadeTutor3_Text_Entry0, 0
	dynmultipush JadeTutor3_Text_Entry1, 1
	dynmultipush JadeTutor3_Text_Entry2, 2
	dynmultipush JadeTutor3_Text_Entry3, 3
	dynmultipush JadeTutor3_Text_Entry4, 4
	dynmultipush JadeTutor3_Text_Entry5, 5
	dynmultipush JadeTutor3_Text_Entry6, 6
	dynmultipush JadeTutor3_Text_Entry7, 7
	dynmultipush JadeTutor3_Text_Entry8, 8
	dynmultipush JadeTutor3_Text_Entry9, 9
	dynmultipush JadeTutor3_Text_Entry10, 10
	dynmultipush JadeTutor3_Text_Entry11, 11
	dynmultipush JadeTutor3_Text_Entry12, 12
	dynmultipush JadeTutor3_Text_Entry13, 13
	dynmultipush JadeTutor_Text_Cancel, 14
	dynmultistack 12, 0, FALSE, 7, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, JadeTutor3_EventScript_Move0
	case 1, JadeTutor3_EventScript_Move1
	case 2, JadeTutor3_EventScript_Move2
	case 3, JadeTutor3_EventScript_Move3
	case 4, JadeTutor3_EventScript_Move4
	case 5, JadeTutor3_EventScript_Move5
	case 6, JadeTutor3_EventScript_Move6
	case 7, JadeTutor3_EventScript_Move7
	case 8, JadeTutor3_EventScript_Move8
	case 9, JadeTutor3_EventScript_Move9
	case 10, JadeTutor3_EventScript_Move10
	case 11, JadeTutor3_EventScript_Move11
	case 12, JadeTutor3_EventScript_Move12
	case 13, JadeTutor3_EventScript_Move13
	goto JadeTutor3_EventScript_Done

JadeTutor3_EventScript_Done::
	hidemoneybox
	msgbox JadeTutor3_Text_Bye, MSGBOX_DEFAULT
	release
	end

JadeTutor3_EventScript_NoMoney::
	msgbox JadeTutor_Text_NotEnoughMoney, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move0::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_DOUBLE_EDGE, JadeTutor3_Text_Offer0, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught0

JadeTutor3_EventScript_Taught0::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move1::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_GIGA_IMPACT, JadeTutor3_Text_Offer1, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught1

JadeTutor3_EventScript_Taught1::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move2::
	checkmoney 9000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_TAKE_DOWN, JadeTutor3_Text_Offer2, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught2

JadeTutor3_EventScript_Taught2::
	removemoney 9000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move3::
	checkmoney 10
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_ENDEAVOR, JadeTutor3_Text_Offer3, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught3

JadeTutor3_EventScript_Taught3::
	removemoney 10
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move4::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_CLOSE_COMBAT, JadeTutor3_Text_Offer4, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught4

JadeTutor3_EventScript_Taught4::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move5::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_LEECH_LIFE, JadeTutor3_Text_Offer5, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught5

JadeTutor3_EventScript_Taught5::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move6::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_BRAVE_BIRD, JadeTutor3_Text_Offer6, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught6

JadeTutor3_EventScript_Taught6::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move7::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_OUTRAGE, JadeTutor3_Text_Offer7, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught7

JadeTutor3_EventScript_Taught7::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move8::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_SUPERPOWER, JadeTutor3_Text_Offer8, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught8

JadeTutor3_EventScript_Taught8::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move9::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_WILD_CHARGE, JadeTutor3_Text_Offer9, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught9

JadeTutor3_EventScript_Taught9::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move10::
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_EXPLOSION, JadeTutor3_Text_Offer10, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught10

JadeTutor3_EventScript_Taught10::
	removemoney 1000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move11::
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_SKY_ATTACK, JadeTutor3_Text_Offer11, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught11

JadeTutor3_EventScript_Taught11::
	removemoney 10000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move12::
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_BATON_PASS, JadeTutor3_Text_Offer12, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught12

JadeTutor3_EventScript_Taught12::
	removemoney 2500
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu

JadeTutor3_EventScript_Move13::
	checkmoney 4000
	goto_if_eq VAR_RESULT, FALSE, JadeTutor3_EventScript_NoMoney
	move_tutor MOVE_FLARE_BLITZ, JadeTutor3_Text_Offer13, JadeTutor_Text_WhichMon, JadeTutor3_EventScript_Menu, JadeTutor3_EventScript_Taught13

JadeTutor3_EventScript_Taught13::
	removemoney 4000
	updatemoneybox
	msgbox JadeTutor_Text_Taught, MSGBOX_DEFAULT
	goto JadeTutor3_EventScript_Menu


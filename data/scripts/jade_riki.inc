@ Project Jade, goal 12 (G12): Black Belt Riki in the coast house on Route 106 (src/jade_riki.c,
@ jade/docs/flows/50-riki-training.md).
@
@ Talk to him: he explains his training (without the words) and asks for a 1v1 trial. The player picks one
@ Pokémon; his Imposter Ditto (Shell Bell, all IVs 31, 252 HP EVs, the same on every tier) comes in at its
@ level. No whiteout: either way the fighter comes back healed, and his six sparring Pokémon appear.
@ Won: his services are free. Lost: no rematch, and changing IVs costs money until the player has been
@ champion once (FLAG_JADE_CHAMPION_ONCE); then he congratulates them once and it is free for good.
@ The sparring Pokémon (Lv1, Memento only, can't be caught, never leave) and the EV reset are always free.

	.set JADE_RIKI_PRICE_ONE, 2000
	.set JADE_RIKI_PRICE_ALL, 10000

@ Map load: the sparring Pokémon show once the trial has been fought.
JadeRiki_EventScript_OnTransition::
	setflag FLAG_JADE_RIKI_MONS_HIDE
	goto_if_set FLAG_JADE_RIKI_LOST, JadeRiki_EventScript_ShowMons
	goto_if_defeated TRAINER_JADE_RIKI, JadeRiki_EventScript_ShowMons
	end

JadeRiki_EventScript_ShowMons::
	clearflag FLAG_JADE_RIKI_MONS_HIDE
	end

JadeRiki_EventScript_Riki::
	lock
	faceplayer
	goto_if_set FLAG_JADE_RIKI_LOST, JadeRiki_EventScript_AfterLoss
	goto_if_defeated TRAINER_JADE_RIKI, JadeRiki_EventScript_Services
	goto_if_set FLAG_JADE_RIKI_MET, JadeRiki_EventScript_AskTrial
	msgbox JadeRiki_Text_Intro, MSGBOX_DEFAULT
	setflag FLAG_JADE_RIKI_MET
JadeRiki_EventScript_AskTrial::
	msgbox JadeRiki_Text_ReadyForTrial, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeRiki_EventScript_ComeBack
	msgbox JadeRiki_Text_ChooseFighter, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, JadeRiki_EventScript_ComeBack
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, JadeRiki_EventScript_TrialEgg
	msgbox JadeRiki_Text_TrialStart, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JADE_NO_WHITEOUT
	special JadeRiki_StartTrial
	trainerbattle_no_intro TRAINER_JADE_RIKI, JadeRiki_Text_TrialDefeat
	clearflag FLAG_JADE_NO_WHITEOUT
	specialvar VAR_RESULT, GetBattleOutcome
	special JadeRiki_EndTrial
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeRiki_EventScript_TrialWon
	setflag FLAG_JADE_RIKI_LOST
	msgbox JadeRiki_Text_TrialLost, MSGBOX_DEFAULT
	call JadeRiki_EventScript_AddMons
	msgbox JadeRiki_Text_MeetPartners, MSGBOX_DEFAULT
	release
	end

JadeRiki_EventScript_TrialWon::
	msgbox JadeRiki_Text_TrialWon, MSGBOX_DEFAULT
	call JadeRiki_EventScript_AddMons
	msgbox JadeRiki_Text_MeetPartners, MSGBOX_DEFAULT
	release
	end

@ The partners come out in a white flash: the screen fades to white, they are added, and it fades back.
JadeRiki_EventScript_AddMons::
	closemessage
	playse SE_BALL_OPEN
	fadescreenspeed FADE_TO_WHITE, 1
	clearflag FLAG_JADE_RIKI_MONS_HIDE
	addobject LOCALID_RIKI_WALREIN
	addobject LOCALID_RIKI_SHIFTRY
	addobject LOCALID_RIKI_AGGRON
	addobject LOCALID_RIKI_GARDEVOIR
	addobject LOCALID_RIKI_LUDICOLO
	addobject LOCALID_RIKI_SCEPTILE
	fadescreenspeed FADE_FROM_WHITE, 1
	waitse
	return

JadeRiki_EventScript_TrialEgg::
	msgbox JadeRiki_Text_TrialEgg, MSGBOX_DEFAULT
	release
	end

JadeRiki_EventScript_ComeBack::
	msgbox JadeRiki_Text_ComeBack, MSGBOX_DEFAULT
	release
	end

JadeRiki_EventScript_AfterLoss::
	goto_if_unset FLAG_JADE_CHAMPION_ONCE, JadeRiki_EventScript_Services
	goto_if_set FLAG_JADE_RIKI_CONGRATS, JadeRiki_EventScript_Services
	msgbox JadeRiki_Text_CongratsChampion, MSGBOX_DEFAULT
	setflag FLAG_JADE_RIKI_CONGRATS
JadeRiki_EventScript_Services::
	message JadeRiki_Text_WhatWillItBe
	waitmessage
	dynmultichoice 0, 0, FALSE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeRiki_Text_MenuPotential, JadeRiki_Text_MenuFreshStart, JadeRiki_Text_MenuNothing
	switch VAR_RESULT
	case 0, JadeRiki_EventScript_Potential
	case 1, JadeRiki_EventScript_FreshStart
	goto JadeRiki_EventScript_Bye

JadeRiki_EventScript_Bye::
	msgbox JadeRiki_Text_Bye, MSGBOX_DEFAULT
	release
	end

@ VAR_0x8004 party slot, VAR_0x8005 stat (enum JadeRikiStat), VAR_0x8006 TRUE = full potential.
JadeRiki_EventScript_Potential::
	msgbox JadeRiki_Text_PotentialWhich, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, JadeRiki_EventScript_Bye
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, JadeRiki_EventScript_ServiceEgg
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	message JadeRiki_Text_PotentialStat
	waitmessage
	dynmultichoice 0, 0, FALSE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeRiki_Text_StatAll, JadeRiki_Text_StatHp, JadeRiki_Text_StatAtk, JadeRiki_Text_StatDef, JadeRiki_Text_StatSpAtk, JadeRiki_Text_StatSpDef, JadeRiki_Text_StatSpeed
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, JadeRiki_EventScript_Bye
	copyvar VAR_0x8005, VAR_RESULT
	message JadeRiki_Text_PotentialFullOrNone
	waitmessage
	dynmultichoice 0, 0, FALSE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeRiki_Text_Full, JadeRiki_Text_None
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, JadeRiki_EventScript_Bye
	setvar VAR_0x8006, TRUE
	goto_if_eq VAR_RESULT, 0, JadeRiki_EventScript_PotentialPay
	setvar VAR_0x8006, FALSE
JadeRiki_EventScript_PotentialPay::
	goto_if_unset FLAG_JADE_RIKI_LOST, JadeRiki_EventScript_PotentialDo
	goto_if_set FLAG_JADE_CHAMPION_ONCE, JadeRiki_EventScript_PotentialDo
	showmoneybox 0, 0
	goto_if_eq VAR_0x8005, 0, JadeRiki_EventScript_PayAll @ JADE_RIKI_STAT_ALL
	msgbox JadeRiki_Text_PriceOne, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeRiki_EventScript_NotPaid
	checkmoney JADE_RIKI_PRICE_ONE
	goto_if_eq VAR_RESULT, FALSE, JadeRiki_EventScript_NoMoney
	removemoney JADE_RIKI_PRICE_ONE
	goto JadeRiki_EventScript_Paid

JadeRiki_EventScript_PayAll::
	msgbox JadeRiki_Text_PriceAll, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeRiki_EventScript_NotPaid
	checkmoney JADE_RIKI_PRICE_ALL
	goto_if_eq VAR_RESULT, FALSE, JadeRiki_EventScript_NoMoney
	removemoney JADE_RIKI_PRICE_ALL
JadeRiki_EventScript_Paid::
	updatemoneybox
	playse SE_SHOP
	waitse
	hidemoneybox
JadeRiki_EventScript_PotentialDo::
	msgbox JadeRiki_Text_Training, MSGBOX_DEFAULT
	special JadeRiki_SetIvSpecial
	playfanfare MUS_LEVEL_UP
	waitfanfare
	goto_if_eq VAR_0x8006, TRUE, JadeRiki_EventScript_PotentialFull
	msgbox JadeRiki_Text_PotentialNoneDone, MSGBOX_DEFAULT
	release
	end

JadeRiki_EventScript_PotentialFull::
	msgbox JadeRiki_Text_PotentialFullDone, MSGBOX_DEFAULT
	release
	end

JadeRiki_EventScript_NoMoney::
	hidemoneybox
	msgbox JadeRiki_Text_NoMoney, MSGBOX_DEFAULT
	release
	end

JadeRiki_EventScript_NotPaid::
	hidemoneybox
	goto JadeRiki_EventScript_Bye

JadeRiki_EventScript_FreshStart::
	msgbox JadeRiki_Text_FreshStartWhich, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, JadeRiki_EventScript_Bye
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, JadeRiki_EventScript_ServiceEgg
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	msgbox JadeRiki_Text_FreshStartConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeRiki_EventScript_Bye
	special JadeRiki_ResetEvsSpecial
	playse SE_EXP_MAX
	waitse
	msgbox JadeRiki_Text_FreshStartDone, MSGBOX_DEFAULT
	release
	end

JadeRiki_EventScript_ServiceEgg::
	msgbox JadeRiki_Text_ServiceEgg, MSGBOX_DEFAULT
	release
	end

@ A sparring partner: a Lv1 wild battle, Memento its only move, can't be caught. Its natural yield is 3 EVs
@ in one stat. It stays in the room.
	.macro jade_riki_partner species:req
	lock
	faceplayer
	waitse
	playmoncry \species, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag FLAG_JADE_NO_CATCHING
	setwildbattle \species, 1
	createmon 1, 0, \species, 1, move1=MOVE_MEMENTO, move2=MOVE_NONE, move3=MOVE_NONE, move4=MOVE_NONE
	dowildbattle
	clearflag FLAG_JADE_NO_CATCHING
	release
	end
	.endm

JadeRiki_EventScript_Walrein::
	jade_riki_partner SPECIES_WALREIN

JadeRiki_EventScript_Shiftry::
	jade_riki_partner SPECIES_SHIFTRY

JadeRiki_EventScript_Aggron::
	jade_riki_partner SPECIES_AGGRON

JadeRiki_EventScript_Gardevoir::
	jade_riki_partner SPECIES_GARDEVOIR

JadeRiki_EventScript_Ludicolo::
	jade_riki_partner SPECIES_LUDICOLO

JadeRiki_EventScript_Sceptile::
	jade_riki_partner SPECIES_SCEPTILE

JadeRiki_Text_Intro:
	.string "Hm? A TRAINER, way out here on\n"
	.string "the beach! I'm RIKI. I train POKéMON.\p"
	.string "Every POKéMON is born with hidden\n"
	.string "potential. I can draw it out to the\l"
	.string "fullest… or hold it back completely,\l"
	.string "if that's what you're after.\p"
	.string "I also keep some sparring partners.\n"
	.string "Spar with them, and your POKéMON grow\l"
	.string "stronger in one area or another.\p"
	.string "But I don't train just anyone.\n"
	.string "Prove yourself first! One of your\l"
	.string "POKéMON against one of mine.$"

JadeRiki_Text_ReadyForTrial:
	.string "Ready for my trial?$"

JadeRiki_Text_ChooseFighter:
	.string "Choose your fighter. Just one!$"

JadeRiki_Text_TrialStart:
	.string "Good eyes. Let me see what it's\n"
	.string "made of!$"

JadeRiki_Text_TrialDefeat:
	.string "Hah! You saw right through it!$"

JadeRiki_Text_TrialWon:
	.string "That was the real thing! You've\n"
	.string "proven yourself.\p"
	.string "From now on my training is yours,\n"
	.string "free of charge. Your POKéMON's\l"
	.string "patched up, too.$"

JadeRiki_Text_TrialLost:
	.string "Not this time! Don't feel bad.\n"
	.string "My DITTO has humbled plenty of\l"
	.string "tough TRAINERS. I patched yours up.\p"
	.string "I'll still train you, but drawing\n"
	.string "out potential is hard work. That'll\l"
	.string "cost you…\p"
	.string "…until you prove yourself as the\n"
	.string "CHAMPION of HOENN, that is!$"

JadeRiki_Text_MeetPartners:
	.string "Meet my sparring partners! Spar with\n"
	.string "them as often as you like. Free!\p"
	.string "Talk to me when you want potential\n"
	.string "drawn out, or held back.$"

JadeRiki_Text_TrialEgg:
	.string "An EGG can't fight! Pick a POKéMON.$"

JadeRiki_Text_ComeBack:
	.string "Come back when you're ready.$"

JadeRiki_Text_CongratsChampion:
	.string "Whoa! You're the CHAMPION now?\n"
	.string "I knew there was more in you!\p"
	.string "You've proven yourself, and then\n"
	.string "some. My training is free, now and\l"
	.string "for good. Title or no title!$"

JadeRiki_Text_WhatWillItBe:
	.string "What'll it be?$"

JadeRiki_Text_MenuPotential:
	.string "POTENTIAL$"

JadeRiki_Text_MenuFreshStart:
	.string "FRESH START$"

JadeRiki_Text_MenuNothing:
	.string "NOTHING$"

JadeRiki_Text_Bye:
	.string "Train hard!$"

JadeRiki_Text_PotentialWhich:
	.string "Whose potential?$"

JadeRiki_Text_PotentialStat:
	.string "Which side of {STR_VAR_1}?$"

JadeRiki_Text_StatAll:
	.string "ALL$"

JadeRiki_Text_StatHp:
	.string "HP$"

JadeRiki_Text_StatAtk:
	.string "ATTACK$"

JadeRiki_Text_StatDef:
	.string "DEFENSE$"

JadeRiki_Text_StatSpAtk:
	.string "SP. ATK$"

JadeRiki_Text_StatSpDef:
	.string "SP. DEF$"

JadeRiki_Text_StatSpeed:
	.string "SPEED$"

JadeRiki_Text_PotentialFullOrNone:
	.string "Draw it out to the full, or hold it\n"
	.string "back completely?$"

JadeRiki_Text_Full:
	.string "FULL$"

JadeRiki_Text_None:
	.string "NONE$"

JadeRiki_Text_PriceOne:
	.string "That'll be ¥2,000. Okay?$"

JadeRiki_Text_PriceAll:
	.string "All of it? That'll be ¥10,000.\n"
	.string "Okay?$"

JadeRiki_Text_NoMoney:
	.string "You're short on money. Come back\n"
	.string "when you can pay.$"

JadeRiki_Text_Training:
	.string "Right! Leave it to me!$"

JadeRiki_Text_PotentialFullDone:
	.string "There! {STR_VAR_1}'s potential is\n"
	.string "drawn out to the full!$"

JadeRiki_Text_PotentialNoneDone:
	.string "There! {STR_VAR_1}'s potential is\n"
	.string "held back completely.$"

JadeRiki_Text_FreshStartWhich:
	.string "Sparring builds a POKéMON up. I can\n"
	.string "wipe all that away, so it can train\l"
	.string "again from scratch. Which one?$"

JadeRiki_Text_FreshStartConfirm:
	.string "Wipe away everything {STR_VAR_1}\n"
	.string "built up from sparring?$"

JadeRiki_Text_FreshStartDone:
	.string "Done! {STR_VAR_1} is a clean slate.$"

JadeRiki_Text_ServiceEgg:
	.string "An EGG? Come back once it hatches.$"

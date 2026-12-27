@ Project Jade (G19-j): the Mega Stone givers (src/jade_quest_npcs.c, sJadeMegaGifts; flow 85).
@ A giver's script sets VAR_0x8009 to its JADE_MEGA_GIVER_* and calls JadeMega_EventScript_Talk. That handles the
@ first talk with the Mega Ring (the explanation, which sets the giver's FLAG_JADE_MEGA_MET_*) and every talk with a
@ Pokemon in the party he has a stone for, and returns VAR_RESULT TRUE; otherwise it returns FALSE and the giver says
@ what he always says. The two new givers (the League traveller, the Meteor Falls elder) have their own scripts here.

JadeMega_EventScript_Talk::
	specialvar VAR_RESULT, JadeMega_GiverState
	goto_if_eq VAR_RESULT, JADE_MEGA_FIRST, JadeMega_EventScript_First
	goto_if_eq VAR_RESULT, JADE_MEGA_GIFT, JadeMega_EventScript_GiveAll
	setvar VAR_RESULT, FALSE
	return

JadeMega_EventScript_First:
	call JadeMega_EventScript_SayIntro
	call JadeMega_EventScript_SetMet
	specialvar VAR_RESULT, JadeMega_NextGift
	goto_if_ne VAR_RESULT, ITEM_NONE, JadeMega_EventScript_GiveAll
	goto JadeMega_EventScript_Handled

@ Every stone he has for the party, one after the other.
JadeMega_EventScript_GiveAll:
	specialvar VAR_RESULT, JadeMega_NextGift
	goto_if_eq VAR_RESULT, ITEM_NONE, JadeMega_EventScript_AfterGifts
	call JadeMega_EventScript_SayGift
	giveitem VAR_0x800B
	goto_if_eq VAR_RESULT, FALSE, JadeMega_EventScript_BagFull
	goto JadeMega_EventScript_GiveAll

JadeMega_EventScript_AfterGifts:
	specialvar VAR_RESULT, JadeMega_GiverState
	goto_if_eq VAR_RESULT, JADE_MEGA_ALL_GIVEN, JadeMega_EventScript_AfterLast
	call JadeMega_EventScript_SayWaiting
	goto JadeMega_EventScript_Handled

JadeMega_EventScript_AfterLast:
	call JadeMega_EventScript_SayDone
	goto JadeMega_EventScript_Handled

JadeMega_EventScript_BagFull:
	call Common_EventScript_BagIsFull
JadeMega_EventScript_Handled:
	setvar VAR_RESULT, TRUE
	return

JadeMega_EventScript_ReleaseEnd::
	release
	end

JadeMega_EventScript_SayIntro:
	switch VAR_0x8009
	case JADE_MEGA_GIVER_TRAVELLER, JadeMega_EventScript_IntroTraveller
	case JADE_MEGA_GIVER_BIRCH, JadeMega_EventScript_IntroBirch
	case JADE_MEGA_GIVER_STEVEN, JadeMega_EventScript_IntroSteven
	case JADE_MEGA_GIVER_ELDER, JadeMega_EventScript_IntroElder
	case JADE_MEGA_GIVER_COZMO, JadeMega_EventScript_IntroCozmo
	case JADE_MEGA_GIVER_MR_STONE, JadeMega_EventScript_IntroMrStone
	return
JadeMega_EventScript_IntroTraveller:
	msgbox JadeMega_Text_TravellerIntro, MSGBOX_DEFAULT
	return
JadeMega_EventScript_IntroBirch:
	msgbox JadeMega_Text_BirchIntro, MSGBOX_DEFAULT
	return
JadeMega_EventScript_IntroSteven:
	msgbox JadeMega_Text_StevenIntro, MSGBOX_DEFAULT
	return
JadeMega_EventScript_IntroElder:
	msgbox JadeMega_Text_ElderIntro, MSGBOX_DEFAULT
	return
JadeMega_EventScript_IntroCozmo:
	msgbox JadeMega_Text_CozmoIntro, MSGBOX_DEFAULT
	return
JadeMega_EventScript_IntroMrStone:
	msgbox JadeMega_Text_MrStoneIntro, MSGBOX_DEFAULT
	return

JadeMega_EventScript_SayGift:
	switch VAR_0x8009
	case JADE_MEGA_GIVER_TRAVELLER, JadeMega_EventScript_GiftTraveller
	case JADE_MEGA_GIVER_BIRCH, JadeMega_EventScript_GiftBirch
	case JADE_MEGA_GIVER_STEVEN, JadeMega_EventScript_GiftSteven
	case JADE_MEGA_GIVER_ELDER, JadeMega_EventScript_GiftElder
	case JADE_MEGA_GIVER_COZMO, JadeMega_EventScript_GiftCozmo
	case JADE_MEGA_GIVER_MR_STONE, JadeMega_EventScript_GiftMrStone
	return
JadeMega_EventScript_GiftTraveller:
	msgbox JadeMega_Text_TravellerGift, MSGBOX_DEFAULT
	return
JadeMega_EventScript_GiftBirch:
	msgbox JadeMega_Text_BirchGift, MSGBOX_DEFAULT
	return
JadeMega_EventScript_GiftSteven:
	msgbox JadeMega_Text_StevenGift, MSGBOX_DEFAULT
	return
JadeMega_EventScript_GiftElder:
	msgbox JadeMega_Text_ElderGift, MSGBOX_DEFAULT
	return
JadeMega_EventScript_GiftCozmo:
	msgbox JadeMega_Text_CozmoGift, MSGBOX_DEFAULT
	return
JadeMega_EventScript_GiftMrStone:
	msgbox JadeMega_Text_MrStoneGift, MSGBOX_DEFAULT
	return

JadeMega_EventScript_SayWaiting:
	switch VAR_0x8009
	case JADE_MEGA_GIVER_TRAVELLER, JadeMega_EventScript_WaitingTraveller
	case JADE_MEGA_GIVER_BIRCH, JadeMega_EventScript_WaitingBirch
	case JADE_MEGA_GIVER_STEVEN, JadeMega_EventScript_WaitingSteven
	case JADE_MEGA_GIVER_ELDER, JadeMega_EventScript_WaitingElder
	case JADE_MEGA_GIVER_COZMO, JadeMega_EventScript_WaitingCozmo
	case JADE_MEGA_GIVER_MR_STONE, JadeMega_EventScript_WaitingMrStone
	return
JadeMega_EventScript_WaitingTraveller:
	msgbox JadeMega_Text_TravellerWaiting, MSGBOX_DEFAULT
	return
JadeMega_EventScript_WaitingBirch:
	msgbox JadeMega_Text_BirchWaiting, MSGBOX_DEFAULT
	return
JadeMega_EventScript_WaitingSteven:
	msgbox JadeMega_Text_StevenWaiting, MSGBOX_DEFAULT
	return
JadeMega_EventScript_WaitingElder:
	msgbox JadeMega_Text_ElderWaiting, MSGBOX_DEFAULT
	return
JadeMega_EventScript_WaitingCozmo:
	msgbox JadeMega_Text_CozmoWaiting, MSGBOX_DEFAULT
	return
JadeMega_EventScript_WaitingMrStone:
	msgbox JadeMega_Text_MrStoneWaiting, MSGBOX_DEFAULT
	return

JadeMega_EventScript_SayDone:
	switch VAR_0x8009
	case JADE_MEGA_GIVER_TRAVELLER, JadeMega_EventScript_DoneTraveller
	case JADE_MEGA_GIVER_BIRCH, JadeMega_EventScript_DoneBirch
	case JADE_MEGA_GIVER_STEVEN, JadeMega_EventScript_DoneSteven
	case JADE_MEGA_GIVER_ELDER, JadeMega_EventScript_DoneElder
	case JADE_MEGA_GIVER_COZMO, JadeMega_EventScript_DoneCozmo
	case JADE_MEGA_GIVER_MR_STONE, JadeMega_EventScript_DoneMrStone
	return
JadeMega_EventScript_DoneTraveller:
	msgbox JadeMega_Text_TravellerDone, MSGBOX_DEFAULT
	return
JadeMega_EventScript_DoneBirch:
	msgbox JadeMega_Text_BirchDone, MSGBOX_DEFAULT
	return
JadeMega_EventScript_DoneSteven:
	msgbox JadeMega_Text_StevenDone, MSGBOX_DEFAULT
	return
JadeMega_EventScript_DoneElder:
	msgbox JadeMega_Text_ElderDone, MSGBOX_DEFAULT
	return
JadeMega_EventScript_DoneCozmo:
	msgbox JadeMega_Text_CozmoDone, MSGBOX_DEFAULT
	return
JadeMega_EventScript_DoneMrStone:
	msgbox JadeMega_Text_MrStoneDone, MSGBOX_DEFAULT
	return

JadeMega_EventScript_SetMet:
	switch VAR_0x8009
	case JADE_MEGA_GIVER_TRAVELLER, JadeMega_EventScript_SetMetTraveller
	case JADE_MEGA_GIVER_BIRCH, JadeMega_EventScript_SetMetBirch
	case JADE_MEGA_GIVER_STEVEN, JadeMega_EventScript_SetMetSteven
	case JADE_MEGA_GIVER_ELDER, JadeMega_EventScript_SetMetElder
	case JADE_MEGA_GIVER_COZMO, JadeMega_EventScript_SetMetCozmo
	case JADE_MEGA_GIVER_MR_STONE, JadeMega_EventScript_SetMetMrStone
	return
JadeMega_EventScript_SetMetTraveller:
	setflag FLAG_JADE_MEGA_MET_TRAVELLER
	return
JadeMega_EventScript_SetMetBirch:
	setflag FLAG_JADE_MEGA_MET_BIRCH
	return
JadeMega_EventScript_SetMetSteven:
	setflag FLAG_JADE_MEGA_MET_STEVEN
	return
JadeMega_EventScript_SetMetElder:
	setflag FLAG_JADE_MEGA_MET_ELDER
	return
JadeMega_EventScript_SetMetCozmo:
	setflag FLAG_JADE_MEGA_MET_COZMO
	return
JadeMega_EventScript_SetMetMrStone:
	setflag FLAG_JADE_MEGA_MET_MR_STONE
	return

JadeMega_EventScript_Traveller::
	lock
	faceplayer
	setvar VAR_0x8009, JADE_MEGA_GIVER_TRAVELLER
	call JadeMega_EventScript_Talk
	goto_if_eq VAR_RESULT, TRUE, JadeMega_EventScript_ReleaseEnd
	specialvar VAR_RESULT, JadeMega_GiverState
	goto_if_eq VAR_RESULT, JADE_MEGA_NO_RING, JadeMega_EventScript_TravellerNoRing
	goto_if_eq VAR_RESULT, JADE_MEGA_ALL_GIVEN, JadeMega_EventScript_TravellerAllGiven
	msgbox JadeMega_Text_TravellerWaiting, MSGBOX_DEFAULT
	release
	end

JadeMega_EventScript_TravellerNoRing:
	msgbox JadeMega_Text_TravellerNoRing, MSGBOX_DEFAULT
	release
	end

JadeMega_EventScript_TravellerAllGiven:
	msgbox JadeMega_Text_TravellerDone, MSGBOX_DEFAULT
	release
	end

JadeMega_EventScript_Elder::
	lock
	faceplayer
	setvar VAR_0x8009, JADE_MEGA_GIVER_ELDER
	call JadeMega_EventScript_Talk
	goto_if_eq VAR_RESULT, TRUE, JadeMega_EventScript_ReleaseEnd
	specialvar VAR_RESULT, JadeMega_GiverState
	goto_if_eq VAR_RESULT, JADE_MEGA_NO_RING, JadeMega_EventScript_ElderNoRing
	goto_if_eq VAR_RESULT, JADE_MEGA_ALL_GIVEN, JadeMega_EventScript_ElderAllGiven
	msgbox JadeMega_Text_ElderWaiting, MSGBOX_DEFAULT
	release
	end

JadeMega_EventScript_ElderNoRing:
	msgbox JadeMega_Text_ElderNoRing, MSGBOX_DEFAULT
	release
	end

JadeMega_EventScript_ElderAllGiven:
	msgbox JadeMega_Text_ElderDone, MSGBOX_DEFAULT
	release
	end

JadeMega_Text_TravellerIntro:
	.string "That ring on your wrist…\nIs that a KEY STONE?\p"
	.string "I've come from KANTO and JOHTO\nwith MEGA STONES for the POKéMON\l"
	.string "trainers there start out with.\p"
	.string "Show me a VENUSAUR, CHARIZARD,\nBLASTOISE, MEGANIUM or\lFERALIGATR, and its stone is yours.$"

JadeMega_Text_TravellerGift:
	.string "Ah, your {STR_VAR_1}!\nA fine partner. This is for it.$"

JadeMega_Text_TravellerWaiting:
	.string "Bring a VENUSAUR, CHARIZARD,\nBLASTOISE, MEGANIUM or FERALIGATR\l"
	.string "along, and I'll give you\lits MEGA STONE.$"

JadeMega_Text_TravellerDone:
	.string "My bag is empty now, and lighter!\p"
	.string "Time I went home to KANTO.$"

JadeMega_Text_TravellerNoRing:
	.string "I've come a long way from KANTO.\p"
	.string "They say the bond between a\ntrainer and a POKéMON can go\lbeyond evolution itself…\p"
	.string "But for that, you'd need\na KEY STONE.$"

JadeMega_Text_BirchIntro:
	.string "PROF. BIRCH: {PLAYER}{KUN}!\nIs that a KEY STONE?\p"
	.string "Then these were meant for you.\nMy fieldwork turned up MEGA STONES\l"
	.string "for SCEPTILE, BLAZIKEN and\lSWAMPERT.\p"
	.string "Show me one of them, and I'll\nhand over its stone!$"

JadeMega_Text_BirchGift:
	.string "PROF. BIRCH: Your {STR_VAR_1}!\nLook how it's grown. Here!$"

JadeMega_Text_BirchWaiting:
	.string "PROF. BIRCH: Bring a SCEPTILE,\nBLAZIKEN or SWAMPERT along, and\l"
	.string "the stone for it is yours.$"

JadeMega_Text_BirchDone:
	.string "PROF. BIRCH: That's all three!\nI'd love to see them in battle.$"

JadeMega_Text_StevenIntro:
	.string "STEVEN: That KEY STONE…\nSo you've met MEGA EVOLUTION too.\p"
	.string "I collect rare stones, as you\nknow. Some of them are MEGA STONES.\p"
	.string "METAGROSS, AGGRON, STEELIX,\nMAWILE, SABLEYE, SCIZOR…\p"
	.string "Show me one of those, and I'll\ngive you the stone for it.$"

JadeMega_Text_StevenGift:
	.string "STEVEN: A strong {STR_VAR_1}.\nThis stone belongs with it.$"

JadeMega_Text_StevenWaiting:
	.string "STEVEN: METAGROSS, AGGRON,\nSTEELIX, MAWILE, SABLEYE or\l"
	.string "SCIZOR. Bring one, and I'll\lgive you its stone.$"

JadeMega_Text_StevenDone:
	.string "STEVEN: That was the last of my\nMEGA STONES. Use them well.$"

JadeMega_Text_ElderIntro:
	.string "Ah, a KEY STONE…\nChild, did ZINNIA send you?\p"
	.string "Our people have kept the stones\nof the dragons for a long time.\p"
	.string "Show me a SALAMENCE, an ALTARIA\nor a DRAGONITE, and I'll judge\l"
	.string "if it is ready for its stone.$"

JadeMega_Text_ElderGift:
	.string "That {STR_VAR_1} has a true\ndragon's heart. Take its stone.$"

JadeMega_Text_ElderWaiting:
	.string "Bring me a SALAMENCE, an ALTARIA\nor a DRAGONITE, child.$"

JadeMega_Text_ElderDone:
	.string "The dragons' stones have left\nthis cave. May they serve you.$"

JadeMega_Text_ElderNoRing:
	.string "These falls are old, child.\p"
	.string "The stars that fell here left\nstones that only a KEY STONE\l"
	.string "can wake.$"

JadeMega_Text_CozmoIntro:
	.string "PROF. COZMO: Oh! A KEY STONE!\p"
	.string "You know, a meteorite once fell\nwith a MEGA STONE inside it.\p"
	.string "It resonates with CLEFABLE,\nthe POKéMON from the stars.\p"
	.string "Show me a CLEFABLE, and\nthe stone is yours!$"

JadeMega_Text_CozmoGift:
	.string "PROF. COZMO: A {STR_VAR_1}!\nHere, the star-stone is yours.$"

JadeMega_Text_CozmoWaiting:
	.string "PROF. COZMO: If you ever bring\na CLEFABLE, the stone is yours.$"

JadeMega_Text_CozmoDone:
	.string "PROF. COZMO: I hope it shines\nlike a shooting star for you!$"

JadeMega_Text_MrStoneIntro:
	.string "MR. STONE: Ah, {PLAYER}{KUN}!\nIs that a KEY STONE?\p"
	.string "DEVON has studied MEGA STONES\nfor years. The rarest we hold\l"
	.string "are for LATIAS, LATIOS and\lMEWTWO.\p"
	.string "POKéMON like those don't simply\nappear. But show me one, and\l"
	.string "DEVON's stones for it are yours!$"

JadeMega_Text_MrStoneGift:
	.string "MR. STONE: For your {STR_VAR_1},\nthen… Here you are!$"

JadeMega_Text_MrStoneWaiting:
	.string "MR. STONE: Show me a LATIAS,\na LATIOS or a MEWTWO, and\l"
	.string "DEVON's rarest stones are yours.$"

JadeMega_Text_MrStoneDone:
	.string "MR. STONE: That's all of them!\nDEVON is proud to help.$"

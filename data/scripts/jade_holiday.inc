@ Project Jade (G22-e): holiday gifts from the Pokémon Center nurse (src/jade_holiday.c, jade/docs/flows/98-mail-delivery.md).
@ Called at the start of Common_EventScript_PkmnCenterNurse; one gift per talk, then the usual question.
JadeHoliday_EventScript_NurseGift::
	specialvar VAR_RESULT, JadeHoliday_PrepareGift
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox gStringVar4, MSGBOX_DEFAULT
	special JadeMail_CheckBagSpace
	goto_if_eq VAR_RESULT, FALSE, JadeHoliday_EventScript_BagFull
	giveitem VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, JadeHoliday_EventScript_BagFull
	special JadeHoliday_Claim
	return

JadeHoliday_EventScript_BagFull::
	msgbox JadeHoliday_Text_BagFull, MSGBOX_DEFAULT
	return

JadeHoliday_Text_BagFull:
	.string "Oh, but your BAG is full!\p"
	.string "Please make some room and come back\n"
	.string "for your present.$"

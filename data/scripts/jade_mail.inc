@ Project Jade (G22): Mail delivery (src/jade_mail.c, jade/docs/flows/98-mail-delivery.md). The gifts themselves are
@ src/data/jade_mail_gifts.h, written by `jade.py mail apply`.

@ Mom hands over the Mail Box: in Littleroot after the Pokédex, or at home in a save already past that scene.
JadeMail_EventScript_GiveMailBox::
	goto_if_set FLAG_JADE_MAIL_BOX, Common_EventScript_NopReturn
	msgbox JadeMail_Text_MomTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_MAIL_BOX
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_JADE_MAIL_BOX
	msgbox JadeMail_Text_MomExplains, MSGBOX_DEFAULT
	return

@ From JadeMail_GetStepScript: a present has arrived.
JadeMail_EventScript_Delivery::
	lockall
	special JadeMail_PrepareDelivery
	call_if_eq VAR_RESULT, TRUE, JadeMail_EventScript_HideFollower
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	special JadeMail_DelibirdArrive
	waitstate
	playmoncry SPECIES_DELIBIRD, CRY_MODE_NORMAL
	special JadeMail_BufferSender
	msgbox JadeMail_Text_DelibirdBringsPresent, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	special JadeMail_CheckBagSpace
	goto_if_eq VAR_RESULT, FALSE, JadeMail_EventScript_BagFull
	special JadeMail_DelibirdHandOver
	waitstate
	giveitem VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, JadeMail_EventScript_BagFull
	special JadeMail_BufferMessage
	call_if_eq VAR_RESULT, TRUE, JadeMail_EventScript_ReadMessage
	special JadeMail_FinishDelivery
	goto JadeMail_EventScript_Leave

JadeMail_EventScript_BagFull::
	msgbox JadeMail_Text_BagFull, MSGBOX_DEFAULT
	special JadeMail_PostponeDelivery
	goto JadeMail_EventScript_Leave

JadeMail_EventScript_Leave::
	closemessage
	special JadeMail_DelibirdLeave
	waitstate
	callnative UpdateFollowingPokemon
	releaseall
	end

JadeMail_EventScript_HideFollower::
	hidefollower
	return

JadeMail_EventScript_ReadMessage::
	msgbox gStringVar4, MSGBOX_DEFAULT
	return

JadeMail_Text_MomTakeThis:
	.string "Here, honey! Take this with you on\n"
	.string "your adventure.$"

JadeMail_Text_MomExplains:
	.string "MOM: With that MAIL BOX, DELIBIRD can\n"
	.string "find you wherever you are.\p"
	.string "I'll send you a little something now\n"
	.string "and then. I'm sure others will, too!$"

JadeMail_Text_DelibirdBringsPresent:
	.string "It's a DELIBIRD! It's carrying\n"
	.string "a present from {STR_VAR_1}!$"

JadeMail_Text_BagFull:
	.string "But the BAG is full…\p"
	.string "DELIBIRD will bring the present back\n"
	.string "a little later.$"

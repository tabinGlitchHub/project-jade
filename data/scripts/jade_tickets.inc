@ Project Jade (G3-i): the four event tickets are given in the post-game by NPCs instead of by
@ Mystery Gift. Each one sets the ferry flag that the Lilycove harbor checks (FLAG_ENABLE_SHIP_*)
@ and, like the Mystery Gift scripts, its FLAG_RECEIVED_* flag. The ferry itself already needs
@ FLAG_SYS_GAME_CLEAR.

@ Dad, in the post-game S.S. Ticket scene at home (players_house.inc). Southern Island holds the
@ Lati the player did not name to Mom. The scene plays once, so it needs no received flag.
JadeTickets_EventScript_DadEonTicket::
	msgbox JadeTickets_Text_DadEonTicket, MSGBOX_DEFAULT
	giveitem ITEM_EON_TICKET
	call JadeTickets_EventScript_UnlockEonTicket
	msgbox JadeTickets_Text_DadEonTicketPort, MSGBOX_DEFAULT
	return

@ Mr. Briney, wherever he is moored (his house, Dewford, Route 109). Called after faceplayer.
JadeTickets_EventScript_BrineyOldSeaMap::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	goto_if_set FLAG_RECEIVED_OLD_SEA_MAP, Common_EventScript_NopReturn
	msgbox JadeTickets_Text_BrineyOldSeaMap, MSGBOX_DEFAULT
	checkitemspace ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_OLD_SEA_MAP
	call JadeTickets_EventScript_UnlockOldSeaMap
	msgbox JadeTickets_Text_BrineyOldSeaMapPort, MSGBOX_DEFAULT
	release
	end

@ Mossdeep Space Center 2F scientist. Called after faceplayer.
JadeTickets_EventScript_ScientistAuroraTicket::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	goto_if_set FLAG_RECEIVED_AURORA_TICKET, Common_EventScript_NopReturn
	msgbox JadeTickets_Text_ScientistAuroraTicket, MSGBOX_DEFAULT
	checkitemspace ITEM_AURORA_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_AURORA_TICKET
	call JadeTickets_EventScript_UnlockAuroraTicket
	msgbox JadeTickets_Text_ScientistAuroraTicketPort, MSGBOX_DEFAULT
	release
	end

@ Mt. Pyre summit old lady, the keeper of the orbs. Called after faceplayer.
JadeTickets_EventScript_OldLadyMysticTicket::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	goto_if_set FLAG_RECEIVED_MYSTIC_TICKET, Common_EventScript_NopReturn
	msgbox JadeTickets_Text_OldLadyMysticTicket, MSGBOX_DEFAULT
	checkitemspace ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_MYSTIC_TICKET
	call JadeTickets_EventScript_UnlockMysticTicket
	msgbox JadeTickets_Text_OldLadyMysticTicketPort, MSGBOX_DEFAULT
	release
	end

@ What each ticket unlocks, apart from the item itself (test/jade_tickets.c calls these).
JadeTickets_EventScript_UnlockEonTicket::
	setflag FLAG_ENABLE_SHIP_SOUTHERN_ISLAND
	return

JadeTickets_EventScript_UnlockOldSeaMap::
	setflag FLAG_ENABLE_SHIP_FARAWAY_ISLAND
	setflag FLAG_RECEIVED_OLD_SEA_MAP
	return

JadeTickets_EventScript_UnlockAuroraTicket::
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	setflag FLAG_RECEIVED_AURORA_TICKET
	return

JadeTickets_EventScript_UnlockMysticTicket::
	setflag FLAG_ENABLE_SHIP_NAVEL_ROCK
	setflag FLAG_RECEIVED_MYSTIC_TICKET
	return

JadeTickets_Text_DadEonTicket:
	.string "DAD: Oh, and this came in the same\n"
	.string "letter. An EON TICKET?\p"
	.string "MR. BRINEY says there's an island\n"
	.string "south of here where a rare POKéMON\l"
	.string "rests. Take it, {PLAYER}.$"

JadeTickets_Text_DadEonTicketPort:
	.string "DAD: Show it at the port in LILYCOVE,\n"
	.string "and the ferry will take you to\l"
	.string "SOUTHERN ISLAND.$"

JadeTickets_Text_BrineyOldSeaMap:
	.string "MR. BRINEY: Ahoy, CHAMPION {PLAYER}!\p"
	.string "Back when I was young, I found this\n"
	.string "old chart. It marks an island far out\l"
	.string "at sea that I never did reach.\p"
	.string "My sailing days are behind me.\n"
	.string "It ought to be in younger hands!$"

JadeTickets_Text_BrineyOldSeaMapPort:
	.string "MR. BRINEY: Show that map at the\n"
	.string "LILYCOVE port. They say only a strong\l"
	.string "TRAINER can find FARAWAY ISLAND.$"

JadeTickets_Text_ScientistAuroraTicket:
	.string "Ah, the new CHAMPION! Listen to this.\p"
	.string "Our telescopes caught a strange\n"
	.string "signal falling from space. It came\l"
	.string "down near a far southern island.\p"
	.string "We can't spare anyone to look.\n"
	.string "Would you go and see for us?$"

JadeTickets_Text_ScientistAuroraTicketPort:
	.string "Show that AURORA TICKET at the\n"
	.string "LILYCOVE port. The ferry will take\l"
	.string "you to BIRTH ISLAND.$"

JadeTickets_Text_OldLadyMysticTicket:
	.string "You calmed the land and the sea.\n"
	.string "Then you should hear one more tale.\p"
	.string "Far away, two great birds are said\n"
	.string "to rest on a lonely rock: one of the\l"
	.string "sea, and one of the sky.\p"
	.string "This TICKET was left here long ago.\n"
	.string "I think it was waiting for you.$"

JadeTickets_Text_OldLadyMysticTicketPort:
	.string "Show it at the LILYCOVE port, and the\n"
	.string "ferry will take you to NAVEL ROCK.$"

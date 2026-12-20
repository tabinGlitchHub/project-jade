@ Project Jade, goal 13 (G13): the Lati partner (flows/60-soaring.md, ROADMAP goal 13).
@ User, 2026-12-14: at Steven's Route 118 scene, as in ORAS, Latios and Latias swoop down and carry the player to
@ Southern Island. Both wait there; the one the player walks up to joins at Lv30 without a battle, the other
@ flies off and roams Hoenn. Steven gives the Eon Flute. Emerald's own Latis go ORAS style: no TV roamer after the
@ Hall of Fame, and the Eon Ticket visit finds the Soul Dew by the stone.
@ Flags: FLAG_JADE_LATI_SCENE (carried to the island, no choice yet), FLAG_JADE_LATI_CHOSEN (done),
@ FLAG_HIDE_JADE_LATIS (the scene's objects; Route 118 and Southern Island set it on transition),
@ FLAG_JADE_RECEIVED_SOUL_DEW. On the island, VAR_TEMP_5: 1 arriving, 2 choosing, 3 done.

@ ------------------------------------------------------------------ Route 118
@ From Route118_EventScript_StevenTrigger, after Steven's questions; he stands in front of the player.
JadeSoar_EventScript_Route118Latis::
	delay 20
	playmoncry SPECIES_LATIAS, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_ROUTE118_STEVEN, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox JadeSoar_Text_StevenWhatsThat, MSGBOX_DEFAULT
	closemessage
	call JadeSoar_EventScript_LatisFlyDown
	applymovement LOCALID_ROUTE118_STEVEN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox JadeSoar_Text_StevenTheyWantYou, MSGBOX_DEFAULT
	closemessage
	setvar VAR_ROUTE118_STATE, 1
	setflag FLAG_HIDE_ROUTE_118_STEVEN
	goto JadeSoar_EventScript_FlyToEonIsland
	end

@ A save already past Steven's scene: the Latis come without him (coord events on his trigger tiles).
JadeSoar_EventScript_Route118LatisLate::
	goto_if_set FLAG_JADE_LATI_CHOSEN, JadeSoar_EventScript_End
	lockall
	playmoncry SPECIES_LATIAS, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	call JadeSoar_EventScript_LatisFlyDown
	msgbox JadeSoar_Text_LatisBeckon, MSGBOX_DEFAULT
	closemessage
	goto JadeSoar_EventScript_FlyToEonIsland
	end

JadeSoar_EventScript_End::
	end

JadeSoar_EventScript_LatisFlyDown::
	addobject LOCALID_JADE_ROUTE118_LATIOS
	addobject LOCALID_JADE_ROUTE118_LATIAS
	applymovement LOCALID_JADE_ROUTE118_LATIOS, JadeSoar_Movement_LatiSwoopDown
	applymovement LOCALID_JADE_ROUTE118_LATIAS, JadeSoar_Movement_LatiSwoopDown
	waitmovement 0
	playmoncry SPECIES_LATIOS, CRY_MODE_NORMAL
	applymovement LOCALID_JADE_ROUTE118_LATIOS, Common_Movement_FaceRight
	applymovement LOCALID_JADE_ROUTE118_LATIAS, Common_Movement_FaceLeft
	waitmovement 0
	waitmoncry
	return

JadeSoar_EventScript_FlyToEonIsland::
	playse SE_M_FLY
	fadescreen FADE_TO_BLACK
	waitse
	setflag FLAG_JADE_LATI_SCENE
	warpsilent MAP_SOUTHERN_ISLAND_INTERIOR, 13, 16
	waitstate
	end

JadeSoar_Movement_LatiSwoopDown:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

@ ------------------------------------------------------------------ Southern Island
@ From SouthernIsland_Interior_OnTransition.
JadeSoar_EventScript_EonIslandSetup::
	setflag FLAG_HIDE_JADE_LATIS
	goto_if_unset FLAG_JADE_LATI_SCENE, Common_EventScript_NopReturn
	goto_if_set FLAG_JADE_LATI_CHOSEN, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_JADE_LATIS
	setvar VAR_TEMP_5, 1
	return

JadeSoar_EventScript_EonIslandArrive::
	lockall
	setvar VAR_TEMP_5, 2
	delay 30
	playmoncry SPECIES_LATIOS, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_JADE_EON_STEVEN, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox JadeSoar_Text_StevenEonIsland, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JADE_EON_STEVEN, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	releaseall
	end

JadeSoar_EventScript_EonSteven::
	lock
	faceplayer
	msgbox JadeSoar_Text_StevenGoToOne, MSGBOX_DEFAULT
	release
	end

@ The path out while the Latis wait.
JadeSoar_EventScript_EonIslandStay::
	lockall
	applymovement LOCALID_JADE_EON_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JadeSoar_Text_StevenWait, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	releaseall
	end

JadeSoar_EventScript_EonLatios::
	lock
	faceplayer
	setvar VAR_TEMP_6, SPECIES_LATIOS
	setvar VAR_TEMP_7, SPECIES_LATIAS
	setvar VAR_TEMP_8, LOCALID_JADE_EON_LATIOS
	setvar VAR_TEMP_9, LOCALID_JADE_EON_LATIAS
	goto JadeSoar_EventScript_EonLatiChoice
	end

JadeSoar_EventScript_EonLatias::
	lock
	faceplayer
	setvar VAR_TEMP_6, SPECIES_LATIAS
	setvar VAR_TEMP_7, SPECIES_LATIOS
	setvar VAR_TEMP_8, LOCALID_JADE_EON_LATIAS
	setvar VAR_TEMP_9, LOCALID_JADE_EON_LATIOS
	goto JadeSoar_EventScript_EonLatiChoice
	end

@ VAR_TEMP_6/7: the chosen and the other species; VAR_TEMP_8/9: their objects.
JadeSoar_EventScript_EonLatiChoice::
	playmoncry VAR_TEMP_6, CRY_MODE_NORMAL
	bufferspeciesname STR_VAR_1, VAR_TEMP_6
	msgbox JadeSoar_Text_TravelWithLati, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, JadeSoar_EventScript_EonLatiNotYet
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_TEMP_6
	givemon VAR_TEMP_6, 30
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, JadeSoar_EventScript_LatiToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, JadeSoar_EventScript_LatiToPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

JadeSoar_EventScript_EonLatiNotYet::
	msgbox JadeSoar_Text_LatiWaits, MSGBOX_DEFAULT
	release
	end

JadeSoar_EventScript_LatiToParty::
	call JadeSoar_EventScript_LatiJoinedFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeSoar_EventScript_OtherLatiLeaves
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto JadeSoar_EventScript_OtherLatiLeaves
	end

JadeSoar_EventScript_LatiToPC::
	call JadeSoar_EventScript_LatiJoinedFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeSoar_EventScript_LatiTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto JadeSoar_EventScript_LatiTransferredToPC
	end

JadeSoar_EventScript_LatiTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto JadeSoar_EventScript_OtherLatiLeaves
	end

JadeSoar_EventScript_LatiJoinedFanfare::
	bufferspeciesname STR_VAR_2, VAR_TEMP_6
	removeobject VAR_TEMP_8
	playfanfare MUS_OBTAIN_ITEM
	message JadeSoar_Text_LatiJoined
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, VAR_TEMP_6
	return

JadeSoar_EventScript_OtherLatiLeaves::
	setflag FLAG_JADE_LATI_CHOSEN
	clearflag FLAG_JADE_PARTNER_LATIAS
	call_if_eq VAR_TEMP_6, SPECIES_LATIAS, JadeSoar_EventScript_PartnerIsLatias
	clearflag FLAG_JADE_LATI_SCENE
	setflag FLAG_LANDMARK_SOUTHERN_ISLAND
	setvar VAR_TEMP_5, 3
	bufferspeciesname STR_VAR_1, VAR_TEMP_7
	playmoncry VAR_TEMP_7, CRY_MODE_NORMAL
	applymovement VAR_TEMP_9, JadeSoar_Movement_LatiFlyAway
	waitmovement 0
	removeobject VAR_TEMP_9
	waitmoncry
	copyvar VAR_0x8004, VAR_TEMP_7
	special JadeSoar_StartRoamer
	msgbox JadeSoar_Text_OtherLatiFlewOff, MSGBOX_DEFAULT
	applymovement LOCALID_JADE_EON_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	bufferspeciesname STR_VAR_2, VAR_TEMP_6
	msgbox JadeSoar_Text_StevenGivesFlute, MSGBOX_DEFAULT
	giveitem ITEM_EON_FLUTE
	msgbox JadeSoar_Text_StevenExplainsFlute, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JADE_EON_STEVEN, JadeSoar_Movement_StevenLeaves
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_JADE_EON_STEVEN
	release
	end

@ The soaring screen shows the Lati chosen here, wherever it is kept (src/jade_soar.c GetPartner).
JadeSoar_EventScript_PartnerIsLatias::
	setflag FLAG_JADE_PARTNER_LATIAS
	return

JadeSoar_Movement_LatiFlyAway:
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

JadeSoar_Movement_StevenLeaves:
	walk_down
	walk_down
	step_end

@ From SouthernIsland_Interior_EventScript_Lati (the stone) once a Lati is chosen: the Eon Ticket visit finds
@ the Soul Dew, as in ORAS.
JadeSoar_EventScript_EonStone::
	goto_if_unset FLAG_ENABLE_SHIP_SOUTHERN_ISLAND, SouthernIsland_Interior_EventScript_Sign
	goto_if_set FLAG_JADE_RECEIVED_SOUL_DEW, SouthernIsland_Interior_EventScript_Sign
	msgbox JadeSoar_Text_SoulDewGlints, MSGBOX_DEFAULT
	giveitem ITEM_SOUL_DEW
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_JADE_RECEIVED_SOUL_DEW
	releaseall
	end

@ From SouthernIsland_Exterior_OnTransition. Soaring can land here long before the Eon Ticket: the S.S. Tidal
@ only waits at the dock once the ticket's ship runs, so it can't sail the player to Lilycove early.
JadeSoar_EventScript_SouthernIslandShip::
	setflag FLAG_HIDE_JADE_SOUTHERN_ISLAND_SHIP
	goto_if_unset FLAG_ENABLE_SHIP_SOUTHERN_ISLAND, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_JADE_SOUTHERN_ISLAND_SHIP
	return

@ ------------------------------------------------------------------ after the Hall of Fame
@ From PlayersHouse_1F_EventScript_GetSSTicketAndSeeLatiTV, before the TV news: with a Lati chosen the other is
@ already roaming, so the broadcast and Emerald's roamer are skipped. Ends as the vanilla scene does.
JadeSoar_EventScript_SkipLatiTV::
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 4
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 4
	releaseall
	end

@ ------------------------------------------------------------------ texts
JadeSoar_Text_StevenWhatsThat:
	.string "STEVEN: …Did you hear that?\n"
	.string "Up there, above the trees!$"

JadeSoar_Text_StevenTheyWantYou:
	.string "STEVEN: LATIOS and LATIAS!\n"
	.string "The EON POKéMON of HOENN…\p"
	.string "They hardly ever let people see them.\n"
	.string "Yet they came straight to you.\p"
	.string "I think they want you to come with\n"
	.string "them, {PLAYER}{KUN}.\p"
	.string "Go on! I'll be right behind you.$"

JadeSoar_Text_LatisBeckon:
	.string "LATIOS and LATIAS are looking\n"
	.string "at {PLAYER}…\p"
	.string "They seem to want {PLAYER} to come\n"
	.string "with them!$"

JadeSoar_Text_StevenEonIsland:
	.string "STEVEN: So this is where they live…\n"
	.string "SOUTHERN ISLAND.\p"
	.string "LATIOS and LATIAS brought us all\n"
	.string "the way here.\p"
	.string "I think one of them wants to travel\n"
	.string "with you, {PLAYER}{KUN}.\p"
	.string "Go to the one you feel drawn to.$"

JadeSoar_Text_StevenGoToOne:
	.string "STEVEN: Go to the one you feel\n"
	.string "drawn to, {PLAYER}{KUN}.$"

JadeSoar_Text_StevenWait:
	.string "STEVEN: Wait, {PLAYER}{KUN}!\n"
	.string "LATIOS and LATIAS are waiting for you.$"

JadeSoar_Text_TravelWithLati:
	.string "{STR_VAR_1} is gazing at you…\p"
	.string "Will you travel with {STR_VAR_1}?$"

JadeSoar_Text_LatiWaits:
	.string "{STR_VAR_1} tilted its head\n"
	.string "and waited.$"

JadeSoar_Text_LatiJoined:
	.string "{STR_VAR_2} joined {PLAYER}!$"

JadeSoar_Text_OtherLatiFlewOff:
	.string "{STR_VAR_1} let out a soft cry…\p"
	.string "It flew off into the skies\n"
	.string "of HOENN!$"

JadeSoar_Text_StevenGivesFlute:
	.string "STEVEN: {STR_VAR_2} chose you,\n"
	.string "{PLAYER}{KUN}.\p"
	.string "The other one will roam HOENN now.\n"
	.string "You may meet it again someday.\p"
	.string "Here, take this. It should be yours.$"

JadeSoar_Text_StevenExplainsFlute:
	.string "STEVEN: That's the EON FLUTE.\p"
	.string "Play it anywhere you could use FLY,\n"
	.string "and {STR_VAR_2} will carry you\l"
	.string "through the skies of HOENN.\p"
	.string "You can land anywhere you've been\n"
	.string "on foot.\p"
	.string "Why not try it to fly home?\n"
	.string "I'll see you around, {PLAYER}{KUN}!$"

JadeSoar_Text_SoulDewGlints:
	.string "Something is glittering beside\n"
	.string "the stone…$"

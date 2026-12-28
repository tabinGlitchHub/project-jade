@ Project Jade (G25-k): the dark water off the Littleroot-Slateport Coast is the shadow of an island in the sky. Started by
@ JadeSkyIsle_GetStepScript (src/jade_sky_isle.c) the first time the player surfs into it; from then on the island is there to
@ land on while soaring.

JadeSkyIsle_EventScript_Shadow::
	lockall
	setweather WEATHER_SHADE
	doweather
	delay 50
	msgbox JadeSkyIsle_Text_SuddenlyDark, MSGBOX_DEFAULT
	closemessage
	playse SE_M_GUST
	delay 60
	msgbox JadeSkyIsle_Text_LookUp, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JADE_SEEN_SKY_ISLAND_SHADOW
	resetweather
	doweather
	delay 30
	releaseall
	end

JadeSkyIsle_Text_SuddenlyDark:
	.string "It suddenly got dark…\n"
	.string "But there isn't a cloud in the sky!\p"
	.string "It isn't the depth that's so dark here.\n"
	.string "It's a shadow! A huge one!$"

JadeSkyIsle_Text_LookUp:
	.string "{PLAYER} looked up.\p"
	.string "High above the sea, something enormous\n"
	.string "is floating… Is that a waterfall?\p"
	.string "On foot there's no way up there.\n"
	.string "But from the sky…$"

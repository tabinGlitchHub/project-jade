@ Project Jade (G31-a, user 2026-12-30: "make the world more lived in"): townsfolk talk about Jade's additions. Each is
@ called first from a vanilla NPC's script: when its condition holds it says its own line and ends the script,
@ else it returns and the NPC says its vanilla line. Flow 85 (lived-in world).

@ ---- the Theta chapter (VAR_JADE_THETA): while the meteors fall (CALLED..PROVEN) and after (DONE on)
JadeFolk_EventScript_FallarborGentleman::
	goto_if_ge VAR_JADE_THETA, JADE_THETA_DONE, JadeFolk_EventScript_FallarborGentlemanAfter
	goto_if_ge VAR_JADE_THETA, JADE_THETA_CALLED, JadeFolk_EventScript_FallarborGentlemanDuring
	return
JadeFolk_EventScript_FallarborGentlemanDuring::
	msgbox JadeFolk_Text_FallarborDuring, MSGBOX_NPC
	end
JadeFolk_EventScript_FallarborGentlemanAfter::
	msgbox JadeFolk_Text_FallarborAfter, MSGBOX_NPC
	end

JadeFolk_EventScript_MossdeepExpert::
	goto_if_ge VAR_JADE_THETA, JADE_THETA_DONE, JadeFolk_EventScript_MossdeepExpertAfter
	goto_if_ge VAR_JADE_THETA, JADE_THETA_CALLED, JadeFolk_EventScript_MossdeepExpertDuring
	return
JadeFolk_EventScript_MossdeepExpertDuring::
	msgbox JadeFolk_Text_MossdeepExpertDuring, MSGBOX_NPC
	end
JadeFolk_EventScript_MossdeepExpertAfter::
	msgbox JadeFolk_Text_MossdeepExpertAfter, MSGBOX_NPC
	end

JadeFolk_EventScript_MossdeepGirl::
	goto_if_ge VAR_JADE_THETA, JADE_THETA_DONE, JadeFolk_EventScript_MossdeepGirlAfter
	goto_if_ge VAR_JADE_THETA, JADE_THETA_CALLED, JadeFolk_EventScript_MossdeepGirlDuring
	return
JadeFolk_EventScript_MossdeepGirlDuring::
	msgbox JadeFolk_Text_MossdeepGirlDuring, MSGBOX_NPC
	end
JadeFolk_EventScript_MossdeepGirlAfter::
	msgbox JadeFolk_Text_MossdeepGirlAfter, MSGBOX_NPC
	end

JadeFolk_EventScript_LavaridgeExpert::
	goto_if_ge VAR_JADE_THETA, JADE_THETA_DONE, JadeFolk_EventScript_Return
	goto_if_lt VAR_JADE_THETA, JADE_THETA_CALLED, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_LavaridgeDuring, MSGBOX_NPC
	end

@ ---- the seasons (VAR_RESULT: 0 spring, 1 summer, 2 autumn, 3 winter; enum JadeSeason)
JadeFolk_EventScript_FortreeOldMan::
	specialvar VAR_RESULT, JadeSeason_GetCurrentForScript
	switch VAR_RESULT
	case 0, JadeFolk_EventScript_FortreeSpring
	case 2, JadeFolk_EventScript_FortreeAutumn
	case 3, JadeFolk_EventScript_FortreeWinter
	return
JadeFolk_EventScript_FortreeSpring::
	msgbox JadeFolk_Text_FortreeSpring, MSGBOX_NPC
	end
JadeFolk_EventScript_FortreeAutumn::
	msgbox JadeFolk_Text_FortreeAutumn, MSGBOX_NPC
	end
JadeFolk_EventScript_FortreeWinter::
	msgbox JadeFolk_Text_FortreeWinter, MSGBOX_NPC
	end

JadeFolk_EventScript_SlateportSailor::
	specialvar VAR_RESULT, JadeSeason_GetCurrentForScript
	goto_if_eq VAR_RESULT, 3, JadeFolk_EventScript_SlateportSailorWinter
	goto_if_eq VAR_RESULT, 1, JadeFolk_EventScript_SlateportSailorSummer
	return
JadeFolk_EventScript_SlateportSailorWinter::
	msgbox JadeFolk_Text_SlateportWinter, MSGBOX_NPC
	end
JadeFolk_EventScript_SlateportSailorSummer::
	msgbox JadeFolk_Text_SlateportSummer, MSGBOX_NPC
	end

JadeFolk_EventScript_PacifidlogFisherman::
	msgbox JadeFolk_Text_PacifidlogFisherman, MSGBOX_NPC
	end

@ ---- weather in battle (G26-e)
JadeFolk_EventScript_SlateportPokefan::
	msgbox JadeFolk_Text_BattleWeather, MSGBOX_NPC
	end

@ ---- soaring: the birds' seasons, the rustling clouds, the Mirage spots, Ho-Oh's rainbow
JadeFolk_EventScript_LilycoveSailor::
	goto_if_unset FLAG_SYS_GAME_CLEAR, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_BirdSeasons, MSGBOX_NPC
	end

JadeFolk_EventScript_FortreeMan::
	checkitem ITEM_EON_FLUTE
	goto_if_eq VAR_RESULT, FALSE, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_RustlingClouds, MSGBOX_NPC
	end

JadeFolk_EventScript_LilycoveDealer::
	checkitem ITEM_EON_FLUTE
	goto_if_eq VAR_RESULT, FALSE, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_MirageSpots, MSGBOX_NPC
	end

JadeFolk_EventScript_PacifidlogGirl::
	checkitem ITEM_RAINBOW_WING
	goto_if_eq VAR_RESULT, FALSE, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_Rainbow, MSGBOX_NPC
	end

@ ---- batch 2 (G31-b): Mewtwo's rumour, the hidden places, the surf race, Delibird's mail, quests, triples, sizes
JadeFolk_EventScript_VerdanturfMan::
	goto_if_set FLAG_JADE_MIRAGE_MEWTWO_MET, JadeFolk_EventScript_VerdanturfManAfter
	goto_if_unset FLAG_SYS_GAME_CLEAR, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_MewtwoRumour, MSGBOX_NPC
	end
JadeFolk_EventScript_VerdanturfManAfter::
	msgbox JadeFolk_Text_MewtwoGone, MSGBOX_NPC
	end

JadeFolk_EventScript_RustboroWoman::
	checkitem ITEM_EON_FLUTE
	goto_if_eq VAR_RESULT, FALSE, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_HiddenPlaces, MSGBOX_NPC
	end

JadeFolk_EventScript_DewfordWoman::
	msgbox JadeFolk_Text_SurfRace, MSGBOX_NPC
	end

JadeFolk_EventScript_MauvilleManiac::
	msgbox JadeFolk_Text_DelibirdMail, MSGBOX_NPC
	end

JadeFolk_EventScript_MauvilleWoman::
	goto_if_unset FLAG_RECEIVED_BIKE, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_Quests, MSGBOX_NPC
	end

JadeFolk_EventScript_RustboroBoy::
	goto_if_unset FLAG_BADGE06_GET, JadeFolk_EventScript_Return
	msgbox JadeFolk_Text_TripleGrass, MSGBOX_NPC
	end

JadeFolk_EventScript_VerdanturfCamper::
	msgbox JadeFolk_Text_Sizes, MSGBOX_NPC
	end

JadeFolk_EventScript_Return::
	return

JadeFolk_Text_FallarborDuring:
	.string "Shooting stars every night lately!\n"
	.string "PROF. COZMO says they're no ordinary\l"
	.string "meteors. He hasn't slept in days.$"

JadeFolk_Text_FallarborAfter:
	.string "The sky's quiet again. Whatever was\n"
	.string "falling on us, someone stopped it.\p"
	.string "PROF. COZMO keeps a piece of it\n"
	.string "under glass now.$"

JadeFolk_Text_MossdeepExpertDuring:
	.string "The SPACE CENTER's lights stay on all\n"
	.string "night. Something big is heading our\l"
	.string "way, they say. Something from space.$"

JadeFolk_Text_MossdeepExpertAfter:
	.string "One night the sky flashed green, and\n"
	.string "then… nothing fell. The SPACE CENTER\l"
	.string "people are smiling again.$"

JadeFolk_Text_MossdeepGirlDuring:
	.string "I saw a meteor fall into the sea\n"
	.string "past SOOTOPOLIS! I made a wish on it.$"

JadeFolk_Text_MossdeepGirlAfter:
	.string "My wish on that shooting star came\n"
	.string "true. The sky didn't fall on us!$"

JadeFolk_Text_LavaridgeDuring:
	.string "Even the hot springs shook last\n"
	.string "night. Was it the volcano, or\l"
	.string "something falling from the sky?$"

JadeFolk_Text_FortreeSpring:
	.string "Spring! The tree houses creak and\n"
	.string "the young POKéMON play on the bridges.$"

JadeFolk_Text_FortreeAutumn:
	.string "Leaves pile up on the walkways in\n"
	.string "autumn. Mind your step up here!$"

JadeFolk_Text_FortreeWinter:
	.string "Snow on the walkways! Some POKéMON\n"
	.string "only come down from the hills in\l"
	.string "winter, you know.$"

JadeFolk_Text_SlateportWinter:
	.string "Cold winds off the sea this time of\n"
	.string "year. The fish and the POKéMON change\l"
	.string "with the seasons too.$"

JadeFolk_Text_SlateportSummer:
	.string "Summer at last! Calm seas and clear\n"
	.string "skies. Best time of year for surfing.$"

JadeFolk_Text_PacifidlogFisherman:
	.string "What bites changes with the seasons.\n"
	.string "Fish the same spot in spring and in\l"
	.string "winter, you'll see!$"

JadeFolk_Text_BattleWeather:
	.string "Did you know? When it rains out here,\n"
	.string "it rains in battle too. Sand, snow,\l"
	.string "sun… Plan your team for the weather!$"

JadeFolk_Text_BirdSeasons:
	.string "Sailors say three great birds cross\n"
	.string "HOENN's skies, each in its season:\p"
	.string "ARTICUNO in winter, ZAPDOS in autumn,\n"
	.string "MOLTRES in summer. You'd have to fly\l"
	.string "up there to meet them.$"

JadeFolk_Text_RustlingClouds:
	.string "Flying on a LATI? Watch for clouds\n"
	.string "that rustle like tall grass.\p"
	.string "Rare flying POKéMON hide in them!$"

JadeFolk_Text_MirageSpots:
	.string "Some days, places show up on the sea\n"
	.string "that weren't there the day before.\p"
	.string "Islands, caves, forests… You can only\n"
	.string "find them from the sky.$"

JadeFolk_Text_Rainbow:
	.string "After the rain I saw a rainbow over\n"
	.string "MT. PYRE, and something golden flying\l"
	.string "under it!$"

JadeFolk_Text_MewtwoRumour:
	.string "My grandpa told a tale of a POKéMON\n"
	.string "made by people, which ran from them.\p"
	.string "He swore it hides on an island that\n"
	.string "comes and goes, far out at sea.\p"
	.string "Only someone who has met its\n"
	.string "ancestor would ever find it, he said.$"

JadeFolk_Text_MewtwoGone:
	.string "The sailors say the far islands feel\n"
	.string "empty now. Whatever lived there\l"
	.string "has moved on, away from people.$"

JadeFolk_Text_HiddenPlaces:
	.string "You fly with an EON POKéMON too?\p"
	.string "Then look for the places no map\n"
	.string "shows. Glades, dunes, a jungle…\p"
	.string "Each one has POKéMON you won't\n"
	.string "find anywhere else in HOENN.$"

JadeFolk_Text_SurfRace:
	.string "Have you heard? They race on the\n"
	.string "waves at SLATEPORT's beach now!\p"
	.string "Out along ROUTE 108 and back,\n"
	.string "on your own POKéMON. So exciting!$"

JadeFolk_Text_DelibirdMail:
	.string "A DELIBIRD came all the way to my\n"
	.string "door with a parcel today!\p"
	.string "Folks with a MAIL BOX get gifts\n"
	.string "now and then, wherever they walk.$"

JadeFolk_Text_Quests:
	.string "So many people need a hand lately.\p"
	.string "If someone asks you for help, your\n"
	.string "POKéNAV keeps it in the QUESTS log.$"

JadeFolk_Text_TripleGrass:
	.string "Two-on-two is nothing! On ROUTE 121\n"
	.string "there's dark grass where three\l"
	.string "wild POKéMON jump out at once!$"

JadeFolk_Text_Sizes:
	.string "No two POKéMON are quite the same\n"
	.string "size. My ZIGZAGOON is a tiny one!\p"
	.string "The big ones look huge in battle.\n"
	.string "Have you noticed?$"

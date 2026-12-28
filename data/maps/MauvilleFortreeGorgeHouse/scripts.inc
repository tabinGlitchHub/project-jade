@ Project Jade (G25-i): the house by the spring lake. The explorer in it knows of Treecko Village (G25-j):
@ only after this talk does the hidden landing south of Fortree show its "???" while soaring.
MauvilleFortreeGorgeHouse_MapScripts::
	.byte 0

MauvilleFortreeGorgeHouse_EventScript_Explorer::
	lock
	faceplayer
	goto_if_set FLAG_JADE_FOUND_FORTREE_LILYCOVE_JUNGLE, MauvilleFortreeGorgeHouse_EventScript_ExplorerFound
	goto_if_set FLAG_JADE_HEARD_OF_TREECKO_VILLAGE, MauvilleFortreeGorgeHouse_EventScript_ExplorerAgain
	msgbox MauvilleFortreeGorgeHouse_Text_TreeckoVillage, MSGBOX_DEFAULT
	setflag FLAG_JADE_HEARD_OF_TREECKO_VILLAGE
	release
	end

MauvilleFortreeGorgeHouse_EventScript_ExplorerAgain::
	msgbox MauvilleFortreeGorgeHouse_Text_SearchTheCove, MSGBOX_DEFAULT
	release
	end

MauvilleFortreeGorgeHouse_EventScript_ExplorerFound::
	goto_if_ge VAR_JADE_WEATHER_TAIL, JADE_TAIL_FIRST_DROP, JadeTail_EventScript_ExplorerSecret
	msgbox MauvilleFortreeGorgeHouse_Text_YouLandedThere, MSGBOX_DEFAULT
	release
	end

MauvilleFortreeGorgeHouse_Text_TreeckoVillage:
	.string "Oh! A visitor, all the way out here?\n"
	.string "You must have come down from the sky!\p"
	.string "I'm an explorer. For years I've looked\n"
	.string "for one place on no map of HOENN:\l"
	.string "a village where wild TREECKO live.\p"
	.string "My grandfather swore he saw it. Little\n"
	.string "houses, high up among giant trees.\p"
	.string "People built them. It's an old town,\n"
	.string "abandoned long, long ago. The TREECKO\l"
	.string "moved in and made it their own.\p"
	.string "He came ashore in a small cove, just\n"
	.string "west of MT. PYRE, and walked into the\l"
	.string "jungle that runs up to FORTREE.\p"
	.string "On foot I never found a way in.\n"
	.string "But you can fly… Look for that cove!$"

MauvilleFortreeGorgeHouse_Text_SearchTheCove:
	.string "A small sandy cove, west of MT. PYRE.\n"
	.string "From there, into the jungle!\p"
	.string "If TREECKO VILLAGE is real, that's\n"
	.string "where the trail begins.\p"
	.string "Grandfather's notebook has one odd\n"
	.string "line about the village.\p"
	.string "“Never mind the sky.\n"
	.string "Watch the old one's tail.”$"

MauvilleFortreeGorgeHouse_Text_YouLandedThere:
	.string "You found the cove?! Then grandfather\n"
	.string "was telling the truth all along!\p"
	.string "Those houses are what's left of an\n"
	.string "old town. The people went away, and\l"
	.string "the TREECKO turned it into dens.\p"
	.string "Tread softly in that jungle. The\n"
	.string "TREECKO have stayed hidden for a\l"
	.string "reason, I'm sure of it.$"

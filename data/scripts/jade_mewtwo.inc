@ Project Jade (G13-n, user 2026-12-30): Mewtwo's retreat on a Mirage island (src/jade_mirage.c, flow 60, QUEST_MEWTWO).

@ Lilycove's harbor sailor, once the player has caught Mew: a hint, and the quest starts.
JadeMewtwo_EventScript_SailorHint::
	goto_if_unset FLAG_CAUGHT_MEW, JadeMewtwo_EventScript_Return
	goto_if_set FLAG_JADE_MIRAGE_MEWTWO_MET, JadeMewtwo_EventScript_Return
	quest_getstate QUEST_MEWTWO
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeMewtwo_EventScript_Return
	msgbox JadeMewtwo_Text_SailorHint, MSGBOX_DEFAULT
	closemessage
	quest_start QUEST_MEWTWO
JadeMewtwo_EventScript_Return::
	return

@ The island map, on landing: the presence, every time while Mewtwo is still there.
JadeMewtwo_EventScript_Presence::
	setvar VAR_TEMP_1, 1
	specialvar VAR_RESULT, JadeMirage_IsMewtwoIslandToday
	goto_if_eq VAR_RESULT, FALSE, JadeMewtwo_EventScript_PresenceEnd
	lockall
	msgbox JadeMewtwo_Text_Presence, MSGBOX_DEFAULT
	releaseall
JadeMewtwo_EventScript_PresenceEnd::
	end

@ After Mewtwo was beaten (CB2_EndWildBattle).
JadeMirage_EventScript_MewtwoLeft::
	lockall
	msgbox JadeMewtwo_Text_Left, MSGBOX_DEFAULT
	releaseall
	end

JadeMewtwo_Text_SailorHint:
	.string "Is that a MEW with you? So the old\n"
	.string "tales were true after all…\p"
	.string "Sailors tell another one. Far out at\n"
	.string "sea there's an island that shows itself\l"
	.string "only on some days.\p"
	.string "Something strong rests there, they say,\n"
	.string "far away from people.\p"
	.string "If you can fly over the sea, you might\n"
	.string "get the chance to meet it.$"

JadeMewtwo_Text_Presence:
	.string "A mysterious, strong presence\n"
	.string "fills this island…$"

JadeMewtwo_Text_Left:
	.string "MEWTWO has left this region to escape\n"
	.string "the humans once again…$"

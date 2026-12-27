@ Project Jade (goal 24): AUTOSAVE (src/jade_game_options.c), after healing or a BADGE. No button to press.
JadeAutosave_EventScript_Save::
	lockall
	message JadeAutosave_Text_Saving
	waitmessage
	callnative JadeAutosave_Save
	goto_if_eq VAR_RESULT, FALSE, JadeAutosave_EventScript_Failed
	playse SE_SAVE
	waitse
	closemessage
	releaseall
	end

JadeAutosave_EventScript_Failed::
	msgbox gText_SaveError, MSGBOX_DEFAULT
	releaseall
	end

JadeAutosave_Text_Saving:
	.string "Autosave: SAVING…\n"
	.string "DON'T TURN OFF THE POWER.$"

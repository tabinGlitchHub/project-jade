@ Project Jade (G24-h): after the first BADGE, PROF. BIRCH updates the POKéDEX to analyse types in battle
@ (src/jade_game_options.c, JadeTypeAnalysis_GetStepScript). There's no POKéNAV yet: the POKéDEX itself rings.
JadeTypeAnalysis_EventScript_BirchCall::
	lockall
	pokenavcall JadeTypeAnalysis_Text_BirchCall
	waitmessage
	closemessage
	setflag FLAG_JADE_TYPE_ANALYSIS
	callnative JadeTypeAnalysis_DefaultTypeIcons
	playfanfare MUS_OBTAIN_ITEM
	message JadeTypeAnalysis_Text_Updated
	waitmessage
	waitfanfare
	msgbox JadeTypeAnalysis_Text_Options, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

JadeTypeAnalysis_Text_BirchCall:
	.string "The POKéDEX is ringing!\p"
	.string "PROF. BIRCH: Hi, {PLAYER}{KUN}!\n"
	.string "Can you hear me?\p"
	.string "I built a little speaker into your\n"
	.string "POKéDEX. Handy, isn't it?\p"
	.string "I hear you've won the STONE BADGE!\n"
	.string "Congratulations!\p"
	.string "That calls for something new.\n"
	.string "I've just updated your POKéDEX!\p"
	.string "It can now analyse the types of\n"
	.string "POKéMON while you're in battle.\p"
	.string "It'll tell you how well a move\n"
	.string "works on POKéMON you've met.\p"
	.string "Good luck out there, {PLAYER}{KUN}!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

JadeTypeAnalysis_Text_Updated:
	.string "{PLAYER}'s POKéDEX can now analyse\n"
	.string "types in battle!$"

JadeTypeAnalysis_Text_Options:
	.string "Look under OPTIONS, on the BATTLE\n"
	.string "page, to choose what it shows.$"

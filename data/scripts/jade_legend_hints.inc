@ Project Jade (G19-t, flow 85): two quest-log hints for legendaries the user placed (QUEST_DRAFTS.md §9b, §9c).
@ Voice of the Forest (QUEST_CELEBI): the man of FortreeCity_House5, after The Thousand-Year Tree, The Bad Omen and the
@ Hall of Fame.
@ The Wishing Star (QUEST_JIRACHI): Prof. Cozmo in Fallarbor, after the Hall of Fame.
@ Each is called first in that person's talk: it returns when it has nothing to say, else talks and ends the script.
@ The stage ends by itself when the static is caught or beaten (its HIDE flag, see jade/tools/quest_apply.py STATIC_DONE).
@ All texts are Claude's, waiting for the user's word.

JadeHints_EventScript_ForestVoice::
	goto_if_unset FLAG_SYS_GAME_CLEAR, JadeHints_EventScript_Return
	quest_getstate QUEST_ROGUE_SHIFTRY
	goto_if_ne VAR_RESULT, QUEST_STATE_DONE, JadeHints_EventScript_Return
	quest_getstate QUEST_ABSOL_OMEN @ before it the man waits outside, and while it runs he is away
	goto_if_ne VAR_RESULT, QUEST_STATE_DONE, JadeHints_EventScript_Return
	quest_getstate QUEST_CELEBI
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeHints_EventScript_ForestVoiceAgain
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeHints_EventScript_Return
	lock
	faceplayer
	msgbox JadeHints_Text_ForestVoice, MSGBOX_DEFAULT
	quest_start QUEST_CELEBI
	release
	end

JadeHints_EventScript_ForestVoiceAgain::
	lock
	faceplayer
	msgbox JadeHints_Text_ForestVoiceAgain, MSGBOX_DEFAULT
	release
	end

JadeHints_EventScript_WishingStar::
	goto_if_unset FLAG_SYS_GAME_CLEAR, JadeHints_EventScript_Return
	quest_getstate QUEST_JIRACHI
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeHints_EventScript_WishingStarAgain
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeHints_EventScript_Return
	msgbox JadeHints_Text_WishingStar, MSGBOX_DEFAULT
	quest_start QUEST_JIRACHI
	release
	end

JadeHints_EventScript_WishingStarAgain::
	msgbox JadeHints_Text_WishingStarAgain, MSGBOX_DEFAULT
	release
	end

JadeHints_EventScript_Return::
	return

JadeHints_Text_ForestVoice:
	.string "You went into the old forest on\n"
	.string "ROUTE 120, didn't you?\p"
	.string "My grandmother used to say that the\n"
	.string "great tree had a guardian once.\p"
	.string "The voice of the forest, she called it.\n"
	.string "A small thing that could fly through\l"
	.string "time itself.\p"
	.string "One day it left the tree and slipped\n"
	.string "away, to the cave where all things\l"
	.string "began.\p"
	.string "The CAVE OF ORIGIN, in SOOTOPOLIS…\n"
	.string "Maybe it's still waiting down there.$"

JadeHints_Text_ForestVoiceAgain:
	.string "The voice of the forest…\n"
	.string "My grandmother said it went to the\l"
	.string "CAVE OF ORIGIN, deep below.$"

@ Cozmo: lock and faceplayer are done by his own script.
JadeHints_Text_WishingStar:
	.string "Ah, the CHAMPION!\n"
	.string "Have you heard the old tale of the\l"
	.string "wishing star?\p"
	.string "Long ago a star fell from the sky.\n"
	.string "It sleeps for a thousand years, and\l"
	.string "wakes to grant wishes.\p"
	.string "The tale says it sleeps where the\n"
	.string "meteors fell, behind the falling water.\p"
	.string "METEOR FALLS, surely!\n"
	.string "If only I were young enough to look.$"

JadeHints_Text_WishingStarAgain:
	.string "The wishing star sleeps in METEOR\n"
	.string "FALLS, behind the falling water.\p"
	.string "Will you tell me if you find it?$"

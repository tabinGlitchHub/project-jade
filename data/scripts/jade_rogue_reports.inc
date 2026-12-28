@ Project Jade (G19-l, flow 85): rogue reports that repeat (src/jade_rogue_reports.c). While the player holds the
@ champion title, PROF. BIRCH calls about a rogue at one of 9 spots; defeating or catching it drops Exp. Candies, an
@ item and mints, and BIRCH's next call sends the money.

@ JadeRogueReports_GetStepScript opened the report: VAR_0x8004 the slot; STR_VAR_1 the species, STR_VAR_2 the spot,
@ STR_VAR_3 the tier.
JadeRogueReport_EventScript_ReportCall::
	lockall
	pokenavcall JadeRogueReport_Text_ReportCall
	waitmessage
	closemessage
	special JadeRogueReports_StartQuest
	releaseall
	end

@ The rogue's object on every map that has a spawn tile. JadeRogueReports_OnMapLoad moves it there and gives it the
@ rogue's sprite, or hides it (FLAG_JADE_ROGUE_HIDE) when no report is open on this map.
JadeRogueReport_EventScript_Rogue::
	lock
	faceplayer
	special JadeRogueReports_FindHere
	goto_if_eq VAR_RESULT, FALSE, JadeRogueReport_EventScript_Release
	waitse
	playmoncry VAR_0x8005, CRY_MODE_ENCOUNTER
	msgbox JadeRogueReport_Text_Glares, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	special JadeRogueReports_SetupBattle
	special BattleSetup_StartJadeRogueBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, JadeRogueReport_EventScript_Stopped
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeRogueReport_EventScript_Stopped
JadeRogueReport_EventScript_Release::
	release
	end

JadeRogueReport_EventScript_Stopped::
	setflag FLAG_JADE_ROGUE_HIDE
	removeobject VAR_LAST_TALKED
	special JadeRogueReports_RollRewards
	msgbox JadeRogueReport_Text_LeftBehind, MSGBOX_DEFAULT
JadeRogueReport_EventScript_NextReward::
	special JadeRogueReports_NextReward
	goto_if_eq VAR_RESULT, FALSE, JadeRogueReport_EventScript_RewardCall
	giveitem VAR_0x8000, VAR_0x8001
	goto JadeRogueReport_EventScript_NextReward

JadeRogueReport_EventScript_RewardCall::
	special JadeRogueReports_BufferMoney
	pokenavcall JadeRogueReport_Text_RewardCall
	waitmessage
	closemessage
	playse SE_SHOP
	special JadeRogueReports_PayAndClose
	waitse
	release
	end

JadeRogueReport_Text_ReportCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}! It's BIRCH.\n"
	.string "A Rogue POKéMON has been reported!\p"
	.string "It was seen at\n"
	.string "{STR_VAR_2}.\p"
	.string "It's a {STR_VAR_1}, glowing with a\n"
	.string "strange aura… A tier {STR_VAR_3} Rogue!\p"
	.string "It's far stronger than a wild one.\n"
	.string "As CHAMPION, please stop it!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

JadeRogueReport_Text_Glares:
	.string "The Rogue {STR_VAR_1} is glowing\n"
	.string "with a strange aura!$"

JadeRogueReport_Text_LeftBehind:
	.string "The Rogue's aura faded away…\p"
	.string "It left something behind!$"

JadeRogueReport_Text_RewardCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: You stopped the Rogue\n"
	.string "{STR_VAR_1}? Wonderful, {PLAYER}{KUN}!\p"
	.string "The POKéMON LEAGUE sent a reward.\n"
	.string "I'm passing it on: ¥{STR_VAR_2}!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

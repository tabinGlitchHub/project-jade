@ Project Jade (G25-d, G25-e; flow 85): the quest givers' quests (jade/docs/design/QUEST_DRAFTS.md §6).
@ Each quest keeps its progress in its stage (quest_getstage); the flags 0xB3F-0xB38 hold what a stage can't
@ (which stones and bottles were found, where the Nosepass went, the Big Pearl). Objects are shown from the maps'
@ OnTransition with temp flags. Step triggers: src/jade_givers.c.

JadeGivers_EventScript_Return::
	return

@ ---------------------------------------------------------------------------------------------------------------
@ Still hiding (QUEST_STILL_HIDING): 0 find the others in Oldale, 1 back to the boy.
@ Route 101: the boy (FLAG_TEMP_11) leaves once it's done; his friend (FLAG_TEMP_12) only comes in the scene.
@ Oldale: the friend by the POKé MART (FLAG_TEMP_11) at stage 0.

JadeGivers_EventScript_Route101Setup::
	setflag FLAG_TEMP_12
	quest_getstate QUEST_STILL_HIDING
	goto_if_ne VAR_RESULT, QUEST_STATE_DONE, JadeGivers_EventScript_Return
	setflag FLAG_TEMP_11
	return

JadeGivers_EventScript_OldaleSetup::
	setflag FLAG_TEMP_11
	quest_getstate QUEST_STILL_HIDING
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_Return
	quest_getstage QUEST_STILL_HIDING
	goto_if_ne VAR_RESULT, 0, JadeGivers_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeGivers_EventScript_HidingBoy::
	lock
	faceplayer
	quest_getstate QUEST_STILL_HIDING
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_HidingBoyWaiting
	msgbox Route101_Text_HidingBoy, MSGBOX_DEFAULT
	goto_if_unset FLAG_SYS_POKEMON_GET, JadeGivers_EventScript_ReleaseEnd
	msgbox JadeGivers_Text_HidingBoyAsks, MSGBOX_DEFAULT
	quest_start QUEST_STILL_HIDING
	release
	end

JadeGivers_EventScript_HidingBoyWaiting::
	quest_getstage QUEST_STILL_HIDING
	goto_if_eq VAR_RESULT, 1, JadeGivers_EventScript_FoundYouTalk
	msgbox JadeGivers_Text_HidingBoyWaiting, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_ReleaseEnd::
	release
	end

JadeGivers_EventScript_OldaleSeeker::
	lock
	faceplayer
	msgbox JadeGivers_Text_SeekerForgot, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OLDALE_SEEKER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeGivers_Text_SeekerGoes, MSGBOX_DEFAULT
	closemessage
	@ Off south, toward Route 101: round the player if they stand below her.
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 8, JadeGivers_EventScript_SeekerRunsRight
	call_if_ne VAR_0x8005, 8, JadeGivers_EventScript_SeekerRunsDown
	removeobject LOCALID_OLDALE_SEEKER
	quest_setstage QUEST_STILL_HIDING, 1
	release
	end

@ Talked to at stage 1 before the step trigger: the same scene.
JadeGivers_EventScript_FoundYouTalk::
	closemessage
	goto JadeGivers_EventScript_FoundYouScene

@ The step trigger (src/jade_givers.c): the player within 3 tiles of the boy.
JadeGivers_EventScript_FoundYou::
	lockall
JadeGivers_EventScript_FoundYouScene::
	addobject LOCALID_ROUTE101_SEEKER
	setvar VAR_0x8004, LOCALID_ROUTE101_SEEKER
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 25
	special JadeGivers_BuildWalk
	applymovement LOCALID_ROUTE101_SEEKER, gJadeGiversWalk
	waitmovement 0
	applymovement LOCALID_ROUTE101_SEEKER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox JadeGivers_Text_FoundYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE101_HIDING_BOY, JadeGivers_Movement_Startled
	waitmovement 0
	msgbox JadeGivers_Text_BoyWon, MSGBOX_DEFAULT
	msgbox JadeGivers_Text_SeekerFine, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE101_HIDING_BOY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JadeGivers_Text_BoyPrize, MSGBOX_DEFAULT
	giveitem ITEM_SMOKE_BALL
	closemessage
	@ Off east together: she leads, he follows.
	setvar VAR_0x8004, LOCALID_ROUTE101_SEEKER
	setvar VAR_0x8005, 13
	setvar VAR_0x8006, 26
	special JadeGivers_BuildWalk
	applymovement LOCALID_ROUTE101_SEEKER, gJadeGiversWalk
	waitmovement 0
	removeobject LOCALID_ROUTE101_SEEKER
	setvar VAR_0x8004, LOCALID_ROUTE101_HIDING_BOY
	setvar VAR_0x8005, 13
	setvar VAR_0x8006, 26
	special JadeGivers_BuildWalk
	applymovement LOCALID_ROUTE101_HIDING_BOY, gJadeGiversWalk
	waitmovement 0
	removeobject LOCALID_ROUTE101_HIDING_BOY
	quest_complete QUEST_STILL_HIDING
	releaseall
	end

JadeGivers_EventScript_SeekerRunsRight::
	applymovement LOCALID_OLDALE_SEEKER, JadeGivers_Movement_SeekerRight
	waitmovement 0
	return

JadeGivers_EventScript_SeekerRunsDown::
	applymovement LOCALID_OLDALE_SEEKER, JadeGivers_Movement_SeekerDown
	waitmovement 0
	return

JadeGivers_Movement_SeekerRight:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

JadeGivers_Movement_SeekerDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

JadeGivers_EventScript_SeekerTalk::
	msgbox JadeGivers_Text_FoundYou, MSGBOX_NPC
	end

JadeGivers_Movement_Startled:
	emote_exclamation_mark
	jump_in_place_down
	step_end

JadeGivers_Text_HidingBoyAsks:
	.string "…But it's awfully quiet.\p"
	.string "The others went toward OLDALE TOWN\n"
	.string "to count. Ages ago.\p"
	.string "Could you go and see if they're\n"
	.string "close? Don't give me away!$"

JadeGivers_Text_HidingBoyWaiting:
	.string "Shh! Did you find them?\n"
	.string "Are they close? I can't look!$"

JadeGivers_Text_SeekerForgot:
	.string "Hide-and-seek? With TIMMY?\p"
	.string "…Oh no. That was this MORNING.\n"
	.string "We went home for lunch and\l"
	.string "forgot all about him!$"

JadeGivers_Text_SeekerGoes:
	.string "Is he still hiding?! I'll go and\n"
	.string "find him.\p"
	.string "Don't tell him where I'm coming\n"
	.string "from!$"

JadeGivers_Text_FoundYou:
	.string "FOUND YOU!$"

JadeGivers_Text_BoyWon:
	.string "Aww! …Wait.\p"
	.string "You only found me because\n"
	.string "{PLAYER} told you!\p"
	.string "That means I WON, right?$"

JadeGivers_Text_SeekerFine:
	.string "…Fine. You won.\n"
	.string "You win a whole day of hiding.$"

JadeGivers_Text_BoyPrize:
	.string "Here, a prize for my helper!\p"
	.string "It's what I use to sneak away\n"
	.string "from wild POKéMON!$"

@ ---------------------------------------------------------------------------------------------------------------
@ The pond sketchbook (QUEST_POND_SKETCHBOOK): stage = the page (0-11); one page a day (FLAG_DAILY_JADE_SKETCH).

JadeGivers_EventScript_Artist::
	lock
	faceplayer
	quest_getstate QUEST_POND_SKETCHBOOK
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeGivers_EventScript_ArtistDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_ArtistPage
	msgbox Route102_Text_SketchGirl, MSGBOX_DEFAULT
	msgbox JadeGivers_Text_ArtistAsks, MSGBOX_DEFAULT
	quest_start QUEST_POND_SKETCHBOOK
	goto JadeGivers_EventScript_ArtistPage

JadeGivers_EventScript_ArtistPage::
	special JadeGivers_SketchCheck
	goto_if_set FLAG_DAILY_JADE_SKETCH, JadeGivers_EventScript_ArtistTomorrow
	goto_if_eq VAR_RESULT, FALSE, JadeGivers_EventScript_ArtistNeeds
	quest_getstage QUEST_POND_SKETCHBOOK
	goto_if_ne VAR_RESULT, 11, JadeGivers_EventScript_ArtistDraw
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, JadeGivers_EventScript_ArtistNoRoom
JadeGivers_EventScript_ArtistDraw::
	msgbox JadeGivers_Text_HoldStill, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SCRATCH
	fadescreenswapbuffers FADE_TO_WHITE
	delay 20
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	msgbox JadeGivers_Text_PageDone, MSGBOX_DEFAULT
	setflag FLAG_DAILY_JADE_SKETCH
	quest_getstage QUEST_POND_SKETCHBOOK
	call_if_eq VAR_RESULT, 0, JadeGivers_EventScript_GiveNetBall
	call_if_eq VAR_RESULT, 2, JadeGivers_EventScript_GiveNetBall
	call_if_eq VAR_RESULT, 4, JadeGivers_EventScript_GiveNetBall
	call_if_eq VAR_RESULT, 6, JadeGivers_EventScript_GiveNetBall
	call_if_eq VAR_RESULT, 8, JadeGivers_EventScript_GiveNetBall
	call_if_eq VAR_RESULT, 10, JadeGivers_EventScript_GiveNetBall
	quest_getstage QUEST_POND_SKETCHBOOK
	call_if_eq VAR_RESULT, 1, JadeGivers_EventScript_GiveDiveBall
	call_if_eq VAR_RESULT, 3, JadeGivers_EventScript_GiveDiveBall
	call_if_eq VAR_RESULT, 5, JadeGivers_EventScript_GiveDiveBall
	call_if_eq VAR_RESULT, 7, JadeGivers_EventScript_GiveDiveBall
	call_if_eq VAR_RESULT, 9, JadeGivers_EventScript_GiveDiveBall
	call_if_eq VAR_RESULT, 11, JadeGivers_EventScript_GiveDiveBall
	quest_getstage QUEST_POND_SKETCHBOOK
	goto_if_eq VAR_RESULT, 11, JadeGivers_EventScript_BookFull
	quest_advance QUEST_POND_SKETCHBOOK
	release
	end

JadeGivers_EventScript_GiveNetBall::
	giveitem ITEM_NET_BALL
	return

JadeGivers_EventScript_GiveDiveBall::
	giveitem ITEM_DIVE_BALL
	return

JadeGivers_EventScript_BookFull::
	msgbox JadeGivers_Text_BookFull, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message JadeGivers_Text_ReceivedEgg
	waitfanfare
	giveegg SPECIES_SMEARGLE
	quest_complete QUEST_POND_SKETCHBOOK
	release
	end

JadeGivers_EventScript_ArtistNoRoom::
	msgbox JadeGivers_Text_ArtistNoRoom, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_ArtistNeeds::
	msgbox JadeGivers_Text_ArtistNeeds, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_ArtistTomorrow::
	msgbox JadeGivers_Text_ArtistTomorrow, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_ArtistDone::
	msgbox JadeGivers_Text_ArtistDone, MSGBOX_DEFAULT
	release
	end

JadeGivers_Text_ArtistAsks:
	.string "…Oh! Your POKéMON sit still\n"
	.string "when you're with them, don't they?\p"
	.string "Could you show me some? A new\n"
	.string "one each day, for a new page!$"

JadeGivers_Text_ArtistNeeds:
	.string "Page {STR_VAR_2} is for a {STR_VAR_1}.\p"
	.string "Could you bring one by? Any of\n"
	.string "its family will do!$"

JadeGivers_Text_HoldStill:
	.string "Oh! A {STR_VAR_1}! Can it stay\n"
	.string "right there? Just like that!$"

JadeGivers_Text_PageDone:
	.string "Done! Page {STR_VAR_2}!\n"
	.string "Here, for sitting so nicely.$"

JadeGivers_Text_ArtistTomorrow:
	.string "That's today's page done!\p"
	.string "Tomorrow's is for a {STR_VAR_1}.\n"
	.string "See you then!$"

JadeGivers_Text_ArtistNoRoom:
	.string "This is the last page!\p"
	.string "When my book is full, I'd like to\n"
	.string "give you something special.\p"
	.string "Could you make room in your party\n"
	.string "first?$"

JadeGivers_Text_BookFull:
	.string "My book is full! No more ripples!\p"
	.string "…The POKéMON who taught me to draw\n"
	.string "would love you.\p"
	.string "Take her EGG.$"

JadeGivers_Text_ReceivedEgg:
	.string "{PLAYER} received the EGG.$"

JadeGivers_Text_ArtistDone:
	.string "I look at my sketchbook every night.\n"
	.string "Every page sat still for me!$"

@ ---------------------------------------------------------------------------------------------------------------
@ The ball that wouldn't close (QUEST_OPEN_BALL): 0 the three stones, 1 the old Nosepass, 2 back to the engineer.
@ Route 116: stones FLAG_TEMP_16-18 at stages 0-1, the Nosepass and its ball FLAG_TEMP_19 at stages 0-1.
@ The engineer's house: the Nosepass by the window (FLAG_TEMP_11) once FLAG_JADE_OPEN_BALL_NOSEPASS_HOME is set.

JadeGivers_EventScript_Route116Setup::
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	quest_getstate QUEST_OPEN_BALL
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_Return
	quest_getstage QUEST_OPEN_BALL
	goto_if_ge VAR_RESULT, 2, JadeGivers_EventScript_Return
	clearflag FLAG_TEMP_16
	clearflag FLAG_TEMP_17
	clearflag FLAG_TEMP_18
	clearflag FLAG_TEMP_19
	return

JadeGivers_EventScript_EngineerHouseSetup::
	setflag FLAG_TEMP_11
	goto_if_unset FLAG_JADE_OPEN_BALL_NOSEPASS_HOME, JadeGivers_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeGivers_EventScript_Engineer::
	lock
	faceplayer
	quest_getstate QUEST_OPEN_BALL
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeGivers_EventScript_EngineerDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_EngineerActive
	msgbox RustboroCity_House4_Text_Engineer, MSGBOX_DEFAULT
	goto_if_unset FLAG_BADGE01_GET, JadeGivers_EventScript_ReleaseEnd
	msgbox JadeGivers_Text_EngineerAsks, MSGBOX_DEFAULT
	quest_start QUEST_OPEN_BALL
	release
	end

JadeGivers_EventScript_EngineerActive::
	quest_getstage QUEST_OPEN_BALL
	goto_if_eq VAR_RESULT, 2, JadeGivers_EventScript_EngineerTold
	goto_if_eq VAR_RESULT, 3, JadeGivers_EventScript_EngineerPolishing
	msgbox JadeGivers_Text_EngineerWaiting, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_EngineerTold::
	goto_if_set FLAG_JADE_OPEN_BALL_NOSEPASS_HOME, JadeGivers_EventScript_EngineerCameHome
	msgbox JadeGivers_Text_EngineerItChoseYou, MSGBOX_DEFAULT
	goto JadeGivers_EventScript_EngineerRough

JadeGivers_EventScript_EngineerCameHome::
	msgbox JadeGivers_Text_EngineerCameHome, MSGBOX_DEFAULT
@ The stone comes after Surf (user, 2027-01-01): the stones it left are rough yet; he polishes one by the 5th Badge.
JadeGivers_EventScript_EngineerRough::
	msgbox JadeGivers_Text_EngineerRough, MSGBOX_DEFAULT
	quest_advance QUEST_OPEN_BALL
	goto_if_set FLAG_BADGE05_GET, JadeGivers_EventScript_EngineerStones
	msgbox JadeGivers_Text_EngineerComeBack, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_EngineerPolishing::
	goto_if_set FLAG_BADGE05_GET, JadeGivers_EventScript_EngineerPolished
	msgbox JadeGivers_Text_EngineerStillPolishing, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_EngineerPolished::
	msgbox JadeGivers_Text_EngineerPolished, MSGBOX_DEFAULT
JadeGivers_EventScript_EngineerStones::
	msgbox JadeGivers_Text_EngineerPickStone, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 0xFF, 0, DYN_MULTICHOICE_CB_NONE, JadeGivers_Text_FireStone, JadeGivers_Text_WaterStone, JadeGivers_Text_ThunderStone
	switch VAR_RESULT
	case 0, JadeGivers_EventScript_GiveFireStone
	case 1, JadeGivers_EventScript_GiveWaterStone
	case 2, JadeGivers_EventScript_GiveThunderStone
	goto JadeGivers_EventScript_GiveFireStone

JadeGivers_EventScript_GiveFireStone::
	giveitem ITEM_FIRE_STONE
	goto JadeGivers_EventScript_EngineerFinish

JadeGivers_EventScript_GiveWaterStone::
	giveitem ITEM_WATER_STONE
	goto JadeGivers_EventScript_EngineerFinish

JadeGivers_EventScript_GiveThunderStone::
	giveitem ITEM_THUNDER_STONE
JadeGivers_EventScript_EngineerFinish::
	quest_complete QUEST_OPEN_BALL
	release
	end

JadeGivers_EventScript_EngineerDone::
	goto_if_set FLAG_JADE_OPEN_BALL_NOSEPASS_HOME, JadeGivers_EventScript_EngineerDoneHome
	msgbox JadeGivers_Text_EngineerDoneAway, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_EngineerDoneHome::
	msgbox JadeGivers_Text_EngineerDoneHome, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_HomeNosepass::
	lock
	playmoncry SPECIES_NOSEPASS, CRY_MODE_NORMAL
	msgbox JadeGivers_Text_HomeNosepass, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JadeGivers_EventScript_Stone1::
	setvar VAR_0x8004, 1
	goto_if_set FLAG_JADE_OPEN_BALL_STONE_1, JadeGivers_EventScript_StoneSeen
	setflag FLAG_JADE_OPEN_BALL_STONE_1
	goto JadeGivers_EventScript_StoneNew

JadeGivers_EventScript_Stone2::
	setvar VAR_0x8004, 2
	goto_if_set FLAG_JADE_OPEN_BALL_STONE_2, JadeGivers_EventScript_StoneSeen
	setflag FLAG_JADE_OPEN_BALL_STONE_2
	goto JadeGivers_EventScript_StoneNew

JadeGivers_EventScript_Stone3::
	setvar VAR_0x8004, 3
	goto_if_set FLAG_JADE_OPEN_BALL_STONE_3, JadeGivers_EventScript_StoneSeen
	setflag FLAG_JADE_OPEN_BALL_STONE_3
	goto JadeGivers_EventScript_StoneNew

JadeGivers_EventScript_StoneSeen::
	msgbox JadeGivers_Text_Stone, MSGBOX_SIGN
	end

JadeGivers_EventScript_StoneNew::
	lockall
	msgbox JadeGivers_Text_Stone, MSGBOX_DEFAULT
	goto_if_unset FLAG_JADE_OPEN_BALL_STONE_1, JadeGivers_EventScript_StoneMore
	goto_if_unset FLAG_JADE_OPEN_BALL_STONE_2, JadeGivers_EventScript_StoneMore
	goto_if_unset FLAG_JADE_OPEN_BALL_STONE_3, JadeGivers_EventScript_StoneMore
	msgbox JadeGivers_Text_StoneTrail, MSGBOX_DEFAULT
	quest_getstage QUEST_OPEN_BALL
	call_if_eq VAR_RESULT, 0, JadeGivers_EventScript_StonesDone
	releaseall
	end

JadeGivers_EventScript_StonesDone::
	quest_setstage QUEST_OPEN_BALL, 1
	return

JadeGivers_EventScript_StoneMore::
	msgbox JadeGivers_Text_StoneMore, MSGBOX_DEFAULT
	releaseall
	end

@ The old Nosepass or its ball: the choice.
JadeGivers_EventScript_Compass::
	lock
	quest_getstage QUEST_OPEN_BALL
	goto_if_eq VAR_RESULT, 0, JadeGivers_EventScript_CompassEarly
	msgbox JadeGivers_Text_OldBall, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE116_OLD_NOSEPASS, Common_Movement_FacePlayer
	waitmovement 0
	playmoncry SPECIES_NOSEPASS, CRY_MODE_NORMAL
	waitmoncry
	msgbox JadeGivers_Text_NosepassWaits, MSGBOX_DEFAULT
	msgbox JadeGivers_Text_TakeItHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, JadeGivers_EventScript_NosepassHome
	msgbox JadeGivers_Text_LetItChoose, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE116_OLD_NOSEPASS, JadeGivers_Movement_LooksAtBall
	waitmovement 0
	applymovement LOCALID_ROUTE116_OLD_NOSEPASS, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JadeGivers_Text_NudgedBall, MSGBOX_DEFAULT
	removeobject LOCALID_ROUTE116_OLD_BALL
	playfanfare MUS_OBTAIN_ITEM
	message JadeGivers_Text_NosepassJoined
	waitfanfare
	waitmessage
	givemon SPECIES_NOSEPASS, 18, ITEM_HARD_STONE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, JadeGivers_EventScript_NosepassNoRoom
	removeobject LOCALID_ROUTE116_OLD_NOSEPASS
	quest_setstage QUEST_OPEN_BALL, 2
	release
	end

JadeGivers_EventScript_NosepassNoRoom::
	msgbox JadeGivers_Text_NosepassNoRoom, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_NosepassHome::
	msgbox JadeGivers_Text_NosepassGoesHome, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE116_OLD_NOSEPASS, JadeGivers_Movement_NosepassLeaves
	waitmovement 0
	removeobject LOCALID_ROUTE116_OLD_NOSEPASS
	removeobject LOCALID_ROUTE116_OLD_BALL
	setflag FLAG_JADE_OPEN_BALL_NOSEPASS_HOME
	quest_setstage QUEST_OPEN_BALL, 2
	release
	end

JadeGivers_EventScript_CompassEarly::
	msgbox JadeGivers_Text_CompassEarly, MSGBOX_DEFAULT
	release
	end

JadeGivers_Movement_LooksAtBall:
	face_right
	delay_16
	delay_16
	step_end

JadeGivers_Movement_NosepassLeaves:
	set_invisible
	step_end

JadeGivers_Text_EngineerAsks:
	.string "…Say, you look like you get around.\p"
	.string "The stones always come from the\n"
	.string "east. ROUTE 116, I'd wager.\p"
	.string "Would you find out where they come\n"
	.string "from? My old legs won't take me.$"

JadeGivers_Text_EngineerWaiting:
	.string "Any idea where the stones come\n"
	.string "from? Try ROUTE 116, east of here.$"

JadeGivers_Text_EngineerCameHome:
	.string "…My first POKéMON.\n"
	.string "You came back.\p"
	.string "And all those stones were you,\n"
	.string "bringing me presents.$"

JadeGivers_Text_EngineerItChoseYou:
	.string "It chose you? Ha!\n"
	.string "Then my ball finally did its job.$"

JadeGivers_Text_EngineerRough:
	.string "The stones it left me, though…\n"
	.string "They're still rough. Raw rock.\p"
	.string "Give me time and I'll polish one\n"
	.string "up properly. Its trainer should\l"
	.string "have one.$"

JadeGivers_Text_EngineerComeBack:
	.string "Go see the world a while. By the\n"
	.string "time you can cross the sea, it'll\l"
	.string "be ready.$"

JadeGivers_Text_EngineerStillPolishing:
	.string "Still polishing. Stone takes its\n"
	.string "time, same as people.\p"
	.string "Come back once you can cross\n"
	.string "the sea.$"

JadeGivers_Text_EngineerPolished:
	.string "There you are! Polished and ready.\n"
	.string "Took me long enough.$"

JadeGivers_Text_EngineerPickStone:
	.string "Which one would you like?$"

JadeGivers_Text_FireStone:
	.string "FIRE STONE$"

JadeGivers_Text_WaterStone:
	.string "WATER STONE$"

JadeGivers_Text_ThunderStone:
	.string "THUNDER STONE$"

JadeGivers_Text_EngineerDoneHome:
	.string "It sits by the window all day,\n"
	.string "nose to the north. Just like old\l"
	.string "times.$"

JadeGivers_Text_EngineerDoneAway:
	.string "Look after my NOSEPASS, will you?\n"
	.string "It always did know its way.$"

JadeGivers_Text_HomeNosepass:
	.string "NOSEPASS: Nosu!\p"
	.string "It faces north. It looks content.$"

JadeGivers_Text_Stone:
	.string "A smooth little stone.\n"
	.string "Its point faces north…$"

JadeGivers_Text_StoneMore:
	.string "There might be more of them around\n"
	.string "here.$"

JadeGivers_Text_StoneTrail:
	.string "…There's a trail of them, leading\n"
	.string "north into the grass.$"

JadeGivers_Text_CompassEarly:
	.string "A NOSEPASS, facing north.\n"
	.string "It doesn't move a hair.$"

JadeGivers_Text_OldBall:
	.string "An old POKé BALL. It can't close.\n"
	.string "There's a DEVON mark from long ago.$"

JadeGivers_Text_NosepassWaits:
	.string "The NOSEPASS seems to be waiting\n"
	.string "for something…$"

JadeGivers_Text_TakeItHome:
	.string "Take it home to the engineer?$"

JadeGivers_Text_LetItChoose:
	.string "{PLAYER} let the NOSEPASS choose…$"

JadeGivers_Text_NudgedBall:
	.string "The NOSEPASS looked at the ball,\n"
	.string "then at {PLAYER}.\p"
	.string "It nudged the old ball to\n"
	.string "{PLAYER}'s feet!$"

JadeGivers_Text_NosepassJoined:
	.string "The NOSEPASS joined {PLAYER}!$"

JadeGivers_Text_NosepassNoRoom:
	.string "There's no room for it anywhere…$"

JadeGivers_Text_NosepassGoesHome:
	.string "The NOSEPASS turned slowly…\n"
	.string "and lumbered off toward RUSTBORO.$"

@ ---------------------------------------------------------------------------------------------------------------
@ Letters in bottles (QUEST_BOTTLE_LETTERS): 0 three bottles, 1 to the old woman, 2 the brother in Pacifidlog,
@ 3 his letter home. Bottles at stage 0 until found (Dewford/Route 109 FLAG_TEMP_11, Route 104 FLAG_TEMP_12); the
@ brother (FLAG_TEMP_11) from stage 2 on, for good.

JadeGivers_EventScript_DewfordSetup::
	setflag FLAG_TEMP_11
	goto_if_set FLAG_JADE_BOTTLE_1, JadeGivers_EventScript_Return
	call JadeGivers_EventScript_BottleStage
	goto_if_ne VAR_RESULT, TRUE, JadeGivers_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeGivers_EventScript_Route109Setup::
	setflag FLAG_TEMP_11
	goto_if_set FLAG_JADE_BOTTLE_2, JadeGivers_EventScript_Return
	call JadeGivers_EventScript_BottleStage
	goto_if_ne VAR_RESULT, TRUE, JadeGivers_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeGivers_EventScript_Route104Setup::
	setflag FLAG_TEMP_12
	goto_if_set FLAG_JADE_BOTTLE_3, JadeGivers_EventScript_Return
	call JadeGivers_EventScript_BottleStage
	goto_if_ne VAR_RESULT, TRUE, JadeGivers_EventScript_Return
	clearflag FLAG_TEMP_12
	return

@ VAR_RESULT = TRUE while the bottles are being looked for.
JadeGivers_EventScript_BottleStage::
	quest_getstate QUEST_BOTTLE_LETTERS
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_SetFalse
	quest_getstage QUEST_BOTTLE_LETTERS
	goto_if_ne VAR_RESULT, 0, JadeGivers_EventScript_SetFalse
	setvar VAR_RESULT, TRUE
	return

JadeGivers_EventScript_SetFalse::
	setvar VAR_RESULT, FALSE
	return

JadeGivers_EventScript_PacifidlogSetup::
	setflag FLAG_TEMP_11
	quest_getstate QUEST_BOTTLE_LETTERS
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeGivers_EventScript_ShowBrother
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_Return
	quest_getstage QUEST_BOTTLE_LETTERS
	goto_if_lt VAR_RESULT, 2, JadeGivers_EventScript_Return
JadeGivers_EventScript_ShowBrother::
	clearflag FLAG_TEMP_11
	return

JadeGivers_EventScript_Bottle1::
	lock
	setvar VAR_0x8004, 1
	setflag FLAG_JADE_BOTTLE_1
	giveitem ITEM_BOTTLE_LETTER_1
	removeobject LOCALID_DEWFORD_BOTTLE
	goto JadeGivers_EventScript_BottleFound

JadeGivers_EventScript_Bottle2::
	lock
	setvar VAR_0x8004, 2
	setflag FLAG_JADE_BOTTLE_2
	giveitem ITEM_BOTTLE_LETTER_2
	removeobject LOCALID_ROUTE109_BOTTLE
	goto JadeGivers_EventScript_BottleFound

JadeGivers_EventScript_Bottle3::
	lock
	setvar VAR_0x8004, 3
	setflag FLAG_JADE_BOTTLE_3
	giveitem ITEM_BOTTLE_LETTER_3
	removeobject LOCALID_ROUTE104_BOTTLE
JadeGivers_EventScript_BottleFound::
	goto_if_unset FLAG_JADE_BOTTLE_1, JadeGivers_EventScript_ReleaseEnd
	goto_if_unset FLAG_JADE_BOTTLE_2, JadeGivers_EventScript_ReleaseEnd
	goto_if_unset FLAG_JADE_BOTTLE_3, JadeGivers_EventScript_ReleaseEnd
	msgbox JadeGivers_Text_AllBottles, MSGBOX_DEFAULT
	quest_setstage QUEST_BOTTLE_LETTERS, 1
	release
	end

JadeGivers_EventScript_OldWoman::
	lock
	faceplayer
	quest_getstate QUEST_BOTTLE_LETTERS
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeGivers_EventScript_OldWomanDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_OldWomanActive
	msgbox SlateportCity_House2_Text_OldWoman, MSGBOX_DEFAULT
	msgbox JadeGivers_Text_OldWomanAsks, MSGBOX_DEFAULT
	quest_start QUEST_BOTTLE_LETTERS
	release
	end

JadeGivers_EventScript_OldWomanActive::
	quest_getstage QUEST_BOTTLE_LETTERS
	goto_if_eq VAR_RESULT, 1, JadeGivers_EventScript_ReadInOrder
	goto_if_eq VAR_RESULT, 2, JadeGivers_EventScript_OldWomanWaits
	goto_if_eq VAR_RESULT, 3, JadeGivers_EventScript_HeWroteBack
	msgbox JadeGivers_Text_OldWomanLooking, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_ReadInOrder::
	msgbox JadeGivers_Text_ReadInOrder, MSGBOX_DEFAULT
	removeitem ITEM_BOTTLE_LETTER_1
	removeitem ITEM_BOTTLE_LETTER_2
	removeitem ITEM_BOTTLE_LETTER_3
	msgbox JadeGivers_Text_TownThatFloats, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
	quest_setstage QUEST_BOTTLE_LETTERS, 2
	release
	end

JadeGivers_EventScript_OldWomanWaits::
	msgbox JadeGivers_Text_OldWomanWaits, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_HeWroteBack::
	removeitem ITEM_BROTHERS_LETTER
	msgbox JadeGivers_Text_HeWroteBack, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 3
	quest_complete QUEST_BOTTLE_LETTERS
	release
	end

JadeGivers_EventScript_OldWomanDone::
	msgbox JadeGivers_Text_OldWomanDone, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_Brother::
	lock
	faceplayer
	quest_getstate QUEST_BOTTLE_LETTERS
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeGivers_EventScript_BrotherDone
	quest_getstage QUEST_BOTTLE_LETTERS
	goto_if_eq VAR_RESULT, 3, JadeGivers_EventScript_BrotherWaits
	msgbox JadeGivers_Text_BrotherSurprised, MSGBOX_DEFAULT
	msgbox JadeGivers_Text_BrotherLetter, MSGBOX_DEFAULT
	giveitem ITEM_BROTHERS_LETTER
	quest_setstage QUEST_BOTTLE_LETTERS, 3
	release
	end

JadeGivers_EventScript_BrotherWaits::
	msgbox JadeGivers_Text_BrotherWaits, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_BrotherDone::
	msgbox JadeGivers_Text_BrotherDone, MSGBOX_DEFAULT
	release
	end

JadeGivers_Text_OldWomanAsks:
	.string "If you're ever out by the sea,\n"
	.string "would you keep an eye out for\l"
	.string "a bottle or two?$"

JadeGivers_Text_OldWomanLooking:
	.string "Numbers 1, 2 and 3…\n"
	.string "Some beach or other, I'm sure.$"

JadeGivers_Text_AllBottles:
	.string "That's all three letters!\n"
	.string "Time to visit SLATEPORT.$"

JadeGivers_Text_ReadInOrder:
	.string "One… two… three. In order.\p"
	.string "'Dear sister. The sea is wide.'\p"
	.string "'I have found a town that floats.'\p"
	.string "'I am staying. Come if you can.'$"

JadeGivers_Text_TownThatFloats:
	.string "A town that floats… PACIFIDLOG!\p"
	.string "These old legs can't go to sea.\n"
	.string "Would you find him for me?\p"
	.string "Here. For a sailor's journey.$"

JadeGivers_Text_OldWomanWaits:
	.string "PACIFIDLOG TOWN… Is he still\n"
	.string "there, I wonder?$"

JadeGivers_Text_HeWroteBack:
	.string "…He wrote back.\n"
	.string "After sixty years.\p"
	.string "Thank you, child. Here, he'd want\n"
	.string "a sailor to have these.$"

JadeGivers_Text_OldWomanDone:
	.string "I've started writing back.\n"
	.string "In bottles, of course.$"

JadeGivers_Text_BrotherSurprised:
	.string "My sister? She got them?\p"
	.string "I threw the last one sixty years\n"
	.string "ago. I thought the sea took them.$"

JadeGivers_Text_BrotherLetter:
	.string "Take this one back to her.\n"
	.string "I wrote it today.$"

JadeGivers_Text_BrotherWaits:
	.string "SLATEPORT. The harbor row.\n"
	.string "She'll be by the window.$"

JadeGivers_Text_BrotherDone:
	.string "Her bottles come with the tide\n"
	.string "now. I read every one.$"

@ ---------------------------------------------------------------------------------------------------------------
@ The wave that went back (QUEST_WRONG_WAVE): 0 the islet at night, 1 the stuck Wailmer, 2 back to the hermit.
@ Route 118: the Wailord (FLAG_TEMP_12) only in the scene, the Wailmer (FLAG_TEMP_13) at stage 1, the Big Pearl
@ (FLAG_TEMP_14) at night once the quest is done, until picked up (FLAG_JADE_WAVE_PEARL).

JadeGivers_EventScript_Route118Setup::
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	quest_getstate QUEST_WRONG_WAVE
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeGivers_EventScript_PearlSetup
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_Return
	quest_getstage QUEST_WRONG_WAVE
	goto_if_ne VAR_RESULT, 1, JadeGivers_EventScript_Return
	clearflag FLAG_TEMP_13
	return

JadeGivers_EventScript_PearlSetup::
	goto_if_set FLAG_JADE_WAVE_PEARL, JadeGivers_EventScript_Return
	gettimeofday
	goto_if_ne VAR_0x8000, TIME_NIGHT, JadeGivers_EventScript_Return
	clearflag FLAG_TEMP_14
	return

JadeGivers_EventScript_Hermit::
	lock
	faceplayer
	quest_getstate QUEST_WRONG_WAVE
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeGivers_EventScript_HermitDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeGivers_EventScript_HermitActive
	msgbox MauvilleCity_House3_Text_Hermit, MSGBOX_DEFAULT
	msgbox JadeGivers_Text_HermitAsks, MSGBOX_DEFAULT
	quest_start QUEST_WRONG_WAVE
	release
	end

JadeGivers_EventScript_HermitActive::
	quest_getstage QUEST_WRONG_WAVE
	goto_if_eq VAR_RESULT, 2, JadeGivers_EventScript_HermitThanks
	goto_if_eq VAR_RESULT, 1, JadeGivers_EventScript_HermitChannel
	msgbox JadeGivers_Text_HermitWaiting, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_HermitChannel::
	msgbox JadeGivers_Text_HermitChannel, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_HermitThanks::
	msgbox JadeGivers_Text_HermitThanks, MSGBOX_DEFAULT
	giveitem ITEM_SPLASH_PLATE
	quest_complete QUEST_WRONG_WAVE
	release
	end

JadeGivers_EventScript_HermitDone::
	msgbox JadeGivers_Text_HermitDone, MSGBOX_DEFAULT
	release
	end

@ The step trigger (src/jade_givers.c): on the islet at night.
JadeGivers_EventScript_AgainstTheTide::
	lockall
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 6  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	playse SE_M_SURF
	addobject LOCALID_ROUTE118_WAILORD
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE118_WAILORD, JadeGivers_Movement_AgainstTheTide
	waitmovement 0
	playmoncry SPECIES_WAILORD, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_ROUTE118_WAILORD, JadeGivers_Movement_Sink
	waitmovement 0
	playse SE_M_DIVE
	removeobject LOCALID_ROUTE118_WAILORD
	msgbox JadeGivers_Text_Searching, MSGBOX_DEFAULT
	quest_setstage QUEST_WRONG_WAVE, 1
	releaseall
	end

JadeGivers_EventScript_StuckWailmer::
	lock
	playmoncry SPECIES_WAILMER, CRY_MODE_WEAK
	msgbox JadeGivers_Text_WailmerStuck, MSGBOX_DEFAULT
	waitmoncry
	checkfieldmove FIELD_MOVE_STRENGTH, TRUE
	goto_if_eq VAR_RESULT, PARTY_SIZE, JadeGivers_EventScript_WailmerNoStrength
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox JadeGivers_Text_PushedRocks, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 4  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 7, JadeGivers_EventScript_WailmerSwimsDown
	call_if_ne VAR_0x8004, 7, JadeGivers_EventScript_WailmerSwimsLeft
	removeobject LOCALID_ROUTE118_WAILMER
	delay 30
	playmoncry SPECIES_WAILORD, CRY_MODE_WEAK
	waitmoncry
	msgbox JadeGivers_Text_FarAwayCry, MSGBOX_DEFAULT
	quest_setstage QUEST_WRONG_WAVE, 2
	release
	end

JadeGivers_EventScript_WailmerSwimsDown::
	applymovement LOCALID_ROUTE118_WAILMER, JadeGivers_Movement_WailmerDown
	waitmovement 0
	return

JadeGivers_EventScript_WailmerSwimsLeft::
	applymovement LOCALID_ROUTE118_WAILMER, JadeGivers_Movement_WailmerLeft
	waitmovement 0
	return

JadeGivers_EventScript_WailmerNoStrength::
	msgbox JadeGivers_Text_WailmerNeedsStrength, MSGBOX_DEFAULT
	release
	end

JadeGivers_EventScript_BigPearl::
	finditem ITEM_BIG_PEARL
	setflag FLAG_JADE_WAVE_PEARL
	end

JadeGivers_Movement_AgainstTheTide:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	step_end

JadeGivers_Movement_Sink:
	delay_16
	set_invisible
	step_end

JadeGivers_Movement_WailmerDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	set_invisible
	step_end

JadeGivers_Movement_WailmerLeft:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	set_invisible
	step_end

JadeGivers_Text_HermitAsks:
	.string "If only someone could watch the\n"
	.string "bay from that little islet.\p"
	.string "At night, mind you. That's when\n"
	.string "the waves go wrong.$"

JadeGivers_Text_HermitWaiting:
	.string "The islet in the bay. At night.\n"
	.string "Watch which way the waves go.$"

JadeGivers_Text_HermitChannel:
	.string "Something big, searching by the\n"
	.string "hidden channel? How curious…$"

JadeGivers_Text_HermitThanks:
	.string "A WAILORD looking for its calf?\p"
	.string "So that's why the waves ran wrong!\p"
	.string "…Eleven years, and that was the\n"
	.string "most exciting night of them all.\p"
	.string "Here. It washed up the year I\n"
	.string "moved in. It's yours.$"

JadeGivers_Text_HermitDone:
	.string "The waves go the right way again.\n"
	.string "…It's a little dull, honestly.$"

JadeGivers_Text_Searching:
	.string "It's searching for something\n"
	.string "near the hidden channel…$"

JadeGivers_Text_WailmerStuck:
	.string "A WAILMER is stuck between the\n"
	.string "rocks! It's too heavy to move…$"

JadeGivers_Text_PushedRocks:
	.string "{STR_VAR_1} pushed the rocks apart!$"

JadeGivers_Text_WailmerNeedsStrength:
	.string "Maybe a strong POKéMON could push\n"
	.string "these rocks…$"

JadeGivers_Text_FarAwayCry:
	.string "Far away, something big answered.$"

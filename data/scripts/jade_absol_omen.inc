@ Project Jade (G19-e, flow 85): The Bad Omen (QUEST_ABSOL_OMEN, jade/docs/design/QUEST_DRAFTS.md §1). Stages: 0 hear the
@ treehouse couple, 1 follow them onto Route 120, 2 catch up with them in the storm, 3 thank-yous at their treehouse.
@ Fortree: the couple wait at the foot of FortreeCity_House5's ladder (10,17 and 11,17, FLAG_TEMP_1A) from the first visit
@ while the quest hasn't started and the Thousand-Year Tree isn't running; their House5 objects (FLAG_TEMP_1A) are hidden
@ then and at stages 1-2. Route 120 at stages 1-2: a thunderstorm over the whole map (JadeAbsolStorm_IsStormHere also
@ stops the weather tiles), the couple sheltering at (1,26) and (2,26) (FLAG_TEMP_15) and the Absol (FLAG_TEMP_16),
@ which afterwards waits at (2,28) to be caught. The scenes start from the player's position
@ (JadeRogueReports_GetStepScript): the path south of the bridge (row 19) and the meadow below it (rows 24-27).

JadeOmen_EventScript_FortreeSetup::
	setflag FLAG_TEMP_1A
	specialvar VAR_RESULT, JadeAbsolStorm_CoupleOutside
	goto_if_eq VAR_RESULT, FALSE, JadeOmen_EventScript_Return
	clearflag FLAG_TEMP_1A
	return

JadeOmen_EventScript_Return::
	return

JadeOmen_EventScript_House5Setup::
	setflag FLAG_TEMP_1A
	specialvar VAR_RESULT, JadeAbsolStorm_CoupleAway
	goto_if_eq VAR_RESULT, TRUE, JadeOmen_EventScript_Return
	clearflag FLAG_TEMP_1A
	quest_getstate QUEST_ABSOL_OMEN
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeOmen_EventScript_Return
	setvar VAR_TEMP_1, 1
	return

JadeOmen_EventScript_Couple::
	lock
	faceplayer
	quest_start QUEST_ABSOL_OMEN
	applymovement LOCALID_FORTREE_OMEN_WOMAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JadeOmen_Text_DontGoEast, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FORTREE_OMEN_MAN, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_FORTREE_OMEN_MAN, JadeOmen_Movement_Angry
	waitmovement 0
	msgbox JadeOmen_Text_DisasterFollows, MSGBOX_DEFAULT
	msgbox JadeOmen_Text_BridgeWashedAway, MSGBOX_DEFAULT
	msgbox JadeOmen_Text_DriveItOff, MSGBOX_DEFAULT
	msgbox JadeOmen_Text_StayInTown, MSGBOX_DEFAULT
	closemessage
	@ They climb their ladder (x 12) and take the bridge east; a player in the ladder's column would be in the way, so
	@ then they hurry past in a short fade.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 12, JadeOmen_EventScript_SqueezePast
	applymovement LOCALID_FORTREE_OMEN_MAN, JadeOmen_Movement_LeaveEast
	applymovement LOCALID_FORTREE_OMEN_WOMAN, JadeOmen_Movement_FollowEast
	waitmovement 0
	removeobject LOCALID_FORTREE_OMEN_MAN
	removeobject LOCALID_FORTREE_OMEN_WOMAN
	quest_setstage QUEST_ABSOL_OMEN, 1
	release
	end

JadeOmen_EventScript_SqueezePast::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_FORTREE_OMEN_MAN
	removeobject LOCALID_FORTREE_OMEN_WOMAN
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox JadeOmen_Text_SqueezedPast, MSGBOX_DEFAULT
	quest_setstage QUEST_ABSOL_OMEN, 1
	release
	end

JadeOmen_EventScript_Route120Setup::
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	quest_getstate QUEST_ABSOL_OMEN
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeOmen_EventScript_MessengerWaits
	specialvar VAR_RESULT, JadeAbsolStorm_IsStormHere
	goto_if_eq VAR_RESULT, FALSE, JadeOmen_EventScript_Return
	setweather WEATHER_RAIN_THUNDERSTORM
	clearflag FLAG_TEMP_15
	return

@ After the quest the Absol waits on its ledge until it's caught; beaten or run from, it's back on the next visit.
JadeOmen_EventScript_MessengerWaits::
	goto_if_set FLAG_JADE_ABSOL_MESSENGER_CAUGHT, JadeOmen_EventScript_Return
	clearflag FLAG_TEMP_16
	return

@ Stage 1, the path south of the bridge (row 19).
JadeOmen_EventScript_CrossingPaths::
	lockall
	playse SE_THUNDER2
	call JadeOmen_EventScript_Flash
	setobjectxyperm LOCALID_ROUTE120_OMEN_ABSOL, 8, 21
	addobject LOCALID_ROUTE120_OMEN_ABSOL
	applymovement LOCALID_ROUTE120_OMEN_ABSOL, JadeOmen_Movement_RunAcross
	waitmovement 0
	delay 30
	applymovement OBJ_EVENT_ID_FOLLOWER, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_ABSOL, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_ROUTE120_OMEN_ABSOL, JadeOmen_Movement_LeaveSouth
	waitmovement 0
	removeobject LOCALID_ROUTE120_OMEN_ABSOL
	msgbox JadeOmen_Text_RanSouth, MSGBOX_DEFAULT
	quest_setstage QUEST_ABSOL_OMEN, 2
	releaseall
	end

JadeOmen_EventScript_Flash::
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	return

@ Stage 2, the meadow south of the path (rows 24-27): the player is walked up beside the couple.
JadeOmen_EventScript_Warning::
	lockall
	hidefollower
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 25
	special JadeRogueReports_BuildPlayerPath
	applymovement OBJ_EVENT_ID_PLAYER, gJadeRogueApproach
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_ROUTE120_OMEN_WOMAN, JadeOmen_Movement_Startled
	waitmovement 0
	msgbox JadeOmen_Text_YouFollowedUs, MSGBOX_DEFAULT
	msgbox JadeOmen_Text_ItsDoing, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE120_OMEN_WOMAN, Common_Movement_FaceDown
	applymovement OBJ_EVENT_ID_PLAYER, JadeOmen_Movement_StandInRow
	waitmovement 0
	playse SE_THUNDER2
	call JadeOmen_EventScript_Flash
	setobjectxyperm LOCALID_ROUTE120_OMEN_ABSOL, 2, 30
	addobject LOCALID_ROUTE120_OMEN_ABSOL
	applymovement LOCALID_ROUTE120_OMEN_ABSOL, JadeOmen_Movement_LeapUp
	waitmovement 0
	applymovement LOCALID_ROUTE120_OMEN_WOMAN, JadeOmen_Movement_Angry
	applymovement LOCALID_ROUTE120_OMEN_MAN, JadeOmen_Movement_Angry
	waitmovement 0
	msgbox JadeOmen_Text_GetAway, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_ABSOL, CRY_MODE_ENCOUNTER
	call JadeRogueStory_EventScript_ShakeSmall
	applymovement OBJ_EVENT_ID_PLAYER, JadeOmen_Movement_PushedBack
	applymovement LOCALID_ROUTE120_OMEN_WOMAN, JadeOmen_Movement_PushedBack
	applymovement LOCALID_ROUTE120_OMEN_MAN, JadeOmen_Movement_PushedBack
	waitmovement 0
	waitmoncry
	delay 20
	playse SE_THUNDER
	call JadeOmen_EventScript_Flash
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 26
	special JadeAbsolStorm_Strike
	waitstate
	call JadeRogueStory_EventScript_ShakeStrong
	delay 60
	msgbox JadeOmen_Text_Silence, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE120_OMEN_ABSOL, JadeOmen_Movement_TurnAway
	waitmovement 0
	removeobject LOCALID_ROUTE120_OMEN_ABSOL
	msgbox JadeOmen_Text_RightWhereYouStood, MSGBOX_DEFAULT
	msgbox JadeOmen_Text_ItWarnedUs, MSGBOX_DEFAULT
	msgbox JadeOmen_Text_ChasedItOff, MSGBOX_DEFAULT
	msgbox JadeOmen_Text_NeverTheCause, MSGBOX_DEFAULT
	msgbox JadeOmen_Text_OurHouse, MSGBOX_DEFAULT
	closemessage
	playse SE_THUNDERSTORM_STOP
	fadescreen FADE_TO_BLACK
	special JadeAbsolStorm_ClearScorch
	quest_setstage QUEST_ABSOL_OMEN, 3
	warpsilent MAP_FORTREE_CITY_HOUSE5, 4, 4
	waitstate
	releaseall
	end

JadeOmen_EventScript_CoupleWaiting::
	lock
	msgbox JadeOmen_Text_CoupleWaiting, MSGBOX_DEFAULT
	release
	end

@ FortreeCity_House5's ON_FRAME at stage 3 (VAR_TEMP_1 from the setup).
JadeOmen_EventScript_Thanks::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_FORTREE_HOUSE5_ZIGZAGOON, JadeOmen_Movement_ZigzagoonHeart
	waitmovement 0
	msgbox JadeOmen_Text_ZigzagoonKnew, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FORTREE_HOUSE5_MAN, Common_Movement_FaceRight
	waitmovement 0
	msgbox JadeOmen_Text_OweYou, MSGBOX_DEFAULT
	giveitem ITEM_SCOPE_LENS
	goto_if_eq VAR_RESULT, FALSE, JadeOmen_EventScript_BagFull
	msgbox JadeOmen_Text_TellEveryone, MSGBOX_DEFAULT
	quest_complete QUEST_ABSOL_OMEN
	releaseall
	end

JadeOmen_EventScript_BagFull::
	msgbox JadeOmen_Text_BagFull, MSGBOX_DEFAULT
	releaseall
	end

@ FortreeCity_House5_EventScript_Man calls this first: his line after the quest.
JadeOmen_EventScript_House5Man::
	quest_getstate QUEST_ABSOL_OMEN
	goto_if_ne VAR_RESULT, QUEST_STATE_DONE, JadeOmen_EventScript_Return
	msgbox JadeOmen_Text_NobodyChasedIt, MSGBOX_NPC
	end

@ The messenger: after the quest, on its ledge (QUEST_DRAFTS.md ENC_ABSOL_MESSENGER).
JadeOmen_EventScript_Absol::
	lock
	faceplayer
	quest_getstate QUEST_ABSOL_OMEN
	goto_if_ne VAR_RESULT, QUEST_STATE_DONE, JadeOmen_EventScript_AbsolRelease
	playmoncry SPECIES_ABSOL, CRY_MODE_NORMAL
	msgbox JadeOmen_Text_LooksCalmly, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_ABSOL, 30
	createmon 1, 0, SPECIES_ABSOL, 30, nature=NATURE_ADAMANT, abilityNum=2, atkIv=31, speedIv=31, move1=MOVE_NIGHT_SLASH, move2=MOVE_FUTURE_SIGHT, move3=MOVE_SWORDS_DANCE, move4=MOVE_QUICK_ATTACK
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, JadeOmen_EventScript_AbsolCaught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeOmen_EventScript_AbsolGone
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, JadeOmen_EventScript_AbsolGone
	release
	end

JadeOmen_EventScript_AbsolCaught::
	setflag FLAG_JADE_ABSOL_MESSENGER_CAUGHT
JadeOmen_EventScript_AbsolGone::
	goto Common_EventScript_RemoveStaticPokemon
	end

JadeOmen_EventScript_AbsolRelease::
	release
	end

JadeOmen_Movement_Angry:
	emote_double_exclamation_mark
	step_end

JadeOmen_Movement_Startled:
	face_right
	emote_exclamation_mark
	step_end

@ From the foot of the ladder (11,17), the man a step ahead: up the ladder, over the porch and along the bridge.
JadeOmen_Movement_LeaveEast:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

JadeOmen_Movement_FollowEast:
	delay_8
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ From (8,21) in the trees to the middle of the path (5,21), 2 tiles in front of the player.
JadeOmen_Movement_RunAcross:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_up
	step_end

@ South, the way the couple went; it looks back once.
JadeOmen_Movement_LeaveSouth:
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_up
	delay_16
	delay_16
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ From (3,25) to the free tile beside the couple, facing south like them.
JadeOmen_Movement_StandInRow:
	walk_down
	face_down
	step_end

JadeOmen_Movement_LeapUp:
	jump_2_up
	face_up
	step_end

@ The roar pushes everyone back a tile; nobody turns round.
JadeOmen_Movement_PushedBack:
	lock_facing_direction
	jump_up
	unlock_facing_direction
	step_end

JadeOmen_Movement_TurnAway:
	delay_16
	delay_16
	face_down
	delay_8
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

JadeOmen_Movement_ZigzagoonHeart:
	jump_in_place_down
	emote_heart
	step_end

JadeOmen_Text_SqueezedPast:
	.string "The couple hurried past, up their\n"
	.string "ladder and east, towards ROUTE 120.$"

JadeOmen_Text_DontGoEast:
	.string "Oh! A traveler. You came in from\n"
	.string "ROUTE 119, didn't you?\p"
	.string "Don't go east to ROUTE 120.\n"
	.string "An ABSOL was seen there.$"

JadeOmen_Text_DisasterFollows:
	.string "Where ABSOL goes, disaster follows.\n"
	.string "It's been that way for generations.$"

JadeOmen_Text_BridgeWashedAway:
	.string "Last time it came, the bridge washed\n"
	.string "away the very next day.$"

JadeOmen_Text_DriveItOff:
	.string "Not this time. We'll drive it off\n"
	.string "before it brings ruin on FORTREE.$"

JadeOmen_Text_StayInTown:
	.string "Stay in town, dear.\n"
	.string "Leave this to us.$"

JadeOmen_Text_RanSouth:
	.string "The ABSOL ran off to the south…\n"
	.string "The way that couple went!$"

JadeOmen_Text_YouFollowedUs:
	.string "You followed us?\n"
	.string "In this storm?!$"

JadeOmen_Text_ItsDoing:
	.string "We lost sight of it. Then the sky\n"
	.string "opened up out of nowhere.\p"
	.string "This storm is its doing.\n"
	.string "I knew it!$"

JadeOmen_Text_GetAway:
	.string "There it is!\n"
	.string "Get away from us!$"

JadeOmen_Text_Silence:
	.string "… … …$"

JadeOmen_Text_RightWhereYouStood:
	.string "…That bolt landed right where\n"
	.string "you were standing.$"

JadeOmen_Text_ItWarnedUs:
	.string "It didn't bring the lightning.\n"
	.string "It warned us. It pushed us back!$"

JadeOmen_Text_ChasedItOff:
	.string "All these years we've chased it\n"
	.string "off for every flood and landslide…$"

JadeOmen_Text_NeverTheCause:
	.string "It was never the cause. It came\n"
	.string "to tell us what was coming.$"

JadeOmen_Text_OurHouse:
	.string "Come, let's get out of this storm.\n"
	.string "Our house isn't far.$"

JadeOmen_Text_CoupleWaiting:
	.string "We'll find that ABSOL.\n"
	.string "You go home, dear.$"

JadeOmen_Text_ZigzagoonKnew:
	.string "Our ZIGZAGOON never once growled\n"
	.string "at that ABSOL.\p"
	.string "Maybe it knew all along.$"

JadeOmen_Text_OweYou:
	.string "We owe you our lives, {PLAYER}.\n"
	.string "And we owe that ABSOL an apology.\p"
	.string "Take this. It belonged to my father,\n"
	.string "a lens to see what others miss.$"

JadeOmen_Text_TellEveryone:
	.string "We'll tell all of FORTREE the truth.\n"
	.string "No one will chase ABSOL away again.\p"
	.string "If you see it on ROUTE 120 again,\n"
	.string "be kind to it, won't you?$"

JadeOmen_Text_BagFull:
	.string "Oh, your BAG is full.\n"
	.string "Come back when you've made room.$"

JadeOmen_Text_NobodyChasedIt:
	.string "ABSOL was at the forest's edge\n"
	.string "this morning. Nobody chased it off.$"

JadeOmen_Text_LooksCalmly:
	.string "The ABSOL looks at you calmly.\n"
	.string "It doesn't run away this time.$"

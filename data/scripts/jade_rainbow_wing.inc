@ Project Jade (G19-t; flow 85): The Rainbow Wing (QUEST_HO_OH, jade/docs/design/QUEST_DRAFTS.md §9a, the user's story).
@ MILES, a Pokéfan who lost his Skitty, wants Ho-Oh to bring her back. The quest's stage is the state:
@   not taken: he waits outside Lavaridge's Pokémon Center once Entei, Raikou and Suicune are caught;
@   0 the race: Mt. Chimney's hidden cave is open; he runs in ahead (FLAG_JADE_HOOH_FAN_AHEAD), and on the summit
@     (MAP_MT_CHIMNEY_SUMMIT) he takes the Rainbow Wing and battles;
@   1 Mt. Pyre's summit: the old couple step away; he calls Ho-Oh, which can't bring back the dead and leaves Sacred Ash;
@   2 Mt. Pyre 2F: the ash on Skitty's grave, beside his mother; then the Rainbow Wing is the player's. Done.
@ Each map's ON_TRANSITION shows its objects with temp flags (FLAG_TEMP_11 the fan, and on Mt. Pyre's summit the old
@ couple) and arms its scene with VAR_TEMP_1 = 1 (step triggers, or 2F's ON_FRAME).

JadeRainbowWing_EventScript_Return::
	return

@ ---------------------------------------------------------------------------------------------------------------
@ Lavaridge: the fan (FLAG_TEMP_11) outside the Pokémon Center.

JadeRainbowWing_EventScript_LavaridgeSetup::
	setflag FLAG_TEMP_11
	quest_getstate QUEST_HO_OH
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeRainbowWing_EventScript_Return
	specialvar VAR_RESULT, JadeRainbowWing_HasCaughtBeasts
	goto_if_eq VAR_RESULT, FALSE, JadeRainbowWing_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeRainbowWing_EventScript_LavaridgeFan::
	lock
	faceplayer
	msgbox JadeRainbowWing_Text_FanAsks, MSGBOX_DEFAULT
	closemessage
	quest_start QUEST_HO_OH
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 12, JadeRainbowWing_EventScript_FanLeavesDown
	applymovement LOCALID_LAVARIDGE_JADE_FAN, JadeRainbowWing_Movement_FanLeavesRight
	goto JadeRainbowWing_EventScript_FanLeft

JadeRainbowWing_EventScript_FanLeavesDown::
	applymovement LOCALID_LAVARIDGE_JADE_FAN, JadeRainbowWing_Movement_FanLeavesDown
JadeRainbowWing_EventScript_FanLeft::
	waitmovement 0
	removeobject LOCALID_LAVARIDGE_JADE_FAN
	setflag FLAG_TEMP_11
	release
	end

JadeRainbowWing_Movement_FanLeavesRight:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

JadeRainbowWing_Movement_FanLeavesDown:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ ---------------------------------------------------------------------------------------------------------------
@ Mt. Chimney: the hidden cave below the crater (21-23, 20-22, the Magma Hideout's cave mouth from Jagged Pass) is
@ open from the race on; the fan (FLAG_TEMP_11) waits in front of it until he runs in.

JadeRainbowWing_EventScript_ChimneyOnLoad::
	quest_getstate QUEST_HO_OH
	goto_if_eq VAR_RESULT, QUEST_STATE_NONE, JadeRainbowWing_EventScript_ChimneyOnLoadEnd
	setmetatile 21, 20, 0x268, TRUE
	setmetatile 22, 20, 0x269, TRUE
	setmetatile 23, 20, 0x26A, TRUE
	setmetatile 21, 21, 0x278, TRUE
	setmetatile 22, 21, METATILE_Lavaridge_CaveEntrance_Top, TRUE
	setmetatile 23, 21, 0x27A, TRUE
	setmetatile 22, 22, METATILE_Lavaridge_CaveEntrance_Bottom, FALSE
JadeRainbowWing_EventScript_ChimneyOnLoadEnd::
	end

JadeRainbowWing_EventScript_ChimneySetup::
	setflag FLAG_TEMP_11
	goto_if_set FLAG_JADE_HOOH_FAN_AHEAD, JadeRainbowWing_EventScript_Return
	quest_getstate QUEST_HO_OH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRainbowWing_EventScript_Return
	quest_getstage QUEST_HO_OH
	goto_if_ne VAR_RESULT, 0, JadeRainbowWing_EventScript_Return
	clearflag FLAG_TEMP_11
	setvar VAR_TEMP_1, 1
	return

JadeRainbowWing_EventScript_ChimneyFan::
	lock
	goto JadeRainbowWing_EventScript_ChimneyRaceGo

JadeRainbowWing_EventScript_ChimneyRace::
	lockall
JadeRainbowWing_EventScript_ChimneyRaceGo::
	setvar VAR_TEMP_1, 2
	applymovement LOCALID_MT_CHIMNEY_JADE_FAN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_CHIMNEY_JADE_FAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JadeRainbowWing_Text_TooSlow, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_CHIMNEY_JADE_FAN, JadeRainbowWing_Movement_IntoTheCave
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_MT_CHIMNEY_JADE_FAN
	setflag FLAG_TEMP_11
	setflag FLAG_JADE_HOOH_FAN_AHEAD
	releaseall
	end

JadeRainbowWing_Movement_IntoTheCave:
	face_up
	delay_8
	walk_fast_up
	set_invisible
	step_end

@ ---------------------------------------------------------------------------------------------------------------
@ Mt. Chimney's summit: at stage 0 the fan (FLAG_TEMP_11) stands at the peak (15,5) by the wing (FLAG_TEMP_12, 16,5).
@ Triggers on (13,8) and (14,8), the only way to the stair up to the peak.

JadeRainbowWing_EventScript_SummitSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	quest_getstate QUEST_HO_OH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRainbowWing_EventScript_Return
	quest_getstage QUEST_HO_OH
	goto_if_ne VAR_RESULT, 0, JadeRainbowWing_EventScript_Return
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	setvar VAR_TEMP_1, 1
	return

JadeRainbowWing_EventScript_SummitScene::
	lockall
	setvar VAR_TEMP_1, 2
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 13, JadeRainbowWing_EventScript_SummitStepRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox JadeRainbowWing_Text_NoHoOh, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHIMNEY_SUMMIT_FAN, JadeRainbowWing_Movement_FanBends
	waitmovement 0
	removeobject LOCALID_CHIMNEY_SUMMIT_WING
	setflag FLAG_TEMP_12
	playse SE_M_MORNING_SUN
	msgbox JadeRainbowWing_Text_FoundWing, MSGBOX_DEFAULT
	waitse
	msgbox JadeRainbowWing_Text_ItsAFeather, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHIMNEY_SUMMIT_FAN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CHIMNEY_SUMMIT_FAN, JadeRainbowWing_Movement_FanFacesPlayer
	applymovement LOCALID_PLAYER, JadeRainbowWing_Movement_PlayerUpToPeak
	waitmovement 0
	msgbox JadeRainbowWing_Text_ItsMine, MSGBOX_DEFAULT
	@ trainerbattle_no_intro moves VAR_LAST_TALKED (Movement_RevealTrainer): a coord trigger leaves it on another map's object.
	setvar VAR_LAST_TALKED, LOCALID_CHIMNEY_SUMMIT_FAN
	trainerbattle_no_intro TRAINER_JADE_POKEFAN_MILES, JadeRainbowWing_Text_Defeat
	msgbox JadeRainbowWing_Text_ToPyre, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHIMNEY_SUMMIT_FAN, JadeRainbowWing_Movement_FanRunsOff
	applymovement LOCALID_PLAYER, JadeRainbowWing_Movement_PlayerWatchesHimGo
	waitmovement 0
	removeobject LOCALID_CHIMNEY_SUMMIT_FAN
	setflag FLAG_TEMP_11
	quest_setstage QUEST_HO_OH, 1
	releaseall
	end

JadeRainbowWing_EventScript_SummitStepRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	return

JadeRainbowWing_Movement_FanBends:
	walk_in_place_slow_right
	delay_16
	step_end

@ (15,5) -> (14,5), facing down at the player
JadeRainbowWing_Movement_FanFacesPlayer:
	walk_left
	face_down
	step_end

@ (14,8) -> (14,6), right below him
JadeRainbowWing_Movement_PlayerUpToPeak:
	walk_up
	walk_up
	step_end

@ (14,5) -> past the player on the left, down the stair, along the terrace to (18,8) and down the slope there
JadeRainbowWing_Movement_FanRunsOff:
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	step_end

JadeRainbowWing_Movement_PlayerWatchesHimGo:
	delay_8
	face_left
	delay_16
	face_down
	step_end

@ ---------------------------------------------------------------------------------------------------------------
@ Mt. Pyre's summit: at stage 1 the old couple (FLAG_TEMP_11) are away, the fan (FLAG_TEMP_12) stands before the altar
@ (23,5); Ho-Oh (FLAG_TEMP_13) only comes in the scene. Triggers on (22-24, 11), below the stair to the altar.

JadeRainbowWing_EventScript_PyreSetup::
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	quest_getstate QUEST_HO_OH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRainbowWing_EventScript_Return
	quest_getstage QUEST_HO_OH
	goto_if_ne VAR_RESULT, 1, JadeRainbowWing_EventScript_Return
	setflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	setvar VAR_TEMP_1, 1
	return

JadeRainbowWing_EventScript_PyreScene::
	lockall
	setvar VAR_TEMP_1, 2
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 22, JadeRainbowWing_EventScript_PyreStepRight
	call_if_eq VAR_0x8004, 24, JadeRainbowWing_EventScript_PyreStepLeft
	applymovement LOCALID_PLAYER, JadeRainbowWing_Movement_PlayerUpToAltar
	waitmovement 0
	msgbox JadeRainbowWing_Text_CallsHoOh, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement OBJ_EVENT_ID_CAMERA, JadeRainbowWing_Movement_CameraUp
	waitmovement 0
	playse SE_M_HEAL_BELL
	fadescreenswapbuffers FADE_TO_WHITE
	clearflag FLAG_TEMP_13
	addobject LOCALID_MT_PYRE_SUMMIT_HO_OH
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	msgbox JadeRainbowWing_Text_Rainbow, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_PYRE_SUMMIT_HO_OH, JadeRainbowWing_Movement_HoOhLands
	waitmovement 0
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	waitmoncry
	applymovement OBJ_EVENT_ID_CAMERA, JadeRainbowWing_Movement_CameraDown
	waitmovement 0
	special RemoveCameraObject
	msgbox JadeRainbowWing_Text_BringHerBack, MSGBOX_DEFAULT
	closemessage
	delay 30
	playmoncry SPECIES_HO_OH, CRY_MODE_WEAK
	waitmoncry
	msgbox JadeRainbowWing_Text_HoOhCantRevive, MSGBOX_DEFAULT
	closemessage
	dofieldeffectsparkle 23, 4, 0
	playse SE_M_MORNING_SUN
	waitfieldeffect FLDEFF_SPARKLE
	msgbox JadeRainbowWing_Text_SacredAsh, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HO_OH, CRY_MODE_NORMAL
	applymovement LOCALID_MT_PYRE_SUMMIT_HO_OH, JadeRainbowWing_Movement_HoOhLeaves
	waitmovement 0
	waitmoncry
	removeobject LOCALID_MT_PYRE_SUMMIT_HO_OH
	setflag FLAG_TEMP_13
	delay 40
	msgbox JadeRainbowWing_Text_Speechless, MSGBOX_DEFAULT
	closemessage
	delay 30
	special Script_FadeOutMapMusic  @ not fadeoutbgm: it only pauses the track, and the warp then waits for it forever
	fadescreen FADE_TO_BLACK
	quest_setstage QUEST_HO_OH, 2
	special JadeRainbowWing_SilenceNextMap
	warpsilent MAP_MT_PYRE_2F, 12, 4
	waitstate
	end

JadeRainbowWing_EventScript_PyreStepRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	return

JadeRainbowWing_EventScript_PyreStepLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	return

@ (23,11) -> (23,7), two tiles below the fan
JadeRainbowWing_Movement_PlayerUpToAltar:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

JadeRainbowWing_Movement_CameraUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

JadeRainbowWing_Movement_CameraDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

@ (23,0) -> (23,3), over the altar
JadeRainbowWing_Movement_HoOhLands:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

JadeRainbowWing_Movement_HoOhLeaves:
	walk_in_place_slow_down
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

@ ---------------------------------------------------------------------------------------------------------------
@ Mt. Pyre 2F: at stage 2 the fan (FLAG_TEMP_11) stands at Skitty's grave (12,3); his mother is the woman at (9,3), who
@ has mourned "my darling SKITTY" there since vanilla. The scene runs when the player stands at (12,4), where the warp
@ from the summit puts them; met any other way, talking to him brings the player there.

JadeRainbowWing_EventScript_GraveSetup::
	setflag FLAG_TEMP_11
	quest_getstate QUEST_HO_OH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRainbowWing_EventScript_Return
	quest_getstage QUEST_HO_OH
	goto_if_ne VAR_RESULT, 2, JadeRainbowWing_EventScript_Return
	clearflag FLAG_TEMP_11
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 12, JadeRainbowWing_EventScript_Return
	goto_if_ne VAR_0x8005, 4, JadeRainbowWing_EventScript_Return
	setvar VAR_TEMP_1, 1
	return

JadeRainbowWing_EventScript_GraveFan::
	lock
	msgbox JadeRainbowWing_Text_FanAtGrave, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	warpsilent MAP_MT_PYRE_2F, 12, 4
	waitstate
	end

JadeRainbowWing_EventScript_GraveScene::
	lockall
	setvar VAR_TEMP_1, 2
	fadeoutbgm 1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	delay 60
	msgbox JadeRainbowWing_Text_ForYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_PYRE_2F_JADE_FAN, JadeRainbowWing_Movement_FanSprinkles
	waitmovement 0
	dofieldeffectsparkle 12, 3, 0
	dofieldeffectsparkle 12, 2, 0
	waitfieldeffect FLDEFF_SPARKLE
	msgbox JadeRainbowWing_Text_Sprinkled, MSGBOX_DEFAULT
	closemessage
	delay 150
	playmoncry SPECIES_SKITTY, CRY_MODE_WEAK
	waitmoncry
	delay 60
	msgbox JadeRainbowWing_Text_Smiled, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_PYRE_2F_JADE_FAN, Common_Movement_FaceLeft
	waitmovement 0
	delay 40
	applymovement LOCALID_MT_PYRE_2F_JADE_FAN, JadeRainbowWing_Movement_FanWalksAway
	waitmovement 0
	removeobject LOCALID_MT_PYRE_2F_JADE_FAN
	setflag FLAG_TEMP_11
	delay 60
	msgbox JadeRainbowWing_Text_LeftTheWing, MSGBOX_DEFAULT
	giveitem ITEM_RAINBOW_WING
	quest_complete QUEST_HO_OH
	special JadeRainbowWing_MusicBack
	fadedefaultbgm
	releaseall
	end

JadeRainbowWing_Movement_FanSprinkles:
	walk_in_place_slow_right
	walk_in_place_slow_right
	step_end

@ (11,3) -> (10,1), the stairs up: slowly, in silence
JadeRainbowWing_Movement_FanWalksAway:
	walk_slow_up
	walk_slow_left
	walk_slow_up
	step_end

@ The mother: her old line until the quest is done.
JadeRainbowWing_EventScript_Mother::
	quest_getstate QUEST_HO_OH
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeRainbowWing_EventScript_MotherAfter
	msgbox MtPyre_2F_Text_MemoriesOfSkitty, MSGBOX_NPC
	end

JadeRainbowWing_EventScript_MotherAfter::
	msgbox JadeRainbowWing_Text_MotherAfter, MSGBOX_NPC
	end

@ ---------------------------------------------------------------------------------------------------------------
@ Text (*Claude*, for the user to change).

JadeRainbowWing_Text_FanAsks:
	.string "…Hey. You there.\p"
	.string "ENTEI, RAIKOU and SUICUNE…\n"
	.string "You caught all three, didn't you?\p"
	.string "There's an old story. Those three\n"
	.string "were brought back from the ashes\l"
	.string "by a bird of rainbow light. HO-OH.\p"
	.string "I need HO-OH. Don't ask me why.\p"
	.string "It was last seen at the top of\n"
	.string "MT. CHIMNEY.\p"
	.string "…You're going too? Then it's a race.\n"
	.string "And I'm not losing this one!$"

JadeRainbowWing_Text_TooSlow:
	.string "Too slow!\p"
	.string "There's a way up behind this rock.\n"
	.string "The top is mine!$"

JadeRainbowWing_Text_NoHoOh:
	.string "…No HO-OH.\n"
	.string "Nothing up here but ash.$"

JadeRainbowWing_Text_FoundWing:
	.string "The POKéFAN picked something up.\n"
	.string "It shone in seven colors.$"

JadeRainbowWing_Text_ItsAFeather:
	.string "A RAINBOW WING…\n"
	.string "HO-OH's own feather!$"

JadeRainbowWing_Text_ItsMine:
	.string "I got here first.\n"
	.string "So it's mine!\p"
	.string "Don't look at me like that!\n"
	.string "I need it more than you do!$"

JadeRainbowWing_Text_Defeat:
	.string "No… no, no, no…$"

JadeRainbowWing_Text_ToPyre:
	.string "…It doesn't matter.\n"
	.string "I don't care that I lost.\p"
	.string "The old stories say HO-OH comes to\n"
	.string "the one who holds its wing,\l"
	.string "at the place closest to the spirits.\p"
	.string "The summit of MT. PYRE.\n"
	.string "I'll call it there. It has to come!$"

JadeRainbowWing_Text_CallsHoOh:
	.string "HO-OH!\n"
	.string "I have your wing!\p"
	.string "Please! Come down!$"

JadeRainbowWing_Text_Rainbow:
	.string "A rainbow spread across the sky\n"
	.string "above MT. PYRE!$"

JadeRainbowWing_Text_BringHerBack:
	.string "HO-OH… You came…\p"
	.string "My SKITTY. She died, a few months\n"
	.string "ago. She was old, and one morning\l"
	.string "she just… didn't wake up.\p"
	.string "You brought the three beasts back\n"
	.string "from the ashes. So you can bring\l"
	.string "her back too.\p"
	.string "Please. Please bring her back!$"

JadeRainbowWing_Text_HoOhCantRevive:
	.string "HO-OH let out a low, sad cry…\p"
	.string "It can save the weak and the dying.\n"
	.string "It can never bring back the dead.$"

JadeRainbowWing_Text_SacredAsh:
	.string "HO-OH shook its wings.\n"
	.string "SACRED ASH fell at the POKéFAN's feet.$"

JadeRainbowWing_Text_Speechless:
	.string "…………$"

JadeRainbowWing_Text_FanAtGrave:
	.string "…$"

JadeRainbowWing_Text_ForYou:
	.string "…SKITTY.\n"
	.string "I brought you something.$"

JadeRainbowWing_Text_Sprinkled:
	.string "The POKéFAN sprinkled the SACRED ASH\n"
	.string "over the grave.$"

JadeRainbowWing_Text_Smiled:
	.string "The POKéFAN smiled.$"

JadeRainbowWing_Text_LeftTheWing:
	.string "Something was left on the grave.\n"
	.string "It shines in seven colors.$"

JadeRainbowWing_Text_MotherAfter:
	.string "My son came by today.\n"
	.string "He looked lighter, somehow.\p"
	.string "And for a moment, I was sure I heard\n"
	.string "my darling SKITTY.$"

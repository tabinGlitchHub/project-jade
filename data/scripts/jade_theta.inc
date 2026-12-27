@ Project Jade (G10-k): the post-game Theta chapter: Prof. Cozmo, the Space Center, Zinnia, Rayquaza and
@ Theta-Deoxys. Plan: jade/docs/design/THETA_CHAPTER.md (stages: include/constants/jade_theta.h); quest blocks:
@ jade/docs/design/QUEST_DRAFTS.md §5; flow 97. Engine side: src/jade_theta.c.

@ ------------------------------------------------------------------ PokéNav calls (JadeTheta_GetStepScript)
@ 300 steps after the Hall of Fame: Prof. Cozmo asks the player to Meteor Falls (quest 1, "Falling stars").
JadeTheta_EventScript_CozmoCall::
	lockall
	pokenavcall JadeTheta_Text_CozmoCall
	waitmessage
	closemessage
	setvar VAR_JADE_THETA, JADE_THETA_CALLED
	releaseall
	end

@ 500 steps after the Director takes the sample: come back to the Space Center at once (quest 2, stage 3).
JadeTheta_EventScript_SpaceCenterCall::
	lockall
	pokenavcall JadeTheta_Text_SpaceCenterCall
	waitmessage
	closemessage
	setvar VAR_JADE_THETA, JADE_THETA_URGENT
	releaseall
	end

@ ------------------------------------------------------------------ quest 1: Meteor Falls (chunk T1)
@ 1F 1R: Prof. Cozmo (FLAG_TEMP_13, 25,13) and his wife (FLAG_TEMP_14, 27,13) in the nook under the shaft of light
@ (meeting 4's spot), from the call (CALLED) until the sample leaves for the Space Center (DELIVER). ON_TRANSITION.
JadeTheta_EventScript_MeteorSetup::
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	goto_if_lt VAR_JADE_THETA, JADE_THETA_CALLED, JadeTheta_EventScript_Return
	goto_if_gt VAR_JADE_THETA, JADE_THETA_DELIVER, JadeTheta_EventScript_Return
	clearflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
JadeTheta_EventScript_Return::
	return

JadeTheta_EventScript_MeteorCozmo::
	lock
	faceplayer
	goto_if_eq VAR_JADE_THETA, JADE_THETA_CALLED, JadeTheta_EventScript_CozmoAsks
	goto_if_ge VAR_JADE_THETA, JADE_THETA_DELIVER, JadeTheta_EventScript_CozmoSendsToSpaceCenter
	checkitem ITEM_METEOR_SAMPLE
	goto_if_eq VAR_RESULT, TRUE, JadeTheta_EventScript_CozmoGetsSample
	msgbox JadeTheta_Text_CozmoReminder, MSGBOX_DEFAULT
	release
	end

@ Stage 1 of "Falling stars": the player finds Cozmo; he asks for the last sample (-> FETCH).
JadeTheta_EventScript_CozmoAsks::
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_THETA_COZMO, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_THETA_COZMO, Common_Movement_Delay48
	waitmovement 0
	msgbox JadeTheta_Text_CozmoAsks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_THETA_WIFE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox JadeTheta_Text_WifeBeCareful, MSGBOX_DEFAULT
	setvar VAR_JADE_THETA, JADE_THETA_FETCH
	release
	end

@ Stage 3: the player brings the sample back; Cozmo sends them on to the Space Center (-> DELIVER, quest 2).
JadeTheta_EventScript_CozmoGetsSample::
	msgbox JadeTheta_Text_CozmoGetsSample, MSGBOX_DEFAULT
	setvar VAR_JADE_THETA, JADE_THETA_DELIVER
	release
	end

JadeTheta_EventScript_CozmoSendsToSpaceCenter::
	msgbox JadeTheta_Text_CozmoGoToSpaceCenter, MSGBOX_DEFAULT
	release
	end

JadeTheta_EventScript_MeteorWife::
	lock
	faceplayer
	goto_if_eq VAR_JADE_THETA, JADE_THETA_CALLED, JadeTheta_EventScript_WifeWelcome
	goto_if_ge VAR_JADE_THETA, JADE_THETA_DELIVER, JadeTheta_EventScript_WifeSpaceCenter
	msgbox JadeTheta_Text_WifeBeCareful, MSGBOX_DEFAULT
	release
	end

JadeTheta_EventScript_WifeWelcome::
	msgbox JadeTheta_Text_WifeWelcome, MSGBOX_DEFAULT
	release
	end

JadeTheta_EventScript_WifeSpaceCenter::
	msgbox JadeTheta_Text_WifeSpaceCenter, MSGBOX_DEFAULT
	release
	end

@ B1F 2R, the ledge at the top of the pond: the Shelgon (FLAG_TEMP_11, 4,4) at FETCH; once it is defeated or caught
@ (DEN_CLEAR), the sample's ball (FLAG_TEMP_12, 4,3) until the player has picked it up. ON_TRANSITION.
JadeTheta_EventScript_DenSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_eq VAR_JADE_THETA, JADE_THETA_FETCH, JadeTheta_EventScript_DenShowShelgon
	goto_if_ne VAR_JADE_THETA, JADE_THETA_DEN_CLEAR, JadeTheta_EventScript_Return
	checkitem ITEM_METEOR_SAMPLE
	goto_if_eq VAR_RESULT, TRUE, JadeTheta_EventScript_Return
	clearflag FLAG_TEMP_12
	return

JadeTheta_EventScript_DenShowShelgon::
	clearflag FLAG_TEMP_11
	return

@ ENC_THETA_SHELGON: a strong static, not a rogue (user, 2026-12-24). Defeating or catching it clears the den; running
@ leaves it there, and a white-out brings it back. Lv55 (61 Hard, 66 Radical), Eviolite, IVs 31. Nuzlocke: an
@ ordinary static under N-11 (the area rule applies as for any wild battle).
JadeTheta_EventScript_Shelgon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SHELGON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_METEOR_FALLS_THETA_SHELGON, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	msgbox JadeTheta_Text_ShelgonGuards, MSGBOX_DEFAULT
	closemessage
	special JadeTheta_GetShelgonLevel
	setwildbattle SPECIES_SHELGON, JADE_THETA_SHELGON_LEVEL
	createmon 1, 0, SPECIES_SHELGON, VAR_0x8004, item=ITEM_EVIOLITE, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_DRAGON_CLAW, move2=MOVE_ZEN_HEADBUTT, move3=MOVE_IRON_DEFENSE, move4=MOVE_PROTECT
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, JadeTheta_EventScript_DenCleared
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeTheta_EventScript_DenCleared
	release
	end

JadeTheta_EventScript_DenCleared::
	setvar VAR_JADE_THETA, JADE_THETA_DEN_CLEAR
	removeobject LOCALID_METEOR_FALLS_THETA_SHELGON
	msgbox JadeTheta_Text_DenClear, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_12
	addobject LOCALID_METEOR_FALLS_THETA_SAMPLE
	release
	end

JadeTheta_EventScript_Sample::
	finditem ITEM_METEOR_SAMPLE
	lock
	msgbox JadeTheta_Text_SampleWarm, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ quest 2: the Space Center (chunks T2, T3)
@ Mossdeep Space Center 2F. The Director (FLAG_TEMP_11, 9,2) from DELIVER on. For the briefing (URGENT) only: two
@ staff scientists (12, 13), Prof. Cozmo (14), the disguised scientist (15, 6,3), then Zinnia (16, 6,3) and her
@ Whismur, Aster (17, 3,3), both only ever added. ON_TRANSITION.
JadeTheta_EventScript_SpaceCenterSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	goto_if_lt VAR_JADE_THETA, JADE_THETA_DELIVER, JadeTheta_EventScript_Return
	clearflag FLAG_TEMP_11
	goto_if_ne VAR_JADE_THETA, JADE_THETA_URGENT, JadeTheta_EventScript_Return
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	clearflag FLAG_TEMP_15
	return

JadeTheta_EventScript_Director::
	lock
	faceplayer
	goto_if_eq VAR_JADE_THETA, JADE_THETA_DELIVER, JadeTheta_EventScript_DirectorTakesSample
	goto_if_eq VAR_JADE_THETA, JADE_THETA_ANALYSING, JadeTheta_EventScript_DirectorAnalysing
	goto_if_ge VAR_JADE_THETA, JADE_THETA_DONE, JadeTheta_EventScript_DirectorThanks
	msgbox JadeTheta_Text_DirectorGoodLuck, MSGBOX_DEFAULT
	release
	end

@ Quest 2, stage 1: the hand-over (-> ANALYSING; the Space Center's call comes 500 steps later).
JadeTheta_EventScript_DirectorTakesSample::
	msgbox JadeTheta_Text_DirectorTakesSample, MSGBOX_DEFAULT
	removeitem ITEM_METEOR_SAMPLE
	playse SE_EXP_MAX
	msgbox JadeTheta_Text_HandedOverSample, MSGBOX_DEFAULT
	waitse
	msgbox JadeTheta_Text_DirectorWeWillCall, MSGBOX_DEFAULT
	setvar VAR_JADE_THETA_STEPS, 0
	setvar VAR_JADE_THETA, JADE_THETA_ANALYSING
	release
	end

JadeTheta_EventScript_DirectorAnalysing::
	msgbox JadeTheta_Text_DirectorWeWillCall, MSGBOX_DEFAULT
	release
	end

JadeTheta_EventScript_DirectorThanks::
	msgbox JadeTheta_Text_DirectorThanks, MSGBOX_DEFAULT
	release
	end

JadeTheta_EventScript_BriefingScientist::
	lock
	faceplayer
	msgbox JadeTheta_Text_ScientistRockets, MSGBOX_DEFAULT
	release
	end

JadeTheta_EventScript_SpaceCenterCozmo::
	lock
	faceplayer
	msgbox JadeTheta_Text_CozmoGoodLuck, MSGBOX_DEFAULT
	release
	end

@ Quest 2, stage 3: "The briefing", as soon as the player comes up the stairs (13,1) at URGENT. The player stops
@ at 12,3 facing the group along the window (row 2: scientists 7 and 8, the Director 9, Cozmo 10); the disguised
@ scientist stands at the back (6,3), in view of the player at 12,3. Zinnia leaves by row 3, round the player (11,2, 12,2) and down the stairs.
@ Ends at TO_PILLAR with the Space Suit; quest 3 starts.
JadeTheta_EventScript_Briefing::
	lockall
	applymovement LOCALID_PLAYER, JadeTheta_Movement_BriefingPlayerIn
	waitmovement 0
	turnobject LOCALID_SPACE_CENTER_2F_THETA_COZMO, DIR_EAST
	playse SE_PIN
	applymovement LOCALID_SPACE_CENTER_2F_THETA_COZMO, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeTheta_Text_BriefingCozmo, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_SPACE_CENTER_2F_THETA_DIRECTOR, DIR_EAST
	delay 16
	msgbox JadeTheta_Text_BriefingDirector, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_SPACE_CENTER_2F_THETA_SCIENTIST_A, DIR_EAST
	delay 16
	msgbox JadeTheta_Text_BriefingRockets, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox JadeTheta_Text_BriefingWontTouchIt, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_SPACE_CENTER_2F_THETA_SCIENTIST_B, DIR_WEST
	turnobject LOCALID_SPACE_CENTER_2F_THETA_SCIENTIST_A, DIR_WEST
	turnobject LOCALID_SPACE_CENTER_2F_THETA_DIRECTOR, DIR_WEST
	turnobject LOCALID_SPACE_CENTER_2F_THETA_COZMO, DIR_WEST
	playse SE_PIN
	applymovement LOCALID_SPACE_CENTER_2F_THETA_DIRECTOR, Common_Movement_ExclamationMark
	applymovement LOCALID_SPACE_CENTER_2F_THETA_COZMO, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	msgbox JadeTheta_Text_BriefingSomethingRiding, MSGBOX_DEFAULT
	closemessage
	@ The disguise comes off, as meeting 6's did: a spin, a white flash, Zinnia and her Whismur.
	applymovement LOCALID_SPACE_CENTER_2F_THETA_DISGUISE, JadeTheta_Movement_Spin
	waitmovement 0
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 2
	removeobject LOCALID_SPACE_CENTER_2F_THETA_DISGUISE
	addobject LOCALID_SPACE_CENTER_2F_THETA_ZINNIA
	addobject LOCALID_SPACE_CENTER_2F_THETA_WHISMUR
	fadescreenspeed FADE_FROM_WHITE, 2
	waitse
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeTheta_Text_BriefingZinnia, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPACE_CENTER_2F_THETA_ZINNIA, JadeTheta_Movement_ZinniaStormsOff
	applymovement LOCALID_SPACE_CENTER_2F_THETA_WHISMUR, JadeTheta_Movement_WhismurFollows
	waitmovement LOCALID_SPACE_CENTER_2F_THETA_ZINNIA
	removeobject LOCALID_SPACE_CENTER_2F_THETA_ZINNIA
	waitmovement LOCALID_SPACE_CENTER_2F_THETA_WHISMUR
	removeobject LOCALID_SPACE_CENTER_2F_THETA_WHISMUR
	delay 30
	turnobject LOCALID_PLAYER, DIR_WEST
	turnobject LOCALID_SPACE_CENTER_2F_THETA_DIRECTOR, DIR_EAST
	turnobject LOCALID_SPACE_CENTER_2F_THETA_COZMO, DIR_EAST
	msgbox JadeTheta_Text_BriefingSpaceSuit, MSGBOX_DEFAULT
	giveitem ITEM_SPACE_SUIT
	msgbox JadeTheta_Text_CozmoGoodLuck, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JADE_THETA, JADE_THETA_TO_PILLAR
	releaseall
	end

@ 13,1 (the stairs) -> 13,3 -> 12,3, facing the group.
JadeTheta_Movement_BriefingPlayerIn:
	walk_down
	walk_down
	walk_left
	face_left
	step_end

JadeTheta_Movement_Spin:
	face_up
	delay_2
	face_left
	delay_2
	face_down
	delay_2
	face_right
	delay_2
	face_up
	delay_2
	face_right
	step_end

@ 6,3 -> 11,3 -> 11,2 -> 13,2 -> 13,1 (the stairs), fast.
JadeTheta_Movement_ZinniaStormsOff:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

@ One tile behind her: 5,3 -> 11,3 -> 11,2 -> 13,2 -> 13,1.
JadeTheta_Movement_WhismurFollows:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

@ ------------------------------------------------------------------ T4: Sky Pillar's summit (quest 3, stage 1)
@ Sky Pillar Top, ON_TRANSITION (last, after the rogue arc's KeepAsleep): from TO_PILLAR to PROVEN, Zinnia (14,9,
@ FLAG_TEMP_15) and Whismur (13,9, FLAG_TEMP_16) stand below the sleeping Rayquaza (14,7, LOCALID_RAYQUAZA_SLEEPING).
@ From PROVEN it is awake (its upright frame faces east) and Zinnia faces the player's way.
JadeTheta_EventScript_SummitSetup::
	call JadeTheta_EventScript_SummitFlags
	goto_if_ne VAR_JADE_THETA, JADE_THETA_PROVEN, JadeTheta_EventScript_Return
	setobjectmovementtype LOCALID_RAYQUAZA_SLEEPING, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_SKY_PILLAR_THETA_ZINNIA, MOVEMENT_TYPE_FACE_DOWN
	return

@ The flags alone (test/jade_theta.c: the movement types need the map's objects).
JadeTheta_EventScript_SummitFlags::
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17  @ T5: the ride (LOCALID_SKY_PILLAR_THETA_RIDE), shown only in the take-off
	goto_if_lt VAR_JADE_THETA, JADE_THETA_TO_PILLAR, JadeTheta_EventScript_Return
	goto_if_ge VAR_JADE_THETA, JADE_THETA_DONE, JadeTheta_EventScript_SummitAfter
	goto_if_gt VAR_JADE_THETA, JADE_THETA_PROVEN, JadeTheta_EventScript_Return
	clearflag FLAG_TEMP_15
	clearflag FLAG_TEMP_16
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	return

@ Sky Pillar Top, ON_FRAME at TO_PILLAR, as soon as the player comes up the stairs (16,14). The player is walked round
@ the cracks to 14,11, below Zinnia (path checked on both summit layouts), and the camera rises two tiles to show
@ Rayquaza. Her story; Rayquaza stirs and roars for the player; Zorua's trust; her battle (TRAINER_JADE_ZINNIA, class
@ LOREKEEPER). A loss whites out and leaves TO_PILLAR, so the whole scene plays again (user, 2026-12-24).
JadeTheta_EventScript_Summit::
	lockall
	applymovement LOCALID_PLAYER, JadeTheta_Movement_SummitPlayerIn
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, JadeTheta_Movement_CameraUp2
	waitmovement 0
	special RemoveCameraObject
	delay 20
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeTheta_Text_SummitThereYouAre, MSGBOX_DEFAULT
	call JadeTheta_EventScript_SummitLatiLine
	msgbox JadeTheta_Text_SummitAster, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceLeft
	applymovement LOCALID_SKY_PILLAR_THETA_WHISMUR, Common_Movement_FaceRight
	waitmovement 0
	msgbox JadeTheta_Text_SummitRightAster, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_WHISMUR, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceDown
	applymovement LOCALID_SKY_PILLAR_THETA_WHISMUR, Common_Movement_FaceUp
	waitmovement 0
	msgbox JadeTheta_Text_SummitMyTurn, MSGBOX_DEFAULT
	closemessage
	@ The Dragon Lord stirs and roars, for the player.
	applymovement LOCALID_RAYQUAZA_SLEEPING, SkyPillar_Top_Movement_RayquazaStir
	waitmovement 0
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeTheta_Text_SummitChoosingTheKid, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_SKY_PILLAR_THETA_ZINNIA
	setvar VAR_0x8005, JADE_EMOTE_PENSIVE
	special JadeRogue_ObjectEmote
	waitfieldeffect FLDEFF_EMOTE
	msgbox JadeTheta_Text_SummitZoruaChoseYou, MSGBOX_DEFAULT
	call JadeTheta_EventScript_SummitZoruaCry
	msgbox JadeTheta_Text_SummitBattleMe, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, JadeTheta_Movement_CameraDown2
	waitmovement 0
	special RemoveCameraObject
	@ The scene starts this battle itself, not a talk: trainerbattle's reveal moves VAR_LAST_TALKED (KNOWLEDGE §4).
	setvar VAR_LAST_TALKED, LOCALID_SKY_PILLAR_THETA_ZINNIA
	trainerbattle_no_intro TRAINER_JADE_ZINNIA, JadeTheta_Text_ZinniaDefeat
	goto JadeTheta_EventScript_SummitWon

@ Only with the player's Lati in the party (G13): the Eon guardians chose them first.
JadeTheta_EventScript_SummitLatiLine::
	checkspecies SPECIES_LATIAS
	goto_if_eq VAR_RESULT, TRUE, JadeTheta_EventScript_SummitLati
	checkspecies SPECIES_LATIOS
	goto_if_eq VAR_RESULT, TRUE, JadeTheta_EventScript_SummitLati
	return

JadeTheta_EventScript_SummitLati::
	msgbox JadeTheta_Text_SummitLati, MSGBOX_DEFAULT
	return

@ Zorua (or Zoroark) in the party answers her with a cry.
JadeTheta_EventScript_SummitZoruaCry::
	checkspecies SPECIES_ZORUA
	goto_if_eq VAR_RESULT, TRUE, JadeTheta_EventScript_SummitZoruaCries
	checkspecies SPECIES_ZOROARK
	goto_if_eq VAR_RESULT, TRUE, JadeTheta_EventScript_SummitZoroarkCries
	return

JadeTheta_EventScript_SummitZoruaCries::
	closemessage
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	waitmoncry
	return

JadeTheta_EventScript_SummitZoroarkCries::
	closemessage
	playmoncry SPECIES_ZOROARK, CRY_MODE_NORMAL
	waitmoncry
	return

@ After the win (quest 3, stage 2 begins): the Mega Ring opens Mega Evolution for the player (HasPlayerUnlockedGimmick
@ checks the bag), she heals the party, stage PROVEN. Chunk T5 (Rayquaza joins, the ride) goes on from here.
JadeTheta_EventScript_SummitWon::
	msgbox JadeTheta_Text_ZinniaYouWin, MSGBOX_DEFAULT
	msgbox JadeTheta_Text_ZinniaMegaRing, MSGBOX_DEFAULT
	checkitem ITEM_MEGA_RING
	call_if_eq VAR_RESULT, FALSE, JadeTheta_EventScript_GiveMegaRing
	call JadeStatics_EventScript_OnMegaRing  @ G19-j: the placed Mega Stones appear (the shards that fell over Hoenn), with their quests
	msgbox JadeTheta_Text_ZinniaMegaStones, MSGBOX_DEFAULT
	special JadeQuest_UpdateSilently  @ G19-j: the Mega Stone quests come with the ring, without a pop-up each
	playse SE_POKENAV_CALL
	msgbox JadeTheta_Text_MegaQuestsAdded, MSGBOX_DEFAULT
	msgbox JadeTheta_Text_ZinniaRestUp, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	setvar VAR_JADE_THETA, JADE_THETA_PROVEN
	releaseall
	end

JadeTheta_EventScript_GiveMegaRing::
	giveitem ITEM_MEGA_RING
	msgbox JadeTheta_Text_MegaUnlocked, MSGBOX_DEFAULT
	return

@ ------------------------------------------------------------------ T5: Rayquaza joins, the take-off
@ Talking to Zinnia at PROVEN: ready? A full party sends one Pokémon to the PC, where it stays (user, O10). Rayquaza
@ joins as the lent lead (JadeTheta_RayquazaJoins); Zinnia steps aside and the player walks up to 14,8, below it.
@ It lowers itself (the coiled frame), the player climbs on, and it turns into the ride seen from behind (the
@ 64-tall A7 sprite at 14,7), which rises off the top of the screen into a white fade: the meteor run (T5b) starts
@ from white. From here to the return to Sky Pillar it is all script, so there is no chance to save with Rayquaza.
JadeTheta_EventScript_SummitZinnia::
	lockall
	faceplayer
	msgbox JadeTheta_Text_SummitReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeTheta_EventScript_SummitNotYet
	getpartysize
	goto_if_lt VAR_RESULT, PARTY_SIZE, JadeTheta_EventScript_TakeOff
	msgbox JadeTheta_Text_SummitPartyFull, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, JadeTheta_EventScript_SummitNotYet
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	special JadeTheta_SendChosenMonToPC
	goto_if_eq VAR_RESULT, FALSE, JadeTheta_EventScript_SummitBoxesFull
	msgbox JadeTheta_Text_SummitSentToPC, MSGBOX_DEFAULT
	goto JadeTheta_EventScript_TakeOff

JadeTheta_EventScript_SummitNotYet::
	msgbox JadeTheta_Text_SummitNotYet, MSGBOX_DEFAULT
	releaseall
	end

JadeTheta_EventScript_SummitBoxesFull::
	msgbox JadeTheta_Text_SummitBoxesFull, MSGBOX_DEFAULT
	releaseall
	end

JadeTheta_EventScript_TakeOff::
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceUp
	waitmovement 0
	msgbox JadeTheta_Text_SummitLendStrength, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	waitmoncry
	special JadeTheta_RayquazaJoins
	playfanfare MUS_OBTAIN_ITEM
	message JadeTheta_Text_RayquazaJoined
	waitmessage
	waitfanfare
	call JadeTheta_EventScript_FaceZinniaToPlayer
	@ T7: the catch can't be missed for want of a ball (O8): a Cherish Ball if the bag has none.
	special JadeTheta_GiveCherishBallIfNoBalls
	goto_if_eq VAR_RESULT, FALSE, JadeTheta_EventScript_TakeOffHoldOn
	msgbox JadeTheta_Text_SummitCherishBall, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message JadeTheta_Text_GotCherishBall
	waitmessage
	waitfanfare
JadeTheta_EventScript_TakeOffHoldOn::
	msgbox JadeTheta_Text_SummitHoldOn, MSGBOX_DEFAULT
	closemessage
	@ Zinnia steps out of the way, whichever side the player talked from; the player walks up to 14,8.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8005, 9, JadeTheta_EventScript_TakeOffFromRight
	goto_if_eq VAR_0x8005, 8, JadeTheta_EventScript_TakeOffFromAbove
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, JadeTheta_Movement_ZinniaStepRight
	waitmovement 0
	applymovement LOCALID_PLAYER, JadeTheta_Movement_PlayerUp2
	waitmovement 0
	goto JadeTheta_EventScript_TakeOffClimb

JadeTheta_EventScript_TakeOffFromRight::
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, JadeTheta_Movement_ZinniaStepDown
	waitmovement 0
	applymovement LOCALID_PLAYER, JadeTheta_Movement_PlayerLeftUp
	waitmovement 0
	goto JadeTheta_EventScript_TakeOffClimb

JadeTheta_EventScript_TakeOffFromAbove::
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, JadeTheta_Movement_ZinniaStepDown
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
JadeTheta_EventScript_TakeOffClimb::
	@ It lowers itself for the player (the coiled frame), who climbs on.
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeTheta_Movement_RayquazaLowers
	waitmovement 0
	applymovement LOCALID_PLAYER, JadeTheta_Movement_PlayerClimbsOn
	waitmovement 0
	hideobjectat LOCALID_RAYQUAZA_SLEEPING, MAP_SKY_PILLAR_TOP
	clearflag FLAG_TEMP_17
	addobject LOCALID_SKY_PILLAR_THETA_RIDE
	delay 30
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 6  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	@ Up and away, into a white fade: the meteor run fades in from it.
	applymovement LOCALID_SKY_PILLAR_THETA_RIDE, JadeTheta_Movement_RideTakesOff
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceUp
	playse SE_M_FLY
	delay 36
	fadescreenspeed FADE_TO_WHITE, 2
	waitmovement LOCALID_SKY_PILLAR_THETA_RIDE
	removeobject LOCALID_SKY_PILLAR_THETA_RIDE
	@ Under the white: Zinnia waits at 14,10 looking up, whichever side she stepped to, for T8's landing.
	call JadeTheta_EventScript_HomePlaceZinnia
	@ The meteor run, then the space cutscene from its white fade (T6: Mega Evolution, Dragon Ascent, the face-off),
	@ then the Theta-Deoxys battle from the cutscene's black (T7, src/jade_theta.c). A loss heals the party and plays
	@ the cutscene and the battle again (a whiteout in a Nuzlocke run); the script goes on after the catch, with the
	@ run's results in VAR_0x8004-0x8006 again.
	special JadeTheta_StartSpaceAndBattle
	@ T8: home. After the catch, the way home on black (src/jade_story_text.c), then the summit comes back.
	goto JadeTheta_EventScript_Home

@ ------------------------------------------------------------------ T8: home (quest 3's end)
@ The summit after the catch: the field kept its state over the run and the battle (Zinnia at 14,10 looking up, the
@ player and Rayquaza hidden at 14,8 and 14,7). Rayquaza drops back onto its spot, the player hops off in front of
@ Zinnia (the normal sprite), her happy tears; Rayquaza flies off to clear the meteor's debris (the lent Rayquaza
@ leaves the team; the Pokémon sent to the PC stays there); the Space Center calls; the Master Ball; she and Whismur
@ walk off the bottom of the screen. The run's loot (VAR_0x8004/0x8005) is kept in 0x8008/0x8009, since ShakeCamera uses 0x8004-0x8007.
JadeTheta_EventScript_Home::
	copyvar VAR_0x8008, VAR_0x8004
	copyvar VAR_0x8009, VAR_0x8005
	delay 30
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	playse SE_M_FLY
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeTheta_Movement_RayquazaLands
	waitmovement 0
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 4  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_PLAYER, JadeTheta_Movement_PlayerHopsOff
	waitmovement 0
	msgbox JadeTheta_Text_HomeYoureBack, MSGBOX_DEFAULT
	msgbox JadeTheta_Text_HomeThankYou, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_NORMAL
	applymovement LOCALID_RAYQUAZA_SLEEPING, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	waitmoncry
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceUp
	waitmovement 0
	msgbox JadeTheta_Text_HomeDebris, MSGBOX_DEFAULT
	closemessage
	special JadeTheta_RayquazaLeaves
	playse SE_M_FLY
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeTheta_Movement_RayquazaFliesOff
	waitmovement 0
	removeobject LOCALID_RAYQUAZA_SLEEPING
	special JadeRogue_UnblockSleepingRayquaza  @ its tiles were made solid on load; nothing is left behind
	msgbox JadeTheta_Text_HomeRayquazaLeft, MSGBOX_DEFAULT
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceUp
	waitmovement 0
	msgbox JadeTheta_Text_HomeLiking, MSGBOX_DEFAULT
	closemessage
	delay 30
	pokenavcall JadeTheta_Text_HomeSpaceCenterCall
	waitmessage
	closemessage
	msgbox JadeTheta_Text_HomeMasterBall, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	msgbox JadeTheta_Text_HomeWink, MSGBOX_DEFAULT
	closemessage
	@ The loot from the meteor run, if any.
	copyvar VAR_0x8004, VAR_0x8008
	copyvar VAR_0x8005, VAR_0x8009
	goto_if_ne VAR_0x8004, 0, JadeTheta_EventScript_HomeLoot
	goto_if_eq VAR_0x8005, 0, JadeTheta_EventScript_HomeBye
JadeTheta_EventScript_HomeLoot::
	msgbox JadeTheta_Text_HomeLoot, MSGBOX_DEFAULT
	call JadeTheta_EventScript_GiveRunLoot
JadeTheta_EventScript_HomeBye::
	msgbox JadeTheta_Text_HomeBye, MSGBOX_DEFAULT
	closemessage
	@ Down the summit's walkable path (12,11 to the stairs at 12,13-14) and off the bottom of the screen.
	applymovement LOCALID_SKY_PILLAR_THETA_WHISMUR, JadeTheta_Movement_WhismurLeaves
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, JadeTheta_Movement_ZinniaLeaves
	waitmovement LOCALID_SKY_PILLAR_THETA_WHISMUR
	waitmovement LOCALID_SKY_PILLAR_THETA_ZINNIA
	removeobject LOCALID_SKY_PILLAR_THETA_ZINNIA
	removeobject LOCALID_SKY_PILLAR_THETA_WHISMUR
	@ The chapter is done: the summit stays empty until the distant roar (T9).
	setvar VAR_JADE_THETA, JADE_THETA_DONE
	releaseall
	end

@ Under the take-off's white (and in the --home boot): Zinnia at 14,10 and Whismur at 13,11, both looking up.
JadeTheta_EventScript_HomePlaceZinnia::
	setobjectxy LOCALID_SKY_PILLAR_THETA_ZINNIA, 14, 10
	setobjectmovementtype LOCALID_SKY_PILLAR_THETA_ZINNIA, MOVEMENT_TYPE_FACE_UP
	turnobject LOCALID_SKY_PILLAR_THETA_ZINNIA, DIR_NORTH
	setobjectxy LOCALID_SKY_PILLAR_THETA_WHISMUR, 13, 11
	setobjectmovementtype LOCALID_SKY_PILLAR_THETA_WHISMUR, MOVEMENT_TYPE_FACE_UP
	turnobject LOCALID_SKY_PILLAR_THETA_WHISMUR, DIR_NORTH
	return

@ 13,11 -> 12,11 -> 12,16 (one row past the screen's bottom while the player stands at 14,9).
JadeTheta_Movement_WhismurLeaves:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ 14,10 -> 14,11 -> 12,11 -> 12,15, a step behind Whismur.
JadeTheta_Movement_ZinniaLeaves:
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ Its upright frame while still hidden, out of sight above, shown, then down onto its tile.
JadeTheta_Movement_RayquazaLands:
	walk_in_place_right
	fly_up
	set_visible
	fly_down
	step_end

JadeTheta_Movement_PlayerHopsOff:
	set_visible
	jump_down
	face_down
	step_end

@ As vanilla's RayquazaFlyOff (and meeting 7's): upright, then up and away.
JadeTheta_Movement_RayquazaFliesOff:
	walk_in_place_right
	delay_8
	walk_faster_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	step_end

JadeTheta_EventScript_FaceZinniaToPlayer::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8005, 9, JadeTheta_EventScript_FaceZinniaRight
	goto_if_eq VAR_0x8005, 8, JadeTheta_EventScript_FaceZinniaUp
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceDown
	waitmovement 0
	return

JadeTheta_EventScript_FaceZinniaRight::
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceRight
	waitmovement 0
	return

JadeTheta_EventScript_FaceZinniaUp::
	applymovement LOCALID_SKY_PILLAR_THETA_ZINNIA, Common_Movement_FaceUp
	waitmovement 0
	return

@ What the meteor run picked up (VAR_0x8004 Nuggets, VAR_0x8005 Big Nuggets: JadeMeteorRun_Start).
JadeTheta_EventScript_GiveRunLoot::
	copyvar VAR_0x8007, VAR_0x8004
	goto_if_eq VAR_0x8005, 0, JadeTheta_EventScript_GiveRunNuggets
	giveitem ITEM_BIG_NUGGET, VAR_0x8005
JadeTheta_EventScript_GiveRunNuggets::
	goto_if_eq VAR_0x8007, 0, JadeTheta_EventScript_Return
	giveitem ITEM_NUGGET, VAR_0x8007
	return

JadeTheta_Movement_ZinniaStepRight:
	walk_right
	face_left
	step_end

JadeTheta_Movement_ZinniaStepDown:
	walk_down
	face_up
	step_end

JadeTheta_Movement_PlayerUp2:
	walk_up
	walk_up
	step_end

JadeTheta_Movement_PlayerLeftUp:
	walk_left
	walk_up
	step_end

JadeTheta_Movement_RayquazaLowers:
	walk_in_place_fast_left  @ Coiled, awake
	delay_16
	delay_16
	step_end

JadeTheta_Movement_PlayerClimbsOn:
	jump_in_place_up
	set_invisible
	step_end

JadeTheta_Movement_RayquazaUpright:
	walk_in_place_right  @ Normal, awake
	step_end

JadeTheta_Movement_PlayerVisible:
	set_visible
	face_down
	step_end

JadeTheta_Movement_RideTakesOff:
	walk_slow_up
	walk_up
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

JadeTheta_EventScript_SummitWhismur::
	lock
	faceplayer
	playmoncry SPECIES_WHISMUR, CRY_MODE_NORMAL
	msgbox JadeTheta_Text_SummitWhismur, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ The awake Rayquaza's talk script at PROVEN (from JadeRogue_EventScript_RayquazaSlumbers).
JadeTheta_EventScript_SummitRayquaza::
	lock
	msgbox JadeTheta_Text_SummitRayquaza, MSGBOX_DEFAULT
	release
	end

@ 16,14 (the stairs) -> 16,15 -> 12,15 -> 12,11 -> 14,11, facing up.
JadeTheta_Movement_SummitPlayerIn:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	face_up
	step_end

JadeTheta_Movement_CameraUp2:
	walk_slow_up
	walk_slow_up
	step_end

JadeTheta_Movement_CameraDown2:
	walk_slow_down
	walk_slow_down
	step_end

@ ------------------------------------------------------------------ T9: a distant roar (quest 4)
@ After the chapter (DONE on) the summit is empty: neither the sleeping Rayquaza nor vanilla's battle one. At ROAR
@ vanilla's battle Rayquaza (14,6) waits until it is caught; a defeat hides it until it returns (500 steps outside
@ a Nuzlocke run, JadeTheta_StepLegendReturns).
JadeTheta_EventScript_SummitAfter::
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	goto_if_ne VAR_JADE_THETA, JADE_THETA_ROAR, JadeTheta_EventScript_Return
	goto_if_set FLAG_DEFEATED_RAYQUAZA, JadeTheta_EventScript_Return
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	return

@ A step script (JadeTheta_GetStepScript): the first step at stage DONE once Kyogre and Groudon are both caught
@ (in a Nuzlocke run defeated counts, JadeTheta_IsLegendDone). Anywhere, like the chapter's calls.
JadeTheta_EventScript_DistantRoar::
	lockall
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_WEAK
	waitmoncry
	msgbox JadeTheta_Text_DistantRoar, MSGBOX_DEFAULT
	setvar VAR_JADE_THETA, JADE_THETA_ROAR
	releaseall
	end

@ Vanilla's summit Rayquaza at ROAR (from SkyPillar_Top_EventScript_Rayquaza): it remembers the player. Lv70, a
@ normal legendary battle. Caught: RAYQUAZA_DONE. Defeated: in a Nuzlocke run that counts as done; otherwise it
@ comes back 500 steps later. Running: vanilla's (it flies off and is back on the next visit).
JadeTheta_EventScript_RoarRayquaza::
	lockall
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	msgbox JadeTheta_Text_RayquazaRemembers, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_RAYQUAZA, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeTheta_EventScript_RoarRayquazaDefeated
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SkyPillar_Top_EventScript_RanFromRayquaza
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SkyPillar_Top_EventScript_RanFromRayquaza
	setflag FLAG_DEFEATED_RAYQUAZA
	setvar VAR_JADE_THETA, JADE_THETA_RAYQUAZA_DONE
	releaseall
	end

JadeTheta_EventScript_RoarRayquazaDefeated::
	setflag FLAG_DEFEATED_RAYQUAZA
	call_if_set FLAG_JADE_NUZLOCKE, JadeTheta_EventScript_RayquazaDoneNuzlocke
	setvar VAR_0x8004, SPECIES_RAYQUAZA
	special JadeTheta_OnLegendDefeated
	goto SkyPillar_Top_EventScript_DefeatedRayquaza2

JadeTheta_EventScript_RayquazaDoneNuzlocke::
	setvar VAR_JADE_THETA, JADE_THETA_RAYQUAZA_DONE
	return

@ ------------------------------------------------------------------ texts
JadeTheta_Text_CozmoCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "COZMO: H-hello? {PLAYER}? It's\n"
	.string "COZMO, from FALLARBOR!\p"
	.string "Meteorites are falling all over\n"
	.string "HOENN. Far too many of them!\p"
	.string "My wife and I are collecting\n"
	.string "samples in METEOR FALLS.\p"
	.string "But the POKéMON deep inside are\n"
	.string "so strong… Could you come?\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

JadeTheta_Text_SpaceCenterCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "DIRECTOR: {PLAYER}! It's the\n"
	.string "SPACE CENTER! Come back at once.\p"
	.string "It's about your sample. This\n"
	.string "can't wait!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

JadeTheta_Text_CozmoAsks:
	.string "{PLAYER}! You came!\p"
	.string "Look at these. Every rock here\n"
	.string "is fresh from the sky.\p"
	.string "Something up there is breaking\n"
	.string "apart, and it's coming our way.\p"
	.string "We need one last sample, from\n"
	.string "deep in the caves below.\p"
	.string "But a SHELGON has made its den\n"
	.string "right on top of it!\p"
	.string "Could you fetch it for me? We'll\n"
	.string "wait here, where it's safe.$"

JadeTheta_Text_WifeBeCareful:
	.string "Do be careful. That SHELGON\n"
	.string "won't give up its den lightly.$"

JadeTheta_Text_WifeWelcome:
	.string "Oh, you must be {PLAYER}.\n"
	.string "My husband's been expecting you.$"

JadeTheta_Text_WifeSpaceCenter:
	.string "MOSSDEEP's SPACE CENTER will\n"
	.string "know what to make of it.$"

JadeTheta_Text_CozmoReminder:
	.string "The last sample lies in the\n"
	.string "deepest chamber, down below.\p"
	.string "That SHELGON won't move for\n"
	.string "anyone. You'll have to battle it!$"

JadeTheta_Text_CozmoGetsSample:
	.string "That's it! Let me see…\p"
	.string "…This is no ordinary rock.\n"
	.string "It's warm. Almost alive.\p"
	.string "My instruments can't read it.\n"
	.string "But the SPACE CENTER's can!\p"
	.string "Please take it to the SPACE\n"
	.string "CENTER in MOSSDEEP.\p"
	.string "Tell them COZMO sent you. I'll\n"
	.string "call ahead!$"

JadeTheta_Text_CozmoGoToSpaceCenter:
	.string "Please take the sample to the\n"
	.string "SPACE CENTER in MOSSDEEP.\p"
	.string "They'll know what to make of it!$"

JadeTheta_Text_ShelgonGuards:
	.string "The SHELGON is guarding a\n"
	.string "glowing rock!$"

JadeTheta_Text_DenClear:
	.string "The SHELGON's den is clear.$"

JadeTheta_Text_SampleWarm:
	.string "It's faintly warm…\n"
	.string "Better take it to PROF. COZMO.$"

JadeTheta_Text_DirectorTakesSample:
	.string "Ah, you must be {PLAYER}.\n"
	.string "PROF. COZMO called ahead.\p"
	.string "So this is the sample… Hmm!\n"
	.string "Hmm, hmm. Fascinating.$"

JadeTheta_Text_HandedOverSample:
	.string "{PLAYER} handed over the\n"
	.string "METEOR SAMPLE.$"

JadeTheta_Text_DirectorWeWillCall:
	.string "The analysis will take a while.\n"
	.string "We'll call you when we know more.$"

JadeTheta_Text_DirectorGoodLuck:
	.string "SKY PILLAR stands on ROUTE 131,\n"
	.string "west of PACIFIDLOG.\p"
	.string "All of HOENN is counting on you,\n"
	.string "{PLAYER}. Good luck!$"

JadeTheta_Text_DirectorThanks:
	.string "The meteor is gone from every\n"
	.string "screen we have.\p"
	.string "HOENN owes you everything,\n"
	.string "{PLAYER}. Thank you!$"

JadeTheta_Text_ScientistRockets:
	.string "If only the rockets were ready…$"

JadeTheta_Text_CozmoGoodLuck:
	.string "Good luck, {PLAYER}. All of\n"
	.string "HOENN is counting on you.$"

JadeTheta_Text_BriefingCozmo:
	.string "{PLAYER}! Thank goodness.$"

JadeTheta_Text_BriefingDirector:
	.string "Your sample carries a virus. One\n"
	.string "that isn't from this world.\p"
	.string "And there's worse. A huge meteor\n"
	.string "with the same signature…\p"
	.string "…is heading for HOENN. Fast.$"

JadeTheta_Text_BriefingRockets:
	.string "If we launch rockets in time,\n"
	.string "we might push it off course!$"

JadeTheta_Text_BriefingWontTouchIt:
	.string "???: Rockets won't touch it.$"

JadeTheta_Text_BriefingSomethingRiding:
	.string "???: That's no ordinary meteor.\n"
	.string "Something's riding it.$"

JadeTheta_Text_BriefingZinnia:
	.string "Hey there, kid. Remember the\n"
	.string "MAGMA HIDEOUT?\p"
	.string "I'm ZINNIA. Of the DRACONIDS,\n"
	.string "keeper of the dragon guardians.\p"
	.string "Only one POKéMON can stop what's\n"
	.string "coming. RAYQUAZA, lord of the sky.\p"
	.string "Meet me at the top of SKY PILLAR.\n"
	.string "Don't keep the Dragon Lord waiting.$"

JadeTheta_Text_BriefingSpaceSuit:
	.string "…Rockets would take days we\n"
	.string "don't have.\p"
	.string "If she's right, it's in your\n"
	.string "hands now, {PLAYER}.\p"
	.string "The best we can give you is\n"
	.string "this. Our SPACE SUIT.$"

@ T4: Sky Pillar's summit
JadeTheta_Text_SummitThereYouAre:
	.string "ZINNIA: There you are, kid.\p"
	.string "My people, the DRACONIDS, have\n"
	.string "watched over this tower forever.\p"
	.string "Over RAYQUAZA. Over all the\n"
	.string "dragon guardians.$"

JadeTheta_Text_SummitLati:
	.string "Even your LATI…\n"
	.string "The EON guardians chose you\l"
	.string "before I did.$"

JadeTheta_Text_SummitAster:
	.string "Long ago, something fell from\n"
	.string "the stars. Our keeper, ASTER,\l"
	.string "rode the Dragon Lord up to meet it.\p"
	.string "RAYQUAZA came back.\p"
	.string "…She didn't.$"

JadeTheta_Text_SummitRightAster:
	.string "Right, ASTER?\n"
	.string "…I named this one after her.$"

JadeTheta_Text_SummitMyTurn:
	.string "Now it's back. Stronger.\n"
	.string "We call it THETA.\p"
	.string "It hurt the Dragon Lord before\n"
	.string "you ever got here.\p"
	.string "My turn now. Ride up, hit it with\n"
	.string "everything, don't come back.\p"
	.string "That's what keepers do.\n"
	.string "And I'm ready for it.$"

JadeTheta_Text_SummitChoosingTheKid:
	.string "ZINNIA: …You're choosing\n"
	.string "the KID?$"

JadeTheta_Text_SummitZoruaChoseYou:
	.string "That ZORUA chose you too,\n"
	.string "didn't it? Ran right past me,\l"
	.string "straight to you.$"

JadeTheta_Text_SummitBattleMe:
	.string "…Fine. But I won't send you up\n"
	.string "there on faith.\p"
	.string "Show me you can come back down.\n"
	.string "Battle me!$"

JadeTheta_Text_ZinniaDefeat:
	.string "Hahaha! Okay, okay.\n"
	.string "You win.$"

JadeTheta_Text_ZinniaYouWin:
	.string "ZINNIA: Go on. The Dragon Lord's\n"
	.string "waiting.\p"
	.string "And kid… come back down.\n"
	.string "Promise me.$"

JadeTheta_Text_ZinniaMegaRing:
	.string "Here. You'll need this up there.\n"
	.string "My spare MEGA RING.$"

JadeTheta_Text_MegaUnlocked:
	.string "{PLAYER} can now use\n"
	.string "MEGA EVOLUTION!$"

JadeTheta_Text_ZinniaMegaStones:
	.string "Find a MEGA STONE, trust each\n"
	.string "other, and see what happens.$"

JadeTheta_Text_MegaQuestsAdded:
	.string "{PLAYER}'s POKéNAV beeped!\p"
	.string "Leads on MEGA STONES were added\n"
	.string "to the QUESTS log.$"

JadeTheta_Text_ZinniaRestUp:
	.string "Rest up first. The Dragon Lord\n"
	.string "won't wait long.$"

JadeTheta_Text_SummitReady:
	.string "ZINNIA: Ready, kid?\p"
	.string "Once the Dragon Lord takes off,\n"
	.string "there's no coming back down until\l"
	.string "that meteor's gone.$"

JadeTheta_Text_SummitNotYet:
	.string "ZINNIA: Take your time.\n"
	.string "The sky's not falling… yet.$"

JadeTheta_Text_SummitPartyFull:
	.string "ZINNIA: The Dragon Lord will lead\n"
	.string "your team up there, so it needs\l"
	.string "a spot.\p"
	.string "Pick one to wait in the PC.\n"
	.string "It'll stay there, safe and sound.$"

JadeTheta_Text_SummitSentToPC:
	.string "{STR_VAR_1} was sent to the PC.$"

JadeTheta_Text_SummitBoxesFull:
	.string "ZINNIA: Your PC's full to the\n"
	.string "brim! Make some room first.$"

JadeTheta_Text_SummitLendStrength:
	.string "ZINNIA: Dragon Lord! Lend this\n"
	.string "kid your strength!$"

JadeTheta_Text_RayquazaJoined:
	.string "RAYQUAZA joined {PLAYER}'s team\n"
	.string "as its leader!$"

JadeTheta_Text_SummitHoldOn:
	.string "ZINNIA: Up you go.\n"
	.string "Hold on tight, and don't look down!$"

JadeTheta_Text_SummitCherishBall:
	.string "ZINNIA: No POKé BALLS on you?\p"
	.string "Take this one. Whatever's in that\n"
	.string "meteor, don't let it get away!$"

JadeTheta_Text_GotCherishBall:
	.string "{PLAYER} received a CHERISH BALL.$"

JadeTheta_Text_HomeYoureBack:
	.string "ZINNIA: {PLAYER}! RAYQUAZA!\p"
	.string "You're back…\n"
	.string "You're both back!$"

JadeTheta_Text_HomeThankYou:
	.string "ZINNIA: I watched the sky the whole\n"
	.string "time. A flash, way up high…\p"
	.string "Then shooting stars.\n"
	.string "Hundreds of them.\p"
	.string "I was so sure today was the day I'd\n"
	.string "fly up there and not come back.\p"
	.string "That's how it went for every keeper\n"
	.string "before me.\p"
	.string "But RAYQUAZA chose you…\n"
	.string "and you both came home.\p"
	.string "Thank you, {PLAYER}. Really.$"

JadeTheta_Text_HomeDebris:
	.string "ZINNIA: Heh. It's not done yet.\p"
	.string "Pieces of that meteor came down\n"
	.string "all over HOENN.\p"
	.string "The guardian of the sky won't rest\n"
	.string "until they're all cleared away.$"

JadeTheta_Text_HomeRayquazaLeft:
	.string "RAYQUAZA flew off to clear away\n"
	.string "the meteor's debris.$"

JadeTheta_Text_HomeLiking:
	.string "ZINNIA: It's taken a real liking\n"
	.string "to you, you know.\p"
	.string "Challenge it again sometime…\n"
	.string "if you can find it, that is!$"

JadeTheta_Text_HomeSpaceCenterCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "DIRECTOR: {PLAYER}! It's the\n"
	.string "SPACE CENTER!\p"
	.string "Our telescopes saw the meteor break\n"
	.string "apart. Its signal is gone!\p"
	.string "HOENN is safe. We won't need those\n"
	.string "rockets after all.\p"
	.string "PROF. COZMO is beside himself!\n"
	.string "On behalf of all of us… thank you!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

JadeTheta_Text_HomeMasterBall:
	.string "ZINNIA: The SPACE CENTER, huh?\n"
	.string "They owe you one. So do I.\p"
	.string "Here. A keeper's thanks.$"

JadeTheta_Text_HomeWink:
	.string "ZINNIA: Use it well.\n"
	.string "Or don't! It's yours now.\p"
	.string "May the dragons watch over you,\n"
	.string "{PLAYER}.$"

JadeTheta_Text_HomeLoot:
	.string "The treasures {PLAYER} broke out of\n"
	.string "the meteors came down too!$"

JadeTheta_Text_HomeBye:
	.string "ZINNIA: Well, I'd best be off.\n"
	.string "A keeper's work is never done!\p"
	.string "See you around, {PLAYER}!$"

JadeTheta_Text_SummitWhismur:
	.string "ASTER: Whis! Whismur!$"

JadeTheta_Text_SummitRayquaza:
	.string "RAYQUAZA is watching you.\n"
	.string "Its eyes burn bright.$"

@ T9: a distant roar
JadeTheta_Text_DistantRoar:
	.string "A distant roar in the sky\n"
	.string "calls you…$"

JadeTheta_Text_RayquazaRemembers:
	.string "RAYQUAZA remembers you!$"

@ Project Jade (G19-w, flow 85): Quest plan 2's side quests and requests (jade/docs/design/QUEST_PLAN_2.md).
@ Progress is each quest's stage and the FLAG_JADE_P2_* flags; people that come and go are shown by their map's
@ OnTransition (JadeP2_EventScript_Setup*, temp flags). Step scenes and PokéNav calls: JadePlan2_GetStepScript
@ (src/jade_plan2.c). Quests without a bubble are started by a scene or a found thing, never by the person's talk.

JadeP2_EventScript_Return::
	return

JadeP2_EventScript_ReleaseEnd::
	release
	end

@ VAR_0x8006/8007 and VAR_0x8008/8009: the rewards JadeP2_RequestPay named (a count of 0: none).
JadeP2_EventScript_GiveRequestReward::
	goto_if_eq VAR_0x8007, 0, JadeP2_EventScript_GiveSecondReward
	giveitem VAR_0x8006, VAR_0x8007
JadeP2_EventScript_GiveSecondReward::
	goto_if_eq VAR_0x8009, 0, JadeP2_EventScript_Return
	giveitem VAR_0x8008, VAR_0x8009
	return

@ =====================================================================================================================
@ Map setups (OnTransition)

JadeP2_EventScript_SetupRoute104::
	setflag FLAG_TEMP_13
	goto_if_set FLAG_JADE_P2_PAGE_3, JadeP2_EventScript_Return
	quest_getstate QUEST_HOMEWORK
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_13
	return

JadeP2_EventScript_SetupGraniteCave1F::
	setflag FLAG_TEMP_12
	goto_if_unset FLAG_BADGE01_GET, JadeP2_EventScript_Return
	quest_getstate QUEST_SABLEYE_STASH
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_12
	return

JadeP2_EventScript_SetupGraniteCaveB1F::
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	quest_getstate QUEST_SABLEYE_STASH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	quest_getstage QUEST_SABLEYE_STASH
	goto_if_eq VAR_RESULT, 1, JadeP2_EventScript_ShowSableye
	goto_if_ne VAR_RESULT, 0, JadeP2_EventScript_Return
	goto_if_unset FLAG_JADE_P2_GLINT_1, JadeP2_EventScript_ShowGlint1
	goto_if_unset FLAG_JADE_P2_GLINT_2, JadeP2_EventScript_ShowGlint2
	clearflag FLAG_TEMP_15
	return
JadeP2_EventScript_ShowGlint1::
	clearflag FLAG_TEMP_13
	return
JadeP2_EventScript_ShowGlint2::
	clearflag FLAG_TEMP_14
	return
JadeP2_EventScript_ShowSableye::
	clearflag FLAG_TEMP_16
	return

@ The shy girl: in Verdanturf until her second chapter opens, then in Lilycove's Contest Hall.
JadeP2_EventScript_SetupVerdanturfTown::
	clearflag FLAG_TEMP_11
	call JadeP2_EventScript_IsRibbonInLilycove
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	setflag FLAG_TEMP_11
	return

JadeP2_EventScript_SetupLilycoveCityContestLobby::
	setflag FLAG_TEMP_11
	call JadeP2_EventScript_IsRibbonInLilycove
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeP2_EventScript_IsRibbonInLilycove::
	setvar VAR_RESULT, FALSE
	goto_if_unset FLAG_BADGE06_GET, JadeP2_EventScript_Return
	quest_getstate QUEST_FIRST_RIBBON
	goto_if_ne VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_NotInLilycove
	setvar VAR_RESULT, TRUE
	return
JadeP2_EventScript_NotInLilycove::
	setvar VAR_RESULT, FALSE
	return

JadeP2_EventScript_SetupRoute113::
	setflag FLAG_TEMP_11
	goto_if_set FLAG_JADE_P2_SPINDA_FOUND, JadeP2_EventScript_Return
	quest_getstate QUEST_LOST_IN_ASH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeP2_EventScript_SetupFieryPath::
	setflag FLAG_TEMP_17
	goto_if_set FLAG_JADE_P2_EMBER, JadeP2_EventScript_Return
	quest_getstate QUEST_TORKOAL_SMOKE
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	quest_getstage QUEST_TORKOAL_SMOKE
	goto_if_ne VAR_RESULT, 1, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_17
	return

JadeP2_EventScript_SetupRoute111::
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	quest_getstate QUEST_SANDSTORM
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_ShowPalaeontologist
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	quest_getstage QUEST_SANDSTORM
	goto_if_ge VAR_RESULT, 2, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_15
	goto_if_set FLAG_JADE_P2_TRAPINCH, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_16
	return
JadeP2_EventScript_ShowPalaeontologist::
	clearflag FLAG_TEMP_17
	return

@ Vivi is away from home while her mother's quest runs, until she has run back (stage 2).
JadeP2_EventScript_SetupRoute111WinstrateFamilysHouse::
	clearflag FLAG_TEMP_11
	quest_getstate QUEST_SANDSTORM
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	quest_getstage QUEST_SANDSTORM
	goto_if_ge VAR_RESULT, 2, JadeP2_EventScript_Return
	setflag FLAG_TEMP_11
	return

JadeP2_EventScript_SetupPetalburgCity::
	setflag FLAG_TEMP_11
	quest_getstate QUEST_OLD_RIVAL
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeP2_EventScript_SetupSootopolisCity::
	setflag FLAG_TEMP_12
	quest_getstate QUEST_OLD_RIVAL_2
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_12
	return

JadeP2_EventScript_SetupRoute133::
	clearflag FLAG_TEMP_11
	quest_getstate QUEST_RAFT
	goto_if_eq VAR_RESULT, QUEST_STATE_NONE, JadeP2_EventScript_Return
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_HideRaft
	quest_getstage QUEST_RAFT
	goto_if_eq VAR_RESULT, 0, JadeP2_EventScript_Return
JadeP2_EventScript_HideRaft::
	setflag FLAG_TEMP_11
	return

JadeP2_EventScript_SetupPacifidlogTown::
	setflag FLAG_TEMP_12
	quest_getstate QUEST_RAFT
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_ShowRoland
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	quest_getstage QUEST_RAFT
	goto_if_eq VAR_RESULT, 0, JadeP2_EventScript_Return
JadeP2_EventScript_ShowRoland::
	clearflag FLAG_TEMP_12
	return

JadeP2_EventScript_SetupRusturfTunnel::
	setflag FLAG_TEMP_11
	goto_if_set FLAG_JADE_P2_LOUDRED, JadeP2_EventScript_Return
	quest_getstate QUEST_NOISE_AFTER_DARK
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	special JadeP2_IsNight
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeP2_EventScript_SetupAbandonedShipUnderwater2::
	setflag FLAG_TEMP_11
	goto_if_set FLAG_JADE_P2_BANETTE, JadeP2_EventScript_Return
	quest_getstate QUEST_SHIPS_LOG
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	quest_getstage QUEST_SHIPS_LOG
	goto_if_ne VAR_RESULT, 1, JadeP2_EventScript_Return
	clearflag FLAG_TEMP_11
	return

@ =====================================================================================================================
@ S1: Field notes (QUEST_FIELD_NOTES, _2, _3): Birch's lab aide; chapters II and III start by a call.

JadeP2_EventScript_AideNotes::
	quest_getstate QUEST_FIELD_NOTES_3
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_AideNotes3
	quest_getstate QUEST_FIELD_NOTES_2
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_AideNotes2
	quest_getstate QUEST_FIELD_NOTES
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_AideNotes1
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeP2_EventScript_Return
	goto_if_unset FLAG_SYS_POKEDEX_GET, JadeP2_EventScript_Return
	msgbox JadeP2_Text_AideOffer, MSGBOX_DEFAULT
	quest_start QUEST_FIELD_NOTES
	release
	end

JadeP2_EventScript_AideNotes1::
	quest_getstage QUEST_FIELD_NOTES
	goto_if_ge VAR_RESULT, 1, JadeP2_EventScript_AideReward1
	setvar VAR_0x8004, 0
	special JadeP2_CountSeen
	msgbox JadeP2_Text_AideProgress, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_AideReward1::
	msgbox JadeP2_Text_AideThanks, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	giveitem ITEM_REPEL, 3
	quest_complete QUEST_FIELD_NOTES
	release
	end

JadeP2_EventScript_AideNotes2::
	quest_getstage QUEST_FIELD_NOTES_2
	goto_if_ge VAR_RESULT, 1, JadeP2_EventScript_AideReward2
	setvar VAR_0x8004, 1
	special JadeP2_CountSeen
	msgbox JadeP2_Text_AideProgress, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_AideReward2::
	msgbox JadeP2_Text_AideThanks, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_M, 2
	quest_complete QUEST_FIELD_NOTES_2
	release
	end

JadeP2_EventScript_AideNotes3::
	quest_getstage QUEST_FIELD_NOTES_3
	goto_if_ge VAR_RESULT, 1, JadeP2_EventScript_AideReward3
	setvar VAR_0x8004, 2
	special JadeP2_CountSeen
	msgbox JadeP2_Text_AideProgress, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_AideReward3::
	msgbox JadeP2_Text_AideNotebookFull, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_L, 2
	quest_complete QUEST_FIELD_NOTES_3
	release
	end

JadeP2_EventScript_FieldNotes2Call::
	lockall
	pokenavcall JadeP2_Text_FieldNotes2Call
	waitmessage
	closemessage
	quest_start QUEST_FIELD_NOTES_2
	releaseall
	end

JadeP2_EventScript_FieldNotes3Call::
	lockall
	pokenavcall JadeP2_Text_FieldNotes3Call
	waitmessage
	closemessage
	quest_start QUEST_FIELD_NOTES_3
	releaseall
	end

@ =====================================================================================================================
@ S1: Spores in the woods (QUEST_SPORES): the mycologist, three mushrooms found only while her quest runs.

JadeP2_EventScript_Mycologist::
	lock
	faceplayer
	quest_getstate QUEST_SPORES
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_MycologistDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_MycologistActive
	msgbox JadeP2_Text_MycologistOffer, MSGBOX_DEFAULT
	quest_start QUEST_SPORES
	release
	end
JadeP2_EventScript_MycologistActive::
	checkitem ITEM_TINY_MUSHROOM, 3
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_MycologistNeedMushrooms
	setvar VAR_0x8004, SPECIES_SHROOMISH
	special JadeP2_HasFamily
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_MycologistNeedShroomish
	msgbox JadeP2_Text_MycologistThanks, MSGBOX_DEFAULT
	removeitem ITEM_TINY_MUSHROOM, 3
	giveitem ITEM_BIG_MUSHROOM
	giveitem ITEM_CHESTO_BERRY, 3
	quest_complete QUEST_SPORES
	msgbox JadeP2_Text_MycologistHollow, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_MycologistNeedMushrooms::
	msgbox JadeP2_Text_MycologistWhere, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_MycologistNeedShroomish::
	msgbox JadeP2_Text_MycologistShroomish, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_MycologistDone::
	msgbox JadeP2_Text_MycologistHollow, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_Mushroom1::
	goto_if_set FLAG_JADE_P2_MUSHROOM_1, JadeP2_EventScript_MushroomNone
	call JadeP2_EventScript_MushroomFind
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_MushroomNone
	setflag FLAG_JADE_P2_MUSHROOM_1
	releaseall
	end

JadeP2_EventScript_Mushroom2::
	goto_if_set FLAG_JADE_P2_MUSHROOM_2, JadeP2_EventScript_MushroomNone
	call JadeP2_EventScript_MushroomFind
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_MushroomNone
	setflag FLAG_JADE_P2_MUSHROOM_2
	releaseall
	end

JadeP2_EventScript_Mushroom3::
	goto_if_set FLAG_JADE_P2_MUSHROOM_3, JadeP2_EventScript_MushroomNone
	call JadeP2_EventScript_MushroomFind
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_MushroomNone
	setflag FLAG_JADE_P2_MUSHROOM_3
	releaseall
	end

@ VAR_RESULT: TRUE once a mushroom went into the bag.
JadeP2_EventScript_MushroomFind::
	quest_getstate QUEST_SPORES
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_MushroomNotNow
	lockall
	msgbox JadeP2_Text_MushroomFound, MSGBOX_DEFAULT
	giveitem ITEM_TINY_MUSHROOM
	return
JadeP2_EventScript_MushroomNotNow::
	setvar VAR_RESULT, FALSE
	return
JadeP2_EventScript_MushroomNone::
	releaseall
	end

@ =====================================================================================================================
@ S1: The wind took my homework (QUEST_HOMEWORK, no bubble): a page blows to the player's feet in Rustboro.

JadeP2_EventScript_PageBlows::
	lockall
	playse SE_M_GUST
	msgbox JadeP2_Text_PageBlows, MSGBOX_DEFAULT
	quest_start QUEST_HOMEWORK
	releaseall
	end

JadeP2_EventScript_CutterPage::
	quest_getstate QUEST_HOMEWORK
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	goto_if_set FLAG_JADE_P2_PAGE_2, JadeP2_EventScript_Return
	msgbox JadeP2_Text_CutterPage, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_PAGE_2
	release
	end

JadeP2_EventScript_PageWingull::
	lock
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox JadeP2_Text_PageWingull, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_WINGULL, 9
	dowildbattle
	setflag FLAG_JADE_P2_PAGE_3
	removeobject LOCALID_ROUTE104_PAGE_WINGULL
	setflag FLAG_TEMP_13
	msgbox JadeP2_Text_PageDropped, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_Student::
	lock
	faceplayer
	quest_getstate QUEST_HOMEWORK
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_StudentDone
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_StudentLost
	quest_getstage QUEST_HOMEWORK
	goto_if_eq VAR_RESULT, 0, JadeP2_EventScript_StudentLost
	msgbox JadeP2_Text_StudentThanks, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_S, 3
	quest_complete QUEST_HOMEWORK
	release
	end
JadeP2_EventScript_StudentLost::
	msgbox JadeP2_Text_StudentLost, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_StudentDone::
	msgbox JadeP2_Text_StudentDone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ S1: Which way will it grow? (QUEST_WHICH_WAY, no bubble): the Route 104 boys' argument starts it.

JadeP2_EventScript_WurmpleArgument::
	lockall
	msgbox JadeP2_Text_WurmpleArgument, MSGBOX_DEFAULT
	quest_start QUEST_WHICH_WAY
	releaseall
	end

JadeP2_EventScript_KidBeautifly::
JadeP2_EventScript_KidDustox::
	lock
	faceplayer
	quest_getstate QUEST_WHICH_WAY
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_KidsDone
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_KidsArguing
	setvar VAR_0x8005, 0
	call JadeP2_EventScript_KidsLookBeautifly
	call JadeP2_EventScript_KidsLookDustox
	goto_if_eq VAR_0x8005, 0, JadeP2_EventScript_KidsWaiting
	quest_getstage QUEST_WHICH_WAY
	goto_if_ne VAR_RESULT, 0, JadeP2_EventScript_KidsBoth
	msgbox JadeP2_Text_KidsFirst, MSGBOX_DEFAULT
	giveitem ITEM_SILVER_POWDER
	quest_setstage QUEST_WHICH_WAY, 1
JadeP2_EventScript_KidsBoth::
	goto_if_unset FLAG_JADE_P2_SHOWN_BEAUTIFLY, JadeP2_EventScript_ReleaseEnd
	goto_if_unset FLAG_JADE_P2_SHOWN_DUSTOX, JadeP2_EventScript_ReleaseEnd
	msgbox JadeP2_Text_KidsBoth, MSGBOX_DEFAULT
	giveitem ITEM_HONEY, 3
	quest_complete QUEST_WHICH_WAY
	release
	end
JadeP2_EventScript_KidsLookBeautifly::
	goto_if_set FLAG_JADE_P2_SHOWN_BEAUTIFLY, JadeP2_EventScript_Return
	setvar VAR_0x8004, SPECIES_BEAUTIFLY
	special JadeP2_HasSpecies
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	setflag FLAG_JADE_P2_SHOWN_BEAUTIFLY
	setvar VAR_0x8005, 1
	msgbox JadeP2_Text_KidsSeeBeautifly, MSGBOX_DEFAULT
	return
JadeP2_EventScript_KidsLookDustox::
	goto_if_set FLAG_JADE_P2_SHOWN_DUSTOX, JadeP2_EventScript_Return
	setvar VAR_0x8004, SPECIES_DUSTOX
	special JadeP2_HasSpecies
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	setflag FLAG_JADE_P2_SHOWN_DUSTOX
	setvar VAR_0x8005, 1
	msgbox JadeP2_Text_KidsSeeDustox, MSGBOX_DEFAULT
	return
JadeP2_EventScript_KidsWaiting::
	msgbox JadeP2_Text_KidsWaiting, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_KidsArguing::
	msgbox JadeP2_Text_KidsArguing, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_KidsDone::
	msgbox JadeP2_Text_KidsDone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ S2: The Sableye's stash (QUEST_SABLEYE_STASH, no bubble): glint on 1F, three on B1F, the Sableye, the collector.

JadeP2_EventScript_Glint0::
	lock
	msgbox JadeP2_Text_Glint0, MSGBOX_DEFAULT
	playmoncry SPECIES_SABLEYE, CRY_MODE_NORMAL
	msgbox JadeP2_Text_GlintSnatched, MSGBOX_DEFAULT
	waitmoncry
	removeobject LOCALID_GRANITE_1F_GLINT
	setflag FLAG_TEMP_12
	quest_setstage QUEST_SABLEYE_STASH, 0 @ takes it like quest_start; a found thing gets no bubble (npc_markers.py reads only quest_start)
	release
	end

JadeP2_EventScript_Glint1::
	lock
	msgbox JadeP2_Text_GlintPebble, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_GLINT_1
	removeobject LOCALID_GRANITE_B1F_GLINT_1
	setflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	addobject LOCALID_GRANITE_B1F_GLINT_2
	release
	end

JadeP2_EventScript_Glint2::
	lock
	msgbox JadeP2_Text_GlintPebble, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_GLINT_2
	removeobject LOCALID_GRANITE_B1F_GLINT_2
	setflag FLAG_TEMP_14
	clearflag FLAG_TEMP_15
	addobject LOCALID_GRANITE_B1F_GLINT_3
	release
	end

JadeP2_EventScript_Glint3::
	lock
	msgbox JadeP2_Text_GlintLast, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_GLINT_3
	removeobject LOCALID_GRANITE_B1F_GLINT_3
	setflag FLAG_TEMP_15
	clearflag FLAG_TEMP_16
	addobject LOCALID_GRANITE_B1F_SABLEYE
	playmoncry SPECIES_SABLEYE, CRY_MODE_NORMAL
	waitmoncry
	release
	end

JadeP2_EventScript_Sableye::
	lock
	faceplayer
	playmoncry SPECIES_SABLEYE, CRY_MODE_ENCOUNTER
	msgbox JadeP2_Text_SableyeClutches, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_SABLEYE, 14
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, JadeP2_EventScript_ReleaseEnd
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, JadeP2_EventScript_ReleaseEnd
	setflag FLAG_JADE_P2_SABLEYE
	removeobject LOCALID_GRANITE_B1F_SABLEYE
	setflag FLAG_TEMP_16
	msgbox JadeP2_Text_SableyeDropped, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE
	release
	end

JadeP2_EventScript_GemCollector::
	lock
	faceplayer
	quest_getstate QUEST_SABLEYE_STASH
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_CollectorDone
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_CollectorTalk
	quest_getstage QUEST_SABLEYE_STASH
	goto_if_ne VAR_RESULT, 2, JadeP2_EventScript_CollectorTalk
	msgbox JadeP2_Text_CollectorStory, MSGBOX_DEFAULT
	giveitem ITEM_NUGGET
	quest_complete QUEST_SABLEYE_STASH
	release
	end
JadeP2_EventScript_CollectorTalk::
	msgbox JadeP2_Text_CollectorTalk, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_CollectorDone::
	msgbox JadeP2_Text_CollectorDone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ S2: The tunnel's echo (QUEST_TUNNEL_ECHO): the musician in the Tunneler's Rest House.

JadeP2_EventScript_Musician::
	lock
	faceplayer
	quest_getstate QUEST_TUNNEL_ECHO
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_MusicianDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_MusicianCheck
	msgbox JadeP2_Text_MusicianOffer, MSGBOX_DEFAULT
	quest_start QUEST_TUNNEL_ECHO
	release
	end
JadeP2_EventScript_MusicianCheck::
	setvar VAR_0x8004, SPECIES_WHISMUR
	special JadeP2_HasFamily
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_MusicianMissing
	setvar VAR_0x8004, SPECIES_WINGULL
	special JadeP2_HasFamily
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_MusicianMissing
	setvar VAR_0x8004, SPECIES_ZUBAT
	special JadeP2_HasFamily
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_MusicianMissing
	msgbox JadeP2_Text_MusicianRecord, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox JadeP2_Text_MusicianThanks, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_S, 3
	quest_complete QUEST_TUNNEL_ECHO
	release
	end
JadeP2_EventScript_MusicianMissing::
	msgbox JadeP2_Text_MusicianMissing, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_MusicianDone::
	msgbox JadeP2_Text_MusicianDone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ S2/S8: Fan mail for STEVEN (QUEST_FAN_MAIL, _2): Devon's greeter.

JadeP2_EventScript_GreeterFanMail::
	quest_getstate QUEST_FAN_MAIL_2
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_GreeterPicture
	quest_getstate QUEST_FAN_MAIL
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_GreeterWaiting
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeP2_EventScript_Return
	checkitem ITEM_LETTER
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	msgbox JadeP2_Text_GreeterOffer, MSGBOX_DEFAULT
	quest_start QUEST_FAN_MAIL
	release
	end
JadeP2_EventScript_GreeterWaiting::
	quest_getstage QUEST_FAN_MAIL
	goto_if_eq VAR_RESULT, 0, JadeP2_EventScript_GreeterNotYet
	msgbox JadeP2_Text_GreeterThanks, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 5
	quest_complete QUEST_FAN_MAIL
	release
	end
JadeP2_EventScript_GreeterNotYet::
	msgbox JadeP2_Text_GreeterNotYet, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_GreeterPicture::
	msgbox JadeP2_Text_GreeterPicture, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	giveitem ITEM_HARD_STONE
	quest_complete QUEST_FAN_MAIL_2
	release
	end

JadeP2_EventScript_FanMail2Call::
	lockall
	pokenavcall JadeP2_Text_FanMail2Call
	waitmessage
	closemessage
	quest_start QUEST_FAN_MAIL_2
	releaseall
	end

@ =====================================================================================================================
@ S3/S6: Rydel's rush (QUEST_RYDEL_RUSH, _2): parcels against the step count (the quests' fail conditions).

JadeP2_EventScript_RydelRush::
	quest_getstate QUEST_RYDEL_RUSH_2
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_RydelRush2
	quest_getstate QUEST_RYDEL_RUSH
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_RydelRush1
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_Return
	goto_if_unset FLAG_RECEIVED_BIKE, JadeP2_EventScript_Return
	goto_if_eq VAR_RESULT, QUEST_STATE_FAILED, JadeP2_EventScript_RydelAgain
	msgbox JadeP2_Text_RydelOffer, MSGBOX_DEFAULT
	goto JadeP2_EventScript_RydelGiveParcels
JadeP2_EventScript_RydelAgain::
	msgbox JadeP2_Text_RydelAgain, MSGBOX_DEFAULT
JadeP2_EventScript_RydelGiveParcels::
	clearflag FLAG_JADE_P2_PARCEL_DAYCARE
	clearflag FLAG_JADE_P2_PARCEL_VERDANTURF
	clearflag FLAG_JADE_P2_PARCEL_SLATEPORT
	quest_start QUEST_RYDEL_RUSH
	release
	end
JadeP2_EventScript_RydelRush1::
	quest_getstage QUEST_RYDEL_RUSH
	goto_if_eq VAR_RESULT, 0, JadeP2_EventScript_RydelHurry
	msgbox JadeP2_Text_RydelPaid, MSGBOX_DEFAULT
	addmoney 3000
	playse SE_SHOP
	msgbox JadeP2_Text_Got3000, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_M, 2
	quest_complete QUEST_RYDEL_RUSH
	release
	end
JadeP2_EventScript_RydelHurry::
	msgbox JadeP2_Text_RydelHurry, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_RydelRush2::
	quest_getstage QUEST_RYDEL_RUSH_2
	goto_if_eq VAR_RESULT, 1, JadeP2_EventScript_RydelHurry
	goto_if_eq VAR_RESULT, 2, JadeP2_EventScript_RydelPaid2
	msgbox JadeP2_Text_RydelFortreeParcel, MSGBOX_DEFAULT
	clearflag FLAG_JADE_P2_PARCEL_FORTREE
	quest_setstage QUEST_RYDEL_RUSH_2, 1
	release
	end
JadeP2_EventScript_RydelPaid2::
	msgbox JadeP2_Text_RydelPaid, MSGBOX_DEFAULT
	addmoney 6000
	playse SE_SHOP
	msgbox JadeP2_Text_Got6000, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW
	quest_complete QUEST_RYDEL_RUSH_2
	release
	end

JadeP2_EventScript_Rydel2Call::
	lockall
	pokenavcall JadeP2_Text_Rydel2Call
	waitmessage
	closemessage
	quest_start QUEST_RYDEL_RUSH_2
	releaseall
	end

JadeP2_EventScript_ParcelDaycare::
	goto_if_set FLAG_JADE_P2_PARCEL_DAYCARE, JadeP2_EventScript_Return
	call JadeP2_EventScript_ParcelDue
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	msgbox JadeP2_Text_ParcelDelivered, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_PARCEL_DAYCARE
	release
	end

JadeP2_EventScript_ParcelVerdanturf::
	goto_if_set FLAG_JADE_P2_PARCEL_VERDANTURF, JadeP2_EventScript_Return
	call JadeP2_EventScript_ParcelDue
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	msgbox JadeP2_Text_ParcelDelivered, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_PARCEL_VERDANTURF
	release
	end

JadeP2_EventScript_ParcelSlateport::
	goto_if_set FLAG_JADE_P2_PARCEL_SLATEPORT, JadeP2_EventScript_Return
	call JadeP2_EventScript_ParcelDue
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_Return
	msgbox JadeP2_Text_ParcelDelivered, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_PARCEL_SLATEPORT
	release
	end

@ VAR_RESULT: TRUE while Rydel's first rush is on its deliveries.
JadeP2_EventScript_ParcelDue::
	quest_getstate QUEST_RYDEL_RUSH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_ParcelNotDue
	quest_getstage QUEST_RYDEL_RUSH
	goto_if_ne VAR_RESULT, 0, JadeP2_EventScript_ParcelNotDue
	setvar VAR_RESULT, TRUE
	return
JadeP2_EventScript_ParcelNotDue::
	setvar VAR_RESULT, FALSE
	return

JadeP2_EventScript_ParcelFortree::
	quest_getstate QUEST_RYDEL_RUSH_2
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	quest_getstage QUEST_RYDEL_RUSH_2
	goto_if_ne VAR_RESULT, 1, JadeP2_EventScript_Return
	msgbox JadeP2_Text_ParcelDelivered, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_PARCEL_FORTREE
	release
	end

@ =====================================================================================================================
@ S3/S7: A first ribbon (QUEST_FIRST_RIBBON, _2): the shy girl, in Verdanturf, then Lilycove's Contest Hall.

JadeP2_EventScript_ShyGirl::
	lock
	faceplayer
	quest_getstate QUEST_FIRST_RIBBON
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_ShyGirlDreams
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_ShyGirlCheck
	msgbox JadeP2_Text_ShyGirlOffer, MSGBOX_DEFAULT
	quest_start QUEST_FIRST_RIBBON
	release
	end
JadeP2_EventScript_ShyGirlCheck::
	special JadeP2_HasAdoringMon
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_ShyGirlHint
	msgbox JadeP2_Text_ShyGirlSees, MSGBOX_DEFAULT
	giveitem ITEM_PECHA_BERRY, 5
	givedecoration DECOR_CUTE_POSTER
	quest_complete QUEST_FIRST_RIBBON
	release
	end
JadeP2_EventScript_ShyGirlHint::
	msgbox JadeP2_Text_ShyGirlHint, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_ShyGirlDreams::
	msgbox JadeP2_Text_ShyGirlDreams, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_ShyGirlLilycove::
	lock
	faceplayer
	quest_getstate QUEST_FIRST_RIBBON_2
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_ShyGirlPractising
	msgbox JadeP2_Text_ShyGirlContestDay, MSGBOX_DEFAULT
	quest_start QUEST_FIRST_RIBBON_2
	closemessage
	fadescreen FADE_TO_BLACK
	msgbox JadeP2_Text_ShyGirlContest, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_FROM_BLACK
	msgbox JadeP2_Text_ShyGirlRibbon, MSGBOX_DEFAULT
	giveitem ITEM_HEART_SCALE, 2
	givedecoration DECOR_GLITTER_MAT
	quest_complete QUEST_FIRST_RIBBON_2
	release
	end
JadeP2_EventScript_ShyGirlPractising::
	msgbox JadeP2_Text_ShyGirlPractising, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ S4: Lost in the ash (QUEST_LOST_IN_ASH): which of the three Spinda is hers is fixed for a save (JadePlan2_GetHerSpinda).

JadeP2_EventScript_SpindaGirl::
	lock
	faceplayer
	quest_getstate QUEST_LOST_IN_ASH
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_SpindaGirlDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_SpindaGirlActive
	msgbox JadeP2_Text_SpindaGirlOffer, MSGBOX_DEFAULT
	call JadeP2_EventScript_SpindaGirlDescribes
	quest_start QUEST_LOST_IN_ASH
	release
	end
JadeP2_EventScript_SpindaGirlActive::
	quest_getstage QUEST_LOST_IN_ASH
	goto_if_ne VAR_RESULT, 0, JadeP2_EventScript_SpindaGirlReward
	call JadeP2_EventScript_SpindaGirlDescribes
	release
	end
JadeP2_EventScript_SpindaGirlReward::
	msgbox JadeP2_Text_SpindaGirlThanks, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_M, 2
	giveitem ITEM_PERSIM_BERRY, 3
	quest_complete QUEST_LOST_IN_ASH
	release
	end
JadeP2_EventScript_SpindaGirlDone::
	msgbox JadeP2_Text_SpindaGirlDone, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_SpindaGirlDescribes::
	special JadeP2_GetHerSpinda
	switch VAR_RESULT
	case 0, JadeP2_EventScript_HerSpinda0
	case 1, JadeP2_EventScript_HerSpinda1
	msgbox JadeP2_Text_SpindaSpots2, MSGBOX_DEFAULT
	return
JadeP2_EventScript_HerSpinda0::
	msgbox JadeP2_Text_SpindaSpots0, MSGBOX_DEFAULT
	return
JadeP2_EventScript_HerSpinda1::
	msgbox JadeP2_Text_SpindaSpots1, MSGBOX_DEFAULT
	return

JadeP2_EventScript_Spinda0::
	lock
	faceplayer
	msgbox JadeP2_Text_SpindaLooks0, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	goto JadeP2_EventScript_SpindaCheck
JadeP2_EventScript_Spinda1::
	lock
	faceplayer
	msgbox JadeP2_Text_SpindaLooks1, MSGBOX_DEFAULT
	setvar VAR_0x8004, 1
	goto JadeP2_EventScript_SpindaCheck
JadeP2_EventScript_Spinda2::
	lock
	faceplayer
	msgbox JadeP2_Text_SpindaLooks2, MSGBOX_DEFAULT
	setvar VAR_0x8004, 2
JadeP2_EventScript_SpindaCheck::
	playmoncry SPECIES_SPINDA, CRY_MODE_NORMAL
	waitmoncry
	quest_getstate QUEST_LOST_IN_ASH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_ReleaseEnd
	special JadeP2_IsHerSpinda
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_SpindaNotHers
	msgbox JadeP2_Text_SpindaIsHers, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JADE_P2_SPINDA_FOUND
	removeobject LOCALID_ROUTE113_SPINDA_0
	removeobject LOCALID_ROUTE113_SPINDA_1
	removeobject LOCALID_ROUTE113_SPINDA_2
	setflag FLAG_TEMP_11
	release
	end
JadeP2_EventScript_SpindaNotHers::
	msgbox JadeP2_Text_SpindaNotHers, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ S4/S5: The Torkoal's smoke (QUEST_TORKOAL_SMOKE): the hot-springs woman; the ember behind Fiery Path's boulders.

JadeP2_EventScript_TorkoalWoman::
	quest_getstate QUEST_TORKOAL_SMOKE
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_Return
	lock
	faceplayer
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_TorkoalActive
	msgbox JadeP2_Text_TorkoalOffer, MSGBOX_DEFAULT
	quest_start QUEST_TORKOAL_SMOKE
	release
	end
JadeP2_EventScript_TorkoalActive::
	quest_getstage QUEST_TORKOAL_SMOKE
	goto_if_eq VAR_RESULT, 1, JadeP2_EventScript_TorkoalWaitEmber
	goto_if_eq VAR_RESULT, 2, JadeP2_EventScript_TorkoalEmber
	checkitem ITEM_CHARCOAL
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_TorkoalNeedCharcoal
	msgbox JadeP2_Text_TorkoalCharcoal, MSGBOX_DEFAULT
	removeitem ITEM_CHARCOAL
	giveitem ITEM_LAVA_COOKIE, 3
	quest_setstage QUEST_TORKOAL_SMOKE, 1
	msgbox JadeP2_Text_TorkoalEmberHint, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_TorkoalNeedCharcoal::
	msgbox JadeP2_Text_TorkoalNeedCharcoal, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_TorkoalWaitEmber::
	msgbox JadeP2_Text_TorkoalEmberHint, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_TorkoalEmber::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, JadeP2_EventScript_TorkoalNoRoom
	msgbox JadeP2_Text_TorkoalSmokes, MSGBOX_DEFAULT
	giveitem ITEM_HEAT_ROCK
	giveegg SPECIES_TORKOAL
	playfanfare MUS_OBTAIN_ITEM
	message JadeP2_Text_GotTorkoalEgg
	waitfanfare
	waitmessage
	quest_complete QUEST_TORKOAL_SMOKE
	release
	end
JadeP2_EventScript_TorkoalNoRoom::
	msgbox JadeP2_Text_TorkoalNoRoom, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_Ember::
	lock
	msgbox JadeP2_Text_EmberFound, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_EMBER
	removeobject LOCALID_FIERY_PATH_EMBER
	setflag FLAG_TEMP_17
	release
	end

@ =====================================================================================================================
@ S4: The summit photo (QUEST_SUMMIT_PHOTO): the photographer; the spot at Mt. Chimney's crater (a step trigger).

JadeP2_EventScript_Photographer::
	lock
	faceplayer
	quest_getstate QUEST_SUMMIT_PHOTO
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_PhotographerDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_PhotographerActive
	msgbox JadeP2_Text_PhotographerOffer, MSGBOX_DEFAULT
	quest_start QUEST_SUMMIT_PHOTO
	release
	end
JadeP2_EventScript_PhotographerActive::
	quest_getstage QUEST_SUMMIT_PHOTO
	goto_if_eq VAR_RESULT, 0, JadeP2_EventScript_PhotographerHint
	msgbox JadeP2_Text_PhotographerThanks, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_M, 3
	quest_complete QUEST_SUMMIT_PHOTO
	release
	end
JadeP2_EventScript_PhotographerHint::
	msgbox JadeP2_Text_PhotographerHint, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_PhotographerDone::
	msgbox JadeP2_Text_PhotographerDone, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_SummitPhoto::
	lockall
	msgbox JadeP2_Text_PhotoPose, MSGBOX_DEFAULT
	closemessage
	playse SE_M_REFLECT
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	setflag FLAG_JADE_P2_PHOTO
	msgbox JadeP2_Text_PhotoTaken, MSGBOX_DEFAULT
	releaseall
	end

@ =====================================================================================================================
@ S4: Lost in the sandstorm (QUEST_SANDSTORM): Victoria; Vivi and a Trapinch by the dig site's door.

JadeP2_EventScript_VictoriaSandstorm::
	quest_getstate QUEST_SANDSTORM
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_VictoriaActive
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeP2_EventScript_Return
	goto_if_unset FLAG_RECEIVED_GO_GOGGLES, JadeP2_EventScript_Return
	msgbox JadeP2_Text_VictoriaOffer, MSGBOX_DEFAULT
	quest_start QUEST_SANDSTORM
	release
	end
JadeP2_EventScript_VictoriaActive::
	quest_getstage QUEST_SANDSTORM
	goto_if_ne VAR_RESULT, 2, JadeP2_EventScript_VictoriaWorried
	msgbox JadeP2_Text_VictoriaThanks, MSGBOX_DEFAULT
	giveitem ITEM_SOFT_SAND
	giveitem ITEM_CHERI_BERRY, 3
	quest_complete QUEST_SANDSTORM
	release
	end
JadeP2_EventScript_VictoriaWorried::
	msgbox JadeP2_Text_VictoriaWorried, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_DesertTrapinch::
	lock
	playmoncry SPECIES_TRAPINCH, CRY_MODE_ENCOUNTER
	msgbox JadeP2_Text_DesertTrapinch, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_TRAPINCH, 24
	dowildbattle
	setflag FLAG_JADE_P2_TRAPINCH
	removeobject LOCALID_ROUTE111_TRAPINCH
	setflag FLAG_TEMP_16
	release
	end

JadeP2_EventScript_DesertVivi::
	lock
	faceplayer
	goto_if_unset FLAG_JADE_P2_TRAPINCH, JadeP2_EventScript_ViviStuck
	msgbox JadeP2_Text_ViviSaved, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ROUTE111_VIVI
	fadescreen FADE_FROM_BLACK
	setflag FLAG_TEMP_15
	quest_setstage QUEST_SANDSTORM, 2
	release
	end
JadeP2_EventScript_ViviStuck::
	msgbox JadeP2_Text_ViviStuck, MSGBOX_DEFAULT
	release
	end


@ =====================================================================================================================
@ S5: The other fossil (QUEST_OTHER_FOSSIL): the palaeontologist, after the sandstorm quest.

JadeP2_EventScript_Palaeontologist::
	lock
	faceplayer
	quest_getstate QUEST_OTHER_FOSSIL
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_PalaeontologistDone
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_PalaeontologistActive
	msgbox JadeP2_Text_PalaeontologistOffer, MSGBOX_DEFAULT
	quest_start QUEST_OTHER_FOSSIL
	release
	end
JadeP2_EventScript_PalaeontologistActive::
	quest_getstage QUEST_OTHER_FOSSIL
	goto_if_eq VAR_RESULT, 0, JadeP2_EventScript_PalaeontologistHint
	msgbox JadeP2_Text_PalaeontologistThanks, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE
	quest_complete QUEST_OTHER_FOSSIL
	release
	end
JadeP2_EventScript_PalaeontologistHint::
	msgbox JadeP2_Text_PalaeontologistHint, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_PalaeontologistDone::
	msgbox JadeP2_Text_PalaeontologistDone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ S5: The pond derby (QUEST_POND_DERBY, no bubble): the poster in Petalburg's Pokémon Center starts it.

JadeP2_EventScript_DerbyPoster::
	lockall
	msgbox JadeP2_Text_DerbyPoster, MSGBOX_DEFAULT
	quest_getstate QUEST_POND_DERBY
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeP2_EventScript_DerbyPosterEnd
	quest_start QUEST_POND_DERBY
JadeP2_EventScript_DerbyPosterEnd::
	releaseall
	end

JadeP2_EventScript_DerbyOrganiser::
	lock
	faceplayer
	quest_getstate QUEST_POND_DERBY
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_DerbyDone
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_DerbyAd
	special JadeP2_HasXLCorphish
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_DerbyTooSmall
	msgbox JadeP2_Text_DerbyWinner, MSGBOX_DEFAULT
	giveitem ITEM_BIG_PEARL
	giveitem ITEM_DIVE_BALL, 5
	quest_complete QUEST_POND_DERBY
	release
	end
JadeP2_EventScript_DerbyAd::
	msgbox JadeP2_Text_DerbyAd, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_DerbyTooSmall::
	msgbox JadeP2_Text_DerbyTooSmall, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_DerbyDone::
	msgbox JadeP2_Text_DerbyDone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ S5: Noise after dark (QUEST_NOISE_AFTER_DARK, no bubble): Verdanturf's camper at night (step); Rusturf's Loudred.

JadeP2_EventScript_NoiseComplaint::
	lockall
	playmoncry SPECIES_LOUDRED, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox JadeP2_Text_NoiseComplaint, MSGBOX_DEFAULT
	quest_start QUEST_NOISE_AFTER_DARK
	releaseall
	end

JadeP2_EventScript_CamperNoise::
	quest_getstate QUEST_NOISE_AFTER_DARK
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_Return
	lock
	faceplayer
	quest_getstage QUEST_NOISE_AFTER_DARK
	goto_if_eq VAR_RESULT, 0, JadeP2_EventScript_CamperStillNoisy
	msgbox JadeP2_Text_CamperThanks, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	giveitem ITEM_CHESTO_BERRY, 3
	quest_complete QUEST_NOISE_AFTER_DARK
	release
	end
JadeP2_EventScript_CamperStillNoisy::
	msgbox JadeP2_Text_CamperStillNoisy, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_Loudred::
	lock
	playmoncry SPECIES_LOUDRED, CRY_MODE_ENCOUNTER
	msgbox JadeP2_Text_Loudred, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_LOUDRED, 28
	dowildbattle
	setflag FLAG_JADE_P2_LOUDRED
	removeobject LOCALID_RUSTURF_LOUDRED
	setflag FLAG_TEMP_11
	release
	end

@ =====================================================================================================================
@ S5/S8: Dad's old rival (QUEST_OLD_RIVAL, _2, no bubble): Holt stops the player leaving Petalburg's Gym (step at the door).

JadeP2_EventScript_OldRivalAppears::
	lockall
	quest_start QUEST_OLD_RIVAL
	clearflag FLAG_TEMP_11
	addobject LOCALID_PETALBURG_OLD_RIVAL
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_PETALBURG_OLD_RIVAL, JadeP2_Movement_RivalWalksUp
	waitmovement 0
	msgbox JadeP2_Text_OldRivalIntro, MSGBOX_DEFAULT
	goto JadeP2_EventScript_OldRivalBattle

JadeP2_EventScript_OldRival::
	lockall
	faceplayer
	msgbox JadeP2_Text_OldRivalAgain, MSGBOX_DEFAULT
JadeP2_EventScript_OldRivalBattle::
	trainerbattle_no_intro TRAINER_JADE_OLD_RIVAL_1, JadeP2_Text_OldRivalDefeat
	msgbox JadeP2_Text_OldRivalAfter, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_BELT
	quest_complete QUEST_OLD_RIVAL
	closemessage
	applymovement LOCALID_PETALBURG_OLD_RIVAL, JadeP2_Movement_RivalLeaves
	waitmovement 0
	removeobject LOCALID_PETALBURG_OLD_RIVAL
	setflag FLAG_TEMP_11
	releaseall
	end

JadeP2_EventScript_OldRival2Call::
	lockall
	pokenavcall JadeP2_Text_OldRival2Call
	waitmessage
	closemessage
	quest_start QUEST_OLD_RIVAL_2
	releaseall
	end

JadeP2_EventScript_OldRival2::
	lockall
	faceplayer
	msgbox JadeP2_Text_OldRival2Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_OLD_RIVAL_2, JadeP2_Text_OldRival2Defeat
	msgbox JadeP2_Text_OldRival2After, MSGBOX_DEFAULT
	giveitem ITEM_EXPERT_BELT
	quest_complete QUEST_OLD_RIVAL_2
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SOOTOPOLIS_OLD_RIVAL
	setflag FLAG_TEMP_12
	fadescreen FADE_FROM_BLACK
	releaseall
	end

JadeP2_Movement_RivalWalksUp:
	walk_up
	walk_up
	step_end

JadeP2_Movement_RivalLeaves:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ =====================================================================================================================
@ S6/S8: The ship's log (QUEST_SHIPS_LOG, no bubble): four pages on the Abandoned Ship, then the flooded cabin (Dive).

JadeP2_EventScript_LogPage1::
	lock
	msgbox JadeP2_Text_LogPage1, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_LOG_1
	removeobject LOCALID_SHIP_LOG_PAGE_1
	goto JadeP2_EventScript_LogPage
JadeP2_EventScript_LogPage2::
	lock
	msgbox JadeP2_Text_LogPage2, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_LOG_2
	removeobject LOCALID_SHIP_LOG_PAGE_2
	goto JadeP2_EventScript_LogPage
JadeP2_EventScript_LogPage3::
	lock
	msgbox JadeP2_Text_LogPage3, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_LOG_3
	removeobject LOCALID_SHIP_LOG_PAGE_3
	goto JadeP2_EventScript_LogPage
JadeP2_EventScript_LogPage4::
	lock
	msgbox JadeP2_Text_LogPage4, MSGBOX_DEFAULT
	setflag FLAG_JADE_P2_LOG_4
	removeobject LOCALID_SHIP_LOG_PAGE_4
JadeP2_EventScript_LogPage::
	quest_getstate QUEST_SHIPS_LOG
	goto_if_ne VAR_RESULT, QUEST_STATE_NONE, JadeP2_EventScript_LogPageCount
	quest_setstage QUEST_SHIPS_LOG, 0 @ takes it like quest_start; a found page gets no bubble (npc_markers.py reads only quest_start)
JadeP2_EventScript_LogPageCount::
	goto_if_unset FLAG_JADE_P2_LOG_1, JadeP2_EventScript_ReleaseEnd
	goto_if_unset FLAG_JADE_P2_LOG_2, JadeP2_EventScript_ReleaseEnd
	goto_if_unset FLAG_JADE_P2_LOG_3, JadeP2_EventScript_ReleaseEnd
	goto_if_unset FLAG_JADE_P2_LOG_4, JadeP2_EventScript_ReleaseEnd
	msgbox JadeP2_Text_LogComplete, MSGBOX_DEFAULT
	giveitem ITEM_SPELL_TAG
	release
	end

JadeP2_EventScript_Banette::
	lock
	playmoncry SPECIES_BANETTE, CRY_MODE_ENCOUNTER
	msgbox JadeP2_Text_Banette, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_BANETTE, 40
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, JadeP2_EventScript_ReleaseEnd
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, JadeP2_EventScript_ReleaseEnd
	removeobject LOCALID_SHIP_CABIN_BANETTE
	setflag FLAG_TEMP_11
	msgbox JadeP2_Text_CabinFound, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 2
	giveitem ITEM_CLEANSE_TAG
	setflag FLAG_JADE_P2_BANETTE
	release
	end

@ =====================================================================================================================
@ S8: The raft that drifted (QUEST_RAFT, no bubble): Roland on Route 133's shoal (the scene as the player nears), home.

JadeP2_EventScript_RaftHelp::
	lockall
	msgbox JadeP2_Text_RaftHelp, MSGBOX_DEFAULT
	quest_start QUEST_RAFT
	releaseall
	end

JadeP2_EventScript_RaftFisherman::
	lock
	faceplayer
	quest_getstate QUEST_RAFT
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_RaftShout
	msgbox JadeP2_Text_RaftBattle, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JADE_FISHERMAN_ROLAND, JadeP2_Text_RaftDefeat
	msgbox JadeP2_Text_RaftTow, MSGBOX_DEFAULT
	closemessage
	quest_setstage QUEST_RAFT, 1
	setflag FLAG_TEMP_11
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ROUTE133_RAFT_FISHERMAN
	warp MAP_PACIFIDLOG_TOWN, 9, 16
	waitstate
	release
	end
JadeP2_EventScript_RaftShout::
	msgbox JadeP2_Text_RaftHelp, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_RolandHome::
	lock
	faceplayer
	quest_getstate QUEST_RAFT
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeP2_EventScript_RolandDone
	msgbox JadeP2_Text_RolandThanks, MSGBOX_DEFAULT
	giveitem ITEM_DAMP_ROCK
	giveitem ITEM_BIG_PEARL
	quest_complete QUEST_RAFT
	release
	end
JadeP2_EventScript_RolandDone::
	msgbox JadeP2_Text_RolandDone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================================================================
@ Requests. The day's (week's) task: JadeP2_RequestTask (STR_VAR_1/2); checked by JadeP2_RequestCheck, paid by
@ JadeP2_RequestPay. Daily ones are marked done by a daily flag, weekly ones by their week stamp (JadeP2_StampWeek).
@ The request is taken again (quest_start on a done quest) with each new task; only the first offer shows a bubble.

@ R1 Berries for the cart (daily)
JadeP2_EventScript_BerryCart::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_JADE_BERRY_CART, JadeP2_EventScript_BerryCartTomorrow
	setvar VAR_0x8004, JADE_REQ_BERRY
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_BERRY_CART
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_BerryCartAsk
	msgbox JadeP2_Text_BerryCartOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_BERRY_CART
JadeP2_EventScript_BerryCartAsk::
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_BerryCartWaiting
	msgbox JadeP2_Text_BerryCartTake, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeP2_EventScript_ReleaseEnd
	setvar VAR_0x8004, JADE_REQ_BERRY
	special JadeP2_RequestPay
	msgbox JadeP2_Text_BerryCartThanks, MSGBOX_DEFAULT
	call JadeP2_EventScript_GiveRequestReward
	setflag FLAG_DAILY_JADE_BERRY_CART
	quest_complete QUEST_REQ_BERRY_CART
	release
	end
JadeP2_EventScript_BerryCartWaiting::
	msgbox JadeP2_Text_BerryCartWaiting, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_BerryCartTomorrow::
	msgbox JadeP2_Text_BerryCartTomorrow, MSGBOX_DEFAULT
	release
	end

@ R2 The apprentice's spar (daily)
JadeP2_EventScript_Apprentice::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_JADE_APPRENTICE, JadeP2_EventScript_ApprenticeTomorrow
	setvar VAR_0x8004, JADE_REQ_SPAR
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_APPRENTICE_SPAR
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_ApprenticeAsk
	msgbox JadeP2_Text_ApprenticeOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_APPRENTICE_SPAR
JadeP2_EventScript_ApprenticeAsk::
	msgbox JadeP2_Text_ApprenticeType, MSGBOX_DEFAULT
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_ApprenticeWrongLead
	msgbox JadeP2_Text_ApprenticeReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeP2_EventScript_ReleaseEnd
	cleartrainerflag TRAINER_JADE_APPRENTICE_KOJI
	trainerbattle_no_intro TRAINER_JADE_APPRENTICE_KOJI, JadeP2_Text_ApprenticeDefeat
	setvar VAR_0x8004, JADE_REQ_SPAR
	special JadeP2_RequestPay
	msgbox JadeP2_Text_ApprenticeThanks, MSGBOX_DEFAULT
	call JadeP2_EventScript_GiveRequestReward
	setflag FLAG_DAILY_JADE_APPRENTICE
	quest_complete QUEST_REQ_APPRENTICE_SPAR
	release
	end
JadeP2_EventScript_ApprenticeWrongLead::
	msgbox JadeP2_Text_ApprenticeWrongLead, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_ApprenticeTomorrow::
	msgbox JadeP2_Text_ApprenticeTomorrow, MSGBOX_DEFAULT
	release
	end

@ R3 This week's wanted (weekly)
JadeP2_EventScript_StallKeeper::
	lock
	faceplayer
	setvar VAR_0x8004, JADE_REQ_WANTED
	special JadeP2_WeeklyDone
	goto_if_eq VAR_RESULT, TRUE, JadeP2_EventScript_StallNextWeek
	setvar VAR_0x8004, JADE_REQ_WANTED
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_WEEKS_WANTED
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_StallAsk
	msgbox JadeP2_Text_StallOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_WEEKS_WANTED
JadeP2_EventScript_StallAsk::
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_StallWaiting
	msgbox JadeP2_Text_StallTake, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeP2_EventScript_ReleaseEnd
	setvar VAR_0x8004, JADE_REQ_WANTED
	special JadeP2_RequestPay
	playse SE_SHOP
	msgbox JadeP2_Text_StallPaid, MSGBOX_DEFAULT
	setvar VAR_0x8004, JADE_REQ_WANTED
	special JadeP2_StampWeek
	quest_complete QUEST_REQ_WEEKS_WANTED
	release
	end
JadeP2_EventScript_StallWaiting::
	msgbox JadeP2_Text_StallWaiting, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_StallNextWeek::
	msgbox JadeP2_Text_StallNextWeek, MSGBOX_DEFAULT
	release
	end

@ R4 Eggs on order, R5 Show me that move, R6 Bigger and smaller (weekly; the Pokémon are only shown)
JadeP2_EventScript_Breeder::
	lock
	faceplayer
	setvar VAR_0x8004, JADE_REQ_EGGS
	special JadeP2_WeeklyDone
	goto_if_eq VAR_RESULT, TRUE, JadeP2_EventScript_NextWeek
	setvar VAR_0x8004, JADE_REQ_EGGS
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_EGGS_ON_ORDER
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_BreederAsk
	msgbox JadeP2_Text_BreederOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_EGGS_ON_ORDER
JadeP2_EventScript_BreederAsk::
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_BreederWaiting
	msgbox JadeP2_Text_BreederLovely, MSGBOX_DEFAULT
	setvar VAR_0x8004, JADE_REQ_EGGS
	special JadeP2_RequestPay
	call JadeP2_EventScript_GiveRequestReward
	setvar VAR_0x8004, JADE_REQ_EGGS
	special JadeP2_StampWeek
	quest_complete QUEST_REQ_EGGS_ON_ORDER
	release
	end
JadeP2_EventScript_BreederWaiting::
	msgbox JadeP2_Text_BreederWaiting, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_Granddaughter::
	lock
	faceplayer
	setvar VAR_0x8004, JADE_REQ_MOVE
	special JadeP2_WeeklyDone
	goto_if_eq VAR_RESULT, TRUE, JadeP2_EventScript_NextWeek
	setvar VAR_0x8004, JADE_REQ_MOVE
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_SHOW_MOVE
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_GranddaughterAsk
	msgbox JadeP2_Text_GranddaughterOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_SHOW_MOVE
JadeP2_EventScript_GranddaughterAsk::
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_GranddaughterWaiting
	msgbox JadeP2_Text_GranddaughterWow, MSGBOX_DEFAULT
	giveitem ITEM_HEART_SCALE, 2
	setvar VAR_0x8004, JADE_REQ_MOVE
	special JadeP2_StampWeek
	quest_complete QUEST_REQ_SHOW_MOVE
	release
	end
JadeP2_EventScript_GranddaughterWaiting::
	msgbox JadeP2_Text_GranddaughterWaiting, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_SizeCollector::
	lock
	faceplayer
	setvar VAR_0x8004, JADE_REQ_SIZE
	special JadeP2_WeeklyDone
	goto_if_eq VAR_RESULT, TRUE, JadeP2_EventScript_NextWeek
	setvar VAR_0x8004, JADE_REQ_SIZE
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_BIGGER_SMALLER
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_SizeAsk
	msgbox JadeP2_Text_SizeOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_BIGGER_SMALLER
JadeP2_EventScript_SizeAsk::
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_SizeWaiting
	msgbox JadeP2_Text_SizeRecorded, MSGBOX_DEFAULT
	setvar VAR_0x8004, JADE_REQ_SIZE
	special JadeP2_RequestPay
	call JadeP2_EventScript_GiveRequestReward
	setvar VAR_0x8004, JADE_REQ_SIZE
	special JadeP2_StampWeek
	quest_complete QUEST_REQ_BIGGER_SMALLER
	release
	end
JadeP2_EventScript_SizeWaiting::
	msgbox JadeP2_Text_SizeWaiting, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_NextWeek::
	msgbox JadeP2_Text_NextWeek, MSGBOX_DEFAULT
	release
	end

@ R7 Gym sparring (daily, from the 5th Badge). VAR_0x8005 after JadeP2_RequestTask: the rule (0 one Pokémon, 1 one type, 2 a level limit).
JadeP2_EventScript_GymTrainee::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE05_GET, JadeP2_EventScript_TraineeTraining
	goto_if_set FLAG_DAILY_JADE_GYM_SPAR, JadeP2_EventScript_TraineeTomorrow
	setvar VAR_0x8004, JADE_REQ_GYM
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_GYM_SPARRING
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_TraineeRule
	msgbox JadeP2_Text_TraineeOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_GYM_SPARRING
JadeP2_EventScript_TraineeRule::
	switch VAR_0x8005
	case 0, JadeP2_EventScript_TraineeRuleOne
	case 1, JadeP2_EventScript_TraineeRuleType
	msgbox JadeP2_Text_TraineeRuleLevel, MSGBOX_DEFAULT
	goto JadeP2_EventScript_TraineeCheck
JadeP2_EventScript_TraineeRuleOne::
	msgbox JadeP2_Text_TraineeRuleOne, MSGBOX_DEFAULT
	goto JadeP2_EventScript_TraineeCheck
JadeP2_EventScript_TraineeRuleType::
	msgbox JadeP2_Text_TraineeRuleType, MSGBOX_DEFAULT
JadeP2_EventScript_TraineeCheck::
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_TraineeNotReady
	msgbox JadeP2_Text_TraineeReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeP2_EventScript_ReleaseEnd
	goto_if_eq VAR_0x8005, 0, JadeP2_EventScript_TraineeSolo
	cleartrainerflag TRAINER_JADE_TRAINEE_TEAM
	trainerbattle_no_intro TRAINER_JADE_TRAINEE_TEAM, JadeP2_Text_TraineeDefeat
	goto JadeP2_EventScript_TraineeWon
JadeP2_EventScript_TraineeSolo::
	cleartrainerflag TRAINER_JADE_TRAINEE_SOLO
	trainerbattle_no_intro TRAINER_JADE_TRAINEE_SOLO, JadeP2_Text_TraineeDefeat
JadeP2_EventScript_TraineeWon::
	setvar VAR_0x8004, JADE_REQ_GYM
	special JadeP2_RequestPay
	playse SE_SHOP
	msgbox JadeP2_Text_TraineePaid, MSGBOX_DEFAULT
	call JadeP2_EventScript_GiveRequestReward
	setflag FLAG_DAILY_JADE_GYM_SPAR
	quest_complete QUEST_REQ_GYM_SPARRING
	release
	end
JadeP2_EventScript_TraineeNotReady::
	msgbox JadeP2_Text_TraineeNotReady, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_TraineeTomorrow::
	msgbox JadeP2_Text_TraineeTomorrow, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_TraineeTraining::
	msgbox JadeP2_Text_TraineeTraining, MSGBOX_DEFAULT
	release
	end

@ R8 Weather watch (daily): stage 0 ends on the named route in the named weather (a step trigger), stage 1 the report.
JadeP2_EventScript_WeatherWatcher::
	lock
	faceplayer
	quest_getstate QUEST_REQ_WEATHER_WATCH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_WeatherNew
	quest_getstage QUEST_REQ_WEATHER_WATCH
	goto_if_eq VAR_RESULT, 1, JadeP2_EventScript_WeatherReport
	setvar VAR_0x8004, JADE_REQ_WEATHER
	special JadeP2_RequestTask
	msgbox JadeP2_Text_WeatherTask, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_WeatherNew::
	goto_if_set FLAG_DAILY_JADE_WEATHER, JadeP2_EventScript_WeatherTomorrow
	setvar VAR_0x8004, JADE_REQ_WEATHER
	special JadeP2_RequestTask
	msgbox JadeP2_Text_WeatherOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_WEATHER_WATCH
	msgbox JadeP2_Text_WeatherTask, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_WeatherReport::
	msgbox JadeP2_Text_WeatherThanks, MSGBOX_DEFAULT
	setvar VAR_0x8004, JADE_REQ_WEATHER
	special JadeP2_RequestPay
	call JadeP2_EventScript_GiveRequestReward
	setflag FLAG_DAILY_JADE_WEATHER
	quest_complete QUEST_REQ_WEATHER_WATCH
	release
	end
JadeP2_EventScript_WeatherTomorrow::
	msgbox JadeP2_Text_WeatherTomorrow, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_WeatherSeen::
	lockall
	setvar VAR_0x8004, JADE_REQ_WEATHER
	special JadeP2_RequestTask
	msgbox JadeP2_Text_WeatherSeen, MSGBOX_DEFAULT
	quest_setstage QUEST_REQ_WEATHER_WATCH, 1
	releaseall
	end

@ R9 Treehouse supplies (weekly, once The Bad Omen was taken): VAR_0x8006 after JadeP2_RequestPay is the chair.
JadeP2_EventScript_Carpenter::
	lock
	faceplayer
	quest_getstate QUEST_ABSOL_OMEN
	goto_if_eq VAR_RESULT, QUEST_STATE_NONE, JadeP2_EventScript_CarpenterBusy
	setvar VAR_0x8004, JADE_REQ_SUPPLIES
	special JadeP2_WeeklyDone
	goto_if_eq VAR_RESULT, TRUE, JadeP2_EventScript_NextWeek
	setvar VAR_0x8004, JADE_REQ_SUPPLIES
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_TREEHOUSE
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_CarpenterAsk
	msgbox JadeP2_Text_CarpenterOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_TREEHOUSE
JadeP2_EventScript_CarpenterAsk::
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_CarpenterWaiting
	msgbox JadeP2_Text_CarpenterTake, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeP2_EventScript_ReleaseEnd
	setvar VAR_0x8004, JADE_REQ_SUPPLIES
	special JadeP2_RequestPay
	playse SE_SHOP
	msgbox JadeP2_Text_CarpenterPaid, MSGBOX_DEFAULT
	givedecoration VAR_0x8006
	setvar VAR_0x8004, JADE_REQ_SUPPLIES
	special JadeP2_StampWeek
	quest_complete QUEST_REQ_TREEHOUSE
	release
	end
JadeP2_EventScript_CarpenterWaiting::
	msgbox JadeP2_Text_CarpenterWaiting, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_CarpenterBusy::
	msgbox JadeP2_Text_CarpenterBusy, MSGBOX_DEFAULT
	release
	end

@ R10 Pokéblock tasting (weekly)
JadeP2_EventScript_BlockAssistant::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_POKEBLOCK_CASE, JadeP2_EventScript_AssistantNoCase
	setvar VAR_0x8004, JADE_REQ_POKEBLOCK
	special JadeP2_WeeklyDone
	goto_if_eq VAR_RESULT, TRUE, JadeP2_EventScript_NextWeek
	setvar VAR_0x8004, JADE_REQ_POKEBLOCK
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_POKEBLOCK_TASTING
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_AssistantAsk
	msgbox JadeP2_Text_AssistantOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_POKEBLOCK_TASTING
JadeP2_EventScript_AssistantAsk::
	special JadeP2_RequestCheck
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_AssistantWaiting
	msgbox JadeP2_Text_AssistantTake, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeP2_EventScript_ReleaseEnd
	setvar VAR_0x8004, JADE_REQ_POKEBLOCK
	special JadeP2_RequestPay
	msgbox JadeP2_Text_AssistantTastes, MSGBOX_DEFAULT
	call JadeP2_EventScript_GiveRequestReward
	setvar VAR_0x8004, JADE_REQ_POKEBLOCK
	special JadeP2_StampWeek
	quest_complete QUEST_REQ_POKEBLOCK_TASTING
	release
	end
JadeP2_EventScript_AssistantWaiting::
	msgbox JadeP2_Text_AssistantWaiting, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_AssistantNoCase::
	msgbox JadeP2_Text_AssistantNoCase, MSGBOX_DEFAULT
	release
	end

@ R11 Deep-sea salvage (daily): the crates are signs on five sea floors (JadeP2_EventScript_Crate0-4).
JadeP2_EventScript_Salvager::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_JADE_SALVAGE, JadeP2_EventScript_SalvagerTomorrow
	setvar VAR_0x8004, JADE_REQ_SALVAGE
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_SALVAGE
	goto_if_eq VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_SalvagerSpot
	msgbox JadeP2_Text_SalvagerOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_SALVAGE
JadeP2_EventScript_SalvagerSpot::
	msgbox JadeP2_Text_SalvagerSpot, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_SalvagerTomorrow::
	msgbox JadeP2_Text_SalvagerTomorrow, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_Crate0::
	setvar VAR_0x8007, 0
	goto JadeP2_EventScript_Crate
JadeP2_EventScript_Crate1::
	setvar VAR_0x8007, 1
	goto JadeP2_EventScript_Crate
JadeP2_EventScript_Crate2::
	setvar VAR_0x8007, 2
	goto JadeP2_EventScript_Crate
JadeP2_EventScript_Crate3::
	setvar VAR_0x8007, 3
	goto JadeP2_EventScript_Crate
JadeP2_EventScript_Crate4::
	setvar VAR_0x8007, 4
JadeP2_EventScript_Crate::
	goto_if_set FLAG_DAILY_JADE_SALVAGE, JadeP2_EventScript_CrateNone
	quest_getstate QUEST_REQ_SALVAGE
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_CrateNone
	setvar VAR_0x8004, JADE_REQ_SALVAGE
	special JadeP2_RequestTask
	goto_if_ne VAR_0x8005, VAR_0x8007, JadeP2_EventScript_CrateNone
	lockall
	msgbox JadeP2_Text_CrateFound, MSGBOX_DEFAULT
	setvar VAR_0x8004, JADE_REQ_SALVAGE
	special JadeP2_RequestPay
	call JadeP2_EventScript_GiveRequestReward
	setflag FLAG_DAILY_JADE_SALVAGE
	quest_complete QUEST_REQ_SALVAGE
	releaseall
	end
JadeP2_EventScript_CrateNone::
	end

@ R12 Sky courier (daily, champion with the Eon Flute): a parcel picked up today, delivered by landing at the place.
JadeP2_EventScript_Intern::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_JADE_COURIER, JadeP2_EventScript_InternTomorrow
	setvar VAR_0x8004, JADE_REQ_COURIER
	special JadeP2_RequestTask
	quest_getstate QUEST_REQ_SKY_COURIER
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeP2_EventScript_InternNew
	goto_if_set FLAG_DAILY_JADE_COURIER_OUT, JadeP2_EventScript_InternRemind
	msgbox JadeP2_Text_InternLate, MSGBOX_DEFAULT
	setflag FLAG_DAILY_JADE_COURIER_OUT
	msgbox JadeP2_Text_InternPlace, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_InternNew::
	goto_if_unset FLAG_SYS_GAME_CLEAR, JadeP2_EventScript_InternBusy
	checkitem ITEM_EON_FLUTE
	goto_if_eq VAR_RESULT, FALSE, JadeP2_EventScript_InternBusy
	msgbox JadeP2_Text_InternOffer, MSGBOX_DEFAULT
	quest_start QUEST_REQ_SKY_COURIER
	setflag FLAG_DAILY_JADE_COURIER_OUT
	msgbox JadeP2_Text_InternPlace, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_InternRemind::
	msgbox JadeP2_Text_InternPlace, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_InternTomorrow::
	msgbox JadeP2_Text_InternTomorrow, MSGBOX_DEFAULT
	release
	end
JadeP2_EventScript_InternBusy::
	msgbox JadeP2_Text_InternBusy, MSGBOX_DEFAULT
	release
	end

JadeP2_EventScript_CourierDelivered::
	lockall
	msgbox JadeP2_Text_CourierDelivered, MSGBOX_DEFAULT
	setvar VAR_0x8004, JADE_REQ_COURIER
	special JadeP2_RequestPay
	call JadeP2_EventScript_GiveRequestReward
	setflag FLAG_DAILY_JADE_COURIER
	quest_complete QUEST_REQ_SKY_COURIER
	releaseall
	end

	.include "data/scripts/jade_plan2_text.inc"

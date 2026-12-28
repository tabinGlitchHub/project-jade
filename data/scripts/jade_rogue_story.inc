@ Project Jade (G19-f, flow 85): the story's Rogue reports (jade/docs/design/QUEST_DRAFTS.md §3). The steps that start
@ them are counted by JadeRogueReports_GetStepScript (src/jade_rogue_reports.c).
@ A white flash that stays on the same map uses fadescreenswapbuffers: fadescreenspeed copies the time-of-day tinted
@ colours as the base and tints them again on the way back (FadeSelectedPals), so dusk and night came back darker.

@ ---------------------------------------------------------------------------------------------------------
@ The Sleepless Woods (QUEST_ROGUE_VIGOROTH): Birch's one Rogue report before the title, 500 steps after the 4th
@ badge if the 5th isn't won yet. Stages: 0 go to the woods, 1 follow the noise, 2 the Rogue Vigoroth, 3 tell the
@ keeper. Route 104: the Slakoth keeper (FLAG_TEMP_1A) while it runs, her three Slakoth (FLAG_TEMP_1B) until the
@ Vigoroth is stopped. Petalburg Woods: the Vigoroth (FLAG_TEMP_1A) at the foot of the north-east strip (42,18); the crashes,
@ "Uproar" and "Rampage" come from the player's position (GetWoodsScript).

JadeRogueStory_EventScript_VigorothCall::
	lockall
	pokenavcall JadeRogueStory_Text_VigorothCall
	waitmessage
	closemessage
	call_if_eq VAR_0x8006, TRUE, JadeRogueStory_EventScript_ShowKeeper
	quest_start QUEST_ROGUE_VIGOROTH
	releaseall
	end

@ The call rang on Route 104 (VAR_0x8006 from JadeRogueReports_GetStepScript).
JadeRogueStory_EventScript_ShowKeeper::
	clearflag FLAG_TEMP_1A
	clearflag FLAG_TEMP_1B
	addobject LOCALID_ROUTE104_SLAKOTH_KEEPER
	addobject LOCALID_ROUTE104_SLAKOTH_1
	addobject LOCALID_ROUTE104_SLAKOTH_2
	addobject LOCALID_ROUTE104_SLAKOTH_3
	return

JadeRogueStory_EventScript_VigorothThanksCall::
	lockall
	pokenavcall JadeRogueStory_Text_VigorothThanksCall
	waitmessage
	closemessage
	releaseall
	end

JadeRogueStory_EventScript_Route104Setup::
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	quest_getstate QUEST_ROGUE_VIGOROTH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRogueStory_EventScript_Return
	clearflag FLAG_TEMP_1A
	quest_getstage QUEST_ROGUE_VIGOROTH
	goto_if_ge VAR_RESULT, 3, JadeRogueStory_EventScript_Return
	clearflag FLAG_TEMP_1B
	return

JadeRogueStory_EventScript_Return::
	return

JadeRogueStory_EventScript_SlakothKeeper::
	lock
	faceplayer
	quest_getstate QUEST_ROGUE_VIGOROTH
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeRogueStory_EventScript_KeeperDone
	quest_getstage QUEST_ROGUE_VIGOROTH
	goto_if_ge VAR_RESULT, 3, JadeRogueStory_EventScript_Naptime
	goto_if_ge VAR_RESULT, 1, JadeRogueStory_EventScript_KeeperWaiting
	msgbox JadeRogueStory_Text_Refugees, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE104_SLAKOTH_2, Common_Movement_QuestionMark
	waitmovement 0
	msgbox JadeRogueStory_Text_Snore, MSGBOX_DEFAULT
	quest_setstage QUEST_ROGUE_VIGOROTH, 1
	release
	end

JadeRogueStory_EventScript_KeeperWaiting::
	msgbox JadeRogueStory_Text_KeeperWaiting, MSGBOX_DEFAULT
	release
	end

JadeRogueStory_EventScript_Naptime::
	msgbox JadeRogueStory_Text_WanderedHome, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, JadeRogueStory_EventScript_KeeperBagFull
	msgbox JadeRogueStory_Text_JustStories, MSGBOX_DEFAULT
	quest_complete QUEST_ROGUE_VIGOROTH
	special JadeRogueReports_QueueThanksCall
	release
	end

@ Until the player leaves the map (the next load hides her).
JadeRogueStory_EventScript_KeeperDone::
	msgbox JadeRogueStory_Text_JustStories, MSGBOX_DEFAULT
	release
	end

JadeRogueStory_EventScript_KeeperBagFull::
	msgbox JadeRogueStory_Text_KeeperBagFull, MSGBOX_DEFAULT
	release
	end

JadeRogueStory_EventScript_SleepingSlakoth::
	lock
	msgbox JadeRogueStory_Text_Snore, MSGBOX_DEFAULT
	release
	end

@ Petalburg Woods' OnTransition. Entering the woods ends stage 0.
JadeRogueStory_EventScript_WoodsSetup::
	setflag FLAG_TEMP_1A
	quest_getstate QUEST_ROGUE_VIGOROTH
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRogueStory_EventScript_Return
	quest_getstage QUEST_ROGUE_VIGOROTH
	call_if_eq VAR_RESULT, 0, JadeRogueStory_EventScript_EnteredWoods
	quest_getstage QUEST_ROGUE_VIGOROTH
	goto_if_ge VAR_RESULT, 3, JadeRogueStory_EventScript_Return
	clearflag FLAG_TEMP_1A
	return

JadeRogueStory_EventScript_EnteredWoods::
	quest_setstage QUEST_ROGUE_VIGOROTH, 1
	return

JadeRogueStory_EventScript_WoodsCrash::
	lockall
	playse SE_M_STRENGTH
	call JadeRogueStory_EventScript_ShakeSmall
	waitse
	releaseall
	end

JadeRogueStory_EventScript_ShakeSmall::
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 4  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	return

JadeRogueStory_EventScript_ShakeStrong::
	setvar VAR_0x8004, 3  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	return

@ Where the paths from both doors meet the middle of the woods (stage 1).
JadeRogueStory_EventScript_Uproar::
	lockall
	call JadeRogueStory_EventScript_UproarBeats
	releaseall
	end

JadeRogueStory_EventScript_UproarBeats::
	playse SE_M_MEGA_KICK
	call JadeRogueStory_EventScript_ShakeStrong
	waitse
	applymovement OBJ_EVENT_ID_FOLLOWER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeRogueStory_Text_Racket, MSGBOX_DEFAULT
	closemessage
	quest_setstage QUEST_ROGUE_VIGOROTH, 2
	return

@ The edge of the west clearing (stage 1 or 2; at stage 1 the uproar plays first).
JadeRogueStory_EventScript_Rampage::
	lockall
	quest_getstage QUEST_ROGUE_VIGOROTH
	call_if_eq VAR_RESULT, 1, JadeRogueStory_EventScript_UproarBeats
JadeRogueStory_EventScript_RampageBattle::
	applymovement LOCALID_WOODS_ROGUE_VIGOROTH, JadeRogueStory_Movement_JumpInPlace
	waitmovement 0
	call JadeRogueStory_EventScript_ShakeSmall
	applymovement LOCALID_WOODS_ROGUE_VIGOROTH, JadeRogueStory_Movement_JumpInPlace
	waitmovement 0
	call JadeRogueStory_EventScript_ShakeSmall
	playmoncry SPECIES_VIGOROTH, CRY_MODE_ENCOUNTER
	waitmoncry
	playse SE_M_MEGA_KICK
	call JadeRogueStory_EventScript_ShakeStrong
	waitse
	applymovement LOCALID_WOODS_ROGUE_VIGOROTH, Common_Movement_FacePlayer
	waitmovement 0
	applymovement LOCALID_WOODS_ROGUE_VIGOROTH, JadeRogueStory_Movement_Angry
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeRogueStory_Text_WildPower, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_WOODS_ROGUE_VIGOROTH
	special JadeRogueReports_BuildApproach
	applymovement LOCALID_WOODS_ROGUE_VIGOROTH, gJadeRogueApproach
	waitmovement 0
	setwildbattle SPECIES_VIGOROTH, 30
	createmon 1, 0, SPECIES_VIGOROTH, 30, item=ITEM_SILK_SCARF, nature=NATURE_JOLLY, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_UPROAR, move2=MOVE_SLASH, move3=MOVE_BULK_UP, move4=MOVE_COUNTER
	setvar VAR_0x8004, JADE_ROGUE_BOOST_ATK | JADE_ROGUE_BOOST_SPEED
	special JadeRogueReports_SetupStoryRogue
	setflag FLAG_JADE_NO_RUNNING
	special BattleSetup_StartJadeRogueBattle
	waitstate
	clearflag FLAG_JADE_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, JadeRogueStory_EventScript_VigorothCaught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeRogueStory_EventScript_VigorothAsleep
	releaseall
	end

JadeRogueStory_EventScript_VigorothAsleep::
	applymovement LOCALID_WOODS_ROGUE_VIGOROTH, JadeRogueStory_Movement_Wobble
	waitmovement 0
	msgbox JadeRogueStory_Text_FellAsleep, MSGBOX_DEFAULT
	goto JadeRogueStory_EventScript_Quiet

JadeRogueStory_EventScript_VigorothCaught::
	removeobject LOCALID_WOODS_ROGUE_VIGOROTH
	setflag FLAG_TEMP_1A
	msgbox JadeRogueStory_Text_QuietAtLast, MSGBOX_DEFAULT
JadeRogueStory_EventScript_Quiet::
	closemessage
	delay 60
	playmoncry SPECIES_TAILLOW, CRY_MODE_NORMAL
	waitmoncry
	msgbox JadeRogueStory_Text_PeaceReturns, MSGBOX_DEFAULT
	quest_setstage QUEST_ROGUE_VIGOROTH, 3
	releaseall
	end

@ Talking to the Vigoroth: asleep after the battle; before it, the clearing's edge has already started the battle.
JadeRogueStory_EventScript_VigorothTalk::
	lockall
	quest_getstage QUEST_ROGUE_VIGOROTH
	goto_if_lt VAR_RESULT, 3, JadeRogueStory_EventScript_RampageBattle
	msgbox JadeRogueStory_Text_StillAsleep, MSGBOX_DEFAULT
	releaseall
	end

JadeRogueStory_Movement_JumpInPlace:
	jump_in_place_down
	step_end

JadeRogueStory_Movement_Angry:
	emote_double_exclamation_mark
	step_end

JadeRogueStory_Movement_Wobble:
	face_left
	delay_8
	face_right
	delay_8
	face_left
	delay_16
	face_down
	step_end

JadeRogueStory_Text_VigorothCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "ROGUE REPORT: PETALBURG WOODS\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}! It's BIRCH.\n"
	.string "Listen, a report came to my lab.\p"
	.string "The SLAKOTH of PETALBURG WOODS are\n"
	.string "pouring out onto ROUTE 104.\p"
	.string "Hikers saw a huge, glowing VIGOROTH\n"
	.string "tearing through the woods.\p"
	.string "A Rogue POKéMON… The CHAMPION\n"
	.string "handles those, but he's away.\p"
	.string "You're heading to PETALBURG for\n"
	.string "your next BADGE anyway, right?\p"
	.string "Please take a look on the way!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

JadeRogueStory_Text_VigorothThanksCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PROF. BIRCH: You calmed that Rogue?\n"
	.string "Splendid work, {PLAYER}{KUN}!\p"
	.string "Do you know, Rogue reports are the\n"
	.string "CHAMPION's job? Ha ha! Who knows…\p"
	.string "Maybe one day they'll come to you!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

JadeRogueStory_Text_Refugees:
	.string "Shh! They finally fell asleep.\p"
	.string "My SLAKOTH live in those woods.\n"
	.string "They sleep twenty hours a day.\p"
	.string "Then something started SCREAMING\n"
	.string "in there, day and night.\p"
	.string "They crawled out here, poor dears.\n"
	.string "Three days without a nap!$"

JadeRogueStory_Text_Snore:
	.string "SLAKOTH: Zzz… Zzz…$"

JadeRogueStory_Text_KeeperWaiting:
	.string "The screaming comes from the north-\n"
	.string "east of the woods. Do be careful!$"

JadeRogueStory_Text_WanderedHome:
	.string "They got up and wandered home all\n"
	.string "by themselves. Thank you, dear!\p"
	.string "Here. My SLAKOTH always nap\n"
	.string "holding one of these.$"

JadeRogueStory_Text_JustStories:
	.string "A Rogue POKéMON, here of all places.\n"
	.string "I thought those were just stories.$"

JadeRogueStory_Text_KeeperBagFull:
	.string "Oh, your BAG is full, dear.\n"
	.string "Come back when you've made room.$"

JadeRogueStory_Text_Racket:
	.string "A terrible racket echoes through\n"
	.string "the trees…\p"
	.string "It's coming from the clearing\n"
	.string "in the north-east!$"

JadeRogueStory_Text_WildPower:
	.string "The VIGOROTH is glowing with a\n"
	.string "strange, wild power!\p"
	.string "It won't stop moving for a second!$"

JadeRogueStory_Text_FellAsleep:
	.string "The VIGOROTH yawned a huge yawn…\p"
	.string "…and fell fast asleep!$"

JadeRogueStory_Text_QuietAtLast:
	.string "The woods are quiet at last.$"

JadeRogueStory_Text_PeaceReturns:
	.string "Peace returns to PETALBURG WOODS.$"

JadeRogueStory_Text_StillAsleep:
	.string "The VIGOROTH is fast asleep.$"

@ ---------------------------------------------------------------------------------------------------------
@ The Thousand-Year Tree (QUEST_ROGUE_SHIFTRY, G19-b): the champion's first Rogue report, 300 steps after the title
@ (JadeRogueReports_GetStepScript). Stages: 0 find out where Joy went, 1 get past the Nuzleaf, 2 follow the Nuzleaf
@ into the great tree, 3 get through the Nuzleaf gang, 4 the Rogue Shiftry, 5 back at the Pokémon Center
@ (JADE_ROGUE_SHIFTRY_STAGE_*). Fortree's Pokémon Center: Joy (FLAG_TEMP_1B) is away before stage 5 and a Chansey
@ (FLAG_TEMP_1A) heals at the counter, also after a white-out (src/heal_location.c); after it the Chansey helps at
@ her side (8,2).
@ Route 120: the great tree in the south-west meadow (jade/art/drafts/great_tree), two Nuzleaf sentries (FLAG_TEMP_1C,
@ added by the scene), the player's Zorua or Zoroark (sprite in VAR_OBJ_GFX_ID_0, FLAG_TEMP_1E) and its Nuzleaf
@ illusion (FLAG_TEMP_1F). The forest's edge (x 9-13, y 75-80) starts the sentries (GetTreeScript). A Nuzleaf slips
@ into the bush at the trunk's foot (8,76): a door into MAP_ROUTE120_GREAT_TREE, open during stages 2-4 only.
@ Inside the tree (a room drawn with secret base tiles): Joy asleep in the middle, Nuzleaf and Seedot along the
@ walls, three Nuzleaf in front of the Rogue Shiftry at the far end. Two of them fight the player in a wild double
@ battle (a triple once goal 28's triple battles exist; the third stays put), then the Shiftry.

JadeRogueStory_EventScript_ShiftryCall::
	lockall
	pokenavcall JadeRogueStory_Text_ShiftryCall
	waitmessage
	closemessage
	quest_start QUEST_ROGUE_SHIFTRY
	releaseall
	end

JadeRogueStory_EventScript_FortreePCSetup::
	setflag FLAG_TEMP_1A
	quest_getstate QUEST_ROGUE_SHIFTRY
	goto_if_eq VAR_RESULT, QUEST_STATE_DONE, JadeRogueStory_EventScript_ChanseyBeside
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRogueStory_EventScript_Return
	quest_getstage QUEST_ROGUE_SHIFTRY
	goto_if_ge VAR_RESULT, JADE_ROGUE_SHIFTRY_STAGE_BACK, JadeRogueStory_EventScript_JoyBack
	setflag FLAG_TEMP_1B
	clearflag FLAG_TEMP_1A
	return

JadeRogueStory_EventScript_JoyBack::
	setvar VAR_TEMP_1, 1
JadeRogueStory_EventScript_ChanseyBeside::
	setobjectxyperm LOCALID_FORTREE_CHANSEY, 8, 2
	clearflag FLAG_TEMP_1A
	return

JadeRogueStory_EventScript_FortreeChansey::
	lock
	faceplayer
	specialvar VAR_RESULT, JadeRogueReports_IsChanseyNurse
	goto_if_eq VAR_RESULT, FALSE, JadeRogueStory_EventScript_ChanseyHappy
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox JadeRogueStory_Text_ChanseyAsks, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, JadeRogueStory_EventScript_ChanseyBye
	incrementgamestat GAME_STAT_USED_POKECENTER
	message JadeRogueStory_Text_ChanseyTakes
	waitmessage
	setvar VAR_0x800B, LOCALID_FORTREE_CHANSEY
	call EventScript_PkmnCenterNurse_TakeAndHealPkmn
	msgbox JadeRogueStory_Text_ChanseyHealed, MSGBOX_DEFAULT
	applymovement LOCALID_FORTREE_CHANSEY, Movement_PkmnCenterNurse_Bow
	waitmovement 0
	release
	end

JadeRogueStory_EventScript_ChanseyBye::
	msgbox JadeRogueStory_Text_ChanseyBye, MSGBOX_DEFAULT
	release
	end

JadeRogueStory_EventScript_ChanseyHappy::
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	applymovement LOCALID_FORTREE_CHANSEY, JadeRogueStory_Movement_Heart
	waitmovement 0
	msgbox JadeRogueStory_Text_ChanseyHappy, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ EventScript_AfterWhiteOutHeal, when the Chansey stands in for Joy (VAR_0x800B is its id, src/heal_location.c).
JadeRogueStory_EventScript_ChanseyWhiteOutHeal::
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox JadeRogueStory_Text_ChanseyWhiteOut, MSGBOX_DEFAULT
	waitmoncry
	call EventScript_PkmnCenterNurse_TakeAndHealPkmn
	msgbox JadeRogueStory_Text_ChanseyHealed, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Movement_PkmnCenterNurse_Bow
	waitmovement 0
	fadedefaultbgm
	releaseall
	end

@ FortreeCity_PokemonCenter_1F_EventScript_Gentleman calls this first: it ends the script while the quest needs him.
JadeRogueStory_EventScript_FortreeGentleman::
	quest_getstate QUEST_ROGUE_SHIFTRY
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRogueStory_EventScript_Return
	quest_getstage QUEST_ROGUE_SHIFTRY
	goto_if_ge VAR_RESULT, JADE_ROGUE_SHIFTRY_STAGE_BACK, JadeRogueStory_EventScript_Return
	lock
	faceplayer
	goto_if_ge VAR_RESULT, 1, JadeRogueStory_EventScript_GentlemanHint
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeRogueStory_Text_MissingNurse, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FORTREE_CHANSEY, JadeRogueStory_Movement_Fidget
	waitmovement 0
	quest_setstage QUEST_ROGUE_SHIFTRY, 1
	release
	end

JadeRogueStory_EventScript_GentlemanHint::
	msgbox JadeRogueStory_Text_GentlemanHint, MSGBOX_DEFAULT
	release
	end

@ Fortree's Pokémon Center ON_FRAME, at the last stage (VAR_TEMP_1 from the setup): Joy's thanks.
JadeRogueStory_EventScript_FortreeThanks::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox JadeRogueStory_Text_JoyThanks, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY, 3
	goto_if_eq VAR_RESULT, FALSE, JadeRogueStory_EventScript_JoyBagFull
	applymovement LOCALID_FORTREE_CHANSEY, JadeRogueStory_Movement_Heart
	waitmovement 0
	msgbox JadeRogueStory_Text_JoyTendTree, MSGBOX_DEFAULT
	quest_complete QUEST_ROGUE_SHIFTRY
	releaseall
	end

JadeRogueStory_EventScript_JoyBagFull::
	msgbox JadeRogueStory_Text_JoyBagFull, MSGBOX_DEFAULT
	releaseall
	end

JadeRogueStory_EventScript_Route120Setup::
	setflag FLAG_TEMP_1C
	setflag FLAG_TEMP_1E
	setflag FLAG_TEMP_1F
	return

@ Route120_OnLoad: the bush at the great tree's foot is a way in only while the Nuzleaf are inside (stages 2-4).
JadeRogueStory_EventScript_GreatTreeBush::
	quest_getstate QUEST_ROGUE_SHIFTRY
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRogueStory_EventScript_CloseBush
	quest_getstage QUEST_ROGUE_SHIFTRY
	goto_if_lt VAR_RESULT, JADE_ROGUE_SHIFTRY_STAGE_FOLLOW, JadeRogueStory_EventScript_CloseBush
	goto_if_ge VAR_RESULT, JADE_ROGUE_SHIFTRY_STAGE_BACK, JadeRogueStory_EventScript_CloseBush
	return

JadeRogueStory_EventScript_CloseBush::
	setmetatile 8, 76, METATILE_JADE_GREAT_TREE_BUSH, TRUE
	return

@ Stage 0 or 1: the player reached the forest's edge (x 9-13, y 75-80) and is walked to (11,76), out of the tall grass.
JadeRogueStory_EventScript_Sentries::
	lockall
	hidefollower
	quest_getstage QUEST_ROGUE_SHIFTRY
	call_if_eq VAR_RESULT, 0, JadeRogueStory_EventScript_TreeStage1
	setvar VAR_0x8004, 11
	setvar VAR_0x8005, 76
	special JadeRogueReports_BuildPlayerPath
	applymovement OBJ_EVENT_ID_PLAYER, gJadeRogueApproach
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	addobject LOCALID_ROUTE120_TREE_SENTRY_1
	addobject LOCALID_ROUTE120_TREE_SENTRY_2
	applymovement LOCALID_ROUTE120_TREE_SENTRY_1, JadeRogueStory_Movement_HopRight
	applymovement LOCALID_ROUTE120_TREE_SENTRY_2, JadeRogueStory_Movement_HopRight
	waitmovement 0
	playmoncry SPECIES_NUZLEAF, CRY_MODE_ENCOUNTER
	applymovement LOCALID_ROUTE120_TREE_SENTRY_1, JadeRogueStory_Movement_Angry
	applymovement LOCALID_ROUTE120_TREE_SENTRY_2, JadeRogueStory_Movement_Angry
	waitmovement 0
	waitmoncry
	msgbox JadeRogueStory_Text_WontLetAnyone, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, JadeRogueReports_FindZorua
	goto_if_eq VAR_RESULT, FALSE, JadeRogueStory_EventScript_SentryLeads
	playse SE_BALL_OPEN
	addobject LOCALID_ROUTE120_TREE_ZORUA
	waitse
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
	applymovement LOCALID_ROUTE120_TREE_ZORUA, JadeRogueStory_Movement_Grin
	waitmovement 0
	waitmoncry
	msgbox JadeRogueStory_Text_ZoruaGrins, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE120_TREE_ZORUA, JadeRogueStory_Movement_Spin
	waitmovement 0
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_ROUTE120_TREE_ZORUA
	addobject LOCALID_ROUTE120_TREE_ZORUA_NUZLEAF
	fadescreenswapbuffers FADE_FROM_WHITE
	applymovement LOCALID_ROUTE120_TREE_SENTRY_1, Common_Movement_QuestionMark
	applymovement LOCALID_ROUTE120_TREE_SENTRY_2, Common_Movement_QuestionMark
	waitmovement 0
	msgbox JadeRogueStory_Text_SentriesStare, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE120_TREE_SENTRY_1, JadeRogueStory_Movement_SentryLeaves
	applymovement LOCALID_ROUTE120_TREE_SENTRY_2, JadeRogueStory_Movement_SentryLeaves
	waitmovement 0
	removeobject LOCALID_ROUTE120_TREE_SENTRY_1
	removeobject LOCALID_ROUTE120_TREE_SENTRY_2
	applymovement LOCALID_ROUTE120_TREE_ZORUA_NUZLEAF, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeRogueStory_Text_ThisWay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE120_TREE_ZORUA_NUZLEAF, JadeRogueStory_Movement_IntoBushFromTop
	waitmovement 0
	removeobject LOCALID_ROUTE120_TREE_ZORUA_NUZLEAF
	goto JadeRogueStory_EventScript_IntoTheBush

JadeRogueStory_EventScript_TreeStage1::
	quest_setstage QUEST_ROGUE_SHIFTRY, 1
	return

@ No Zorua or Zoroark in the party: the younger sentry (the lower one) shows the way itself.
JadeRogueStory_EventScript_SentryLeads::
	applymovement LOCALID_ROUTE120_TREE_SENTRY_2, Common_Movement_FaceUp
	waitmovement 0
	delay 30
	applymovement LOCALID_ROUTE120_TREE_SENTRY_2, Common_Movement_FaceRight
	waitmovement 0
	msgbox JadeRogueStory_Text_YoungerSentry, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE120_TREE_SENTRY_1, JadeRogueStory_Movement_SentryLeaves
	waitmovement 0
	removeobject LOCALID_ROUTE120_TREE_SENTRY_1
	applymovement LOCALID_ROUTE120_TREE_SENTRY_2, JadeRogueStory_Movement_IntoBushFromBottom
	waitmovement 0
	removeobject LOCALID_ROUTE120_TREE_SENTRY_2
JadeRogueStory_EventScript_IntoTheBush::
	msgbox JadeRogueStory_Text_SlippedIntoBush, MSGBOX_DEFAULT
	closemessage
	setmetatile 8, 76, METATILE_JADE_GREAT_TREE_BUSH, FALSE
	quest_setstage QUEST_ROGUE_SHIFTRY, JADE_ROGUE_SHIFTRY_STAGE_FOLLOW
	releaseall
	end

@ Inside the great tree (MAP_ROUTE120_GREAT_TREE), ON_TRANSITION. Hidden first: standing Joy (FLAG_TEMP_13), the
@ Zorua (FLAG_TEMP_16) and the guide (FLAG_TEMP_17, the Nuzleaf the player followed, or the Zorua's illusion).
JadeRogueStory_EventScript_GreatTreeSetup::
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	quest_getstate QUEST_ROGUE_SHIFTRY
	goto_if_ne VAR_RESULT, QUEST_STATE_ACTIVE, JadeRogueStory_EventScript_Return
	quest_getstage QUEST_ROGUE_SHIFTRY
	goto_if_eq VAR_RESULT, JADE_ROGUE_SHIFTRY_STAGE_SHIFTRY, JadeRogueStory_EventScript_GreatTreeShiftryDown
	goto_if_ne VAR_RESULT, JADE_ROGUE_SHIFTRY_STAGE_FOLLOW, JadeRogueStory_EventScript_Return
	clearflag FLAG_TEMP_17
	setvar VAR_TEMP_1, 1
	return

@ Back after a white-out against the Shiftry: two of the gang are gone, the third keeps aside, the Shiftry is down.
JadeRogueStory_EventScript_GreatTreeShiftryDown::
	setflag FLAG_TEMP_14
	setobjectxyperm LOCALID_GREAT_TREE_NUZLEAF_2, 3, 3
	setobjectmovementtype LOCALID_GREAT_TREE_NUZLEAF_2, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_GREAT_TREE_SHIFTRY, 5, 3
	return

@ ON_FRAME on arrival at stage 2: the player stands in the doorway (5,12), the guide just ahead of them (5,11).
JadeRogueStory_EventScript_GreatTreeArrive::
	lockall
	setvar VAR_TEMP_1, 0
	hidefollower
	specialvar VAR_RESULT, JadeRogueReports_FindZorua
	goto_if_eq VAR_RESULT, FALSE, JadeRogueStory_EventScript_GuideHides
	applymovement LOCALID_GREAT_TREE_GUIDE, Common_Movement_FaceDown
	waitmovement 0
	delay 16
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_GREAT_TREE_GUIDE
	addobject LOCALID_GREAT_TREE_ZORUA
	fadescreenswapbuffers FADE_FROM_WHITE
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
	applymovement LOCALID_GREAT_TREE_ZORUA, JadeRogueStory_Movement_Grin
	waitmovement 0
	waitmoncry
	msgbox JadeRogueStory_Text_IllusionDrops, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_OPEN
	removeobject LOCALID_GREAT_TREE_ZORUA
	waitse
	goto JadeRogueStory_EventScript_GangSpotsYou

JadeRogueStory_EventScript_GuideHides::
	applymovement LOCALID_GREAT_TREE_GUIDE, JadeRogueStory_Movement_GuideHides
	waitmovement 0
@ The gang and the Shiftry stand too far up the room to be seen (or even spawned) from the doorway: the camera looks
@ up the room first, then comes back.
JadeRogueStory_EventScript_GangSpotsYou::
	special SpawnCameraObject
	applymovement OBJ_EVENT_ID_CAMERA, JadeRogueStory_Movement_CameraUpTheRoom
	waitmovement 0
	applymovement LOCALID_GREAT_TREE_NUZLEAF_1, Common_Movement_ExclamationMark
	applymovement LOCALID_GREAT_TREE_NUZLEAF_2, Common_Movement_ExclamationMark
	applymovement LOCALID_GREAT_TREE_NUZLEAF_3, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_NUZLEAF, CRY_MODE_ENCOUNTER
	applymovement LOCALID_GREAT_TREE_NUZLEAF_1, JadeRogueStory_Movement_Angry
	applymovement LOCALID_GREAT_TREE_NUZLEAF_2, JadeRogueStory_Movement_Angry
	applymovement LOCALID_GREAT_TREE_NUZLEAF_3, JadeRogueStory_Movement_Angry
	waitmovement 0
	waitmoncry
	msgbox JadeRogueStory_Text_InsideTree, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_CAMERA, JadeRogueStory_Movement_CameraBackDown
	waitmovement 0
	special RemoveCameraObject
	quest_setstage QUEST_ROGUE_SHIFTRY, JADE_ROGUE_SHIFTRY_STAGE_NUZLEAF
	releaseall
	end

@ Stage 3, the player within two tiles of the gang (y <= 5, GetTreeScript): two of the three Nuzleaf attack. Lose and
@ the player wakes at Fortree's Pokémon Center; the stage stays and the gang waits for them.
JadeRogueStory_EventScript_NuzleafAmbush::
	lockall
	hidefollower
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playmoncry SPECIES_NUZLEAF, CRY_MODE_ENCOUNTER
	applymovement LOCALID_GREAT_TREE_NUZLEAF_1, JadeRogueStory_Movement_HopDown
	applymovement LOCALID_GREAT_TREE_NUZLEAF_3, JadeRogueStory_Movement_HopDown
	waitmovement 0
	waitmoncry
	msgbox JadeRogueStory_Text_GangAttacks, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_NUZLEAF, 54, ITEM_NONE, SPECIES_NUZLEAF, 54, ITEM_NONE
	setflag FLAG_JADE_NO_RUNNING
	dowildbattle
	clearflag FLAG_JADE_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeRogueStory_EventScript_GangBeaten
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, JadeRogueStory_EventScript_GangBeaten
	releaseall
	end

JadeRogueStory_EventScript_GangBeaten::
	applymovement LOCALID_GREAT_TREE_NUZLEAF_1, JadeRogueStory_Movement_UpTheTrunk
	applymovement LOCALID_GREAT_TREE_NUZLEAF_3, JadeRogueStory_Movement_UpTheTrunk
	waitmovement 0
	removeobject LOCALID_GREAT_TREE_NUZLEAF_1
	removeobject LOCALID_GREAT_TREE_NUZLEAF_3
	applymovement LOCALID_GREAT_TREE_NUZLEAF_2, JadeRogueStory_Movement_StepAside
	waitmovement 0
	msgbox JadeRogueStory_Text_GangFlees, MSGBOX_DEFAULT
	closemessage
	playse SE_M_RAZOR_WIND
	call JadeRogueStory_EventScript_ShakeSmall
	waitse
	applymovement LOCALID_GREAT_TREE_SHIFTRY, JadeRogueStory_Movement_JumpDownFromPerch
	waitmovement 0
	call JadeRogueStory_EventScript_ShakeSmall
	playmoncry SPECIES_SHIFTRY, CRY_MODE_ENCOUNTER
	applymovement LOCALID_GREAT_TREE_SHIFTRY, JadeRogueStory_Movement_Angry
	waitmovement 0
	waitmoncry
	msgbox JadeRogueStory_Text_ShiftryLeaps, MSGBOX_DEFAULT
	closemessage
	quest_setstage QUEST_ROGUE_SHIFTRY, JADE_ROGUE_SHIFTRY_STAGE_SHIFTRY
	releaseall
	end

@ Stage 4, the player a step from the Shiftry's row (y <= 4, GetTreeScript): walked up below it (5,4).
JadeRogueStory_EventScript_ShiftryApproach::
	lockall
	hidefollower
	setvar VAR_0x8004, 5
	setvar VAR_0x8005, 4
	special JadeRogueReports_BuildPlayerPath
	applymovement OBJ_EVENT_ID_PLAYER, gJadeRogueApproach
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
JadeRogueStory_EventScript_ShiftryStandsFirm::
	playmoncry SPECIES_SHIFTRY, CRY_MODE_ENCOUNTER
	applymovement LOCALID_GREAT_TREE_SHIFTRY, JadeRogueStory_Movement_Angry
	waitmovement 0
	waitmoncry
	msgbox JadeRogueStory_Text_Guarding, MSGBOX_DEFAULT
	closemessage
JadeRogueStory_EventScript_ShiftryBattle::
	setwildbattle SPECIES_SHIFTRY, 60
	createmon 1, 0, SPECIES_SHIFTRY, 60, item=ITEM_MIRACLE_SEED, nature=NATURE_MODEST, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_LEAF_STORM, move2=MOVE_HURRICANE, move3=MOVE_DARK_PULSE, move4=MOVE_FAKE_OUT
	setvar VAR_0x8004, JADE_ROGUE_BOOST_SPATK | JADE_ROGUE_BOOST_SPDEF
	special JadeRogueReports_SetupStoryRogue
	setflag FLAG_JADE_NO_RUNNING
	special BattleSetup_StartJadeRogueBattle
	waitstate
	clearflag FLAG_JADE_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, JadeRogueStory_EventScript_ShiftryCaught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeRogueStory_EventScript_ShiftryBeaten
	releaseall
	end

JadeRogueStory_EventScript_ShiftryBeaten::
	msgbox JadeRogueStory_Text_ShiftryBows, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GREAT_TREE_SHIFTRY, JadeRogueStory_Movement_JumpBackUp
	waitmovement 0
	goto JadeRogueStory_EventScript_JoyWakes

JadeRogueStory_EventScript_ShiftryCaught::
	removeobject LOCALID_GREAT_TREE_SHIFTRY
JadeRogueStory_EventScript_JoyWakes::
	closemessage
	removeobject LOCALID_GREAT_TREE_JOY_ASLEEP
	addobject LOCALID_GREAT_TREE_JOY
	applymovement LOCALID_GREAT_TREE_JOY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_GREAT_TREE_JOY, JadeRogueStory_Movement_JoyGetsUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeRogueStory_Text_JoyWakes, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, JadeRogueReports_FindZorua
	goto_if_eq VAR_RESULT, FALSE, JadeRogueStory_EventScript_SeedotGift
	playse SE_BALL_OPEN
	waitse
	msgbox JadeRogueStory_Text_ZoruaDigs, MSGBOX_DEFAULT
	giveitem ITEM_LEAF_STONE
	msgbox JadeRogueStory_Text_JoyZorua, MSGBOX_DEFAULT
	goto JadeRogueStory_EventScript_BackToFortree

JadeRogueStory_EventScript_SeedotGift::
	applymovement LOCALID_GREAT_TREE_WALL_2, JadeRogueStory_Movement_Heart
	waitmovement 0
	msgbox JadeRogueStory_Text_SeedotGift, MSGBOX_DEFAULT
	giveitem ITEM_LEAF_STONE
	msgbox JadeRogueStory_Text_JoySentry, MSGBOX_DEFAULT
JadeRogueStory_EventScript_BackToFortree::
	closemessage
	quest_setstage QUEST_ROGUE_SHIFTRY, JADE_ROGUE_SHIFTRY_STAGE_BACK
	warp MAP_FORTREE_CITY_POKEMON_CENTER_1F, 7, 4
	waitstate
	releaseall
	end

JadeRogueStory_EventScript_ShiftryTalk::
	lockall
	quest_getstage QUEST_ROGUE_SHIFTRY
	goto_if_eq VAR_RESULT, JADE_ROGUE_SHIFTRY_STAGE_SHIFTRY, JadeRogueStory_EventScript_ShiftryStandsFirm
	msgbox JadeRogueStory_Text_ShiftryWatches, MSGBOX_DEFAULT
	releaseall
	end

JadeRogueStory_EventScript_SleepingJoy::
	lock
	msgbox JadeRogueStory_Text_JoyStillAsleep, MSGBOX_DEFAULT
	release
	end

JadeRogueStory_EventScript_SentryTalk::
JadeRogueStory_EventScript_GangTalk::
JadeRogueStory_EventScript_WallNuzleaf::
	lock
	faceplayer
	playmoncry SPECIES_NUZLEAF, CRY_MODE_NORMAL
	msgbox JadeRogueStory_Text_SentryNuu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JadeRogueStory_EventScript_WallSeedot::
	lock
	faceplayer
	playmoncry SPECIES_SEEDOT, CRY_MODE_NORMAL
	msgbox JadeRogueStory_Text_SeedotTalk, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JadeRogueStory_Movement_Fidget:
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_left
	walk_in_place_faster_down
	step_end

JadeRogueStory_Movement_HopRight:
	jump_in_place_right
	step_end

JadeRogueStory_Movement_HopDown:
	jump_in_place_down
	step_end

JadeRogueStory_Movement_Grin:
	face_down
	emote_heart
	step_end

JadeRogueStory_Movement_Spin:
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_4
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	step_end

@ A sentry hops off into the trees west of it.
JadeRogueStory_Movement_SentryLeaves:
	walk_left
	jump_2_up
	step_end

@ The Zorua's illusion, from (11,75) round the player (11,76) and into the bush (8,76).
JadeRogueStory_Movement_IntoBushFromTop:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_up
	set_invisible
	step_end

@ The younger sentry, from (10,76) into the bush (8,76).
JadeRogueStory_Movement_IntoBushFromBottom:
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_up
	set_invisible
	step_end

@ The sentry that led the player in, from the doorway (5,11) to a quiet spot by the east wall (8,9).
JadeRogueStory_Movement_GuideHides:
	face_down
	emote_exclamation_mark
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	face_left
	step_end

@ From the doorway (5,12) to (5,5), where the whole room shows, Shiftry's perch (5,1) included.
JadeRogueStory_Movement_CameraUpTheRoom:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

JadeRogueStory_Movement_CameraBackDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ The two beaten Nuzleaf (4,3) and (6,3) scramble up the hollow trunk.
JadeRogueStory_Movement_UpTheTrunk:
	face_up
	jump_2_up
	set_invisible
	step_end

@ The third Nuzleaf, from (5,3) out of the Shiftry's way (3,3).
JadeRogueStory_Movement_StepAside:
	walk_left
	walk_left
	face_right
	step_end

@ The Shiftry, from its perch (5,1) down in front of it (5,3).
JadeRogueStory_Movement_JumpDownFromPerch:
	jump_2_down
	face_down
	step_end

JadeRogueStory_Movement_JumpBackUp:
	face_up
	delay_16
	jump_2_up
	face_down
	step_end

JadeRogueStory_Movement_JoyGetsUp:
	face_up
	delay_16
	walk_up
	step_end

JadeRogueStory_Text_ShiftryCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "ROGUE REPORT: FORTREE CITY\p"
	.string "PROF. BIRCH: {PLAYER}{KUN}! Er, CHAMPION!\n"
	.string "Ha ha! Your first Rogue report!\p"
	.string "FORTREE's NURSE JOY went into the\n"
	.string "ROUTE 120 forest for herbs at\l"
	.string "dawn, and never came back.\p"
	.string "Hikers saw a huge, glowing\n"
	.string "SHIFTRY nearby.\p"
	.string "CHAMPION, please look into it!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

JadeRogueStory_Text_ChanseyAsks:
	.string "CHANSEY: Chaa-nsey?\p"
	.string "CHANSEY is minding the counter.\n"
	.string "It wants to heal your POKéMON!$"

JadeRogueStory_Text_ChanseyTakes:
	.string "CHANSEY: Chaa!$"

JadeRogueStory_Text_ChanseyHealed:
	.string "CHANSEY: Chaa-nsey!\n"
	.string "Your POKéMON look fully healed!$"

JadeRogueStory_Text_ChanseyBye:
	.string "CHANSEY: Chaa…$"

JadeRogueStory_Text_ChanseyHappy:
	.string "CHANSEY: Chaa-nsey!$"

JadeRogueStory_Text_ChanseyWhiteOut:
	.string "CHANSEY: Chaa-nsey!\p"
	.string "CHANSEY hurries over to heal\n"
	.string "your POKéMON!$"

JadeRogueStory_Text_MissingNurse:
	.string "CHAMPION! You got the report?\n"
	.string "Thank goodness.\p"
	.string "NURSE JOY went to gather herbs in\n"
	.string "the old forest at dawn.\p"
	.string "It's in the south-west of\n"
	.string "ROUTE 120, past the ponds.\p"
	.string "CHANSEY has been minding the\n"
	.string "counter alone ever since.\p"
	.string "The NUZLEAF in that forest are\n"
	.string "tricksters. Only another trickster\l"
	.string "could get past them, I'd say.$"

JadeRogueStory_Text_GentlemanHint:
	.string "NURSE JOY is somewhere in the old\n"
	.string "forest, south-west on ROUTE 120.\p"
	.string "Only another trickster could get\n"
	.string "past those NUZLEAF, I'd say.$"

JadeRogueStory_Text_JoyThanks:
	.string "NURSE JOY: Thank you, CHAMPION.\n"
	.string "Please take these.\p"
	.string "They cure all kinds of ills.$"

JadeRogueStory_Text_JoyTendTree:
	.string "NURSE JOY: CHANSEY did so well on\n"
	.string "its own. I'm so proud of it!\p"
	.string "I'll go back and tend to that old\n"
	.string "tree soon. With an escort!$"

JadeRogueStory_Text_JoyBagFull:
	.string "NURSE JOY: Oh, your BAG is full.\n"
	.string "Come back when you've made room.$"

JadeRogueStory_Text_WontLetAnyone:
	.string "The NUZLEAF won't let anyone into\n"
	.string "their forest!$"

JadeRogueStory_Text_ZoruaGrins:
	.string "{STR_VAR_1} came out of its\n"
	.string "POKé BALL with a mischievous grin!$"

JadeRogueStory_Text_SentriesStare:
	.string "The two NUZLEAF look the new one\n"
	.string "up and down… … …\p"
	.string "Satisfied, they hop off into\n"
	.string "the trees.$"

JadeRogueStory_Text_ThisWay:
	.string "The NUZLEAF… er, {STR_VAR_1}\n"
	.string "looks back at you, as if to say\l"
	.string "“follow me”.$"

JadeRogueStory_Text_YoungerSentry:
	.string "The younger NUZLEAF looks at the\n"
	.string "other one… then at you.\p"
	.string "Its leader's strange glow has it\n"
	.string "worried. It wants you to follow!$"

JadeRogueStory_Text_SlippedIntoBush:
	.string "The NUZLEAF slipped into a bush\n"
	.string "at the foot of the great tree!$"

JadeRogueStory_Text_IllusionDrops:
	.string "{STR_VAR_1} dropped its illusion!\n"
	.string "It looks very pleased with itself.$"

JadeRogueStory_Text_InsideTree:
	.string "The great tree is hollow inside!\n"
	.string "NUZLEAF and SEEDOT line its walls.\p"
	.string "NURSE JOY is lying in the middle\n"
	.string "of the room, fast asleep!\p"
	.string "At the far end, a glowing SHIFTRY\n"
	.string "watches over its gang.$"

JadeRogueStory_Text_GangAttacks:
	.string "The NUZLEAF gang won't let you\n"
	.string "near their leader!$"

JadeRogueStory_Text_GangFlees:
	.string "The beaten NUZLEAF scrambled up\n"
	.string "the hollow trunk!$"

JadeRogueStory_Text_ShiftryLeaps:
	.string "The SHIFTRY leapt down from its\n"
	.string "perch!\p"
	.string "It's glowing with a strange,\n"
	.string "wild power!$"

JadeRogueStory_Text_Guarding:
	.string "The Rogue SHIFTRY stands between\n"
	.string "you and NURSE JOY's way out!$"

JadeRogueStory_Text_ShiftryWatches:
	.string "The SHIFTRY glares down at you\n"
	.string "from its perch.$"

JadeRogueStory_Text_ShiftryBows:
	.string "The SHIFTRY's strange glow faded…\p"
	.string "It bowed its head and leapt back\n"
	.string "up to its perch.$"

JadeRogueStory_Text_JoyWakes:
	.string "NURSE JOY: Oh! {PLAYER}? Where…\n"
	.string "Inside the great tree!\p"
	.string "That SHIFTRY carried me here.\p"
	.string "This tree is over a thousand years\n"
	.string "old, and it's getting sick.\p"
	.string "I think SHIFTRY wanted me to heal\n"
	.string "it. It meant no harm.\p"
	.string "So that was a Rogue POKéMON…\n"
	.string "I'd only ever heard of them.\p"
	.string "Guarding one place for ages can\n"
	.string "fill a POKéMON with wild power.$"

JadeRogueStory_Text_ZoruaDigs:
	.string "{STR_VAR_1} popped out of its\n"
	.string "POKé BALL and dug something shiny\l"
	.string "out of the roots!\p"
	.string "{STR_VAR_1} brought it to you, very\n"
	.string "proud of itself.$"

JadeRogueStory_Text_SeedotGift:
	.string "A SEEDOT shyly rolled something\n"
	.string "shiny over to you!$"

JadeRogueStory_Text_JoyZorua:
	.string "NURSE JOY: Your {STR_VAR_1}\n"
	.string "fooled the NUZLEAF for you?\p"
	.string "What a clever partner!\p"
	.string "Let's go back to FORTREE. I'll come\n"
	.string "and tend to this tree again soon.$"

JadeRogueStory_Text_JoySentry:
	.string "NURSE JOY: That NUZLEAF led you\n"
	.string "here? It must have been so worried.\p"
	.string "Let's go back to FORTREE. I'll come\n"
	.string "and tend to this tree again soon.$"

JadeRogueStory_Text_JoyStillAsleep:
	.string "NURSE JOY is fast asleep.$"

JadeRogueStory_Text_SentryNuu:
	.string "NUZLEAF: Nuu!$"

JadeRogueStory_Text_SeedotTalk:
	.string "SEEDOT: Seedot!$"

JadeRogueStory_Movement_Heart:
	emote_heart
	step_end

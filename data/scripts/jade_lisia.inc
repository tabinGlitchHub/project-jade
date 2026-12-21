@ Project Jade, goal 7: Lisia's introduction, after the ORAS Slateport scene ("Lisia's Miraculous Contest Scouting").
@ Sources: Lisia's ORAS lines from Bulbapedia (https://bulbapedia.bulbagarden.net/wiki/Lisia/Quotes), the crowd's and
@ the Ace Trainers' lines and the order of the scene from Dragon Quill's transcript "Pokemon Omega Ruby Day 7"
@ (http://www.dragon-quill.net/pokemon-omega-ruby-day-7/); when it plays from oraswiki.com's walkthrough part 5
@ (https://oraswiki.com/walkthrough/part-5/): after the Oceanic Museum, on the way out by the north exit.
@ Emerald has no Contest Hall in Slateport, so Jade stages the show as a fan meet-up outside the POKeMON FAN CLUB,
@ filmed by a TV crew that interviews Lisia, and Lisia gives TM Dazzling Gleam instead of the Contest Pass and
@ Pokéblock Kit (G6-b). Lines that are Jade's own, not ORAS's: everything the REPORTER and CAMERAMAN say, the Ace
@ Trainers' first line, the Fan Club in Lisia's greeting, the TM line, and Lilycove's hall in the gift line.
@
@ Once the Devon Parts are delivered (FLAG_DELIVERED_DEVON_GOODS) and until the TM is given
@ (FLAG_JADE_GIFT_TM_DAZZLING_GLEAM), walking through Slateport's north exit (coord events at x 16-20, y 5, on
@ VAR_TEMP_9 = 1) plays the scene: two Ace Trainers hear about the meet-up and run off, the player follows them
@ down to the Fan Club (door 4,26) into the crowd's front row (4,29), Lisia picks the player and gives the TM, then
@ the crowd is gone and the player is left outside the Fan Club.
@ The show's people are map objects hidden by FLAG_TEMP_1D (Lisia, Ali, the reporter, the cameraman, four fans) and
@ FLAG_TEMP_1E (the two Ace Trainers), set here on every map load. The Ace Trainers' templates stand below the north
@ exit (14,13 and 15,13): the scene adds them there, and once they have run off-screen removes them, moves their
@ templates into the crowd (5,30 and 6,30) and clears both flags, so the whole crowd spawns as the camera nears it
@ (objects spawn two to four tiles outside the screen). removeobject hides them all again at the end.

JadeLisia_EventScript_SlateportSetup::
	setflag FLAG_TEMP_1D
	setflag FLAG_TEMP_1E
	goto_if_unset FLAG_DELIVERED_DEVON_GOODS, JadeLisia_EventScript_Return
	goto_if_set FLAG_JADE_GIFT_TM_DAZZLING_GLEAM, JadeLisia_EventScript_Return
	setvar VAR_TEMP_9, 1
JadeLisia_EventScript_Return::
	return

JadeLisia_EventScript_Scene::
	lockall
	hidefollower
	@ Line up on x 18, the middle of the exit, so one path leads to the crowd.
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 16, JadeLisia_EventScript_StepRight2
	call_if_eq VAR_0x8004, 17, JadeLisia_EventScript_StepRight1
	call_if_eq VAR_0x8004, 19, JadeLisia_EventScript_StepLeft1
	call_if_eq VAR_0x8004, 20, JadeLisia_EventScript_StepLeft2
	@ Two Ace Trainers walk up from below the screen (14,13 and 15,13) and spot the shoot.
	addobject LOCALID_SLATEPORT_LISIA_ACE_M
	addobject LOCALID_SLATEPORT_LISIA_ACE_F
	applymovement LOCALID_SLATEPORT_LISIA_ACE_M, JadeLisia_Movement_AceMWalkUp
	applymovement LOCALID_SLATEPORT_LISIA_ACE_F, JadeLisia_Movement_AceFWalkUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement LOCALID_SLATEPORT_LISIA_ACE_M
	waitmovement LOCALID_SLATEPORT_LISIA_ACE_F
	waitmovement LOCALID_PLAYER
	msgbox JadeLisia_Text_AceHeardMeetUp, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA_ACE_F, JadeLisia_Movement_HopLeft
	waitmovement 0
	msgbox JadeLisia_Text_AreYouSerious, MSGBOX_DEFAULT
	closemessage
	@ They run off south. Once they are off-screen they are taken away and put back in the crowd outside the Fan
	@ Club, so they are there when the player arrives.
	applymovement LOCALID_SLATEPORT_LISIA_ACE_M, JadeLisia_Movement_AceMRun
	applymovement LOCALID_SLATEPORT_LISIA_ACE_F, JadeLisia_Movement_AceFRun
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_SLATEPORT_LISIA_ACE_M
	waitmovement LOCALID_SLATEPORT_LISIA_ACE_F
	removeobject LOCALID_SLATEPORT_LISIA_ACE_M
	removeobject LOCALID_SLATEPORT_LISIA_ACE_F
	setobjectxyperm LOCALID_SLATEPORT_LISIA_ACE_M, 5, 30
	setobjectxyperm LOCALID_SLATEPORT_LISIA_ACE_F, 6, 30
	clearflag FLAG_TEMP_1D
	clearflag FLAG_TEMP_1E
	@ The walk down to the Fan Club.
	applymovement LOCALID_PLAYER, JadeLisia_Movement_PlayerToFanClub
	waitmovement LOCALID_PLAYER
	@ The interview.
	playbgm MUS_CONTEST, FALSE
	msgbox JadeLisia_Text_ReporterIntro, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA, JadeLisia_Movement_HopDown
	waitmovement 0
	msgbox JadeLisia_Text_Hi, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_ALTARIA, CRY_MODE_NORMAL
	applymovement LOCALID_SLATEPORT_LISIA_ALI, JadeLisia_Movement_HopDown
	waitmovement 0
	msgbox JadeLisia_Text_AliLiLi, MSGBOX_DEFAULT
	waitmoncry
	msgbox JadeLisia_Text_DiveIn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA_ACE_M, JadeLisia_Movement_HopUp
	waitmovement 0
	msgbox JadeLisia_Text_Yeah, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA, JadeLisia_Movement_Spin
	waitmovement 0
	msgbox JadeLisia_Text_Dazzling, MSGBOX_DEFAULT
	closemessage
	call JadeLisia_EventScript_CrowdHops
	msgbox JadeLisia_Text_Chant, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA, JadeLisia_Movement_HopDown
	waitmovement 0
	msgbox JadeLisia_Text_ShowTitle, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA_FAN_4, JadeLisia_Movement_HopUp
	waitmovement 0
	msgbox JadeLisia_Text_Start, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA_FAN_3, JadeLisia_Movement_HopUp
	waitmovement 0
	msgbox JadeLisia_Text_Boyfriend, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA_FAN_1, JadeLisia_Movement_HopRight
	waitmovement 0
	msgbox JadeLisia_Text_Aliii, MSGBOX_DEFAULT
	closemessage
	@ Eenie, meenie, miney: Lisia looks over the crowd and stops at the player.
	msgbox JadeLisia_Text_ReporterAsks, MSGBOX_DEFAULT
	msgbox JadeLisia_Text_AllRighty, MSGBOX_DEFAULT
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_FaceLeft
	waitmovement 0
	msgbox JadeLisia_Text_Eenie, MSGBOX_DEFAULT
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_FaceRight
	waitmovement 0
	msgbox JadeLisia_Text_Meenie, MSGBOX_DEFAULT
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeLisia_Text_Miney, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeLisia_Text_YouThere, MSGBOX_DEFAULT
	closemessage
	@ Lisia steps down to the player (4,29); the reporter turns and the cameraman steps down to film them both.
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_WalkDown
	applymovement LOCALID_SLATEPORT_LISIA_REPORTER, Common_Movement_FaceDown
	applymovement LOCALID_SLATEPORT_LISIA_CAMERAMAN, JadeLisia_Movement_CameramanReframe
	waitmovement 0
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_FaceRight
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, JadeLisia_EventScript_IntroduceMale
	call_if_eq VAR_RESULT, FEMALE, JadeLisia_EventScript_IntroduceFemale
	call JadeGifts_EventScript_LisiaDazzlingGleam
	msgbox JadeLisia_Text_AboutTm, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_FaceRight
	waitmovement 0
	msgbox JadeLisia_Text_StoryBegins, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_ALTARIA, CRY_MODE_NORMAL
	applymovement LOCALID_SLATEPORT_LISIA_ALI, JadeLisia_Movement_HopDown
	waitmovement 0
	msgbox JadeLisia_Text_Altariii, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_APPLAUSE
	call JadeLisia_EventScript_CrowdHops
	waitse
	applymovement LOCALID_SLATEPORT_LISIA_FAN_3, JadeLisia_Movement_HopUp
	waitmovement 0
	msgbox JadeLisia_Text_SoCute, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeLisia_Text_TryContest, MSGBOX_DEFAULT
	closemessage
	msgbox JadeLisia_Text_ReporterSignOff, MSGBOX_DEFAULT
	closemessage
	msgbox JadeLisia_Text_Cut, MSGBOX_DEFAULT
	closemessage
	msgbox JadeLisia_Text_Thanks, MSGBOX_DEFAULT
	closemessage
	@ The shoot packs up.
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SLATEPORT_LISIA
	removeobject LOCALID_SLATEPORT_LISIA_ALI
	removeobject LOCALID_SLATEPORT_LISIA_CAMERAMAN
	removeobject LOCALID_SLATEPORT_LISIA_REPORTER
	removeobject LOCALID_SLATEPORT_LISIA_FAN_1
	removeobject LOCALID_SLATEPORT_LISIA_FAN_2
	removeobject LOCALID_SLATEPORT_LISIA_FAN_3
	removeobject LOCALID_SLATEPORT_LISIA_FAN_4
	removeobject LOCALID_SLATEPORT_LISIA_ACE_M
	removeobject LOCALID_SLATEPORT_LISIA_ACE_F
	setvar VAR_TEMP_9, 0
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	releaseall
	end

JadeLisia_EventScript_IntroduceMale::
	msgbox JadeLisia_Text_NameMale, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeLisia_Text_BadgesMale, MSGBOX_DEFAULT
	return

JadeLisia_EventScript_IntroduceFemale::
	msgbox JadeLisia_Text_NameFemale, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_LISIA, Common_Movement_FaceDown
	waitmovement 0
	msgbox JadeLisia_Text_BadgesFemale, MSGBOX_DEFAULT
	return

JadeLisia_EventScript_CrowdHops::
	applymovement LOCALID_SLATEPORT_LISIA_FAN_1, JadeLisia_Movement_HopRight
	applymovement LOCALID_SLATEPORT_LISIA_FAN_2, JadeLisia_Movement_HopUp
	applymovement LOCALID_SLATEPORT_LISIA_FAN_3, JadeLisia_Movement_HopUp
	applymovement LOCALID_SLATEPORT_LISIA_FAN_4, JadeLisia_Movement_HopUp
	applymovement LOCALID_SLATEPORT_LISIA_ACE_M, JadeLisia_Movement_HopUp
	applymovement LOCALID_SLATEPORT_LISIA_ACE_F, JadeLisia_Movement_HopUp
	waitmovement 0
	return

JadeLisia_EventScript_StepRight2::
	applymovement LOCALID_PLAYER, JadeLisia_Movement_StepRight2
	waitmovement 0
	return

JadeLisia_EventScript_StepRight1::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	return

JadeLisia_EventScript_StepLeft1::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	return

JadeLisia_EventScript_StepLeft2::
	applymovement LOCALID_PLAYER, JadeLisia_Movement_StepLeft2
	waitmovement 0
	return

JadeLisia_Movement_StepRight2:
	walk_right
	walk_right
	step_end

JadeLisia_Movement_StepLeft2:
	walk_left
	walk_left
	step_end

@ 14,13 -> 14,9, facing the other Ace Trainer.
JadeLisia_Movement_AceMWalkUp:
	walk_up
	walk_up
	walk_up
	walk_up
	face_right
	step_end

@ 15,13 -> 15,9.
JadeLisia_Movement_AceFWalkUp:
	walk_up
	walk_up
	walk_up
	walk_up
	face_left
	step_end

@ 14,9 -> 14,16, off the bottom of the screen.
JadeLisia_Movement_AceMRun:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ 15,9 -> 15,16.
JadeLisia_Movement_AceFRun:
	delay_8
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ 18,5 -> 18,16 -> 17,16 -> 17,29 -> 4,29: the front row, facing Lisia. Column 18 stays clear of the Fat Man's area
@ (20-22, 10-12), column 17 runs down the west side of the POKeMON CENTER (18-21, 17-19), and row 29 is open
@ ground from the MART's corner to the crowd (the MANIAC wanders 8,23-25, the WOMAN stands on 15,31).
JadeLisia_Movement_PlayerToFanClub:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_up
	step_end

@ 6,27 -> 6,28, facing Lisia when she steps down to the player.
JadeLisia_Movement_CameramanReframe:
	walk_down
	face_left
	step_end

JadeLisia_Movement_Spin:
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
	jump_in_place_down
	step_end

JadeLisia_Movement_HopUp:
	jump_in_place_up
	step_end

JadeLisia_Movement_HopDown:
	jump_in_place_down
	step_end

JadeLisia_Movement_HopLeft:
	jump_in_place_left
	step_end

JadeLisia_Movement_HopRight:
	jump_in_place_right
	step_end

@ Jade's own line (ORAS: "Hey! That's LISIA and ALI doing a shoot over there!").
JadeLisia_Text_AceHeardMeetUp:
	.string "Hey! LISIA and ALI are having a\n"
	.string "fan meet-up at the POKéMON FAN\l"
	.string "CLUB, and it's being filmed for TV!$"

JadeLisia_Text_AreYouSerious:
	.string "Are you serious?!\n"
	.string "LISIA! Let's go!$"

@ Jade's own line.
JadeLisia_Text_ReporterIntro:
	.string "REPORTER: We're coming to you live\n"
	.string "from SLATEPORT's POKéMON FAN CLUB,\l"
	.string "where a certain star is meeting\l"
	.string "her fans today!\p"
	.string "So, what brings you here?$"

@ ORAS's line, with the Fan Club in place of the Contest Hall's city.
JadeLisia_Text_Hi:
	.string "LISIA: Hiiiiii, ev-er-y-bo-dy!\n"
	.string "LISIA here!\p"
	.string "Me and my ALTARIA, ALI, have\n"
	.string "come to SLATEPORT CITY's POKéMON\l"
	.string "FAN CLUB for a bit of FUN!$"

JadeLisia_Text_AliLiLi:
	.string "ALI: Ali-li-li!$"

JadeLisia_Text_DiveIn:
	.string "LISIA: Well then, watch me as I\n"
	.string "dive right in again today!$"

JadeLisia_Text_Yeah:
	.string "Yeaaahhhh!$"

JadeLisia_Text_Dazzling:
	.string "LISIA: Dazzling, dizzying,\n"
	.string "doldrums defying!$"

JadeLisia_Text_Chant:
	.string "Dazzling! Dizzying!\n"
	.string "Dazzling! Dizzying!$"

JadeLisia_Text_ShowTitle:
	.string "LISIA: LISIA's… Miraculous…\n"
	.string "Contest Scouting!$"

JadeLisia_Text_Start:
	.string "START!$"

JadeLisia_Text_Boyfriend:
	.string "LISSI! Scout me to be your next\n"
	.string "boyfriend!$"

JadeLisia_Text_Aliii:
	.string "LISIA! ALIIII!$"

@ Jade's own line.
JadeLisia_Text_ReporterAsks:
	.string "REPORTER: LISIA, your fans tell me\n"
	.string "you've got a surprise for us today?$"

JadeLisia_Text_AllRighty:
	.string "LISIA: All righty!\p"
	.string "I'm going to bring another\n"
	.string "fantastic TRAINER into the wild\l"
	.string "world of contesting!$"

JadeLisia_Text_Eenie:
	.string "LISIA: Eenie…$"

JadeLisia_Text_Meenie:
	.string "LISIA: …meenie…$"

JadeLisia_Text_Miney:
	.string "LISIA: …miney…$"

JadeLisia_Text_YouThere:
	.string "LISIA: You there, watching me\n"
	.string "with that baffled expression on\l"
	.string "your face! Hi!\p"
	.string "Have you never joined in a\n"
	.string "contest?\p"
	.string "That's just what I want to hear!\n"
	.string "Then let's get this show on the\l"
	.string "road!\p"
	.string "This is the TRAINER I'm gonna\n"
	.string "scout today!$"

JadeLisia_Text_NameMale:
	.string "LISIA: And his name is…$"

JadeLisia_Text_NameFemale:
	.string "LISIA: And her name is…$"

JadeLisia_Text_BadgesMale:
	.string "LISIA: {PLAYER}!\p"
	.string "When I took a good look, I could\n"
	.string "easily see that {PLAYER}\l"
	.string "is a powerful TRAINER, with\l"
	.string "several BADGES of his own\l"
	.string "already!$"

JadeLisia_Text_BadgesFemale:
	.string "LISIA: {PLAYER}!\p"
	.string "When I took a good look, I could\n"
	.string "easily see that {PLAYER}\l"
	.string "is a powerful TRAINER, with\l"
	.string "several BADGES of her own\l"
	.string "already!$"

@ Jade's own line: what the TM is (Lisia's catchphrase starts with "Dazzling").
JadeLisia_Text_AboutTm:
	.string "LISIA: That's DAZZLING GLEAM!\n"
	.string "ALI and I just love that move!\p"
	.string "It makes POKéMON sparkle, in\n"
	.string "battles and on stage alike!$"

JadeLisia_Text_StoryBegins:
	.string "LISIA: {PLAYER}'s story begins\n"
	.string "today! Yep!\p"
	.string "And this chapter should be\n"
	.string "titled…\p"
	.string "“A Sudden Encounter! Miraculous\n"
	.string "Contest Scouting!”\p"
	.string "That's what I'd call it!\p"
	.string "Now, everybody out there\n"
	.string "watching…\p"
	.string "You'd better expect great things\n"
	.string "from {PLAYER}, because I do!\p"
	.string "That's it for today's LISIA's\n"
	.string "Miraculous Contest Scouting!\p"
	.string "See you all next time!$"

JadeLisia_Text_Altariii:
	.string "ALI: Al-tariiii!$"

JadeLisia_Text_SoCute:
	.string "LISSI, you're so cute!$"

JadeLisia_Text_TryContest:
	.string "LISIA: If you feel up for it, try\n"
	.string "your hand in a contest for me,\l"
	.string "OK? Tee-hee!$"

@ Jade's own line.
JadeLisia_Text_ReporterSignOff:
	.string "REPORTER: A brand-new TRAINER,\n"
	.string "scouted live at the POKéMON FAN\l"
	.string "CLUB! What a meet-up!\p"
	.string "That's all from SLATEPORT CITY.\n"
	.string "Back to you in the studio!$"

@ Jade's own line, to end the shoot.
JadeLisia_Text_Cut:
	.string "CAMERAMAN: …And cut!\n"
	.string "That's a wrap, everyone!$"

@ ORAS says this inside the Contest Hall, after the show.
JadeLisia_Text_Thanks:
	.string "LISIA: Oh! {PLAYER}! Thanks for\n"
	.string "playing along back there!\p"
	.string "I guess it was quite the shock,\n"
	.string "huh? But don't mind that!\p"
	.string "Contests are really fantastic,\n"
	.string "you know!\p"
	.string "I'm suuure you'll get hooked on\n"
	.string "them!$"

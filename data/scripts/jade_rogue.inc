@ Project Jade, goal 10 (G10-a, G10-d): the rogue Zorua side story, meetings 1 and 2 (jade/docs/ROADMAP.md goal 10,
@ jade/docs/design/ZORUA_ARC.md).
@ VAR_JADE_ROGUE_ZORUA holds the stage (include/constants/jade_rogue.h). While the TM case is stolen the bag
@ has no TM pocket (src/jade_rogue.c). The cutscene Pokémon are map objects hidden by temp flags, which each
@ map's OnTransition sets here before objects spawn; addobject shows them anyway, removeobject hides them.

@ ---------------------------------------------------------------------------------------------------------
@ Beat 1, Route 102: walking in from Oldale (coord events at x 46, rows 8-13, stage NONE), a "Mew" runs in
@ from the left edge of the screen, circles the player and runs back. The TM case is gone.

JadeRogue_EventScript_Route102Setup::
	setflag FLAG_TEMP_1D
	return

JadeRogue_EventScript_Route102::
	lockall
	goto_if_ne VAR_SCOTT_PETALBURG_ENCOUNTER, 0, JadeRogue_EventScript_SkipPart1
	hidefollower
	getplayerxy VAR_0x8004, VAR_0x8005
	@ Rows 8 and 13 have trees where the Mew circles: the player steps to row 9 or 12 first.
	call_if_eq VAR_0x8005, 8, JadeRogue_EventScript_Route102StepDown
	call_if_eq VAR_0x8005, 13, JadeRogue_EventScript_Route102StepUp
	getplayerxy VAR_0x8004, VAR_0x8005
	setobjectxyperm LOCALID_ROUTE102_ROGUE_MEW, 39, VAR_0x8005
	addobject LOCALID_ROUTE102_ROGUE_MEW
	applymovement LOCALID_ROUTE102_ROGUE_MEW, JadeRogue_Movement_Route102MewRunIn
	waitmovement 0
	playse SE_BALL_BOUNCE_1
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE102_ROGUE_MEW, JadeRogue_Movement_MewCircle
	applymovement LOCALID_PLAYER, JadeRogue_Movement_PlayerWatchCircle
	waitmovement LOCALID_ROUTE102_ROGUE_MEW
	waitmovement LOCALID_PLAYER
	applymovement LOCALID_ROUTE102_ROGUE_MEW, JadeRogue_Movement_Route102MewRunOut
	waitmovement 0
	removeobject LOCALID_ROUTE102_ROGUE_MEW
	msgbox JadeRogue_Text_TmCaseGone, MSGBOX_DEFAULT
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STOLEN
	releaseall
	end

@ A save from before the story, already past Scott in Petalburg: part 1 is skipped (the TM case is never taken).
JadeRogue_EventScript_SkipPart1::
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_RETURNED
	releaseall
	end

JadeRogue_EventScript_Route102StepDown::
	applymovement LOCALID_PLAYER, JadeRogue_Movement_WalkDown
	waitmovement 0
	return

JadeRogue_EventScript_Route102StepUp::
	applymovement LOCALID_PLAYER, JadeRogue_Movement_WalkUp
	waitmovement 0
	return

@ ---------------------------------------------------------------------------------------------------------
@ Beat 2, Petalburg City: after Scott's first talk (PetalburgCity_EventScript_Scott, stage STOLEN), the Mew
@ shows up at the city's west edge and runs off west before the player can move.

JadeRogue_EventScript_PetalburgSetup::
	setflag FLAG_TEMP_1D
	return

JadeRogue_EventScript_Petalburg::
	getplayerxy VAR_0x8004, VAR_0x8005
	@ Rows 10 and 11 have trees at the west edge: the Mew uses row 12 then.
	setvar VAR_0x8006, 12
	call_if_ge VAR_0x8005, 12, JadeRogue_EventScript_PetalburgPlayerRow
	setobjectxyperm LOCALID_PETALBURG_ROGUE_MEW, 0, VAR_0x8006
	addobject LOCALID_PETALBURG_ROGUE_MEW
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	applymovement LOCALID_PETALBURG_ROGUE_MEW, JadeRogue_Movement_PetalburgMewPeek
	waitmovement 0
	applymovement LOCALID_PETALBURG_ROGUE_MEW, JadeRogue_Movement_PetalburgMewRunOff
	waitmovement 0
	removeobject LOCALID_PETALBURG_ROGUE_MEW
	msgbox JadeRogue_Text_ThatMewAgain, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_PETALBURG
	return

JadeRogue_EventScript_PetalburgPlayerRow::
	copyvar VAR_0x8006, VAR_0x8005
	return

@ ---------------------------------------------------------------------------------------------------------
@ Petalburg Woods. Beat 3: entering by the west door (coord events at 16,37 and 17,37, stage PETALBURG), a Mew
@ standing at 20,34 runs off east. Beat 4: the Mew at 38,35 (stages STOLEN to WOODS) is a Zorua; a chase
@ battle, then it flees and leaves the TM case.

JadeRogue_EventScript_WoodsSetup::
	setflag FLAG_TEMP_1D
	setflag FLAG_TEMP_1E
	setflag FLAG_TEMP_1F
	call_if_eq VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_PETALBURG, JadeRogue_EventScript_WoodsShowRunner
	goto_if_lt VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STOLEN, JadeRogue_EventScript_Return
	goto_if_gt VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_WOODS, JadeRogue_EventScript_Return
	clearflag FLAG_TEMP_1E
	return

JadeRogue_EventScript_WoodsShowRunner::
	clearflag FLAG_TEMP_1D
	return

JadeRogue_EventScript_Return::
	return

JadeRogue_EventScript_WoodsRunAway::
	lockall
	hidefollower
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WOODS_ROGUE_MEW_RUN, JadeRogue_Movement_WoodsMewRun
	waitmovement 0
	removeobject LOCALID_WOODS_ROGUE_MEW_RUN
	msgbox JadeRogue_Text_ItRanDeeper, MSGBOX_DEFAULT
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_WOODS
	releaseall
	end

JadeRogue_EventScript_WoodsMew::
	lock
	faceplayer
	msgbox JadeRogue_Text_Ellipsis, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 2
	removeobject LOCALID_WOODS_ROGUE_MEW
	addobject LOCALID_WOODS_ROGUE_ZORUA
	applymovement LOCALID_WOODS_ROGUE_ZORUA, Common_Movement_FacePlayer
	waitmovement 0
	fadescreenspeed FADE_FROM_WHITE, 2
	waitse
	playmoncry SPECIES_ZORUA, CRY_MODE_ENCOUNTER
	msgbox JadeRogue_Text_ItWasZorua, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setflag FLAG_JADE_CHASE_BATTLE
	setflag FLAG_JADE_NO_CATCHING @ WE_FLAG_NO_CATCHING (G12: its own flag now)
	setflag FLAG_JADE_NO_RUNNING
	setwildbattle SPECIES_ZORUA, 8
	createmon 1, 0, SPECIES_ZORUA, 8, nature=NATURE_NAUGHTY, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_SCRATCH, move2=MOVE_LEER, move3=MOVE_PURSUIT, move4=MOVE_THIEF
	dowildbattle
	clearflag FLAG_JADE_CHASE_BATTLE
	clearflag FLAG_JADE_NO_CATCHING
	clearflag FLAG_JADE_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, JadeRogue_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_DREW, JadeRogue_EventScript_Release
	@ It fled at its HP floor (or, if something got past the floor, fainted): either way it is gone.
	removeobject LOCALID_WOODS_ROGUE_ZORUA
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_RETURNED
	msgbox JadeRogue_Text_ItDroppedSomething, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message JadeRogue_Text_GotTmCaseBack
	waitmessage
	waitfanfare
	msgbox JadeRogue_Text_WhereDidItGo, MSGBOX_DEFAULT
	release
	end

JadeRogue_EventScript_Release::
	release
	end

@ ---------------------------------------------------------------------------------------------------------
@ Movements. Route 102: the player is at x 46; the left screen edge is x 39.

JadeRogue_Movement_Route102MewRunIn:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ From the tile left of the player, once around it.
JadeRogue_Movement_MewCircle:
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_up
	step_end

JadeRogue_Movement_PlayerWatchCircle:
	delay_8
	face_up
	delay_16
	face_right
	delay_16
	face_down
	delay_16
	face_left
	step_end

JadeRogue_Movement_Route102MewRunOut:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

JadeRogue_Movement_WalkDown:
	walk_down
	step_end

JadeRogue_Movement_WalkUp:
	walk_up
	step_end

JadeRogue_Movement_PetalburgMewPeek:
	face_right
	delay_16
	jump_in_place_right
	delay_16
	step_end

JadeRogue_Movement_PetalburgMewRunOff:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

JadeRogue_Movement_WoodsMewRun:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ ---------------------------------------------------------------------------------------------------------
@ Texts.

JadeRogue_Text_TmCaseGone:
	.string "Whoa! That POKéMON bumped right\n"
	.string "into you and dashed off!\p"
	.string "{PLAYER} checked the BAG…\p"
	.string "The TM CASE is gone!\n"
	.string "That MEW must have taken it!$"

JadeRogue_Text_ThatMewAgain:
	.string "That was the MEW that took\n"
	.string "the TM CASE!\p"
	.string "It ran off west…\n"
	.string "Toward PETALBURG WOODS?$"

JadeRogue_Text_ItRanDeeper:
	.string "It's that MEW!\n"
	.string "It ran deeper into the woods!$"

JadeRogue_Text_Ellipsis:
	.string "…$"

JadeRogue_Text_ItWasZorua:
	.string "The MEW was a ZORUA in disguise!$"

JadeRogue_Text_ItDroppedSomething:
	.string "The ZORUA dropped something\n"
	.string "as it fled…$"

JadeRogue_Text_GotTmCaseBack:
	.string "{PLAYER} got the TM CASE back!$"

JadeRogue_Text_WhereDidItGo:
	.string "That ZORUA got away…\n"
	.string "Will it turn up again?$"

@ =========================================================================================================
@ Meeting 2 (G10-d, jade/docs/design/ZORUA_ARC.md §2): Granite Cave, the Kadabra's spoon. The user's picks
@ (2026-12-22): the spoon is an item ball at the entrance (the player can leave it), the Kadabra attacks in B1F's
@ one-tile corridor (x 3, y 16-18, the only way to the ladder up to Steven's side of 1F), and a player who beats
@ it keeps the spoon; a caught Kadabra holds it. B1F is dark before the Dewford badge, so Zorua giggles from the
@ Kadabra's tile, not from a ledge.

@ 1F and B1F OnTransition. The Zoruas and the Kadabra are hidden by FLAG_TEMP_11/12; the spoon ball by
@ FLAG_JADE_GRANITE_SPOON, set here until Zorua drops it (after that it means the ball is gone).
JadeRogue_EventScript_GraniteSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_ge VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SPOON, JadeRogue_EventScript_Return
	setflag FLAG_JADE_GRANITE_SPOON
	return

@ 1F, on entering after meeting 1 (ON_FRAME on stage RETURNED). The player stands on the entrance, 37,12;
@ Zorua waits at 37,9, three tiles up, leaves the spoon there and runs off west.
JadeRogue_EventScript_GraniteEntrance::
	lockall
	addobject LOCALID_GRANITE_ROGUE_ZORUA
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	applymovement LOCALID_GRANITE_ROGUE_ZORUA, JadeRogue_Movement_Giggle
	waitmovement 0
	waitmoncry
	msgbox JadeRogue_Text_ZoruaFromTheWoods, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GRANITE_ROGUE_ZORUA, Common_Movement_WalkUp
	waitmovement 0
	playse SE_BALL_BOUNCE_1
	clearflag FLAG_JADE_GRANITE_SPOON
	addobject LOCALID_GRANITE_ROGUE_SPOON
	applymovement LOCALID_GRANITE_ROGUE_ZORUA, Common_Movement_FaceDown
	waitmovement 0
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	applymovement LOCALID_GRANITE_ROGUE_ZORUA, JadeRogue_Movement_Giggle
	waitmovement 0
	waitmoncry
	applymovement LOCALID_GRANITE_ROGUE_ZORUA, JadeRogue_Movement_GraniteRunWest
	waitmovement 0
	removeobject LOCALID_GRANITE_ROGUE_ZORUA
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SPOON
	msgbox JadeRogue_Text_ItLeftSomething, MSGBOX_DEFAULT
	releaseall
	end

@ B1F, stepping into the corridor at 3,16 (from 1F's ladder) or 3,18 (from the ladder to Steven's side), stage
@ SPOON; also talking to the Kadabra if the player ran from it. It teleports in on 3,17, in front of the player.
@ A wild battle under the area's Nuzlocke rule (N-11). Ran: it stays, visible, until the player leaves B1F.
JadeRogue_EventScript_GraniteKadabra::
	lockall
	goto_if_unset FLAG_TEMP_11, JadeRogue_EventScript_GraniteKadabraBattle
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 2
	addobject LOCALID_GRANITE_ROGUE_KADABRA
	clearflag FLAG_TEMP_11
	call JadeRogue_EventScript_GraniteKadabraFacePlayer
	fadescreenspeed FADE_FROM_WHITE, 2
	waitse
	msgbox JadeRogue_Text_KadabraAppeared, MSGBOX_DEFAULT
	checkitem ITEM_TWISTED_SPOON
	call_if_eq VAR_RESULT, TRUE, JadeRogue_EventScript_GraniteKadabraSeesSpoon
	call_if_eq VAR_RESULT, FALSE, JadeRogue_EventScript_GraniteKadabraBlamesYou
JadeRogue_EventScript_GraniteKadabraBattle::
	playmoncry SPECIES_KADABRA, CRY_MODE_ENCOUNTER
	waitmoncry
	closemessage
	setvar VAR_0x8004, ITEM_TWISTED_SPOON
	special JadeRogue_SetCatchHeldItem
	setwildbattle SPECIES_KADABRA, 16
	@ No Teleport (a wild Teleport ends the battle); Disable two levels early.
	createmon 1, 0, SPECIES_KADABRA, 16, abilityNum=1, move1=MOVE_CONFUSION, move2=MOVE_KINESIS, move3=MOVE_DISABLE, move4=MOVE_NONE
	dowildbattle
	special JadeRogue_ClearCatchHeldItem
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, JadeRogue_EventScript_GraniteKadabraCaught
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, JadeRogue_EventScript_GraniteKadabraBeaten
	goto_if_eq VAR_RESULT, B_OUTCOME_MON_FLED, JadeRogue_EventScript_GraniteKadabraBeaten
	goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, JadeRogue_EventScript_GraniteKadabraBeaten
	@ Ran, lost or drew: it stays for another try.
	releaseall
	end

JadeRogue_EventScript_GraniteKadabraFacePlayer::
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_lt VAR_0x8005, 17, JadeRogue_EventScript_GraniteKadabraFaceUp
	call_if_gt VAR_0x8005, 17, JadeRogue_EventScript_GraniteKadabraFaceDown
	return

JadeRogue_EventScript_GraniteKadabraFaceUp::
	applymovement LOCALID_GRANITE_ROGUE_KADABRA, Common_Movement_FaceUp
	waitmovement 0
	return

JadeRogue_EventScript_GraniteKadabraFaceDown::
	applymovement LOCALID_GRANITE_ROGUE_KADABRA, Common_Movement_FaceDown
	waitmovement 0
	return

JadeRogue_EventScript_GraniteKadabraSeesSpoon::
	msgbox JadeRogue_Text_KadabraSeesSpoon, MSGBOX_DEFAULT
	return

JadeRogue_EventScript_GraniteKadabraBlamesYou::
	msgbox JadeRogue_Text_KadabraBlamesYou, MSGBOX_DEFAULT
	return

@ The catch gave it the spoon (JadeRogue_ApplyCatchHeldItem); the one in the bag, or the ball still lying at the
@ entrance, goes with it.
JadeRogue_EventScript_GraniteKadabraCaught::
	removeobject LOCALID_GRANITE_ROGUE_KADABRA
	checkitem ITEM_TWISTED_SPOON
	call_if_eq VAR_RESULT, TRUE, JadeRogue_EventScript_GraniteSpoonFromBag
	call_if_eq VAR_RESULT, FALSE, JadeRogue_EventScript_GraniteSpoonFromEntrance
	goto JadeRogue_EventScript_GraniteZoruaGiggles

JadeRogue_EventScript_GraniteSpoonFromBag::
	removeitem ITEM_TWISTED_SPOON
	msgbox JadeRogue_Text_KadabraTookSpoonFromBag, MSGBOX_DEFAULT
	return

JadeRogue_EventScript_GraniteSpoonFromEntrance::
	setflag FLAG_JADE_GRANITE_SPOON
	msgbox JadeRogue_Text_KadabraCalledSpoon, MSGBOX_DEFAULT
	return

JadeRogue_EventScript_GraniteKadabraBeaten::
	msgbox JadeRogue_Text_KadabraTeleportedAway, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 2
	removeobject LOCALID_GRANITE_ROGUE_KADABRA
	fadescreenspeed FADE_FROM_WHITE, 2
	waitse
JadeRogue_EventScript_GraniteZoruaGiggles::
	closemessage
	addobject LOCALID_GRANITE_ROGUE_ZORUA_B1F
	getplayerxy VAR_0x8004, VAR_0x8005
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	call_if_lt VAR_0x8005, 17, JadeRogue_EventScript_GraniteZoruaGiggleUp
	call_if_gt VAR_0x8005, 17, JadeRogue_EventScript_GraniteZoruaGiggleDown
	waitmoncry
	msgbox JadeRogue_Text_ZoruaGiggles, MSGBOX_DEFAULT
	closemessage
	@ It runs on down the corridor, away from the player, into the dark.
	call_if_lt VAR_0x8005, 17, JadeRogue_EventScript_GraniteZoruaRunDown
	call_if_gt VAR_0x8005, 17, JadeRogue_EventScript_GraniteZoruaRunUp
	removeobject LOCALID_GRANITE_ROGUE_ZORUA_B1F
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_KADABRA
	msgbox JadeRogue_Text_ItSetYouUp, MSGBOX_DEFAULT
	releaseall
	end

@ Facing the player: up when the player came from 1F's ladder (3,16), down when from the south (3,18).
JadeRogue_EventScript_GraniteZoruaGiggleUp::
	applymovement LOCALID_GRANITE_ROGUE_ZORUA_B1F, JadeRogue_Movement_GiggleUp
	waitmovement 0
	return

JadeRogue_EventScript_GraniteZoruaGiggleDown::
	applymovement LOCALID_GRANITE_ROGUE_ZORUA_B1F, JadeRogue_Movement_Giggle
	waitmovement 0
	return

JadeRogue_EventScript_GraniteZoruaRunDown::
	applymovement LOCALID_GRANITE_ROGUE_ZORUA_B1F, JadeRogue_Movement_GraniteRunDown
	waitmovement 0
	return

JadeRogue_EventScript_GraniteZoruaRunUp::
	applymovement LOCALID_GRANITE_ROGUE_ZORUA_B1F, JadeRogue_Movement_GraniteRunUp
	waitmovement 0
	return

@ jump_in_place_* also turns the Pokémon that way.
JadeRogue_Movement_Giggle:
	jump_in_place_down
	jump_in_place_down
	step_end

JadeRogue_Movement_GiggleUp:
	jump_in_place_up
	jump_in_place_up
	step_end

@ 1F: 37,8 -> 29,8 along row 8, past the left edge of the screen.
JadeRogue_Movement_GraniteRunWest:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

@ B1F: 3,17 -> 3,20 -> 5,20, towards the ladder to Steven's side.
JadeRogue_Movement_GraniteRunDown:
	face_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	step_end

@ B1F: 3,17 -> 3,14 -> 6,14, back towards 1F's ladder.
JadeRogue_Movement_GraniteRunUp:
	face_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

JadeRogue_Text_ZoruaFromTheWoods:
	.string "It's the ZORUA from PETALBURG\n"
	.string "WOODS!$"

JadeRogue_Text_ItLeftSomething:
	.string "ZORUA left something behind and\n"
	.string "ran off into the cave…$"

JadeRogue_Text_KadabraAppeared:
	.string "A KADABRA appeared in a flash!\p"
	.string "It's furious!$"

JadeRogue_Text_KadabraSeesSpoon:
	.string "It's glaring at the TWISTED SPOON\n"
	.string "in your BAG!$"

JadeRogue_Text_KadabraBlamesYou:
	.string "It thinks you're the one who took\n"
	.string "its spoon!$"

JadeRogue_Text_KadabraTookSpoonFromBag:
	.string "KADABRA took its TWISTED SPOON\n"
	.string "back out of your BAG!$"

JadeRogue_Text_KadabraCalledSpoon:
	.string "KADABRA called its TWISTED SPOON\n"
	.string "back to it with psychic power!$"

JadeRogue_Text_KadabraTeleportedAway:
	.string "The KADABRA came to and\n"
	.string "TELEPORTED away!$"

JadeRogue_Text_ZoruaGiggles:
	.string "ZORUA is giggling at you…$"

JadeRogue_Text_ItSetYouUp:
	.string "That ZORUA set you up!$"

@ ---------------------------------------------------------------------------------------------------------------
@ Meeting 3 (G10-e): Slateport's pier, east of Stern's Shipyard. Armed on any Slateport map load at stage KADABRA
@ once the Devon Parts are delivered (VAR_TEMP_8 = 1; the ON_FRAME entry comes after Scott's, so a player leaving
@ the museum sees Scott first). A sailor shouts for help and the screen fades to the pier (32,40), where a Team
@ Aqua grunt's (36,41) Tentacool (36,40) has Zorua (37,40, the pier's end) wrapped up; worn out, its illusion
@ flickers to a Wingull and back. The player fights the Tentacool as a wild battle without Bag, Poké Balls (the R
@ button's last-used ball needs the Bag) or running; with no catching it isn't the area's Nuzlocke encounter.
@ Won: the grunt calls it back and runs, Zorua slips free, looks at the player, looks out to sea and runs off,
@ and the sailor tells where it came from. Lost: the usual whiteout, and the scene plays again on the next visit.
@ Objects: the grunt, Tentacool and the scene's sailor (31,40, behind the player) are hidden by FLAG_TEMP_1C, Zorua by
@ FLAG_TEMP_1B, the Wingull by FLAG_TEMP_1A; they show only when the player loads in on the pier tile, and then the
@ pier's own sailor (37,41, in Zorua's way; FLAG_TEMP_19, otherwise always shown) is hidden until the next load.
JadeRogue_EventScript_SlateportSetup::
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	setflag FLAG_TEMP_1C
	goto_if_ne VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_KADABRA, JadeRogue_EventScript_Return
	goto_if_unset FLAG_DELIVERED_DEVON_GOODS, JadeRogue_EventScript_Return
	setvar VAR_TEMP_8, 1
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 32, JadeRogue_EventScript_Return
	goto_if_ne VAR_0x8005, 40, JadeRogue_EventScript_Return
	clearflag FLAG_TEMP_1B
	clearflag FLAG_TEMP_1C
	setflag FLAG_TEMP_19
	return

JadeRogue_EventScript_SlateportNet::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 32, JadeRogue_EventScript_SlateportSailorCalls
	goto_if_eq VAR_0x8005, 40, JadeRogue_EventScript_SlateportPier
JadeRogue_EventScript_SlateportSailorCalls::
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeRogue_Text_SailorCalls, MSGBOX_DEFAULT
	closemessage
	warpsilent MAP_SLATEPORT_CITY, 32, 40
	waitstate
	releaseall
	end

JadeRogue_EventScript_SlateportPier::
	turnobject LOCALID_PLAYER, DIR_EAST
	delay 30
	msgbox JadeRogue_Text_SailorThere, MSGBOX_DEFAULT
	closemessage
	call JadeRogue_EventScript_PierFlicker
	call JadeRogue_EventScript_PierFlicker
	call JadeRogue_EventScript_PierFlicker
	msgbox JadeRogue_Text_PierFlickering, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_SLATEPORT_ROGUE_GRUNT, DIR_WEST
	msgbox JadeRogue_Text_GruntOverseas, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, JadeRogue_Movement_PierWalkUp
	waitmovement 0
	msgbox JadeRogue_Text_GruntGetRid, MSGBOX_DEFAULT
	playmoncry SPECIES_TENTACOOL, CRY_MODE_ENCOUNTER
	waitmoncry
	closemessage
	setflag FLAG_JADE_NO_CATCHING
	setflag FLAG_JADE_NO_RUNNING
	setvar VAR_JADE_NO_BAG_USE, NO_BAG_IN_BATTLE
	setwildbattle SPECIES_TENTACOOL, 16
	createmon 1, 0, SPECIES_TENTACOOL, 16, move1=MOVE_WRAP, move2=MOVE_ACID, move3=MOVE_SUPERSONIC, move4=MOVE_POISON_STING
	dowildbattle
	clearflag FLAG_JADE_NO_CATCHING
	clearflag FLAG_JADE_NO_RUNNING
	setvar VAR_JADE_NO_BAG_USE, 0
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, JadeRogue_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_DREW, JadeRogue_EventScript_Release
	@ Won (or anything else that ended it: nothing can run, flee or be caught here).
	playse SE_BALL_OPEN
	removeobject LOCALID_SLATEPORT_ROGUE_TENTACOOL
	waitse
	msgbox JadeRogue_Text_GruntLost, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_ROGUE_GRUNT, JadeRogue_Movement_PierRunOff
	waitmovement 0
	removeobject LOCALID_SLATEPORT_ROGUE_GRUNT
	call JadeRogue_EventScript_PierFlicker
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	waitmoncry
	msgbox JadeRogue_Text_ZoruaSlippedFree, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox JadeRogue_Text_ZoruaStares, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_SLATEPORT_ROGUE_ZORUA, DIR_EAST
	delay 60
	msgbox JadeRogue_Text_ZoruaSea, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_SLATEPORT_ROGUE_ZORUA, DIR_WEST
	delay 20
	applymovement LOCALID_SLATEPORT_ROGUE_ZORUA, JadeRogue_Movement_PierRunOffZorua
	waitmovement 0
	removeobject LOCALID_SLATEPORT_ROGUE_ZORUA
	applymovement LOCALID_SLATEPORT_ROGUE_SAILOR, JadeRogue_Movement_PierSailorWalkUp
	waitmovement 0
	turnobject LOCALID_PLAYER, DIR_WEST
	msgbox JadeRogue_Text_SailorTale, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NET
	setvar VAR_TEMP_8, 0
	releaseall
	end

@ Its illusion slips: Zorua -> Wingull -> Zorua.
JadeRogue_EventScript_PierFlicker::
	removeobject LOCALID_SLATEPORT_ROGUE_ZORUA
	addobject LOCALID_SLATEPORT_ROGUE_WINGULL
	delay 8
	removeobject LOCALID_SLATEPORT_ROGUE_WINGULL
	addobject LOCALID_SLATEPORT_ROGUE_ZORUA
	delay 20
	return

@ 32,40 -> 35,40, next to the Tentacool.
JadeRogue_Movement_PierWalkUp:
	walk_right
	walk_right
	walk_right
	step_end

@ The grunt, 36,41 -> 26,41 along the pier's lower row, off the left of the screen.
JadeRogue_Movement_PierRunOff:
	face_left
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
	step_end

@ Zorua, 37,40 -> 37,41 -> 26,41.
JadeRogue_Movement_PierRunOffZorua:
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
	step_end

@ The sailor, 31,40 -> 34,40, next to the player.
JadeRogue_Movement_PierSailorWalkUp:
	walk_right
	walk_right
	walk_right
	step_end

JadeRogue_Text_SailorCalls:
	.string "SAILOR: Hey! You there, TRAINER!\p"
	.string "There's trouble down on the pier!\n"
	.string "TEAM AQUA's grabbed some POKéMON!\p"
	.string "Come quick!$"

JadeRogue_Text_SailorThere:
	.string "SAILOR: There! That TEAM AQUA\n"
	.string "goon's TENTACOOL has caught some\l"
	.string "POKéMON!$"

JadeRogue_Text_PierFlickering:
	.string "The POKéMON in the TENTACOOL's\n"
	.string "tentacles keeps flickering…\p"
	.string "A WINGULL…? No!\n"
	.string "It's that ZORUA!\p"
	.string "It's too worn out to keep up\n"
	.string "its illusion!$"

JadeRogue_Text_GruntOverseas:
	.string "AQUA GRUNT: Hah! A fox that turns\n"
	.string "into other POKéMON!\p"
	.string "Nobody around here's seen one like\n"
	.string "it. Must've come from overseas.\p"
	.string "The BOSS will pay plenty for this\n"
	.string "one!$"

JadeRogue_Text_GruntGetRid:
	.string "Huh? What do you want, kid?\p"
	.string "My TENTACOOL's got this fox in a\n"
	.string "tight WRAP, and it's not letting go!\p"
	.string "TENTACOOL! Get rid of this brat!$"

JadeRogue_Text_GruntLost:
	.string "AQUA GRUNT: My TENTACOOL!\p"
	.string "Fine! Keep the freaky fox!\n"
	.string "You'll be sorry you crossed\l"
	.string "TEAM AQUA!$"

JadeRogue_Text_ZoruaSlippedFree:
	.string "ZORUA slipped free!$"

JadeRogue_Text_ZoruaStares:
	.string "ZORUA is staring at you…$"

JadeRogue_Text_ZoruaSea:
	.string "…Now it's looking out to sea.$"

JadeRogue_Text_SailorTale:
	.string "SAILOR: Phew! Nice going, kid.\p"
	.string "I've seen that fox before.\p"
	.string "It came in on a cargo ship a few\n"
	.string "months back, with a traveler from\l"
	.string "some land far away.\p"
	.string "Jumped ship before we even docked.\n"
	.string "It's been hiding around the docks\l"
	.string "ever since. All alone, I reckon.$"

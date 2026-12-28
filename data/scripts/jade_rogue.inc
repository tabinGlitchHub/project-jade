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
	setobjectxyperm LOCALID_ROUTE102_ROGUE_MEW, 67, VAR_0x8005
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
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_WOODS_ROGUE_MEW
	addobject LOCALID_WOODS_ROGUE_ZORUA
	applymovement LOCALID_WOODS_ROGUE_ZORUA, Common_Movement_FacePlayer
	waitmovement 0
	fadescreenswapbuffers FADE_FROM_WHITE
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
	fadescreenswapbuffers FADE_TO_WHITE
	addobject LOCALID_GRANITE_ROGUE_KADABRA
	clearflag FLAG_TEMP_11
	call JadeRogue_EventScript_GraniteKadabraFacePlayer
	fadescreenswapbuffers FADE_FROM_WHITE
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
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_GRANITE_ROGUE_KADABRA
	fadescreenswapbuffers FADE_FROM_WHITE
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

@ ---------------------------------------------------------------------------------------------------------------
@ Meeting 4 (G10-f): Meteor Falls 1F. At the end of the vanilla Magma/Aqua scene (stage NET), the real Prof. Cozmo
@ walks up from the crater, says his lines and walks out east toward Fallarbor; he is home from then on
@ (FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO cleared; his wife's line follows). A second "Prof. Cozmo" now stands in the
@ north-east nook under a shaft of light (24,13), shown on every visit at stage NET once the scene has played. It is
@ optional. Talked to, it says "…Zoru." and gazes up the light; the screen whites out into a vision through Zorua's
@ eyes (user, 2026-12-22, after the first playtest: the cave's ceiling shows no sky): Sky Pillar's summit, open to
@ the sky, where a streak of light dives at Rayquaza twice and it is struck. Nothing is named (Deoxys stays a light,
@ the text only says something is fighting above the clouds). The screen whites back to Meteor Falls with the
@ illusion dropped: Zorua looks at the player (the follower shows "?"), steps aside leaving a Star Piece ball where
@ it stood and walks off east without a trick.
@ Stages: VISION while the vision plays (the warp there and back; Sky Pillar's ON_FRAME and Meteor Falls' ON_FRAME key
@ on it), then STAR. The player always comes back to 24,14 facing up, whichever side they talked from.
@ Meteor Falls objects: the fake Cozmo FLAG_TEMP_11, Zorua FLAG_TEMP_12, the ball FLAG_JADE_METEOR_STAR_PIECE (set
@ until Zorua leaves it, like the Granite spoon). Sky Pillar: the streak FLAG_TEMP_11, the player hidden, no follower
@ (FLAG_TEMP_HIDE_FOLLOWER), Rayquaza is its own sleeping object; no map name pop-ups on either warp.
JadeRogue_EventScript_MeteorSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_eq VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_VISION, JadeRogue_EventScript_MeteorSetupAfterVision
	goto_if_ge VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STAR, JadeRogue_EventScript_Return
	setflag FLAG_JADE_METEOR_STAR_PIECE
	goto_if_ne VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NET, JadeRogue_EventScript_Return
	goto_if_lt VAR_METEOR_FALLS_STATE, 1, JadeRogue_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeRogue_EventScript_MeteorSetupAfterVision::
	setflag FLAG_JADE_METEOR_STAR_PIECE
	clearflag FLAG_TEMP_12
	return

@ Called before the vanilla scene's releaseall. The player stands at 13,18 facing right; Cozmo is at 13,23.
JadeRogue_EventScript_MeteorCozmoLeaves::
	delay 20
	applymovement LOCALID_METEOR_FALLS_COZMO, JadeRogue_Movement_MeteorCozmoWalkUp
	waitmovement 0
	setflag FLAG_MET_PROF_COZMO
	msgbox MeteorFalls_1F_1R_Text_MeetProfCozmo, MSGBOX_DEFAULT
	msgbox JadeRogue_Text_CozmoGoesHome, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_COZMO, JadeRogue_Movement_MeteorCozmoExit
	waitmovement 0
	removeobject LOCALID_METEOR_FALLS_COZMO
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	clearflag FLAG_TEMP_11
	addobject LOCALID_METEOR_FALLS_ROGUE_COZMO
	return

JadeRogue_EventScript_MeteorFakeCozmo::
	lockall
	msgbox JadeRogue_Text_FakeCozmoZoru, MSGBOX_DEFAULT
	closemessage
	delay 30
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_VISION
	setflag FLAG_HIDE_MAP_NAME_POPUP
	playse SE_M_DETECT
	warpwhitefade MAP_SKY_PILLAR_TOP, 14, 4
	waitstate
	releaseall
	end

@ Sky Pillar Top, OnTransition: the streak stays hidden until the vision adds it; during the vision no follower.
JadeRogue_EventScript_SkyPillarSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12  @ meeting 7 (G10-i): Zorua and its two Rayquaza shapes show only when the scene adds them
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	goto_if_ne VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_VISION, JadeRogue_EventScript_Return
	setflag FLAG_TEMP_HIDE_FOLLOWER
	return

@ Sky Pillar Top, ON_WARP_INTO_MAP (first in its table, before vanilla's Rayquaza turn): the player isn't there.
JadeRogue_EventScript_SkyVisionHidePlayer::
	hideplayer
	addobject LOCALID_RAYQUAZA_SLEEPING
	turnobject LOCALID_RAYQUAZA_SLEEPING, DIR_EAST  @ its upright "normal" frame; south is curled asleep
	end

@ Sky Pillar Top, ON_FRAME. The camera rests on the invisible player at 14,4 (rows 0-9 on screen, sky in 0-2).
@ Rayquaza (14,7) rises to 14,3 in its fly-up pose and hovers. The streak glides in on a straight diagonal from
@ off-screen (21,13) to hover below it (14,6). Rayquaza turns to its front pose and fires a beam straight down,
@ a column of light orbs (BEAM_1-6, 14,4-14,9); the streak slips left to 11,6, strikes diagonally into
@ Rayquaza (14,3) and flies off. Rayquaza curls up and sinks: this is where it gets hurt.
@ Levitate runs a task per object: every one is stopped (destroy_extra_task) before that object moves on.
JadeRogue_EventScript_SkyVision::
	lockall
	delay 40
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeRogue_Movement_SkyRayquazaRise
	waitmovement 0
	waitmoncry
	delay 20
	addobject LOCALID_SKY_PILLAR_VISION_STREAK
	playse SE_M_DOUBLE_TEAM
	applymovement LOCALID_SKY_PILLAR_VISION_STREAK, JadeRogue_Movement_StreakGlideIn
	waitmovement 0
	delay 40
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeRogue_Movement_SkyRayquazaTakeAim
	waitmovement 0
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ROAR_1
	delay 12
	applymovement LOCALID_SKY_PILLAR_VISION_STREAK, JadeRogue_Movement_StreakDodge
	playse SE_M_HYPER_BEAM
	addobject LOCALID_SKY_PILLAR_VISION_BEAM_1
	delay 2
	addobject LOCALID_SKY_PILLAR_VISION_BEAM_2
	delay 2
	addobject LOCALID_SKY_PILLAR_VISION_BEAM_3
	delay 2
	addobject LOCALID_SKY_PILLAR_VISION_BEAM_4
	delay 2
	addobject LOCALID_SKY_PILLAR_VISION_BEAM_5
	delay 2
	addobject LOCALID_SKY_PILLAR_VISION_BEAM_6
	waitmovement LOCALID_SKY_PILLAR_VISION_STREAK
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 0  @ horizontal pan
	setvar VAR_0x8006, 6  @ num shakes
	setvar VAR_0x8007, 2  @ shake delay
	special ShakeCamera
	waitstate
	delay 16
	removeobject LOCALID_SKY_PILLAR_VISION_BEAM_1
	delay 2
	removeobject LOCALID_SKY_PILLAR_VISION_BEAM_2
	delay 2
	removeobject LOCALID_SKY_PILLAR_VISION_BEAM_3
	delay 2
	removeobject LOCALID_SKY_PILLAR_VISION_BEAM_4
	delay 2
	removeobject LOCALID_SKY_PILLAR_VISION_BEAM_5
	delay 2
	removeobject LOCALID_SKY_PILLAR_VISION_BEAM_6
	waitse
	waitmoncry
	delay 20
	playse SE_FALL
	applymovement LOCALID_SKY_PILLAR_VISION_STREAK, JadeRogue_Movement_StreakStrike
	waitmovement 0
	call JadeRogue_EventScript_SkyVisionImpact
	applymovement LOCALID_SKY_PILLAR_VISION_STREAK, JadeRogue_Movement_StreakFlyOff
	waitmovement 0
	removeobject LOCALID_SKY_PILLAR_VISION_STREAK
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_WEAK
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeRogue_Movement_SkyRayquazaHurt
	waitmovement 0
	waitmoncry
	delay 40
	msgbox JadeRogue_Text_SomethingIsFighting, MSGBOX_DEFAULT
	closemessage
	warpwhitefade MAP_METEOR_FALLS_1F_1R, 24, 14
	waitstate
	releaseall
	end

JadeRogue_EventScript_SkyVisionImpact::
	playse SE_M_EXPLOSION
	fadescreenswapbuffers FADE_TO_WHITE
	fadescreenswapbuffers FADE_FROM_WHITE
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	waitse
	return

@ Meteor Falls, ON_WARP_INTO_MAP on stage VISION: back on 24,14, facing Zorua (24,13).
JadeRogue_EventScript_MeteorBackFromVision::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

@ Meteor Falls, ON_FRAME on stage VISION.
JadeRogue_EventScript_MeteorAfterVision::
	lockall
	delay 40
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	waitmoncry
	msgbox JadeRogue_Text_CozmoWasZorua, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_METEOR_FALLS_ROGUE_ZORUA, JadeRogue_Movement_FacePlayer
	waitmovement 0
	delay 30
	msgbox JadeRogue_Text_ZoruaLooksAtYou, MSGBOX_DEFAULT
	closemessage
	special JadeRogue_IsFollowerShown
	call_if_eq VAR_RESULT, TRUE, JadeRogue_EventScript_FollowerWonders
	applymovement LOCALID_METEOR_FALLS_ROGUE_ZORUA, JadeRogue_Movement_MeteorStepRight
	waitmovement 0
	clearflag FLAG_JADE_METEOR_STAR_PIECE
	addobject LOCALID_METEOR_FALLS_ROGUE_STAR_PIECE
	playse SE_BALL_BOUNCE_1
	waitse
	delay 20
	applymovement LOCALID_METEOR_FALLS_ROGUE_ZORUA, JadeRogue_Movement_MeteorLeaveFromRight
	waitmovement 0
	removeobject LOCALID_METEOR_FALLS_ROGUE_ZORUA
	msgbox JadeRogue_Text_NoTrick, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STAR
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	releaseall
	end

JadeRogue_EventScript_FollowerWonders::
	applymovement OBJ_EVENT_ID_FOLLOWER, Common_Movement_QuestionMark
	waitmovement 0
	return

@ Cozmo, 13,23 -> 13,20 -> 14,20 -> up the steps to 14,18, beside the player (13,18).
JadeRogue_Movement_MeteorCozmoWalkUp:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	face_left
	step_end

@ 14,18 -> 26,18 along the ledge and over the bridge, to Route 114's exit (27,18).
JadeRogue_Movement_MeteorCozmoExit:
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
	walk_right
	walk_right
	step_end

JadeRogue_Movement_FacePlayer:
	face_player
	step_end

@ Zorua, 24,13 -> 25,13, looking back at the player below.
JadeRogue_Movement_MeteorStepRight:
	walk_right
	face_left
	step_end

@ 25,13 -> 27,13 -> 27,17, down the steps toward the exit.
JadeRogue_Movement_MeteorLeaveFromRight:
	delay_16
	delay_16
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ Rayquaza, 14,7 -> 14,3 in its fly-up frame (walking north), then hovers.
JadeRogue_Movement_SkyRayquazaRise:
	walk_up
	walk_up
	walk_up
	walk_up
	levitate
	step_end

@ Stops hovering level, then its front "normal" frame (facing east) to fire.
JadeRogue_Movement_SkyRayquazaTakeAim:
	destroy_extra_task
	walk_in_place_fast_right
	step_end

@ Curled up (its walking-south frame), sinking 14,3 -> 14,5.
JadeRogue_Movement_SkyRayquazaHurt:
	walk_slow_down
	walk_slow_down
	step_end

@ The streak, 21,13 (off-screen, lower right) -> 14,6, below Rayquaza, then hovers.
JadeRogue_Movement_StreakGlideIn:
	walk_diag_northwest
	walk_diag_northwest
	walk_diag_northwest
	walk_diag_northwest
	walk_diag_northwest
	walk_diag_northwest
	walk_diag_northwest
	levitate
	step_end

@ Out of the beam's path, 14,6 -> 11,6.
JadeRogue_Movement_StreakDodge:
	destroy_extra_task
	walk_faster_left
	walk_faster_left
	walk_faster_left
	step_end

@ 11,6 -> 14,3, into Rayquaza.
JadeRogue_Movement_StreakStrike:
	walk_fast_diag_northeast
	walk_fast_diag_northeast
	walk_fast_diag_northeast
	step_end

@ 14,3 -> 19,-2, out of the top of the screen.
JadeRogue_Movement_StreakFlyOff:
	walk_fast_diag_northeast
	walk_fast_diag_northeast
	walk_fast_diag_northeast
	walk_fast_diag_northeast
	walk_fast_diag_northeast
	step_end

JadeRogue_Text_CozmoGoesHome:
	.string "PROF. COZMO: …I'm no match for\n"
	.string "people like that.\p"
	.string "I'd better go home to FALLARBOR.\n"
	.string "My wife will be worried…$"

JadeRogue_Text_FakeCozmoZoru:
	.string "PROF. COZMO?: …\p"
	.string "…Zoru.\p"
	.string "PROF. COZMO? is gazing up into\n"
	.string "the light…$"

JadeRogue_Text_SomethingIsFighting:
	.string "Far above the clouds…\n"
	.string "something is fighting.$"

JadeRogue_Text_CozmoWasZorua:
	.string "…PROF. COZMO was ZORUA all along!\n"
	.string "It's still staring up at the sky.$"

JadeRogue_Text_ZoruaLooksAtYou:
	.string "ZORUA is looking at you…$"

JadeRogue_Text_NoTrick:
	.string "ZORUA left without playing a single\n"
	.string "trick…$"

@ ---------------------------------------------------------------------------------------------------------------
@ Meeting 5 (G10-g): the Weather Institute's 2F while Team Aqua holds it (VAR_WEATHER_INSTITUTE_STATE 0). Armed on
@ any 2F load at stage NET or STAR (meeting 4 is optional), it runs when the player steps off the stairs onto 17,2.
@ A "Shelly" (Zorua) comes up the stairs behind the player, shoves them aside (18,2) and orders the two grunts by the
@ stairs (15,6 and 19,6) to Mt. Pyre; they run down the stairs and are gone for good, unbattled. The fake slips
@ beside the bookshelf (15,2). The real Shelly storms out of the back room (4,6 -> 12,6), can't find her grunts, and
@ goes back; her battle is vanilla's. The fake flickers into Zorua, which winks (the followers' music note) and
@ dashes down the stairs.
@ Objects: the fake Shelly (17,1) FLAG_TEMP_11, Zorua (15,2) FLAG_TEMP_12, the two stair grunts FLAG_TEMP_13 (was
@ FLAG_HIDE_ROUTE_119_TEAM_AQUA, which vanilla still sets when Aqua leave; this setup copies it onto FLAG_TEMP_13).
JadeRogue_EventScript_WeatherSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	call_if_set FLAG_HIDE_ROUTE_119_TEAM_AQUA, JadeRogue_EventScript_WeatherHideStairGrunts
	call_if_ge VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SHELLY, JadeRogue_EventScript_WeatherHideStairGrunts
	goto_if_set FLAG_HIDE_ROUTE_119_TEAM_AQUA, JadeRogue_EventScript_Return
	goto_if_ne VAR_WEATHER_INSTITUTE_STATE, 0, JadeRogue_EventScript_Return
	goto_if_eq VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_NET, JadeRogue_EventScript_WeatherArm
	goto_if_eq VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STAR, JadeRogue_EventScript_WeatherArm
	return

JadeRogue_EventScript_WeatherArm::
	setvar VAR_TEMP_8, 1
	return

JadeRogue_EventScript_WeatherHideStairGrunts::
	setflag FLAG_TEMP_13
	return

JadeRogue_EventScript_WeatherFakeShelly::
	lockall
	playse SE_EXIT
	addobject LOCALID_WEATHER_INSTITUTE_2F_ROGUE_SHELLY
	delay 16
	turnobject LOCALID_PLAYER, DIR_NORTH
	msgbox JadeRogue_Text_FakeShellyMoveIt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, JadeRogue_Movement_WeatherShoved
	waitmovement 0
	applymovement LOCALID_WEATHER_INSTITUTE_2F_ROGUE_SHELLY, JadeRogue_Movement_WeatherFakeWalkIn
	waitmovement 0
	turnobject LOCALID_PLAYER, DIR_SOUTH
	msgbox JadeRogue_Text_FakeShellyOrders, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_1, Common_Movement_ExclamationMark
	applymovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_4, Common_Movement_ExclamationMark
	waitmovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_1
	waitmovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_4
	msgbox JadeRogue_Text_GruntsAyeAye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_1, JadeRogue_Movement_WeatherGrunt1Leaves
	applymovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_4, JadeRogue_Movement_WeatherGrunt4Leaves
	waitmovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_1
	playse SE_EXIT
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_1
	waitmovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_4
	playse SE_EXIT
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_4
	applymovement LOCALID_WEATHER_INSTITUTE_2F_ROGUE_SHELLY, JadeRogue_Movement_WeatherFakeHides
	waitmovement 0
	delay 30
	addobject LOCALID_WEATHER_INSTITUTE_2F_SHELLY  @ 4,6 is out of view, so she isn't spawned yet
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, JadeRogue_Movement_WeatherShellyStormsOut
	waitmovement 0
	turnobject LOCALID_PLAYER, DIR_WEST
	msgbox JadeRogue_Text_RealShellyWho, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, JadeRogue_Movement_WeatherShellyLooksAround
	waitmovement 0
	msgbox JadeRogue_Text_RealShellyUseless, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, JadeRogue_Movement_WeatherShellyGoesBack
	waitmovement 0
	delay 30
	addobject LOCALID_WEATHER_INSTITUTE_2F_ROGUE_ZORUA
	hideobjectat LOCALID_WEATHER_INSTITUTE_2F_ROGUE_ZORUA, MAP_ROUTE119_WEATHER_INSTITUTE_2F
	call JadeRogue_EventScript_WeatherFlicker
	call JadeRogue_EventScript_WeatherFlicker
	call JadeRogue_EventScript_WeatherFlicker
	removeobject LOCALID_WEATHER_INSTITUTE_2F_ROGUE_SHELLY
	showobjectat LOCALID_WEATHER_INSTITUTE_2F_ROGUE_ZORUA, MAP_ROUTE119_WEATHER_INSTITUTE_2F
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	setvar VAR_0x8004, LOCALID_WEATHER_INSTITUTE_2F_ROGUE_ZORUA
	setvar VAR_0x8005, JADE_EMOTE_MUSIC
	special JadeRogue_ObjectEmote
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	special JadeRogue_IsFollowerShown
	call_if_eq VAR_RESULT, TRUE, JadeRogue_EventScript_FollowerExclaims
	applymovement LOCALID_WEATHER_INSTITUTE_2F_ROGUE_ZORUA, JadeRogue_Movement_WeatherZoruaDashes
	waitmovement 0
	removeobject LOCALID_WEATHER_INSTITUTE_2F_ROGUE_ZORUA
	msgbox JadeRogue_Text_ShellyWasZorua, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SHELLY
	setvar VAR_TEMP_8, 0
	releaseall
	end

@ Its illusion slips: Shelly -> Zorua -> Shelly. hideobjectat/showobjectat keep both where they stand (re-adding the
@ fake would put it back on its template tile, the stairs).
JadeRogue_EventScript_WeatherFlicker::
	hideobjectat LOCALID_WEATHER_INSTITUTE_2F_ROGUE_SHELLY, MAP_ROUTE119_WEATHER_INSTITUTE_2F
	showobjectat LOCALID_WEATHER_INSTITUTE_2F_ROGUE_ZORUA, MAP_ROUTE119_WEATHER_INSTITUTE_2F
	delay 8
	hideobjectat LOCALID_WEATHER_INSTITUTE_2F_ROGUE_ZORUA, MAP_ROUTE119_WEATHER_INSTITUTE_2F
	showobjectat LOCALID_WEATHER_INSTITUTE_2F_ROGUE_SHELLY, MAP_ROUTE119_WEATHER_INSTITUTE_2F
	delay 20
	return

JadeRogue_EventScript_FollowerExclaims::
	applymovement OBJ_EVENT_ID_FOLLOWER, Common_Movement_ExclamationMark
	waitmovement 0
	return

@ The player, 17,2 -> 18,2, still facing the stairs.
JadeRogue_Movement_WeatherShoved:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

@ The fake Shelly, 17,1 -> 17,4, facing the room.
JadeRogue_Movement_WeatherFakeWalkIn:
	walk_down
	walk_down
	walk_down
	face_down
	step_end

@ The grunt at 15,6 -> 16,6 -> 16,3 -> 17,3 -> 17,1 (the stairs).
JadeRogue_Movement_WeatherGrunt1Leaves:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

@ The grunt at 19,6 -> 19,3 -> 17,3 -> 17,1, a little behind the first.
JadeRogue_Movement_WeatherGrunt4Leaves:
	delay_16
	delay_8
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	step_end

@ The fake, 17,4 -> 15,2, beside the bookshelf.
JadeRogue_Movement_WeatherFakeHides:
	walk_diag_northwest
	walk_diag_northwest
	face_right
	step_end

@ The real Shelly, 4,6 -> 12,6.
JadeRogue_Movement_WeatherShellyStormsOut:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

JadeRogue_Movement_WeatherShellyLooksAround:
	face_up
	delay_16
	delay_8
	face_down
	delay_16
	delay_8
	face_right
	delay_16
	step_end

@ 12,6 -> 4,6, back at her post facing the room.
JadeRogue_Movement_WeatherShellyGoesBack:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_right
	step_end

@ Zorua, 15,2 -> 17,2 -> 17,1 (the stairs), right past the player (18,2).
JadeRogue_Movement_WeatherZoruaDashes:
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

JadeRogue_Text_FakeShellyMoveIt:
	.string "SHELLY: Out of my way, kid!$"

JadeRogue_Text_FakeShellyOrders:
	.string "SHELLY: Listen up, you two!\n"
	.string "Change of plan!\p"
	.string "Everyone to MT. PYRE! Now!\n"
	.string "Move it, move it!$"

JadeRogue_Text_GruntsAyeAye:
	.string "GRUNTS: Aye aye, SHELLY!$"

JadeRogue_Text_RealShellyWho:
	.string "SHELLY: Hey! What's all the racket\n"
	.string "out here?!\p"
	.string "Where did my GRUNTS go?!\n"
	.string "Who sent my team away?!$"

JadeRogue_Text_RealShellyUseless:
	.string "SHELLY: Hmph! Useless, the lot\n"
	.string "of them!\p"
	.string "I'll deal with them later!$"

JadeRogue_Text_ShellyWasZorua:
	.string "It was ZORUA!\p"
	.string "It got two of the GRUNTS out of\n"
	.string "the way…\p"
	.string "…for you?$"

@ ---------------------------------------------------------------------------------------------------------------
@ Meeting 6 (G10-h, QUEST_DRAFTS §4): the Magma Hideout 4F, Tabitha's fair fight. Armed on any 4F load at stage
@ SHELLY while Tabitha is unbeaten and the hideout is still Magma's; it runs when the player steps onto row 9 of
@ the corridor up to him (23-25,9: the only way past). Tabitha wants a fair double battle, his team's size a side;
@ a grunt beside him (Zorua) offers to stand with the player and drops its illusion. The player picks one fewer than
@ Tabitha's team and Zorua leads (JadeRogue_SetupFairFight, JadeRogue_AddPartnerZorua; the player's own party comes
@ back when the battle ends, won or lost). After the win Zorua runs back down the corridor, right past a second
@ grunt: "???" (Zinnia), who takes off her uniform, wonders what Zorua saw in the player, and leaves.
@ A loss whites out as usual and the scene plays again next time (nothing is set before the win).
@ Objects: the disguised Zorua (21,4) FLAG_TEMP_11, the disguised traveller (26,10) FLAG_TEMP_12, Zorua (23,9)
@ FLAG_TEMP_13, Zinnia (24,10) FLAG_TEMP_14.
JadeRogue_EventScript_MagmaSetup::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	goto_if_ne VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_SHELLY, JadeRogue_EventScript_Return
	goto_if_set FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS, JadeRogue_EventScript_Return
	goto_if_defeated TRAINER_TABITHA_MAGMA_HIDEOUT, JadeRogue_EventScript_Return
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	setvar VAR_TEMP_8, 1
	return

JadeRogue_EventScript_MagmaFakeGrunt::
	lock
	faceplayer
	msgbox JadeRogue_Text_MagmaFakeGrunt, MSGBOX_DEFAULT
	release
	end

JadeRogue_EventScript_MagmaTraveller::
	lock
	faceplayer
	msgbox JadeRogue_Text_MagmaTraveller, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

JadeRogue_EventScript_MagmaFairFight::
	lockall
	setvar VAR_TEMP_8, 0
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 23, JadeRogue_EventScript_MagmaPlayerFromLeft
	call_if_eq VAR_0x8004, 25, JadeRogue_EventScript_MagmaPlayerFromRight
	turnobject LOCALID_PLAYER, DIR_NORTH
	playse SE_PIN
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, JadeRogue_Movement_MagmaTabithaApproach
	waitmovement 0
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	special JadeRogue_SetupFairFight
	msgbox JadeRogue_Text_TabithaFairFight, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_GRUNT, JadeRogue_Movement_MagmaGruntSteps
	waitmovement 0
	msgbox JadeRogue_Text_MagmaGruntStandWithKid, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_MAGMA_HIDEOUT_4F_TABITHA, Common_Movement_QuestionMark
	waitmovement 0
	msgbox JadeRogue_Text_TabithaNotOneOfMine, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_GRUNT, JadeRogue_Movement_MagmaSpin
	waitmovement 0
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_GRUNT
	addobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZORUA
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	setvar VAR_0x8004, LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZORUA
	setvar VAR_0x8005, JADE_EMOTE_MUSIC
	special JadeRogue_ObjectEmote
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeRogue_Text_ZoruaAlongside, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_TRAVELLER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	goto JadeRogue_EventScript_MagmaChooseParty

JadeRogue_EventScript_MagmaPlayerFromLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	return

JadeRogue_EventScript_MagmaPlayerFromRight::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	return

@ As at the Space Center (Steven's multi battle): a cancelled choice is asked again; there's no backing out here.
@ ChoosePartyForBattle takes 1 to VAR_0x8005 (Tabitha's team minus one, from JadeRogue_SetupFairFight).
JadeRogue_EventScript_MagmaChooseParty::
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	special JadeRogue_SetupFairFight
	special ChoosePartyForBattle
	goto_if_ne VAR_RESULT, 0, JadeRogue_EventScript_MagmaPartyChosen
	special LoadPlayerParty
	msgbox JadeRogue_Text_ZoruaWaits, MSGBOX_DEFAULT
	closemessage
	goto JadeRogue_EventScript_MagmaChooseParty

JadeRogue_EventScript_MagmaPartyChosen::
	special ReducePlayerPartyToSelectedMons
	special JadeRogue_SetupFairFight
	special JadeRogue_AddPartnerZorua
	msgbox JadeRogue_Text_TabithaFairIsFair, MSGBOX_DEFAULT
	closemessage
	@ A coord event starts this battle, not a talk: trainerbattle's reveal moves VAR_LAST_TALKED (KNOWLEDGE §4).
	setvar VAR_LAST_TALKED, LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	trainerbattle_no_intro TRAINER_TABITHA_MAGMA_HIDEOUT, JadeRogue_Text_TabithaFoxDefeat
	@ Won (a loss whites out). The party is the player's own again (JadeRogue_EndPartnerBattle).
	turnobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZORUA, DIR_EAST
	setvar VAR_0x8004, LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZORUA
	setvar VAR_0x8005, JADE_EMOTE_LOVE
	special JadeRogue_ObjectEmote
	waitfieldeffect FLDEFF_EMOTE
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZORUA, JadeRogue_Movement_MagmaZoruaRuns
	applymovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_TRAVELLER, JadeRogue_Movement_MagmaTravellerWatches
	applymovement LOCALID_PLAYER, JadeRogue_Movement_MagmaPlayerWatches
	waitmovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZORUA
	removeobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZORUA
	waitmovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_TRAVELLER
	waitmovement LOCALID_PLAYER
	delay 40
	turnobject LOCALID_PLAYER, DIR_EAST
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_TRAVELLER, JadeRogue_Movement_MagmaTravellerWalksUp
	waitmovement 0
	turnobject LOCALID_PLAYER, DIR_SOUTH
	delay 20
	playse SE_M_TELEPORT
	fadescreenswapbuffers FADE_TO_WHITE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_TRAVELLER
	addobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZINNIA
	fadescreenswapbuffers FADE_FROM_WHITE
	waitse
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox JadeRogue_Text_ZinniaThereYouGo, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZINNIA, DIR_NORTH
	delay 16
	msgbox JadeRogue_Text_ZinniaWhatDidItSee, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_0x8004, LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZINNIA
	setvar VAR_0x8005, JADE_EMOTE_PENSIVE
	special JadeRogue_ObjectEmote
	waitfieldeffect FLDEFF_EMOTE
	delay 30
	msgbox JadeRogue_Text_ZinniaEyesOnTheSky, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZINNIA, JadeRogue_Movement_MagmaZinniaLeaves
	applymovement LOCALID_PLAYER, JadeRogue_Movement_MagmaPlayerWatchesZinnia
	waitmovement LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZINNIA
	removeobject LOCALID_MAGMA_HIDEOUT_4F_ROGUE_ZINNIA
	waitmovement LOCALID_PLAYER
	delay 30
	turnobject LOCALID_PLAYER, DIR_NORTH
	msgbox MagmaHideout_4F_Text_TabithaPostBattle, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_FAIR
	releaseall
	end

@ Tabitha, 22,4 -> 22,7 -> 24,7, facing the player (24,9) across a tile.
JadeRogue_Movement_MagmaTabithaApproach:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	face_down
	step_end

@ The disguised Zorua, 21,4 -> 21,7 -> 22,7 -> 22,8 -> 23,8 -> 23,9, beside the player, facing Tabitha.
JadeRogue_Movement_MagmaGruntSteps:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_down
	walk_right
	walk_down
	face_up
	step_end

JadeRogue_Movement_MagmaSpin:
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
	delay_4
	step_end

@ Zorua, 23,9 -> 23,8 -> 25,8 -> 25,12 -> 28,12, back down the corridor, right past the traveller (26,10).
JadeRogue_Movement_MagmaZoruaRuns:
	walk_faster_up
	walk_faster_right
	walk_faster_right
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

@ The traveller turns after it as it goes by.
JadeRogue_Movement_MagmaTravellerWatches:
	delay_8
	delay_8
	delay_8
	delay_4
	face_down
	step_end

JadeRogue_Movement_MagmaPlayerWatches:
	delay_8
	face_right
	delay_8
	delay_8
	face_down
	step_end

@ The traveller, 26,10 -> 24,10, below the player.
JadeRogue_Movement_MagmaTravellerWalksUp:
	walk_left
	walk_left
	face_up
	step_end

@ Zinnia, 24,10 -> 25,10 -> 25,12 -> 28,12, out the way the player came.
JadeRogue_Movement_MagmaZinniaLeaves:
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

JadeRogue_Movement_MagmaPlayerWatchesZinnia:
	delay_16
	face_right
	step_end

JadeRogue_Text_MagmaFakeGrunt:
	.string "GRUNT: …Zoru-- er.\n"
	.string "Move along.$"

JadeRogue_Text_MagmaTraveller:
	.string "GRUNT: …Don't mind me.\n"
	.string "Just guarding.$"

JadeRogue_Text_TabithaFairFight:
	.string "TABITHA: Hehehe!\n"
	.string "You made it this far!\p"
	.string "MAXIE is waking GROUDON\n"
	.string "as we speak.\p"
	.string "You want past me? Fine. But nobody\n"
	.string "calls TEAM MAGMA cheats.\p"
	.string "A fair fight. A double battle.\n"
	.string "I'll use {STR_VAR_1}, and so will you.$"

JadeRogue_Text_MagmaGruntStandWithKid:
	.string "GRUNT: Make it fair, then.\n"
	.string "I'll stand with the kid.$"

JadeRogue_Text_TabithaNotOneOfMine:
	.string "TABITHA: Hah? Who are you?\n"
	.string "You're not one of mine!$"

JadeRogue_Text_ZoruaAlongside:
	.string "ZORUA wants to battle\n"
	.string "alongside you!\p"
	.string "Choose {STR_VAR_2} more POKéMON to\n"
	.string "battle with ZORUA.$"

JadeRogue_Text_ZoruaWaits:
	.string "ZORUA is waiting for you\n"
	.string "to choose!$"

JadeRogue_Text_TabithaFairIsFair:
	.string "TABITHA: A ZORUA? …Heh.\n"
	.string "Fair is fair. Let's go!$"

JadeRogue_Text_TabithaFoxDefeat:
	.string "Taken down again…\n"
	.string "and by a FOX. Hehe…$"

JadeRogue_Text_ZinniaThereYouGo:
	.string "???: …Hah. There you go again.\p"
	.string "Months I've chased that little\n"
	.string "fox, and it just slips away.\p"
	.string "It hides from me… but it fights\n"
	.string "for a kid it barely knows?$"

JadeRogue_Text_ZinniaWhatDidItSee:
	.string "???: Hm. What did it see in you,\n"
	.string "I wonder?$"

JadeRogue_Text_ZinniaEyesOnTheSky:
	.string "???: Keep your eyes on the\n"
	.string "sky, kid.\p"
	.string "It knows something's coming.\n"
	.string "So do I.$"

@ ---------------------------------------------------------------------------------------------------------------
@ Meeting 7 (G10-i): Sky Pillar's summit, at stage FAIR, from vanilla's trigger (14,9; SkyPillar_Top's AwakenRayquaza
@ goes here first). The real Rayquaza (14,7), hurt by the invader in meeting 4's vision, stirs but can't wake. Zorua
@ comes up the stairs behind the player (12,14 -> 18,9) and takes Rayquaza's shape. The real one wakes enough to roar
@ and lend it its power: the fake swaps to OBJ_EVENT_GFX_JADE_RAYQUAZA_WILL (a green glow outline, its own palette),
@ which pulses green (JadeRogue_PulseObjectGreen): its WILL grows (a hint of the Condensed Will, G10-c). It flies off to
@ Sootopolis, where vanilla's scene plays as written; the real Rayquaza stays and sinks back into its slumber. Vanilla's
@ state is set as its own awakening would (Sootopolis 5, Sky Pillar 1). From stage STANDIN the real Rayquaza sleeps
@ on the summit and can't be battled (JadeRogue_EventScript_SkyPillarKeepAsleep): not until the Theta-Deoxys story.
@ Objects: Zorua (12,14) FLAG_TEMP_12, the plain fake (18,9) FLAG_TEMP_13, the powered-up fake (18,9) FLAG_TEMP_14.
JadeRogue_EventScript_SkyStandIn::
	lockall
	fadeoutbgm 1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanUp
	waitmovement 0
	special RemoveCameraObject
	delay 30
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeRogue_Movement_SkyRayquazaStirs
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_WEAK
	waitmovement 0
	waitmoncry
	msgbox JadeRogue_Text_RayquazaCantWake, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanDown
	waitmovement 0
	special RemoveCameraObject
	delay 30
	addobject LOCALID_SKY_PILLAR_ROGUE_ZORUA
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SKY_PILLAR_ROGUE_ZORUA, JadeRogue_Movement_SkyZoruaComesUp
	applymovement LOCALID_PLAYER, JadeRogue_Movement_SkyPlayerWatchesZorua
	waitmovement LOCALID_SKY_PILLAR_ROGUE_ZORUA
	waitmovement LOCALID_PLAYER
	delay 20
	setvar VAR_0x8004, LOCALID_SKY_PILLAR_ROGUE_ZORUA
	setvar VAR_0x8005, JADE_EMOTE_PENSIVE
	special JadeRogue_ObjectEmote
	waitfieldeffect FLDEFF_EMOTE
	delay 20
	turnobject LOCALID_SKY_PILLAR_ROGUE_ZORUA, DIR_WEST
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	waitmoncry
	@ It takes Rayquaza's shape: the illusion flickers, then holds.
	addobject LOCALID_SKY_PILLAR_FAKE_RAYQUAZA
	hideobjectat LOCALID_SKY_PILLAR_FAKE_RAYQUAZA, MAP_SKY_PILLAR_TOP
	playse SE_M_TELEPORT
	call JadeRogue_EventScript_SkyFlicker
	call JadeRogue_EventScript_SkyFlicker
	call JadeRogue_EventScript_SkyFlicker
	removeobject LOCALID_SKY_PILLAR_ROGUE_ZORUA
	showobjectat LOCALID_SKY_PILLAR_FAKE_RAYQUAZA, MAP_SKY_PILLAR_TOP
	waitse
	msgbox JadeRogue_Text_ZoruaTookRayquazasShape, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ The real one wakes enough to roar, and lends the fake its power.
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeRogue_Movement_SkyRayquazaWakes
	waitmovement 0
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	removeobject LOCALID_SKY_PILLAR_FAKE_RAYQUAZA
	addobject LOCALID_SKY_PILLAR_WILL_RAYQUAZA
	playse SE_M_DRAGON_RAGE
	setvar VAR_0x8004, LOCALID_SKY_PILLAR_WILL_RAYQUAZA
	special JadeRogue_PulseObjectGreen
	waitse
	msgbox JadeRogue_Text_ZoruasWillGrew, MSGBOX_DEFAULT
	closemessage
	delay 20
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_NORMAL
	applymovement LOCALID_SKY_PILLAR_WILL_RAYQUAZA, JadeRogue_Movement_SkyWillFliesOff
	waitmovement 0
	waitmoncry
	removeobject LOCALID_SKY_PILLAR_WILL_RAYQUAZA
	msgbox JadeRogue_Text_ZoruaFlewToSootopolis, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ The real Rayquaza stayed grounded through it all; now it sinks back into its slumber.
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_RAYQUAZA_SLEEPING, JadeRogue_Movement_SkyRayquazaSleeps
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_WEAK
	waitmovement 0
	waitmoncry
	msgbox JadeRogue_Text_RayquazaSleepsAgain, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadeinbgm 1  @ before the warp: it waits for the music to stop, which a temporary fadeoutbgm never does (a hang)
	setvar VAR_SOOTOPOLIS_CITY_STATE, 5
	setvar VAR_SKY_PILLAR_STATE, 1
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STANDIN
	@ The player follows to Sootopolis (the user: the fake flies off, then vanilla's scene happens). Vanilla left the
	@ trip to the player; here the scene goes on in Sootopolis at once, from the Pokémon Center's door (Fly's landing
	@ tile, where vanilla's scene pans from), as SootopolisCity_OnFrame's VAR_SKY_PILLAR_STATE 1 entry.
	msgbox JadeRogue_Text_FollowToSootopolis, MSGBOX_DEFAULT
	closemessage
	warp MAP_SOOTOPOLIS_CITY, 43, 32
	waitstate
	releaseall
	end

@ Zorua -> Rayquaza -> Zorua, where it stands (hideobjectat/showobjectat, as in meeting 5).
JadeRogue_EventScript_SkyFlicker::
	hideobjectat LOCALID_SKY_PILLAR_ROGUE_ZORUA, MAP_SKY_PILLAR_TOP
	showobjectat LOCALID_SKY_PILLAR_FAKE_RAYQUAZA, MAP_SKY_PILLAR_TOP
	delay 8
	hideobjectat LOCALID_SKY_PILLAR_FAKE_RAYQUAZA, MAP_SKY_PILLAR_TOP
	showobjectat LOCALID_SKY_PILLAR_ROGUE_ZORUA, MAP_SKY_PILLAR_TOP
	delay 16
	return

@ Sky Pillar Top, ON_LOAD: from stage STANDIN the player can walk up to the sleeping Rayquaza, which vanilla never
@ allowed. Its 64x64 picture draws the coiled body over the two rows above its tile (13-15, 5-6), so those tiles are
@ made solid (the map's sign events there say it sleeps, as its own talk script does).
JadeRogue_EventScript_SkyPillarOnLoad::
	goto_if_lt VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STANDIN, JadeRogue_EventScript_SlumbersEnd
	goto_if_set FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA, JadeRogue_EventScript_SlumbersEnd
	special JadeRogue_BlockSleepingRayquaza
	end

@ Sky Pillar Top, ON_TRANSITION after vanilla's: from stage STANDIN the real Rayquaza sleeps on the summit (14,7)
@ instead of waiting to be battled (vanilla's RAYQUAZA_STILL, 14,6, after Sootopolis).
JadeRogue_EventScript_SkyPillarKeepAsleep::
	goto_if_lt VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STANDIN, JadeRogue_EventScript_Return
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	return

@ The sleeping Rayquaza's talk script (vanilla had none: before its awakening, talking to it does nothing).
JadeRogue_EventScript_RayquazaSlumbers::
	goto_if_eq VAR_JADE_THETA, JADE_THETA_PROVEN, JadeTheta_EventScript_SummitRayquaza @ G10-k: awake for the Theta chapter
	goto_if_lt VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_STANDIN, JadeRogue_EventScript_SlumbersEnd
	goto_if_set FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA, JadeRogue_EventScript_SlumbersEnd @ G10-k: it isn't there (gone after the Theta chapter)
	lock
	msgbox JadeRogue_Text_RayquazaSlumbers, MSGBOX_DEFAULT
	release
JadeRogue_EventScript_SlumbersEnd::
	end

@ It opens its mouth weakly and sinks back (frames: west is coiled with mouth open, south coiled asleep).
JadeRogue_Movement_SkyRayquazaStirs:
	delay_16
	walk_in_place_slow_left
	delay_16
	delay_16
	walk_in_place_slow_down
	step_end

@ Upright and awake (east is its "normal" frame), staying on the ground.
JadeRogue_Movement_SkyRayquazaWakes:
	walk_in_place_left
	delay_16
	walk_in_place_right
	delay_8
	step_end

JadeRogue_Movement_SkyRayquazaSleeps:
	walk_in_place_slow_left
	delay_16
	delay_16
	walk_in_place_slow_down
	delay_16
	step_end

@ Zorua, 12,14 -> 12,12 -> 18,12 -> 18,9, beside the real Rayquaza, facing it.
JadeRogue_Movement_SkyZoruaComesUp:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	face_left
	step_end

@ The player (14,9) follows it with their eyes.
JadeRogue_Movement_SkyPlayerWatchesZorua:
	delay_16
	delay_16
	delay_16
	face_right
	step_end

@ As vanilla's RayquazaFlyOff: upright, then up and away.
JadeRogue_Movement_SkyWillFliesOff:
	delay_16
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

JadeRogue_Text_RayquazaCantWake:
	.string "RAYQUAZA stirred… but it couldn't\n"
	.string "wake up.\p"
	.string "Its scales are scorched and cracked.\n"
	.string "It's breathing weakly…$"

JadeRogue_Text_ZoruaTookRayquazasShape:
	.string "ZORUA took on RAYQUAZA's shape!$"

JadeRogue_Text_ZoruasWillGrew:
	.string "RAYQUAZA's roar washed over ZORUA…\p"
	.string "Its power flowed into the illusion.\n"
	.string "ZORUA's WILL grew stronger!$"

JadeRogue_Text_ZoruaFlewToSootopolis:
	.string "ZORUA flew off toward SOOTOPOLIS\n"
	.string "in RAYQUAZA's shape…$"

JadeRogue_Text_FollowToSootopolis:
	.string "Better follow ZORUA to SOOTOPOLIS!$"

JadeRogue_Text_RayquazaSleepsAgain:
	.string "RAYQUAZA closed its eyes and sank\n"
	.string "back into a deep slumber…$"

JadeRogue_Text_RayquazaSlumbers:
	.string "RAYQUAZA is in a deep slumber.\p"
	.string "Its scales are scarred from a fierce\n"
	.string "battle…$"

@ ---------------------------------------------------------------------------------------------------------
@ Meeting 8 (G10-j, jade/docs/design/ZORUA_ARC.md §8): Sootopolis, as soon as vanilla's Rayquaza scene ends. That scene
@ (from meeting 7's warp, always the Pokémon Center's version) sets VAR_SKY_PILLAR_STATE 3 and warps the player, white
@ fade, to the Pokémon Center's door, 43,32. The stage is still STANDIN, so SootopolisCity_OnFrame's entry after
@ vanilla's starts this at once. Wallace, Steven, Maxie and Archie wait by the gym (x 29-34): off the screen. Zorua
@ (FLAG_TEMP_11) lands on the player's east side, 44,32. The user's picks (2026-12-24): Lv40, Naughty, IVs 31, male,
@ Dark Pulse, Dragon Pulse (what is left of Rayquaza's power-up), Taunt, Mimic, the Condensed Will; it wants to join and hops
@ into one of the player's balls (a Moon Ball in its data, nothing taken from the bag; JadeRogue_GiveZorua), then the
@ ball wobbles and clicks, the same with a full party (it goes to the PC). Not a Nuzlocke catch: Sootopolis's stays open.
JadeRogue_EventScript_SootopolisSetup::
	setflag FLAG_TEMP_11
	goto_if_ne VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_WAITING, JadeRogue_EventScript_Return
	clearflag FLAG_TEMP_11
	return

JadeRogue_EventScript_SootopolisJoin::
	lockall
	delay 30
	@ A rush of wind from above: Zorua drops out of the sky, still holding a little of Rayquaza's glow.
	playse SE_M_GUST
	addobject LOCALID_SOOTOPOLIS_ROGUE_ZORUA
	hideobjectat LOCALID_SOOTOPOLIS_ROGUE_ZORUA, MAP_SOOTOPOLIS_CITY
	applymovement LOCALID_SOOTOPOLIS_ROGUE_ZORUA, JadeRogue_Movement_SootoZoruaDropsIn
	waitmovement 0
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	setvar VAR_0x8004, LOCALID_SOOTOPOLIS_ROGUE_ZORUA
	special JadeRogue_PulseObjectGreen
	msgbox JadeRogue_Text_ZoruaDroppedIn, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_SOOTOPOLIS_ROGUE_ZORUA
	setvar VAR_0x8005, JADE_EMOTE_PENSIVE
	special JadeRogue_ObjectEmote
	waitfieldeffect FLDEFF_EMOTE
	delay 20
	@ The last of the glow drains out of it and hardens into a stone: the Condensed Will.
	playse SE_SHINY
	setvar VAR_0x8004, LOCALID_SOOTOPOLIS_ROGUE_ZORUA
	special JadeRogue_PulseObjectGreen
	waitse
	setvar VAR_0x8006, ITEM_CONDENSED_WILL
	showitemdescription
	msgbox JadeRogue_Text_GlowHardened, MSGBOX_DEFAULT
	hideitemdescription
	closemessage
	delay 20
	@ The sky, one last time; then a long look at the player.
	turnobject LOCALID_SOOTOPOLIS_ROGUE_ZORUA, DIR_NORTH
	delay 60
	turnobject LOCALID_SOOTOPOLIS_ROGUE_ZORUA, DIR_WEST
	delay 30
	setvar VAR_0x8004, LOCALID_SOOTOPOLIS_ROGUE_ZORUA
	setvar VAR_0x8005, JADE_EMOTE_LOVE
	special JadeRogue_ObjectEmote
	waitfieldeffect FLDEFF_EMOTE
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	waitmoncry
	goto JadeRogue_EventScript_SootoZoruaGoesIn
	end

@ Only after the party and every box were full: it waits by the door until the player has room.
JadeRogue_EventScript_SootopolisZoruaWaits::
	lockall
	applymovement LOCALID_SOOTOPOLIS_ROGUE_ZORUA, Common_Movement_FacePlayer
	waitmovement 0
	playmoncry SPECIES_ZORUA, CRY_MODE_NORMAL
	waitmoncry
	goto JadeRogue_EventScript_SootoZoruaGoesIn
	end

JadeRogue_EventScript_SootoZoruaGoesIn::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ZORUA
	special JadeRogue_GiveZorua
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, JadeRogue_EventScript_SootoNoRoom
	copyvar VAR_TEMP_0, VAR_RESULT
	msgbox JadeRogue_Text_ZoruaWantsToJoin, MSGBOX_DEFAULT
	closemessage
	@ The catch moment, the same with a full party (it goes to the PC after it): Zorua hops,
	@ flashes white into a ball, the ball wobbles three times and clicks shut.
	applymovement LOCALID_SOOTOPOLIS_ROGUE_ZORUA, JadeRogue_Movement_SootoZoruaHopsIn
	delay 16
	playse SE_BALL_OPEN
	waitmovement 0
	removeobject LOCALID_SOOTOPOLIS_ROGUE_ZORUA
	waitse
	delay 30
	playse SE_BALL
	waitse
	delay 24
	playse SE_BALL
	waitse
	delay 24
	playse SE_BALL
	waitse
	delay 30
	playse SE_RG_BALL_CLICK
	waitse
	delay 30
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_JOINED
	bufferspeciesname STR_VAR_2, SPECIES_ZORUA
	playfanfare MUS_OBTAIN_ITEM
	message JadeRogue_Text_ZoruaJoined
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_ZORUA
	goto_if_eq VAR_TEMP_0, MON_GIVEN_TO_PC, JadeRogue_EventScript_SootoZoruaToPC
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeRogue_EventScript_SootoJoinEnd
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto JadeRogue_EventScript_SootoJoinEnd
	end

JadeRogue_EventScript_SootoZoruaToPC::
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeRogue_EventScript_SootoZoruaTransferred
	call Common_EventScript_NameReceivedBoxMon
JadeRogue_EventScript_SootoZoruaTransferred::
	call Common_EventScript_TransferredToPC
	goto JadeRogue_EventScript_SootoJoinEnd
	end

JadeRogue_EventScript_SootoJoinEnd::
	releaseall
	end

JadeRogue_EventScript_SootoNoRoom::
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	msgbox JadeRogue_Text_ZoruaWillWait, MSGBOX_DEFAULT
	setvar VAR_JADE_ROGUE_ZORUA, JADE_ROGUE_WAITING
	releaseall
	end

@ Up out of sight while hidden, shown, then down onto its tile (fly_down starts a screen's height above it).
JadeRogue_Movement_SootoZoruaDropsIn:
	fly_up
	set_visible
	fly_down
	jump_in_place_left
	step_end

@ A hop, then the follower's white flash and shrink into a ball (it ends invisible; the script removes it).
JadeRogue_Movement_SootoZoruaHopsIn:
	jump_in_place_left
	enter_pokeball
	step_end

JadeRogue_Text_ZoruaDroppedIn:
	.string "ZORUA dropped out of the sky!\p"
	.string "It's swaying on its feet, still\n"
	.string "glowing a faint green…$"

JadeRogue_Text_GlowHardened:
	.string "The last of RAYQUAZA's glow drained\n"
	.string "out of ZORUA…\p"
	.string "and hardened into a small black\n"
	.string "stone at its feet!$"

JadeRogue_Text_ZoruaWantsToJoin:
	.string "ZORUA picked up the stone in its\n"
	.string "mouth…\p"
	.string "It wants to join you on your\n"
	.string "adventure!\p"
	.string "It hopped into one of your\n"
	.string "POKé BALLS!$"

JadeRogue_Text_ZoruaJoined:
	.string "{STR_VAR_2} joined {PLAYER}'s team!$"

JadeRogue_Text_ZoruaWillWait:
	.string "ZORUA sat down by the door.\n"
	.string "It's waiting for you to make room.$"

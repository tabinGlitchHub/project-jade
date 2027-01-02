@ Project Jade (G3-p): the Secret Power bushes (src/jade_bush.c) and the Kecleon rooms.
@ A bush is a sign facing north on its middle, solid tile. Secret Power opens it for good (FLAG_JADE_BUSH_x; the routes'
@ MAP_SCRIPT_ON_LOAD keep it open with special JadeBush_OpenOnLoad), and the player walks in. Six lead into a grove, seven
@ into an empty room where a Kecleon ambushes the player (data/maps/Route1xxBushRoom/scripts.inc).

JadeBush_EventScript_G2::
	goto_if_set FLAG_JADE_BUSH_G2, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_G2
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE117_THICKET_HOLLOW, 0
	waitstate
	end

JadeBush_EventScript_K1::
	goto_if_set FLAG_JADE_BUSH_K1, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_K1
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE117_BUSH_ROOM, 0
	waitstate
	end

JadeBush_EventScript_K2::
	goto_if_set FLAG_JADE_BUSH_K2, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_K2
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE114_BUSH_ROOM, 0
	waitstate
	end

JadeBush_EventScript_G3::
	goto_if_set FLAG_JADE_BUSH_G3, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_G3
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE119_SUN_GLADE, 0
	waitstate
	end

JadeBush_EventScript_K3::
	goto_if_set FLAG_JADE_BUSH_K3, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_K3
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE119_BUSH_ROOM, 0
	waitstate
	end

JadeBush_EventScript_K4::
	goto_if_set FLAG_JADE_BUSH_K4, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_K4
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE120_BUSH_ROOM, 0
	waitstate
	end

JadeBush_EventScript_G4::
	goto_if_set FLAG_JADE_BUSH_G4, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_G4
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE123_OLD_ORCHARD, 0
	waitstate
	end

JadeBush_EventScript_K5::
	goto_if_set FLAG_JADE_BUSH_K5, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_K5
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE123_BUSH_ROOM, 0
	waitstate
	end

JadeBush_EventScript_K6::
	goto_if_set FLAG_JADE_BUSH_K6, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_K6
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE110_BUSH_ROOM, 0
	waitstate
	end

JadeBush_EventScript_G5::
	goto_if_set FLAG_JADE_BUSH_G5, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_G5
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE115_PADDOCK_DEN, 0
	waitstate
	end

JadeBush_EventScript_G6::
	goto_if_set FLAG_JADE_BUSH_G6, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_G6
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE118_HONEY_CLEARING, 0
	waitstate
	end

JadeBush_EventScript_K7::
	goto_if_set FLAG_JADE_BUSH_K7, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_K7
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE121_BUSH_ROOM, 0
	waitstate
	end

JadeBush_EventScript_G7::
	goto_if_set FLAG_JADE_BUSH_G7, JadeBush_EventScript_Open
	call JadeBush_EventScript_TryOpen
	setflag FLAG_JADE_BUSH_G7
	call JadeBush_EventScript_WalkIn
	warp MAP_ROUTE121_WET_HOLLOW, 0
	waitstate
	end

@ Already open: the player walks in through the warp; facing it and pressing A does nothing.
JadeBush_EventScript_Open::
	end

@ The vanilla shrub's texts and animation (SecretBase_EventScript_Shrub). Returns only when the bush opened; a "no" or
@ no Pokémon for Secret Power ends the script here.
JadeBush_EventScript_TryOpen::
	lockall
	checkfieldmove FIELD_MOVE_SECRET_POWER
	setfieldeffectargument 0, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_SECRET_POWER
	goto_if_eq VAR_RESULT, PARTY_SIZE, JadeBush_EventScript_NoSecretPower
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox SecretBase_Text_ClumpUseSecretPower, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, JadeBush_EventScript_Leave
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	dofieldeffect FLDEFF_USE_SECRET_POWER_SHRUB
	waitstate
	msgbox SecretBase_Text_DiscoveredSmallEntrance, MSGBOX_DEFAULT
	closemessage
	return

JadeBush_EventScript_NoSecretPower::
	msgbox SecretBase_Text_ClumpOfGrass, MSGBOX_DEFAULT
JadeBush_EventScript_Leave::
	closemessage
	releaseall
	end

JadeBush_EventScript_WalkIn::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	playse SE_EXIT
	return

@ A room's trigger, two steps in: VAR_0x8004 is the Kecleon (0-6, K1-K7). Returns the battle's outcome in VAR_RESULT.
@ The Kecleon fades in where it stood unseen; its level is the next gym's level cap, it holds the item it throws with
@ Fling (src/jade_bush.c), it thinks like a trainer's Pokémon, and there's no running. No aura (user, 2027-01-02: only
@ rogues, Riki's Ditto and Theta-Deoxys have one).
JadeBush_EventScript_KecleonAmbush::
	lockall
	setvar VAR_TEMP_1, 1
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement 1, Movement_KecleonAppears
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playmoncry SPECIES_KECLEON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	special JadeKecleon_SetupBattle
	setflag FLAG_JADE_NO_RUNNING
	setflag FLAG_JADE_SMART_WILD
	dowildbattle
	clearflag FLAG_JADE_NO_RUNNING
	clearflag FLAG_JADE_SMART_WILD
	specialvar VAR_RESULT, GetBattleOutcome
	return

@ After the Kecleon was beaten or caught: the ball (object 2, its flag cleared by the room's script) shows where it stood.
JadeBush_EventScript_KecleonLeftItem::
	removeobject 1
	addobject 2
	msgbox JadeBush_Text_KecleonLeftItem, MSGBOX_DEFAULT
	releaseall
	end

JadeBush_EventScript_SetNoAmbush::
	setvar VAR_TEMP_1, 1
	return

JadeBush_Text_KecleonLeftItem:
	.string "Something lies where the KECLEON\n"
	.string "stood.$"

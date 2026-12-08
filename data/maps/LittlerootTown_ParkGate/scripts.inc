@ Project Jade, goal 5b: the gatehouse between Littleroot Town and the park (jade/docs/design/NUZLOCKE.md §5).
@ It shares the Seaside Cycling Road gate's layout. The right door leads to Littleroot, the left one to the
@ park. The sign outside in Littleroot is here too.

LittlerootTown_ParkGate_MapScripts::
	.byte 0

LittlerootTown_ParkGate_EventScript_Attendant::
	lock
	faceplayer
	goto_if_set FLAG_JADE_PARK_PICKED, LittlerootTown_ParkGate_EventScript_Picked
	specialvar VAR_RESULT, JadePark_IsOpen
	goto_if_eq VAR_RESULT, TRUE, LittlerootTown_ParkGate_EventScript_Open
	msgbox LittlerootTown_ParkGate_Text_Quiet, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ParkGate_EventScript_Open:
	msgbox LittlerootTown_ParkGate_Text_Open, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ParkGate_EventScript_Picked:
	msgbox LittlerootTown_ParkGate_Text_Picked, MSGBOX_DEFAULT
	release
	end

LittlerootTown_EventScript_ParkGateSign::
	msgbox LittlerootTown_Text_ParkGateSign, MSGBOX_SIGN
	end

LittlerootTown_ParkGate_Text_Open:
	.string "Welcome to LITTLEROOT PARK!\p"
	.string "The POKéMON you caught on your\n"
	.string "last journey live in the park.\p"
	.string "You may take one of them with you.\n"
	.string "Look for them in the tall grass!$"

LittlerootTown_ParkGate_Text_Picked:
	.string "You already took a POKéMON from\n"
	.string "the park on this journey.\p"
	.string "The others are resting now.$"

LittlerootTown_ParkGate_Text_Quiet:
	.string "Welcome to LITTLEROOT PARK!\p"
	.string "It's quiet in the park right now.$"

LittlerootTown_Text_ParkGateSign:
	.string "LITTLEROOT PARK$"

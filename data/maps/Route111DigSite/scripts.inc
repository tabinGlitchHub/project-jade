@ Project Jade (G3-n, H3, user 2027-01-01): the buried dig site beside the Mirage Tower, in the Desert Ruins' tiles. Made in
@ the map editor (jade.py mapedit); its items are placed ones (placements.json). Three rooms: two Sandslash guard the first
@ room's inner door, a Strength boulder the second's, and the third holds the fossil the player didn't take at the Mirage
@ Tower (jade/docs/design/QUEST_PLAN_2.md §1).

Route111DigSite_MapScripts::
	.byte 0

@ The guards: a double battle with both, at Lv29 (the cap before Norman is 31). Beaten or caught, both are gone for good.
Route111DigSite_EventScript_Guards::
	lock
	faceplayer
	playmoncry SPECIES_SANDSLASH, CRY_MODE_ENCOUNTER
	msgbox Route111DigSite_Text_Guards, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_SANDSLASH, 29, ITEM_NONE, SPECIES_SANDSLASH, 29
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Route111DigSite_EventScript_GuardsGone
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Route111DigSite_EventScript_GuardsGone
	release
	end

Route111DigSite_EventScript_GuardsGone::
	setflag FLAG_JADE_DIG_SITE_GUARDS
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_DIG_SITE_SANDSLASH_1
	removeobject LOCALID_DIG_SITE_SANDSLASH_2
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ The other fossil: the Claw Fossil if the player took the Root Fossil at the Mirage Tower, and the other way round.
Route111DigSite_EventScript_Fossil::
	lock
	goto_if_set FLAG_CHOSE_ROOT_FOSSIL, Route111DigSite_EventScript_GiveClaw
	goto_if_set FLAG_CHOSE_CLAW_FOSSIL, Route111DigSite_EventScript_GiveRoot
	msgbox Route111DigSite_Text_FossilStuck, MSGBOX_DEFAULT
	release
	end

Route111DigSite_EventScript_GiveClaw::
	msgbox Route111DigSite_Text_FossilLoose, MSGBOX_DEFAULT
	giveitem ITEM_CLAW_FOSSIL
	goto Route111DigSite_EventScript_FossilTaken

Route111DigSite_EventScript_GiveRoot::
	msgbox Route111DigSite_Text_FossilLoose, MSGBOX_DEFAULT
	giveitem ITEM_ROOT_FOSSIL
Route111DigSite_EventScript_FossilTaken::
	goto_if_eq VAR_RESULT, FALSE, Route111DigSite_EventScript_FossilEnd
	setflag FLAG_JADE_DIG_SITE_FOSSIL
	removeobject LOCALID_DIG_SITE_FOSSIL
Route111DigSite_EventScript_FossilEnd::
	release
	end

Route111DigSite_Text_Guards:
	.string "Two SANDSLASH stand guard in front\n"
	.string "of the doorway!$"

Route111DigSite_Text_FossilStuck:
	.string "A FOSSIL is set deep in the rock.\p"
	.string "It looks like the ones said to lie\n"
	.string "in the MIRAGE TOWER. It won't come\l"
	.string "loose…\p"
	.string "Maybe it would help to find one of\n"
	.string "those first.$"

Route111DigSite_Text_FossilLoose:
	.string "A FOSSIL is set in the rock…\p"
	.string "It's the kind {PLAYER} left behind\n"
	.string "in the MIRAGE TOWER! With a little\l"
	.string "work, it comes loose.$"

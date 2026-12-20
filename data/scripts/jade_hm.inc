@ Project Jade (goal 15): the HMs are gone. A party Pokémon that can learn Cut, Rock Smash, Strength, Surf, Fly, Dive,
@ Waterfall or Flash uses the move by itself after the matching badge (src/jade_hm.c).
@
@ Flash has no TM, so nothing would make it "teachable" and the species that can learn it would be unknown.
@ tools/learnset_helpers/make_tutors.py treats every move set with `setvar VAR_0x8005` in a script that has
@ `special ChooseMonForMoveTutor` as a tutor move, and the build then lists MOVE_FLASH in teachable_learnsets.h for
@ every species that can learn it. This script is never run.
JadeHm_EventScript_FlashCompat::
	setvar VAR_0x8005, MOVE_FLASH
	setvar VAR_0x8005, MOVE_SECRET_POWER @ also without a TM: secret bases need it
	special ChooseMonForMoveTutor
	end

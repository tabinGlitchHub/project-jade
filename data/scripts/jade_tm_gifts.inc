@ Project Jade (goal 15, G17-d): TMs that thematic NPCs give, on top of their usual reward. Written by
@ `py jade/tools/jade.py tmgifts apply` from jade/input/tutor.json (the page's Gifts tab). Do not edit by hand.
@ Each gift has its own FLAG_JADE_GIFT_TM_* flag; jade_gift (jade_gifts.inc) returns at once when it is set and
@ after a 'bag is full' message when the TM doesn't fit, so the NPC's own script always carries on.

	jade_gift JadeTmGift_briney, FLAG_JADE_GIFT_TM_BRINE, ITEM_TM_BRINE, JadeTmGift_Text_briney

JadeTmGift_Text_briney:
	.string "MR. BRINEY: Ahoy, {PLAYER}!\nA sailor learns a thing or two about\lthe salt in the sea.\pHere, take this TM!$"

	jade_gift JadeTmGift_glass, FLAG_JADE_GIFT_TM_SCORCHING_SANDS, ITEM_TM_SCORCHING_SANDS, JadeTmGift_Text_glass

JadeTmGift_Text_glass:
	.string "Glass starts out as scorching hot\nsand, you know.\pHere, take this TM. It does the same.$"

	jade_gift JadeTmGift_tunneler, FLAG_JADE_GIFT_TM_BULLDOZE, ITEM_TM_BULLDOZE, JadeTmGift_Text_tunneler

JadeTmGift_Text_tunneler:
	.string "We tunnelers move earth for a living.\pTake this TM. It shakes the ground\nthe same way.$"

	jade_gift JadeTmGift_berrymaster, FLAG_JADE_GIFT_TM_GRASSY_TERRAIN, ITEM_TM_GRASSY_TERRAIN, JadeTmGift_Text_berrymaster

JadeTmGift_Text_berrymaster:
	.string "BERRY MASTER: A healthy field of grass\nstarts with good care.\pTake this TM, and look after\nyour fields.$"

	jade_gift JadeTmGift_lotad, FLAG_JADE_GIFT_TM_MEGA_DRAIN, ITEM_TM_MEGA_DRAIN, JadeTmGift_Text_lotad

JadeTmGift_Text_lotad:
	.string "Our LOTAD and SEEDOT keep draining each\nother's energy…\pHere, take this TM. It does the same!$"

	jade_gift JadeTmGift_pyre, FLAG_JADE_GIFT_TM_CURSE, ITEM_TM_CURSE, JadeTmGift_Text_pyre

JadeTmGift_Text_pyre:
	.string "I have prayed for the departed for\nmany years.\pTake this TM, child. It is a curse that\nonly ghosts should use…$"

	jade_gift JadeTmGift_herbshop, FLAG_JADE_GIFT_TM_INCINERATE, ITEM_TM_INCINERATE, JadeTmGift_Text_herbshop

JadeTmGift_Text_herbshop:
	.string "I burn herbs here every day.\nFire is a good servant.\pTake this TM.$"

	jade_gift JadeTmGift_winstrate, FLAG_JADE_GIFT_TM_LOW_KICK, ITEM_TM_LOW_KICK, JadeTmGift_Text_winstrate

JadeTmGift_Text_winstrate:
	.string "Our whole family trains hard!\nA good kick is where it starts.\pTake this TM.$"

	jade_gift JadeTmGift_space, FLAG_JADE_GIFT_TM_STORED_POWER, ITEM_TM_STORED_POWER, JadeTmGift_Text_space

JadeTmGift_Text_space:
	.string "The cosmos is full of power.\pThis TM puts it to use.\nPlease, take it.$"

	jade_gift JadeTmGift_cozmo, FLAG_JADE_GIFT_TM_POWER_GEM, ITEM_TM_POWER_GEM, JadeTmGift_Text_cozmo

JadeTmGift_Text_cozmo:
	.string "PROF. COZMO: Meteorites hold gems of\nincredible power.\pA TM about them… Please accept it!$"

	jade_gift JadeTmGift_school, FLAG_JADE_GIFT_TM_FURY_CUTTER, ITEM_TM_FURY_CUTTER, JadeTmGift_Text_school

JadeTmGift_Text_school:
	.string "TEACHER: Claws, blades, fangs…\nthe basics of fighting.\pHere, this TM is a good lesson.$"

	jade_gift JadeTmGift_devon, FLAG_JADE_GIFT_TM_FLASH_CANNON, ITEM_TM_FLASH_CANNON, JadeTmGift_Text_devon

JadeTmGift_Text_devon:
	.string "Our newest steel-beam technology!\nPlease, try it out.\pTake this TM.$"

	jade_gift JadeTmGift_lanette, FLAG_JADE_GIFT_TM_VOLT_SWITCH, ITEM_TM_VOLT_SWITCH, JadeTmGift_Text_lanette

JadeTmGift_Text_lanette:
	.string "LANETTE: I built a PC system with\nswitching built right in.\pHere, take this TM. It switches\nthe same way.$"

	jade_gift JadeTmGift_bikeshop, FLAG_JADE_GIFT_TM_U_TURN, ITEM_TM_U_TURN, JadeTmGift_Text_bikeshop

JadeTmGift_Text_bikeshop:
	.string "RYDEL: A good rider knows how to\ntake a turn!\pHere, take this TM.$"

	jade_gift JadeTmGift_fanclub, FLAG_JADE_GIFT_TM_BABY_DOLL_EYES, ITEM_TM_BABY_DOLL_EYES, JadeTmGift_Text_fanclub

JadeTmGift_Text_fanclub:
	.string "CHAIRMAN: POKéMON are so cute!\nJust look at those eyes…\pPlease, take this TM.$"

	jade_gift JadeTmGift_mental, FLAG_JADE_GIFT_TM_AMNESIA, ITEM_TM_AMNESIA, JadeTmGift_Text_mental

JadeTmGift_Text_mental:
	.string "A MENTAL HERB clears the mind.\nSo does forgetting your worries!\pTake this TM.$"

	jade_gift JadeTmGift_trick4, FLAG_JADE_GIFT_TM_PAYBACK, ITEM_TM_PAYBACK, JadeTmGift_Text_trick4

JadeTmGift_Text_trick4:
	.string "TRICK MASTER: You made it through!\nA trick that pays back, this one.\pTake this TM.$"

	jade_gift JadeTmGift_trick6, FLAG_JADE_GIFT_TM_FLING, ITEM_TM_FLING, JadeTmGift_Text_trick6

JadeTmGift_Text_trick6:
	.string "TRICK MASTER: Hahaha! You beat my best\ntrap!\pTake this TM and throw it around.$"

	jade_gift JadeTmGift_trick8, FLAG_JADE_GIFT_TM_NASTY_PLOT, ITEM_TM_NASTY_PLOT, JadeTmGift_Text_trick8

JadeTmGift_Text_trick8:
	.string "TRICK MASTER: My greatest scheme yet…\nand you solved it!\pTake this. You've earned it.$"

	jade_gift JadeTmGift_soda, FLAG_JADE_GIFT_TM_CHILLING_WATER, ITEM_TM_CHILLING_WATER, JadeTmGift_Text_soda

JadeTmGift_Text_soda:
	.string "A cold drink on a hot day, that's\nthe best!\pTake this TM, too.$"

	jade_gift JadeTmGift_fisher, FLAG_JADE_GIFT_TM_LIQUIDATION, ITEM_TM_LIQUIDATION, JadeTmGift_Text_fisher

JadeTmGift_Text_fisher:
	.string "Water cuts like a blade when it's\npressurized, you know?\pTake this TM.$"

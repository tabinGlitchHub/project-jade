@ Project Jade (G3-j): evolution items that thematic NPCs give, on top of their usual reward or on
@ first talk. Each gift has its own FLAG_JADE_GIFT_* flag. A gift script returns at once when its
@ flag is set, and returns after a "bag is full" message when the item doesn't fit, so the NPC's own
@ script always carries on. NPCs who stay in the world also call it from their later talk, so a full
@ bag, or a save already past the event, can still collect it. Steven (Granite Cave) and Capt. Stern
@ (Oceanic Museum) leave after their scene, so theirs is given once.
@ The item balls are placements (jade/input/placements.json); this file is only the gifts.

	.macro jade_gift label:req, flag:req, item:req, text:req
	.global \label
\label:
	goto_if_set \flag, Common_EventScript_NopReturn
	msgbox \text, MSGBOX_DEFAULT
	giveitem \item
	goto_if_eq VAR_RESULT, FALSE, JadeGifts_EventScript_BagFull
	setflag \flag
	return
	.endm

JadeGifts_EventScript_BagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	return

@ Trick House Master, after each puzzle's own reward (Route110_TrickHouseEntrance_EventScript_GotReward).
@ VAR_TRICK_HOUSE_LEVEL is the number of the puzzle just rewarded; any gift missed earlier comes now.
JadeGifts_EventScript_TrickMaster::
	call_if_ge VAR_TRICK_HOUSE_LEVEL, 1, JadeGifts_EventScript_TrickMasterLinkingCord
	call_if_ge VAR_TRICK_HOUSE_LEVEL, 2, JadeGifts_EventScript_TrickMasterKingsRock
	call_if_ge VAR_TRICK_HOUSE_LEVEL, 3, JadeGifts_EventScript_TrickMasterDubiousDisc
	call_if_ge VAR_TRICK_HOUSE_LEVEL, 8, JadeTmGift_trick8
	call_if_ge VAR_TRICK_HOUSE_LEVEL, 6, JadeTmGift_trick6
	call_if_ge VAR_TRICK_HOUSE_LEVEL, 4, JadeTmGift_trick4
	return

	jade_gift JadeGifts_EventScript_TrickMasterLinkingCord, FLAG_JADE_GIFT_LINKING_CORD, ITEM_LINKING_CORD, JadeGifts_Text_TrickMasterLinkingCord
	jade_gift JadeGifts_EventScript_TrickMasterKingsRock, FLAG_JADE_GIFT_KINGS_ROCK, ITEM_KINGS_ROCK, JadeGifts_Text_TrickMasterKingsRock
	jade_gift JadeGifts_EventScript_TrickMasterDubiousDisc, FLAG_JADE_GIFT_DUBIOUS_DISC, ITEM_DUBIOUS_DISC, JadeGifts_Text_TrickMasterDubiousDisc

@ Mr. Stone, Devon Corp. 3F: on a visit after the one where he gives the Exp. Share. That visit sets
@ FLAG_TEMP_1, which clears when the player leaves the map.
JadeGifts_EventScript_MrStone::
	goto_if_set FLAG_TEMP_1, Common_EventScript_NopReturn
	goto JadeGifts_EventScript_MrStoneUpgrade

	jade_gift JadeGifts_EventScript_MrStoneUpgrade, FLAG_JADE_GIFT_UPGRADE, ITEM_UPGRADE, JadeGifts_Text_MrStoneUpgrade

@ Steven, Granite Cave, after TM Steel Wing.
	jade_gift JadeGifts_EventScript_StevenMetalCoat, FLAG_JADE_GIFT_METAL_COAT, ITEM_METAL_COAT, JadeGifts_Text_StevenMetalCoat

@ Capt. Stern, Oceanic Museum 2F, when he takes the Devon Parts.
	jade_gift JadeGifts_EventScript_SternDeepSeaTooth, FLAG_JADE_GIFT_DEEP_SEA_TOOTH, ITEM_DEEP_SEA_TOOTH, JadeGifts_Text_SternDeepSeaTooth

@ Day Care Man, Route 117, on any talk.
	jade_gift JadeGifts_EventScript_DaycareManOvalStone, FLAG_JADE_GIFT_OVAL_STONE, ITEM_OVAL_STONE, JadeGifts_Text_DaycareManOvalStone

@ Pretty Petal flower shop, the Wailmer Pail girl: with the pail, or on a later talk.
	jade_gift JadeGifts_EventScript_FlowerShopSunStone, FLAG_JADE_GIFT_SUN_STONE, ITEM_SUN_STONE, JadeGifts_Text_FlowerShopSunStone

@ Wally's aunt, Wanda's house in Verdanturf, on any talk.
	jade_gift JadeGifts_EventScript_WallysAuntDawnStone, FLAG_JADE_GIFT_DAWN_STONE, ITEM_DAWN_STONE, JadeGifts_Text_WallysAuntDawnStone

@ Prof. Cozmo, Fallarbor, after TM Return.
	jade_gift JadeGifts_EventScript_CozmoMoonStone, FLAG_JADE_GIFT_MOON_STONE, ITEM_MOON_STONE, JadeGifts_Text_CozmoMoonStone

@ Wattson, Mauville, after TM Thunderbolt (New Mauville done).
	jade_gift JadeGifts_EventScript_WattsonElectirizer, FLAG_JADE_GIFT_ELECTIRIZER, ITEM_ELECTIRIZER, JadeGifts_Text_WattsonElectirizer

@ Weather Institute 2F scientist, after Castform.
	jade_gift JadeGifts_EventScript_WeatherScientistIceStone, FLAG_JADE_GIFT_ICE_STONE, ITEM_ICE_STONE, JadeGifts_Text_WeatherScientistIceStone

@ Project Jade (G6-b): Fairy TMs. TM53 Moonblast is an item ball in Meteor Falls (placements.json).

@ Lisia, at the end of her Slateport show (data/scripts/jade_lisia.inc, goal 7). Her flag also marks the scene as
@ done; if the TM didn't fit, the scene plays again on the next visit.
	jade_gift JadeGifts_EventScript_LisiaDazzlingGleam, FLAG_JADE_GIFT_TM_DAZZLING_GLEAM, ITEM_TM_DAZZLING_GLEAM, JadeGifts_Text_LisiaDazzlingGleam

@ Wanda's boyfriend, Wanda's house in Verdanturf: he is only there once Rusturf Tunnel is open.
	jade_gift JadeGifts_EventScript_WandasBoyfriendDrainingKiss, FLAG_JADE_GIFT_TM_DRAINING_KISS, ITEM_TM_DRAINING_KISS, JadeGifts_Text_WandasBoyfriendDrainingKiss

@ Day Care Lady, Route 117 Day Care, on any talk.
	jade_gift JadeGifts_EventScript_DaycareLadyPlayRough, FLAG_JADE_GIFT_TM_PLAY_ROUGH, ITEM_TM_PLAY_ROUGH, JadeGifts_Text_DaycareLadyPlayRough

JadeGifts_Text_TrickMasterLinkingCord:
	.string "And something extra, from my trunk of\n"
	.string "curiosities!\p"
	.string "A cord that links two POKéMON as if\n"
	.string "they'd been traded. A trick within a\l"
	.string "trick! Fwahahaha!$"

JadeGifts_Text_TrickMasterKingsRock:
	.string "Ah, and this! A SLOWPOKE fell asleep\n"
	.string "in my house wearing it.\p"
	.string "It wore it like a crown. A crown!\n"
	.string "Who am I to argue? Take it!$"

JadeGifts_Text_TrickMasterDubiousDisc:
	.string "One more thing! This disc turned up\n"
	.string "in my house. I don't know where from.\p"
	.string "Nobody knows what's on it, not even\n"
	.string "me! It's yours now. Fwahahaha!$"

JadeGifts_Text_MrStoneUpgrade:
	.string "MR. STONE: Ah, {PLAYER}! Good timing.\p"
	.string "Our R&D team finished a new device.\n"
	.string "It's meant for POKéMON made of data.\p"
	.string "I'd like a strong TRAINER like you\n"
	.string "to see what it can do!$"

JadeGifts_Text_StevenMetalCoat:
	.string "STEVEN: Oh, and take this too.\n"
	.string "I picked it up in this cave.\p"
	.string "It's a coating of special metal.\n"
	.string "Some POKéMON grow stronger with it.$"

JadeGifts_Text_SternDeepSeaTooth:
	.string "CAPT. STERN: Please take this too.\n"
	.string "We found it on our last dive.\p"
	.string "It's a tooth from the deep sea. They\n"
	.string "say it calls to a certain POKéMON.$"

JadeGifts_Text_DaycareManOvalStone:
	.string "Oh, hello there! Look at this!\p"
	.string "I found it in the grass by our fence.\n"
	.string "Thought it was an EGG at first!\p"
	.string "It's only a stone, but it sure is\n"
	.string "round. You keep it.$"

JadeGifts_Text_FlowerShopSunStone:
	.string "Here, take this too!\p"
	.string "It's warm like the sun. Flowers grow\n"
	.string "better when it's nearby.\p"
	.string "Some POKéMON like it even more!$"

JadeGifts_Text_WallysAuntDawnStone:
	.string "You're WALLY's friend, aren't you?\p"
	.string "He wrote to us about his RALTS.\n"
	.string "He was so happy.\p"
	.string "This stone shines like the dawn.\n"
	.string "I'd like you to have it. Maybe it'll\l"
	.string "help one of your POKéMON shine too.$"

JadeGifts_Text_CozmoMoonStone:
	.string "PROF. COZMO: Oh! Please take this.\p"
	.string "It fell from the sky long ago, like\n"
	.string "my METEORITE.\p"
	.string "It's no use to my research, but your\n"
	.string "POKéMON might like it.$"

JadeGifts_Text_WattsonElectirizer:
	.string "WATTSON: Wahahahaha!\n"
	.string "I found this in NEW MAUVILLE too.\p"
	.string "It's packed full of electricity!\n"
	.string "Take it with you, go on!$"

JadeGifts_Text_WeatherScientistIceStone:
	.string "Here's one more thing, to say thanks.\p"
	.string "This stone stays cold even in summer.\n"
	.string "It makes the air around it feel like\l"
	.string "a hailstorm.\p"
	.string "We were studying it, but you've done\n"
	.string "more than enough to earn it.$"

JadeGifts_Text_WandasBoyfriendDrainingKiss:
	.string "You're the one who broke through the\n"
	.string "tunnel! WANDA and I owe you big.\p"
	.string "Here, take this. It's a move all about\n"
	.string "love. Well… love that steals your HP!$"

JadeGifts_Text_DaycareLadyPlayRough:
	.string "The POKéMON out back play rough with\n"
	.string "each other all day long.\p"
	.string "One of them dug this up while they\n"
	.string "were romping around. Take it, dear!$"

@ The ORAS lines (Lisia's Contest Pass and Pokéblock Kit), with Lilycove's hall and the TM in their place.
JadeGifts_Text_LisiaDazzlingGleam:
	.string "LISIA: {PLAYER}! You can enjoy\n"
	.string "POKéMON CONTESTS at the CONTEST\l"
	.string "HALL in LILYCOVE CITY.\p"
	.string "Now listen up, because I don't\n"
	.string "just want to see you making your\l"
	.string "POKéMON strong.\p"
	.string "I want to see you bringing out a\n"
	.string "whole new brilliant side of them\l"
	.string "to show off!\p"
	.string "So here you go! Take this!$"

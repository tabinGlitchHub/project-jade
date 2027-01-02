#ifndef GUARD_CONSTANTS_FLAGS_H
#define GUARD_CONSTANTS_FLAGS_H

#include "constants/trainers.h"
#include "constants/opponents.h"
#include "constants/rematches.h"


// Temporary Flags
// These temporary flags are are cleared every time a map is loaded. They are used
// for things like shortening an NPCs introduction text if the player already spoke
// to them once.
#define TEMP_FLAGS_START 0x0
#define FLAG_TEMP_1      (TEMP_FLAGS_START + 0x1)
#define FLAG_TEMP_2      (TEMP_FLAGS_START + 0x2)
#define FLAG_TEMP_3      (TEMP_FLAGS_START + 0x3)
#define FLAG_TEMP_4      (TEMP_FLAGS_START + 0x4)
#define FLAG_TEMP_5      (TEMP_FLAGS_START + 0x5)  // Unused Flag
#define FLAG_TEMP_6      (TEMP_FLAGS_START + 0x6)  // Unused Flag
#define FLAG_TEMP_7      (TEMP_FLAGS_START + 0x7)  // Unused Flag
#define FLAG_TEMP_8      (TEMP_FLAGS_START + 0x8)  // Unused Flag
#define FLAG_TEMP_9      (TEMP_FLAGS_START + 0x9)  // Unused Flag
#define FLAG_TEMP_A      (TEMP_FLAGS_START + 0xA)  // Unused Flag
#define FLAG_TEMP_B      (TEMP_FLAGS_START + 0xB)  // Unused Flag
#define FLAG_TEMP_C      (TEMP_FLAGS_START + 0xC)  // Unused Flag
#define FLAG_TEMP_D      (TEMP_FLAGS_START + 0xD)  // Unused Flag
#define FLAG_TEMP_E      (TEMP_FLAGS_START + 0xE)  // When set, follower Pokémon won't be spawned
#define FLAG_TEMP_F      (TEMP_FLAGS_START + 0xF)  // Unused Flag
#define FLAG_TEMP_10     (TEMP_FLAGS_START + 0x10) // Unused Flag
#define FLAG_TEMP_11     (TEMP_FLAGS_START + 0x11)
#define FLAG_TEMP_12     (TEMP_FLAGS_START + 0x12)
#define FLAG_TEMP_13     (TEMP_FLAGS_START + 0x13)
#define FLAG_TEMP_14     (TEMP_FLAGS_START + 0x14)
#define FLAG_TEMP_15     (TEMP_FLAGS_START + 0x15)
#define FLAG_TEMP_16     (TEMP_FLAGS_START + 0x16)
#define FLAG_TEMP_17     (TEMP_FLAGS_START + 0x17)
#define FLAG_TEMP_18     (TEMP_FLAGS_START + 0x18)
#define FLAG_TEMP_19     (TEMP_FLAGS_START + 0x19)
#define FLAG_TEMP_1A     (TEMP_FLAGS_START + 0x1A)
#define FLAG_TEMP_1B     (TEMP_FLAGS_START + 0x1B)
#define FLAG_TEMP_1C     (TEMP_FLAGS_START + 0x1C)
#define FLAG_TEMP_1D     (TEMP_FLAGS_START + 0x1D)
#define FLAG_TEMP_1E     (TEMP_FLAGS_START + 0x1E)
#define FLAG_TEMP_1F     (TEMP_FLAGS_START + 0x1F)
#define TEMP_FLAGS_END   FLAG_TEMP_1F
#define NUM_TEMP_FLAGS   (TEMP_FLAGS_END - TEMP_FLAGS_START + 1)

#if IS_FRLG

#include "constants/flags_frlg.h"

#else

#define FLAG_JADE_NUZLOCKE   0x20 // Project Jade: Nuzlocke chosen on the new-game settings screen (goal 5b)
#define FLAG_JADE_PARK_PICKED 0x21 // Project Jade: this run's one Littleroot park Pokémon was taken (goal 5b)
#define FLAG_JADE_NO_RUNNING 0x22 // Project Jade: WE_FLAG_NO_RUNNING, set by scripts for a wild battle that can't be fled (G3-b)
#define FLAG_HIDE_NEW_MAUVILLE_MAGNEZONE 0x23 // Project Jade: the Magnezone guarding New Mauville's generator is gone (G3-b)
#define FLAG_HIDE_ROUTE113_CUBONE 0x24 // Project Jade: the lost Cubone on Route 113 was taken (G3-g)
#define FLAG_JADE_STATIC_1_HIDE 0x25 // Project Jade (G3-h, placements apply): Snorlax on Route 115, hidden
#define FLAG_JADE_STATIC_1_CAUGHT 0x26 // Project Jade (G3-h, placements apply): Snorlax on Route 115, caught
#define FLAG_JADE_STATIC_2_HIDE 0x27 // Project Jade (G3-h, placements apply): Rhyperior on Desert Underpass, hidden
#define FLAG_JADE_STATIC_2_CAUGHT 0x28 // Project Jade (G3-h, placements apply): Rhyperior on Desert Underpass, caught
#define FLAG_JADE_STATIC_3_HIDE 0x29 // Project Jade (G3-h, placements apply): Kingdra on Underwater Sealed Chamber, hidden
#define FLAG_JADE_STATIC_3_CAUGHT 0x2A // Project Jade (G3-h, placements apply): Kingdra on Underwater Sealed Chamber, caught
#define FLAG_JADE_STATIC_4_HIDE 0x2B // Project Jade (G3-h, placements apply): Slakoth on Fortree City, hidden
#define FLAG_JADE_STATIC_4_CAUGHT 0x2C // Project Jade (G3-h, placements apply): Slakoth on Fortree City, caught
#define FLAG_JADE_STATIC_5_HIDE 0x2D // Project Jade (G3-h, placements apply): Jirachi on Meteor Falls B 1F 2R, hidden
#define FLAG_JADE_STATIC_5_CAUGHT 0x2E // Project Jade (G3-h, placements apply): Jirachi on Meteor Falls B 1F 2R, caught
#define FLAG_JADE_STATIC_6_HIDE 0x2F // Project Jade (G3-h, placements apply): Articuno on Artisan Cave B 1F, hidden
#define FLAG_JADE_STATIC_6_CAUGHT 0x30 // Project Jade (G3-h, placements apply): Articuno on Artisan Cave B 1F, caught
#define FLAG_JADE_STATIC_7_HIDE 0x31 // Project Jade (G3-h, placements apply): Zapdos on Artisan Cave B 1F, hidden
#define FLAG_JADE_STATIC_7_CAUGHT 0x32 // Project Jade (G3-h, placements apply): Zapdos on Artisan Cave B 1F, caught
#define FLAG_JADE_STATIC_8_HIDE 0x33 // Project Jade (G3-h, placements apply): Moltres on Artisan Cave B 1F, hidden
#define FLAG_JADE_STATIC_8_CAUGHT 0x34 // Project Jade (G3-h, placements apply): Moltres on Artisan Cave B 1F, caught
#define FLAG_JADE_STATIC_9_HIDE 0x35 // Project Jade (G3-h, placements apply): Swampert on Underwater Route 126, hidden
#define FLAG_JADE_STATIC_9_CAUGHT 0x36 // Project Jade (G3-h, placements apply): Swampert on Underwater Route 126, caught
#define FLAG_JADE_STATIC_10_HIDE 0x37 // Project Jade (G3-h, placements apply): Porygon on Mauville City, hidden
#define FLAG_JADE_STATIC_10_CAUGHT 0x38 // Project Jade (G3-h, placements apply): Porygon on Mauville City, caught
#define FLAG_JADE_STATIC_11_HIDE 0x39 // Project Jade (G3-h, placements apply): Articuno on Shoal Cave Low Tide Ice Room, hidden
#define FLAG_JADE_STATIC_11_CAUGHT 0x3A // Project Jade (G3-h, placements apply): Articuno on Shoal Cave Low Tide Ice Room, caught
#define FLAG_JADE_STATIC_12_HIDE 0x3B // Project Jade (G3-h, placements apply): Zapdos on Route 133, hidden
#define FLAG_JADE_STATIC_12_CAUGHT 0x3C // Project Jade (G3-h, placements apply): Zapdos on Route 133, caught
#define FLAG_JADE_STATIC_13_HIDE 0x3D // Project Jade (G3-h, placements apply): Entei on Scorched Slab, hidden
#define FLAG_JADE_STATIC_13_CAUGHT 0x3E // Project Jade (G3-h, placements apply): Entei on Scorched Slab, caught
#define FLAG_JADE_STATIC_14_HIDE 0x3F // Project Jade (G3-h, placements apply): Raikou on Route 120, hidden
#define FLAG_JADE_STATIC_14_CAUGHT 0x40 // Project Jade (G3-h, placements apply): Raikou on Route 120, caught
#define FLAG_JADE_STATIC_15_HIDE 0x41 // Project Jade (G3-h, placements apply): Suicune on Route 109, hidden
#define FLAG_JADE_STATIC_15_CAUGHT 0x42 // Project Jade (G3-h, placements apply): Suicune on Route 109, caught
#define FLAG_JADE_STATIC_16_HIDE 0x43 // Project Jade (G3-h, placements apply): Moltres on Mt Chimney, hidden
#define FLAG_JADE_STATIC_16_CAUGHT 0x44 // Project Jade (G3-h, placements apply): Moltres on Mt Chimney, caught
#define FLAG_JADE_STATIC_17_HIDE 0x45 // Project Jade (G3-h, placements apply): Mewtwo on Mt Pyre 6F, hidden
#define FLAG_JADE_STATIC_17_CAUGHT 0x46 // Project Jade (G3-h, placements apply): Mewtwo on Mt Pyre 6F, caught
#define FLAG_JADE_STATIC_18_HIDE 0x47 // Project Jade (G3-h, placements apply): Togekiss on Sootopolis City, hidden
#define FLAG_JADE_STATIC_18_CAUGHT 0x48 // Project Jade (G3-h, placements apply): Togekiss on Sootopolis City, caught
#define FLAG_JADE_STATIC_19_HIDE 0x49 // Project Jade (G3-h, placements apply): Celebi on Cave Of Origin B 1F, hidden
#define FLAG_JADE_STATIC_19_CAUGHT 0x4A // Project Jade (G3-h, placements apply): Celebi on Cave Of Origin B 1F, caught
#define FLAG_JADE_STATIC_20_HIDE 0x4B // Project Jade (G3-h, placements apply): Kleavor on Petalburg Woods, hidden
#define FLAG_JADE_STATIC_20_CAUGHT 0x4C // Project Jade (G3-h, placements apply): Kleavor on Petalburg Woods, caught
#define FLAG_JADE_CHASE_BATTLE 0x4D // Project Jade (G10-a): WE_FLAG_NO_CATCHING; a rogue chase battle (HP floor, flee, no area use)
#define FLAG_JADE_ITEM_1 0x4E // Project Jade (G3-i, placements apply): Black Augurite on Route 119, found
#define FLAG_JADE_ITEM_2 0x4F // Project Jade (G3-i, placements apply): Black Augurite on Petalburg Woods, found

// Scripts
#define FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL  0x50
#define FLAG_SET_WALL_CLOCK                      0x51
#define FLAG_RESCUED_BIRCH                       0x52
#define FLAG_LEGENDARIES_IN_SOOTOPOLIS           0x53

#define FLAG_JADE_ITEM_3 0x54 // Project Jade (G3-i, placements apply): Galarica Cuff on Route 116, found
#define FLAG_JADE_ITEM_4 0x55 // Project Jade (G3-i, placements apply): Galarica Cuff on Route 104, found

#define FLAG_HIDE_CONTEST_POKE_BALL          0x56  // Always set after new game, object it hides is added directly
#define FLAG_MET_RIVAL_MOM                   0x57
#define FLAG_BIRCH_AIDE_MET                  0x58
#define FLAG_DECLINED_BIKE                   0x59
#define FLAG_RECEIVED_BIKE                   0x5A
#define FLAG_WATTSON_REMATCH_AVAILABLE       0x5B
#define FLAG_COLLECTED_ALL_SILVER_SYMBOLS    0x5C
#define FLAG_GOOD_LUCK_SAFARI_ZONE           0x5D // Set after talking to NPC blocking Safari Zone entrance/exit once.
#define FLAG_RECEIVED_WAILMER_PAIL           0x5E
#define FLAG_RECEIVED_POKEBLOCK_CASE         0x5F
#define FLAG_RECEIVED_SECRET_POWER           0x60
#define FLAG_MET_TEAM_AQUA_HARBOR            0x61
#define FLAG_TV_EXPLAINED                    0x62
#define FLAG_MAUVILLE_GYM_BARRIERS_STATE     0x63
#define FLAG_MOSSDEEP_GYM_SWITCH_1           0x64 // Leftover from the RS version of Mossdeep Gym, functionally unused
#define FLAG_MOSSDEEP_GYM_SWITCH_2           0x65 //
#define FLAG_MOSSDEEP_GYM_SWITCH_3           0x66 //
#define FLAG_MOSSDEEP_GYM_SWITCH_4           0x67 //

#define FLAG_JADE_ITEM_5 0x68 // Project Jade (G3-i, placements apply): Galarica Wreath on Route 117, found

#define FLAG_OCEANIC_MUSEUM_MET_REPORTER     0x69
#define FLAG_RECEIVED_HM_STRENGTH            0x6A
#define FLAG_RECEIVED_HM_ROCK_SMASH          0x6B
#define FLAG_WHITEOUT_TO_LAVARIDGE           0x6C // Set after defeating Flannery, so the player can't white out from poison before receiving Go Goggles
#define FLAG_RECEIVED_HM_FLASH               0x6D
#define FLAG_RECEIVED_HM_FLY                 0x6E
#define FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT  0x6F
#define FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE  0x70
#define FLAG_UNUSED_RS_LEGENDARY_BATTLE_DONE 0x71 // Unused Flag. Used in R/S to indicate whether player defeated or caught Groudon/Kyogre in Cave of Origin.
#define FLAG_SCOTT_CALL_BATTLE_FRONTIER      0x72 // Used in order to activate a phone call from Scott, inviting the player to the SS Tidal.
#define FLAG_RECEIVED_METEORITE              0x73
#define FLAG_ADVENTURE_STARTED               0x74 // RECEIVED Pokédex.
#define FLAG_DEFEATED_MAGMA_SPACE_CENTER     0x75 // Set when Team Magma is defeated at Mossdeep's Space Center.
#define FLAG_MET_HIDDEN_POWER_GIVER          0x76

#define FLAG_CANCEL_BATTLE_ROOM_CHALLENGE    0x77

#define FLAG_LANDMARK_MIRAGE_TOWER           0x78
#define FLAG_RECEIVED_TM_BRICK_BREAK         0x79
#define FLAG_RECEIVED_HM_SURF                0x7A
#define FLAG_RECEIVED_HM_DIVE                0x7B
#define FLAG_REGISTER_RIVAL_POKENAV          0x7C
#define FLAG_DEFEATED_RIVAL_ROUTE_104        0x7D
#define FLAG_DEFEATED_WALLY_VICTORY_ROAD     0x7E
#define FLAG_MET_PRETTY_PETAL_SHOP_OWNER     0x7F
#define FLAG_ENABLE_ROXANNE_FIRST_CALL       0x80 // Set after defeating Brawly. This will activate a call with Roxanne in order to register her.
#define FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN  0x81
#define FLAG_DEFEATED_RIVAL_ROUTE103         0x82
#define FLAG_RECEIVED_DOLL_LANETTE           0x83
#define FLAG_RECEIVED_POTION_OLDALE          0x84
#define FLAG_RECEIVED_AMULET_COIN            0x85
#define FLAG_PENDING_DAYCARE_EGG             0x86
#define FLAG_THANKED_FOR_PLAYING_WITH_WALLY  0x87
#define FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL 0x88 // Set after defeating Wally outside Mauville Gym. Will activate a call later to register Wally.
#define FLAG_RECEIVED_HM_CUT                 0x89
#define FLAG_SCOTT_CALL_FORTREE_GYM          0x8A // Triggers call from Scott after defeating Winona
#define FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY   0x8B
#define FLAG_RECEIVED_6_SODA_POP             0x8C
#define FLAG_DEFEATED_SEASHORE_HOUSE         0x8D
#define FLAG_DEVON_GOODS_STOLEN              0x8E
#define FLAG_RECOVERED_DEVON_GOODS           0x8F
#define FLAG_RETURNED_DEVON_GOODS            0x90
#define FLAG_CAUGHT_LUGIA                    0x91
#define FLAG_CAUGHT_HO_OH                    0x92
#define FLAG_MR_BRINEY_SAILING_INTRO         0x93
#define FLAG_DOCK_REJECTED_DEVON_GOODS       0x94
#define FLAG_DELIVERED_DEVON_GOODS           0x95
#define FLAG_RECEIVED_CONTEST_PASS           0x96 // Unused, leftover from R/S
#define FLAG_RECEIVED_CASTFORM               0x97
#define FLAG_RECEIVED_SUPER_ROD              0x98
#define FLAG_RUSTBORO_NPC_TRADE_COMPLETED    0x99
#define FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED  0x9A
#define FLAG_FORTREE_NPC_TRADE_COMPLETED     0x9B
#define FLAG_BATTLE_FRONTIER_TRADE_DONE      0x9C
#define FLAG_FORCE_MIRAGE_TOWER_VISIBLE      0x9D
#define FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE   0x9E
#define FLAG_INTERACTED_WITH_DEVON_EMPLOYEE_GOODS_STOLEN 0x9F
#define FLAG_COOL_PAINTING_MADE              0xA0
#define FLAG_BEAUTY_PAINTING_MADE            0xA1
#define FLAG_CUTE_PAINTING_MADE              0xA2
#define FLAG_SMART_PAINTING_MADE             0xA3
#define FLAG_TOUGH_PAINTING_MADE             0xA4
#define FLAG_RECEIVED_TM_ROCK_TOMB           0xA5
#define FLAG_RECEIVED_TM_BULK_UP             0xA6
#define FLAG_RECEIVED_TM_SHOCK_WAVE          0xA7
#define FLAG_RECEIVED_TM_OVERHEAT            0xA8
#define FLAG_RECEIVED_TM_FACADE              0xA9
#define FLAG_RECEIVED_TM_AERIAL_ACE          0xAA
#define FLAG_RECEIVED_TM_CALM_MIND           0xAB
#define FLAG_RECEIVED_TM_WATER_PULSE         0xAC
#define FLAG_HIDE_SECRET_BASE_TRAINER        0xAD
#define FLAG_DECORATION_1                    0xAE
#define FLAG_DECORATION_2                    0xAF
#define FLAG_DECORATION_3                    0xB0
#define FLAG_DECORATION_4                    0xB1
#define FLAG_DECORATION_5                    0xB2
#define FLAG_DECORATION_6                    0xB3
#define FLAG_DECORATION_7                    0xB4
#define FLAG_DECORATION_8                    0xB5
#define FLAG_DECORATION_9                    0xB6
#define FLAG_DECORATION_10                   0xB7
#define FLAG_DECORATION_11                   0xB8
#define FLAG_DECORATION_12                   0xB9
#define FLAG_DECORATION_13                   0xBA
#define FLAG_DECORATION_14                   0xBB
#define FLAG_RECEIVED_POKENAV                0xBC
#define FLAG_DELIVERED_STEVEN_LETTER         0xBD
#define FLAG_DEFEATED_WALLY_MAUVILLE         0xBE
#define FLAG_DEFEATED_GRUNT_SPACE_CENTER_1F  0xBF
#define FLAG_RECEIVED_SUN_STONE_MOSSDEEP     0xC0
#define FLAG_WALLY_SPEECH                    0xC1
#define FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_1   0xC2 // Leftover from the RS version of Puzzle Room 7, functionally unused
#define FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_2   0xC3 //
#define FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_3   0xC4 //
#define FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_4   0xC5 //
#define FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_5   0xC6 //
#define FLAG_RUSTURF_TUNNEL_OPENED           0xC7
#define FLAG_RECEIVED_RED_SCARF              0xC8
#define FLAG_RECEIVED_BLUE_SCARF             0xC9
#define FLAG_RECEIVED_PINK_SCARF             0xCA
#define FLAG_RECEIVED_GREEN_SCARF            0xCB
#define FLAG_RECEIVED_YELLOW_SCARF           0xCC
#define FLAG_INTERACTED_WITH_STEVEN_SPACE_CENTER    0xCD
#define FLAG_ENCOUNTERED_LATIAS_OR_LATIOS    0xCE
#define FLAG_MET_ARCHIE_METEOR_FALLS         0xCF
#define FLAG_GOT_BASEMENT_KEY_FROM_WATTSON   0xD0
#define FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON 0xD1
#define FLAG_FAN_CLUB_STRENGTH_SHARED        0xD2 // Set when you rate the strength of another trainer in Lilycove's Trainer Fan Club.
#define FLAG_DEFEATED_RIVAL_RUSTBORO         0xD3
#define FLAG_RECEIVED_RED_OR_BLUE_ORB        0xD4
#define FLAG_RECEIVED_PREMIER_BALL_RUSTBORO  0xD5
#define FLAG_ENABLE_WALLY_MATCH_CALL         0xD6
#define FLAG_ENABLE_SCOTT_MATCH_CALL         0xD7
#define FLAG_ENABLE_MOM_MATCH_CALL           0xD8
#define FLAG_MET_DIVING_TREASURE_HUNTER      0xD9
#define FLAG_MET_WAILMER_TRAINER             0xDA
#define FLAG_EVIL_LEADER_PLEASE_STOP         0xDB

#define FLAG_NEVER_SET_0x0DC                 0xDC // This flag is read, but never written to

#define FLAG_RECEIVED_GO_GOGGLES             0xDD
#define FLAG_WINGULL_SENT_ON_ERRAND          0xDE
#define FLAG_RECEIVED_MENTAL_HERB            0xDF
#define FLAG_WINGULL_DELIVERED_MAIL          0xE0
#define FLAG_RECEIVED_20_COINS               0xE1
#define FLAG_RECEIVED_STARTER_DOLL           0xE2
#define FLAG_RECEIVED_GOOD_ROD               0xE3
#define FLAG_REGI_DOORS_OPENED               0xE4
#define FLAG_RECEIVED_TM_RETURN              0xE5
#define FLAG_RECEIVED_TM_SLUDGE_BOMB         0xE6
#define FLAG_RECEIVED_TM_ROAR                0xE7
#define FLAG_RECEIVED_TM_GIGA_DRAIN          0xE8

#define FLAG_JADE_ITEM_6 0xE9 // Project Jade (G3-i, placements apply): Galarica Wreath on Route 103, found

#define FLAG_RECEIVED_TM_REST                0xEA
#define FLAG_RECEIVED_TM_ATTRACT             0xEB
#define FLAG_RECEIVED_GLASS_ORNAMENT         0xEC
#define FLAG_RECEIVED_SILVER_SHIELD          0xED
#define FLAG_RECEIVED_GOLD_SHIELD            0xEE
#define FLAG_USED_STORAGE_KEY                0xEF
#define FLAG_USED_ROOM_1_KEY                 0xF0
#define FLAG_USED_ROOM_2_KEY                 0xF1
#define FLAG_USED_ROOM_4_KEY                 0xF2
#define FLAG_USED_ROOM_6_KEY                 0xF3
#define FLAG_MET_PROF_COZMO                  0xF4
#define FLAG_RECEIVED_WAILMER_DOLL           0xF5
#define FLAG_RECEIVED_CHESTO_BERRY_ROUTE_104 0xF6
#define FLAG_DEFEATED_SS_TIDAL_TRAINERS      0xF7
#define FLAG_RECEIVED_SPELON_BERRY           0xF8
#define FLAG_RECEIVED_PAMTRE_BERRY           0xF9
#define FLAG_RECEIVED_WATMEL_BERRY           0xFA
#define FLAG_RECEIVED_DURIN_BERRY            0xFB
#define FLAG_RECEIVED_BELUE_BERRY            0xFC
#define FLAG_ENABLE_RIVAL_MATCH_CALL         0xFD
#define FLAG_RECEIVED_CHARCOAL               0xFE
#define FLAG_LATIOS_OR_LATIAS_ROAMING        0xFF
#define FLAG_RECEIVED_REPEAT_BALL            0x100
#define FLAG_RECEIVED_OLD_ROD                0x101
#define FLAG_RECEIVED_COIN_CASE              0x102
#define FLAG_RETURNED_RED_OR_BLUE_ORB        0x103
#define FLAG_RECEIVED_TM_SNATCH              0x104
#define FLAG_RECEIVED_TM_DIG                 0x105
#define FLAG_RECEIVED_TM_BULLET_SEED         0x106
#define FLAG_ENTERED_ELITE_FOUR              0x107
#define FLAG_RECEIVED_TM_HIDDEN_POWER        0x108
#define FLAG_RECEIVED_TM_TORMENT             0x109
#define FLAG_RECEIVED_LAVARIDGE_EGG          0x10A
#define FLAG_RECEIVED_REVIVED_FOSSIL_MON     0x10B
#define FLAG_SECRET_BASE_REGISTRY_ENABLED    0x10C
#define FLAG_RECEIVED_TM_THIEF               0x10D
#define FLAG_CONTEST_SKETCH_CREATED          0x10E  // Set but never read
#define FLAG_EVIL_TEAM_ESCAPED_STERN_SPOKE   0x10F
#define FLAG_RECEIVED_EXP_SHARE              0x110
#define FLAG_POKERUS_EXPLAINED               0x111
#define FLAG_RECEIVED_RUNNING_SHOES          0x112
#define FLAG_RECEIVED_QUICK_CLAW             0x113
#define FLAG_RECEIVED_KINGS_ROCK             0x114
#define FLAG_RECEIVED_MACHO_BRACE            0x115
#define FLAG_RECEIVED_SOOTHE_BELL            0x116
#define FLAG_RECEIVED_WHITE_HERB             0x117
#define FLAG_RECEIVED_SOFT_SAND              0x118
#define FLAG_ENABLE_PROF_BIRCH_MATCH_CALL    0x119
#define FLAG_RECEIVED_CLEANSE_TAG            0x11A
#define FLAG_RECEIVED_FOCUS_BAND             0x11B
#define FLAG_DECLINED_WALLY_BATTLE_MAUVILLE  0x11C
#define FLAG_RECEIVED_DEVON_SCOPE            0x11D
#define FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE  0x11E
#define FLAG_MET_DEVON_EMPLOYEE              0x11F
#define FLAG_MET_RIVAL_RUSTBORO              0x120
#define FLAG_RECEIVED_SILK_SCARF             0x121
#define FLAG_NOT_READY_FOR_BATTLE_ROUTE_120  0x122
#define FLAG_RECEIVED_SS_TICKET              0x123
#define FLAG_MET_RIVAL_LILYCOVE              0x124
#define FLAG_MET_RIVAL_IN_HOUSE_AFTER_LILYCOVE 0x125
#define FLAG_EXCHANGED_SCANNER               0x126
#define FLAG_KECLEON_FLED_FORTREE            0x127
#define FLAG_PETALBURG_MART_EXPANDED_ITEMS   0x128
#define FLAG_RECEIVED_MIRACLE_SEED           0x129
#define FLAG_RECEIVED_BELDUM                 0x12A
#define FLAG_RECEIVED_FANCLUB_TM_THIS_WEEK   0x12B
#define FLAG_MET_FANCLUB_YOUNGER_BROTHER     0x12C
#define FLAG_RIVAL_LEFT_FOR_ROUTE103         0x12D
#define FLAG_OMIT_DIVE_FROM_STEVEN_LETTER    0x12E
#define FLAG_HAS_MATCH_CALL                  0x12F
#define FLAG_ADDED_MATCH_CALL_TO_POKENAV     0x130
#define FLAG_REGISTERED_STEVEN_POKENAV       0x131
#define FLAG_ENABLE_NORMAN_MATCH_CALL        0x132
#define FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN 0x133 // Set after you follow Steven to the entrance of the Cave of Origin.
#define FLAG_MET_ARCHIE_SOOTOPOLIS           0x134
#define FLAG_MET_MAXIE_SOOTOPOLIS            0x135
#define FLAG_MET_SCOTT_RUSTBORO              0x136
#define FLAG_WALLACE_GOES_TO_SKY_PILLAR      0x137 // Set after speaking to Wallace within the Cave of Origin.
#define FLAG_RECEIVED_HM_WATERFALL           0x138
#define FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS    0x139
#define FLAG_RECEIVED_AURORA_TICKET          0x13A
#define FLAG_RECEIVED_MYSTIC_TICKET          0x13B
#define FLAG_RECEIVED_OLD_SEA_MAP            0x13C
#define FLAG_WONDER_CARD_UNUSED_1            0x13D // These Wonder Card flags are referenced but never set
#define FLAG_WONDER_CARD_UNUSED_2            0x13E
#define FLAG_WONDER_CARD_UNUSED_3            0x13F
#define FLAG_WONDER_CARD_UNUSED_4            0x140
#define FLAG_WONDER_CARD_UNUSED_5            0x141
#define FLAG_WONDER_CARD_UNUSED_6            0x142
#define FLAG_WONDER_CARD_UNUSED_7            0x143
#define FLAG_WONDER_CARD_UNUSED_8            0x144
#define FLAG_WONDER_CARD_UNUSED_9            0x145
#define FLAG_WONDER_CARD_UNUSED_10           0x146
#define FLAG_WONDER_CARD_UNUSED_11           0x147
#define FLAG_WONDER_CARD_UNUSED_12           0x148
#define FLAG_WONDER_CARD_UNUSED_13           0x149
#define FLAG_WONDER_CARD_UNUSED_14           0x14A
#define FLAG_WONDER_CARD_UNUSED_15           0x14B
#define FLAG_WONDER_CARD_UNUSED_16           0x14C
#define FLAG_WONDER_CARD_UNUSED_17           0x14D
#define NUM_WONDER_CARD_FLAGS                (1 + FLAG_WONDER_CARD_UNUSED_17 - FLAG_RECEIVED_AURORA_TICKET)

#define FLAG_MIRAGE_TOWER_VISIBLE            0x14E
#define FLAG_CHOSE_ROOT_FOSSIL               0x14F
#define FLAG_CHOSE_CLAW_FOSSIL               0x150
#define FLAG_RECEIVED_POWDER_JAR             0x151

#define FLAG_CHOSEN_MULTI_BATTLE_NPC_PARTNER 0x152

#define FLAG_MET_BATTLE_FRONTIER_BREEDER     0x153
#define FLAG_MET_BATTLE_FRONTIER_MANIAC      0x154
#define FLAG_ENTERED_CONTEST                 0x155
#define FLAG_MET_SLATEPORT_FANCLUB_CHAIRMAN  0x156
#define FLAG_MET_BATTLE_FRONTIER_GAMBLER     0x157
#define FLAG_ENABLE_MR_STONE_POKENAV         0x158
#define FLAG_NURSE_MENTIONS_GOLD_CARD        0x159
#define FLAG_MET_FRONTIER_BEAUTY_MOVE_TUTOR  0x15A
#define FLAG_MET_FRONTIER_SWIMMER_MOVE_TUTOR 0x15B

// Flags for whether a rematchable trainer has been registered in the player's Match Call.
// Most are used implicitly by adding their REMATCH_* id to TRAINER_REGISTERED_FLAGS_START.
// Some Match Call entries (like those for gym leaders, Wally, and all non-trainer NPCs like Prof. Birch)
// have their own separate flag that needs to be set to be enabled; see src/pokenav_match_call_data.c
#define TRAINER_REGISTERED_FLAGS_START       0x15C
#define FLAG_REGISTERED_ROSE                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_ROSE)
#define FLAG_REGISTERED_ANDRES               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ANDRES)
#define FLAG_REGISTERED_DUSTY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_DUSTY)
#define FLAG_REGISTERED_LOLA                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_LOLA)
#define FLAG_REGISTERED_RICKY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_RICKY)
#define FLAG_REGISTERED_LILA_AND_ROY         (TRAINER_REGISTERED_FLAGS_START + REMATCH_LILA_AND_ROY)
#define FLAG_REGISTERED_CRISTIN              (TRAINER_REGISTERED_FLAGS_START + REMATCH_CRISTIN)
#define FLAG_REGISTERED_BROOKE               (TRAINER_REGISTERED_FLAGS_START + REMATCH_BROOKE)
#define FLAG_REGISTERED_WILTON               (TRAINER_REGISTERED_FLAGS_START + REMATCH_WILTON)
#define FLAG_REGISTERED_VALERIE              (TRAINER_REGISTERED_FLAGS_START + REMATCH_VALERIE)
#define FLAG_REGISTERED_CINDY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_CINDY)
#define FLAG_REGISTERED_THALIA               (TRAINER_REGISTERED_FLAGS_START + REMATCH_THALIA)
#define FLAG_REGISTERED_JESSICA              (TRAINER_REGISTERED_FLAGS_START + REMATCH_JESSICA)
#define FLAG_REGISTERED_WINSTON              (TRAINER_REGISTERED_FLAGS_START + REMATCH_WINSTON)
#define FLAG_REGISTERED_STEVE                (TRAINER_REGISTERED_FLAGS_START + REMATCH_STEVE)
#define FLAG_REGISTERED_TONY                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_TONY)
#define FLAG_REGISTERED_NOB                  (TRAINER_REGISTERED_FLAGS_START + REMATCH_NOB)
#define FLAG_REGISTERED_KOJI                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_KOJI)
#define FLAG_REGISTERED_FERNANDO             (TRAINER_REGISTERED_FLAGS_START + REMATCH_FERNANDO)
#define FLAG_REGISTERED_DALTON               (TRAINER_REGISTERED_FLAGS_START + REMATCH_DALTON)
#define FLAG_REGISTERED_BERNIE               (TRAINER_REGISTERED_FLAGS_START + REMATCH_BERNIE)
#define FLAG_REGISTERED_ETHAN                (TRAINER_REGISTERED_FLAGS_START + REMATCH_ETHAN)
#define FLAG_REGISTERED_JOHN_AND_JAY         (TRAINER_REGISTERED_FLAGS_START + REMATCH_JOHN_AND_JAY)
#define FLAG_REGISTERED_JEFFREY              (TRAINER_REGISTERED_FLAGS_START + REMATCH_JEFFREY)
#define FLAG_REGISTERED_CAMERON              (TRAINER_REGISTERED_FLAGS_START + REMATCH_CAMERON)
#define FLAG_REGISTERED_JACKI                (TRAINER_REGISTERED_FLAGS_START + REMATCH_JACKI)
#define FLAG_REGISTERED_WALTER               (TRAINER_REGISTERED_FLAGS_START + REMATCH_WALTER)
#define FLAG_REGISTERED_KAREN                (TRAINER_REGISTERED_FLAGS_START + REMATCH_KAREN)
#define FLAG_REGISTERED_JERRY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_JERRY)
#define FLAG_REGISTERED_ANNA_AND_MEG         (TRAINER_REGISTERED_FLAGS_START + REMATCH_ANNA_AND_MEG)
#define FLAG_REGISTERED_ISABEL               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ISABEL)
#define FLAG_REGISTERED_MIGUEL               (TRAINER_REGISTERED_FLAGS_START + REMATCH_MIGUEL)
#define FLAG_REGISTERED_TIMOTHY              (TRAINER_REGISTERED_FLAGS_START + REMATCH_TIMOTHY)
#define FLAG_REGISTERED_SHELBY               (TRAINER_REGISTERED_FLAGS_START + REMATCH_SHELBY)
#define FLAG_REGISTERED_CALVIN               (TRAINER_REGISTERED_FLAGS_START + REMATCH_CALVIN)
#define FLAG_REGISTERED_ELLIOT               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ELLIOT)
#define FLAG_REGISTERED_ISAIAH               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ISAIAH)
#define FLAG_REGISTERED_MARIA                (TRAINER_REGISTERED_FLAGS_START + REMATCH_MARIA)
#define FLAG_REGISTERED_ABIGAIL              (TRAINER_REGISTERED_FLAGS_START + REMATCH_ABIGAIL)
#define FLAG_REGISTERED_DYLAN                (TRAINER_REGISTERED_FLAGS_START + REMATCH_DYLAN)
#define FLAG_REGISTERED_KATELYN              (TRAINER_REGISTERED_FLAGS_START + REMATCH_KATELYN)
#define FLAG_REGISTERED_BENJAMIN             (TRAINER_REGISTERED_FLAGS_START + REMATCH_BENJAMIN)
#define FLAG_REGISTERED_PABLO                (TRAINER_REGISTERED_FLAGS_START + REMATCH_PABLO)
#define FLAG_REGISTERED_NICOLAS              (TRAINER_REGISTERED_FLAGS_START + REMATCH_NICOLAS)
#define FLAG_REGISTERED_ROBERT               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ROBERT)
#define FLAG_REGISTERED_LAO                  (TRAINER_REGISTERED_FLAGS_START + REMATCH_LAO)
#define FLAG_REGISTERED_CYNDY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_CYNDY)
#define FLAG_REGISTERED_MADELINE             (TRAINER_REGISTERED_FLAGS_START + REMATCH_MADELINE)
#define FLAG_REGISTERED_JENNY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_JENNY)
#define FLAG_REGISTERED_DIANA                (TRAINER_REGISTERED_FLAGS_START + REMATCH_DIANA)
#define FLAG_REGISTERED_AMY_AND_LIV          (TRAINER_REGISTERED_FLAGS_START + REMATCH_AMY_AND_LIV)
#define FLAG_REGISTERED_ERNEST               (TRAINER_REGISTERED_FLAGS_START + REMATCH_ERNEST)
#define FLAG_REGISTERED_CORY                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_CORY)
#define FLAG_REGISTERED_EDWIN                (TRAINER_REGISTERED_FLAGS_START + REMATCH_EDWIN)
#define FLAG_REGISTERED_LYDIA                (TRAINER_REGISTERED_FLAGS_START + REMATCH_LYDIA)
#define FLAG_REGISTERED_ISAAC                (TRAINER_REGISTERED_FLAGS_START + REMATCH_ISAAC)
#define FLAG_REGISTERED_GABRIELLE            (TRAINER_REGISTERED_FLAGS_START + REMATCH_GABRIELLE)
#define FLAG_REGISTERED_CATHERINE            (TRAINER_REGISTERED_FLAGS_START + REMATCH_CATHERINE)
#define FLAG_REGISTERED_JACKSON              (TRAINER_REGISTERED_FLAGS_START + REMATCH_JACKSON)
#define FLAG_REGISTERED_HALEY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_HALEY)
#define FLAG_REGISTERED_JAMES                (TRAINER_REGISTERED_FLAGS_START + REMATCH_JAMES)
#define FLAG_REGISTERED_TRENT                (TRAINER_REGISTERED_FLAGS_START + REMATCH_TRENT)
#define FLAG_REGISTERED_SAWYER               (TRAINER_REGISTERED_FLAGS_START + REMATCH_SAWYER)
#define FLAG_REGISTERED_KIRA_AND_DAN         (TRAINER_REGISTERED_FLAGS_START + REMATCH_KIRA_AND_DAN)
#define FLAG_REGISTERED_WALLY                (TRAINER_REGISTERED_FLAGS_START + REMATCH_WALLY_VR)
#define FLAG_REGISTERED_ROXANNE              (TRAINER_REGISTERED_FLAGS_START + REMATCH_ROXANNE)
#define FLAG_REGISTERED_BRAWLY               (TRAINER_REGISTERED_FLAGS_START + REMATCH_BRAWLY)
#define FLAG_REGISTERED_WATTSON              (TRAINER_REGISTERED_FLAGS_START + REMATCH_WATTSON)
#define FLAG_REGISTERED_FLANNERY             (TRAINER_REGISTERED_FLAGS_START + REMATCH_FLANNERY)
#define FLAG_REGISTERED_NORMAN               (TRAINER_REGISTERED_FLAGS_START + REMATCH_NORMAN)
#define FLAG_REGISTERED_WINONA               (TRAINER_REGISTERED_FLAGS_START + REMATCH_WINONA)
#define FLAG_REGISTERED_TATE_AND_LIZA        (TRAINER_REGISTERED_FLAGS_START + REMATCH_TATE_AND_LIZA)
#define FLAG_REGISTERED_JUAN                 (TRAINER_REGISTERED_FLAGS_START + REMATCH_JUAN)
#define FLAG_REGISTERED_SIDNEY               (TRAINER_REGISTERED_FLAGS_START + REMATCH_SIDNEY)
#define FLAG_REGISTERED_PHOEBE               (TRAINER_REGISTERED_FLAGS_START + REMATCH_PHOEBE)
#define FLAG_REGISTERED_GLACIA               (TRAINER_REGISTERED_FLAGS_START + REMATCH_GLACIA)
#define FLAG_REGISTERED_DRAKE                (TRAINER_REGISTERED_FLAGS_START + REMATCH_DRAKE)
#define FLAG_REGISTERED_WALLACE              (TRAINER_REGISTERED_FLAGS_START + REMATCH_WALLACE)

#define FLAG_JADE_ITEM_7 0x1AA // Project Jade (G3-i, placements apply): Peat Block on Route 123, found
#define FLAG_JADE_ITEM_8 0x1AB // Project Jade (G3-i, placements apply): Peat Block on Route 120, found

#define FLAG_DEFEATED_DEOXYS                 0x1AC
#define FLAG_BATTLED_DEOXYS                  0x1AD
#define FLAG_SHOWN_EON_TICKET                0x1AE
#define FLAG_SHOWN_AURORA_TICKET             0x1AF
#define FLAG_SHOWN_OLD_SEA_MAP               0x1B0
#define FLAG_MOVE_TUTOR_TAUGHT_SWAGGER       0x1B1
#define FLAG_MOVE_TUTOR_TAUGHT_ROLLOUT       0x1B2
#define FLAG_MOVE_TUTOR_TAUGHT_FURY_CUTTER   0x1B3
#define FLAG_MOVE_TUTOR_TAUGHT_MIMIC         0x1B4
#define FLAG_MOVE_TUTOR_TAUGHT_METRONOME     0x1B5
#define FLAG_MOVE_TUTOR_TAUGHT_SLEEP_TALK    0x1B6
#define FLAG_MOVE_TUTOR_TAUGHT_SUBSTITUTE    0x1B7
#define FLAG_MOVE_TUTOR_TAUGHT_DYNAMICPUNCH  0x1B8
#define FLAG_MOVE_TUTOR_TAUGHT_DOUBLE_EDGE   0x1B9
#define FLAG_MOVE_TUTOR_TAUGHT_EXPLOSION     0x1BA
#define FLAG_DEFEATED_REGIROCK               0x1BB
#define FLAG_DEFEATED_REGICE                 0x1BC
#define FLAG_DEFEATED_REGISTEEL              0x1BD
#define FLAG_DEFEATED_KYOGRE                 0x1BE
#define FLAG_DEFEATED_GROUDON                0x1BF
#define FLAG_DEFEATED_RAYQUAZA               0x1C0
#define FLAG_DEFEATED_VOLTORB_1_NEW_MAUVILLE 0x1C1
#define FLAG_DEFEATED_VOLTORB_2_NEW_MAUVILLE 0x1C2
#define FLAG_DEFEATED_VOLTORB_3_NEW_MAUVILLE 0x1C3
#define FLAG_DEFEATED_ELECTRODE_1_AQUA_HIDEOUT 0x1C4
#define FLAG_DEFEATED_ELECTRODE_2_AQUA_HIDEOUT 0x1C5
#define FLAG_DEFEATED_SUDOWOODO              0x1C6
#define FLAG_DEFEATED_MEW                    0x1C7
#define FLAG_DEFEATED_LATIAS_OR_LATIOS       0x1C8
#define FLAG_CAUGHT_LATIAS_OR_LATIOS         0x1C9
#define FLAG_CAUGHT_MEW                      0x1CA
#define FLAG_MET_SCOTT_AFTER_OBTAINING_STONE_BADGE 0x1CB
#define FLAG_MET_SCOTT_IN_VERDANTURF         0x1CC
#define FLAG_MET_SCOTT_IN_FALLARBOR          0x1CD
#define FLAG_MET_SCOTT_IN_LILYCOVE           0x1CE
#define FLAG_MET_SCOTT_IN_EVERGRANDE         0x1CF
#define FLAG_MET_SCOTT_ON_SS_TIDAL           0x1D0
#define FLAG_SCOTT_GIVES_BATTLE_POINTS       0x1D1
#define FLAG_COLLECTED_ALL_GOLD_SYMBOLS      0x1D2
#define FLAG_ENABLE_ROXANNE_MATCH_CALL       0x1D3
#define FLAG_ENABLE_BRAWLY_MATCH_CALL        0x1D4
#define FLAG_ENABLE_WATTSON_MATCH_CALL       0x1D5
#define FLAG_ENABLE_FLANNERY_MATCH_CALL      0x1D6
#define FLAG_ENABLE_WINONA_MATCH_CALL        0x1D7
#define FLAG_ENABLE_TATE_AND_LIZA_MATCH_CALL 0x1D8
#define FLAG_ENABLE_JUAN_MATCH_CALL          0x1D9

#define FLAG_JADE_ITEM_9 0x1DA // Project Jade (G3-i, placements apply): Razor Claw on Route 120, found

#define FLAG_SHOWN_MYSTIC_TICKET             0x1DB
#define FLAG_DEFEATED_HO_OH                  0x1DC
#define FLAG_DEFEATED_LUGIA                  0x1DD

#define FLAG_JADE_ITEM_10 0x1DE // Project Jade (G3-i, placements apply): Razor Claw on Jagged Pass, found
#define FLAG_JADE_ITEM_11 0x1DF // Project Jade (G3-i, placements apply): Razor Fang on Route 111, found
#define FLAG_JADE_ITEM_12 0x1E0 // Project Jade (G3-i, placements apply): Razor Fang on Route 112, found
#define FLAG_JADE_ITEM_13 0x1E1 // Project Jade (G3-i, placements apply): Metal Coat on Route 113, found
#define FLAG_JADE_ITEM_14 0x1E2 // Project Jade (G3-i, placements apply): Shiny Stone on Route 114, found
#define FLAG_JADE_ITEM_15 0x1E3 // Project Jade (G3-i, placements apply): Shiny Stone on Route 121, found

// Mystery Gift Flags (Unknown)
#define FLAG_MYSTERY_GIFT_DONE               0x1E4
#define FLAG_MYSTERY_GIFT_1                  0x1E5
#define FLAG_MYSTERY_GIFT_2                  0x1E6
#define FLAG_MYSTERY_GIFT_3                  0x1E7
#define FLAG_MYSTERY_GIFT_4                  0x1E8
#define FLAG_MYSTERY_GIFT_5                  0x1E9
#define FLAG_MYSTERY_GIFT_6                  0x1EA
#define FLAG_MYSTERY_GIFT_7                  0x1EB
#define FLAG_MYSTERY_GIFT_8                  0x1EC
#define FLAG_MYSTERY_GIFT_9                  0x1ED
#define FLAG_MYSTERY_GIFT_10                 0x1EE
#define FLAG_MYSTERY_GIFT_11                 0x1EF
#define FLAG_MYSTERY_GIFT_12                 0x1F0
#define FLAG_MYSTERY_GIFT_13                 0x1F1
#define FLAG_MYSTERY_GIFT_14                 0x1F2
#define FLAG_MYSTERY_GIFT_15                 0x1F3

// Hidden Items
#define FLAG_HIDDEN_ITEMS_START                                                         0x1F4
#define FLAG_HIDDEN_ITEM_LAVARIDGE_TOWN_ICE_HEAL             (FLAG_HIDDEN_ITEMS_START + 0x00)
#define FLAG_HIDDEN_ITEM_TRICK_HOUSE_NUGGET                  (FLAG_HIDDEN_ITEMS_START + 0x01)
#define FLAG_HIDDEN_ITEM_ROUTE_111_STARDUST                  (FLAG_HIDDEN_ITEMS_START + 0x02)
#define FLAG_HIDDEN_ITEM_ROUTE_113_ETHER                     (FLAG_HIDDEN_ITEMS_START + 0x03)
#define FLAG_HIDDEN_ITEM_ROUTE_114_CARBOS                    (FLAG_HIDDEN_ITEMS_START + 0x04)
#define FLAG_HIDDEN_ITEM_ROUTE_119_CALCIUM                   (FLAG_HIDDEN_ITEMS_START + 0x05)
#define FLAG_HIDDEN_ITEM_ROUTE_119_ULTRA_BALL                (FLAG_HIDDEN_ITEMS_START + 0x06)
#define FLAG_HIDDEN_ITEM_ROUTE_123_SUPER_REPEL               (FLAG_HIDDEN_ITEMS_START + 0x07)
#define FLAG_HIDDEN_ITEM_UNDERWATER_124_CARBOS               (FLAG_HIDDEN_ITEMS_START + 0x08)
#define FLAG_HIDDEN_ITEM_UNDERWATER_124_GREEN_SHARD          (FLAG_HIDDEN_ITEMS_START + 0x09)
#define FLAG_HIDDEN_ITEM_UNDERWATER_124_PEARL                (FLAG_HIDDEN_ITEMS_START + 0x0A)
#define FLAG_HIDDEN_ITEM_UNDERWATER_124_BIG_PEARL            (FLAG_HIDDEN_ITEMS_START + 0x0B)
#define FLAG_HIDDEN_ITEM_UNDERWATER_126_BLUE_SHARD           (FLAG_HIDDEN_ITEMS_START + 0x0C)
#define FLAG_HIDDEN_ITEM_UNDERWATER_124_HEART_SCALE_1        (FLAG_HIDDEN_ITEMS_START + 0x0D)
#define FLAG_HIDDEN_ITEM_UNDERWATER_126_HEART_SCALE          (FLAG_HIDDEN_ITEMS_START + 0x0E)
#define FLAG_HIDDEN_ITEM_UNDERWATER_126_ULTRA_BALL           (FLAG_HIDDEN_ITEMS_START + 0x0F)
#define FLAG_HIDDEN_ITEM_UNDERWATER_126_STARDUST             (FLAG_HIDDEN_ITEMS_START + 0x10)
#define FLAG_HIDDEN_ITEM_UNDERWATER_126_PEARL                (FLAG_HIDDEN_ITEMS_START + 0x11)
#define FLAG_HIDDEN_ITEM_UNDERWATER_126_YELLOW_SHARD         (FLAG_HIDDEN_ITEMS_START + 0x12)
#define FLAG_HIDDEN_ITEM_UNDERWATER_126_IRON                 (FLAG_HIDDEN_ITEMS_START + 0x13)
#define FLAG_HIDDEN_ITEM_UNDERWATER_126_BIG_PEARL            (FLAG_HIDDEN_ITEMS_START + 0x14)
#define FLAG_HIDDEN_ITEM_UNDERWATER_127_STAR_PIECE           (FLAG_HIDDEN_ITEMS_START + 0x15)
#define FLAG_HIDDEN_ITEM_UNDERWATER_127_HP_UP                (FLAG_HIDDEN_ITEMS_START + 0x16)
#define FLAG_HIDDEN_ITEM_UNDERWATER_127_HEART_SCALE          (FLAG_HIDDEN_ITEMS_START + 0x17)
#define FLAG_HIDDEN_ITEM_UNDERWATER_127_RED_SHARD            (FLAG_HIDDEN_ITEMS_START + 0x18)
#define FLAG_HIDDEN_ITEM_UNDERWATER_128_PROTEIN              (FLAG_HIDDEN_ITEMS_START + 0x19)
#define FLAG_HIDDEN_ITEM_UNDERWATER_128_PEARL                (FLAG_HIDDEN_ITEMS_START + 0x1A)
#define FLAG_HIDDEN_ITEM_LILYCOVE_CITY_HEART_SCALE           (FLAG_HIDDEN_ITEMS_START + 0x1B)
#define FLAG_HIDDEN_ITEM_FALLARBOR_TOWN_NUGGET               (FLAG_HIDDEN_ITEMS_START + 0x1C)
#define FLAG_HIDDEN_ITEM_MT_PYRE_EXTERIOR_ULTRA_BALL         (FLAG_HIDDEN_ITEMS_START + 0x1D)
#define FLAG_HIDDEN_ITEM_ROUTE_113_TM_DOUBLE_TEAM            (FLAG_HIDDEN_ITEMS_START + 0x1E)
#define FLAG_HIDDEN_ITEM_ABANDONED_SHIP_RM_1_KEY             (FLAG_HIDDEN_ITEMS_START + 0x1F)
#define FLAG_HIDDEN_ITEM_ABANDONED_SHIP_RM_2_KEY             (FLAG_HIDDEN_ITEMS_START + 0x20)
#define FLAG_HIDDEN_ITEM_ABANDONED_SHIP_RM_4_KEY             (FLAG_HIDDEN_ITEMS_START + 0x21)
#define FLAG_HIDDEN_ITEM_ABANDONED_SHIP_RM_6_KEY             (FLAG_HIDDEN_ITEMS_START + 0x22)
#define FLAG_HIDDEN_ITEM_SS_TIDAL_LOWER_DECK_LEFTOVERS       (FLAG_HIDDEN_ITEMS_START + 0x23)
#define FLAG_HIDDEN_ITEM_UNDERWATER_124_CALCIUM              (FLAG_HIDDEN_ITEMS_START + 0x24)
#define FLAG_HIDDEN_ITEM_ROUTE_104_POTION                    (FLAG_HIDDEN_ITEMS_START + 0x25)
#define FLAG_HIDDEN_ITEM_UNDERWATER_124_HEART_SCALE_2        (FLAG_HIDDEN_ITEMS_START + 0x26)
#define FLAG_HIDDEN_ITEM_ROUTE_121_HP_UP                     (FLAG_HIDDEN_ITEMS_START + 0x27)
#define FLAG_HIDDEN_ITEM_ROUTE_121_NUGGET                    (FLAG_HIDDEN_ITEMS_START + 0x28)
#define FLAG_HIDDEN_ITEM_ROUTE_123_REVIVE                    (FLAG_HIDDEN_ITEMS_START + 0x29)
#define FLAG_HIDDEN_ITEM_ROUTE_114_REVIVE                    (FLAG_HIDDEN_ITEMS_START + 0x2A)
#define FLAG_HIDDEN_ITEM_LILYCOVE_CITY_PP_UP                 (FLAG_HIDDEN_ITEMS_START + 0x2B)
#define FLAG_HIDDEN_ITEM_ROUTE_104_SUPER_POTION              (FLAG_HIDDEN_ITEMS_START + 0x2C)
#define FLAG_HIDDEN_ITEM_ROUTE_116_SUPER_POTION              (FLAG_HIDDEN_ITEMS_START + 0x2D)
#define FLAG_HIDDEN_ITEM_ROUTE_106_STARDUST                  (FLAG_HIDDEN_ITEMS_START + 0x2E)
#define FLAG_HIDDEN_ITEM_ROUTE_106_HEART_SCALE               (FLAG_HIDDEN_ITEMS_START + 0x2F)
#define FLAG_HIDDEN_ITEM_GRANITE_CAVE_B2F_EVERSTONE_1        (FLAG_HIDDEN_ITEMS_START + 0x30)
#define FLAG_HIDDEN_ITEM_GRANITE_CAVE_B2F_EVERSTONE_2        (FLAG_HIDDEN_ITEMS_START + 0x31)
#define FLAG_HIDDEN_ITEM_ROUTE_109_REVIVE                    (FLAG_HIDDEN_ITEMS_START + 0x32)
#define FLAG_HIDDEN_ITEM_ROUTE_109_GREAT_BALL                (FLAG_HIDDEN_ITEMS_START + 0x33)
#define FLAG_HIDDEN_ITEM_ROUTE_109_HEART_SCALE_1             (FLAG_HIDDEN_ITEMS_START + 0x34)
#define FLAG_HIDDEN_ITEM_ROUTE_110_GREAT_BALL                (FLAG_HIDDEN_ITEMS_START + 0x35)
#define FLAG_HIDDEN_ITEM_ROUTE_110_REVIVE                    (FLAG_HIDDEN_ITEMS_START + 0x36)
#define FLAG_HIDDEN_ITEM_ROUTE_110_FULL_HEAL                 (FLAG_HIDDEN_ITEMS_START + 0x37)
#define FLAG_HIDDEN_ITEM_ROUTE_111_PROTEIN                   (FLAG_HIDDEN_ITEMS_START + 0x38)
#define FLAG_HIDDEN_ITEM_ROUTE_111_RARE_CANDY                (FLAG_HIDDEN_ITEMS_START + 0x39)
#define FLAG_HIDDEN_ITEM_PETALBURG_WOODS_POTION              (FLAG_HIDDEN_ITEMS_START + 0x3A)
#define FLAG_HIDDEN_ITEM_PETALBURG_WOODS_TINY_MUSHROOM_1     (FLAG_HIDDEN_ITEMS_START + 0x3B)
#define FLAG_HIDDEN_ITEM_PETALBURG_WOODS_TINY_MUSHROOM_2     (FLAG_HIDDEN_ITEMS_START + 0x3C)
#define FLAG_HIDDEN_ITEM_PETALBURG_WOODS_POKE_BALL           (FLAG_HIDDEN_ITEMS_START + 0x3D)
#define FLAG_HIDDEN_ITEM_ROUTE_104_POKE_BALL                 (FLAG_HIDDEN_ITEMS_START + 0x3E)
#define FLAG_HIDDEN_ITEM_ROUTE_106_POKE_BALL                 (FLAG_HIDDEN_ITEMS_START + 0x3F)
#define FLAG_HIDDEN_ITEM_ROUTE_109_ETHER                     (FLAG_HIDDEN_ITEMS_START + 0x40)
#define FLAG_HIDDEN_ITEM_ROUTE_110_POKE_BALL                 (FLAG_HIDDEN_ITEMS_START + 0x41)
#define FLAG_HIDDEN_ITEM_ROUTE_118_HEART_SCALE               (FLAG_HIDDEN_ITEMS_START + 0x42)
#define FLAG_HIDDEN_ITEM_ROUTE_118_IRON                      (FLAG_HIDDEN_ITEMS_START + 0x43)
#define FLAG_HIDDEN_ITEM_ROUTE_119_FULL_HEAL                 (FLAG_HIDDEN_ITEMS_START + 0x44)
#define FLAG_HIDDEN_ITEM_ROUTE_120_RARE_CANDY_2              (FLAG_HIDDEN_ITEMS_START + 0x45)
#define FLAG_HIDDEN_ITEM_ROUTE_120_ZINC                      (FLAG_HIDDEN_ITEMS_START + 0x46)
#define FLAG_HIDDEN_ITEM_ROUTE_120_RARE_CANDY_1              (FLAG_HIDDEN_ITEMS_START + 0x47)
#define FLAG_HIDDEN_ITEM_ROUTE_117_REPEL                     (FLAG_HIDDEN_ITEMS_START + 0x48)
#define FLAG_HIDDEN_ITEM_ROUTE_121_FULL_HEAL                 (FLAG_HIDDEN_ITEMS_START + 0x49)
#define FLAG_HIDDEN_ITEM_ROUTE_123_HYPER_POTION              (FLAG_HIDDEN_ITEMS_START + 0x4A)
#define FLAG_HIDDEN_ITEM_LILYCOVE_CITY_POKE_BALL             (FLAG_HIDDEN_ITEMS_START + 0x4B)
#define FLAG_HIDDEN_ITEM_JAGGED_PASS_GREAT_BALL              (FLAG_HIDDEN_ITEMS_START + 0x4C)
#define FLAG_HIDDEN_ITEM_JAGGED_PASS_FULL_HEAL               (FLAG_HIDDEN_ITEMS_START + 0x4D)
#define FLAG_HIDDEN_ITEM_MT_PYRE_EXTERIOR_MAX_ETHER          (FLAG_HIDDEN_ITEMS_START + 0x4E)
#define FLAG_HIDDEN_ITEM_MT_PYRE_SUMMIT_ZINC                 (FLAG_HIDDEN_ITEMS_START + 0x4F)
#define FLAG_HIDDEN_ITEM_MT_PYRE_SUMMIT_RARE_CANDY           (FLAG_HIDDEN_ITEMS_START + 0x50)
#define FLAG_HIDDEN_ITEM_VICTORY_ROAD_1F_ULTRA_BALL          (FLAG_HIDDEN_ITEMS_START + 0x51)
#define FLAG_HIDDEN_ITEM_VICTORY_ROAD_B2F_ELIXIR             (FLAG_HIDDEN_ITEMS_START + 0x52)
#define FLAG_HIDDEN_ITEM_VICTORY_ROAD_B2F_MAX_REPEL          (FLAG_HIDDEN_ITEMS_START + 0x53)
#define FLAG_HIDDEN_ITEM_ROUTE_120_REVIVE                    (FLAG_HIDDEN_ITEMS_START + 0x54)
#define FLAG_HIDDEN_ITEM_ROUTE_104_ANTIDOTE                  (FLAG_HIDDEN_ITEMS_START + 0x55)
#define FLAG_HIDDEN_ITEM_ROUTE_108_RARE_CANDY                (FLAG_HIDDEN_ITEMS_START + 0x56)
#define FLAG_HIDDEN_ITEM_ROUTE_119_MAX_ETHER                 (FLAG_HIDDEN_ITEMS_START + 0x57)
#define FLAG_HIDDEN_ITEM_ROUTE_104_HEART_SCALE               (FLAG_HIDDEN_ITEMS_START + 0x58)
#define FLAG_HIDDEN_ITEM_ROUTE_105_HEART_SCALE               (FLAG_HIDDEN_ITEMS_START + 0x59)
#define FLAG_HIDDEN_ITEM_ROUTE_109_HEART_SCALE_2             (FLAG_HIDDEN_ITEMS_START + 0x5A)
#define FLAG_HIDDEN_ITEM_ROUTE_109_HEART_SCALE_3             (FLAG_HIDDEN_ITEMS_START + 0x5B)
#define FLAG_HIDDEN_ITEM_ROUTE_128_HEART_SCALE_1             (FLAG_HIDDEN_ITEMS_START + 0x5C)
#define FLAG_HIDDEN_ITEM_ROUTE_128_HEART_SCALE_2             (FLAG_HIDDEN_ITEMS_START + 0x5D)
#define FLAG_HIDDEN_ITEM_ROUTE_128_HEART_SCALE_3             (FLAG_HIDDEN_ITEMS_START + 0x5E)
#define FLAG_HIDDEN_ITEM_PETALBURG_CITY_RARE_CANDY           (FLAG_HIDDEN_ITEMS_START + 0x5F)
#define FLAG_HIDDEN_ITEM_ROUTE_116_BLACK_GLASSES             (FLAG_HIDDEN_ITEMS_START + 0x60)
#define FLAG_HIDDEN_ITEM_ROUTE_115_HEART_SCALE               (FLAG_HIDDEN_ITEMS_START + 0x61)
#define FLAG_HIDDEN_ITEM_ROUTE_113_NUGGET                    (FLAG_HIDDEN_ITEMS_START + 0x62)
#define FLAG_HIDDEN_ITEM_ROUTE_123_PP_UP                     (FLAG_HIDDEN_ITEMS_START + 0x63)
#define FLAG_HIDDEN_ITEM_ROUTE_121_MAX_REVIVE                (FLAG_HIDDEN_ITEMS_START + 0x64)
#define FLAG_HIDDEN_ITEM_ARTISAN_CAVE_B1F_CALCIUM            (FLAG_HIDDEN_ITEMS_START + 0x65)
#define FLAG_HIDDEN_ITEM_ARTISAN_CAVE_B1F_ZINC               (FLAG_HIDDEN_ITEMS_START + 0x66)
#define FLAG_HIDDEN_ITEM_ARTISAN_CAVE_B1F_PROTEIN            (FLAG_HIDDEN_ITEMS_START + 0x67)
#define FLAG_HIDDEN_ITEM_ARTISAN_CAVE_B1F_IRON               (FLAG_HIDDEN_ITEMS_START + 0x68)
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_SOUTH_EAST_FULL_RESTORE (FLAG_HIDDEN_ITEMS_START + 0x69)
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_NORTH_EAST_RARE_CANDY   (FLAG_HIDDEN_ITEMS_START + 0x6A)
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_NORTH_EAST_ZINC         (FLAG_HIDDEN_ITEMS_START + 0x6B)
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_SOUTH_EAST_PP_UP        (FLAG_HIDDEN_ITEMS_START + 0x6C)
#define FLAG_HIDDEN_ITEM_NAVEL_ROCK_TOP_SACRED_ASH           (FLAG_HIDDEN_ITEMS_START + 0x6D)
#define FLAG_HIDDEN_ITEM_ROUTE_123_RARE_CANDY                (FLAG_HIDDEN_ITEMS_START + 0x6E)
#define FLAG_HIDDEN_ITEM_ROUTE_105_BIG_PEARL                 (FLAG_HIDDEN_ITEMS_START + 0x6F)

#define FLAG_JADE_ITEM_16 0x264 // Project Jade (G3-i, placements apply): Dusk Stone on Granite Cave B 2F, found
#define FLAG_JADE_ITEM_17 0x265 // Project Jade (G3-i, placements apply): Dusk Stone on Mt Pyre Exterior, found
#define FLAG_JADE_ITEM_18 0x266 // Project Jade (G3-i, placements apply): Linking Cord on Granite Cave B 1F, found
#define FLAG_JADE_ITEM_19 0x267 // Project Jade (G3-i, placements apply): Protector on Rusturf Tunnel, found
#define FLAG_JADE_ITEM_20 0x268 // Project Jade (G3-i, placements apply): Electirizer on New Mauville Inside, found
#define FLAG_JADE_ITEM_21 0x269 // Project Jade (G3-i, placements apply): Magmarizer on Fiery Path, found
#define FLAG_JADE_ITEM_22 0x26A // Project Jade (G3-i, placements apply): Dubious Disc on Route 119 Weather Institute 2F, found
#define FLAG_JADE_ITEM_23 0x26B // Project Jade (G3-i, placements apply): Reaper Cloth on Mt Pyre 5F, found
#define FLAG_JADE_ITEM_24 0x26C // Project Jade (G3-i, placements apply): Reaper Cloth on Abandoned Ship Rooms B 1F, found
#define FLAG_JADE_ITEM_25 0x26D // Project Jade (G3-i, placements apply): Deep Sea Scale on Abandoned Ship Hidden Floor Rooms, found
#define FLAG_JADE_ITEM_26 0x26E // Project Jade (G3-i, placements apply): Deep Sea Scale on Seafloor Cavern Room 1, found
#define FLAG_JADE_ITEM_27 0x26F // Project Jade (G3-i, placements apply): Deep Sea Tooth on Route 108, found
#define FLAG_JADE_ITEM_28 0x270 // Project Jade (G3-i, placements apply): Prism Scale on Route 119, found
#define FLAG_JADE_ITEM_29 0x271 // Project Jade (G3-i, placements apply): Oval Stone on Route 106, found
#define FLAG_JADE_ITEM_30 0x272 // Project Jade (G3-i, placements apply): Upgrade on Route 110, found
#define FLAG_JADE_ITEM_31 0x273 // Project Jade (G3-i, placements apply): Thunder Stone on Route 118, found
#define FLAG_JADE_ITEM_32 0x274 // Project Jade (G3-i, placements apply): Water Stone on Route 105, found
#define FLAG_JADE_ITEM_33 0x275 // Project Jade (G3-i, placements apply): Leaf Stone on Safari Zone Northwest, found
#define FLAG_JADE_ITEM_34 0x276 // Project Jade (G3-i, placements apply): Dawn Stone on Route 115, found
#define FLAG_JADE_ITEM_35 0x277 // Project Jade (G3-i, placements apply): Fire Stone on Route 111, found
#define FLAG_JADE_ITEM_36 0x278 // Project Jade (G3-i, placements apply): Dragon Scale on Meteor Falls 1F 1R, found
#define FLAG_JADE_ITEM_37 0x279 // Project Jade (G3-i, placements apply): Dragon Scale on Meteor Falls 1F 2R, found
#define FLAG_JADE_ITEM_38 0x27A // Project Jade (G3-i, placements apply): Ice Stone on Shoal Cave Low Tide Ice Room, found
#define FLAG_JADE_ITEM_39 0x27B // Project Jade (G3-i, placements apply): Protector on Route 114, found
#define FLAG_JADE_ITEM_40 0x27C // Project Jade (G3-i, placements apply): Magmarizer on Mt Chimney, found
#define FLAG_JADE_ITEM_41 0x27D // Project Jade (G3-i, placements apply): TM053 on Meteor Falls B 1F 1R, found
#define FLAG_JADE_NO_CATCHING 0x27E // Project Jade (G12): WE_FLAG_NO_CATCHING; set by scripts for a wild battle that can't be caught (rogue chase, Riki's training Pokémon)
#define FLAG_JADE_NO_WHITEOUT 0x27F // Project Jade (G12): B_FLAG_NO_WHITEOUT; set by scripts for a trainer battle that can't be lost for real (Riki's trial)
#define FLAG_JADE_RIKI_MET 0x280 // Project Jade (G12): Riki (Route 106 coast house) has explained his training
#define FLAG_JADE_RIKI_LOST 0x281 // Project Jade (G12): the player lost Riki's trial (his IV service costs money until FLAG_JADE_CHAMPION_ONCE)
#define FLAG_JADE_RIKI_CONGRATS 0x282 // Project Jade (G12): Riki congratulated the player on becoming champion after a lost trial
#define FLAG_JADE_RIKI_MONS_HIDE 0x283 // Project Jade (G12): Riki's six training Pokémon are hidden (until the trial is fought); set on map load
#define FLAG_JADE_VISITED_ROUTE101  0x284 // Project Jade (G13): Route 101 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE102  0x285 // Project Jade (G13): Route 102 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE103  0x286 // Project Jade (G13): Route 103 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE104  0x287 // Project Jade (G13): Route 104 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE105  0x288 // Project Jade (G13): Route 105 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE106  0x289 // Project Jade (G13): Route 106 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE107  0x28A // Project Jade (G13): Route 107 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE108  0x28B // Project Jade (G13): Route 108 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE109  0x28C // Project Jade (G13): Route 109 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE110  0x28D // Project Jade (G13): Route 110 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE111  0x28E // Project Jade (G13): Route 111 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE112  0x28F // Project Jade (G13): Route 112 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE113  0x290 // Project Jade (G13): Route 113 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE114  0x291 // Project Jade (G13): Route 114 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE115  0x292 // Project Jade (G13): Route 115 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE116  0x293 // Project Jade (G13): Route 116 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE117  0x294 // Project Jade (G13): Route 117 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE118  0x295 // Project Jade (G13): Route 118 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE119  0x296 // Project Jade (G13): Route 119 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE120  0x297 // Project Jade (G13): Route 120 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE121  0x298 // Project Jade (G13): Route 121 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE122  0x299 // Project Jade (G13): Route 122 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE123  0x29A // Project Jade (G13): Route 123 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE124  0x29B // Project Jade (G13): Route 124 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE125  0x29C // Project Jade (G13): Route 125 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE126  0x29D // Project Jade (G13): Route 126 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE127  0x29E // Project Jade (G13): Route 127 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE128  0x29F // Project Jade (G13): Route 128 visited, the soaring map may land there
#define FLAG_JADE_GIFT_LINKING_CORD 0x2A0 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_KINGS_ROCK 0x2A1 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_DUBIOUS_DISC 0x2A2 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_UPGRADE 0x2A3 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_METAL_COAT 0x2A4 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_DEEP_SEA_TOOTH 0x2A5 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_OVAL_STONE 0x2A6 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_SUN_STONE 0x2A7 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_DAWN_STONE 0x2A8 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_MOON_STONE 0x2A9 // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_ELECTIRIZER 0x2AA // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_ICE_STONE 0x2AB // Project Jade (G3-j): evolution item gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_TM_DRAINING_KISS 0x2AC // Project Jade (G6-b): Fairy TM gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_GIFT_TM_PLAY_ROUGH    0x2AD // Project Jade (G6-b): Fairy TM gift, data/scripts/jade_gifts.inc
#define FLAG_JADE_CHAMPION 0x2AE // Project Jade (G11): holds the champion title now
#define FLAG_JADE_CHAMPION_ONCE 0x2AF // Project Jade (G11): has held the title at least once
#define FLAG_JADE_LEAGUE_PENDING 0x2B0 // Project Jade (G11): the League called: a challenger is waiting
#define FLAG_JADE_CHAMPION_FIXED 0x2B1 // Project Jade (G11): the next champion is VAR_JADE_CHAMPION (the one who beat the player)
#define FLAG_JADE_DEFENDING 0x2B2 // Project Jade (G11): a title defence is under way
#define FLAG_ENABLE_LEAGUE_MATCH_CALL 0x2B3 // Project Jade (G11): the Pokemon League is a PokeNav contact
#define FLAG_JADE_VISITED_ROUTE129  0x2B4 // Project Jade (G13): Route 129 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE130  0x2B5 // Project Jade (G13): Route 130 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE131  0x2B6 // Project Jade (G13): Route 131 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE132  0x2B7 // Project Jade (G13): Route 132 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE133  0x2B8 // Project Jade (G13): Route 133 visited, the soaring map may land there
#define FLAG_JADE_VISITED_ROUTE134  0x2B9 // Project Jade (G13): Route 134 visited, the soaring map may land there
#define FLAG_JADE_LATI_CHOSEN        0x2BA // Project Jade (G13): the player chose their Latios/Latias on Southern Island
#define FLAG_JADE_LATI_SCENE         0x2BB // Project Jade (G13): carried to Southern Island by the Latis, choice not made yet

// Event Flags
#define FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG                      0x2BC
#define FLAG_HIDE_APPRENTICE                                        0x2BD
#define FLAG_HIDE_POKEMON_CENTER_2F_MYSTERY_GIFT_MAN                0x2BE
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_1               0x2C7
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_2               0x2C8
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_3               0x2C9
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_4               0x2CA
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_5               0x2CB
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_6               0x2CC
#define FLAG_HIDE_SAFARI_ZONE_SOUTH_CONSTRUCTION_WORKERS            0x2CD
#define FLAG_HIDE_MEW                                               0x2CE
#define FLAG_HIDE_ROUTE_104_RIVAL                                   0x2CF
#define FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE                  0x2D0
#define FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH                  0x2D1
#define FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM          0x2D2
#define FLAG_HIDE_ROUTE_103_RIVAL                                   0x2D3
#define FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE                    0x2D4
#define FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT                        0x2D5
#define FLAG_HIDE_PETALBURG_CITY_WALLY                              0x2D6
#define FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_INVISIBLE_NINJA_BOY   0x2D7
#define FLAG_HIDE_PETALBURG_CITY_WALLYS_MOM                         0x2D8

#define FLAG_HIDE_JADE_LATIS                                        0x2D9 // Project Jade (G13): hides the Lati scene objects (Route 118, Southern Island); maps set it on transition

#define FLAG_HIDE_LILYCOVE_FAN_CLUB_INTERVIEWER                     0x2DA
#define FLAG_HIDE_RUSTBORO_CITY_AQUA_GRUNT                          0x2DB
#define FLAG_HIDE_RUSTBORO_CITY_DEVON_EMPLOYEE_1                    0x2DC
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE_ASLEEP              0x2DD
#define FLAG_HIDE_PLAYERS_HOUSE_DAD                                 0x2DE
#define FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING      0x2DF
#define FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING          0x2E0
#define FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_MAGMA_NOTE             0x2E1
#define FLAG_HIDE_ROUTE_104_MR_BRINEY                               0x2E2
#define FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY                           0x2E3
#define FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN                            0x2E4
#define FLAG_HIDE_ROUTE_109_MR_BRINEY                               0x2E5
#define FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT                          0x2E6
#define FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN                       0x2E7
#define FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT                          0x2E8
#define FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_BRENDAN            0x2E9
#define FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MAY                    0x2EA
#define FLAG_HIDE_SAFARI_ZONE_SOUTH_EAST_EXPANSION                  0x2EB
#define FLAG_HIDE_LILYCOVE_HARBOR_EVENT_TICKET_TAKER                0x2EC
#define FLAG_HIDE_SLATEPORT_CITY_SCOTT                              0x2ED
#define FLAG_HIDE_ROUTE_101_ZIGZAGOON                               0x2EE
#define FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY                           0x2EF
#define FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE                       0x2F0
#define FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_STEVEN              0x2F1
#define FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1          0x2F2
#define FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2          0x2F3
#define FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_TEAM_MAGMA          0x2F4
#define FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_BEDROOM_MOM               0x2F5
#define FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM                0x2F6
#define FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM                    0x2F7
#define FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM      0x2F8
#define FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK              0x2F9
#define FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK                  0x2FA
#define FLAG_HIDE_DEOXYS                                            0x2FB
#define FLAG_HIDE_BIRTH_ISLAND_DEOXYS_TRIANGLE                      0x2FC
#define FLAG_HIDE_MAUVILLE_CITY_SCOTT                               0x2FD
#define FLAG_HIDE_VERDANTURF_TOWN_SCOTT                             0x2FE
#define FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT                  0x2FF
#define FLAG_HIDE_ROUTE_111_VICTOR_WINSTRATE                        0x300
#define FLAG_HIDE_ROUTE_111_VICTORIA_WINSTRATE                      0x301
#define FLAG_HIDE_ROUTE_111_VIVI_WINSTRATE                          0x302
#define FLAG_HIDE_ROUTE_111_VICKY_WINSTRATE                         0x303
#define FLAG_HIDE_PETALBURG_GYM_NORMAN                              0x304
#define FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA                           0x305
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_CONTEST_ATTENDANT_1         0x306
#define FLAG_HIDE_LILYCOVE_MUSEUM_CURATOR                           0x307
#define FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_1                          0x308
#define FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_2                          0x309
#define FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_3                          0x30A
#define FLAG_HIDE_LILYCOVE_MUSEUM_PATRON_4                          0x30B
#define FLAG_HIDE_LILYCOVE_MUSEUM_TOURISTS                          0x30C
#define FLAG_HIDE_PETALBURG_GYM_GREETER                             0x30D
#define FLAG_HIDE_MARINE_CAVE_KYOGRE                                0x30E
#define FLAG_HIDE_TERRA_CAVE_GROUDON                                0x30F
#define FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM          0x310
#define FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM              0x311
#define FLAG_HIDE_ROUTE_119_SCOTT                                   0x312
#define FLAG_HIDE_LILYCOVE_MOTEL_SCOTT                              0x313
#define FLAG_HIDE_MOSSDEEP_CITY_SCOTT                               0x314
#define FLAG_HIDE_FANCLUB_OLD_LADY                                  0x315
#define FLAG_HIDE_FANCLUB_BOY                                       0x316
#define FLAG_HIDE_FANCLUB_LITTLE_BOY                                0x317
#define FLAG_HIDE_FANCLUB_LADY                                      0x318
#define FLAG_HIDE_EVER_GRANDE_POKEMON_CENTER_1F_SCOTT               0x319
#define FLAG_HIDE_LITTLEROOT_TOWN_RIVAL                             0x31A
#define FLAG_HIDE_LITTLEROOT_TOWN_BIRCH                             0x31B
#define FLAG_HIDE_ROUTE_111_GABBY_AND_TY_1                          0x31C
#define FLAG_HIDE_ROUTE_118_GABBY_AND_TY_1                          0x31D
#define FLAG_HIDE_ROUTE_120_GABBY_AND_TY_1                          0x31E
#define FLAG_HIDE_ROUTE_111_GABBY_AND_TY_2                          0x31F
#define FLAG_HIDE_LUGIA                                             0x320
#define FLAG_HIDE_HO_OH                                             0x321
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_REPORTER                    0x322
#define FLAG_HIDE_SLATEPORT_CITY_CONTEST_REPORTER                   0x323
#define FLAG_HIDE_MAUVILLE_CITY_WALLY                               0x324
#define FLAG_HIDE_MAUVILLE_CITY_WALLYS_UNCLE                        0x325
#define FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY                0x326
#define FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND                   0x327
#define FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDAS_BOYFRIEND     0x328
#define FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE         0x329
#define FLAG_HIDE_SS_TIDAL_CORRIDOR_SCOTT                           0x32A
#define FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_CYNDAQUIL     0x32B
#define FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_TOTODILE      0x32C
#define FLAG_HIDE_ROUTE_116_DROPPED_GLASSES_MAN                     0x32D
#define FLAG_HIDE_RUSTBORO_CITY_RIVAL                               0x32E
#define FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_SWABLU_DOLL     0x32F
#define FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE                           0x330
#define FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL       0x331
#define FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL           0x332
#define FLAG_HIDE_ROUTE_112_TEAM_MAGMA                              0x333
#define FLAG_HIDE_CAVE_OF_ORIGIN_B1F_WALLACE                        0x334
#define FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE         0x335
#define FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_2_BLOCKING_ENTRANCE         0x336
#define FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA                          0x337
#define FLAG_HIDE_PETALBURG_GYM_WALLYS_DAD                          0x338
#define FLAG_HIDE_LEGEND_MON_CAVE_OF_ORIGIN                         0x339 // Unused, leftover from R/S
#define FLAG_HIDE_SOOTOPOLIS_CITY_ARCHIE                            0x33A
#define FLAG_HIDE_SOOTOPOLIS_CITY_MAXIE                             0x33B
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_ARCHIE                     0x33C
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAXIE                      0x33D
#define FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD                         0x33E
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAGMA_GRUNTS               0x33F
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_BLEND_MASTER                0x340
#define FLAG_HIDE_GRANITE_CAVE_STEVEN                               0x341
#define FLAG_HIDE_ROUTE_128_STEVEN                                  0x342
#define FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY                       0x343
#define FLAG_HIDE_BATTLE_FRONTIER_RECEPTION_GATE_SCOTT              0x344
#define FLAG_HIDE_ROUTE_110_BIRCH                                   0x345
#define FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_CHIKORITA     0x346
#define FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1                             0x347
#define FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN                      0x348
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_CAPTAIN_STERN               0x349
#define FLAG_HIDE_BATTLE_FRONTIER_SUDOWOODO                         0x34A
#define FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY                      0x34B
#define FLAG_HIDE_RUSTBORO_CITY_SCIENTIST                           0x34C
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_AQUA_GRUNT                  0x34D
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_ARCHIE                      0x34E
#define FLAG_HIDE_JAGGED_PASS_MAGMA_GUARD                           0x34F
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_SUBMARINE_SHADOW            0x350
#define FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_PICHU_DOLL          0x351
#define FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON_ASLEEP                   0x352
#define FLAG_HIDE_ROUTE_119_RIVAL                                   0x353
#define FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS                         0x354
#define FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON                          0x355
#define FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS                         0x356
#define FLAG_HIDE_SKY_PILLAR_WALLACE                                0x357
#define FLAG_HIDE_MT_PYRE_SUMMIT_MAXIE                              0x358
#define FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS                              0x359
#define FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY                       0x35A
#define FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE                     0x35B
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_SS_TIDAL                    0x35C
#define FLAG_HIDE_LILYCOVE_HARBOR_SSTIDAL                           0x35D
#define FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_TEAM_MAGMA          0x35E
#define FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_STEVEN              0x35F
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_ALT_1           0x360
#define FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_ALT_2           0x361
#define FLAG_HIDE_PETALBURG_GYM_WALLY                               0x362
#define FLAG_UNKNOWN_0x363                                          0x363 // Set, however has no purpose.
#define FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN                           0x364
#define FLAG_HIDE_SLATEPORT_CITY_STERNS_SHIPYARD_MR_BRINEY          0x365
#define FLAG_HIDE_LANETTES_HOUSE_LANETTE                            0x366
#define FLAG_HIDE_FALLARBOR_POKEMON_CENTER_LANETTE                  0x367
#define FLAG_HIDE_TRICK_HOUSE_ENTRANCE_MAN                          0x368
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_BLEND_MASTER_REPLACEMENT    0x369
#define FLAG_HIDE_DESERT_UNDERPASS_FOSSIL                           0x36A
#define FLAG_HIDE_ROUTE_111_PLAYER_DESCENT                          0x36B
#define FLAG_HIDE_ROUTE_111_DESERT_FOSSIL                           0x36C
#define FLAG_HIDE_MT_CHIMNEY_TRAINERS                               0x36D
#define FLAG_HIDE_RUSTURF_TUNNEL_AQUA_GRUNT                         0x36E
#define FLAG_HIDE_RUSTURF_TUNNEL_BRINEY                             0x36F
#define FLAG_HIDE_RUSTURF_TUNNEL_PEEKO                              0x370
#define FLAG_HIDE_BRINEYS_HOUSE_PEEKO                               0x371
#define FLAG_HIDE_SLATEPORT_CITY_TEAM_AQUA                          0x372
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_AQUA_GRUNTS         0x373
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_AQUA_GRUNT_1     0x374
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_AQUA_GRUNT_2     0x375
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_ARCHIE           0x376
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_CAPTAIN_STERN    0x377
#define FLAG_HIDE_BATTLE_TOWER_OPPONENT                             0x378
#define FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL                  0x379
#define FLAG_HIDE_ROUTE_119_TEAM_AQUA                               0x37A
#define FLAG_HIDE_ROUTE_116_MR_BRINEY                               0x37B
#define FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS                      0x37C
#define FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS                      0x37D
#define FLAG_HIDE_ROUTE_116_WANDAS_BOYFRIEND                        0x37E
#define FLAG_HIDE_LILYCOVE_CONTEST_HALL_CONTEST_ATTENDANT_2         0x37F
#define FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_UNKNOWN_0x380          0x380
#define FLAG_HIDE_ROUTE_101_BIRCH                                   0x381
#define FLAG_HIDE_ROUTE_103_BIRCH                                   0x382
#define FLAG_HIDE_TRICK_HOUSE_END_MAN                               0x383
#define FLAG_HIDE_ROUTE_110_TEAM_AQUA                               0x384
#define FLAG_HIDE_ROUTE_118_GABBY_AND_TY_2                          0x385
#define FLAG_HIDE_ROUTE_120_GABBY_AND_TY_2                          0x386
#define FLAG_HIDE_ROUTE_111_GABBY_AND_TY_3                          0x387
#define FLAG_HIDE_ROUTE_118_GABBY_AND_TY_3                          0x388
#define FLAG_HIDE_SLATEPORT_CITY_HARBOR_PATRONS                     0x389
#define FLAG_HIDE_ROUTE_104_WHITE_HERB_FLORIST                      0x38A
#define FLAG_HIDE_FALLARBOR_AZURILL                                 0x38B
#define FLAG_HIDE_LILYCOVE_HARBOR_FERRY_ATTENDANT                   0x38C
#define FLAG_HIDE_LILYCOVE_HARBOR_FERRY_SAILOR                      0x38D
#define FLAG_HIDE_SOUTHERN_ISLAND_EON_STONE                         0x38E
#define FLAG_HIDE_SOUTHERN_ISLAND_UNCHOSEN_EON_DUO_MON              0x38F
#define FLAG_HIDE_MAUVILLE_CITY_WATTSON                             0x390
#define FLAG_HIDE_MAUVILLE_GYM_WATTSON                              0x391
#define FLAG_HIDE_ROUTE_121_TEAM_AQUA_GRUNTS                        0x392
#define FLAG_UNKNOWN_0x393                                          0x393 // Set, however has no purpose.
#define FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE                             0x394
#define FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA                          0x395
#define FLAG_HIDE_BATTLE_TOWER_REPORTER                             0x396
#define FLAG_HIDE_ROUTE_110_RIVAL                                   0x397
#define FLAG_HIDE_CHAMPIONS_ROOM_RIVAL                              0x398
#define FLAG_HIDE_CHAMPIONS_ROOM_BIRCH                              0x399
#define FLAG_HIDE_ROUTE_110_RIVAL_ON_BIKE                           0x39A
#define FLAG_HIDE_ROUTE_119_RIVAL_ON_BIKE                           0x39B
#define FLAG_HIDE_AQUA_HIDEOUT_GRUNTS                               0x39C
#define FLAG_HIDE_LILYCOVE_MOTEL_GAME_DESIGNERS                     0x39D
#define FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA                              0x39E
#define FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA                             0x39F
#define FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO                        0x3A0
#define FLAG_HIDE_LAVARIDGE_TOWN_RIVAL                              0x3A1
#define FLAG_HIDE_LAVARIDGE_TOWN_RIVAL_ON_BIKE                      0x3A2
#define FLAG_HIDE_RUSTURF_TUNNEL_ROCK_1                             0x3A3
#define FLAG_HIDE_RUSTURF_TUNNEL_ROCK_2                             0x3A4
#define FLAG_HIDE_FORTREE_CITY_HOUSE_4_WINGULL                      0x3A5
#define FLAG_HIDE_MOSSDEEP_CITY_HOUSE_2_WINGULL                     0x3A6
#define FLAG_HIDE_REGIROCK                                          0x3A7
#define FLAG_HIDE_REGICE                                            0x3A8
#define FLAG_HIDE_REGISTEEL                                         0x3A9
#define FLAG_HIDE_METEOR_FALLS_TEAM_AQUA                            0x3AA
#define FLAG_HIDE_METEOR_FALLS_TEAM_MAGMA                           0x3AB
#define FLAG_HIDE_DEWFORD_HALL_SLUDGE_BOMB_MAN                      0x3AC
#define FLAG_HIDE_SEAFLOOR_CAVERN_ENTRANCE_AQUA_GRUNT               0x3AD
#define FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO                          0x3AE
#define FLAG_HIDE_AQUA_HIDEOUT_B2F_SUBMARINE_SHADOW                 0x3AF
#define FLAG_HIDE_ROUTE_128_ARCHIE                                  0x3B0
#define FLAG_HIDE_ROUTE_128_MAXIE                                   0x3B1
#define FLAG_HIDE_SEAFLOOR_CAVERN_AQUA_GRUNTS                       0x3B2
#define FLAG_HIDE_ROUTE_116_DEVON_EMPLOYEE                          0x3B3
#define FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN                        0x3B4
#define FLAG_HIDE_RUSTBORO_CITY_DEVON_CORP_3F_EMPLOYEE              0x3B5
#define FLAG_HIDE_SS_TIDAL_CORRIDOR_MR_BRINEY                       0x3B6
#define FLAG_HIDE_SS_TIDAL_ROOMS_SNATCH_GIVER                       0x3B7
#define FLAG_RECEIVED_SHOAL_SALT_1                                  0x3B8
#define FLAG_RECEIVED_SHOAL_SALT_2                                  0x3B9
#define FLAG_RECEIVED_SHOAL_SALT_3                                  0x3BA
#define FLAG_RECEIVED_SHOAL_SALT_4                                  0x3BB
#define FLAG_RECEIVED_SHOAL_SHELL_1                                 0x3BC
#define FLAG_RECEIVED_SHOAL_SHELL_2                                 0x3BD
#define FLAG_RECEIVED_SHOAL_SHELL_3                                 0x3BE
#define FLAG_RECEIVED_SHOAL_SHELL_4                                 0x3BF
#define FLAG_HIDE_ROUTE_111_SECRET_POWER_MAN                        0x3C0
#define FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION                       0x3C1
#define FLAG_HIDE_LILYCOVE_DEPARTMENT_STORE_ROOFTOP_SALE_WOMAN      0x3C2
#define FLAG_HIDE_MIRAGE_TOWER_ROOT_FOSSIL                          0x3C3
#define FLAG_HIDE_MIRAGE_TOWER_CLAW_FOSSIL                          0x3C4
#define FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_FAMILIAR_AQUA_GRUNT 0x3C5
#define FLAG_HIDE_ROUTE_118_STEVEN                                  0x3C6
#define FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN                0x3C7
#define FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_BELDUM_POKEBALL       0x3C8
#define FLAG_HIDE_FORTREE_CITY_KECLEON                              0x3C9
#define FLAG_HIDE_ROUTE_120_KECLEON_BRIDGE                          0x3CA
#define FLAG_HIDE_LILYCOVE_CITY_RIVAL                               0x3CB
#define FLAG_HIDE_ROUTE_120_STEVEN                                  0x3CC
#define FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN                            0x3CD
#define FLAG_HIDE_NEW_MAUVILLE_VOLTORB_1                            0x3CE
#define FLAG_HIDE_NEW_MAUVILLE_VOLTORB_2                            0x3CF
#define FLAG_HIDE_NEW_MAUVILLE_VOLTORB_3                            0x3D0
#define FLAG_HIDE_AQUA_HIDEOUT_B1F_ELECTRODE_1                      0x3D1
#define FLAG_HIDE_AQUA_HIDEOUT_B1F_ELECTRODE_2                      0x3D2
#define FLAG_HIDE_OLDALE_TOWN_RIVAL                                 0x3D3
#define FLAG_HIDE_UNDERWATER_SEA_FLOOR_CAVERN_STOLEN_SUBMARINE      0x3D4
#define FLAG_HIDE_ROUTE_120_KECLEON_BRIDGE_SHADOW                   0x3D5
#define FLAG_HIDE_ROUTE_120_KECLEON_1                               0x3D6
#define FLAG_HIDE_RUSTURF_TUNNEL_WANDA                              0x3D7
#define FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDA                0x3D8
#define FLAG_HIDE_ROUTE_120_KECLEON_2                               0x3D9
#define FLAG_HIDE_ROUTE_120_KECLEON_3                               0x3DA
#define FLAG_HIDE_ROUTE_120_KECLEON_4                               0x3DB
#define FLAG_HIDE_ROUTE_120_KECLEON_5                               0x3DC
#define FLAG_HIDE_ROUTE_119_KECLEON_1                               0x3DD
#define FLAG_HIDE_ROUTE_119_KECLEON_2                               0x3DE
#define FLAG_HIDE_ROUTE_101_BOY                                     0x3DF
#define FLAG_HIDE_WEATHER_INSTITUTE_2F_AQUA_GRUNT_M                 0x3E0
#define FLAG_HIDE_LILYCOVE_POKEMON_CENTER_CONTEST_LADY_MON          0x3E1
#define FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY                       0x3E2
#define FLAG_HIDE_PETALBURG_CITY_SCOTT                              0x3E3
#define FLAG_HIDE_SOOTOPOLIS_CITY_RAYQUAZA                          0x3E4
#define FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE                            0x3E5
#define FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON                           0x3E6
#define FLAG_HIDE_RUSTBORO_CITY_POKEMON_SCHOOL_SCOTT                0x3E7

// Item Ball Flags
#define FLAG_ITEM_ROUTE_102_POTION                                  0x3E8
#define FLAG_ITEM_ROUTE_116_X_SPECIAL                               0x3E9
#define FLAG_ITEM_ROUTE_104_PP_UP                                   0x3EA
#define FLAG_ITEM_ROUTE_105_IRON                                    0x3EB
#define FLAG_ITEM_ROUTE_106_PROTEIN                                 0x3EC
#define FLAG_ITEM_ROUTE_109_PP_UP                                   0x3ED
#define FLAG_ITEM_ROUTE_110_RARE_CANDY                              0x3EE
#define FLAG_ITEM_ROUTE_110_DIRE_HIT                                0x3EF
#define FLAG_ITEM_ROUTE_111_TM_SANDSTORM                            0x3F0
#define FLAG_ITEM_ROUTE_111_STARDUST                                0x3F1
#define FLAG_ITEM_ROUTE_111_HP_UP                                   0x3F2
#define FLAG_ITEM_ROUTE_112_NUGGET                                  0x3F3
#define FLAG_ITEM_ROUTE_113_MAX_ETHER                               0x3F4
#define FLAG_ITEM_ROUTE_113_SUPER_REPEL                             0x3F5
#define FLAG_ITEM_ROUTE_114_RARE_CANDY                              0x3F6
#define FLAG_ITEM_ROUTE_114_PROTEIN                                 0x3F7
#define FLAG_ITEM_ROUTE_115_SUPER_POTION                            0x3F8
#define FLAG_ITEM_ROUTE_115_TM_FOCUS_PUNCH                          0x3F9
#define FLAG_ITEM_ROUTE_115_IRON                                    0x3FA
#define FLAG_ITEM_ROUTE_116_ETHER                                   0x3FB
#define FLAG_ITEM_ROUTE_116_REPEL                                   0x3FC
#define FLAG_ITEM_ROUTE_116_HP_UP                                   0x3FD
#define FLAG_ITEM_ROUTE_117_GREAT_BALL                              0x3FE
#define FLAG_ITEM_ROUTE_117_REVIVE                                  0x3FF
#define FLAG_ITEM_ROUTE_119_SUPER_REPEL                             0x400
#define FLAG_ITEM_ROUTE_119_ZINC                                    0x401
#define FLAG_ITEM_ROUTE_119_ELIXIR_1                                0x402
#define FLAG_ITEM_ROUTE_119_LEAF_STONE                              0x403
#define FLAG_ITEM_ROUTE_119_RARE_CANDY                              0x404
#define FLAG_ITEM_ROUTE_119_HYPER_POTION_1                          0x405
#define FLAG_ITEM_ROUTE_120_NUGGET                                  0x406
#define FLAG_ITEM_ROUTE_120_FULL_HEAL                               0x407
#define FLAG_ITEM_ROUTE_123_CALCIUM                                 0x408
#define FLAG_ITEM_ROUTE_123_RARE_CANDY                              0x409 // Unused Flag, leftover from R/S. In Emerald this is a hidden item and uses a different flag
#define FLAG_ITEM_ROUTE_127_ZINC                                    0x40A
#define FLAG_ITEM_ROUTE_127_CARBOS                                  0x40B
#define FLAG_ITEM_ROUTE_132_RARE_CANDY                              0x40C
#define FLAG_ITEM_ROUTE_133_BIG_PEARL                               0x40D
#define FLAG_ITEM_ROUTE_133_STAR_PIECE                              0x40E
#define FLAG_ITEM_PETALBURG_CITY_MAX_REVIVE                         0x40F
#define FLAG_ITEM_PETALBURG_CITY_ETHER                              0x410
#define FLAG_ITEM_RUSTBORO_CITY_X_DEFEND                            0x411
#define FLAG_ITEM_LILYCOVE_CITY_MAX_REPEL                           0x412
#define FLAG_ITEM_MOSSDEEP_CITY_NET_BALL                            0x413
#define FLAG_ITEM_METEOR_FALLS_1F_1R_TM_IRON_TAIL                   0x414
#define FLAG_ITEM_METEOR_FALLS_1F_1R_FULL_HEAL                      0x415
#define FLAG_ITEM_METEOR_FALLS_1F_1R_MOON_STONE                     0x416
#define FLAG_ITEM_METEOR_FALLS_1F_1R_PP_UP                          0x417
#define FLAG_ITEM_RUSTURF_TUNNEL_POKE_BALL                          0x418
#define FLAG_ITEM_RUSTURF_TUNNEL_MAX_ETHER                          0x419
#define FLAG_ITEM_GRANITE_CAVE_1F_ESCAPE_ROPE                       0x41A
#define FLAG_ITEM_GRANITE_CAVE_B1F_POKE_BALL                        0x41B
#define FLAG_ITEM_MT_PYRE_5F_LAX_INCENSE                            0x41C
#define FLAG_ITEM_GRANITE_CAVE_B2F_REPEL                            0x41D
#define FLAG_ITEM_GRANITE_CAVE_B2F_RARE_CANDY                       0x41E
#define FLAG_ITEM_PETALBURG_WOODS_X_ATTACK                          0x41F
#define FLAG_ITEM_PETALBURG_WOODS_GREAT_BALL                        0x420
#define FLAG_ITEM_ROUTE_104_POKE_BALL                               0x421
#define FLAG_ITEM_PETALBURG_WOODS_ETHER                             0x422
#define FLAG_ITEM_MAGMA_HIDEOUT_3F_3R_ECAPE_ROPE                    0x423
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_1_ORANGE_MAIL                  0x424
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_2_HARBOR_MAIL                  0x425
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_2_WAVE_MAIL                    0x426
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_3_SHADOW_MAIL                  0x427
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_3_WOOD_MAIL                    0x428
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_4_MECH_MAIL                    0x429
#define FLAG_ITEM_ROUTE_124_YELLOW_SHARD                            0x42A
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_6_GLITTER_MAIL                 0x42B
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_7_TROPIC_MAIL                  0x42C
#define FLAG_ITEM_TRICK_HOUSE_PUZZLE_8_BEAD_MAIL                    0x42D
#define FLAG_ITEM_JAGGED_PASS_BURN_HEAL                             0x42E
#define FLAG_ITEM_AQUA_HIDEOUT_B1F_MAX_ELIXIR                       0x42F
#define FLAG_ITEM_AQUA_HIDEOUT_B2F_NEST_BALL                        0x430
#define FLAG_ITEM_MT_PYRE_EXTERIOR_MAX_POTION                       0x431
#define FLAG_ITEM_MT_PYRE_EXTERIOR_TM_SKILL_SWAP                    0x432
#define FLAG_ITEM_NEW_MAUVILLE_ULTRA_BALL                           0x433
#define FLAG_ITEM_NEW_MAUVILLE_ESCAPE_ROPE                          0x434
#define FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_6_LUXURY_BALL    0x435
#define FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_2_SCANNER        0x436
#define FLAG_ITEM_SCORCHED_SLAB_TM_SUNNY_DAY                        0x437
#define FLAG_ITEM_METEOR_FALLS_B1F_2R_TM_DRAGON_CLAW                0x438
#define FLAG_ITEM_SHOAL_CAVE_ENTRANCE_BIG_PEARL                     0x439
#define FLAG_ITEM_SHOAL_CAVE_INNER_ROOM_RARE_CANDY                  0x43A
#define FLAG_ITEM_SHOAL_CAVE_STAIRS_ROOM_ICE_HEAL                   0x43B
#define FLAG_ITEM_VICTORY_ROAD_1F_MAX_ELIXIR                        0x43C
#define FLAG_ITEM_VICTORY_ROAD_1F_PP_UP                             0x43D
#define FLAG_ITEM_VICTORY_ROAD_B1F_TM_PSYCHIC                       0x43E
#define FLAG_ITEM_VICTORY_ROAD_B1F_FULL_RESTORE                     0x43F
#define FLAG_ITEM_VICTORY_ROAD_B2F_FULL_HEAL                        0x440
#define FLAG_ITEM_MT_PYRE_6F_TM_SHADOW_BALL                         0x441
#define FLAG_ITEM_SEAFLOOR_CAVERN_ROOM_9_TM_EARTHQUAKE              0x442
#define FLAG_ITEM_FIERY_PATH_TM_TOXIC                               0x443
#define FLAG_ITEM_ROUTE_124_RED_SHARD                               0x444
#define FLAG_ITEM_ROUTE_124_BLUE_SHARD                              0x445
#define FLAG_ITEM_SAFARI_ZONE_NORTH_WEST_TM_SOLAR_BEAM              0x446
#define FLAG_ITEM_ABANDONED_SHIP_ROOMS_1F_HARBOR_MAIL               0x447
#define FLAG_ITEM_ABANDONED_SHIP_ROOMS_B1F_ESCAPE_ROPE              0x448
#define FLAG_ITEM_ABANDONED_SHIP_ROOMS_2_B1F_DIVE_BALL              0x449
#define FLAG_ITEM_ABANDONED_SHIP_ROOMS_B1F_TM_ICE_BEAM              0x44A
#define FLAG_ITEM_ABANDONED_SHIP_ROOMS_2_1F_REVIVE                  0x44B
#define FLAG_ITEM_ABANDONED_SHIP_CAPTAINS_OFFICE_STORAGE_KEY        0x44C
#define FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_3_WATER_STONE    0x44D
#define FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_1_TM_RAIN_DANCE  0x44E
#define FLAG_ITEM_ROUTE_121_CARBOS                                  0x44F
#define FLAG_ITEM_ROUTE_123_ULTRA_BALL                              0x450
#define FLAG_ITEM_ROUTE_126_GREEN_SHARD                             0x451
#define FLAG_ITEM_ROUTE_119_HYPER_POTION_2                          0x452
#define FLAG_ITEM_ROUTE_120_HYPER_POTION                            0x453
#define FLAG_ITEM_ROUTE_120_NEST_BALL                               0x454
#define FLAG_ITEM_ROUTE_123_ELIXIR                                  0x455
#define FLAG_ITEM_NEW_MAUVILLE_THUNDER_STONE                        0x456
#define FLAG_ITEM_FIERY_PATH_FIRE_STONE                             0x457
#define FLAG_ITEM_SHOAL_CAVE_ICE_ROOM_TM_HAIL                       0x458
#define FLAG_ITEM_SHOAL_CAVE_ICE_ROOM_NEVER_MELT_ICE                0x459
#define FLAG_ITEM_ROUTE_103_GUARD_SPEC                              0x45A
#define FLAG_ITEM_ROUTE_104_X_ACCURACY                              0x45B
#define FLAG_ITEM_MAUVILLE_CITY_X_SPEED                             0x45C
#define FLAG_ITEM_PETALBURG_WOODS_PARALYZE_HEAL                     0x45D
#define FLAG_ITEM_ROUTE_115_GREAT_BALL                              0x45E
#define FLAG_ITEM_SAFARI_ZONE_NORTH_CALCIUM                         0x45F
#define FLAG_ITEM_MT_PYRE_3F_SUPER_REPEL                            0x460
#define FLAG_ITEM_ROUTE_118_HYPER_POTION                            0x461
#define FLAG_ITEM_NEW_MAUVILLE_FULL_HEAL                            0x462
#define FLAG_ITEM_NEW_MAUVILLE_PARALYZE_HEAL                        0x463
#define FLAG_ITEM_AQUA_HIDEOUT_B1F_MASTER_BALL                      0x464
#define FLAG_ITEM_OLD_MAGMA_HIDEOUT_B1F_MASTER_BALL                 0x465 // Unused Flag, leftover from the Ruby Magma hideout
#define FLAG_ITEM_OLD_MAGMA_HIDEOUT_B1F_MAX_ELIXIR                  0x466 // Unused Flag, leftover from the Ruby Magma hideout
#define FLAG_ITEM_OLD_MAGMA_HIDEOUT_B2F_NEST_BALL                   0x467 // Unused Flag, leftover from the Ruby Magma hideout
#define FLAG_JADE_RECEIVED_SOUL_DEW                                  0x468 // Project Jade (G13): the Soul Dew from the Eon Ticket visit (ORAS style)
#define FLAG_ITEM_MT_PYRE_2F_ULTRA_BALL                             0x469
#define FLAG_ITEM_MT_PYRE_4F_SEA_INCENSE                            0x46A
#define FLAG_ITEM_SAFARI_ZONE_SOUTH_WEST_MAX_REVIVE                 0x46B
#define FLAG_ITEM_AQUA_HIDEOUT_B1F_NUGGET                           0x46C
#define FLAG_ITEM_MOSSDEEP_STEVENS_HOUSE_HM08                       0x46D // Unused Flag, leftover from R/S. HM08 is given to the player directly in Emerald
#define FLAG_ITEM_ROUTE_119_NUGGET                                  0x46E
#define FLAG_ITEM_ROUTE_104_POTION                                  0x46F
#define FLAG_HIDE_JADE_SOUTHERN_ISLAND_SHIP                         0x470 // Project Jade (G13): the S.S. Tidal and its sailor, hidden without the Eon Ticket (soaring there early)
#define FLAG_ITEM_ROUTE_103_PP_UP                                   0x471
#define FLAG_JADE_PARTNER_LATIAS                                    0x472 // Project Jade (G13): the Lati chosen on Southern Island is Latias (else Latios)
#define FLAG_ITEM_ROUTE_108_STAR_PIECE                              0x473
#define FLAG_ITEM_ROUTE_109_POTION                                  0x474
#define FLAG_ITEM_ROUTE_110_ELIXIR                                  0x475
#define FLAG_ITEM_ROUTE_111_ELIXIR                                  0x476
#define FLAG_ITEM_ROUTE_113_HYPER_POTION                            0x477
#define FLAG_ITEM_ROUTE_115_HEAL_POWDER                             0x478
#define FLAG_JADE_STATIC_21_HIDE 0x479 // Project Jade (G3-h, placements apply): Ninetales on Shoal Cave High Tide Inner Room, hidden
#define FLAG_ITEM_ROUTE_116_POTION                                  0x47A
#define FLAG_ITEM_ROUTE_119_ELIXIR_2                                0x47B
#define FLAG_ITEM_ROUTE_120_REVIVE                                  0x47C
#define FLAG_ITEM_ROUTE_121_REVIVE                                  0x47D
#define FLAG_ITEM_ROUTE_121_ZINC                                    0x47E
#define FLAG_ITEM_MAGMA_HIDEOUT_1F_RARE_CANDY                       0x47F
#define FLAG_ITEM_ROUTE_123_PP_UP                                   0x480
#define FLAG_ITEM_ROUTE_123_REVIVAL_HERB                            0x481
#define FLAG_ITEM_ROUTE_125_BIG_PEARL                               0x482
#define FLAG_ITEM_ROUTE_127_RARE_CANDY                              0x483
#define FLAG_ITEM_ROUTE_132_PROTEIN                                 0x484
#define FLAG_ITEM_ROUTE_133_MAX_REVIVE                              0x485
#define FLAG_ITEM_ROUTE_134_CARBOS                                  0x486
#define FLAG_ITEM_ROUTE_134_STAR_PIECE                              0x487
#define FLAG_ITEM_ROUTE_114_ENERGY_POWDER                           0x488
#define FLAG_ITEM_ROUTE_115_PP_UP                                   0x489
#define FLAG_ITEM_ARTISAN_CAVE_B1F_HP_UP                            0x48A
#define FLAG_ITEM_ARTISAN_CAVE_1F_CARBOS                            0x48B
#define FLAG_ITEM_MAGMA_HIDEOUT_2F_2R_MAX_ELIXIR                    0x48C
#define FLAG_ITEM_MAGMA_HIDEOUT_2F_2R_FULL_RESTORE                  0x48D
#define FLAG_ITEM_MAGMA_HIDEOUT_3F_1R_NUGGET                        0x48E
#define FLAG_ITEM_MAGMA_HIDEOUT_3F_2R_PP_MAX                        0x48F
#define FLAG_ITEM_MAGMA_HIDEOUT_4F_MAX_REVIVE                       0x490
#define FLAG_ITEM_SAFARI_ZONE_NORTH_EAST_NUGGET                     0x491
#define FLAG_ITEM_SAFARI_ZONE_SOUTH_EAST_BIG_PEARL                  0x492

#define FLAG_JADE_STATIC_21_CAUGHT 0x493 // Project Jade (G3-h, placements apply): Ninetales on Shoal Cave High Tide Inner Room, caught
#define FLAG_JADE_DEXNAV_OFF                                        0x494 // Project Jade (G14): DexNav switched off for this Nuzlocke run (new-game settings)
#define FLAG_JADE_INVERSE_BATTLE                                    0x495 // Project Jade: B_FLAG_INVERSE_BATTLE; set by a script before a trainer battle that uses the inverted type chart (cleared after every battle)
#define FLAG_JADE_ITEM_42 0x496 // Project Jade (G3-i, placements apply): TM085 Trailblaze on Route 119, found
#define FLAG_JADE_GIFT_TM_AMNESIA 0x497 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_BABY_DOLL_EYES 0x498 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_BRINE 0x499 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_BULLDOZE 0x49A // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_CHILLING_WATER 0x49B // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_CURSE 0x49C // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_FLASH_CANNON 0x49D // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_FLING 0x49E // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_FURY_CUTTER 0x49F // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_GRASSY_TERRAIN 0x4A0 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_INCINERATE 0x4A1 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_LIQUIDATION 0x4A2 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_LOW_KICK 0x4A3 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_MEGA_DRAIN 0x4A4 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_NASTY_PLOT 0x4A5 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_PAYBACK 0x4A6 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_POWER_GEM 0x4A7 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_SCORCHING_SANDS 0x4A8 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_STORED_POWER 0x4A9 // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_U_TURN 0x4AA // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_GIFT_TM_VOLT_SWITCH 0x4AB // Project Jade (G17-d): TM gift, data/scripts/jade_tm_gifts.inc
#define FLAG_JADE_ITEM_43 0x4AC // Project Jade (G3-i, placements apply): TM081 Energy Ball on Route 119, found
#define FLAG_JADE_ITEM_44 0x4AD // Project Jade (G3-i, placements apply): TM084 Grass Knot on Route 119, found
#define FLAG_JADE_ITEM_45 0x4AE // Project Jade (G3-i, placements apply): TM064 Inferno on Mt Chimney, found
#define FLAG_JADE_ITEM_46 0x4AF // Project Jade (G3-i, placements apply): TM068 Will O Wisp on Mt Pyre 1F, found
#define FLAG_JADE_ITEM_47 0x4B0 // Project Jade (G3-i, placements apply): TM066 Mystical Fire on Mt Pyre Summit, found
#define FLAG_JADE_ITEM_48 0x4B1 // Project Jade (G3-i, placements apply): TM090 Hex on Mt Pyre Summit, found
#define FLAG_JADE_ITEM_49 0x4B2 // Project Jade (G3-i, placements apply): TM045 Seismic Toss on Route 104, found
#define FLAG_JADE_ITEM_50 0x4B3 // Project Jade (G3-i, placements apply): TM075 Icy Wind on Route 104, found
#define FLAG_JADE_ITEM_51 0x4B4 // Project Jade (G3-i, placements apply): TM035 Roost on Route 115, found
#define FLAG_JADE_ITEM_52 0x4B5 // Project Jade (G3-i, placements apply): TM135 Rollout on Route 114, found
#define FLAG_JADE_ITEM_53 0x4B6 // Project Jade (G3-i, placements apply): TM129 High Horsepower on Route 113, found
#define FLAG_JADE_ITEM_54 0x4B7 // Project Jade (G3-i, placements apply): TM118 Dual Chop on Route 111, found
#define FLAG_JADE_ITEM_55 0x4B8 // Project Jade (G3-i, placements apply): TM132 Stone Edge on Route 111, found
#define FLAG_JADE_ITEM_56 0x4B9 // Project Jade (G3-i, placements apply): TM023 Work Up on Route 111, found
#define FLAG_JADE_ITEM_57 0x4BA // Project Jade (G3-i, placements apply): TM070 Scald on Fiery Path, found
#define FLAG_JADE_ITEM_58 0x4BB // Project Jade (G3-i, placements apply): TM134 Rock Blast on Jagged Pass, found
#define FLAG_JADE_ITEM_59 0x4BC // Project Jade (G3-i, placements apply): TM148 Skitter Smack on Route 116, found
#define FLAG_JADE_ITEM_60 0x4BD // Project Jade (G3-i, placements apply): TM078 Triple Axel on Route 125, found
#define FLAG_JADE_ITEM_61 0x4BE // Project Jade (G3-i, placements apply): TM077 Ice Shard on Shoal Cave High Tide Entrance Room, found
#define FLAG_JADE_ITEM_62 0x4BF // Project Jade (G3-i, placements apply): TM076 Ice Spinner on Shoal Cave Low Tide Ice Room, found
#define FLAG_JADE_ITEM_63 0x4C0 // Project Jade (G3-i, placements apply): TM130 Stomping Tantrum on Route 123, found
#define FLAG_JADE_ITEM_64 0x4C1 // Project Jade (G3-i, placements apply): TM099 Toxic Spikes on Route 123, found
#define FLAG_JADE_ITEM_65 0x4C2 // Project Jade (G3-i, placements apply): TM019 Misty Terrain on Fortree City Decoration Shop, found
#define FLAG_JADE_ITEM_66 0x4C3 // Project Jade (G3-i, placements apply): TM020 Swords Dance on Route 120, found
#define FLAG_JADE_ITEM_67 0x4C4 // Project Jade (G3-i, placements apply): TM026 Iron Defense on Route 120, found
#define FLAG_JADE_ITEM_68 0x4C5 // Project Jade (G3-i, placements apply): TM010 Solar Blade on Route 120, found
#define FLAG_JADE_ITEM_69 0x4C6 // Project Jade (G3-i, placements apply): TM093 Sludge Wave on Route 121, found
#define FLAG_JADE_ITEM_70 0x4C7 // Project Jade (G3-i, placements apply): TM089 Shadow Sneak on Route 121, found
#define FLAG_JADE_ITEM_71 0x4C8 // Project Jade (G3-i, placements apply): TM067 Burning Jealousy on Lilycove City, found
#define FLAG_JADE_ITEM_72 0x4C9 // Project Jade (G3-i, placements apply): TM036 Moonlight on Lilycove City, found
#define FLAG_JADE_ITEM_73 0x4CA // Project Jade (G3-i, placements apply): TM117 Breaking Swipe on Route 124, found
#define FLAG_JADE_ITEM_74 0x4CB // Project Jade (G3-i, placements apply): TM124 Gyro Ball on Route 125, found
#define FLAG_JADE_ITEM_75 0x4CC // Project Jade (G3-i, placements apply): TM108 Moonblast on Mossdeep City, found
#define FLAG_JADE_ITEM_76 0x4CD // Project Jade (G3-i, placements apply): TM028 Rock Polish on Mossdeep City, found
#define FLAG_JADE_ITEM_77 0x4CE // Project Jade (G3-i, placements apply): TM115 Dragon Rush on Route 127, found
#define FLAG_JADE_ITEM_78 0x4CF // Project Jade (G3-i, placements apply): TM114 Dragon Pulse on Route 127, found
#define FLAG_JADE_ITEM_79 0x4D0 // Project Jade (G3-i, placements apply): TM119 Iron Head on Granite Cave Stevens Room, found
#define FLAG_JADE_ITEM_80 0x4D1 // Project Jade (G3-i, placements apply): TM123 Heavy Slam on Granite Cave B 2F, found
#define FLAG_JADE_ITEM_81 0x4D2 // Project Jade (G3-i, placements apply): TM147 Lunge on Route 105, found
#define FLAG_JADE_ITEM_82 0x4D3 // Project Jade (G3-i, placements apply): TM143 Tailwind on Route 108, found
#define FLAG_JADE_ITEM_83 0x4D4 // Project Jade (G3-i, placements apply): TM094 Gunk Shot on Route 109, found
#define FLAG_JADE_ITEM_84 0x4D5 // Project Jade (G3-i, placements apply): TM150 Infestation on Petalburg Woods, found
#define FLAG_JADE_ITEM_85 0x4D6 // Project Jade (G3-i, placements apply): TM146 Bug Bite on Petalburg Woods, found
#define FLAG_JADE_ITEM_86 0x4D7 // Project Jade (G3-i, placements apply): TM082 Seed Bomb on Route 104 Pretty Petal Flower Shop, found
#define FLAG_JADE_ITEM_87 0x4D8 // Project Jade (G3-i, placements apply): TM017 Electric Terrain on New Mauville Inside, found
#define FLAG_JADE_ITEM_88 0x4D9 // Project Jade (G3-i, placements apply): TM055 Discharge on New Mauville Inside, found
#define FLAG_JADE_ITEM_89 0x4DA // Project Jade (G3-i, placements apply): TM149 Signal Beam on Route 110, found
#define FLAG_JADE_ITEM_90 0x4DB // Project Jade (G3-i, placements apply): TM139 Air Cutter on Route 110, found
#define FLAG_JADE_ITEM_91 0x4DC // Project Jade (G3-i, placements apply): TM060 Thunder Wave on Route 133, found
#define FLAG_JADE_ITEM_92 0x4DD // Project Jade (G3-i, placements apply): TM059 Nuzzle on Route 133, found
#define FLAG_JADE_ITEM_93 0x4DE // Project Jade (G3-i, placements apply): TM039 Night Slash on Sky Pillar 4F, found
#define FLAG_JADE_ITEM_94 0x4DF // Project Jade (G3-i, placements apply): TM138 Air Slash on Sky Pillar Top, found
#define FLAG_JADE_ITEM_95 0x4E0 // Project Jade (G3-i, placements apply): TM137 Smack Down on Victory Road 1F, found
#define FLAG_JADE_ITEM_96 0x4E1 // Project Jade (G3-i, placements apply): TM116 Dragon Tail on Victory Road 1F, found
#define FLAG_JADE_ITEM_97 0x4E2 // Project Jade (G3-i, placements apply): TM095 Poison Jab on Victory Road B 1F, found
#define FLAG_JADE_ITEM_98 0x4E3 // Project Jade (G3-i, placements apply): TM040 X Scissor on Victory Road B 2F, found
#define FLAG_JADE_ITEM_99 0x4E4 // Project Jade (G3-i, placements apply): TM144 Defog on Route 128, found
#define FLAG_JADE_ITEM_100 0x4E5 // Project Jade (G3-i, placements apply): TM096 Clear Smog on Route 128, found
#define FLAG_JADE_ITEM_101 0x4E6 // Project Jade (G3-i, placements apply): TM111 Disarming Voice on Rusturf Tunnel, found
#define FLAG_JADE_ITEM_102 0x4E7 // Project Jade (G3-i, placements apply): TM058 Electroweb on Route 117, found
#define FLAG_JADE_ITEM_103 0x4E8 // Project Jade (G3-i, placements apply): TM142 Pluck on Route 119, found
#define FLAG_JADE_ITEM_104 0x4E9 // Project Jade (G3-i, placements apply): TM038 Shadow Claw on Mt Pyre 3F, found
#define FLAG_JADE_ITEM_105 0x4EA // Project Jade (G3-i, placements apply): TM027 Body Press on Route 111, found
#define FLAG_JADE_ITEM_106 0x4EB // Project Jade (G3-i, placements apply): TM042 Cross Poison on Route 114, found
#define FLAG_JADE_ITEM_107 0x4EC // Project Jade (G3-i, placements apply): TM098 Venoshock on Route 114, found
#define FLAG_JADE_ITEM_108 0x4ED // Project Jade (G3-i, placements apply): TM122 Smart Strike on Meteor Falls 1F 2R, found
#define FLAG_JADE_ITEM_109 0x4EE // Project Jade (G3-i, placements apply): TM108 Moonblast on Meteor Falls B 1F 1R, found
#define FLAG_JADE_ITEM_110 0x4EF // Project Jade (G3-i, placements apply): TM053 Hidden Power on Mossdeep City, found

#define FLAG_DEFEATED_RUSTBORO_GYM                                  0x4F0
#define FLAG_DEFEATED_DEWFORD_GYM                                   0x4F1
#define FLAG_DEFEATED_MAUVILLE_GYM                                  0x4F2
#define FLAG_DEFEATED_LAVARIDGE_GYM                                 0x4F3
#define FLAG_DEFEATED_PETALBURG_GYM                                 0x4F4
#define FLAG_DEFEATED_FORTREE_GYM                                   0x4F5
#define FLAG_DEFEATED_MOSSDEEP_GYM                                  0x4F6
#define FLAG_DEFEATED_SOOTOPOLIS_GYM                                0x4F7
#define FLAG_DEFEATED_METEOR_FALLS_STEVEN                           0x4F8

#define FLAG_JADE_GIFT_TM_DAZZLING_GLEAM                            0x4F9 // Project Jade (goal 7, G6-b): Lisia's Slateport scene is done and she gave TM Dazzling Gleam (data/scripts/jade_lisia.inc)
#define FLAG_JADE_GRANITE_SPOON                                     0x4FA // Project Jade (G10-d): the Twisted Spoon ball at Granite Cave's entrance is gone (picked up, or back with a caught Kadabra); set while Zorua hasn't dropped it yet

#define FLAG_DEFEATED_ELITE_4_SIDNEY                                0x4FB
#define FLAG_DEFEATED_ELITE_4_PHOEBE                                0x4FC
#define FLAG_DEFEATED_ELITE_4_GLACIA                                0x4FD
#define FLAG_DEFEATED_ELITE_4_DRAKE                                 0x4FE

#define FLAG_JADE_METEOR_STAR_PIECE                                 0x4FF // Project Jade (G10-f): the Star Piece ball Zorua left in Meteor Falls is gone (picked up); set while Zorua hasn't left it yet

// Trainer Flags
// Trainer flags occupy 0x500 - 0x85F, the last 9 of which are unused
// See constants/opponents.h. The values there + FLAG_TRAINER_FLAG_START are the flag IDs
// Project Jade (G20-a): only the first JADE_TRAINER_FLAGS_IN_SB1 (864) trainers have a flag here; the range stays
// 0x500-0x85F so the system flags don't move. Trainers 864+ keep theirs in SaveBlock3 (constants/opponents.h).

#define TRAINER_FLAGS_START                                         0x500
#define TRAINER_FLAGS_END                                           (TRAINER_FLAGS_START + JADE_TRAINER_FLAGS_IN_SB1 - 1) // 0x85F

// System Flags

#define SYSTEM_FLAGS                                   (TRAINER_FLAGS_END + 1) // 0x860

#define FLAG_SYS_POKEMON_GET                         (SYSTEM_FLAGS + 0x0) // FLAG_0x860
#define FLAG_SYS_POKEDEX_GET                         (SYSTEM_FLAGS + 0x1)
#define FLAG_SYS_POKENAV_GET                         (SYSTEM_FLAGS + 0x2)
#define FLAG_UNUSED_0x863                            (SYSTEM_FLAGS + 0x3) // Unused Flag
#define FLAG_SYS_GAME_CLEAR                          (SYSTEM_FLAGS + 0x4)
#define FLAG_SYS_CHAT_USED                           (SYSTEM_FLAGS + 0x5)
#define FLAG_UNLOCKED_TRENDY_SAYINGS                 (SYSTEM_FLAGS + 0x6)

// Badges
#define FLAG_BADGE01_GET                      (SYSTEM_FLAGS + 0x7)
#define FLAG_BADGE02_GET                      (SYSTEM_FLAGS + 0x8)
#define FLAG_BADGE03_GET                      (SYSTEM_FLAGS + 0x9)
#define FLAG_BADGE04_GET                      (SYSTEM_FLAGS + 0xA)
#define FLAG_BADGE05_GET                      (SYSTEM_FLAGS + 0xB)
#define FLAG_BADGE06_GET                      (SYSTEM_FLAGS + 0xC)
#define FLAG_BADGE07_GET                      (SYSTEM_FLAGS + 0xD)
#define FLAG_BADGE08_GET                      (SYSTEM_FLAGS + 0xE)
#define NUM_BADGES                            (1 + FLAG_BADGE08_GET - FLAG_BADGE01_GET)

// Towns and Cities
#define FLAG_VISITED_LITTLEROOT_TOWN                (SYSTEM_FLAGS + 0xF)
#define FLAG_VISITED_OLDALE_TOWN                    (SYSTEM_FLAGS + 0x10)
#define FLAG_VISITED_DEWFORD_TOWN                   (SYSTEM_FLAGS + 0x11)
#define FLAG_VISITED_LAVARIDGE_TOWN                 (SYSTEM_FLAGS + 0x12)
#define FLAG_VISITED_FALLARBOR_TOWN                 (SYSTEM_FLAGS + 0x13)
#define FLAG_VISITED_VERDANTURF_TOWN                (SYSTEM_FLAGS + 0x14)
#define FLAG_VISITED_PACIFIDLOG_TOWN                (SYSTEM_FLAGS + 0x15)
#define FLAG_VISITED_PETALBURG_CITY                 (SYSTEM_FLAGS + 0x16)
#define FLAG_VISITED_SLATEPORT_CITY                 (SYSTEM_FLAGS + 0x17)
#define FLAG_VISITED_MAUVILLE_CITY                  (SYSTEM_FLAGS + 0x18)
#define FLAG_VISITED_RUSTBORO_CITY                  (SYSTEM_FLAGS + 0x19)
#define FLAG_VISITED_FORTREE_CITY                   (SYSTEM_FLAGS + 0x1A)
#define FLAG_VISITED_LILYCOVE_CITY                  (SYSTEM_FLAGS + 0x1B)
#define FLAG_VISITED_MOSSDEEP_CITY                  (SYSTEM_FLAGS + 0x1C)
#define FLAG_VISITED_SOOTOPOLIS_CITY                (SYSTEM_FLAGS + 0x1D)
#define FLAG_VISITED_EVER_GRANDE_CITY               (SYSTEM_FLAGS + 0x1E)

#define FLAG_IS_CHAMPION                            (SYSTEM_FLAGS + 0x1F) // Seems to be related to linking.
#define FLAG_NURSE_UNION_ROOM_REMINDER              (SYSTEM_FLAGS + 0x20)

#define FLAG_JADE_THETA_BATTLE                      (SYSTEM_FLAGS + 0x21) // Project Jade (G10-k, T7): the Theta-Deoxys battle (1% floor, any ball catches there); set and cleared by jade_theta.c
#define FLAG_JADE_LEVEL_CAP                         (SYSTEM_FLAGS + 0x22) // Project Jade (G24-c), a run setting: level cap chosen (HARD and RADICAL always have one)
#define FLAG_JADE_PARTY_EXP                         (SYSTEM_FLAGS + 0x23) // Project Jade (G24-c), a run setting: I_EXP_SHARE_FLAG; the whole party gets Exp. Points
#define FLAG_JADE_SLEEP_CLAUSE                      (SYSTEM_FLAGS + 0x24) // Project Jade (G24-c), a run setting: B_FLAG_SLEEP_CLAUSE
#define FLAG_JADE_NO_BATTLE_ITEMS                   (SYSTEM_FLAGS + 0x25) // Project Jade (G24-c), a run setting: no bag in trainer battles (always so on HARD and RADICAL)
#define FLAG_JADE_INVERSE_RUN                       (SYSTEM_FLAGS + 0x26) // Project Jade (G24-c), a run setting: every battle uses the inverted type chart
#define FLAG_UNUSED_0x887                           (SYSTEM_FLAGS + 0x27) // Unused Flag

#define FLAG_SYS_USE_FLASH                          (SYSTEM_FLAGS + 0x28)
#define FLAG_SYS_USE_STRENGTH                       (SYSTEM_FLAGS + 0x29)
// Sets abnormal weather on maps that check for it
#define FLAG_SYS_WEATHER_CTRL                       (SYSTEM_FLAGS + 0x2A)
#define FLAG_SYS_CYCLING_ROAD                       (SYSTEM_FLAGS + 0x2B)
#define FLAG_SYS_SAFARI_MODE                        (SYSTEM_FLAGS + 0x2C) // Unused Flag
#define FLAG_SYS_CRUISE_MODE                        (SYSTEM_FLAGS + 0x2D)

#define FLAG_JADE_TYPE_ANALYSIS                     (SYSTEM_FLAGS + 0x2E) // Project Jade (G24-h): PROF. BIRCH has updated the POKéDEX to analyse types in battle
#define FLAG_UNUSED_0x88F                           (SYSTEM_FLAGS + 0x2F) // Unused Flag

#define FLAG_SYS_TV_HOME                            (SYSTEM_FLAGS + 0x30)
#define FLAG_SYS_TV_WATCH                           (SYSTEM_FLAGS + 0x31)
#define FLAG_SYS_TV_START                           (SYSTEM_FLAGS + 0x32)
#define FLAG_SYS_CHANGED_DEWFORD_TREND              (SYSTEM_FLAGS + 0x33)
#define FLAG_SYS_MIX_RECORD                         (SYSTEM_FLAGS + 0x34)
#define FLAG_SYS_CLOCK_SET                          (SYSTEM_FLAGS + 0x35)
#define FLAG_SYS_NATIONAL_DEX                       (SYSTEM_FLAGS + 0x36)
#define FLAG_SYS_CAVE_SHIP                          (SYSTEM_FLAGS + 0x37) // Unused Flag, leftover from R/S debug, presumably used by Emerald's debug too
#define FLAG_SYS_CAVE_WONDER                        (SYSTEM_FLAGS + 0x38) // Unused Flag, same as above
#define FLAG_SYS_CAVE_BATTLE                        (SYSTEM_FLAGS + 0x39) // Unused Flag, same as above
#define FLAG_SYS_SHOAL_TIDE                         (SYSTEM_FLAGS + 0x3A)
#define FLAG_SYS_RIBBON_GET                         (SYSTEM_FLAGS + 0x3B)

#define FLAG_LANDMARK_FLOWER_SHOP                   (SYSTEM_FLAGS + 0x3C)
#define FLAG_LANDMARK_MR_BRINEY_HOUSE               (SYSTEM_FLAGS + 0x3D)
#define FLAG_LANDMARK_ABANDONED_SHIP                (SYSTEM_FLAGS + 0x3E)
#define FLAG_LANDMARK_SEASHORE_HOUSE                (SYSTEM_FLAGS + 0x3F)
#define FLAG_LANDMARK_NEW_MAUVILLE                  (SYSTEM_FLAGS + 0x40)
#define FLAG_LANDMARK_OLD_LADY_REST_SHOP            (SYSTEM_FLAGS + 0x41)
#define FLAG_LANDMARK_TRICK_HOUSE                   (SYSTEM_FLAGS + 0x42)
#define FLAG_LANDMARK_WINSTRATE_FAMILY              (SYSTEM_FLAGS + 0x43)
#define FLAG_LANDMARK_GLASS_WORKSHOP                (SYSTEM_FLAGS + 0x44)
#define FLAG_LANDMARK_LANETTES_HOUSE                (SYSTEM_FLAGS + 0x45)
#define FLAG_LANDMARK_POKEMON_DAYCARE               (SYSTEM_FLAGS + 0x46)
#define FLAG_LANDMARK_SEAFLOOR_CAVERN               (SYSTEM_FLAGS + 0x47)
#define FLAG_LANDMARK_BATTLE_FRONTIER               (SYSTEM_FLAGS + 0x48)
#define FLAG_LANDMARK_SOUTHERN_ISLAND               (SYSTEM_FLAGS + 0x49)
#define FLAG_LANDMARK_FIERY_PATH                    (SYSTEM_FLAGS + 0x4A)

#define FLAG_SYS_PC_LANETTE                         (SYSTEM_FLAGS + 0x4B)
#define FLAG_SYS_MYSTERY_EVENT_ENABLE               (SYSTEM_FLAGS + 0x4C)
#define FLAG_SYS_ENC_UP_ITEM                        (SYSTEM_FLAGS + 0x4D)
#define FLAG_SYS_ENC_DOWN_ITEM                      (SYSTEM_FLAGS + 0x4E)
#define FLAG_SYS_BRAILLE_DIG                        (SYSTEM_FLAGS + 0x4F)
#define FLAG_SYS_REGIROCK_PUZZLE_COMPLETED          (SYSTEM_FLAGS + 0x50)
#define FLAG_SYS_BRAILLE_REGICE_COMPLETED           (SYSTEM_FLAGS + 0x51)
#define FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED         (SYSTEM_FLAGS + 0x52)
#define FLAG_ENABLE_SHIP_SOUTHERN_ISLAND            (SYSTEM_FLAGS + 0x53)

#define FLAG_LANDMARK_POKEMON_LEAGUE                (SYSTEM_FLAGS + 0x54)
#define FLAG_LANDMARK_ISLAND_CAVE                   (SYSTEM_FLAGS + 0x55)
#define FLAG_LANDMARK_DESERT_RUINS                  (SYSTEM_FLAGS + 0x56)
#define FLAG_LANDMARK_FOSSIL_MANIACS_HOUSE          (SYSTEM_FLAGS + 0x57)
#define FLAG_LANDMARK_SCORCHED_SLAB                 (SYSTEM_FLAGS + 0x58)
#define FLAG_LANDMARK_ANCIENT_TOMB                  (SYSTEM_FLAGS + 0x59)
#define FLAG_LANDMARK_TUNNELERS_REST_HOUSE          (SYSTEM_FLAGS + 0x5A)
#define FLAG_LANDMARK_HUNTERS_HOUSE                 (SYSTEM_FLAGS + 0x5B)
#define FLAG_LANDMARK_SEALED_CHAMBER                (SYSTEM_FLAGS + 0x5C)

#define FLAG_SYS_TV_LATIAS_LATIOS                   (SYSTEM_FLAGS + 0x5D)

#define FLAG_LANDMARK_SKY_PILLAR                    (SYSTEM_FLAGS + 0x5E)

#define FLAG_SYS_SHOAL_ITEM                         (SYSTEM_FLAGS + 0x5F)
#define FLAG_SYS_B_DASH                             (SYSTEM_FLAGS + 0x60) // RECEIVED Running Shoes
#define FLAG_SYS_CTRL_OBJ_DELETE                    (SYSTEM_FLAGS + 0x61)
#define FLAG_SYS_RESET_RTC_ENABLE                   (SYSTEM_FLAGS + 0x62)

#define FLAG_LANDMARK_BERRY_MASTERS_HOUSE           (SYSTEM_FLAGS + 0x63)

#define FLAG_SYS_TOWER_SILVER                       (SYSTEM_FLAGS + 0x64)
#define FLAG_SYS_TOWER_GOLD                         (SYSTEM_FLAGS + 0x65)
#define FLAG_SYS_DOME_SILVER                        (SYSTEM_FLAGS + 0x66)
#define FLAG_SYS_DOME_GOLD                          (SYSTEM_FLAGS + 0x67)
#define FLAG_SYS_PALACE_SILVER                      (SYSTEM_FLAGS + 0x68)
#define FLAG_SYS_PALACE_GOLD                        (SYSTEM_FLAGS + 0x69)
#define FLAG_SYS_ARENA_SILVER                       (SYSTEM_FLAGS + 0x6A)
#define FLAG_SYS_ARENA_GOLD                         (SYSTEM_FLAGS + 0x6B)
#define FLAG_SYS_FACTORY_SILVER                     (SYSTEM_FLAGS + 0x6C)
#define FLAG_SYS_FACTORY_GOLD                       (SYSTEM_FLAGS + 0x6D)
#define FLAG_SYS_PIKE_SILVER                        (SYSTEM_FLAGS + 0x6E)
#define FLAG_SYS_PIKE_GOLD                          (SYSTEM_FLAGS + 0x6F)
#define FLAG_SYS_PYRAMID_SILVER                     (SYSTEM_FLAGS + 0x70)
#define FLAG_SYS_PYRAMID_GOLD                       (SYSTEM_FLAGS + 0x71)
#define FLAG_SYS_FRONTIER_PASS                      (SYSTEM_FLAGS + 0x72)

#define FLAG_MAP_SCRIPT_CHECKED_DEOXYS              (SYSTEM_FLAGS + 0x73)
#define FLAG_DEOXYS_ROCK_COMPLETE                   (SYSTEM_FLAGS + 0x74)
#define FLAG_ENABLE_SHIP_BIRTH_ISLAND               (SYSTEM_FLAGS + 0x75)
#define FLAG_ENABLE_SHIP_FARAWAY_ISLAND             (SYSTEM_FLAGS + 0x76)

#define FLAG_SHOWN_BOX_WAS_FULL_MESSAGE             (SYSTEM_FLAGS + 0x77)

#define FLAG_ARRIVED_ON_FARAWAY_ISLAND              (SYSTEM_FLAGS + 0x78)
#define FLAG_ARRIVED_AT_MARINE_CAVE_EMERGE_SPOT     (SYSTEM_FLAGS + 0x79)
#define FLAG_ARRIVED_AT_TERRA_CAVE_ENTRANCE         (SYSTEM_FLAGS + 0x7A)

#define FLAG_SYS_MYSTERY_GIFT_ENABLE                (SYSTEM_FLAGS + 0x7B)

#define FLAG_ENTERED_MIRAGE_TOWER                   (SYSTEM_FLAGS + 0x7C)
#define FLAG_LANDMARK_ALTERING_CAVE                 (SYSTEM_FLAGS + 0x7D)
#define FLAG_LANDMARK_DESERT_UNDERPASS              (SYSTEM_FLAGS + 0x7E)
#define FLAG_LANDMARK_ARTISAN_CAVE                  (SYSTEM_FLAGS + 0x7F)
#define FLAG_ENABLE_SHIP_NAVEL_ROCK                 (SYSTEM_FLAGS + 0x80)
#define FLAG_ARRIVED_AT_NAVEL_ROCK                  (SYSTEM_FLAGS + 0x81)
#define FLAG_LANDMARK_TRAINER_HILL                  (SYSTEM_FLAGS + 0x82)

#define FLAG_UNUSED_0x8E3                           (SYSTEM_FLAGS + 0x83) // Unused Flag

#define FLAG_RECEIVED_POKEDEX_FROM_BIRCH            (SYSTEM_FLAGS + 0x84)

#define FLAG_UNUSED_0x8E5                           (SYSTEM_FLAGS + 0x85) // Unused Flag
#define FLAG_UNUSED_0x8E6                           (SYSTEM_FLAGS + 0x86) // Unused Flag
#define FLAG_UNUSED_0x8E7                           (SYSTEM_FLAGS + 0x87) // Unused Flag
#define FLAG_UNUSED_0x8E8                           (SYSTEM_FLAGS + 0x88) // Unused Flag
#define FLAG_UNUSED_0x8E9                           (SYSTEM_FLAGS + 0x89) // Unused Flag
#define FLAG_UNUSED_0x8EA                           (SYSTEM_FLAGS + 0x8A) // Unused Flag
#define FLAG_UNUSED_0x8EB                           (SYSTEM_FLAGS + 0x8B) // Unused Flag
#define FLAG_UNUSED_0x8EC                           (SYSTEM_FLAGS + 0x8C) // Unused Flag
#define FLAG_UNUSED_0x8ED                           (SYSTEM_FLAGS + 0x8D) // Unused Flag
#define FLAG_UNUSED_0x8EE                           (SYSTEM_FLAGS + 0x8E) // Unused Flag
#define FLAG_UNUSED_0x8EF                           (SYSTEM_FLAGS + 0x8F) // Unused Flag
#define FLAG_UNUSED_0x8F0                           (SYSTEM_FLAGS + 0x90) // Unused Flag
#define FLAG_UNUSED_0x8F1                           (SYSTEM_FLAGS + 0x91) // Unused Flag
#define FLAG_UNUSED_0x8F2                           (SYSTEM_FLAGS + 0x92) // Unused Flag
#define FLAG_UNUSED_0x8F3                           (SYSTEM_FLAGS + 0x93) // Unused Flag
#define FLAG_UNUSED_0x8F4                           (SYSTEM_FLAGS + 0x94) // Unused Flag
#define FLAG_UNUSED_0x8F5                           (SYSTEM_FLAGS + 0x95) // Unused Flag
#define FLAG_UNUSED_0x8F6                           (SYSTEM_FLAGS + 0x96) // Unused Flag
#define FLAG_UNUSED_0x8F7                           (SYSTEM_FLAGS + 0x97) // Unused Flag
#define FLAG_UNUSED_0x8F8                           (SYSTEM_FLAGS + 0x98) // Unused Flag
#define FLAG_UNUSED_0x8F9                           (SYSTEM_FLAGS + 0x99) // Unused Flag
#define FLAG_UNUSED_0x8FA                           (SYSTEM_FLAGS + 0x9A) // Unused Flag
#define FLAG_UNUSED_0x8FB                           (SYSTEM_FLAGS + 0x9B) // Unused Flag
#define FLAG_UNUSED_0x8FC                           (SYSTEM_FLAGS + 0x9C) // Unused Flag
#define FLAG_UNUSED_0x8FD                           (SYSTEM_FLAGS + 0x9D) // Unused Flag
#define FLAG_UNUSED_0x8FE                           (SYSTEM_FLAGS + 0x9E) // Unused Flag
#define FLAG_UNUSED_0x8FF                           (SYSTEM_FLAGS + 0x9F) // Unused Flag
#define FLAG_UNUSED_0x900                           (SYSTEM_FLAGS + 0xA0) // Unused Flag
#define FLAG_UNUSED_0x901                           (SYSTEM_FLAGS + 0xA1) // Unused Flag
#define FLAG_UNUSED_0x902                           (SYSTEM_FLAGS + 0xA2) // Unused Flag
#define FLAG_UNUSED_0x903                           (SYSTEM_FLAGS + 0xA3) // Unused Flag
#define FLAG_UNUSED_0x904                           (SYSTEM_FLAGS + 0xA4) // Unused Flag
#define FLAG_UNUSED_0x905                           (SYSTEM_FLAGS + 0xA5) // Unused Flag
#define FLAG_UNUSED_0x906                           (SYSTEM_FLAGS + 0xA6) // Unused Flag
#define FLAG_UNUSED_0x907                           (SYSTEM_FLAGS + 0xA7) // Unused Flag
#define FLAG_UNUSED_0x908                           (SYSTEM_FLAGS + 0xA8) // Unused Flag
#define FLAG_UNUSED_0x909                           (SYSTEM_FLAGS + 0xA9) // Unused Flag
#define FLAG_UNUSED_0x90A                           (SYSTEM_FLAGS + 0xAA) // Unused Flag
#define FLAG_UNUSED_0x90B                           (SYSTEM_FLAGS + 0xAB) // Unused Flag
#define FLAG_UNUSED_0x90C                           (SYSTEM_FLAGS + 0xAC) // Unused Flag
#define FLAG_UNUSED_0x90D                           (SYSTEM_FLAGS + 0xAD) // Unused Flag
#define FLAG_UNUSED_0x90E                           (SYSTEM_FLAGS + 0xAE) // Unused Flag
#define FLAG_UNUSED_0x90F                           (SYSTEM_FLAGS + 0xAF) // Unused Flag
#define FLAG_UNUSED_0x910                           (SYSTEM_FLAGS + 0xB0) // Unused Flag
#define FLAG_UNUSED_0x911                           (SYSTEM_FLAGS + 0xB1) // Unused Flag
#define FLAG_UNUSED_0x912                           (SYSTEM_FLAGS + 0xB2) // Unused Flag
#define FLAG_UNUSED_0x913                           (SYSTEM_FLAGS + 0xB3) // Unused Flag
#define FLAG_UNUSED_0x914                           (SYSTEM_FLAGS + 0xB4) // Unused Flag
#define FLAG_UNUSED_0x915                           (SYSTEM_FLAGS + 0xB5) // Unused Flag
#define FLAG_UNUSED_0x916                           (SYSTEM_FLAGS + 0xB6) // Unused Flag
#define FLAG_UNUSED_0x917                           (SYSTEM_FLAGS + 0xB7) // Unused Flag
#define FLAG_UNUSED_0x918                           (SYSTEM_FLAGS + 0xB8) // Unused Flag
#define FLAG_UNUSED_0x919                           (SYSTEM_FLAGS + 0xB9) // Unused Flag
#define FLAG_UNUSED_0x91A                           (SYSTEM_FLAGS + 0xBA) // Unused Flag
#define FLAG_UNUSED_0x91B                           (SYSTEM_FLAGS + 0xBB) // Unused Flag
#define FLAG_UNUSED_0x91C                           (SYSTEM_FLAGS + 0xBC) // Unused Flag
#define FLAG_UNUSED_0x91D                           (SYSTEM_FLAGS + 0xBD) // Unused Flag
#define FLAG_JADE_MAIL_BOX                                  (SYSTEM_FLAGS + 0xBE) // Project Jade (G22): the Mail Box is in the Bag, deliveries are on
#define FLAG_UNUSED_0x91F                           (SYSTEM_FLAGS + 0xBF) // Unused Flag

// Daily Flags
// These flags are cleared once per day
// The start and end are byte-aligned because the flags are cleared in byte increments
#define DAILY_FLAGS_START                           (FLAG_UNUSED_0x91F + (8 - FLAG_UNUSED_0x91F % 8))
#define FLAG_UNUSED_0x920                           (DAILY_FLAGS_START + 0x0)  // Unused Flag
#define FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY     (DAILY_FLAGS_START + 0x1)
#define FLAG_DAILY_SECRET_BASE                      (DAILY_FLAGS_START + 0x2)
#define FLAG_DAILY_JADE_SKETCH                      (DAILY_FLAGS_START + 0x3)  // Project Jade (G25-d): the Route 102 artist drew today's page (The pond sketchbook)
#define FLAG_DAILY_JADE_PARK_PLAY                   (DAILY_FLAGS_START + 0x4)  // Project Jade (N-12): today's +10 friendship for the party out in the park was given
#define FLAG_DAILY_JADE_SKY_0                       (DAILY_FLAGS_START + 0x5)  // Project Jade (G13-o): today's Sky Trainer 0 is beaten
#define FLAG_DAILY_JADE_SKY_1                       (DAILY_FLAGS_START + 0x6)  // Project Jade (G13-o): today's Sky Trainer 1 is beaten
#define FLAG_DAILY_JADE_SURF_RACE_PRIZE             (DAILY_FLAGS_START + 0x7)  // Project Jade (A7): today's 1st-place item prize of the surf race was given (later wins: money)
#define FLAG_UNUSED_0x928                           (DAILY_FLAGS_START + 0x8)  // Unused Flag
#define FLAG_UNUSED_0x929                           (DAILY_FLAGS_START + 0x9)  // Unused Flag
#define FLAG_DAILY_PICKED_LOTO_TICKET               (DAILY_FLAGS_START + 0xA)
#define FLAG_DAILY_ROUTE_114_RECEIVED_BERRY         (DAILY_FLAGS_START + 0xB)
#define FLAG_DAILY_ROUTE_111_RECEIVED_BERRY         (DAILY_FLAGS_START + 0xC)
#define FLAG_DAILY_BERRY_MASTER_RECEIVED_BERRY      (DAILY_FLAGS_START + 0xD)
#define FLAG_DAILY_ROUTE_120_RECEIVED_BERRY         (DAILY_FLAGS_START + 0xE)
#define FLAG_DAILY_LILYCOVE_RECEIVED_BERRY          (DAILY_FLAGS_START + 0xF)
#define FLAG_DAILY_FLOWER_SHOP_RECEIVED_BERRY       (DAILY_FLAGS_START + 0x10)
#define FLAG_DAILY_BERRY_MASTERS_WIFE               (DAILY_FLAGS_START + 0x11)
#define FLAG_DAILY_SOOTOPOLIS_RECEIVED_BERRY        (DAILY_FLAGS_START + 0x12)
#define FLAG_UNUSED_0x933                           (DAILY_FLAGS_START + 0x13) // Unused Flag
#define FLAG_DAILY_APPRENTICE_LEAVES                (DAILY_FLAGS_START + 0x14)

#define FLAG_DAILY_JADE_BERRY_CART                  (DAILY_FLAGS_START + 0x15) // Project Jade (G19-w): R1 Berries for the cart: today's berry was brought
#define FLAG_DAILY_JADE_APPRENTICE                  (DAILY_FLAGS_START + 0x16) // Project Jade (G19-w): R2 The apprentice's spar: today's spar is done
#define FLAG_DAILY_JADE_GYM_SPAR                    (DAILY_FLAGS_START + 0x17) // Project Jade (G19-w): R7 Gym sparring: today's spar is done
#define FLAG_DAILY_JADE_WEATHER                     (DAILY_FLAGS_START + 0x18) // Project Jade (G19-w): R8 Weather watch: today's watch is done
#define FLAG_DAILY_JADE_SALVAGE                     (DAILY_FLAGS_START + 0x19) // Project Jade (G19-w): R11 Deep-sea salvage: today's crate was found
#define FLAG_DAILY_JADE_COURIER                     (DAILY_FLAGS_START + 0x1A) // Project Jade (G19-w): R12 Sky courier: today's parcel was delivered
#define FLAG_DAILY_JADE_COURIER_OUT                 (DAILY_FLAGS_START + 0x1B) // Project Jade (G19-w): R12 Sky courier: today's parcel was picked up (a parcel from another day is late)
#define FLAG_UNUSED_0x93C                           (DAILY_FLAGS_START + 0x1C) // Unused Flag
#define FLAG_UNUSED_0x93D                           (DAILY_FLAGS_START + 0x1D) // Unused Flag
#define FLAG_UNUSED_0x93E                           (DAILY_FLAGS_START + 0x1E) // Unused Flag
#define FLAG_UNUSED_0x93F                           (DAILY_FLAGS_START + 0x1F) // Unused Flag
#define FLAG_UNUSED_0x940                           (DAILY_FLAGS_START + 0x20) // Unused Flag
#define FLAG_UNUSED_0x941                           (DAILY_FLAGS_START + 0x21) // Unused Flag
#define FLAG_UNUSED_0x942                           (DAILY_FLAGS_START + 0x22) // Unused Flag
#define FLAG_UNUSED_0x943                           (DAILY_FLAGS_START + 0x23) // Unused Flag
#define FLAG_UNUSED_0x944                           (DAILY_FLAGS_START + 0x24) // Unused Flag
#define FLAG_UNUSED_0x945                           (DAILY_FLAGS_START + 0x25) // Unused Flag
#define FLAG_UNUSED_0x946                           (DAILY_FLAGS_START + 0x26) // Unused Flag
#define FLAG_UNUSED_0x947                           (DAILY_FLAGS_START + 0x27) // Unused Flag
#define FLAG_UNUSED_0x948                           (DAILY_FLAGS_START + 0x28) // Unused Flag
#define FLAG_UNUSED_0x949                           (DAILY_FLAGS_START + 0x29) // Unused Flag
#define FLAG_UNUSED_0x94A                           (DAILY_FLAGS_START + 0x2A) // Unused Flag
#define FLAG_UNUSED_0x94B                           (DAILY_FLAGS_START + 0x2B) // Unused Flag
#define FLAG_UNUSED_0x94C                           (DAILY_FLAGS_START + 0x2C) // Unused Flag
#define FLAG_UNUSED_0x94D                           (DAILY_FLAGS_START + 0x2D) // Unused Flag
#define FLAG_UNUSED_0x94E                           (DAILY_FLAGS_START + 0x2E) // Unused Flag
#define FLAG_UNUSED_0x94F                           (DAILY_FLAGS_START + 0x2F) // Unused Flag
#define FLAG_UNUSED_0x950                           (DAILY_FLAGS_START + 0x30) // Unused Flag
#define FLAG_UNUSED_0x951                           (DAILY_FLAGS_START + 0x31) // Unused Flag
#define FLAG_UNUSED_0x952                           (DAILY_FLAGS_START + 0x32) // Unused Flag
#define FLAG_UNUSED_0x953                           (DAILY_FLAGS_START + 0x33) // Unused Flag
#define FLAG_UNUSED_0x954                           (DAILY_FLAGS_START + 0x34) // Unused Flag
#define FLAG_UNUSED_0x955                           (DAILY_FLAGS_START + 0x35) // Unused Flag
#define FLAG_UNUSED_0x956                           (DAILY_FLAGS_START + 0x36) // Unused Flag
#define FLAG_UNUSED_0x957                           (DAILY_FLAGS_START + 0x37) // Unused Flag
#define FLAG_UNUSED_0x958                           (DAILY_FLAGS_START + 0x38) // Unused Flag
#define FLAG_UNUSED_0x959                           (DAILY_FLAGS_START + 0x39) // Unused Flag
#define FLAG_UNUSED_0x95A                           (DAILY_FLAGS_START + 0x3A) // Unused Flag
#define FLAG_UNUSED_0x95B                           (DAILY_FLAGS_START + 0x3B) // Unused Flag
#define FLAG_UNUSED_0x95C                           (DAILY_FLAGS_START + 0x3C) // Unused Flag
#define FLAG_UNUSED_0x95D                           (DAILY_FLAGS_START + 0x3D) // Unused Flag
#define FLAG_UNUSED_0x95E                           (DAILY_FLAGS_START + 0x3E) // Unused Flag
#define FLAG_UNUSED_0x95F                           (DAILY_FLAGS_START + 0x3F) // Unused Flag
#define DAILY_FLAGS_END                             (FLAG_UNUSED_0x95F + (7 - FLAG_UNUSED_0x95F % 8))
#define NUM_DAILY_FLAGS                             (DAILY_FLAGS_END - DAILY_FLAGS_START + 1)

#define FLAGS_COUNT (DAILY_FLAGS_END + 1)

// Project Jade (G3-l): extra saved flags, kept in SaveBlock3's jadeExtraFlags (src/event_data.c GetFlagPointer). Saves
// from before them load every one as unset. Numbered right after the daily flags, so a hidden item can use one (its
// flag is stored as a 13-bit offset from FLAG_HIDDEN_ITEMS_START). `placements apply` gives them out to placed items
// and statics once the free flags above run out, and writes their names between the two markers below.
#define JADE_EXTRA_FLAGS_START                      0x960
#define JADE_EXTRA_FLAGS_COUNT                      512
#define JADE_EXTRA_FLAGS_END                        (JADE_EXTRA_FLAGS_START + JADE_EXTRA_FLAGS_COUNT - 1) // 0xB5F
// placements apply: extra flags begin (generated, don't edit)
#define FLAG_JADE_STATIC_22_HIDE 0x960 // Project Jade (G3-h, placements apply): Kadabra on Granite Cave B 2F, hidden
#define FLAG_JADE_STATIC_22_CAUGHT 0x961 // Project Jade (G3-h, placements apply): Kadabra on Granite Cave B 2F, caught
#define FLAG_JADE_ITEM_111 0x962 // Project Jade (G3-i, placements apply): Gengarite on Mt Pyre Exterior, found
#define FLAG_JADE_ITEM_112 0x963 // Project Jade (G3-i, placements apply): Banettite on Mt Pyre 4F, found
#define FLAG_JADE_ITEM_113 0x964 // Project Jade (G3-i, placements apply): Chimechite on Mt Pyre Summit, found
#define FLAG_JADE_ITEM_114 0x965 // Project Jade (G3-i, placements apply): Absolite on Route 120, found
#define FLAG_JADE_ITEM_115 0x966 // Project Jade (G3-i, placements apply): Absolite Z on Route 119, found
#define FLAG_JADE_ITEM_116 0x967 // Project Jade (G3-i, placements apply): Skarmorite on Route 119, found
#define FLAG_JADE_ITEM_117 0x968 // Project Jade (G3-i, placements apply): Cameruptite on Jagged Pass, found
#define FLAG_JADE_ITEM_118 0x969 // Project Jade (G3-i, placements apply): Glalitite on Shoal Cave Low Tide Ice Room, found
#define FLAG_JADE_ITEM_119 0x96A // Project Jade (G3-i, placements apply): Froslassite on Shoal Cave Low Tide Lower Room, found
#define FLAG_JADE_ITEM_120 0x96B // Project Jade (G3-i, placements apply): Victreebelite on Safari Zone Northwest, found
#define FLAG_JADE_ITEM_121 0x96C // Project Jade (G3-i, placements apply): Pinsirite on Safari Zone North, found
#define FLAG_JADE_ITEM_122 0x96D // Project Jade (G3-i, placements apply): Heracronite on Safari Zone Northeast, found
#define FLAG_JADE_ITEM_123 0x96E // Project Jade (G3-i, placements apply): Kangaskhanite on Safari Zone Southwest, found
#define FLAG_JADE_ITEM_124 0x96F // Project Jade (G3-i, placements apply): Beedrillite on Safari Zone Southeast, found
#define FLAG_JADE_ITEM_125 0x970 // Project Jade (G3-i, placements apply): Slowbronite on Route 124, found
#define FLAG_JADE_ITEM_126 0x971 // Project Jade (G3-i, placements apply): Starminite on Route 127, found
#define FLAG_JADE_ITEM_127 0x972 // Project Jade (G3-i, placements apply): Sharpedonite on Route 133, found
#define FLAG_JADE_ITEM_128 0x973 // Project Jade (G3-i, placements apply): Manectite on New Mauville Inside, found
#define FLAG_JADE_ITEM_129 0x974 // Project Jade (G3-i, placements apply): Ampharosite on New Mauville Inside, found
#define FLAG_JADE_ITEM_130 0x975 // Project Jade (G3-i, placements apply): Raichunite X on New Mauville Inside, found
#define FLAG_JADE_ITEM_131 0x976 // Project Jade (G3-i, placements apply): Raichunite Y on New Mauville Inside, found
#define FLAG_JADE_ITEM_132 0x977 // Project Jade (G3-i, placements apply): Pidgeotite on Fortree City, found
#define FLAG_JADE_ITEM_133 0x978 // Project Jade (G3-i, placements apply): Aerodactylite on Route 111, found
#define FLAG_JADE_ITEM_134 0x979 // Project Jade (G3-i, placements apply): Houndoominite on Route 111, found
#define FLAG_JADE_ITEM_135 0x97A // Project Jade (G3-i, placements apply): Tyranitarite on Desert Underpass, found
#define FLAG_JADE_ITEM_136 0x97B // Project Jade (G3-i, placements apply): Alakazite on Sootopolis City, found
#define FLAG_JADE_ITEM_137 0x97C // Project Jade (G3-i, placements apply): Medichamite on Sootopolis City, found
#define FLAG_JADE_ITEM_138 0x97D // Project Jade (G3-i, placements apply): Galladite on Cave Of Origin 1F, found
#define FLAG_JADE_ITEM_139 0x97E // Project Jade (G3-i, placements apply): Rocky Helmet on Verdanturf Petalburg Glade, found
#define FLAG_JADE_ITEM_140 0x97F // Project Jade (G3-i, placements apply): Bottle Cap on Verdanturf Petalburg Glade, found
#define FLAG_JADE_ITEM_141 0x980 // Project Jade (G3-i, placements apply): PP Max on Rustboro Petalburg Lake, found
#define FLAG_JADE_ITEM_142 0x981 // Project Jade (G3-i, placements apply): Choice Specs on Rustboro Petalburg Lake, found
#define FLAG_JADE_ITEM_143 0x982 // Project Jade (G3-i, placements apply): Ability Capsule on Oldale Verdanturf Spring, found
#define FLAG_JADE_ITEM_144 0x983 // Project Jade (G3-i, placements apply): Leftovers on Oldale Verdanturf Spring, found
#define FLAG_JADE_ITEM_145 0x984 // Project Jade (G3-i, placements apply): Black Sludge on Verdanturf Rustboro Hollow, found
#define FLAG_JADE_ITEM_146 0x985 // Project Jade (G3-i, placements apply): Toxic Orb on Verdanturf Rustboro Hollow, found
#define FLAG_JADE_ITEM_147 0x986 // Project Jade (G3-i, placements apply): Lucky Egg on Verdanturf Mauville Meadow, found
#define FLAG_JADE_ITEM_148 0x987 // Project Jade (G3-i, placements apply): Muscle Band on Petalburg Rustboro Clearing, found
#define FLAG_JADE_ITEM_149 0x988 // Project Jade (G3-i, placements apply): Heat Rock on Lavaridge Verdanturf Trail, found
#define FLAG_JADE_ITEM_150 0x989 // Project Jade (G3-i, placements apply): Rare Candy on Lavaridge Verdanturf Trail, found
#define FLAG_JADE_ITEM_151 0x98A // Project Jade (G3-i, placements apply): Ability Patch on Lavaridge Verdanturf Trail North, found
#define FLAG_JADE_ITEM_152 0x98B // Project Jade (G3-i, placements apply): Expert Belt on Lavaridge Verdanturf Trail North, found
#define FLAG_JADE_ITEM_153 0x98C // Project Jade (G3-i, placements apply): Ability Patch on Mauville Fortree Gorge, found
#define FLAG_JADE_ITEM_154 0x98D // Project Jade (G3-i, placements apply): Choice Scarf on Mauville Fortree Gorge, found
#define FLAG_JADE_ITEM_155 0x98E // Project Jade (G3-i, placements apply): Focus Sash on Fortree Lilycove Jungle, found
#define FLAG_JADE_ITEM_156 0x98F // Project Jade (G3-i, placements apply): Life Orb on Fortree Lilycove Jungle, found
#define FLAG_JADE_ITEM_157 0x990 // Project Jade (G3-i, placements apply): Bottle Cap on Fortree Lilycove Jungle North, found
#define FLAG_JADE_ITEM_158 0x991 // Project Jade (G3-i, placements apply): Eviolite on Littleroot Slateport Coast, found
#define FLAG_JADE_ITEM_159 0x992 // Project Jade (G3-i, placements apply): Light Clay on Littleroot Slateport Coast, found
#define FLAG_JADE_ITEM_160 0x993 // Project Jade (G3-i, placements apply): Choice Band on Littleroot Slateport Coast North, found
#define FLAG_JADE_ITEM_161 0x994 // Project Jade (G3-i, placements apply): Bottle Cap on Littleroot Slateport Coast North, found
#define FLAG_JADE_ITEM_162 0x995 // Project Jade (G3-i, placements apply): Ability Capsule on Littleroot Slateport Sky Island, found
#define FLAG_JADE_ITEM_163 0x996 // Project Jade (G3-i, placements apply): Gold Bottle Cap on Littleroot Slateport Sky Island, found
#define FLAG_JADE_ITEM_164 0x997 // Project Jade (G3-i, placements apply): Smooth Rock on Mauville Slateport Dunes, found
#define FLAG_JADE_ITEM_165 0x998 // Project Jade (G3-i, placements apply): Air Balloon on Mauville Slateport Dunes, found
#define FLAG_JADE_ITEM_166 0x999 // Project Jade (G3-i, placements apply): Shell Bell on Mauville Slateport Lagoon, found
#define FLAG_JADE_ITEM_167 0x99A // Project Jade (G3-i, placements apply): Eject Button on Mauville Slateport Lagoon, found
#define FLAG_JADE_ITEM_168 0x99B // Project Jade (G3-i, placements apply): Weakness Policy on Pacifidlog Lilycove Rock, found
#define FLAG_JADE_ITEM_169 0x99C // Project Jade (G3-i, placements apply): Flame Orb on Pacifidlog Lilycove Rock, found
#define FLAG_JADE_ITEM_170 0x99D // Project Jade (G3-i, placements apply): Safety Goggles on Pacifidlog Lilycove Sandbanks, found
#define FLAG_JADE_ITEM_171 0x99E // Project Jade (G3-i, placements apply): Assault Vest on Pacifidlog Lilycove Sandbanks, found
#define FLAG_JADE_ITEM_172 0x99F // Project Jade (G3-i, placements apply): Dusk Stone on Abandoned Ship Rooms 2 B 1F, found
#define FLAG_JADE_ITEM_173 0x9A0 // Project Jade (G3-i, placements apply): Linking Cord on New Mauville Inside, found
#define FLAG_JADE_ITEM_174 0x9A1 // Project Jade (G3-i, placements apply): Razor Fang on Route 111 Dig Site, found
#define FLAG_JADE_ITEM_175 0x9A2 // Project Jade (G3-i, placements apply): TM129 High Horsepower on Route 111 Dig Site, found
#define FLAG_JADE_ITEM_176 0x9A3 // Project Jade (G3-i, placements apply): TM132 Stone Edge on Route 111 Dig Site, found
#define FLAG_JADE_ITEM_177 0x9A4 // Project Jade (G3-i, placements apply): Big Mushroom on Petalburg Woods, found
#define FLAG_JADE_STATIC_23_HIDE 0x9A5 // Project Jade (G3-h, placements apply): Eevee on Route 117 Thicket Hollow, hidden
#define FLAG_JADE_STATIC_23_CAUGHT 0x9A6 // Project Jade (G3-h, placements apply): Eevee on Route 117 Thicket Hollow, caught
#define FLAG_JADE_STATIC_24_HIDE 0x9A7 // Project Jade (G3-h, placements apply): Larvesta on Route 119 Sun Glade, hidden
#define FLAG_JADE_STATIC_24_CAUGHT 0x9A8 // Project Jade (G3-h, placements apply): Larvesta on Route 119 Sun Glade, caught
#define FLAG_JADE_STATIC_25_HIDE 0x9A9 // Project Jade (G3-h, placements apply): Sneasel on Route 123 Old Orchard, hidden
#define FLAG_JADE_STATIC_25_CAUGHT 0x9AA // Project Jade (G3-h, placements apply): Sneasel on Route 123 Old Orchard, caught
#define FLAG_JADE_ITEM_178 0x9AB // Project Jade (G3-i, placements apply): Razor Fang on Route 123 Old Orchard, found
#define FLAG_JADE_ITEM_179 0x9AC // Project Jade (G3-i, placements apply): TM094 Gunk Shot on Route 119 Sun Glade, found
#define FLAG_JADE_ITEM_180 0x9AD // Project Jade (G3-i, placements apply): Soothe Bell on Route 117 Thicket Hollow, found
#define FLAG_JADE_ITEM_181 0x9AE // Project Jade (G3-i, placements apply): Razor Claw on Route 123 Old Orchard, found
#define FLAG_JADE_STATIC_26_HIDE 0x9AF // Project Jade (G3-h, placements apply): Riolu on Route 115 Paddock Den, hidden
#define FLAG_JADE_STATIC_26_CAUGHT 0x9B0 // Project Jade (G3-h, placements apply): Riolu on Route 115 Paddock Den, caught
#define FLAG_JADE_STATIC_27_HIDE 0x9B1 // Project Jade (G3-h, placements apply): Heracross on Route 118 Honey Clearing, hidden
#define FLAG_JADE_STATIC_27_CAUGHT 0x9B2 // Project Jade (G3-h, placements apply): Heracross on Route 118 Honey Clearing, caught
#define FLAG_JADE_ITEM_182 0x9B3 // Project Jade (G3-i, placements apply): Black Belt on Route 115 Paddock Den, found
#define FLAG_JADE_ITEM_183 0x9B4 // Project Jade (G3-i, placements apply): Silver Powder on Route 118 Honey Clearing, found
#define FLAG_JADE_ITEM_184 0x9B5 // Project Jade (G3-i, placements apply): Damp Rock on Route 121 Wet Hollow, found
#define FLAG_JADE_ITEM_185 0x9B6 // Project Jade (G3-i, placements apply): Never-Melt Ice on Shoal Cave Frozen Vault, found
#define FLAG_JADE_STATIC_28_HIDE 0x9B7 // Project Jade (G3-h, placements apply): Goomy on Route 121 Wet Hollow, hidden
#define FLAG_JADE_STATIC_28_CAUGHT 0x9B8 // Project Jade (G3-h, placements apply): Goomy on Route 121 Wet Hollow, caught
#define FLAG_JADE_STATIC_29_HIDE 0x9B9 // Project Jade (G3-h, placements apply): Amaura on Shoal Cave Frozen Vault, hidden
#define FLAG_JADE_STATIC_29_CAUGHT 0x9BA // Project Jade (G3-h, placements apply): Amaura on Shoal Cave Frozen Vault, caught
// placements apply: extra flags end
// Hand-given extra flags, from the top of the range down (placements apply leaves any number defined here alone).
#define FLAG_JADE_KARP_TRADED                       0xB5F // Project Jade (G19-i): the Dewford fisherman traded his shiny Feebas for a shiny XL Magikarp and retired
#define FLAG_JADE_DAYCARE_DEPOSITED                 0xB5E // Project Jade (G19-i): the player has left a Pokémon at the Route 117 Day-Care at least once (A Hot Delivery)
#define FLAG_JADE_MEGA_MET_TRAVELLER               0xB5D // Project Jade (G19-j): the traveller in the League lobby has told the player about the Mega Stones they give
#define FLAG_JADE_MEGA_MET_BIRCH                   0xB5C // Project Jade (G19-j): Prof. Birch has told the player about the Mega Stones they give
#define FLAG_JADE_MEGA_MET_STEVEN                  0xB5B // Project Jade (G19-j): Steven in Meteor Falls has told the player about the Mega Stones they give
#define FLAG_JADE_MEGA_MET_ELDER                   0xB5A // Project Jade (G19-j): the dragon elder in Meteor Falls has told the player about the Mega Stones they give
#define FLAG_JADE_MEGA_MET_COZMO                   0xB59 // Project Jade (G19-j): Prof. Cozmo has told the player about the Mega Stones they give
#define FLAG_JADE_MEGA_MET_MR_STONE                0xB58 // Project Jade (G19-j): Mr. Stone has told the player about the Mega Stones they give
#define FLAG_JADE_FOUND_VERDANTURF_PETALBURG_GLADE 0xB57 // Project Jade (G25-g): the player has landed in the hidden glade between Verdanturf and Petalburg
#define FLAG_JADE_FOUND_RUSTBORO_PETALBURG_LAKE     0xB56 // Project Jade (G25-g): the player has landed in this hidden place
#define FLAG_JADE_FOUND_OLDALE_VERDANTURF_SPRING    0xB55 // Project Jade (G25-g): the player has landed in this hidden place
#define FLAG_JADE_FOUND_VERDANTURF_RUSTBORO_HOLLOW  0xB54 // Project Jade (G25-g): the player has landed in this hidden place
#define FLAG_JADE_FOUND_VERDANTURF_MAUVILLE_MEADOW  0xB53 // Project Jade (G25-g): the player has landed in this hidden place
#define FLAG_JADE_FOUND_PETALBURG_RUSTBORO_CLEARING 0xB52 // Project Jade (G25-g): the player has landed in this hidden place
#define FLAG_JADE_FOUND_LAVARIDGE_VERDANTURF_TRAIL  0xB51 // Project Jade (G25-h): the player has landed in this hidden place
#define FLAG_JADE_FOUND_MAUVILLE_FORTREE_GORGE      0xB50 // Project Jade (G25-i): the player has landed in this hidden place
#define FLAG_JADE_FOUND_FORTREE_LILYCOVE_JUNGLE     0xB4F // Project Jade (G25-j): the player has landed in this hidden place
#define FLAG_JADE_HEARD_OF_TREECKO_VILLAGE          0xB4E // Project Jade (G25-j): the explorer in the gorge told of Treecko Village; before that its landing has no "???"
#define FLAG_JADE_WEATHER_TAIL_TOLD                 0xB4D // Project Jade (G25-j): the Weather Institute's scientist knows where the lost Castform is
#define FLAG_JADE_FOUND_LITTLEROOT_SLATEPORT_COAST  0xB4C // Project Jade (G25-k): the player has landed in this hidden place
#define FLAG_JADE_FOUND_LITTLEROOT_SLATEPORT_SKY_ISLAND 0xB4B // Project Jade (G25-k): the player has landed in this hidden place
#define FLAG_JADE_SEEN_SKY_ISLAND_SHADOW            0xB4A // Project Jade (G25-k): the player surfed into the island's shadow off the hidden coast; before that the island isn't in the sky
#define FLAG_JADE_FOUND_MAUVILLE_SLATEPORT_DUNES    0xB49 // Project Jade (G25-l): the player has landed in this hidden place
#define FLAG_JADE_FOUND_MAUVILLE_SLATEPORT_LAGOON   0xB48 // Project Jade (G25-l): the player has landed in this hidden place
#define FLAG_JADE_FOUND_PACIFIDLOG_LILYCOVE_ROCK    0xB47 // Project Jade (G25-l): the player has landed in this hidden place
#define FLAG_JADE_FOUND_PACIFIDLOG_LILYCOVE_SANDBANKS 0xB46 // Project Jade (G25-l): the player has landed in this hidden place
#define FLAG_JADE_ATLAS_CAVE_OPEN                   0xB45 // Project Jade (G25-l): the Pacifidlog-Lilycove Rock gave way, its cave is open (all three Regis caught)
#define FLAG_JADE_ATLAS_WALL_OPEN                   0xB44 // Project Jade (G25-l): the braille wall in that cave became a door
#define FLAG_JADE_DEFEATED_REGIGIGAS                0xB43 // Project Jade (G19-k): Regigigas in Atlas' Lair was defeated or caught
#define FLAG_JADE_HEARD_FORGOTTEN_REGIS             0xB42 // Project Jade (G19-k): the small braille in Atlas' Lair was read: the Forgotten Regis' hunt is on
#define FLAG_JADE_STORM_CAVE_FOUND                  0xB41 // Project Jade (G19-k): lightning showed the cave on Route 134
#define FLAG_JADE_DEFEATED_REGIELEKI                0xB37 // Project Jade (G19-k): Regieleki in that cave was defeated or caught
#define FLAG_JADE_DEFEATED_REGIDRAGO                0xB36 // Project Jade (G19-k): Regidrago in that cave was defeated or caught
#define FLAG_JADE_DEFEATED_ARTICUNO                 0xB35 // Project Jade (G19-r): the soaring Articuno was caught, or defeated and not back yet
#define FLAG_JADE_DEFEATED_ZAPDOS                   0xB34 // Project Jade (G19-r): the same for Zapdos
#define FLAG_JADE_DEFEATED_MOLTRES                  0xB33 // Project Jade (G19-r): the same for Moltres
#define FLAG_JADE_HEARD_ARTICUNO                    0xB32 // Project Jade (G19-r): Articuno's cry was heard in the sky this season
#define FLAG_JADE_HEARD_ZAPDOS                      0xB31 // Project Jade (G19-r): the same for Zapdos
#define FLAG_JADE_HEARD_MOLTRES                     0xB30 // Project Jade (G19-r): the same for Moltres
#define FLAG_JADE_LUGIA_STIRRED                     0xB2F // Project Jade (G19-s): "Far below the waves..." was shown in the sky after the third bird
#define FLAG_JADE_LUGIA_SHADOW_SEEN                 0xB2E // Project Jade (G19-s): Lugia's shadow passed on Underwater Route 126; it rests in the trench
#define FLAG_JADE_DEFEATED_LUGIA                    0xB2D // Project Jade (G19-s): Lugia was caught, or defeated and not back yet
#define FLAG_JADE_HOOH_FAN_AHEAD                    0xB2C // Project Jade (G19-t): The Rainbow Wing's Pokéfan has run into Mt. Chimney's hidden cave
#define FLAG_JADE_SURF_RACE_TRIED                   0xB2B // Project Jade (G30): the surf race at Slateport's beach has been run once (its quests show)
#define FLAG_JADE_SURF_RACE_RULES                   0xB2A // Project Jade (G30-j): the surf race organiser has explained the rules once (next free going down: 0xB25)
#define FLAG_JADE_DEFEATED_HO_OH                    0xB29 // Project Jade (G13-m): the soaring Ho-Oh over Mt. Pyre was caught, or defeated and not back yet
#define FLAG_JADE_SOAR_AFTER_RAIN                   0xB28 // Project Jade (G13-m): the player has walked in rain since the last flight; the next flight brings Ho-Oh's rainbow
#define FLAG_JADE_MIRAGE_MEWTWO_MET                 0xB27 // Project Jade (G13-n): Mewtwo has appeared on its Mirage island once (caught, beaten or fled: never again)
#define FLAG_JADE_WALLY_MOSSDEEP                    0xB26 // Project Jade (G5-s): Wally has battled the player at Mossdeep's beach stairs
#define FLAG_JADE_SIM_THANKED                       0xB25 // Project Jade (G34): the Space Center has thanked the player and told of the simulation chamber
#define FLAG_JADE_DIG_SITE_GUARDS                   0xB24 // Project Jade (G3-n, H3): the buried dig site's two Sandslash were beaten or caught
#define FLAG_JADE_DIG_SITE_FOSSIL                   0xB23 // Project Jade (G3-n, H3): the other fossil was dug out of the dig site
#define FLAG_JADE_SMART_WILD                        0xB22 // Project Jade (G3-p): WE_SMART_WILD_AI_FLAG: set by a script around a wild battle whose Pokémon should think like a trainer's
#define FLAG_JADE_BUSH_G2                           0xB21 // Project Jade (G3-p): Secret Power opened the bush to Route 117's thicket hollow
#define FLAG_JADE_BUSH_G3                           0xB20 // Project Jade (G3-p): Secret Power opened the bush to Route 119's sun glade
#define FLAG_JADE_BUSH_G4                           0xB1F // Project Jade (G3-p): Secret Power opened the bush to Route 123's old orchard
#define FLAG_JADE_BUSH_K1                           0xB1E // Project Jade (G3-p): Secret Power opened the bush to Route 117's Kecleon room
#define FLAG_JADE_BUSH_K2                           0xB1D // Project Jade (G3-p): Secret Power opened the bush to Route 114's Kecleon room
#define FLAG_JADE_BUSH_K3                           0xB1C // Project Jade (G3-p): Secret Power opened the bush to Route 119's Kecleon room
#define FLAG_JADE_BUSH_K4                           0xB1B // Project Jade (G3-p): Secret Power opened the bush to Route 120's Kecleon room
#define FLAG_JADE_BUSH_K5                           0xB1A // Project Jade (G3-p): Secret Power opened the bush to Route 123's Kecleon room
#define FLAG_JADE_KECLEON_K1_DONE                   0xB19 // Project Jade (G3-p): Route 117's Kecleon room: its Kecleon was beaten or caught (hides it)
#define FLAG_JADE_KECLEON_K2_DONE                   0xB18 // Project Jade (G3-p): Route 114's Kecleon room: its Kecleon was beaten or caught (hides it)
#define FLAG_JADE_KECLEON_K3_DONE                   0xB17 // Project Jade (G3-p): Route 119's Kecleon room: its Kecleon was beaten or caught (hides it)
#define FLAG_JADE_KECLEON_K4_DONE                   0xB16 // Project Jade (G3-p): Route 120's Kecleon room: its Kecleon was beaten or caught (hides it)
#define FLAG_JADE_KECLEON_K5_DONE                   0xB15 // Project Jade (G3-p): Route 123's Kecleon room: its Kecleon was beaten or caught (hides it)
#define FLAG_JADE_KECLEON_K1_ITEM                   0xB14 // Project Jade (G3-p): Route 117's Kecleon room: the thrown item is hidden (before the battle) or picked up
#define FLAG_JADE_KECLEON_K2_ITEM                   0xB13 // Project Jade (G3-p): Route 114's Kecleon room: the thrown item is hidden (before the battle) or picked up
#define FLAG_JADE_KECLEON_K3_ITEM                   0xB12 // Project Jade (G3-p): Route 119's Kecleon room: the thrown item is hidden (before the battle) or picked up
#define FLAG_JADE_KECLEON_K4_ITEM                   0xB11 // Project Jade (G3-p): Route 120's Kecleon room: the thrown item is hidden (before the battle) or picked up
#define FLAG_JADE_KECLEON_K5_ITEM                   0xB10 // Project Jade (G3-p): Route 123's Kecleon room: the thrown item is hidden (before the battle) or picked up
#define FLAG_JADE_BUSH_G5                           0xB0F // Project Jade (G3-p): Secret Power opened the bush to Route 115's paddock den
#define FLAG_JADE_BUSH_G6                           0xB0E // Project Jade (G3-p): Secret Power opened the bush to Route 118's honey clearing
#define FLAG_JADE_BUSH_G7                           0xB0D // Project Jade (G3-p): Secret Power opened the bush to Route 121's wet hollow
#define FLAG_JADE_BUSH_K6                           0xB0C // Project Jade (G3-p): Secret Power opened the bush to Route 110's Kecleon room
#define FLAG_JADE_BUSH_K7                           0xB0B // Project Jade (G3-p): Secret Power opened the bush to Route 121's Kecleon room
#define FLAG_JADE_KECLEON_K6_DONE                   0xB0A // Project Jade (G3-p): Route 110's Kecleon room: its Kecleon was beaten or caught (hides it)
#define FLAG_JADE_KECLEON_K7_DONE                   0xB09 // Project Jade (G3-p): Route 121's Kecleon room: its Kecleon was beaten or caught (hides it)
#define FLAG_JADE_KECLEON_K6_ITEM                   0xB08 // Project Jade (G3-p): Route 110's Kecleon room: the thrown item is hidden (before the battle) or picked up
#define FLAG_JADE_KECLEON_K7_ITEM                   0xB07 // Project Jade (G3-p): Route 121's Kecleon room: the thrown item is hidden (before the battle) or picked up (next Jade flags below)
#define FLAG_JADE_P2_MUSHROOM_1                   0xB06 // Project Jade (G19-w): Spores in the woods: the first Tiny Mushroom was picked in Petalburg Woods
#define FLAG_JADE_P2_MUSHROOM_2                   0xB05 // Project Jade (G19-w): Spores in the woods: the second Tiny Mushroom
#define FLAG_JADE_P2_MUSHROOM_3                   0xB04 // Project Jade (G19-w): Spores in the woods: the third Tiny Mushroom
#define FLAG_JADE_P2_PAGE_2                       0xB03 // Project Jade (G19-w): The wind took my homework: the page in the Cutters' house was found
#define FLAG_JADE_P2_PAGE_3                       0xB02 // Project Jade (G19-w): The wind took my homework: the Wingull on Route 104 dropped its page
#define FLAG_JADE_P2_SHOWN_BEAUTIFLY              0xB01 // Project Jade (G19-w): Which way will it grow?: a Beautifly was shown to the Route 104 boys
#define FLAG_JADE_P2_SHOWN_DUSTOX                 0xB00 // Project Jade (G19-w): Which way will it grow?: a Dustox was shown to the Route 104 boys
#define FLAG_JADE_P2_GLINT_1                      0xAFF // Project Jade (G19-w): The Sableye's stash: the first glint on Granite Cave B1F was found
#define FLAG_JADE_P2_GLINT_2                      0xAFE // Project Jade (G19-w): The Sableye's stash: the second glint
#define FLAG_JADE_P2_GLINT_3                      0xAFD // Project Jade (G19-w): The Sableye's stash: the third glint
#define FLAG_JADE_P2_SABLEYE                      0xAFC // Project Jade (G19-w): The Sableye's stash: the Sableye was beaten or caught
#define FLAG_JADE_P2_PARCEL_DAYCARE               0xAFB // Project Jade (G19-w): Rydel's rush: the Route 117 Day-Care's parcel was delivered
#define FLAG_JADE_P2_PARCEL_VERDANTURF            0xAFA // Project Jade (G19-w): Rydel's rush: Verdanturf Mart's parcel was delivered
#define FLAG_JADE_P2_PARCEL_SLATEPORT             0xAF9 // Project Jade (G19-w): Rydel's rush: Slateport market's parcel was delivered
#define FLAG_JADE_P2_PARCEL_FORTREE               0xAF8 // Project Jade (G19-w): Rydel's rush II: Fortree Mart's parcel was delivered
#define FLAG_JADE_P2_SPINDA_FOUND                 0xAF7 // Project Jade (G19-w): Lost in the ash: her Spinda was found
#define FLAG_JADE_P2_EMBER                        0xAF6 // Project Jade (G19-w): The Torkoal's smoke: the ember behind Fiery Path's boulders was taken
#define FLAG_JADE_P2_PHOTO                        0xAF5 // Project Jade (G19-w): The summit photo: the Numel's photo at Mt. Chimney's crater was taken
#define FLAG_JADE_P2_TRAPINCH                     0xAF4 // Project Jade (G19-w): Lost in the sandstorm: the Trapinch by the dig site was beaten or caught
#define FLAG_JADE_P2_LOUDRED                      0xAF3 // Project Jade (G19-w): Noise after dark: Rusturf Tunnel's Loudred was beaten or caught
#define FLAG_JADE_P2_LOG_2                        0xAF2 // Project Jade (G19-w): The ship's log: the second page was found
#define FLAG_JADE_P2_LOG_3                        0xAF1 // Project Jade (G19-w): The ship's log: the third page
#define FLAG_JADE_P2_LOG_4                        0xAF0 // Project Jade (G19-w): The ship's log: the fourth page
#define FLAG_JADE_P2_BANETTE                      0xAEF // Project Jade (G19-w): The ship's log: the Banette in the flooded cabin was beaten or caught
#define FLAG_JADE_P2_ROCK_DAMP                    0xAEE // Project Jade (G19-w): Weather watch: the Damp Rock was given
#define FLAG_JADE_P2_ROCK_HEAT                    0xAED // Project Jade (G19-w): Weather watch: the Heat Rock was given
#define FLAG_JADE_P2_ROCK_ICY                     0xAEC // Project Jade (G19-w): Weather watch: the Icy Rock was given
#define FLAG_JADE_P2_ROCK_SMOOTH                  0xAEB // Project Jade (G19-w): Weather watch: the Smooth Rock was given
// Project Jade (G19-w): the weekly requests' week stamps, 5 flags each (src/jade_plan2.c): 0xACD-0xAEA
#define FLAG_JADE_P2_WEEK_STAMPS                  0xACD
#define FLAG_JADE_P2_WEEK_STAMPS_COUNT            30
#define FLAG_JADE_P2_LOG_1                        0xACC // Project Jade (G19-w): The ship's log: the first page was found (the quest starts)
// (Project Jade G19-w: next free going down: 0xACB)
#define FLAG_JADE_ABSOL_MESSENGER_CAUGHT            0xB40 // Project Jade (G19-e): the Bad Omen's Absol was caught on Route 120
#define FLAG_JADE_OPEN_BALL_STONE_1                 0xB3F // Project Jade (G25-d): The ball that wouldn't close: Route 116's first stone was examined
#define FLAG_JADE_OPEN_BALL_STONE_2                 0xB3E // Project Jade (G25-d): ... the second stone
#define FLAG_JADE_OPEN_BALL_STONE_3                 0xB3D // Project Jade (G25-d): ... the third stone
#define FLAG_JADE_OPEN_BALL_NOSEPASS_HOME           0xB3C // Project Jade (G25-d): the old Nosepass went home to the Rustboro engineer
#define FLAG_JADE_BOTTLE_1                          0xB3B // Project Jade (G25-d): Letters in bottles: the bottle on Dewford's beach was picked up
#define FLAG_JADE_BOTTLE_2                          0xB3A // Project Jade (G25-d): ... the bottle on Route 109's beach
#define FLAG_JADE_BOTTLE_3                          0xB39 // Project Jade (G25-d): ... the bottle on Route 104's beach
#define FLAG_JADE_WAVE_PEARL                        0xB38 // Project Jade (G25-e): The wave that went back: the Wailord's Big Pearl on Route 118's islet was picked up

// Special Flags (Stored in EWRAM (sSpecialFlags), not in the SaveBlock)
#define SPECIAL_FLAGS_START                     0x4000
#define FLAG_HIDE_MAP_NAME_POPUP                (SPECIAL_FLAGS_START + 0x0)
#define FLAG_DONT_TRANSITION_MUSIC              (SPECIAL_FLAGS_START + 0x1)
#define FLAG_ENABLE_MULTI_CORRIDOR_DOOR         (SPECIAL_FLAGS_START + 0x2)
#define FLAG_JADE_DEXNAV_SEARCHING              (SPECIAL_FLAGS_START + 0x3) // Project Jade (G14): DN_FLAG_SEARCHING, a DexNav search is running (not saved)
#define FLAG_STORING_ITEMS_IN_PYRAMID_BAG       (SPECIAL_FLAGS_START + 0x4)
#define FLAG_SAFE_FOLLOWER_MOVEMENT             (SPECIAL_FLAGS_START + 0x5) // When set, applymovement does not put the follower inside a pokeball
                                                                            // Also, scripted movements on the player will move follower(s), too
// FLAG_SPECIAL_FLAG_0x4005 - 0x407F also exist and are unused
#define SPECIAL_FLAGS_END                       (SPECIAL_FLAGS_START + 0x7F)
#define NUM_SPECIAL_FLAGS                       (SPECIAL_FLAGS_END - SPECIAL_FLAGS_START + 1)

// Temp flag aliases
#define FLAG_TEMP_SKIP_GABBY_INTERVIEW          FLAG_TEMP_1
#define FLAG_TEMP_REGICE_PUZZLE_STARTED         FLAG_TEMP_2
#define FLAG_TEMP_REGICE_PUZZLE_FAILED          FLAG_TEMP_3
#define FLAG_TEMP_HIDE_FOLLOWER                 FLAG_TEMP_E
#define FLAG_TEMP_HIDE_MIRAGE_ISLAND_BERRY_TREE FLAG_TEMP_11

// FRLG flags

#define FLAG_HIDE_BULBASAUR_BALL                           0
#define FLAG_HIDE_SQUIRTLE_BALL                            0
#define FLAG_HIDE_CHARMANDER_BALL                          0
#define FLAG_HIDE_OAK_IN_HIS_LAB                           0
#define FLAG_HIDE_OAK_IN_PALLET_TOWN                       0
#define FLAG_HIDE_RIVAL_IN_LAB                             0
#define FLAG_HIDE_PEWTER_CITY_GYM_GUIDE                    0
#define FLAG_HIDE_DOME_FOSSIL                              0
#define FLAG_HIDE_HELIX_FOSSIL                             0
#define FLAG_HIDE_NUGGET_BRIDGE_ROCKET                     0
#define FLAG_HIDE_BILL_CLEFAIRY                            0
#define FLAG_HIDE_BILL_HUMAN_SEA_COTTAGE                   0
#define FLAG_HIDE_TOWER_FUJI                               0
#define FLAG_HIDE_POKEHOUSE_FUJI                           0
#define FLAG_HIDE_LIFT_KEY                                 0
#define FLAG_HIDE_SILPH_SCOPE                              0
#define FLAG_HIDE_HIDEOUT_GIOVANNI                         0
#define FLAG_HIDE_TOWN_MAP                                 0
#define FLAG_HIDE_POKEDEX                                  0
#define FLAG_HIDE_CERULEAN_ROCKET                          0
#define FLAG_HIDE_CERULEAN_RIVAL                           0
#define FLAG_HIDE_SS_ANNE_RIVAL                            0
#define FLAG_HIDE_SAFFRON_ROCKETS                          0
#define FLAG_HIDE_SAFFRON_CIVILIANS                        0
#define FLAG_HIDE_SEAFOAM_1F_BOULDER_1                     0
#define FLAG_HIDE_SEAFOAM_1F_BOULDER_2                     0
#define FLAG_HIDE_SEAFOAM_B1F_BOULDER_1                    0
#define FLAG_HIDE_SEAFOAM_B1F_BOULDER_2                    0
#define FLAG_HIDE_SEAFOAM_B2F_BOULDER_1                    0
#define FLAG_HIDE_SEAFOAM_B2F_BOULDER_2                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_1                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_2                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_3                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_4                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_5                    0
#define FLAG_HIDE_SEAFOAM_B3F_BOULDER_6                    0
#define FLAG_HIDE_SEAFOAM_B4F_BOULDER_1                    0
#define FLAG_HIDE_SEAFOAM_B4F_BOULDER_2                    0
#define FLAG_HIDE_SILPH_RIVAL                              0
#define FLAG_HIDE_ROUTE_22_RIVAL                           0
#define FLAG_HIDE_PEWTER_MUSEUM_GUIDE                      0
#define FLAG_HIDE_TOWER_RIVAL                              0
#define FLAG_HIDE_MOLTRES                                  0
#define FLAG_HIDE_SILPH_ROCKETS                            0
#define FLAG_HIDE_ROUTE_12_SNORLAX                         0
#define FLAG_HIDE_VIRIDIAN_GIOVANNI                        0
#define FLAG_HIDE_OLD_AMBER                                0
#define FLAG_HIDE_EEVEE_BALL                               0
#define FLAG_HIDE_VICTORY_ROAD_2F_BOULDER                  0
#define FLAG_HIDE_VICTORY_ROAD_3F_BOULDER                  0
#define FLAG_HIDE_OAK_IN_CHAMP_ROOM                        0
#define FLAG_HIDE_GAME_CORNER_ROCKET                       0
#define FLAG_HIDE_CERULEAN_CAVE_GUARD                      0
#define FLAG_HIDE_ZAPDOS                                   0
#define FLAG_HIDE_TOWER_ROCKET_1                           0
#define FLAG_HIDE_CELADON_ROCKETS                          0
#define FLAG_HIDE_DOJO_HITMONLEE_BALL                      0
#define FLAG_HIDE_DOJO_HITMONCHAN_BALL                     0
#define FLAG_HIDE_CINNABAR_BILL                            0
#define FLAG_HIDE_UNION_ROOM_PLAYER_1                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_2                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_3                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_4                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_5                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_6                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_7                      0
#define FLAG_HIDE_UNION_ROOM_PLAYER_8                      0
#define FLAG_HIDE_CINNABAR_SEAGALLOP                       0
#define FLAG_HIDE_SAFFRON_FAN_CLUB_BLACKBELT               0
#define FLAG_HIDE_SAFFRON_FAN_CLUB_ROCKER                  0
#define FLAG_HIDE_SAFFRON_FAN_CLUB_WOMAN                   0
#define FLAG_HIDE_SAFFRON_FAN_CLUB_BEAUTY                  0
#define FLAG_HIDE_MG_DELIVERYMEN                           0
#define FLAG_HIDE_ONE_ISLAND_BILL                          0
#define FLAG_HIDE_ONE_ISLAND_POKECENTER_BILL               0
#define FLAG_HIDE_ONE_ISLAND_POKECENTER_CELIO              0
#define FLAG_HIDE_TWO_ISLAND_GAME_CORNER_BIKER             0
#define FLAG_HIDE_TWO_ISLAND_GAME_CORNER_LOSTELLE          0
#define FLAG_HIDE_LOSTELLE_IN_HER_HOME                     0
#define FLAG_0x077                                         0
#define FLAG_0x078                                         0
#define FLAG_HIDE_THREE_ISLAND_BIKERS                      0
#define FLAG_HIDE_LOSTELLE_IN_BERRY_FOREST                 0
#define FLAG_HIDE_TWO_ISLAND_WOMAN                         0
#define FLAG_HIDE_TWO_ISLAND_BEAUTY                        0
#define FLAG_HIDE_TWO_ISLAND_SUPER_NERD                    0
#define FLAG_HIDE_THREE_ISLAND_ANTIBIKERS                  0
#define FLAG_0x07F                                         0
#define FLAG_HIDE_ROUTE_16_SNORLAX                         0
#define FLAG_HIDE_MEWTWO                                   0
#define FLAG_HIDE_ARTICUNO                                 0
#define FLAG_HIDE_TOWER_ROCKET_2                           0
#define FLAG_HIDE_TOWER_ROCKET_3                           0
#define FLAG_HIDE_POWER_PLANT_ELECTRODE_1                  0
#define FLAG_HIDE_POWER_PLANT_ELECTRODE_2                  0
#define FLAG_HIDE_SS_ANNE                                  0
#define FLAG_HIDE_FIVE_ISLAND_ROCKETS                      0
#define FLAG_HIDE_MT_EMBER_EXTERIOR_ROCKETS                0
#define FLAG_HIDE_RUBY                                     0
#define FLAG_HIDE_ICEFALL_CAVE_LORELEI                     0
#define FLAG_HIDE_LORELEI_IN_HER_HOUSE                     0
#define FLAG_HIDE_ICEFALL_CAVE_ROCKETS                     0
#define FLAG_HIDE_RUIN_VALLEY_SCIENTIST                    0
#define FLAG_HIDE_SAPPHIRE                                 0
#define FLAG_HIDE_DOTTED_HOLE_SCIENTIST                    0
#define FLAG_HIDE_THREE_ISLAND_LONE_BIKER                  0
#define FLAG_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY            0
#define FLAG_HIDE_LOST_CAVE_SELPHY                         0
#define FLAG_HIDE_RESORT_GORGEOUS_SELPHY                   0
#define FLAG_HIDE_RESORT_GORGEOUS_INSIDE_SELPHY            0
#define FLAG_HIDE_SELPHYS_BUTLER                           0
#define FLAG_HIDE_FOUR_ISLAND_RIVAL                        0
#define FLAG_HIDE_SIX_ISLAND_POKECENTER_RIVAL              0
#define FLAG_HIDE_BIRTH_ISLAND_METEORITE                   0
#define FLAG_HIDE_POSTGAME_GOSSIPERS                       0
#define FLAG_HIDE_FAME_CHECKER_ERIKA_JOURNALS              0
#define FLAG_HIDE_FAME_CHECKER_KOGA_JOURNAL                0
#define FLAG_HIDE_FAME_CHECKER_LT_SURGE_JOURNAL            0
#define FLAG_HIDE_VERMILION_CITY_OAKS_AIDE                 0
#define FLAG_HIDE_CINNABAR_POKECENTER_BILL                 0
#define FLAG_HIDE_CREDITS_RIVAL                            0
#define FLAG_HIDE_CREDITS_OAK                              0
#define FLAG_HIDE_LORELEI_HOUSE_MEOWTH_DOLL                0
#define FLAG_HIDE_LORELEI_HOUSE_CHANSEY_DOLL               0
#define FLAG_HIDE_LORELEIS_HOUSE_NIDORAN_F_DOLL            0
#define FLAG_HIDE_LORELEI_HOUSE_JIGGLYPUFF_DOLL            0
#define FLAG_HIDE_LORELEIS_HOUSE_NIDORAN_M_DOLL            0
#define FLAG_HIDE_LORELEIS_HOUSE_FEAROW_DOLL               0
#define FLAG_HIDE_LORELEIS_HOUSE_PIDGEOT_DOLL              0
#define FLAG_HIDE_LORELEIS_HOUSE_LAPRAS_DOLL               0
#define FLAG_HIDE_MISC_KANTO_ROCKETS                       0
#define FLAG_HIDE_SAFFRON_CITY_POKECENTER_SABRINA_JOURNALS 0

#define FLAG_HIDE_ROUTE2_ETHER                                  0
#define FLAG_HIDE_ROUTE2_PARALYZE_HEAL                          0
#define FLAG_HIDE_VIRIDIAN_FOREST_POKE_BALL                     0
#define FLAG_HIDE_VIRIDIAN_FOREST_ANTIDOTE                      0
#define FLAG_HIDE_VIRIDIAN_FOREST_POTION                        0
#define FLAG_HIDE_MT_MOON_1F_PARALYZE_HEAL                      0
#define FLAG_HIDE_MT_MOON_1F_TM09                               0
#define FLAG_HIDE_MT_MOON_1F_POTION                             0
#define FLAG_HIDE_MT_MOON_1F_RARE_CANDY                         0
#define FLAG_HIDE_MT_MOON_1F_ESCAPE_ROPE                        0
#define FLAG_HIDE_MT_MOON_1F_MOON_STONE                         0
#define FLAG_HIDE_MT_MOON_B2F_STAR_PIECE                        0
#define FLAG_HIDE_MT_MOON_B2F_TM46                              0
#define FLAG_HIDE_ROUTE4_TM05                                   0
#define FLAG_HIDE_ROUTE24_TM45                                  0
#define FLAG_HIDE_ROUTE25_TM43                                  0
#define FLAG_HIDE_SSANNE_1F_ROOM2_TM31                          0
#define FLAG_HIDE_SSANNE_2F_ROOM2_STARDUST                      0
#define FLAG_HIDE_SSANNE_2F_ROOM4_X_ATTACK                      0
#define FLAG_HIDE_SSANNE_B1F_ROOM2_TM44                         0
#define FLAG_HIDE_SSANNE_B1F_ROOM3_ETHER                        0
#define FLAG_HIDE_SSANNE_B1F_ROOM5_SUPER_POTION                 0
#define FLAG_HIDE_SSANNE_KITCHEN_GREAT_BALL                     0
#define FLAG_HIDE_ROUTE9_TM40                                   0
#define FLAG_HIDE_ROCKET_HIDEOUT_B1F_ESCAPE_ROPE                0
#define FLAG_HIDE_ROCKET_HIDEOUT_B1F_HYPER_POTION               0
#define FLAG_HIDE_ROCKET_HIDEOUT_B2F_X_SPEED                    0
#define FLAG_HIDE_ROCKET_HIDEOUT_B2F_MOON_STONE                 0
#define FLAG_HIDE_ROCKET_HIDEOUT_B2F_TM12                       0
#define FLAG_HIDE_ROCKET_HIDEOUT_B2F_SUPER_POTION               0
#define FLAG_HIDE_ROCKET_HIDEOUT_B3F_RARE_CANDY                 0
#define FLAG_HIDE_ROCKET_HIDEOUT_B3F_TM21                       0
#define FLAG_HIDE_ROCKET_HIDEOUT_B4F_TM49                       0
#define FLAG_HIDE_ROCKET_HIDEOUT_B4F_MAX_ETHER                  0
#define FLAG_HIDE_ROCKET_HIDEOUT_B4F_CALCIUM                    0
#define FLAG_HIDE_POKEMON_TOWER_3F_ESCAPE_ROPE                  0
#define FLAG_HIDE_POKEMON_TOWER_4F_ELIXIR                       0
#define FLAG_HIDE_POKEMON_TOWER_4F_AWAKENING                    0
#define FLAG_HIDE_POKEMON_TOWER_4F_GREAT_BALL                   0
#define FLAG_HIDE_POKEMON_TOWER_5F_NUGGET                       0
#define FLAG_HIDE_POKEMON_TOWER_6F_RARE_CANDY                   0
#define FLAG_HIDE_POKEMON_TOWER_6F_X_ACCURACY                   0
#define FLAG_HIDE_ROUTE12_TM48                                  0
#define FLAG_HIDE_ROUTE12_IRON                                  0
#define FLAG_HIDE_ROUTE15_TM18                                  0
#define FLAG_HIDE_SAFARI_ZONE_CENTER_NUGGET                     0
#define FLAG_HIDE_SAFARI_ZONE_EAST_MAX_POTION                   0
#define FLAG_HIDE_SAFARI_ZONE_EAST_FULL_RESTORE                 0
#define FLAG_HIDE_SAFARI_ZONE_EAST_TM11                         0
#define FLAG_HIDE_SAFARI_ZONE_EAST_LEAF_STONE                   0
#define FLAG_HIDE_SAFARI_ZONE_NORTH_PROTEIN                     0
#define FLAG_HIDE_SAFARI_ZONE_NORTH_TM47                        0
#define FLAG_HIDE_SAFARI_ZONE_WEST_TM32                         0
#define FLAG_HIDE_SAFARI_ZONE_WEST_GOLD_TEETH                   0
#define FLAG_HIDE_SAFARI_ZONE_WEST_MAX_POTION                   0
#define FLAG_HIDE_SAFARI_ZONE_WEST_MAX_REVIVE                   0
#define FLAG_HIDE_SILPH_CO_3F_HYPER_POTION                      0
#define FLAG_HIDE_SILPH_CO_4F_MAX_REVIVE                        0
#define FLAG_HIDE_SILPH_CO_4F_ESCAPE_ROPE                       0
#define FLAG_HIDE_SILPH_CO_4F_FULL_HEAL                         0
#define FLAG_HIDE_SILPH_CO_5F_PROTEIN                           0
#define FLAG_HIDE_SILPH_CO_5F_TM01                              0
#define FLAG_HIDE_SILPH_CO_5F_CARD_KEY                          0
#define FLAG_HIDE_SILPH_CO_6F_HP_UP                             0
#define FLAG_HIDE_SILPH_CO_6F_X_SPECIAL                         0
#define FLAG_HIDE_SILPH_CO_7F_CALCIUM                           0
#define FLAG_HIDE_SILPH_CO_7F_TM08                              0
#define FLAG_HIDE_SILPH_CO_10F_CARBOS                           0
#define FLAG_HIDE_SILPH_CO_10F_ULTRA_BALL                       0
#define FLAG_HIDE_SILPH_CO_10F_RARE_CANDY                       0
#define FLAG_HIDE_POWER_PLANT_MAX_POTION                        0
#define FLAG_HIDE_POWER_PLANT_TM17                              0
#define FLAG_HIDE_POWER_PLANT_TM25                              0
#define FLAG_HIDE_POWER_PLANT_THUNDER_STONE                     0
#define FLAG_HIDE_POWER_PLANT_ELIXIR                            0
#define FLAG_HIDE_POKEMON_MANSION_1F_CARBOS                     0
#define FLAG_HIDE_POKEMON_MANSION_1F_ESCAPE_ROPE                0
#define FLAG_HIDE_POKEMON_MANSION_2F_CALCIUM                    0
#define FLAG_HIDE_POKEMON_MANSION_3F_MAX_POTION                 0
#define FLAG_HIDE_POKEMON_MANSION_3F_IRON                       0
#define FLAG_HIDE_POKEMON_MANSION_B1F_TM14                      0
#define FLAG_HIDE_POKEMON_MANSION_B1F_FULL_RESTORE              0
#define FLAG_0x1A6                                              0
#define FLAG_HIDE_POKEMON_MANSION_B1F_TM22                      0
#define FLAG_HIDE_POKEMON_MANSION_B1F_SECRET_KEY                0
#define FLAG_HIDE_VICTORY_ROAD_1F_RARE_CANDY                    0
#define FLAG_HIDE_VICTORY_ROAD_1F_TM02                          0
#define FLAG_HIDE_VICTORY_ROAD_2F_GUARD_SPEC                    0
#define FLAG_HIDE_VICTORY_ROAD_2F_TM07                          0
#define FLAG_HIDE_VICTORY_ROAD_2F_FULL_HEAL                     0
#define FLAG_HIDE_VICTORY_ROAD_2F_TM37                          0
#define FLAG_HIDE_VICTORY_ROAD_3F_MAX_REVIVE                    0
#define FLAG_HIDE_VICTORY_ROAD_3F_TM50                          0
#define FLAG_HIDE_CERULEAN_CAVE_1F_MAX_ELIXIR                   0
#define FLAG_HIDE_CERULEAN_CAVE_1F_NUGGET                       0
#define FLAG_HIDE_CERULEAN_CAVE_1F_FULL_RESTORE                 0
#define FLAG_HIDE_CERULEAN_CAVE_2F_FULL_RESTORE                 0
#define FLAG_HIDE_CERULEAN_CAVE_2F_PP_UP                        0
#define FLAG_HIDE_CERULEAN_CAVE_2F_ULTRA_BALL                   0
#define FLAG_HIDE_CERULEAN_CAVE_B1F_MAX_REVIVE                  0
#define FLAG_HIDE_CERULEAN_CAVE_B1F_ULTRA_BALL                  0
#define FLAG_HIDE_FUCHSIA_CITY_WARDENS_HOUSE_RARE_CANDY         0
#define FLAG_HIDE_TWO_ISLAND_REVIVE                             0
#define FLAG_HIDE_THREE_ISLAND_ZINC                             0
#define FLAG_0x1BC                                              0
#define FLAG_0x1BD                                              0
#define FLAG_HIDE_VIRIDIAN_FOREST_POTION_2                      0
#define FLAG_HIDE_MT_MOON_B2F_REVIVE                            0
#define FLAG_HIDE_MT_MOON_B2F_ANTIDOTE                          0
#define FLAG_HIDE_ROUTE11_X_DEFEND                              0
#define FLAG_HIDE_ROUTE9_BURN_HEAL                              0
#define FLAG_HIDE_ROCK_TUNNEL_1F_REPEL                          0
#define FLAG_HIDE_ROCK_TUNNEL_1F_PEARL                          0
#define FLAG_HIDE_ROCK_TUNNEL_1F_ESCAPE_ROPE                    0
#define FLAG_HIDE_ROCK_TUNNEL_B1F_REVIVE                        0
#define FLAG_HIDE_ROCK_TUNNEL_B1F_MAX_ETHER                     0
#define FLAG_HIDE_SILPH_CO_8F_IRON                              0
#define FLAG_HIDE_SILPH_CO_11F_ZINC                             0
#define FLAG_HIDE_POKEMON_MANSION_1F_PROTEIN                    0
#define FLAG_HIDE_POKEMON_MANSION_2F_ZINC                       0
#define FLAG_HIDE_POKEMON_MANSION_2F_HP_UP                      0
#define FLAG_HIDE_VIRIDIAN_CITY_POTION                          0
#define FLAG_HIDE_ROUTE11_GREAT_BALL                            0
#define FLAG_HIDE_ROUTE11_AWAKENING                             0
#define FLAG_HIDE_POKEMON_TOWER_5F_CLEANSE_TAG                  0
#define FLAG_HIDE_CELADON_CITY_ETHER                            0
#define FLAG_HIDE_ROCKET_HIDEOUT_B3F_BLACK_GLASSES              0
#define FLAG_HIDE_SAFARI_ZONE_NORTH_QUICK_CLAW                  0
#define FLAG_HIDE_SEAFOAM_ISLANDS_1F_ICE_HEAL                   0
#define FLAG_HIDE_SEAFOAM_ISLANDS_B1F_WATER_STONE               0
#define FLAG_HIDE_SEAFOAM_ISLANDS_B1F_REVIVE                    0
#define FLAG_HIDE_SEAFOAM_ISLANDS_B2F_BIG_PEARL                 0
#define FLAG_HIDE_SEAFOAM_ISLANDS_B4F_ULTRA_BALL                0
#define FLAG_HIDE_FOUR_ISLAND_STAR_PIECE                        0
#define FLAG_HIDE_FOUR_ISLAND_STARDUST                          0
#define FLAG_HIDE_ONE_ISLAND_KINDLE_ROAD_ETHER                  0
#define FLAG_HIDE_ONE_ISLAND_KINDLE_ROAD_MAX_REPEL              0
#define FLAG_HIDE_ONE_ISLAND_KINDLE_ROAD_CARBOS                 0
#define FLAG_HIDE_FIVE_ISLAND_MEADOW_MAX_POTION                 0
#define FLAG_HIDE_FIVE_ISLAND_MEADOW_PP_UP                      0
#define FLAG_HIDE_FIVE_ISLAND_MEMORIAL_PILLAR_METAL_COAT        0
#define FLAG_HIDE_SIX_ISLAND_OUTCAST_ISLAND_PP_UP               0
#define FLAG_HIDE_SIX_ISLAND_WATER_PATH_ELIXIR                  0
#define FLAG_HIDE_SIX_ISLAND_WATER_PATH_DRAGON_SCALE            0
#define FLAG_HIDE_SIX_ISLAND_RUIN_VALLEY_FULL_RESTORE           0
#define FLAG_HIDE_SIX_ISLAND_RUIN_VALLEY_HP_UP                  0
#define FLAG_HIDE_SIX_ISLAND_RUIN_VALLEY_SUN_STONE              0
#define FLAG_HIDE_SEVEN_ISLAND_SEVAULT_CANYON_KINGS_ROCK        0
#define FLAG_HIDE_SEVEN_ISLAND_SEVAULT_CANYON_MAX_ELIXIR        0
#define FLAG_HIDE_SEVEN_ISLAND_SEVAULT_CANYON_NUGGET            0
#define FLAG_HIDE_THREE_ISLAND_BERRY_FOREST_MAX_ETHER           0
#define FLAG_HIDE_THREE_ISLAND_BERRY_FOREST_FULL_HEAL           0
#define FLAG_HIDE_THREE_ISLAND_BERRY_FOREST_MAX_ELIXIR          0
#define FLAG_HIDE_MT_EMBER_EXTERIOR_ULTRA_BALL                  0
#define FLAG_HIDE_MT_EMBER_EXTERIOR_FIRE_STONE                  0
#define FLAG_HIDE_MT_EMBER_EXTERIOR_DIRE_HIT                    0
#define FLAG_HIDE_FOUR_ISLAND_ICEFALL_CAVE_1F_ULTRA_BALL        0
#define FLAG_HIDE_FOUR_ISLAND_ICEFALL_CAVE_1F_HM07              0
#define FLAG_HIDE_FOUR_ISLAND_ICEFALL_CAVE_B1F_FULL_RESTORE     0
#define FLAG_HIDE_FOUR_ISLAND_ICEFALL_CAVE_B1F_NEVER_MELT_ICE   0
#define FLAG_HIDE_FIVE_ISLAND_ROCKET_WAREHOUSE_BIG_PEARL        0
#define FLAG_HIDE_FIVE_ISLAND_ROCKET_WAREHOUSE_TM36             0
#define FLAG_HIDE_FIVE_ISLAND_ROCKET_WAREHOUSE_PEARL            0
#define FLAG_HIDE_FIVE_ISLAND_ROCKET_WAREHOUSE_UP_GRADE         0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM10_SILK_SCARF       0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM11_LAX_INCENSE      0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM12_SEA_INCENSE      0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM13_MAX_REVIVE       0
#define FLAG_HIDE_FIVE_ISLAND_LOST_CAVE_ROOM14_RARE_CANDY       0
#define FLAG_HIDE_SEVEN_ISLAND_SEVAULT_CANYON_HOUSE_LUCKY_PUNCH 0
#define FLAG_HIDE_SILPH_CO_4F_TM41                              0

#define STORY_FLAGS_START                                0
#define FLAG_GOT_POTION_ON_ROUTE_1                       0
#define FLAG_GOT_TM34_FROM_SURGE                         0
#define FLAG_GOT_FOSSIL_FROM_MT_MOON                     0
#define FLAG_HELPED_BILL_IN_SEA_COTTAGE                  0
#define FLAG_GOT_SS_TICKET                               0
#define FLAG_GOT_SS_TICKET_DUP                           0
#define FLAG_GOT_TM42_AT_MEMORIAL_PILLAR                 0
#define FLAG_GOT_HM01                                    0
#define FLAG_GOT_HM02                                    0
#define FLAG_GOT_HM03                                    0
#define FLAG_GOT_HM04                                    0
#define FLAG_GOT_HM05                                    0
#define FLAG_RESCUED_MR_FUJI                             0
#define FLAG_GOT_POKE_FLUTE                              0
#define FLAG_0x23E                                       0
#define FLAG_GOT_TM28_FROM_ROCKET                        0
#define FLAG_GOT_OLD_ROD                                 0
#define FLAG_GOT_BIKE_VOUCHER                            0
#define FLAG_0x242                                       0
#define FLAG_GOT_COIN_CASE                               0
#define FLAG_GOT_GOOD_ROD                                0
#define FLAG_GOT_TM29_FROM_MR_PSYCHIC                    0
#define FLAG_GOT_LAPRAS_FROM_SILPH                       0
#define FLAG_GOT_POKEBALLS_FROM_OAK_AFTER_22_RIVAL       0
#define FLAG_DID_MIMIEN_TRADE                            0
#define FLAG_BOUGHT_MAGIKARP                             0
#define FLAG_DID_ZYNX_TRADE                              0
#define FLAG_DID_MS_NIDO_TRADE                           0
#define FLAG_0x24C                                       0
#define FLAG_DID_CH_DING_TRADE                           0
#define FLAG_GOT_TM38_FROM_BLAINE                        0
#define FLAG_OAK_SKIP_22_RIVAL_CHECK                     0
#define FLAG_GOT_MASTER_BALL_FROM_SILPH                  0
#define FLAG_DID_NINA_TRADE                              0
#define FLAG_GOT_ITEMFINDER                              0
#define FLAG_WOKE_UP_ROUTE_12_SNORLAX                    0
#define FLAG_GOT_TM39_FROM_BROCK                         0
#define FLAG_GOT_SUPER_ROD                               0
#define FLAG_GOT_EXP_SHARE_FROM_OAKS_AIDE                0
#define FLAG_DID_MARC_TRADE                              0
#define FLAG_BEAT_RIVAL_IN_OAKS_LAB                      0
#define FLAG_GOT_TM06_FROM_KOGA                          0
#define FLAG_0x25A                                       0
#define FLAG_GOT_TM27                                    0
#define FLAG_0x25C                                       0
#define FLAG_0x25D                                       0
#define FLAG_GOT_OLD_AMBER                               0
#define FLAG_0x25F                                       0
#define FLAG_0x260                                       0
#define FLAG_0x261                                       0
#define FLAG_0x262                                       0
#define FLAG_GOT_EEVEE                                   0
#define FLAG_FOUND_BOTH_VERMILION_GYM_SWITCHES           0
#define FLAG_CINNABAR_GYM_QUIZ_1                         0
#define FLAG_CINNABAR_GYM_QUIZ_2                         0
#define FLAG_CINNABAR_GYM_QUIZ_3                         0
#define FLAG_CINNABAR_GYM_QUIZ_4                         0
#define FLAG_CINNABAR_GYM_QUIZ_5                         0
#define FLAG_CINNABAR_GYM_QUIZ_6                         0
#define FLAG_POKEMON_MANSION_SWITCH_STATE                0
#define FLAG_OPENED_ROCKET_HIDEOUT                       0
#define FLAG_GOT_10_COINS_FROM_GAMBLER                   0
#define FLAG_GOT_20_COINS_FROM_GAMBLER                   0
#define FLAG_GOT_20_COINS_FROM_GAMBLER_2                 0
#define FLAG_GOT_BICYCLE                                 0
#define FLAG_GOT_DOME_FOSSIL                             0
#define FLAG_GOT_HELIX_FOSSIL                            0
#define FLAG_DID_ESPHERE_TRADE                           0
#define FLAG_DID_TANGENY_TRADE                           0
#define FLAG_DID_SEELOR_TRADE                            0
#define FLAG_0x277                                       0
#define FLAG_GOT_HITMON_FROM_DOJO                        0
#define FLAG_0x279                                       0
#define FLAG_SILPH_2F_DOOR_1                             0
#define FLAG_SILPH_2F_DOOR_2                             0
#define FLAG_SILPH_3F_DOOR_1                             0
#define FLAG_SILPH_3F_DOOR_2                             0
#define FLAG_SILPH_4F_DOOR_1                             0
#define FLAG_SILPH_4F_DOOR_2                             0
#define FLAG_SILPH_5F_DOOR_1                             0
#define FLAG_SILPH_5F_DOOR_2                             0
#define FLAG_SILPH_5F_DOOR_3                             0
#define FLAG_SILPH_6F_DOOR                               0
#define FLAG_SILPH_7F_DOOR_1                             0
#define FLAG_SILPH_7F_DOOR_2                             0
#define FLAG_SILPH_7F_DOOR_3                             0
#define FLAG_SILPH_8F_DOOR                               0
#define FLAG_SILPH_9F_DOOR_1                             0
#define FLAG_SILPH_9F_DOOR_2                             0
#define FLAG_SILPH_9F_DOOR_3                             0
#define FLAG_SILPH_9F_DOOR_4                             0
#define FLAG_SILPH_10F_DOOR                              0
#define FLAG_SILPH_11F_DOOR                              0
#define FLAG_0x28E                                       0
#define FLAG_0x28F                                       0
#define FLAG_MET_STICKER_MAN                             0
#define FLAG_PALLET_LADY_NOT_BLOCKING_SIGN               0
#define FLAG_GOT_VS_SEEKER                               0
#define FLAG_GOT_TM19_FROM_ERIKA                         0
#define FLAG_GOT_TM33_FROM_THIRSTY_GIRL                  0
#define FLAG_GOT_TM20_FROM_THIRSTY_GIRL                  0
#define FLAG_GOT_TM16_FROM_THIRSTY_GIRL                  0
#define FLAG_GOT_TM03_FROM_MISTY                         0
#define FLAG_GOT_TM26_FROM_GIOVANNI                      0
#define FLAG_0x299                                       0
#define FLAG_GOT_TM04_FROM_SABRINA                       0
#define FLAG_GOT_FAME_CHECKER                            0
#define FLAG_GOT_RECORD_SETTING_MAGIKARP                 0
#define FLAG_TWO_ISLAND_SHOP_INTRODUCED                  0
#define FLAG_TWO_ISLAND_SHOP_EXPANDED_1                  0
#define FLAG_TWO_ISLAND_SHOP_EXPANDED_2                  0
#define FLAG_TWO_ISLAND_SHOP_EXPANDED_3                  0
#define FLAG_SEVII_DETOUR_FINISHED                       0
#define FLAG_VISITED_TWO_ISLAND                          0
#define FLAG_RESCUED_LOSTELLE                            0
#define FLAG_0x2A4                                       0
#define FLAG_CAN_USE_ROCKET_HIDEOUT_LIFT                 0
#define FLAG_GOT_TEA                                     0
#define FLAG_GOT_POWDER_JAR                              0
#define FLAG_FOUGHT_MEWTWO                               0
#define FLAG_FOUGHT_MOLTRES                              0
#define FLAG_FOUGHT_ARTICUNO                             0
#define FLAG_FOUGHT_ZAPDOS                               0
#define FLAG_TUTOR_DOUBLE_EDGE                           0
#define FLAG_TUTOR_THUNDER_WAVE                          0
#define FLAG_TUTOR_ROCK_SLIDE                            0
#define FLAG_TUTOR_EXPLOSION                             0
#define FLAG_TUTOR_MEGA_PUNCH                            0
#define FLAG_TUTOR_MEGA_KICK                             0
#define FLAG_TUTOR_DREAM_EATER                           0
#define FLAG_TUTOR_SOFT_BOILED                           0
#define FLAG_TUTOR_SUBSTITUTE                            0
#define FLAG_TUTOR_SWORDS_DANCE                          0
#define FLAG_TUTOR_SEISMIC_TOSS                          0
#define FLAG_TUTOR_COUNTER                               0
#define FLAG_TUTOR_METRONOME                             0
#define FLAG_TUTOR_MIMIC                                 0
#define FLAG_TUTOR_BODY_SLAM                             0
#define FLAG_VISITED_OAKS_LAB                            0
#define FLAG_FOUGHT_POWER_PLANT_ELECTRODE_1              0
#define FLAG_FOUGHT_POWER_PLANT_ELECTRODE_2              0
#define FLAG_STOPPED_SEAFOAM_B3F_CURRENT                 0
#define FLAG_STOPPED_SEAFOAM_B4F_CURRENT                 0
#define FLAG_TALKED_TO_LORELEI_AFTER_WAREHOUSE           0
#define FLAG_DEFEATED_ROCKETS_IN_WAREHOUSE               0
#define FLAG_UNLOCKED_ROCKET_WAREHOUSE                   0
#define FLAG_NO_ROOM_FOR_TM42_AT_MEMORIAL_PILLAR         0
#define FLAG_LEARNED_YES_NAH_CHANSEY                     0
#define FLAG_GOT_NEST_BALL_FROM_WATER_PATH_HOUSE_1       0
#define FLAG_GOT_TOGEPI_EGG                              0
#define FLAG_NO_ROOM_FOR_TOGEPI_EGG                      0
#define FLAG_RECOVERED_SAPPHIRE                          0
#define FLAG_GOT_RUBY                                    0
#define FLAG_TUTOR_FRENZY_PLANT                          0
#define FLAG_TUTOR_BLAST_BURN                            0
#define FLAG_TUTOR_HYDRO_CANNON                          0
#define FLAG_LEARNED_ALL_MOVES_AT_CAPE_BRINK             0
#define FLAG_GOT_NUGGET_FROM_DUNSPARCE_TUNNEL            0
#define FLAG_USED_CUT_ON_RUIN_VALLEY_BRAILLE             0
#define FLAG_FOUGHT_DEOXYS                               0
#define FLAG_0x2E5                                       0
#define FLAG_0x2E6                                       0
#define FLAG_0x2E7                                       0
#define FLAG_0x2E8                                       0
#define FLAG_0x2E9                                       0
#define FLAG_0x2EA                                       0
#define FLAG_0x2EB                                       0
#define FLAG_REVIVED_DOME                                0
#define FLAG_REVIVED_HELIX                               0
#define FLAG_REVIVED_AMBER                               0
#define FLAG_GOT_HM06                                    0
#define FLAG_FOUGHT_LUGIA                                0
#define FLAG_FOUGHT_HO_OH                                0
#define FLAG_OAK_SAW_DEX_COMPLETION                      0
#define FLAG_LUGIA_FLEW_AWAY                             0
#define FLAG_HO_OH_FLEW_AWAY                             0
#define FLAG_DEOXYS_FLEW_AWAY                            0
#define FLAG_TALKED_TO_TEA_LADY_AFTER_HOF                0
#define FLAG_TALKED_TO_OAKS_AIDE_IN_VERMILION            0
#define FLAG_GOT_EVERSTONE_FROM_OAKS_AIDE                0
#define FLAG_GOT_MOON_STONE_FROM_JOYFUL_GAME_CORNER      0
#define FLAG_GOT_FULL_RESTORE_FROM_THREE_ISLAND_DEFENDER 0
#define FLAG_GOT_AMULET_COIN_FROM_OAKS_AIDE              0
#define FLAG_NO_ROOM_FOR_JOYFUL_GAME_CORNER_MOON_STONE   0
#define FLAG_OAKS_RATING_IS_VIA_PC                       0

#define FLAG_HIDDEN_ITEM_VIRIDIAN_FOREST_POTION                            0
#define FLAG_HIDDEN_ITEM_VIRIDIAN_FOREST_ANTIDOTE                          0
#define FLAG_HIDDEN_ITEM_MT_MOON_B2F_MOON_STONE                            0
#define FLAG_HIDDEN_ITEM_MT_MOON_B2F_ETHER                                 0
#define FLAG_HIDDEN_ITEM_ROUTE25_ELIXIR                                    0
#define FLAG_HIDDEN_ITEM_ROUTE25_ETHER                                     0
#define FLAG_HIDDEN_ITEM_ROUTE9_ETHER                                      0
#define FLAG_HIDDEN_ITEM_UNUSED_0x07                                       0
#define FLAG_HIDDEN_ITEM_SSANNE_B1F_CORRIDOR_HYPER_POTION                  0
#define FLAG_HIDDEN_ITEM_ROUTE10_SUPER_POTION                              0
#define FLAG_HIDDEN_ITEM_ROUTE10_MAX_ETHER                                 0
#define FLAG_HIDDEN_ITEM_ROCKET_HIDEOUT_B1F_PP_UP                          0
#define FLAG_HIDDEN_ITEM_ROCKET_HIDEOUT_B3F_NUGGET                         0
#define FLAG_HIDDEN_ITEM_ROCKET_HIDEOUT_B4F_NEST_BALL                      0
#define FLAG_HIDDEN_ITEM_POKEMON_TOWER_5F_BIG_MUSHROOM                     0
#define FLAG_HIDDEN_ITEM_ROUTE13_PP_UP                                     0
#define FLAG_HIDDEN_ITEM_UNUSED_0x10                                       0
#define FLAG_HIDDEN_ITEM_ROUTE17_RARE_CANDY                                0
#define FLAG_HIDDEN_ITEM_ROUTE17_FULL_RESTORE                              0
#define FLAG_HIDDEN_ITEM_ROUTE17_PP_UP                                     0
#define FLAG_HIDDEN_ITEM_ROUTE17_MAX_REVIVE                                0
#define FLAG_HIDDEN_ITEM_ROUTE17_MAX_ELIXIR                                0
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_CENTER_LEAF_STONE                     0
#define FLAG_HIDDEN_ITEM_SAFARI_ZONE_WEST_REVIVE                           0
#define FLAG_HIDDEN_ITEM_SILPH_CO_5F_ELIXIR                                0
#define FLAG_HIDDEN_ITEM_SILPH_CO_9F_MAX_POTION                            0
#define FLAG_HIDDEN_ITEM_SAFFRON_CITY_COPYCATS_HOUSE_2F_NUGGET             0
#define FLAG_HIDDEN_ITEM_POWER_PLANT_MAX_ELIXIR                            0
#define FLAG_HIDDEN_ITEM_POWER_PLANT_THUNDER_STONE                         0
#define FLAG_HIDDEN_ITEM_SEAFOAM_ISLANDS_B3F_NUGGET                        0
#define FLAG_HIDDEN_ITEM_SEAFOAM_ISLANDS_B4F_WATER_STONE                   0
#define FLAG_HIDDEN_ITEM_POKEMON_MANSION_1F_MOON_STONE                     0
#define FLAG_HIDDEN_ITEM_POKEMON_MANSION_3F_RARE_CANDY                     0
#define FLAG_HIDDEN_ITEM_POKEMON_MANSION_B1F_ELIXIR                        0
#define FLAG_HIDDEN_ITEM_ROUTE23_FULL_RESTORE                              0
#define FLAG_HIDDEN_ITEM_ROUTE23_ULTRA_BALL                                0
#define FLAG_HIDDEN_ITEM_ROUTE23_MAX_ETHER                                 0
#define FLAG_HIDDEN_ITEM_VICTORY_ROAD_1F_FULL_RESTORE                      0
#define FLAG_HIDDEN_ITEM_CERULEAN_CAVE_1F_ULTRA_BALL                       0
#define FLAG_HIDDEN_ITEM_UNUSED_0x28                                       0
#define FLAG_HIDDEN_ITEM_ROUTE11_ESCAPE_ROPE                               0
#define FLAG_HIDDEN_ITEM_ROUTE12_HYPER_POTION                              0
#define FLAG_HIDDEN_ITEM_UNUSED_0x2B                                       0
#define FLAG_HIDDEN_ITEM_UNUSED_0x2C                                       0
#define FLAG_HIDDEN_ITEM_UNUSED_0x2D                                       0
#define FLAG_HIDDEN_ITEM_UNUSED_0x2E                                       0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_PP_UP                                0
#define FLAG_HIDDEN_ITEM_VERMILION_CITY_MAX_ETHER                          0
#define FLAG_HIDDEN_ITEM_CERULEAN_CITY_RARE_CANDY                          0
#define FLAG_HIDDEN_ITEM_ROUTE4_GREAT_BALL                                 0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS                    0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_2                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_3                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_4                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_5                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_6                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_7                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_8                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_9                  0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_10                 0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_11                 0
#define FLAG_HIDDEN_ITEM_CELADON_CITY_GAME_CORNER_COINS_12                 0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_SEVAULT_CANYON_CHERI_BERRY           0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_4           0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE             0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_2           0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TANOBY_RUINS_HEART_SCALE_3           0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_ROCKET_WAREHOUSE_NEST_BALL            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_ROCKET_WAREHOUSE_NET_BALL             0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_POTION        0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_ANTIDOTE      0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_PARALYZE_HEAL 0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_AWAKENING     0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_BURN_HEAL     0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_ICE_HEAL      0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL_ETHER         0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_POTION          0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_ANTIDOTE        0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_PARALYZE_HEAL   0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_AWAKENING       0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_BURN_HEAL       0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_ICE_HEAL        0
#define FLAG_HIDDEN_ITEM_UNDERGROUND_PATH_EAST_WEST_TUNNEL_ETHER           0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_TINY_MUSHROOM                         0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_TINY_MUSHROOM_2                       0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_TINY_MUSHROOM_3                       0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_BIG_MUSHROOM                          0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_BIG_MUSHROOM_2                        0
#define FLAG_HIDDEN_ITEM_MT_MOON_B1F_BIG_MUSHROOM_3                        0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_RAZZ_BERRY              0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_BLUK_BERRY              0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_NANAB_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_WEPEAR_BERRY            0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_ORAN_BERRY              0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_CHERI_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_CHESTO_BERRY            0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_PECHA_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_RAWST_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_ASPEAR_BERRY            0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_PERSIM_BERRY            0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_PINAP_BERRY             0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BERRY_FOREST_LUM_BERRY               0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_STARDUST                0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_STARDUST_2              0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_PEARL                   0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_PEARL_2                 0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_ULTRA_BALL              0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_ULTRA_BALL_2            0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_STAR_PIECE              0
#define FLAG_HIDDEN_ITEM_ONE_ISLAND_TREASURE_BEACH_BIG_PEARL               0
#define FLAG_HIDDEN_ITEM_TWO_ISLAND_CAPE_BRINK_RARE_CANDY                  0
#define FLAG_HIDDEN_ITEM_PEWTER_CITY_POKE_BALL                             0
#define FLAG_HIDDEN_ITEM_ROUTE3_ORAN_BERRY                                 0
#define FLAG_HIDDEN_ITEM_ROUTE4_PERSIM_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE24_PECHA_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE25_ORAN_BERRY                                0
#define FLAG_HIDDEN_ITEM_ROUTE25_BLUK_BERRY                                0
#define FLAG_HIDDEN_ITEM_ROUTE6_SITRUS_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE6_RARE_CANDY                                 0
#define FLAG_HIDDEN_ITEM_SSANNE_KITCHEN_PECHA_BERRY                        0
#define FLAG_HIDDEN_ITEM_SSANNE_KITCHEN_CHERI_BERRY                        0
#define FLAG_HIDDEN_ITEM_SSANNE_KITCHEN_CHESTO_BERRY                       0
#define FLAG_HIDDEN_ITEM_ROUTE9_RARE_CANDY                                 0
#define FLAG_HIDDEN_ITEM_UNUSED_0x7C                                       0
#define FLAG_HIDDEN_ITEM_ROUTE10_PERSIM_BERRY                              0
#define FLAG_HIDDEN_ITEM_ROUTE10_CHERI_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE8_RAWST_BERRY                                0
#define FLAG_HIDDEN_ITEM_ROUTE8_LUM_BERRY                                  0
#define FLAG_HIDDEN_ITEM_ROUTE8_LEPPA_BERRY                                0
#define FLAG_HIDDEN_ITEM_ROUTE12_RARE_CANDY                                0
#define FLAG_HIDDEN_ITEM_ROUTE12_LEFTOVERS                                 0
#define FLAG_HIDDEN_ITEM_ROUTE16_LEFTOVERS                                 0
#define FLAG_HIDDEN_ITEM_FUCHSIA_CITY_MAX_REVIVE                           0
#define FLAG_HIDDEN_ITEM_ROCKET_HIDEOUT_B4F_NET_BALL                       0
#define FLAG_HIDDEN_ITEM_SILPH_CO_2F_ULTRA_BALL                            0
#define FLAG_HIDDEN_ITEM_SILPH_CO_3F_PROTEIN                               0
#define FLAG_HIDDEN_ITEM_SILPH_CO_4F_IRON                                  0
#define FLAG_HIDDEN_ITEM_SILPH_CO_5F_PP_UP                                 0
#define FLAG_HIDDEN_ITEM_SILPH_CO_6F_CARBOS                                0
#define FLAG_HIDDEN_ITEM_SILPH_CO_7F_ZINC                                  0
#define FLAG_HIDDEN_ITEM_SILPH_CO_8F_NUGGET                                0
#define FLAG_HIDDEN_ITEM_SILPH_CO_9F_CALCIUM                               0
#define FLAG_HIDDEN_ITEM_SILPH_CO_10F_HP_UP                                0
#define FLAG_HIDDEN_ITEM_SILPH_CO_11F_REVIVE                               0
#define FLAG_HIDDEN_ITEM_ROUTE23_LUM_BERRY                                 0
#define FLAG_HIDDEN_ITEM_ROUTE23_SITRUS_BERRY                              0
#define FLAG_HIDDEN_ITEM_ROUTE23_ASPEAR_BERRY                              0
#define FLAG_HIDDEN_ITEM_ROUTE23_LEPPA_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE14_ZINC                                      0
#define FLAG_HIDDEN_ITEM_ROUTE9_CHESTO_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE10_NANAB_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE7_WEPEAR_BERRY                               0
#define FLAG_HIDDEN_ITEM_ROUTE20_STARDUST                                  0
#define FLAG_HIDDEN_ITEM_ROUTE21_NORTH_PEARL                               0
#define FLAG_HIDDEN_ITEM_ROUTE23_MAX_ELIXIR                                0
#define FLAG_HIDDEN_ITEM_ROUTE4_RAZZ_BERRY                                 0
#define FLAG_HIDDEN_ITEM_ROUTE14_PINAP_BERRY                               0
#define FLAG_HIDDEN_ITEM_MT_EMBER_EXTERIOR_FIRE_STONE                      0
#define FLAG_HIDDEN_ITEM_POKEMON_TOWER_7F_SOOTHE_BELL                      0
#define FLAG_HIDDEN_ITEM_NAVEL_ROCK_SUMMIT_SACRED_ASH                      0
#define FLAG_HIDDEN_ITEM_TWO_ISLAND_CAPE_BRINK_PP_MAX                      0
#define FLAG_HIDDEN_ITEM_MT_EMBER_EXTERIOR_ULTRA_BALL                      0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_DUNSPARCE_TUNNEL_NUGGET              0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_PP_UP                                0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BOND_BRIDGE_MAX_REPEL                0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BOND_BRIDGE_PEARL                    0
#define FLAG_HIDDEN_ITEM_THREE_ISLAND_BOND_BRIDGE_STARDUST                 0
#define FLAG_HIDDEN_ITEM_FOUR_ISLAND_PEARL                                 0
#define FLAG_HIDDEN_ITEM_FOUR_ISLAND_ULTRA_BALL                            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_MEMORIAL_PILLAR_BIG_PEARL             0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_MEMORIAL_PILLAR_RAZZ_BERRY            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_MEMORIAL_PILLAR_SITRUS_BERRY          0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_MEMORIAL_PILLAR_BLUK_BERRY            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_RESORT_GORGEOUS_NEST_BALL             0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_RESORT_GORGEOUS_STARDUST              0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_RESORT_GORGEOUS_STAR_PIECE            0
#define FLAG_HIDDEN_ITEM_FIVE_ISLAND_RESORT_GORGEOUS_STARDUST_2            0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_OUTCAST_ISLAND_STAR_PIECE              0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_OUTCAST_ISLAND_NET_BALL                0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_GREEN_PATH_ULTRA_BALL                  0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_WATER_PATH_ASPEAR_BERRY                0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_WATER_PATH_ORAN_BERRY                  0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_WATER_PATH_PINAP_BERRY                 0
#define FLAG_HIDDEN_ITEM_SIX_ISLAND_LEPPA_BERRY                            0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TRAINER_TOWER_BIG_PEARL              0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TRAINER_TOWER_PEARL                  0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_TRAINER_TOWER_NANAB_BERRY            0
#define FLAG_HIDDEN_ITEM_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE_RAWST_BERRY  0
#define FLAG_HIDDEN_ITEM_VIRIDIAN_CITY_GYM_MACHO_BRACE                     0
#define FLAG_HIDDEN_ITEM_SSANNE_EXTERIOR_LAVA_COOKIE                       0

#define FLAG_DEFEATED_BROCK           0
#define FLAG_DEFEATED_MISTY           0
#define FLAG_DEFEATED_LT_SURGE        0
#define FLAG_DEFEATED_ERIKA           0
#define FLAG_DEFEATED_KOGA            0
#define FLAG_DEFEATED_SABRINA         0
#define FLAG_DEFEATED_BLAINE          0
#define FLAG_DEFEATED_LEADER_GIOVANNI 0
#define FLAG_DEFEATED_LORELEI         0
#define FLAG_DEFEATED_BRUNO           0
#define FLAG_DEFEATED_AGATHA          0
#define FLAG_DEFEATED_LANCE           0
#define FLAG_DEFEATED_CHAMP           0

#define FLAG_0x82A                                                  0
#define FLAG_0x82B                                                  0
#define FLAG_SYS_SET_TRAINER_CARD_PROFILE                           0
#define FLAG_0x82E                                                  0
#define FLAG_SYS_ON_CYCLING_ROAD                                    0
#define FLAG_0x831                                                  0
#define FLAG_0x832                                                  0
#define FLAG_0x833                                                  0
#define FLAG_0x835                                                  0
#define FLAG_0x836                                                  0
#define FLAG_0x838                                                  0 // Set, never read
#define FLAG_0x83A                                                  0
#define FLAG_SYS_SAW_HELP_SYSTEM_INTRO                              0
#define FLAG_0x83D                                                  0
#define FLAG_OPENED_START_MENU                                      0
#define FLAG_SYS_PC_STORAGE_DISABLED                                0
#define FLAG_SYS_SEVII_MAP_123                                      0
#define FLAG_SYS_SEVII_MAP_4567                                     0
#define FLAG_SYS_GOT_BERRY_POUCH                                    0
#define FLAG_SYS_UNLOCKED_TANOBY_RUINS                              0

// World Map Flags
#define FLAG_WORLD_MAP_PALLET_TOWN                                  0
#define FLAG_WORLD_MAP_VIRIDIAN_CITY                                0
#define FLAG_WORLD_MAP_PEWTER_CITY                                  0
#define FLAG_WORLD_MAP_CERULEAN_CITY                                0
#define FLAG_WORLD_MAP_LAVENDER_TOWN                                0
#define FLAG_WORLD_MAP_VERMILION_CITY                               0
#define FLAG_WORLD_MAP_CELADON_CITY                                 0
#define FLAG_WORLD_MAP_FUCHSIA_CITY                                 0
#define FLAG_WORLD_MAP_CINNABAR_ISLAND                              0
#define FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR                      0
#define FLAG_WORLD_MAP_SAFFRON_CITY                                 0
#define FLAG_WORLD_MAP_ONE_ISLAND                                   0
#define FLAG_WORLD_MAP_TWO_ISLAND                                   0
#define FLAG_WORLD_MAP_THREE_ISLAND                                 0
#define FLAG_WORLD_MAP_FOUR_ISLAND                                  0
#define FLAG_WORLD_MAP_FIVE_ISLAND                                  0
#define FLAG_WORLD_MAP_SEVEN_ISLAND                                 0
#define FLAG_WORLD_MAP_SIX_ISLAND                                   0
#define FLAG_WORLD_MAP_ROUTE4_POKEMON_CENTER_1F                     0
#define FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F                    0
#define FLAG_WORLD_MAP_VIRIDIAN_FOREST                              0
#define FLAG_WORLD_MAP_MT_MOON_1F                                   0
#define FLAG_WORLD_MAP_SSANNE_EXTERIOR                              0
#define FLAG_WORLD_MAP_UNDERGROUND_PATH_NORTH_SOUTH_TUNNEL          0
#define FLAG_WORLD_MAP_UNDERGROUND_PATH_EAST_WEST_TUNNEL            0
#define FLAG_WORLD_MAP_DIGLETTS_CAVE_B1F                            0
#define FLAG_WORLD_MAP_VICTORY_ROAD_1F                              0
#define FLAG_WORLD_MAP_ROCKET_HIDEOUT_B1F                           0
#define FLAG_WORLD_MAP_SILPH_CO_1F                                  0
#define FLAG_WORLD_MAP_POKEMON_MANSION_1F                           0
#define FLAG_WORLD_MAP_SAFARI_ZONE_CENTER                           0
#define FLAG_WORLD_MAP_POKEMON_LEAGUE_LORELEIS_ROOM                 0
#define FLAG_WORLD_MAP_ROCK_TUNNEL_1F                               0
#define FLAG_WORLD_MAP_SEAFOAM_ISLANDS_1F                           0
#define FLAG_WORLD_MAP_POKEMON_TOWER_1F                             0
#define FLAG_WORLD_MAP_CERULEAN_CAVE_1F                             0
#define FLAG_WORLD_MAP_POWER_PLANT                                  0
#define FLAG_WORLD_MAP_NAVEL_ROCK_EXTERIOR                          0
#define FLAG_WORLD_MAP_MT_EMBER_EXTERIOR                            0
#define FLAG_WORLD_MAP_THREE_ISLAND_BERRY_FOREST                    0
#define FLAG_WORLD_MAP_FOUR_ISLAND_ICEFALL_CAVE_ENTRANCE            0
#define FLAG_WORLD_MAP_FIVE_ISLAND_ROCKET_WAREHOUSE                 0
#define FLAG_WORLD_MAP_TRAINER_TOWER_LOBBY                          0
#define FLAG_WORLD_MAP_SIX_ISLAND_DOTTED_HOLE_1F                    0
#define FLAG_WORLD_MAP_FIVE_ISLAND_LOST_CAVE_ENTRANCE               0
#define FLAG_WORLD_MAP_SIX_ISLAND_PATTERN_BUSH                      0
#define FLAG_WORLD_MAP_SIX_ISLAND_ALTERING_CAVE                     0
#define FLAG_WORLD_MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER     0
#define FLAG_WORLD_MAP_THREE_ISLAND_DUNSPARCE_TUNNEL                0
#define FLAG_WORLD_MAP_SEVEN_ISLAND_SEVAULT_CANYON_TANOBY_KEY       0
#define FLAG_WORLD_MAP_BIRTH_ISLAND_EXTERIOR                        0

#endif

#if TESTING
#define TESTING_FLAGS_START                     0x5000
#define TESTING_FLAG_SLEEP_CLAUSE               (TESTING_FLAGS_START + 0x0)
#define TESTING_FLAG_INVERSE_BATTLE             (TESTING_FLAGS_START + 0x1)
#define TESTING_FLAG_TRAINER_SLIDES             (TESTING_FLAGS_START + 0x2)
#define TESTING_FLAG_UNUSED_3                   (TESTING_FLAGS_START + 0x3)
#define TESTING_FLAG_UNUSED_4                   (TESTING_FLAGS_START + 0x4)
#define TESTING_FLAG_UNUSED_5                   (TESTING_FLAGS_START + 0x5)
#define TESTING_FLAG_UNUSED_6                   (TESTING_FLAGS_START + 0x6)
#define TESTING_FLAG_UNUSED_7                   (TESTING_FLAGS_START + 0x7)
#endif // TESTING


#endif // GUARD_CONSTANTS_FLAGS_H

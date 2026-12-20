// Project Jade (goal 15): written by `py jade/tools/jade.py tms apply` from jade/input/tutor.json. Do not edit by hand.
// One item per TM, in slot order. They don't have a set flingPower, as that's handled by GetFlingPowerFromItemId.

    [ITEM_TM_CUT] =
    {
        .name = ITEM_NAME("TM001"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A basic cutting\n"
            "attack. Cuts down\n"
            "thin trees."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ROCK_SMASH] =
    {
        .name = ITEM_NAME("TM002"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A punch that may\n"
            "lower Defense.\n"
            "Smashes boulders."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_STRENGTH] =
    {
        .name = ITEM_NAME("TM003"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A mighty attack.\n"
            "Moves big\n"
            "boulders."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SURF] =
    {
        .name = ITEM_NAME("TM004"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Rides a big wave\n"
            "at all foes.\n"
            "Crosses water."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_FLY] =
    {
        .name = ITEM_NAME("TM005"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Flies up, then\n"
            "strikes next turn.\n"
            "Soars to towns."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DIVE] =
    {
        .name = ITEM_NAME("TM006"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Dives, then hits\n"
            "next turn. Lets\n"
            "you dive deep."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_WATERFALL] =
    {
        .name = ITEM_NAME("TM007"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A swift charge\n"
            "that may flinch.\n"
            "Climbs waterfalls."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SUNNY_DAY] =
    {
        .name = ITEM_NAME("TM008"),
        .price = 2000,
        .description = COMPOUND_STRING(
            "Boosts the power\n"
            "of Fire-type moves\n"
            "for 5 turns."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SOLAR_BEAM] =
    {
        .name = ITEM_NAME("TM009"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Absorbs sunlight in\n"
            "the 1st turn, then\n"
            "attacks next turn."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SOLAR_BLADE] =
    {
        .name = ITEM_NAME("TM010"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Gathers light, then\n"
            "slashes. No charge\n"
            "in the sun."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_RAIN_DANCE] =
    {
        .name = ITEM_NAME("TM011"),
        .price = 2000,
        .description = COMPOUND_STRING(
            "Boosts the power\n"
            "of Water-type\n"
            "moves for 5 turns."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_THUNDER] =
    {
        .name = ITEM_NAME("TM012"),
        .price = 5500,
        .description = COMPOUND_STRING(
            "Strikes the foe\n"
            "with a thunderbolt.\n"
            "It may paralyze."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_HAIL] =
    {
        .name = ITEM_NAME("TM013"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Boosts the\n"
            "Defense of Ice-\n"
            "types for 5 turns."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BLIZZARD] =
    {
        .name = ITEM_NAME("TM014"),
        .price = 5500,
        .description = COMPOUND_STRING(
            "A snow-and-wind\n"
            "attack that may\n"
            "cause frostbite."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SANDSTORM] =
    {
        .name = ITEM_NAME("TM015"),
        .price = 2000,
        .description = COMPOUND_STRING(
            "Causes a sandstorm\n"
            "that hits\n"
            "over 5 turns."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SCORCHING_SANDS] =
    {
        .name = ITEM_NAME("TM016"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hurls scorching\n"
            "sand. May burn\n"
            "the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ELECTRIC_TERRAIN] =
    {
        .name = ITEM_NAME("TM017"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Charges the field.\n"
            "Boosts Electric\n"
            "moves."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_GRASSY_TERRAIN] =
    {
        .name = ITEM_NAME("TM018"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Grass covers the\n"
            "field. Boosts Grass\n"
            "moves."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_MISTY_TERRAIN] =
    {
        .name = ITEM_NAME("TM019"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Mist covers the\n"
            "field. Weakens\n"
            "Dragon moves."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SWORDS_DANCE] =
    {
        .name = ITEM_NAME("TM020"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A fierce dance\n"
            "that sharply\n"
            "boosts Attack."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_NASTY_PLOT] =
    {
        .name = ITEM_NAME("TM021"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Plots wicked deeds\n"
            "to sharply boost\n"
            "Sp. Atk."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_CALM_MIND] =
    {
        .name = ITEM_NAME("TM022"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Raises Sp. Atk and\n"
            "Sp. Def by focusing\n"
            "the mind."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_WORK_UP] =
    {
        .name = ITEM_NAME("TM023"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Fires up the user\n"
            "to boost Attack\n"
            "and Sp. Atk."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_AMNESIA] =
    {
        .name = ITEM_NAME("TM024"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Forgets worries to\n"
            "sharply boost\n"
            "Sp. Def."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_STORED_POWER] =
    {
        .name = ITEM_NAME("TM025"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Gets stronger for\n"
            "each stat boost\n"
            "the user has."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_IRON_DEFENSE] =
    {
        .name = ITEM_NAME("TM026"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hardens the body\n"
            "to sharply boost\n"
            "Defense."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BODY_PRESS] =
    {
        .name = ITEM_NAME("TM027"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slams its body in.\n"
            "Uses Defense, not\n"
            "Attack."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ROCK_POLISH] =
    {
        .name = ITEM_NAME("TM028"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Polishes the body\n"
            "to sharply boost\n"
            "Speed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_PROTECT] =
    {
        .name = ITEM_NAME("TM029"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Negates all damage,\n"
            "but may fail if used\n"
            "in succession."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DOUBLE_TEAM] =
    {
        .name = ITEM_NAME("TM030"),
        .price = 2000,
        .description = COMPOUND_STRING(
            "Creates illusory\n"
            "copies to raise\n"
            "evasiveness."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_REFLECT] =
    {
        .name = ITEM_NAME("TM031"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Creates a wall of\n"
            "light that weakens\n"
            "physical attacks."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_LIGHT_SCREEN] =
    {
        .name = ITEM_NAME("TM032"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Creates a wall of\n"
            "light that reduces\n"
            "special damage."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_MIST] =
    {
        .name = ITEM_NAME("TM033"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A mist protects\n"
            "the team from\n"
            "stat drops."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_REST] =
    {
        .name = ITEM_NAME("TM034"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "The user sleeps for\n"
            "2 turns to restore\n"
            "health and status."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ROOST] =
    {
        .name = ITEM_NAME("TM035"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Rests on land to\n"
            "restore half of\n"
            "its HP."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_MOONLIGHT] =
    {
        .name = ITEM_NAME("TM036"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Restores HP. The\n"
            "weather changes\n"
            "the amount."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DRAGON_CLAW] =
    {
        .name = ITEM_NAME("TM037"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hooks and slashes\n"
            "the foe with long,\n"
            "sharp claws."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SHADOW_CLAW] =
    {
        .name = ITEM_NAME("TM038"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slashes with a claw\n"
            "from shadows. High\n"
            "critical hit."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_NIGHT_SLASH] =
    {
        .name = ITEM_NAME("TM039"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slashes the foe\n"
            "when it is off\n"
            "guard. High crit."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_X_SCISSOR] =
    {
        .name = ITEM_NAME("TM040"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slashes the foe\n"
            "with crossed claws\n"
            "or blades."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_FURY_CUTTER] =
    {
        .name = ITEM_NAME("TM041"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Cuts the foe. Grows\n"
            "stronger if used\n"
            "in a row."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_CROSS_POISON] =
    {
        .name = ITEM_NAME("TM042"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slashes with a\n"
            "poison blade. May\n"
            "poison."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_LOW_KICK] =
    {
        .name = ITEM_NAME("TM043"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A low kick that is\n"
            "stronger against\n"
            "heavy foes."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BRICK_BREAK] =
    {
        .name = ITEM_NAME("TM044"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Destroys barriers\n"
            "like Light Screen\n"
            "and causes damage."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SEISMIC_TOSS] =
    {
        .name = ITEM_NAME("TM045"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Tosses the foe.\n"
            "Damage equals the\n"
            "user's level."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_POWER_UP_PUNCH] =
    {
        .name = ITEM_NAME("TM046"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A punch that raises\n"
            "Attack when it\n"
            "hits."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_FOCUS_BLAST] =
    {
        .name = ITEM_NAME("TM047"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Focus, then blast.\n"
            "May lower the\n"
            "foe's Sp. Def."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_HYPER_BEAM] =
    {
        .name = ITEM_NAME("TM048"),
        .price = 7500,
        .description = COMPOUND_STRING(
            "Powerful, but needs\n"
            "recharging the\n"
            "next turn."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BODY_SLAM] =
    {
        .name = ITEM_NAME("TM049"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slams the whole\n"
            "body into the foe.\n"
            "May paralyze."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_FACADE] =
    {
        .name = ITEM_NAME("TM050"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Boosts power when\n"
            "poisoned, burned,\n"
            "or paralyzed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_RETURN] =
    {
        .name = ITEM_NAME("TM051"),
        .price = 1000,
        .description = COMPOUND_STRING(
            "The more the user\n"
            "likes you, the more\n"
            "powerful this move."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_NATURAL_GIFT] =
    {
        .name = ITEM_NAME("TM052"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Power and type\n"
            "vary with the\n"
            "held Berry."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_HIDDEN_POWER] =
    {
        .name = ITEM_NAME("TM053"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "The type\n"
            "varies among\n"
            "different Pokémon."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_THUNDERBOLT] =
    {
        .name = ITEM_NAME("TM054"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A powerful electric\n"
            "attack that may\n"
            "cause paralysis."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DISCHARGE] =
    {
        .name = ITEM_NAME("TM055"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Lets loose a flare\n"
            "of electricity.\n"
            "May paralyze."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SHOCK_WAVE] =
    {
        .name = ITEM_NAME("TM056"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Zaps the foe with a\n"
            "jolt of electricity\n"
            "that never misses."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_VOLT_SWITCH] =
    {
        .name = ITEM_NAME("TM057"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hits, then returns\n"
            "to switch out."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ELECTROWEB] =
    {
        .name = ITEM_NAME("TM058"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Snares the foe in\n"
            "electric webbing.\n"
            "Lowers Speed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_NUZZLE] =
    {
        .name = ITEM_NAME("TM059"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Nuzzles the foe\n"
            "with charged\n"
            "cheeks. Paralyzes."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_THUNDER_WAVE] =
    {
        .name = ITEM_NAME("TM060"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A weak jolt that\n"
            "paralyzes the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_FLAMETHROWER] =
    {
        .name = ITEM_NAME("TM061"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Looses a stream of\n"
            "fire that may burn\n"
            "the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_FIRE_BLAST] =
    {
        .name = ITEM_NAME("TM062"),
        .price = 5500,
        .description = COMPOUND_STRING(
            "A powerful fire\n"
            "attack that may\n"
            "burn the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_OVERHEAT] =
    {
        .name = ITEM_NAME("TM063"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Enables full-power\n"
            "attack, but harshly\n"
            "lowers Sp. Atk."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_INFERNO] =
    {
        .name = ITEM_NAME("TM064"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Engulfs the foe in\n"
            "intense fire.\n"
            "Always burns."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_INCINERATE] =
    {
        .name = ITEM_NAME("TM065"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Burns the foe and\n"
            "burns up Berries."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_MYSTICAL_FIRE] =
    {
        .name = ITEM_NAME("TM066"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Breathes a magical\n"
            "fire. Lowers the\n"
            "foe's Sp. Atk."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BURNING_JEALOUSY] =
    {
        .name = ITEM_NAME("TM067"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Burns foes whose\n"
            "stats were boosted\n"
            "this turn."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_WILL_O_WISP] =
    {
        .name = ITEM_NAME("TM068"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A sinister flame\n"
            "that inflicts a\n"
            "burn."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_LIQUIDATION] =
    {
        .name = ITEM_NAME("TM069"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slams with water.\n"
            "May lower the\n"
            "foe's Defense."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SCALD] =
    {
        .name = ITEM_NAME("TM070"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Shoots boiling\n"
            "water. May burn\n"
            "the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_WATER_PULSE] =
    {
        .name = ITEM_NAME("TM071"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Generates an\n"
            "ultrasonic wave\n"
            "that may confuse."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BRINE] =
    {
        .name = ITEM_NAME("TM072"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hits hard if the\n"
            "foe is at half\n"
            "HP or less."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_CHILLING_WATER] =
    {
        .name = ITEM_NAME("TM073"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Splashes chilly\n"
            "water. Lowers the\n"
            "foe's Attack."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ICE_BEAM] =
    {
        .name = ITEM_NAME("TM074"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Fires an icy cold\n"
            "beam that may\n"
            "cause frostbite."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ICY_WIND] =
    {
        .name = ITEM_NAME("TM075"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A chilling wind\n"
            "that lowers the\n"
            "foe's Speed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ICE_SPINNER] =
    {
        .name = ITEM_NAME("TM076"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Spins ice at the\n"
            "foe. Removes any\n"
            "terrain."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ICE_SHARD] =
    {
        .name = ITEM_NAME("TM077"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Flings a shard of\n"
            "ice. Always goes\n"
            "first."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_TRIPLE_AXEL] =
    {
        .name = ITEM_NAME("TM078"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Kicks three times,\n"
            "getting stronger\n"
            "each hit."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_GIGA_DRAIN] =
    {
        .name = ITEM_NAME("TM079"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Recovers half the\n"
            "HP of the damage \n"
            "this move inflicts."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_MEGA_DRAIN] =
    {
        .name = ITEM_NAME("TM080"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Absorbs HP from\n"
            "the foe. Restores\n"
            "half of damage."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ENERGY_BALL] =
    {
        .name = ITEM_NAME("TM081"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Draws power from\n"
            "nature. May lower\n"
            "Sp. Def."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SEED_BOMB] =
    {
        .name = ITEM_NAME("TM082"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slams a barrage\n"
            "of hard seeds\n"
            "onto the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BULLET_SEED] =
    {
        .name = ITEM_NAME("TM083"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Shoots 2 to 5 seeds\n"
            "in a row to strike\n"
            "the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_GRASS_KNOT] =
    {
        .name = ITEM_NAME("TM084"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Trips the foe with\n"
            "grass. Heavy foes\n"
            "take more."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_TRAILBLAZE] =
    {
        .name = ITEM_NAME("TM085"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Charges through\n"
            "grass. Boosts the\n"
            "user's Speed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_PSYCHIC] =
    {
        .name = ITEM_NAME("TM086"),
        .price = 2000,
        .description = COMPOUND_STRING(
            "A powerful psychic\n"
            "attack that may\n"
            "lower Sp. Def."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SKILL_SWAP] =
    {
        .name = ITEM_NAME("TM087"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Switches Abilities\n"
            "with the foe on the\n"
            "turn this is used."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SHADOW_BALL] =
    {
        .name = ITEM_NAME("TM088"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hurls a dark lump\n"
            "at the foe. It may\n"
            "lower Sp. Def."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SHADOW_SNEAK] =
    {
        .name = ITEM_NAME("TM089"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Extends the user's\n"
            "shadow to strike\n"
            "first."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_HEX] =
    {
        .name = ITEM_NAME("TM090"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Doubles in power\n"
            "if the foe has a\n"
            "status problem."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_CURSE] =
    {
        .name = ITEM_NAME("TM091"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Ghosts curse the\n"
            "foe for half HP.\n"
            "Others boost Atk."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SLUDGE_BOMB] =
    {
        .name = ITEM_NAME("TM092"),
        .price = 1000,
        .description = COMPOUND_STRING(
            "Hurls sludge at the\n"
            "foe. It may poison\n"
            "the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SLUDGE_WAVE] =
    {
        .name = ITEM_NAME("TM093"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A wave of sludge.\n"
            "May poison the\n"
            "foes."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_GUNK_SHOT] =
    {
        .name = ITEM_NAME("TM094"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Shoots filthy\n"
            "garbage. May\n"
            "poison the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_POISON_JAB] =
    {
        .name = ITEM_NAME("TM095"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Stabs with a\n"
            "poisoned jab. May\n"
            "poison the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_CLEAR_SMOG] =
    {
        .name = ITEM_NAME("TM096"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hits with a smog.\n"
            "Resets the foe's\n"
            "stat changes."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_TOXIC] =
    {
        .name = ITEM_NAME("TM097"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Poisons the foe\n"
            "with a toxin that\n"
            "gradually worsens."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_VENOSHOCK] =
    {
        .name = ITEM_NAME("TM098"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Doubles in power\n"
            "if the foe is\n"
            "poisoned."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_TOXIC_SPIKES] =
    {
        .name = ITEM_NAME("TM099"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Scatters poison\n"
            "spikes. Poisons\n"
            "foes that land."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DARK_PULSE] =
    {
        .name = ITEM_NAME("TM100"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Releases a horrible\n"
            "aura. May make\n"
            "the foe flinch."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SNARL] =
    {
        .name = ITEM_NAME("TM101"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Yells and rants.\n"
            "Lowers the foes'\n"
            "Sp. Atk."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BRUTAL_SWING] =
    {
        .name = ITEM_NAME("TM102"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Swings its body\n"
            "around wildly to\n"
            "hit all around."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_THIEF] =
    {
        .name = ITEM_NAME("TM103"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "While attacking,\n"
            "it steals the\n"
            "foe's held item."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_PAYBACK] =
    {
        .name = ITEM_NAME("TM104"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Doubles in power\n"
            "if the user moves\n"
            "after the foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_FLING] =
    {
        .name = ITEM_NAME("TM105"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Flings the held\n"
            "item at the foe.\n"
            "Effect varies."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_TAUNT] =
    {
        .name = ITEM_NAME("TM106"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "The foe can only\n"
            "use attack moves\n"
            "for 3 turns."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DAZZLING_GLEAM] =
    {
        .name = ITEM_NAME("TM107"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Emits a bright\n"
            "flash that hits\n"
            "all foes."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_MOONBLAST] =
    {
        .name = ITEM_NAME("TM108"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Borrows the power\n"
            "of the moon. May\n"
            "lower Sp. Atk."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_PLAY_ROUGH] =
    {
        .name = ITEM_NAME("TM109"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Plays rough with\n"
            "the foe. May lower\n"
            "Attack."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DRAINING_KISS] =
    {
        .name = ITEM_NAME("TM110"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "An energy-draining\n"
            "kiss. Restores\n"
            "3/4 of damage."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DISARMING_VOICE] =
    {
        .name = ITEM_NAME("TM111"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Lets out a charming\n"
            "cry that never\n"
            "misses."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BABY_DOLL_EYES] =
    {
        .name = ITEM_NAME("TM112"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Stares with big\n"
            "eyes. Lowers the\n"
            "foe's Attack."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ATTRACT] =
    {
        .name = ITEM_NAME("TM113"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Makes it tough for\n"
            "the opposite\n"
            "gender to attack."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DRAGON_PULSE] =
    {
        .name = ITEM_NAME("TM114"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Shakes the air with\n"
            "a draconic pulse."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DRAGON_RUSH] =
    {
        .name = ITEM_NAME("TM115"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Charges with great\n"
            "menace. May make\n"
            "the foe flinch."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DRAGON_TAIL] =
    {
        .name = ITEM_NAME("TM116"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Knocks the foe\n"
            "away and drags in\n"
            "another one."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BREAKING_SWIPE] =
    {
        .name = ITEM_NAME("TM117"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Swings its tail.\n"
            "Lowers the foes'\n"
            "Attack."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DUAL_CHOP] =
    {
        .name = ITEM_NAME("TM118"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Chops the foe\n"
            "twice with hard\n"
            "attacks."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_IRON_HEAD] =
    {
        .name = ITEM_NAME("TM119"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slams the foe with\n"
            "a hard head. May\n"
            "make it flinch."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_IRON_TAIL] =
    {
        .name = ITEM_NAME("TM120"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slams the foe with\n"
            "a hard tail. It may\n"
            "lower Defense."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_FLASH_CANNON] =
    {
        .name = ITEM_NAME("TM121"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Releases a blast\n"
            "of light. May\n"
            "lower Sp. Def."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SMART_STRIKE] =
    {
        .name = ITEM_NAME("TM122"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Stabs with a sharp\n"
            "horn. Never\n"
            "misses."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_HEAVY_SLAM] =
    {
        .name = ITEM_NAME("TM123"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slams with a heavy\n"
            "body. Heavier\n"
            "means stronger."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_GYRO_BALL] =
    {
        .name = ITEM_NAME("TM124"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Spins fast. Slower\n"
            "users hit the\n"
            "harder."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_STEEL_WING] =
    {
        .name = ITEM_NAME("TM125"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slams into the\n"
            "foe. This may\n"
            "raise Defense."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_EARTHQUAKE] =
    {
        .name = ITEM_NAME("TM126"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Causes a quake\n"
            "that hits all\n"
            "other Pokémon."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BULLDOZE] =
    {
        .name = ITEM_NAME("TM127"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Stomps the ground\n"
            "to hit all. Lowers\n"
            "Speed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DIG] =
    {
        .name = ITEM_NAME("TM128"),
        .price = 2000,
        .description = COMPOUND_STRING(
            "Digs underground\n"
            "the 1st turn, then\n"
            "strikes next turn."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_HIGH_HORSEPOWER] =
    {
        .name = ITEM_NAME("TM129"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A full-body strike\n"
            "with no side\n"
            "effects."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_STOMPING_TANTRUM] =
    {
        .name = ITEM_NAME("TM130"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Stronger if the\n"
            "last move failed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_MUD_SHOT] =
    {
        .name = ITEM_NAME("TM131"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hurls mud. Lowers\n"
            "the foe's Speed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_STONE_EDGE] =
    {
        .name = ITEM_NAME("TM132"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Stabs with sharp\n"
            "stones. High\n"
            "critical hit."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ROCK_TOMB] =
    {
        .name = ITEM_NAME("TM133"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Stops the foe from\n"
            "moving with rocks.\n"
            "May lower Speed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ROCK_BLAST] =
    {
        .name = ITEM_NAME("TM134"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hurls boulders 2\n"
            "to 5 times in a\n"
            "row."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ROLLOUT] =
    {
        .name = ITEM_NAME("TM135"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Rolls for 5 turns,\n"
            "growing stronger\n"
            "each hit."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_POWER_GEM] =
    {
        .name = ITEM_NAME("TM136"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Fires a ray of\n"
            "light from gems."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SMACK_DOWN] =
    {
        .name = ITEM_NAME("TM137"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Throws a rock to\n"
            "ground Flying foes."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_AIR_SLASH] =
    {
        .name = ITEM_NAME("TM138"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Slashes with air.\n"
            "May make the foe\n"
            "flinch."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_AIR_CUTTER] =
    {
        .name = ITEM_NAME("TM139"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Cuts with razor\n"
            "wind. High critical\n"
            "hit ratio."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_AERIAL_ACE] =
    {
        .name = ITEM_NAME("TM140"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "An extremely fast\n"
            "attack that can't\n"
            "be avoided."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_ACROBATICS] =
    {
        .name = ITEM_NAME("TM141"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Nimble strikes.\n"
            "Stronger without\n"
            "a held item."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_PLUCK] =
    {
        .name = ITEM_NAME("TM142"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Pecks the foe and\n"
            "eats its Berry."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_TAILWIND] =
    {
        .name = ITEM_NAME("TM143"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A whirlwind that\n"
            "doubles the team's\n"
            "Speed."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_DEFOG] =
    {
        .name = ITEM_NAME("TM144"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A strong wind that\n"
            "lowers evasion and\n"
            "clears hazards."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_U_TURN] =
    {
        .name = ITEM_NAME("TM145"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Hits, then returns\n"
            "to switch out."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_BUG_BITE] =
    {
        .name = ITEM_NAME("TM146"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Bites the foe and\n"
            "eats its Berry."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_LUNGE] =
    {
        .name = ITEM_NAME("TM147"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Lunges at the foe.\n"
            "Lowers its Attack."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SKITTER_SMACK] =
    {
        .name = ITEM_NAME("TM148"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Skitters behind,\n"
            "smacks. Lowers\n"
            "Sp. Atk."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_SIGNAL_BEAM] =
    {
        .name = ITEM_NAME("TM149"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "A strange beam.\n"
            "May confuse the\n"
            "foe."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

    [ITEM_TM_INFESTATION] =
    {
        .name = ITEM_NAME("TM150"),
        .price = 3000,
        .description = COMPOUND_STRING(
            "Infests the foe.\n"
            "Traps it for 4-5\n"
            "turns."),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

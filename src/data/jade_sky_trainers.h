// Project Jade (G13-o): the Sky Trainers, Claude's draft (user, 2027-01-01: "draft sky trainers as soaring
// encounters"; then: "only 5 total sky trainers, 2 are visible on the map each day"). Two of them are out each day. Their teams are lines: each Pokémon is the stage its level has
// reached. A party takes the last 2, 3, 3, 4 or 5 slots (up to 5 Badges, 6, 7, 8, after the Hall of Fame), so the
// first slot only comes out after the Hall of Fame and the second from 8 Badges. The ace is last.
// Levels: the ace 32 / 36 / 40 / 45 / 60, the rest 2 below (src/jade_sky_trainers.c).
// Every one flies: Flying type, or Levitate (JadeSky_BuildParty gives it). Only families Jade has switched on
// (include/config/species_enabled.h), and Jade's own typings (its Gyarados is Water/Dragon, its Flygon has no Levitate).
// Evolution levels are the game's, except for stone and friendship evolutions (marked *), which are ours.

static const u8 sText_SkyIntro_Kai[] = _("Nothing beats the wind up here!\nShow me how your POKéMON fly!");
static const u8 sText_SkyDefeat_Kai[] = _("Blown right out of the sky...");
static const u8 sText_SkyRefuse_Kai[] = _("None of your POKéMON can fly!\nCome back with one that can.");

static const u8 sText_SkyIntro_Mira[] = _("Dragons ride these clouds with me.\nCare to test them?");
static const u8 sText_SkyDefeat_Mira[] = _("My dragons bow to you!");
static const u8 sText_SkyRefuse_Mira[] = _("Up here we battle on the wing.\nBring a POKéMON that flies!");

static const u8 sText_SkyIntro_Rook[] = _("The night birds follow me.\nDon't look down!");
static const u8 sText_SkyDefeat_Rook[] = _("Dark wings, clipped...");
static const u8 sText_SkyRefuse_Rook[] = _("No wings, no battle.\nThat's the rule of the sky.");

static const u8 sText_SkyIntro_Marina[] = _("The sea breeze carries us high!\nLet's battle over the waves!");
static const u8 sText_SkyDefeat_Marina[] = _("Washed out by the tide!");
static const u8 sText_SkyRefuse_Marina[] = _("Your POKéMON would fall into the\nsea! Bring one that can fly.");

static const u8 sText_SkyIntro_Esme[] = _("Fufu... my friends just float.\nDo yours?");
static const u8 sText_SkyDefeat_Esme[] = _("Vanished into thin air...");
static const u8 sText_SkyRefuse_Esme[] = _("Nothing of yours floats...\nHow dull. Come back later.");

#define SKY_TEXTS(name) sText_SkyIntro_##name, sText_SkyDefeat_##name, sText_SkyRefuse_##name

static const struct JadeSkyTrainer sJadeSkyTrainers[JADE_SKY_TRAINER_COUNT] =
{
    // KAI: birds of prey
    {TRAINER_JADE_SKY_KAI, FALSE, ITEM_SWIFT_FEATHER, ITEM_FLYING_GEM, SKY_TEXTS(Kai), {
        LINE3(PIDGEY, 18, PIDGEOTTO, 36, PIDGEOT, ITEM_NONE),
        LINE3(FLETCHLING, 17, FLETCHINDER, 35, TALONFLAME, ITEM_NONE),
        LINE3(PIDOVE, 21, TRANQUILL, 32, UNFEZANT, ITEM_NONE),
        LINE2(RUFFLET, 54, BRAVIARY, ITEM_NONE),
        LINE3(STARLY, 14, STARAVIA, 34, STARAPTOR, ITEM_SHARP_BEAK),
    }},
    // MIRA: cloud dragons
    {TRAINER_JADE_SKY_MIRA, TRUE, ITEM_HEALTH_FEATHER, ITEM_DRAGON_GEM, SKY_TEXTS(Mira), {
        LINE1(DRAGONITE, ITEM_NONE),
        LINE1(SALAMENCE, ITEM_NONE),
        LINE2(NOIBAT, 48, NOIVERN, ITEM_NONE),
        LINE1(TROPIUS, ITEM_NONE),
        LINE2(SWABLU, 35, ALTARIA, ITEM_DRAGON_FANG),
    }},
    // ROOK: night flyers
    {TRAINER_JADE_SKY_ROOK, FALSE, ITEM_MUSCLE_FEATHER, ITEM_DARK_GEM, SKY_TEXTS(Rook), {
        LINE2(VULLABY, 54, MANDIBUZZ, ITEM_NONE),
        LINE2(GLIGAR, 40, GLISCOR, ITEM_NONE), // * Gliscor
        LINE3(ZUBAT, 22, GOLBAT, 40, CROBAT, ITEM_NONE), // * Crobat
        LINE2(WOOBAT, 30, SWOOBAT, ITEM_NONE), // * Swoobat
        LINE2(MURKROW, 40, HONCHKROW, ITEM_BLACK_GLASSES), // * Honchkrow
    }},
    // MARINA: sea winds and the moon's tide
    {TRAINER_JADE_SKY_MARINA, TRUE, ITEM_HEALTH_FEATHER, ITEM_WATER_GEM, SKY_TEXTS(Marina), {
        LINE1(LUNATONE, ITEM_NONE),
        LINE1(DELIBIRD, ITEM_NONE),
        LINE2(DUCKLETT, 35, SWANNA, ITEM_NONE),
        LINE2(WINGULL, 25, PELIPPER, ITEM_NONE),
        LINE2(MANTYKE, 30, MANTINE, ITEM_MYSTIC_WATER), // * Mantine
    }},
    // ESME: things that float
    {TRAINER_JADE_SKY_ESME, TRUE, ITEM_GENIUS_FEATHER, ITEM_GHOST_GEM, SKY_TEXTS(Esme), {
        LINE2(KOFFING, 35, WEEZING, ITEM_NONE),
        LINE1(CHIMECHO, ITEM_NONE),
        LINE2(GASTLY, 25, HAUNTER, ITEM_NONE),
        LINE2(DRIFLOON, 28, DRIFBLIM, ITEM_NONE),
        LINE2(MISDREAVUS, 40, MISMAGIUS, ITEM_SPELL_TAG), // * Mismagius
    }},
};

#undef SKY_TEXTS

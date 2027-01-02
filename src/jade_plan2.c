#include "global.h"
#include "battle_main.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "item.h"
#include "jade_difficulty.h"
#include "jade_plan2.h"
#include "jade_quests.h"
#include "jade_season.h"
#include "money.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokeblock.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "region_map.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/decorations.h"
#include "constants/items.h"
#include "constants/jade_quests.h"
#include "constants/jade_size.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/rtc.h"
#include "constants/species.h"
#include "constants/weather.h"

// Project Jade (G19-w, flow 85): Quest plan 2. See include/jade_plan2.h.

extern const u8 JadeP2_EventScript_FieldNotes2Call[];
extern const u8 JadeP2_EventScript_FieldNotes3Call[];
extern const u8 JadeP2_EventScript_FanMail2Call[];
extern const u8 JadeP2_EventScript_Rydel2Call[];
extern const u8 JadeP2_EventScript_OldRival2Call[];
extern const u8 JadeP2_EventScript_PageBlows[];
extern const u8 JadeP2_EventScript_WurmpleArgument[];
extern const u8 JadeP2_EventScript_OldRivalAppears[];
extern const u8 JadeP2_EventScript_RaftHelp[];
extern const u8 JadeP2_EventScript_NoiseComplaint[];
extern const u8 JadeP2_EventScript_SummitPhoto[];
extern const u8 JadeP2_EventScript_WeatherSeen[];
extern const u8 JadeP2_EventScript_CourierDelivered[];

#define MAP_ID(m) ((MAP_GROUP(m) << 8) | MAP_NUM(m))

static u32 CurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

static bool32 AtStage(u32 quest, u32 stage)
{
    return JadeQuests_GetStatus(quest) == JQS_ACTIVE && JadeQuests_GetStage(quest) == stage;
}

static bool32 Near(s32 x, s32 y, s32 cx, s32 cy, s32 dist)
{
    return x - cx <= dist && cx - x <= dist && y - cy <= dist && cy - y <= dist;
}

static u32 Today(void)
{
    RtcCalcLocalTime();
    return gLocalTime.days;
}

static u32 TrainerSalt(void)
{
    return gSaveBlock2Ptr->playerTrainerId[0] ^ gSaveBlock2Ptr->playerTrainerId[2];
}

// The species at the bottom of an evolution family (Breloom -> Shroomish).
static u32 FamilyBase(u32 species)
{
    for (u32 i = 0; i < 4; i++)
    {
        u32 pre = GetSpeciesPreEvolution(species);

        if (pre == SPECIES_NONE)
            break;
        species = pre;
    }
    return species;
}

static bool32 IsMon(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG);
}

static struct Pokemon *Lead(void)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsMon(&gParties[B_TRAINER_PLAYER][i]))
            return &gParties[B_TRAINER_PLAYER][i];
    }
    return NULL;
}

static bool32 MonHasType(struct Pokemon *mon, enum Type type)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);

    return GetSpeciesType(species, 0) == type || GetSpeciesType(species, 1) == type;
}

// ------------------------------------------------------------------ Field notes: species seen

static const u16 sNotesList1[] = { // Routes 101-103
    SPECIES_POOCHYENA, SPECIES_ZIGZAGOON, SPECIES_WURMPLE, SPECIES_RATTATA, SPECIES_SENTRET, SPECIES_LOTAD, SPECIES_SEEDOT,
    SPECIES_RALTS, SPECIES_NIDORAN_F, SPECIES_NIDORAN_M, SPECIES_PICHU, SPECIES_FARFETCHD, SPECIES_MARILL, SPECIES_WINGULL,
    SPECIES_PIDGEY, SPECIES_CATERPIE, SPECIES_WEEDLE, SPECIES_MURKROW, SPECIES_MEOWTH,
};
static const u16 sNotesList2[] = { // the desert and the ash grass
    SPECIES_TRAPINCH, SPECIES_CACNEA, SPECIES_SANDSHREW, SPECIES_BALTOY, SPECIES_PHANPY, SPECIES_BONSLY, SPECIES_SPINDA,
    SPECIES_SKARMORY, SPECIES_SLUGMA, SPECIES_GLIGAR, SPECIES_MUNCHLAX, SPECIES_HAPPINY, SPECIES_CLODSIRE,
};
static const u16 sNotesList3[] = { // the Safari Zone
    SPECIES_DODUO, SPECIES_GIRAFARIG, SPECIES_NATU, SPECIES_TAUROS, SPECIES_WOBBUFFET, SPECIES_ODDISH, SPECIES_HERACROSS,
    SPECIES_PINSIR, SPECIES_RHYHORN, SPECIES_EXEGGCUTE, SPECIES_AIPOM, SPECIES_HOOTHOOT, SPECIES_MAREEP, SPECIES_REMORAID,
    SPECIES_SNUBBULL, SPECIES_SPINARAK, SPECIES_STANTLER, SPECIES_SUNKERN, SPECIES_HOUNDOUR, SPECIES_LEDYBA, SPECIES_MILTANK,
    SPECIES_PINECO, SPECIES_SHUCKLE, SPECIES_TEDDIURSA,
};
static const struct { const u16 *list; u8 count, needed; } sNotes[] = {
    {sNotesList1, ARRAY_COUNT(sNotesList1), 6},
    {sNotesList2, ARRAY_COUNT(sNotesList2), 4},
    {sNotesList3, ARRAY_COUNT(sNotesList3), 5},
};

u32 JadePlan2_CountSeen(u32 list)
{
    u32 n = 0;

    if (list >= ARRAY_COUNT(sNotes))
        return 0;
    for (u32 i = 0; i < sNotes[list].count; i++)
    {
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(sNotes[list].list[i]), FLAG_GET_SEEN))
            n++;
    }
    return n;
}

bool32 JadePlan2_FieldNotesDone(u32 list)
{
    return list < ARRAY_COUNT(sNotes) && JadePlan2_CountSeen(list) >= sNotes[list].needed;
}

// ------------------------------------------------------------------ the requests' tasks

static const u16 sBerries[] = {ITEM_ORAN_BERRY, ITEM_PECHA_BERRY, ITEM_CHERI_BERRY, ITEM_CHESTO_BERRY, ITEM_RAWST_BERRY,
                               ITEM_ASPEAR_BERRY, ITEM_PERSIM_BERRY};
static const u8 sSparTypes[] = {TYPE_FIGHTING, TYPE_ROCK, TYPE_WATER, TYPE_ELECTRIC, TYPE_GRASS, TYPE_FLYING, TYPE_GROUND,
                                TYPE_BUG, TYPE_FIRE, TYPE_PSYCHIC};
static const u16 sWanted[] = {ITEM_HEART_SCALE, ITEM_BIG_MUSHROOM, ITEM_PEARL, ITEM_SHOAL_SALT, ITEM_STARDUST,
                              ITEM_TINY_MUSHROOM, ITEM_SHOAL_SHELL, ITEM_RED_SHARD, ITEM_BLUE_SHARD};
static const u16 sEggSpecies[] = {SPECIES_ZIGZAGOON, SPECIES_WURMPLE, SPECIES_LOTAD, SPECIES_SEEDOT, SPECIES_RALTS,
                                  SPECIES_MAKUHITA, SPECIES_ARON, SPECIES_ELECTRIKE, SPECIES_SPINDA, SPECIES_NUMEL,
                                  SPECIES_SKITTY, SPECIES_WHISMUR};
static const u16 sMoves[] = {MOVE_EMBER, MOVE_WATER_GUN, MOVE_ABSORB, MOVE_THUNDER_SHOCK, MOVE_GUST, MOVE_BITE, MOVE_ROLLOUT,
                             MOVE_CONFUSION, MOVE_QUICK_ATTACK, MOVE_POISON_STING, MOVE_MUD_SLAP, MOVE_ROCK_THROW};
static const struct { u16 species; u8 size; } sSizes[] = {
    {SPECIES_ZIGZAGOON, JADE_SIZE_S}, {SPECIES_POOCHYENA, JADE_SIZE_XL}, {SPECIES_WINGULL, JADE_SIZE_S},
    {SPECIES_TAILLOW, JADE_SIZE_XL}, {SPECIES_MARILL, JADE_SIZE_S}, {SPECIES_GEODUDE, JADE_SIZE_XL},
    {SPECIES_MACHOP, JADE_SIZE_S}, {SPECIES_NUMEL, JADE_SIZE_XL}, {SPECIES_SANDSHREW, JADE_SIZE_S},
    {SPECIES_TRAPINCH, JADE_SIZE_XL}, {SPECIES_CACNEA, JADE_SIZE_S}, {SPECIES_SPINDA, JADE_SIZE_XL},
};
static const u8 sGymTypes[] = {TYPE_NORMAL, TYPE_FIGHTING, TYPE_WATER, TYPE_GRASS, TYPE_FIRE, TYPE_ELECTRIC, TYPE_PSYCHIC, TYPE_BUG};
static const u16 sWeatherRoutes[] = {MAP_ROUTE102, MAP_ROUTE103, MAP_ROUTE104, MAP_ROUTE110, MAP_ROUTE116, MAP_ROUTE117,
                                     MAP_ROUTE118, MAP_ROUTE115, MAP_ROUTE114, MAP_ROUTE121};
static const struct { u16 item; u8 qty; } sSupplies[] = {
    {ITEM_TINY_MUSHROOM, 2}, {ITEM_SILVER_POWDER, 1}, {ITEM_HONEY, 2}, {ITEM_LEEK, 1}, {ITEM_MIRACLE_SEED, 1},
    {ITEM_BIG_MUSHROOM, 1},
};
static const u8 sBlockColors[] = {PBLOCK_CLR_RED, PBLOCK_CLR_BLUE, PBLOCK_CLR_PINK, PBLOCK_CLR_GREEN, PBLOCK_CLR_YELLOW};
static const u8 sBlockLevels[] = {10, 15, 20, 25};
static const u16 sScarves[] = {ITEM_RED_SCARF, ITEM_BLUE_SCARF, ITEM_PINK_SCARF, ITEM_GREEN_SCARF, ITEM_YELLOW_SCARF};
static const u8 *const sColorNames[] = {COMPOUND_STRING("RED"), COMPOUND_STRING("BLUE"), COMPOUND_STRING("PINK"),
                                        COMPOUND_STRING("GREEN"), COMPOUND_STRING("YELLOW")};
static const struct { u16 map; const u8 *name; } sCourierPlaces[] = {
    {MAP_VERDANTURF_PETALBURG_GLADE, COMPOUND_STRING("VERDANTURF-PETALBURG GLADE")},
    {MAP_RUSTBORO_PETALBURG_LAKE, COMPOUND_STRING("RUSTBORO-PETALBURG LAKE")},
    {MAP_OLDALE_VERDANTURF_SPRING, COMPOUND_STRING("OLDALE-VERDANTURF SPRING")},
    {MAP_VERDANTURF_RUSTBORO_HOLLOW, COMPOUND_STRING("VERDANTURF-RUSTBORO HOLLOW")},
    {MAP_VERDANTURF_MAUVILLE_MEADOW, COMPOUND_STRING("VERDANTURF-MAUVILLE MEADOW")},
    {MAP_PETALBURG_RUSTBORO_CLEARING, COMPOUND_STRING("PETALBURG-RUSTBORO CLEARING")},
    {MAP_LAVARIDGE_VERDANTURF_TRAIL, COMPOUND_STRING("LAVARIDGE-VERDANTURF TRAIL")},
    {MAP_MAUVILLE_FORTREE_GORGE, COMPOUND_STRING("MAUVILLE-FORTREE GORGE")},
    {MAP_LITTLEROOT_SLATEPORT_COAST, COMPOUND_STRING("LITTLEROOT-SLATEPORT COAST")},
    {MAP_MAUVILLE_SLATEPORT_DUNES, COMPOUND_STRING("MAUVILLE-SLATEPORT DUNES")},
    {MAP_MAUVILLE_SLATEPORT_LAGOON, COMPOUND_STRING("MAUVILLE-SLATEPORT LAGOON")},
    {MAP_PACIFIDLOG_LILYCOVE_ROCK, COMPOUND_STRING("PACIFIDLOG-LILYCOVE ROCK")},
    {MAP_PACIFIDLOG_LILYCOVE_SANDBANKS, COMPOUND_STRING("PACIFIDLOG-LILYCOVE SANDBAR")},
};
static const u8 *const sSalvageSpots[JADE_SALVAGE_SPOTS] = {
    COMPOUND_STRING("under ROUTE 124's west"), COMPOUND_STRING("under ROUTE 124's east"), COMPOUND_STRING("under ROUTE 126"),
    COMPOUND_STRING("under ROUTE 127"), COMPOUND_STRING("under ROUTE 128"),
};

static bool32 IsWeekly(u32 request)
{
    switch (request)
    {
    case JADE_REQ_WANTED:
    case JADE_REQ_EGGS:
    case JADE_REQ_MOVE:
    case JADE_REQ_SIZE:
    case JADE_REQ_SUPPLIES:
    case JADE_REQ_POKEBLOCK:
        return TRUE;
    default:
        return FALSE;
    }
}

static u32 TaskCount(u32 request)
{
    switch (request)
    {
    case JADE_REQ_BERRY:     return ARRAY_COUNT(sBerries);
    case JADE_REQ_SPAR:      return ARRAY_COUNT(sSparTypes);
    case JADE_REQ_WANTED:    return ARRAY_COUNT(sWanted);
    case JADE_REQ_EGGS:      return ARRAY_COUNT(sEggSpecies);
    case JADE_REQ_MOVE:      return ARRAY_COUNT(sMoves);
    case JADE_REQ_SIZE:      return ARRAY_COUNT(sSizes);
    case JADE_REQ_GYM:       return 3 * ARRAY_COUNT(sGymTypes);
    case JADE_REQ_WEATHER:   return ARRAY_COUNT(sWeatherRoutes);
    case JADE_REQ_SUPPLIES:  return ARRAY_COUNT(sSupplies);
    case JADE_REQ_POKEBLOCK: return ARRAY_COUNT(sBlockColors) * ARRAY_COUNT(sBlockLevels);
    case JADE_REQ_SALVAGE:   return JADE_SALVAGE_SPOTS;
    case JADE_REQ_COURIER:   return ARRAY_COUNT(sCourierPlaces);
    default:                 return 1;
    }
}

// The day's task (the week's for the weekly ones): the same all day for one save, different between saves.
u32 JadePlan2_GetTask(u32 request)
{
    u32 period = IsWeekly(request) ? Today() / 7 : Today();

    return (period + TrainerSalt() + request * 5) % TaskCount(request);
}

static u32 NextCap(void)
{
    return JadeTier_GetNextBadgeCap();
}

static u32 GymRule(u32 task)
{
    return task % 3; // 0: one Pokémon, 1: one type, 2: a level limit
}

static u32 GymLevelLimit(void)
{
    u32 cap = NextCap();

    return cap > 10 ? cap - 5 : 5;
}

static u32 SeasonWeather(void)
{
    switch (JadeSeason_GetCurrent())
    {
    case JADE_SUMMER: return WEATHER_DROUGHT;
    case JADE_WINTER: return WEATHER_SNOW;
    default:          return WEATHER_RAIN;
    }
}

static const u8 *WeatherName(u32 weather)
{
    switch (weather)
    {
    case WEATHER_DROUGHT: return COMPOUND_STRING("under harsh sunlight");
    case WEATHER_SNOW:    return COMPOUND_STRING("in the snow");
    default:              return COMPOUND_STRING("in the rain");
    }
}

static bool32 WeatherMatches(u32 want)
{
    u32 now = GetCurrentWeather();

    if (want == WEATHER_RAIN)
        return now == WEATHER_RAIN || now == WEATHER_RAIN_THUNDERSTORM || now == WEATHER_DOWNPOUR;
    return now == want;
}

static const u8 *SizeName(u32 size)
{
    return size == JADE_SIZE_S ? COMPOUND_STRING("small") : COMPOUND_STRING("huge");
}

// Buffers the day's task in STR_VAR_1 (and 2) for the person's lines. VAR_0x8004: the request. VAR_0x8005: the task.
void JadeP2_RequestTask(void)
{
    u32 request = gSpecialVar_0x8004;
    u32 task = JadePlan2_GetTask(request);

    gSpecialVar_0x8005 = task;
    gStringVar2[0] = EOS;
    switch (request)
    {
    case JADE_REQ_BERRY:
        CopyItemName(sBerries[task], gStringVar1);
        break;
    case JADE_REQ_SPAR:
        StringCopy(gStringVar1, gTypesInfo[sSparTypes[task]].name);
        break;
    case JADE_REQ_WANTED:
        CopyItemName(sWanted[task], gStringVar1);
        break;
    case JADE_REQ_EGGS:
        StringCopy(gStringVar1, GetSpeciesName(sEggSpecies[task]));
        break;
    case JADE_REQ_MOVE:
        StringCopy(gStringVar1, GetMoveName(sMoves[task]));
        break;
    case JADE_REQ_SIZE:
        StringCopy(gStringVar1, GetSpeciesName(sSizes[task].species));
        StringCopy(gStringVar2, SizeName(sSizes[task].size));
        break;
    case JADE_REQ_GYM:
        if (GymRule(task) == 1)
            StringCopy(gStringVar1, gTypesInfo[sGymTypes[task / 3 % ARRAY_COUNT(sGymTypes)]].name);
        else
            ConvertIntToDecimalStringN(gStringVar1, GymLevelLimit(), STR_CONV_MODE_LEFT_ALIGN, 3);
        gSpecialVar_0x8005 = GymRule(task);
        break;
    case JADE_REQ_WEATHER:
        GetMapName(gStringVar1, Overworld_GetMapHeaderByGroupAndId(sWeatherRoutes[task] >> 8, sWeatherRoutes[task] & 0xFF)->regionMapSectionId, 0);
        StringCopy(gStringVar2, WeatherName(SeasonWeather()));
        break;
    case JADE_REQ_SUPPLIES:
        CopyItemNameHandlePlural(sSupplies[task].item, gStringVar1, sSupplies[task].qty);
        ConvertIntToDecimalStringN(gStringVar2, sSupplies[task].qty, STR_CONV_MODE_LEFT_ALIGN, 1);
        break;
    case JADE_REQ_POKEBLOCK:
        StringCopy(gStringVar1, sColorNames[task % ARRAY_COUNT(sBlockColors)]);
        ConvertIntToDecimalStringN(gStringVar2, sBlockLevels[task / ARRAY_COUNT(sBlockColors)], STR_CONV_MODE_LEFT_ALIGN, 2);
        break;
    case JADE_REQ_SALVAGE:
        StringCopy(gStringVar1, sSalvageSpots[task]);
        break;
    case JADE_REQ_COURIER:
        StringCopy(gStringVar1, sCourierPlaces[task].name);
        break;
    default:
        break;
    }
}

static s32 FindBlock(u32 task)
{
    u32 color = sBlockColors[task % ARRAY_COUNT(sBlockColors)];
    u32 level = sBlockLevels[task / ARRAY_COUNT(sBlockColors)];

    for (s32 i = 0; i < POKEBLOCKS_COUNT; i++)
    {
        const struct Pokeblock *block = &gSaveBlock1Ptr->pokeblocks[i];

        if (block->color == color && GetHighestPokeblocksFlavorLevel(block) >= level)
            return i;
    }
    return -1;
}

bool32 JadePlan2_CheckTask(u32 request)
{
    u32 task = JadePlan2_GetTask(request), i;
    struct Pokemon *mon;

    switch (request)
    {
    case JADE_REQ_BERRY:
        return CheckBagHasItem(sBerries[task], 1);
    case JADE_REQ_SPAR:
        mon = Lead();
        return mon != NULL && MonHasType(mon, sSparTypes[task]);
    case JADE_REQ_WANTED:
        return CheckBagHasItem(sWanted[task], 1);
    case JADE_REQ_EGGS:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            mon = &gParties[B_TRAINER_PLAYER][i];
            if (IsMon(mon) && FamilyBase(GetMonData(mon, MON_DATA_SPECIES)) == sEggSpecies[task]
             && GetMonData(mon, MON_DATA_MET_LEVEL) == 0)
                return TRUE;
        }
        return FALSE;
    case JADE_REQ_MOVE:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (IsMon(&gParties[B_TRAINER_PLAYER][i]) && MonKnowsMove(&gParties[B_TRAINER_PLAYER][i], sMoves[task]))
                return TRUE;
        }
        return FALSE;
    case JADE_REQ_SIZE:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            mon = &gParties[B_TRAINER_PLAYER][i];
            if (IsMon(mon) && FamilyBase(GetMonData(mon, MON_DATA_SPECIES)) == sSizes[task].species
             && GetMonData(mon, MON_DATA_JADE_SIZE) == sSizes[task].size)
                return TRUE;
        }
        return FALSE;
    case JADE_REQ_GYM:
    {
        u32 count = 0, ok = TRUE;

        for (i = 0; i < PARTY_SIZE; i++)
        {
            mon = &gParties[B_TRAINER_PLAYER][i];
            if (!IsMon(mon))
                continue;
            count++;
            if (GymRule(task) == 1 && !MonHasType(mon, sGymTypes[task / 3 % ARRAY_COUNT(sGymTypes)]))
                ok = FALSE;
            if (GymRule(task) == 2 && GetMonData(mon, MON_DATA_LEVEL) > GymLevelLimit())
                ok = FALSE;
        }
        if (GymRule(task) == 0)
            return count == 1;
        return ok && count != 0;
    }
    case JADE_REQ_WEATHER:
        return CurrentMap() == sWeatherRoutes[task] && WeatherMatches(SeasonWeather());
    case JADE_REQ_SUPPLIES:
        return CheckBagHasItem(sSupplies[task].item, sSupplies[task].qty);
    case JADE_REQ_POKEBLOCK:
        return FindBlock(task) >= 0;
    case JADE_REQ_COURIER:
        return CurrentMap() == sCourierPlaces[task].map;
    default:
        return FALSE;
    }
}

void JadeP2_RequestCheck(void)
{
    gSpecialVar_Result = JadePlan2_CheckTask(gSpecialVar_0x8004);
}

static void SetReward(u32 item, u32 qty, u32 item2, u32 qty2)
{
    gSpecialVar_0x8006 = item;
    gSpecialVar_0x8007 = qty;
    gSpecialVar_0x8008 = item2;
    gSpecialVar_0x8009 = qty2;
}

static void PayMoney(u32 amount)
{
    AddMoney(&gSaveBlock1Ptr->money, amount);
    ConvertIntToDecimalStringN(gStringVar2, amount, STR_CONV_MODE_LEFT_ALIGN, 6);
}

static const u16 sGems[] = {ITEM_NORMAL_GEM, ITEM_FIRE_GEM, ITEM_WATER_GEM, ITEM_ELECTRIC_GEM, ITEM_GRASS_GEM, ITEM_ICE_GEM,
                            ITEM_FIGHTING_GEM, ITEM_POISON_GEM, ITEM_GROUND_GEM, ITEM_FLYING_GEM, ITEM_PSYCHIC_GEM,
                            ITEM_BUG_GEM, ITEM_ROCK_GEM, ITEM_GHOST_GEM, ITEM_DRAGON_GEM, ITEM_DARK_GEM, ITEM_STEEL_GEM,
                            ITEM_FAIRY_GEM};

// Takes what the task asked for (an item, a Pokéblock), pays money, and names the reward: VAR_0x8006/8007 the first item
// and how many (0: none), VAR_0x8008/8009 the second. STR_VAR_2: the money paid. VAR_0x8004: the request.
void JadeP2_RequestPay(void)
{
    u32 request = gSpecialVar_0x8004;
    u32 task = JadePlan2_GetTask(request), roll;

    SetReward(ITEM_NONE, 0, ITEM_NONE, 0);
    gStringVar2[0] = EOS;
    switch (request)
    {
    case JADE_REQ_BERRY:
        RemoveBagItem(sBerries[task], 1);
        if (Today() % 2)
            SetReward(ITEM_POKE_BALL, 2, ITEM_NONE, 0);
        else
            SetReward(ITEM_POTION, 2, ITEM_NONE, 0);
        break;
    case JADE_REQ_SPAR:
        SetReward(ITEM_HEALTH_FEATHER + task % 6, 3, ITEM_NONE, 0);
        break;
    case JADE_REQ_WANTED:
        RemoveBagItem(sWanted[task], 1);
        PayMoney(max(GetItemPrice(sWanted[task]) * 2, 500));
        break;
    case JADE_REQ_EGGS:
        if (Today() / 7 % 4 == 3)
            SetReward(ITEM_EVERSTONE, 1, ITEM_NONE, 0);
        else if (Today() / 7 % 2)
            SetReward(ITEM_EXP_CANDY_M, 1, ITEM_NONE, 0);
        else
            SetReward(ITEM_EXP_CANDY_S, 2, ITEM_NONE, 0);
        break;
    case JADE_REQ_MOVE:
        SetReward(ITEM_HEART_SCALE, 2, ITEM_NONE, 0);
        break;
    case JADE_REQ_SIZE:
        switch (Today() / 7 % 3)
        {
        case 0:  SetReward(ITEM_BIG_PEARL, 1, ITEM_NONE, 0); break;
        case 1:  SetReward(ITEM_STARDUST, 2, ITEM_NONE, 0); break;
        default: SetReward(ITEM_STAR_PIECE, 1, ITEM_NONE, 0); break;
        }
        break;
    case JADE_REQ_GYM:
        PayMoney(2000);
        if (Today() % 3 == 0)
            SetReward(ITEM_EXP_CANDY_M, 1, ITEM_NONE, 0);
        break;
    case JADE_REQ_WEATHER:
        switch (SeasonWeather())
        {
        case WEATHER_DROUGHT:
            if (!FlagGet(FLAG_JADE_P2_ROCK_HEAT))
            {
                FlagSet(FLAG_JADE_P2_ROCK_HEAT);
                SetReward(ITEM_HEAT_ROCK, 1, ITEM_NONE, 0);
                return;
            }
            break;
        case WEATHER_SNOW:
            if (!FlagGet(FLAG_JADE_P2_ROCK_ICY))
            {
                FlagSet(FLAG_JADE_P2_ROCK_ICY);
                SetReward(ITEM_ICY_ROCK, 1, ITEM_NONE, 0);
                return;
            }
            break;
        default:
            if (!FlagGet(FLAG_JADE_P2_ROCK_DAMP))
            {
                FlagSet(FLAG_JADE_P2_ROCK_DAMP);
                SetReward(ITEM_DAMP_ROCK, 1, ITEM_NONE, 0);
                return;
            }
            break;
        }
        if (!FlagGet(FLAG_JADE_P2_ROCK_SMOOTH))
        {
            FlagSet(FLAG_JADE_P2_ROCK_SMOOTH);
            SetReward(ITEM_SMOOTH_ROCK, 1, ITEM_NONE, 0);
        }
        else
        {
            SetReward(ITEM_HONEY, 1, ITEM_NONE, 0);
        }
        break;
    case JADE_REQ_SUPPLIES:
        RemoveBagItem(sSupplies[task].item, sSupplies[task].qty);
        PayMoney(1500);
        gSpecialVar_0x8006 = DECOR_SMALL_CHAIR + Today() / 7 % 9; // a decoration: the script gives it
        gSpecialVar_0x8007 = 0;
        break;
    case JADE_REQ_POKEBLOCK:
    {
        s32 block = FindBlock(task);

        if (block >= 0)
            TryClearPokeblock(block);
        SetReward(ITEM_HEART_SCALE, 1, sScarves[task % ARRAY_COUNT(sBlockColors)], 1);
        break;
    }
    case JADE_REQ_SALVAGE:
        roll = Random() % 100;
        if (roll < 40)
            SetReward(ITEM_PEARL, 2, ITEM_NONE, 0);
        else if (roll < 65)
            SetReward(ITEM_BIG_PEARL, 1, ITEM_NONE, 0);
        else if (roll < 85)
            SetReward(ITEM_HEART_SCALE, 1, ITEM_NONE, 0);
        else if (roll < 96)
            SetReward(ITEM_NUGGET, 1, ITEM_NONE, 0);
        else if (roll < 98)
            SetReward(ITEM_DEEP_SEA_TOOTH, 1, ITEM_NONE, 0);
        else
            SetReward(ITEM_DEEP_SEA_SCALE, 1, ITEM_NONE, 0);
        break;
    case JADE_REQ_COURIER:
        roll = Random() % 100;
        SetReward(ITEM_HEALTH_FEATHER + Random() % 6, 3, sGems[Random() % ARRAY_COUNT(sGems)], 1);
        if (roll < 3)
            SetReward(ITEM_ABILITY_PATCH, 1, gSpecialVar_0x8006, 3);
        else if (roll < 13)
            SetReward(ITEM_BOTTLE_CAP, 1, gSpecialVar_0x8006, 3);
        break;
    default:
        break;
    }
}

// ------------------------------------------------------------------ the weekly requests' week stamps
// Five flags each: whether it was ever done, and the week (mod 16) it was last done. The same week 16 weeks later
// would read as done: a request left alone for exactly that long waits one more week.

static s32 WeeklySlot(u32 request)
{
    static const u8 sSlots[] = {JADE_REQ_WANTED, JADE_REQ_EGGS, JADE_REQ_MOVE, JADE_REQ_SIZE, JADE_REQ_SUPPLIES, JADE_REQ_POKEBLOCK};

    for (u32 i = 0; i < ARRAY_COUNT(sSlots); i++)
    {
        if (sSlots[i] == request)
            return i;
    }
    return -1;
}

bool32 JadePlan2_IsWeeklyDone(u32 request)
{
    s32 slot = WeeklySlot(request);
    u32 base, week = 0;

    if (slot < 0)
        return FALSE;
    base = FLAG_JADE_P2_WEEK_STAMPS + slot * 5;
    if (!FlagGet(base))
        return FALSE;
    for (u32 i = 0; i < 4; i++)
        week |= FlagGet(base + 1 + i) << i;
    return week == Today() / 7 % 16;
}

void JadePlan2_StampWeek(u32 request)
{
    s32 slot = WeeklySlot(request);
    u32 base, week = Today() / 7 % 16;

    if (slot < 0)
        return;
    base = FLAG_JADE_P2_WEEK_STAMPS + slot * 5;
    FlagSet(base);
    for (u32 i = 0; i < 4; i++)
    {
        if (week & (1 << i))
            FlagSet(base + 1 + i);
        else
            FlagClear(base + 1 + i);
    }
}

void JadeP2_WeeklyDone(void)
{
    gSpecialVar_Result = JadePlan2_IsWeeklyDone(gSpecialVar_0x8004);
}

void JadeP2_StampWeek(void)
{
    JadePlan2_StampWeek(gSpecialVar_0x8004);
}

// ------------------------------------------------------------------ party checks for the side quests

// VAR_0x8004: a species; TRUE if the party holds one of its family (not an Egg).
void JadeP2_HasFamily(void)
{
    u32 want = FamilyBase(gSpecialVar_0x8004);

    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsMon(&gParties[B_TRAINER_PLAYER][i]) && FamilyBase(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES)) == want)
            gSpecialVar_Result = TRUE;
    }
}

// VAR_0x8004: a species; TRUE if the party holds exactly that one.
void JadeP2_HasSpecies(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsMon(&gParties[B_TRAINER_PLAYER][i]) && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == gSpecialVar_0x8004)
            gSpecialVar_Result = TRUE;
    }
}

// A first ribbon: a Pokémon that adores its trainer (friendship 200 or more; the Verdanturf rater's "very friendly").
void JadeP2_HasAdoringMon(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (IsMon(&gParties[B_TRAINER_PLAYER][i]) && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_FRIENDSHIP) >= 200)
        {
            StringCopy(gStringVar1, GetSpeciesName(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES)));
            gSpecialVar_Result = TRUE;
            return;
        }
    }
}

// The pond derby: an XL Corphish or Crawdaunt in the party (the stored size, also with POKéMON SIZES off).
void JadeP2_HasXLCorphish(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (IsMon(mon) && FamilyBase(GetMonData(mon, MON_DATA_SPECIES)) == SPECIES_CORPHISH
         && GetMonData(mon, MON_DATA_JADE_SIZE) == JADE_SIZE_XL)
            gSpecialVar_Result = TRUE;
    }
}

void JadeP2_IsNight(void)
{
    gSpecialVar_Result = GetTimeOfDay() == TIME_NIGHT;
}

// Lost in the ash: which of the three Spinda is hers (0-2), the same for one save.
u32 JadePlan2_GetHerSpinda(void)
{
    return TrainerSalt() % 3;
}

void JadeP2_GetHerSpinda(void)
{
    gSpecialVar_Result = JadePlan2_GetHerSpinda();
}

// VAR_0x8004: the Spinda talked to (0-2).
void JadeP2_IsHerSpinda(void)
{
    gSpecialVar_Result = gSpecialVar_0x8004 == JadePlan2_GetHerSpinda();
}

// Field notes: VAR_0x8004 the list (0-2); VAR_RESULT how many of it are seen, STR_VAR_1 that count, STR_VAR_2 the goal.
void JadeP2_CountSeen(void)
{
    u32 list = gSpecialVar_0x8004 < ARRAY_COUNT(sNotes) ? gSpecialVar_0x8004 : 0;

    gSpecialVar_Result = JadePlan2_CountSeen(list);
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, sNotes[list].needed, STR_CONV_MODE_LEFT_ALIGN, 2);
}

u32 JadePlan2_GetCourierMap(void)
{
    return sCourierPlaces[JadePlan2_GetTask(JADE_REQ_COURIER)].map;
}

// ------------------------------------------------------------------ trainers at the next cap

s32 JadePlan2_GetLevelShift(u16 trainerId)
{
    s32 ace;
    s32 target = NextCap();

    switch (trainerId)
    {
    case TRAINER_JADE_OLD_RIVAL_1:     ace = 40; break;
    case TRAINER_JADE_OLD_RIVAL_2:     ace = 55; break;
    case TRAINER_JADE_FISHERMAN_ROLAND: ace = 50; break;
    case TRAINER_JADE_APPRENTICE_KOJI: ace = 20; break;
    case TRAINER_JADE_TRAINEE_SOLO:    ace = 30; break;
    case TRAINER_JADE_TRAINEE_TEAM:
        ace = 30;
        if (GymRule(JadePlan2_GetTask(JADE_REQ_GYM)) == 2)
            target = GymLevelLimit();
        break;
    default:
        return 0;
    }
    if (target < 5)
        target = 5;
    return target - ace;
}

// ------------------------------------------------------------------ the step hook: calls and scenes

static const struct { u16 quest; const u8 *script; } sCalls[] = {
    {QUEST_FIELD_NOTES_2, JadeP2_EventScript_FieldNotes2Call},
    {QUEST_FIELD_NOTES_3, JadeP2_EventScript_FieldNotes3Call},
    {QUEST_FAN_MAIL_2, JadeP2_EventScript_FanMail2Call},
    {QUEST_RYDEL_RUSH_2, JadeP2_EventScript_Rydel2Call},
    {QUEST_OLD_RIVAL_2, JadeP2_EventScript_OldRival2Call},
};

#define WURMPLE_KIDS_X 31
#define WURMPLE_KIDS_Y 61
#define RAFT_X         26
#define RAFT_Y         6
#define CAMPER_X       7
#define CAMPER_Y       6
#define PHOTO_X        12
#define PHOTO_Y        11

const u8 *JadePlan2_GetStepScript(void)
{
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    u32 map = CurrentMap();

    // The walk-by scenes that start quests without a bubble.
    if (map == MAP_ID(MAP_RUSTBORO_CITY) && JadeQuests_IsOffered(QUEST_HOMEWORK))
        return JadeP2_EventScript_PageBlows;
    if (map == MAP_ID(MAP_ROUTE104) && Near(x, y, WURMPLE_KIDS_X, WURMPLE_KIDS_Y, 3) && JadeQuests_IsOffered(QUEST_WHICH_WAY))
        return JadeP2_EventScript_WurmpleArgument;
    if (map == MAP_ID(MAP_PETALBURG_CITY) && x == 15 && y == 9 && JadeQuests_IsOffered(QUEST_OLD_RIVAL))
        return JadeP2_EventScript_OldRivalAppears;
    if (map == MAP_ID(MAP_ROUTE133) && Near(x, y, RAFT_X, RAFT_Y, 5) && JadeQuests_IsOffered(QUEST_RAFT))
        return JadeP2_EventScript_RaftHelp;
    if (map == MAP_ID(MAP_VERDANTURF_TOWN) && Near(x, y, CAMPER_X, CAMPER_Y, 3) && GetTimeOfDay() == TIME_NIGHT
     && JadeQuests_IsOffered(QUEST_NOISE_AFTER_DARK))
        return JadeP2_EventScript_NoiseComplaint;

    // Steps of quests under way.
    if (map == MAP_ID(MAP_MT_CHIMNEY) && x == PHOTO_X && y == PHOTO_Y && AtStage(QUEST_SUMMIT_PHOTO, 0))
    {
        gSpecialVar_0x8004 = SPECIES_NUMEL;
        JadeP2_HasFamily();
        if (gSpecialVar_Result)
            return JadeP2_EventScript_SummitPhoto;
    }
    if (AtStage(QUEST_REQ_WEATHER_WATCH, 0) && JadePlan2_CheckTask(JADE_REQ_WEATHER))
        return JadeP2_EventScript_WeatherSeen;
    if (AtStage(QUEST_REQ_SKY_COURIER, 0) && FlagGet(FLAG_DAILY_JADE_COURIER_OUT) && JadePlan2_CheckTask(JADE_REQ_COURIER))
        return JadeP2_EventScript_CourierDelivered;

    // PokéNav calls that open a quest's next chapter: outdoors, once the PokéNav is in the bag.
    if (FlagGet(FLAG_SYS_POKENAV_GET) && IsMapTypeOutdoors(gMapHeader.mapType) && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_UNDERWATER))
    {
        for (u32 i = 0; i < ARRAY_COUNT(sCalls); i++)
        {
            if (JadeQuests_IsOffered(sCalls[i].quest))
                return sCalls[i].script;
        }
    }
    return NULL;
}

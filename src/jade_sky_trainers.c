// Project Jade (G13-o): Sky Trainers met while soaring. See include/jade_sky_trainers.h and
// jade/docs/flows/60-soaring.md. The soaring screen (src/jade_soar.c) draws them and starts their battles; this
// file knows who they are, who is out today, their teams, the player's Sky Battle party and the rewards.

#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "event_data.h"
#include "item.h"
#include "jade_difficulty.h"
#include "jade_sky_trainers.h"
#include "load_save.h"
#include "move.h"
#include "pokemon.h"
#include "random.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "data.h"

struct JadeSkyMon
{
    u16 species[3];         // the line; SPECIES_NONE after its last stage (and an empty slot: species[0] NONE)
    u8 evoLevel[2];         // the level each stage is reached (the game's own, or ours for a stone or friendship)
    u16 heldItem;
};

struct JadeSkyTrainer
{
    u16 trainerId;
    bool8 female;
    u16 feather;
    u16 gem;
    const u8 *intro;
    const u8 *defeat;
    const u8 *refuse;
    // In send-out order, the ace last. A party of n takes the last n (JadeSky_GetPartySize).
    struct JadeSkyMon team[JADE_SKY_TEAM_SLOTS];
};

#define LINE1(a, item)                  {{SPECIES_##a, SPECIES_NONE, SPECIES_NONE}, {0, 0}, item}
#define LINE2(a, la, b, item)           {{SPECIES_##a, SPECIES_##b, SPECIES_NONE}, {la, 0}, item}
#define LINE3(a, la, b, lb, c, item)    {{SPECIES_##a, SPECIES_##b, SPECIES_##c}, {la, lb}, item}

#include "data/jade_sky_trainers.h"

// Levels follow the rustling clouds' (JadeSoar_GetCloudLevels): the ace at the top of the band, the rest 2 below.
static const u8 sAceLevels[JADE_SKY_TIER_COUNT] = {32, 36, 40, 45, 60};
static const u8 sPartySizes[JADE_SKY_TIER_COUNT] = {2, 3, 3, 4, 5};
static const u8 sFeathers[JADE_SKY_TIER_COUNT] = {2, 3, 3, 4, 5};
static const u8 sGems[JADE_SKY_TIER_COUNT] = {1, 1, 1, 2, 2};

// Today's beaten Sky Trainers, by slot of the day: daily flags, cleared when the day changes.
static const u16 sBeatenFlags[JADE_SKY_PER_DAY] = {FLAG_DAILY_JADE_SKY_0, FLAG_DAILY_JADE_SKY_1};

// The player's party slots that went into the Sky Battle (bit per slot), 0 when no Sky Battle party is out.
static EWRAM_DATA u8 sSkyPartySlots = 0;
static EWRAM_DATA bool8 sSkyPartyPrepared = FALSE;

// ------------------------------------------------------------------ who is out today
// A small generator of our own, so the day's pick never touches the game's RNG.
static u32 NextSeed(u32 *seed)
{
    *seed = *seed * 1103515245 + 24691;
    return *seed >> 16;
}

void JadeSky_GetDay(u32 day, u32 numPosts, struct JadeSkyDay *out)
{
    u8 order[JADE_SKY_TRAINER_COUNT];
    u8 posts[64];
    u32 i, j, tmp, n = min(numPosts, ARRAY_COUNT(posts));
    u32 seed = day * 2654435761u ^ (gSaveBlock2Ptr->playerTrainerId[0] | (gSaveBlock2Ptr->playerTrainerId[1] << 8)
                                   | (gSaveBlock2Ptr->playerTrainerId[2] << 16));

    for (i = 0; i < JADE_SKY_TRAINER_COUNT; i++)
        order[i] = i;
    for (i = JADE_SKY_TRAINER_COUNT - 1; i > 0; i--)
    {
        j = NextSeed(&seed) % (i + 1);
        SWAP(order[i], order[j], tmp);
    }
    for (i = 0; i < n; i++)
        posts[i] = i;
    for (i = n - 1; i > 0 && n > 0; i--)
    {
        j = NextSeed(&seed) % (i + 1);
        SWAP(posts[i], posts[j], tmp);
    }
    for (i = 0; i < JADE_SKY_PER_DAY; i++)
    {
        out->trainer[i] = order[i];
        out->post[i] = n > 0 ? posts[i % n] : 0;
    }
}

void JadeSky_GetToday(u32 numPosts, struct JadeSkyDay *out)
{
    RtcCalcLocalTime();
    JadeSky_GetDay(gLocalTime.days < 0 ? 0 : gLocalTime.days, numPosts, out);
}

u32 JadeSky_GetTier(void)
{
    u32 badges = 0;

    for (u32 flag = FLAG_BADGE01_GET; flag <= FLAG_BADGE08_GET; flag++)
        badges += FlagGet(flag);
    if (FlagGet(FLAG_SYS_GAME_CLEAR))
        return 4;
    if (badges >= 8)
        return 3;
    if (badges == 7)
        return 2;
    if (badges == 6)
        return 1;
    return 0;
}

u32 JadeSky_GetPartySize(u32 tier)
{
    return sPartySizes[min(tier, JADE_SKY_TIER_COUNT - 1)];
}

u32 JadeSky_GetAceLevel(u32 tier)
{
    return sAceLevels[min(tier, JADE_SKY_TIER_COUNT - 1)];
}

// ------------------------------------------------------------------ the trainers
u16 JadeSky_GetTrainerId(u32 index)
{
    return index < JADE_SKY_TRAINER_COUNT ? sJadeSkyTrainers[index].trainerId : TRAINER_NONE;
}

static const struct JadeSkyTrainer *GetTrainerById(u16 trainerId)
{
    for (u32 i = 0; i < JADE_SKY_TRAINER_COUNT; i++)
    {
        if (sJadeSkyTrainers[i].trainerId == trainerId)
            return &sJadeSkyTrainers[i];
    }
    return NULL;
}

bool32 JadeSky_IsSkyTrainer(u16 trainerId)
{
    return GetTrainerById(trainerId) != NULL;
}

bool32 JadeSky_IsFemale(u32 index)
{
    return sJadeSkyTrainers[index].female;
}

const u8 *JadeSky_GetIntroText(u32 index)
{
    return sJadeSkyTrainers[index].intro;
}

const u8 *JadeSky_GetDefeatText(u32 index)
{
    return sJadeSkyTrainers[index].defeat;
}

const u8 *JadeSky_GetRefuseText(u32 index)
{
    return sJadeSkyTrainers[index].refuse;
}

static u16 StageAtLevel(const struct JadeSkyMon *mon, u32 level)
{
    u32 stage = 0;

    while (stage < 2 && mon->species[stage + 1] != SPECIES_NONE && level >= mon->evoLevel[stage])
        stage++;
    return mon->species[stage];
}

u16 JadeSky_GetTeamSpecies(u32 index, u32 slot, u32 level)
{
    if (index >= JADE_SKY_TRAINER_COUNT || slot >= JADE_SKY_TEAM_SLOTS)
        return SPECIES_NONE;
    return StageAtLevel(&sJadeSkyTrainers[index].team[slot], level);
}

bool32 JadeSky_IsBeaten(u32 slot)
{
    return slot < JADE_SKY_PER_DAY && FlagGet(sBeatenFlags[slot]);
}

void JadeSky_SetBeaten(u32 slot)
{
    if (slot < JADE_SKY_PER_DAY)
        FlagSet(sBeatenFlags[slot]);
}

// ------------------------------------------------------------------ their teams
static bool32 IsFlyingSpecies(u32 species)
{
    return GetSpeciesType(species, 0) == TYPE_FLYING || GetSpeciesType(species, 1) == TYPE_FLYING;
}

// The last four level-up moves it knows by now that work in the sky, oldest first.
static void GiveSkyMoves(struct Pokemon *mon, u32 species, u32 level)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    u16 moves[MAX_MON_MOVES] = {MOVE_NONE};
    u32 count = 0, i, j;

    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        u16 move = learnset[i].move;
        bool32 known = FALSE;

        if (learnset[i].level > level || IsMoveSkyBattleBanned(move))
            continue;
        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            if (moves[j] == move)
                known = TRUE;
        }
        if (known)
            continue;
        if (count < MAX_MON_MOVES)
        {
            moves[count++] = move;
        }
        else
        {
            for (j = 0; j < MAX_MON_MOVES - 1; j++)
                moves[j] = moves[j + 1];
            moves[MAX_MON_MOVES - 1] = move;
        }
    }
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u8 pp = moves[i] != MOVE_NONE ? GetMovePP(moves[i]) : 0;

        SetMonData(mon, MON_DATA_MOVE1 + i, &moves[i]);
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
    }
}

// One that flies by Levitate (Haunter, Bronzong...) gets Levitate, so every Sky Trainer's Pokémon could be in the air.
static void GiveLevitateIfNeeded(struct Pokemon *mon, u32 species)
{
    if (IsFlyingSpecies(species))
        return;
    for (u32 num = 0; num < NUM_ABILITY_SLOTS; num++)
    {
        if (GetAbilityBySpecies(species, num) == ABILITY_LEVITATE)
        {
            SetMonData(mon, MON_DATA_ABILITY_NUM, &num);
            return;
        }
    }
}

void JadeSky_BuildParty(struct Pokemon *party, u16 trainerId, u32 tier)
{
    const struct JadeSkyTrainer *trainer = GetTrainerById(trainerId);
    u32 boost = JadeTier_GetTrainerBoost(trainerId);
    u32 size = JadeSky_GetPartySize(tier), ace = JadeSky_GetAceLevel(tier);
    u32 i, n = 0;

    ZeroPartyMons(party);
    if (trainer == NULL)
        return;
    for (i = JADE_SKY_TEAM_SLOTS - size; i < JADE_SKY_TEAM_SLOTS; i++)
    {
        const struct JadeSkyMon *slot = &trainer->team[i];
        u32 level, species, data;
        struct Pokemon *mon = &party[n];

        if (slot->species[0] == SPECIES_NONE)
            continue;
        level = (i == JADE_SKY_TEAM_SLOTS - 1) ? ace : ace - 2;
        species = StageAtLevel(slot, level);
        level = JadeTier_AdjustLevel(level, boost);
        CreateMon(mon, species, level, Random32(), OTID_STRUCT_RANDOM_NO_SHINY);
        GiveLevitateIfNeeded(mon, species);
        GiveSkyMoves(mon, species, level);
        data = slot->heldItem;
        SetMonData(mon, MON_DATA_HELD_ITEM, &data);
        data = BALL_ULTRA;
        SetMonData(mon, MON_DATA_POKEBALL, &data);
        data = BLOCK_AI_DYNAMAX; // as every trainer's (GenerateMonFromTrainerMon): no Dynamax, no Tera
        SetMonData(mon, MON_DATA_DYNAMAX_LEVEL, &data);
        data = TYPE_MYSTERY;
        SetMonData(mon, MON_DATA_TERA_TYPE, &data);
        JadeTier_AdjustMon(mon, boost);
        CalculateMonStats(mon);
        n++;
    }
    gPartiesCount[B_TRAINER_OPPONENT_A] = n;
}

// ------------------------------------------------------------------ the player's Sky Battle party
// Flying types and Levitate (B_SKY_BATTLE_STRICT_ELIGIBILITY off: every one of them), able to battle.
bool32 JadeSky_CanMonBattle(struct Pokemon *mon)
{
    return CanMonParticipateInSkyBattle(mon) && GetMonData(mon, MON_DATA_HP) > 0;
}

bool32 JadeSky_PlayerCanBattle(void)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (JadeSky_CanMonBattle(&gParties[B_TRAINER_PLAYER][i]))
            return TRUE;
    }
    return FALSE;
}

// The whole party is kept in the save block's party copy (as the expansion's PreparePartyForSkyBattle does); only
// the ones that can fly stay out. JadeSky_RestorePlayerParty puts the rest back.
void JadeSky_PreparePlayerParty(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    SavePlayerParty();
    sSkyPartySlots = 0;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (CanMonParticipateInSkyBattle(&party[i]))
            sSkyPartySlots |= 1u << i;
        else
            ZeroMonData(&party[i]);
    }
    CompactPartySlots();
    CalculatePlayerPartyCount();
    sSkyPartyPrepared = TRUE;
}

// After the battle: each one that went in goes back to its own slot as it came out (by its personality, so a Nuzlocke
// release or a compacted party can't put one in another's place); one that isn't there any more (released) leaves
// its slot empty.
void JadeSky_RestorePlayerParty(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct Pokemon saved;
    bool8 used[PARTY_SIZE] = {FALSE};

    if (!sSkyPartyPrepared)
        return;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        u32 personality;
        bool32 found = FALSE;

        if (!(sSkyPartySlots & (1u << i)))
            continue;
        saved = *GetSavedPlayerPartyMon(i);
        personality = GetMonData(&saved, MON_DATA_PERSONALITY);
        for (u32 j = 0; j < PARTY_SIZE; j++)
        {
            if (used[j] || GetMonData(&party[j], MON_DATA_SPECIES) == SPECIES_NONE
             || GetMonData(&party[j], MON_DATA_PERSONALITY) != personality)
                continue;
            SavePlayerPartyMon(i, &party[j]);
            used[j] = TRUE;
            found = TRUE;
            break;
        }
        if (!found)
        {
            ZeroMonData(&saved);
            SavePlayerPartyMon(i, &saved);
        }
    }
    LoadPlayerParty();
    CompactPartySlots();
    CalculatePlayerPartyCount();
    sSkyPartySlots = 0;
    sSkyPartyPrepared = FALSE;
}

// play --sky: the Pokémon that could fly go to the PC, to see a Sky Trainer turn the player down.
void JadeSky_DebugGroundParty(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_NONE || !CanMonParticipateInSkyBattle(&party[i]))
            continue;
        if (CopyMonToPC(&party[i]) != MON_CANT_GIVE)
            ZeroMonData(&party[i]);
    }
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

bool32 JadeSky_IsPartyPrepared(void)
{
    return sSkyPartyPrepared;
}

// ------------------------------------------------------------------ rewards
void JadeSky_GetRewards(u32 index, u32 tier, u16 *feather, u32 *featherCount, u16 *gem, u32 *gemCount)
{
    tier = min(tier, JADE_SKY_TIER_COUNT - 1);
    *feather = sJadeSkyTrainers[index].feather;
    *featherCount = sFeathers[tier];
    *gem = sJadeSkyTrainers[index].gem;
    *gemCount = sGems[tier];
}

static const u8 sText_GaveYou[] = _("{STR_VAR_1} gave you ");
static const u8 sText_AndA[] = _("\nand a ");
static const u8 sText_And[] = _("\nand ");
static const u8 sText_Bang[] = _("!");
static const u8 sText_BagFull[] = _(" The BAG is full...");

// Puts the trainer's Feathers and Gem in the bag; FALSE if the bag had no room for some.
bool32 JadeSky_GiveRewardItems(u32 index, u32 tier)
{
    u16 feather, gem;
    u32 featherCount, gemCount;
    bool32 ok = TRUE;

    JadeSky_GetRewards(index, tier, &feather, &featherCount, &gem, &gemCount);
    if (!AddBagItem(feather, featherCount))
        ok = FALSE;
    if (!AddBagItem(gem, gemCount))
        ok = FALSE;
    return ok;
}

// "KAI gave you 3 SWIFT FEATHERS\nand a FLYING GEM!"
void JadeSky_GiveRewards(u32 index, u32 tier, u8 *dest)
{
    u16 feather, gem;
    u32 featherCount, gemCount;
    bool32 full = !JadeSky_GiveRewardItems(index, tier);
    u8 *end;

    JadeSky_GetRewards(index, tier, &feather, &featherCount, &gem, &gemCount);

    StringCopy(gStringVar1, GetTrainerNameFromId(sJadeSkyTrainers[index].trainerId));
    end = StringExpandPlaceholders(dest, sText_GaveYou);
    end = ConvertIntToDecimalStringN(end, featherCount, STR_CONV_MODE_LEFT_ALIGN, 2);
    *end++ = CHAR_SPACE;
    end = CopyItemNameHandlePlural(feather, end, featherCount);
    if (gemCount > 1)
    {
        end = StringCopy(end, sText_And);
        end = ConvertIntToDecimalStringN(end, gemCount, STR_CONV_MODE_LEFT_ALIGN, 2);
        *end++ = CHAR_SPACE;
    }
    else
    {
        end = StringCopy(end, sText_AndA);
    }
    end = CopyItemNameHandlePlural(gem, end, gemCount);
    end = StringCopy(end, sText_Bang);
    if (full)
        StringCopy(end, sText_BagFull);
}

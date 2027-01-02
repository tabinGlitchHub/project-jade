// Project Jade (G3-p): the Secret Power bushes and the Kecleon's bet.
//
// Thirteen bushes like Fortree's stand on Routes 110, 114, 115, 117, 118, 119, 120, 121 and 123 (data/scripts/
// jade_bushes.inc). Secret Power opens one for good; six lead into a grove, seven into an empty room where a Kecleon
// ambushes the player. The
// Kecleon's level is the next gym's level cap, it always knows Fling and holds the item it throws, and its other moves
// back up what the thrown item does. Beaten or caught, it leaves the item where it stood.
#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "jade_bush.h"
#include "jade_difficulty.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script_pokemon_util.h"
#include "constants/items.h"
#include "constants/jade_bush_metatiles.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/species.h"

struct JadeBush
{
    u16 map;        // MAP_GROUP << 8 | MAP_NUM, as MAP_ROUTE117 is
    u8 x, y;        // the bush's middle, solid row (the Secret Power spot)
    u16 flag;       // set once it is open
    u16 openMetatile;
};

static const struct JadeBush sJadeBushes[] =
{
    {MAP_ROUTE117, 61,  7, FLAG_JADE_BUSH_G2, METATILE_Mauville_JadeBush_Open},
    {MAP_ROUTE117, 19,  2, FLAG_JADE_BUSH_K1, METATILE_Mauville_JadeBush_Open},
    {MAP_ROUTE114, 24, 48, FLAG_JADE_BUSH_K2, METATILE_Fallarbor_JadeBush_Open},
    {MAP_ROUTE119,  6, 53, FLAG_JADE_BUSH_G3, METATILE_Fortree_JadeBush_Open},
    {MAP_ROUTE119, 27, 92, FLAG_JADE_BUSH_K3, METATILE_Fortree_JadeBush_Open},
    {MAP_ROUTE120, 12, 57, FLAG_JADE_BUSH_K4, METATILE_Fortree_JadeBush_Open},
    {MAP_ROUTE123,  7,  8, FLAG_JADE_BUSH_G4, METATILE_Lilycove_JadeBush_Open},
    {MAP_ROUTE123, 64, 11, FLAG_JADE_BUSH_K5, METATILE_Lilycove_JadeBush_Open},
    {MAP_ROUTE110, 24, 40, FLAG_JADE_BUSH_K6, METATILE_Mauville_JadeBush_Open},
    {MAP_ROUTE115, 18, 44, FLAG_JADE_BUSH_G5, METATILE_Fallarbor_JadeBush_Open},
    {MAP_ROUTE118, 82,  6, FLAG_JADE_BUSH_G6, METATILE_Mauville_JadeBush_Open},
    {MAP_ROUTE121,  4,  7, FLAG_JADE_BUSH_K7, METATILE_Lilycove_JadeBush_Open},
    {MAP_ROUTE121, 48, 13, FLAG_JADE_BUSH_G7, METATILE_Lilycove_JadeBush_Open},
};

// K1-K7, by VAR_0x8004. The thrown item, and moves that back up what it does to the target.
static const struct JadeKecleon sJadeKecleons[JADE_KECLEON_COUNT] =
{
    // Route 117: Poison Barb poisons; Protect and Substitute wait out the poison.
    {ITEM_POISON_BARB, {MOVE_FLING, MOVE_PROTECT, MOVE_SUBSTITUTE, MOVE_FEINT_ATTACK}},
    // Route 114: Light Ball paralyses; behind a Substitute, Body Slam and Shadow Claw hit the slowed target.
    {ITEM_LIGHT_BALL, {MOVE_FLING, MOVE_SUBSTITUTE, MOVE_BODY_SLAM, MOVE_SHADOW_CLAW}},
    // Route 119: King's Rock makes the target flinch; Fake Out first, so two turns go by without a move.
    {ITEM_KINGS_ROCK, {MOVE_FAKE_OUT, MOVE_FLING, MOVE_FURY_SWIPES, MOVE_SHADOW_CLAW}},
    // Route 120: Flame Orb burns (halves physical attacks); Protect and Recover outlast it, Knock Off takes the item.
    {ITEM_FLAME_ORB, {MOVE_FLING, MOVE_PROTECT, MOVE_RECOVER, MOVE_KNOCK_OFF}},
    // Route 123: Toxic Orb badly poisons; Protect, Substitute and Recover let the poison grow.
    {ITEM_TOXIC_ORB, {MOVE_FLING, MOVE_PROTECT, MOVE_SUBSTITUTE, MOVE_RECOVER}},
    // Route 110: a thrown Mental Herb only cures the target of Taunt, Encore and the like, so this one leans on the herb
    // in its hand (it shakes off the player's first Taunt or Encore) and on Disable; Fling comes last.
    {ITEM_MENTAL_HERB, {MOVE_DISABLE, MOVE_FLING, MOVE_SUBSTITUTE, MOVE_SHADOW_CLAW}},
    // Route 121: Razor Fang makes the target flinch; Fake Out first, then Sucker Punch and Slash while it can't answer.
    {ITEM_RAZOR_FANG, {MOVE_FAKE_OUT, MOVE_FLING, MOVE_SUCKER_PUNCH, MOVE_SLASH}},
};

static bool32 IsThisMap(const struct JadeBush *bush)
{
    return bush->map == (gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum);
}

// MAP_SCRIPT_ON_LOAD of the five routes: the bushes opened before stay open.
void JadeBush_OpenOnLoad(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sJadeBushes); i++)
    {
        if (IsThisMap(&sJadeBushes[i]) && FlagGet(sJadeBushes[i].flag))
            MapGridSetMetatileIdAt(sJadeBushes[i].x + MAP_OFFSET, sJadeBushes[i].y + MAP_OFFSET, sJadeBushes[i].openMetatile);
    }
}

// From ToggleSecretBaseEntranceMetatile, halfway through the Secret Power animation: x, y (with MAP_OFFSET) is the
// tile in front of the player. Opens it, passable, if it is one of the bushes.
bool32 JadeBush_OpenInFront(s32 x, s32 y)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sJadeBushes); i++)
    {
        if (IsThisMap(&sJadeBushes[i]) && sJadeBushes[i].x + MAP_OFFSET == x && sJadeBushes[i].y + MAP_OFFSET == y)
        {
            MapGridSetMetatileIdAt(x, y, sJadeBushes[i].openMetatile);
            CurrentMapDrawMetatileAt(x, y);
            return TRUE;
        }
    }
    return FALSE;
}

const struct JadeKecleon *JadeKecleon_Get(u32 index)
{
    return &sJadeKecleons[index < JADE_KECLEON_COUNT ? index : 0];
}

// VAR_0x8004: which Kecleon (0-4). Makes the wild Kecleon: the next gym's level cap, its item and moves.
void JadeKecleon_SetupBattle(void)
{
    const struct JadeKecleon *kecleon = JadeKecleon_Get(gSpecialVar_0x8004);
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 i;

    CreateScriptedWildMon(SPECIES_KECLEON, JadeTier_GetNextBadgeCap(), kecleon->item);
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(mon, kecleon->moves[i], i);
}

static bool32 IsThatKecleon(u32 species, u32 item, u32 metLocation)
{
    return species == SPECIES_KECLEON && item != ITEM_NONE && metLocation == gMapHeader.regionMapSectionId;
}

// VAR_0x8004: which Kecleon. Caught before it threw its item, it still holds it: the item is left on the floor instead
// (the room's ball), so the Kecleon gives it up. Looks in the party first, then the boxes, for the newest match.
void JadeKecleon_TakeCaughtItem(void)
{
    u32 item = JadeKecleon_Get(gSpecialVar_0x8004)->item;
    u32 none = ITEM_NONE;
    s32 i, box, pos;

    for (i = CalculatePlayerPartyCount() - 1; i >= 0; i--)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (IsThatKecleon(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_HELD_ITEM), GetMonData(mon, MON_DATA_MET_LOCATION))
         && GetMonData(mon, MON_DATA_HELD_ITEM) == item)
        {
            SetMonData(mon, MON_DATA_HELD_ITEM, &none);
            return;
        }
    }
    for (box = TOTAL_BOXES_COUNT - 1; box >= 0; box--)
    {
        for (pos = IN_BOX_COUNT - 1; pos >= 0; pos--)
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(box, pos);
            if (IsThatKecleon(GetBoxMonData(boxMon, MON_DATA_SPECIES), GetBoxMonData(boxMon, MON_DATA_HELD_ITEM), GetBoxMonData(boxMon, MON_DATA_MET_LOCATION))
             && GetBoxMonData(boxMon, MON_DATA_HELD_ITEM) == item)
            {
                SetBoxMonData(boxMon, MON_DATA_HELD_ITEM, &none);
                return;
            }
        }
    }
}

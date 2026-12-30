// Project Jade, goal 24: the Options menu's GAME, BATTLE, CONTROLS, DISPLAY and SOUND pages outside the menu. See include/jade_game_options.h.
// FOLLOWER is read by UpdateFollowingPokemon and EVOLVE NOTICE by JadeEvolve_QueueNotice.

#include "global.h"
#include "battle.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "field_specials.h"
#include "item.h"
#include "jade_game_options.h"
#include "jade_nuzlocke.h"
#include "link.h"
#include "m4a.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "safari_zone.h"
#include "save.h"
#include "script.h"
#include "sound.h"
#include "constants/battle_pyramid.h"
#include "constants/game_stat.h"
#include "constants/songs.h"

extern const u8 JadeAutosave_EventScript_Save[];
extern const u8 JadeTypeAnalysis_EventScript_BirchCall[];
extern u32 GetNumberSprayStrength(void);

static EWRAM_DATA bool8 sAutosavePending = FALSE;
static EWRAM_DATA u8 sBirchCallSteps = 0;
static EWRAM_DATA u8 sAutoTextWait = 0;
static EWRAM_DATA u8 sLowHpAlarmFrames = 0;

#define LOW_HP_ONCE_FRAMES 150

#define BIRCH_CALL_STEPS 3

bool32 JadeBattle_HasTypeAnalysis(void)
{
    return FlagGet(FLAG_JADE_TYPE_ANALYSIS);
}

// Saves from before G24-h that already have the BADGE get the call too.
const u8 *JadeTypeAnalysis_GetStepScript(void)
{
    if (FlagGet(FLAG_JADE_TYPE_ANALYSIS) || !FlagGet(FLAG_BADGE01_GET))
        return NULL;
    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        if (++sBirchCallSteps < BIRCH_CALL_STEPS)
            return NULL;
        sBirchCallSteps = 0;
        return JadeTypeAnalysis_EventScript_BirchCall;
    default:
        sBirchCallSteps = 0;
        return NULL;
    }
}

// The call's script (callnative): TYPE ICONS was locked at OFF until now, so nobody chose it; it starts at ALWAYS,
// or the HP boxes would stay without types (user, 2026-12-30: "Change the type info to ALWAYS").
void JadeTypeAnalysis_DefaultTypeIcons(struct ScriptContext *ctx)
{
    if (gSaveBlock2Ptr->optionsTypeIcons == JADE_TYPE_ICONS_OFF)
        gSaveBlock2Ptr->optionsTypeIcons = JADE_TYPE_ICONS_ALWAYS;
}

bool32 JadeBattle_ShowsEffectiveness(enum Species species)
{
    if (!JadeBattle_HasTypeAnalysis())
        return FALSE;
    switch (gSaveBlock2Ptr->optionsEffectiveness)
    {
    case JADE_EFFECTIVENESS_OFF:
        return FALSE;
    case JADE_EFFECTIVENESS_ALWAYS:
        return TRUE;
    default:
        return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN);
    }
}

bool32 JadeBattle_ShowsTypes(enum Species species)
{
    if (!JadeBattle_HasTypeAnalysis())
        return FALSE;
    switch (gSaveBlock2Ptr->optionsTypeIcons)
    {
    case JADE_TYPE_ICONS_CAUGHT:
        return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
    case JADE_TYPE_ICONS_SEEN:
        return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN);
    case JADE_TYPE_ICONS_ALWAYS:
        return TRUE;
    default:
        return FALSE;
    }
}

u32 JadeBattle_GetMessageWait(u32 frames)
{
    // The few shorter pauses are timed with what's on the screen, not for reading.
    if (!gSaveBlock2Ptr->optionsFastBattleText || frames < B_WAIT_TIME_SHORTEST || HasAnyBattleFlags(BATTLE_TYPE_LINK))
        return frames;
    return frames / 2;
}

bool32 JadeBattle_ShowsFoePercent(void)
{
    return gSaveBlock2Ptr->optionsFoeHpPercent;
}

static void SoftenTint(struct BlendSettings *blend)
{
    u32 color = blend->blendColor;

    if (blend->isTint) // three 8.8 factors; halfway to 1.0
        blend->blendColor = ((color >> 1) & 0x7F7F7F) + 0x808080;
}

void JadeDayTint_Apply(struct TimeBlendSettings *blend)
{
    switch (gSaveBlock2Ptr->optionsDayTint)
    {
    case JADE_DAY_TINT_SOFT:
        SoftenTint(&blend->startBlend);
        SoftenTint(&blend->endBlend);
        break;
    case JADE_DAY_TINT_OFF:
        blend->startBlend = blend->endBlend = gTimeOfDayBlend[TIME_DAY];
        blend->weight = blend->altWeight = 256;
        break;
    }
}

enum TimeOfDay JadeDayTint_GetDrawnTime(void)
{
    return gSaveBlock2Ptr->optionsDayTint == JADE_DAY_TINT_OFF ? TIME_DAY : gTimeOfDay;
}

u32 JadeSound_ScaleVolume(const struct MusicPlayerInfo *player, u32 volume)
{
    u32 down = (player == &gMPlayInfo_BGM) ? gSaveBlock2Ptr->optionsMusicDown : gSaveBlock2Ptr->optionsEffectsDown;

    if (down == 0)
        return volume;
    if (down >= JADE_VOLUME_MAX)
        return 0;
    return volume * (JADE_VOLUME_MAX - down) / JADE_VOLUME_MAX;
}

// As m4aMPlayVolumeControl, but a fade's own volume is left alone.
static void RefreshVolume(struct MusicPlayerInfo *player)
{
    u32 i;

    if (player->ident != ID_NUMBER)
        return;
    player->ident++;
    for (i = 0; i < player->trackCount; i++)
    {
        if (player->tracks[i].flags & MPT_FLG_EXIST)
            player->tracks[i].flags |= MPT_FLG_VOLCHG;
    }
    player->ident = ID_NUMBER;
}

void JadeSound_SetMusicVolume(u32 volume)
{
    gSaveBlock2Ptr->optionsMusicDown = JADE_VOLUME_MAX - volume;
    RefreshVolume(&gMPlayInfo_BGM);
}

void JadeSound_SetEffectsVolume(u32 volume)
{
    gSaveBlock2Ptr->optionsEffectsDown = JADE_VOLUME_MAX - volume;
    RefreshVolume(&gMPlayInfo_SE1);
    RefreshVolume(&gMPlayInfo_SE2);
    RefreshVolume(&gMPlayInfo_SE3);
}

void JadeSound_StartLowHpAlarm(void)
{
    sLowHpAlarmFrames = 0;
    if (gSaveBlock2Ptr->optionsLowHpAlarm == JADE_LOW_HP_ALARM_OFF)
        return;
    if (gSaveBlock2Ptr->optionsLowHpAlarm == JADE_LOW_HP_ALARM_ONCE)
        sLowHpAlarmFrames = LOW_HP_ONCE_FRAMES;
    PlaySE(SE_LOW_HEALTH);
}

// From the main loop, because the alarm goes on under the Bag and the party menu.
void JadeSound_Update(void)
{
    if (sLowHpAlarmFrames != 0 && --sLowHpAlarmFrames == 0)
        m4aSongNumStop(SE_LOW_HEALTH);
}

bool32 JadeAutoText_IsOn(void)
{
    return gSaveBlock2Ptr->optionsAutoText;
}

void JadeAutoText_ResetWait(void)
{
    sAutoTextWait = 0;
}

bool32 JadeAutoText_IsWaitOver(void)
{
    if (!JadeAutoText_IsOn() || ++sAutoTextWait < JADE_AUTO_TEXT_FRAMES)
        return FALSE;
    sAutoTextWait = 0;
    return TRUE;
}

bool32 JadeBattle_BMovesToRun(void)
{
    return gSaveBlock2Ptr->optionsBMovesToRun;
}

bool32 JadeBattle_RThrowsBall(void)
{
    return !gSaveBlock2Ptr->optionsLastBallOff;
}

enum Item JadeBike_GetOwned(void)
{
    if (CheckBagHasItem(ITEM_MACH_BIKE, 1))
        return ITEM_MACH_BIKE;
    if (CheckBagHasItem(ITEM_ACRO_BIKE, 1))
        return ITEM_ACRO_BIKE;
    return ITEM_NONE;
}

// While riding, the player's sprite and the tile (rails, slopes) belong to the bike in use.
bool32 JadeBike_CanChange(void)
{
    return JadeBike_GetOwned() != ITEM_NONE && !TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_BIKE);
}

void JadeBike_Change(enum Item bike)
{
    enum Item owned = JadeBike_GetOwned();

    if (!JadeBike_CanChange() || owned == bike)
        return;
    RemoveBagItem(owned, 1);
    AddBagItem(bike, 1); // into the slot that was just emptied
    if (gSaveBlock1Ptr->registeredItem == owned)
        SwapRegisteredBike();
}

bool32 JadeGame_SkipsCatchNickname(void)
{
    return gSaveBlock2Ptr->optionsNicknamesSkip && !JadeNuzlocke_ForcesNickname();
}

void JadeGame_CheckAutoRepel(void)
{
    gSpecialVar_Result = gSaveBlock2Ptr->optionsRepelAuto && GetNumberSprayStrength() != 0;
}

void JadeAutosave_Request(void)
{
    if (gSaveBlock2Ptr->optionsAutosave)
        sAutosavePending = TRUE;
}

void JadeAutosave_Cancel(void)
{
    sAutosavePending = FALSE;
}

bool32 JadeAutosave_IsPending(void)
{
    return sAutosavePending;
}

// The places where the START menu has no SAVE (BuildStartMenuActions). A new game's first save is made by hand: it
// may replace another game's file, which only the player can decide.
static bool32 CanAutosaveHere(void)
{
    return !gDifferentSaveFile
        && !IsOverworldLinkActive()
        && !InUnionRoom()
        && !GetSafariZoneFlag()
        && !InBattlePike()
        && CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE
        && !InMultiPartnerRoom();
}

bool32 JadeAutosave_TryStart(void)
{
    if (!sAutosavePending || gPlayerAvatar.tileTransitionState != T_NOT_MOVING)
        return FALSE;
    sAutosavePending = FALSE;
    if (!gSaveBlock2Ptr->optionsAutosave || !CanAutosaveHere())
        return FALSE;
    ScriptContext_SetupScript(JadeAutosave_EventScript_Save);
    return TRUE;
}

// As START > SAVE does it. After an error TrySavingData has already opened the save-failed screen, except without
// flash memory.
void JadeAutosave_Save(void)
{
    SaveMapView();
    IncrementGameStat(GAME_STAT_SAVED_GAME);
    gSpecialVar_Result = TrySavingData(SAVE_NORMAL) == SAVE_STATUS_OK;
}

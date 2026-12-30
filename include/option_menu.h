#ifndef GUARD_OPTION_MENU_H
#define GUARD_OPTION_MENU_H

void CB2_InitOptionMenu(void);

// Project Jade, goal 24 (flow 95 §8): the Options menu in pages. A setting is one entry of its page's table in
// src/option_menu.c; get and set work on the save directly.
enum JadeOptionsPage
{
    JADE_OPTIONS_PAGE_GAME,
    JADE_OPTIONS_PAGE_BATTLE,
    JADE_OPTIONS_PAGE_CONTROLS,
    JADE_OPTIONS_PAGE_DISPLAY,
    JADE_OPTIONS_PAGE_SOUND,
    JADE_OPTIONS_PAGE_RUN,
    JADE_OPTIONS_PAGE_COUNT,
};

#define JADE_OPTION_NO_MESSAGE 0xFF

struct JadeOption
{
    const u8 *label;
    const u8 *const *choices;     // NULL: "TYPE 1", "TYPE 2"...
    const u8 *const (*help)[2];   // two lines per choice
    u32 (*get)(void);
    void (*set)(u32 value);       // NULL: fixed for the run
    bool32 (*isLocked)(void);     // NULL: never, unless set is NULL
    const u8 *const *lockedHelp;  // two lines while locked; NULL: the choice's help
    u8 count;
    bool8 oneHelp;                // help[0] is for every choice
    bool8 isVolume;               // drawn as bars; stops at both ends instead of wrapping
    u8 message;                   // A shows this JadeRunSettingsRow's text, or JADE_OPTION_NO_MESSAGE
};

// BATTLE's ANIMATIONS and DISPLAY's TEXT SPEED, also asked in the new-game steps (G24-m)
#define BATTLE_SCENE_CHOICE_OFF (OPTIONS_ANIM_SPEED_X8 + 1) // ANIMATIONS: OFF after the four speeds
extern const u8 *const gJadeChoices_Animations[BATTLE_SCENE_CHOICE_OFF + 1];
extern const u8 *const gJadeHelp_Animations[BATTLE_SCENE_CHOICE_OFF + 1][2];
extern const u8 *const gJadeChoices_TextSpeed[OPTIONS_TEXT_SPEED_INSTANT + 1];
extern const u8 *const gJadeHelp_TextSpeed[OPTIONS_TEXT_SPEED_INSTANT + 1][2];

// Pixel limits of the layout (test/jade_options.c checks every string).
#define JADE_OPTION_LABEL_WIDTH 110
#define JADE_OPTION_VALUE_WIDTH 74
#define JADE_OPTION_HELP_WIDTH  222

const u8 *JadeOptions_GetPageName(enum JadeOptionsPage page);
u32 JadeOptions_GetCount(enum JadeOptionsPage page);
const struct JadeOption *JadeOptions_Get(enum JadeOptionsPage page, u32 index);
bool32 JadeOptions_IsLocked(const struct JadeOption *option);
void JadeOptions_GetValueText(const struct JadeOption *option, u32 value, u8 *dst);
// Left (-1) or right (+1) on a setting, with wrap; FALSE if it's locked.
bool32 JadeOptions_Change(const struct JadeOption *option, s32 step);

#endif // GUARD_OPTION_MENU_H

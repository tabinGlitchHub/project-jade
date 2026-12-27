#ifndef GUARD_JADE_BATTLE_WEATHER_H
#define GUARD_JADE_BATTLE_WEATHER_H

// Project Jade: weather that stays on screen for the whole battle (flow 95 §11).

void JadeBattleWeather_Reset(void);
void JadeBattleWeather_Update(void);
// A full sprite table takes a raindrop's or snowflake's slot instead of failing (sprite.c).
u32 JadeBattleWeather_TakeSpriteSlot(void);
// The weather is always on screen, so the "rain continues" animation of every turn is left out.
bool32 JadeBattleWeather_ReplacesWeatherAnims(void);

#endif // GUARD_JADE_BATTLE_WEATHER_H

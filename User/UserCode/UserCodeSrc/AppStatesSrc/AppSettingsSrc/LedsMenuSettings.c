#include "LedsEffects.h"
#include "LedsMenuSettings.h"

//! \brief Установка базового светового эффекта
//!        светодиодов при нахождении в меню
void LedsMenuSettings_LedsEffectInMenuInit(void)
{
    if (LEDS_EFFECTS_NONE != LedsEffects_GetType())
    {
        return;
    }

    // Настройка параметров светового эффекта
    LedsEffectsParams ledsEffectsParams = { 0 };

    ledsEffectsParams.type       = LEDS_EFFECTS_RAINBOW;
    ledsEffectsParams.priority   = LEDS_EFFECTS_PRIORITY_LOW;
    ledsEffectsParams.colorMode  = LEDS_EFFECTS_COLOR_SOLID;
    ledsEffectsParams.durationMs = 0u;
    ledsEffectsParams.periodMs   = LEDS_EFFECTS_DEFAULT_RAINBOW_PERIOD_MS;
    ledsEffectsParams.count      = 0u;

    // Запуск световых эффектов
    LedsEffects_Start(&ledsEffectsParams);
}

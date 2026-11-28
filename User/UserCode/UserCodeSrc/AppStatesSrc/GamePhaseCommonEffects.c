#include "BuzzersDriver.h"
#include "GamePhaseCommonEffects.h"
#include "LedsEffects.h"
#include "SyncPeriphery.h"

//! \brief Параметры эффекта проигрыша
#define GAME_OVER_EFFECT_PERIOD_MS      800u    //!< Период мигания при проигрыше, мс
#define GAME_OVER_EFFECT_COUNT          3u      //!< Количество вспышек при проигрыше

//! \brief Цвет эффекта проигрыша (красный)
#define GAME_OVER_EFFECT_RED            255u    //!< Красная компонента
#define GAME_OVER_EFFECT_GREEN          0u      //!< Зелёная компонента
#define GAME_OVER_EFFECT_BLUE           0u      //!< Синяя компонента

//! \brief Цвет эффекта завершения уровня (зелёный)
#define LEVEL_COMPLETE_EFFECT_RED       0u      //!< Красная компонента
#define LEVEL_COMPLETE_EFFECT_GREEN     255u    //!< Зелёная компонента
#define LEVEL_COMPLETE_EFFECT_BLUE      0u      //!< Синяя компонента

//! \brief Зуммер для мелодий и клика навигации
#define GAME_EFFECTS_BUZZER             BUZZER_LARGE

//! \brief Инициализация модуля
void GamePhaseCommonEffects_Init(void)
{
    LedsEffects_StopAll();
    BuzzersDriver_StopAll();
    SyncPeriphery_StopAllFlashes();
}

//! \brief Отклик проигрыша
void GamePhaseCommonEffects_GameOver(void)
{
    LedsEffectsParams params = { 0 };

    params.type       = LEDS_EFFECTS_BLINK;
    params.priority   = LEDS_EFFECTS_PRIORITY_HIGH;
    params.colorMode  = LEDS_EFFECTS_COLOR_SOLID;
    params.red1       = GAME_OVER_EFFECT_RED;
    params.green1     = GAME_OVER_EFFECT_GREEN;
    params.blue1      = GAME_OVER_EFFECT_BLUE;
    params.durationMs = 0u;
    params.periodMs   = GAME_OVER_EFFECT_PERIOD_MS;
    params.count      = GAME_OVER_EFFECT_COUNT;

    LedsEffects_Start(&params);

    BuzzersDriver_GameOver(GAME_EFFECTS_BUZZER);
}

//! \brief Отклик завершения уровня
//! \param[in] durationMs - длительность эффекта прогресса, мс
void GamePhaseCommonEffects_LevelCompleted(uint16_t durationMs)
{
    LedsEffectsParams params = { 0 };

    params.type       = LEDS_EFFECTS_PROGRESS;
    params.priority   = LEDS_EFFECTS_PRIORITY_NORMAL;
    params.colorMode  = LEDS_EFFECTS_COLOR_SOLID;
    params.red1       = LEVEL_COMPLETE_EFFECT_RED;
    params.green1     = LEVEL_COMPLETE_EFFECT_GREEN;
    params.blue1      = LEVEL_COMPLETE_EFFECT_BLUE;
    params.durationMs = durationMs;
    params.periodMs   = 0u;
    params.count      = 0u;

    LedsEffects_Start(&params);

    BuzzersDriver_Success(GAME_EFFECTS_BUZZER);
}

//! \brief Отклик победы
void GamePhaseCommonEffects_GameCompleted(void)
{
    LedsEffectsParams params = { 0 };

    params.type       = LEDS_EFFECTS_COLOR_SET;
    params.priority   = LEDS_EFFECTS_PRIORITY_HIGH;
    params.colorMode  = LEDS_EFFECTS_COLOR_SOLID;   // игнорируется
    params.durationMs = 0u;
    params.periodMs   = 0u;      // 0 → LEDS_EFFECTS_DEFAULT_COLOR_SET_PERIOD_MS (200)
    params.count      = 0u;

    LedsEffects_Start(&params);

    BuzzersDriver_GameCompleted(GAME_EFFECTS_BUZZER);
}

//! \brief Клик навигации
void GamePhaseCommonEffects_NavigationClick(void)
{
    if (0u == BuzzersDriver_IsPlaying(GAME_EFFECTS_BUZZER))
    {
        SyncPeriphery_Click(EFFECT_OFF);
    }
}

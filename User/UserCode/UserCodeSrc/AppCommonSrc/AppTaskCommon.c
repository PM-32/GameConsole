#include "AppTaskCommon.h"

//! \brief Проверка, является ли состояние приложения экраном меню
//! \param[in] state - проверяемое состояние
//! \return Результат проверки (=1 - экран меню)
MenuState AppTaskCommon_IsMenuState(AppState state)
{
    if ((APP_STATE_MENU == state)               ||
        (APP_STATE_GAME_SELECT == state)        ||
        (APP_STATE_SETTINGS == state)           ||
        (APP_STATE_RECORDS == state)            ||
        (APP_STATE_SETTING_CLICK == state)      ||
        (APP_STATE_SETTING_BACKLIGHT == state)  ||
        (APP_STATE_SETTING_BRIGHTNESS == state) ||
        (APP_STATE_SETTING_DIFFICULTY == state) ||
        (APP_STATE_INFO == state))
    {
        return MENU_STATE;
    }

    return NOT_MENU_STATE;
}

//! \brief Проверка, является ли состояние приложения игрой
//! \param[in] state - проверяемое состояние
//! \return Результат проверки (=1 - экран игры)
GameState AppTaskCommon_IsGameState(AppState state)
{
    if ((APP_STATE_GAME_REPEAT == state) ||
        (APP_STATE_GAME_FIREFLIES == state) ||
        (APP_STATE_GAME_MELODY == state) ||
        (APP_STATE_GAME_INTERVAL == state) ||
        (APP_STATE_GAME_MEMORY == state) ||
        (APP_STATE_PLAY_NOTES == state))
    {
        return GAME_STATE;
    }

    return NOT_GAME_STATE;
}

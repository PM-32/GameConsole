#include "AppTaskCommon.h"

//! \brief Проверка, является ли состояние приложения экраном меню
//! \param[in] state - проверяемое состояние
//! \return Результат проверки (=1 - экран меню)
MenuState AppTaskCommon_IsMenuState(AppState state)
{
    if ((APP_STATE_MENU == state)          ||
        (APP_STATE_GAME_SELECT == state)   ||
        (APP_STATE_SETTINGS == state)      ||
        (APP_STATE_RECORDS == state)       ||
        (APP_STATE_SETTING_CLICK == state) ||
        (APP_STATE_INFO == state))
    {
        return MENU_STATE;
    }

    return NOT_MENU_STATE;
}

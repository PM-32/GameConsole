#ifndef INC_SETTINGS_MENU_H_
#define INC_SETTINGS_MENU_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры указателей
//!        на функции для работы с меню параметров
//! \return Адрес структуры указателей на функции для работы с меню параметров
const AppScreen * SettingsMenu_GetSettingsMenuStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_SETTINGS_MENU_H_

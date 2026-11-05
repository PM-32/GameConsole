#ifndef INC_MAIN_MENU_H_
#define INC_MAIN_MENU_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры
//!        указателей на функции для работы с меню
//! \return Адрес структуры указателей на функции для работы с меню
const AppScreen * MainMenu_GetMenuStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_MAIN_MENU_H_

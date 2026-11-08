#ifndef INC_APP_SETTING_CLICK_H_
#define INC_APP_SETTING_CLICK_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры указателей на функции
//!        для работы с меню настройки звука при нажатии на кнопки
//! \return Адрес структуры указателей на функции для работы
//!         с меню настройки звука при нажатии на кнопки
const AppScreen * AppSettingClick_GetSettingClickStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_APP_SETTING_CLICK_H_

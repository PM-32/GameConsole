#ifndef INC_APP_SETTING_BACKLIGHT_H_
#define INC_APP_SETTING_BACKLIGHT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры указателей на
//!        функции для работы с меню настройки подсветки
//! \return Адрес структуры указателей на функции
//!         для работы с меню настройки подсветки
const AppScreen * AppSettingBacklight_GetSettingBacklightStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_APP_SETTING_BACKLIGHT_H_

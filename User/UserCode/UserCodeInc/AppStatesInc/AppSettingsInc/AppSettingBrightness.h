#ifndef INC_APP_SETTING_BRIGHTNESS_H_
#define INC_APP_SETTING_BRIGHTNESS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры указателей на функции
//!        для работы с меню настройки яркости светодиодов
//! \return Адрес структуры указателей на функции для работы
//!         с меню настройки яркости светодиодов
const AppScreen * AppSettingBrightness_GetSettingBrightnessStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_APP_SETTING_BRIGHTNESS_H_

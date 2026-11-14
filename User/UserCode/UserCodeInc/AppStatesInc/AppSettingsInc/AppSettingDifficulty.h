#ifndef INC_APP_SETTING_DIFFICULTY_H_
#define INC_APP_SETTING_DIFFICULTY_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры указателей на функции
//!        для работы с меню настройки сложности игр
//! \return Адрес структуры указателей на функции для работы
//!         с меню настройки сложности игр
const AppScreen * AppSettingDiffuculty_GetSettingDiffucultyStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_APP_SETTING_DIFFICULTY_H_

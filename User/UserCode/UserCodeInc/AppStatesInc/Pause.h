#ifndef INC_PAUSE_H_
#define INC_PAUSE_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры указателей на функции
//!        для работы с меню паузы
//! \return Адрес структуры указателей на функции для работы
//!         с меню паузы
const AppScreen * Pause_GetPauseStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_PAUSE_H_

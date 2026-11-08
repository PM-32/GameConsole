#ifndef INC_BOOT_H_
#define INC_BOOT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры
//!        указателей на функции для работы с экрана загрузки
//! \return Адрес структуры указателей на функции для работы с экрана загрузки
const AppScreen * Boot_GetBootStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_BOOT_H_

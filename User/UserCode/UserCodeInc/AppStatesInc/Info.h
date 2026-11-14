#ifndef INC_INFO_H_
#define INC_INFO_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры
//!        указателей на функции для работы с меню инфо
//! \return Адрес структуры указателей на функции для работы с меню инфо
const AppScreen * Info_GetInfoStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_INFO_H_

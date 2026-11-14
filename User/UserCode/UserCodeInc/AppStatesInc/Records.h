#ifndef INC_RECORDS_H_
#define INC_RECORDS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры
//!        указателей на функции для работы с рекордами
//! \return Адрес структуры указателей на функции для работы с рекордами
const AppScreen * Records_GetRecordsStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_RECORDS_H_

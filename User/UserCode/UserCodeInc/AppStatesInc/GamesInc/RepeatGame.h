#ifndef INC_REPEAT_GAME_H_
#define INC_REPEAT_GAME_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры
//!        указателей на функции для работы с игрой "Повтор"
//! \return Адрес структуры указателей на функции для работы с игрой "Повтор"
const AppScreen * RepeatGame_GetRepeatGameStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_REPEAT_GAME_H_

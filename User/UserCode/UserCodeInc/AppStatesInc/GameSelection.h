#ifndef INC_GAME_SELECTION_H_
#define INC_GAME_SELECTION_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Получение адреса структуры
//!        указателей на функции для работы с меню выбора игр
//! \return Адрес структуры указателей на функции для работы с меню выбора игр
const AppScreen * GameSelection_GetGameSelectionStructPointer(void);

#ifdef __cplusplus
}
#endif

#endif // INC_GAME_SELECTION_H_

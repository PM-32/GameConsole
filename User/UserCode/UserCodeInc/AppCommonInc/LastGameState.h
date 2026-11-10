#ifndef INC_LAST_GAME_STATE_H_
#define INC_LAST_GAME_STATE_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "AppTaskCommon.h"

//! \brief Установка состояния последней запущенной игры
void LastGameState_SetLastGameState(AppState state);

//! \brief Получение состояния последней запущенной игры
//! \return Состояние последней запущенной игры
AppState LastGameState_GetLastGameState(void);

#ifdef __cplusplus
}
#endif

#endif // INC_LAST_GAME_STATE_H_

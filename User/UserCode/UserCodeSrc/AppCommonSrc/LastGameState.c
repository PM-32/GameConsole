#include "LastGameState.h"

static AppState lastGameState = APP_STATE_GAME_REPEAT;  //!< Последняя запущенная игра (состояние)

//! \brief Установка состояния последней запущенной игры
void LastGameState_SetLastGameState(AppState state)
{
    lastGameState = state;
}

//! \brief Получение состояния последней запущенной игры
//! \return Состояние последней запущенной игры
AppState LastGameState_GetLastGameState(void)
{
    return lastGameState;
}

#ifndef INC_APP_TASK_H_
#define INC_APP_TASK_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "FreeRTOS.h"
#include "task.h"

#include "AppTaskCommon.h"

#define APP_TASK_PERIOD_MS      20u     //!< Период задачи работы приложения

//! \brief Получение состояния последней запущенной игры
//! \return Состояние последней запущенной игры
AppState AppTask_GetPreviousGameState(void);

//! \brief Создание задачи работы приложения
//! \retval Статус создания задачи работы приложения:
//!         pdPASS - задача успешно создана,
//!         pdFALSE - ошибка создания задачи
BaseType_t AppTask_CreateTask(void);

//! \brief Получение временной маски сложности игр
//! \return Битовая маска сложности (биты из GamesCommon.h)
uint8_t AppTask_GetGamesDifficultyBitMask(void);

#ifdef __cplusplus
}
#endif

#endif // INC_APP_TASK_H_

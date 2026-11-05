#ifndef INC_APP_TASK_COMMON_H_
#define INC_APP_TASK_COMMON_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

#include "ButtonsDriver.h"

//! \brief Состояния работы приложения
typedef enum
{
    APP_STATE_BOOT = 0,         //!< Загрузка приложения
    APP_STATE_MENU,             //!< Главное меню
    APP_STATE_GAME_REPEAT,      //!< Игра "Повтор"
    APP_STATE_GAME_FIREFLIES,   //!< Игра "Светляки"
    APP_STATE_GAME_MELODY,      //!< Игра "Мелодия"
    APP_STATE_GAME_INTERVAL,    //!< Игра "Интервал"
    APP_STATE_GAME_MEMORY,      //!< Игра "Память"
    APP_STATE_GAME_NOTES,       //!< Игра "Ноты"
    APP_STATE_GAME_SELECT,      //!< Выбор игры
    APP_STATE_PAUSE,            //!< Пауза
    APP_STATE_SETTINGS,         //!< Настройки
    APP_STATE_RECORDS,          //!< Рекорды
    APP_STATE_NOTIFICATION,     //!< Уведомление
    APP_STATE_SLEEP,            //!< Сон (энергосбережение)
    APP_STATE_COUNT             //!< Общее количество состояний работы приложения
} AppState;

//! \brief Структура с указателями на функции для работы приложения
typedef struct
{
    void     (*Init)(void);                                         //!< Указатель на функцию инициализации приложения
    AppState (*Update)(uint32_t deltaMs);                           //!< Указатель на функцию обновления приложения
    void     (*Render)(void);                                       //!< Указатель на функцию отрисовки дисплея
    void     (*DeInit)(void);                                       //!< Указатель на функцию сброса
    AppState (*OnButton)(Buttons button, ButtonsDriverEvent event); //!< Указатель на функцию-обработчик нажатий на кнопки
} AppScreen;

#ifdef __cplusplus
}
#endif

#endif // INC_APP_TASK_COMMON_H_

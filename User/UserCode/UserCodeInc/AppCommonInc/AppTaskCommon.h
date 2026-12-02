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
    APP_STATE_BOOT = 0,                 //!< Загрузка приложения
    APP_STATE_MENU,                     //!< Главное меню
    APP_STATE_GAME_REPEAT,              //!< Игра "Повтор"
    APP_STATE_GAME_FIREFLIES,           //!< Игра "Светляки"
    APP_STATE_GAME_MELODY,              //!< Игра "Мелодия"
    APP_STATE_GAME_INTERVAL,            //!< Игра "Интервал"
    APP_STATE_GAME_MEMORY,              //!< Игра "Память"
    APP_STATE_PLAY_NOTES,               //!< Воспроизведение нот в свободном режиме
    APP_STATE_GAME_SELECT,              //!< Выбор игры
    APP_STATE_PAUSE,                    //!< Пауза
    APP_STATE_SETTINGS,                 //!< Настройки
    APP_STATE_SETTING_CLICK,            //!< Настройка звука при нажатии на кнопки в меню
    APP_STATE_SETTING_BACKLIGHT,        //!< Настройка светового эффекта светодиодов
    APP_STATE_SETTING_BRIGHTNESS,       //!< Настройка яркости светодиодов
    APP_STATE_SETTING_DIFFICULTY,       //!< Настройка сложности игр
    APP_STATE_SETTING_RECORDS_RESET,    //!< Меню пункта "Сброс рекордов"
    APP_STATE_RECORDS,                  //!< Рекорды
    APP_STATE_INFO,                     //!< Информация об устройстве
    APP_STATE_NOTIFICATION,             //!< Уведомление
    APP_STATE_SLEEP,                    //!< Сон (энергосбережение)
    APP_STATES_QUANTITY                 //!< Общее количество состояний работы приложения
} AppState;

//! \brief Состояние экрана меню
typedef enum
{
    NOT_MENU_STATE = 0,                 //!< Экран не относится к меню
    MENU_STATE                          //!< Экран относится к меню
} MenuState;

//! \brief Состояние экрана игры
typedef enum
{
    NOT_GAME_STATE = 0,                 //!< Экран не относится к игре
    GAME_STATE                          //!< Экран относится к игре
} GameState;

//! \brief Структура с указателями на функции для работы приложения
typedef struct
{
    void     (*Init)(AppState previousState);                       //!< Указатель на функцию инициализации приложения
    AppState (*Update)(uint32_t deltaMs);                           //!< Указатель на функцию обновления приложения
    void     (*Render)(void);                                       //!< Указатель на функцию отрисовки дисплея
    void     (*DeInit)(void);                                       //!< Указатель на функцию сброса
    AppState (*OnButton)(Buttons button, ButtonsDriverEvent event); //!< Указатель на функцию-обработчик нажатий на кнопки
    uint8_t  ownsLeds;                                              //!< 1 = экран сам управляет LED (SyncPeriphery/LedsEffects не тикаются)
} AppScreen;

//! \brief Проверка, является ли состояние приложения экраном меню
//! \param[in] state - проверяемое состояние
//! \return Результат проверки (=1 - экран меню)
MenuState AppTaskCommon_IsMenuState(AppState state);

//! \brief Проверка, является ли состояние приложения игрой
//! \param[in] state - проверяемое состояние
//! \return Результат проверки (=1 - экран игры)
GameState AppTaskCommon_IsGameState(AppState state);

#ifdef __cplusplus
}
#endif

#endif // INC_APP_TASK_COMMON_H_

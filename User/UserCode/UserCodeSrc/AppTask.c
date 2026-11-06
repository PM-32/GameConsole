#include "AppTask.h"
#include "ButtonsDriver.h"
#include "GameSelection.h"
#include "LedsDriver.h"
#include "LedsEffects.h"
#include "MainMenu.h"
#include "Records.h"
#include "SettingsMenu.h"
#include "SyncPeriphery.h"

#define BASE_LEDS_BRIGHTNESS    3                               //!< Базовая яркость светодиодов, %

#define APP_TASK_PRIORITY       (tskIDLE_PRIORITY + 2u)         //!< Приоритет задачи работы приложения
#define APP_TASK_STACK_SIZE     512u                            //!< Стек для задачи работы приложения

static const AppScreen * screenTable[APP_STATE_COUNT] = { 0 };  //!< Возможные состояния работы приложения
static AppState currentState = APP_STATE_MENU;                  //!< Текущее состояние работы приложения
static const AppScreen *currentScreen = NULL;                   //!< Указатель на текущее состояние работы приложения
static uint8_t previousActivity = 0u;                           //!< Флаг предыдущей активности ленты
//static AppState previousGameState = APP_STATE_GAME_SELECT;

//! \brief Смена экрана
//! \param[in] pNewScreen - указатель на структуру с новым состоянием приложения
//! \param[in] previousState - состояние приложения, из которого выполняется переход
static void SwitchScreen(const AppScreen *pNewScreen, AppState previousState)
{
    // Вызов функции DeInit старого экрана
    if ((NULL != currentScreen) &&
        (NULL != currentScreen->DeInit))
    {
        currentScreen->DeInit();
    }

    // Установка нового экрана
    currentScreen = pNewScreen;

    // Вызов функции Init нового экрана
    if ((NULL != currentScreen) &&
        (NULL != currentScreen->Init))
    {
        currentScreen->Init(previousState);
    }
}

//! \brief Смена состояния работы приложения
//! \param[in] newAppState - новое состояние работы приложения
static void ChangeState(AppState newAppState)
{
    if (newAppState >= APP_STATE_COUNT)
    {
        return;
    }

    const AppScreen *pNewAppScreen = screenTable[newAppState];

    if (NULL == pNewAppScreen)
    {
        return;
    }

    // Сохранение текущего состояния приложения
    // для передачи в новое состояние приложения
    AppState previousState = currentState;

    currentState = newAppState;

    SwitchScreen(pNewAppScreen, previousState);
}

//! \brief Задача приложения
//! \param[in] pvParameters - параметры задачи
static void AppTask_Task(void *pvParameters)
{
    (void)pvParameters;

    TickType_t lastWakeTime = xTaskGetTickCount();

    // Стартовое состояние — главное меню
    ChangeState(APP_STATE_MENU);

    for (;;)
    {
        // Опрос кнопок и передача в текущий экран
        for (uint8_t buttonIndex = BUTTON_1; buttonIndex < BUTTONS_QUANTITY; buttonIndex++)
        {
            ButtonsDriverEvent event = ButtonsDriver_GetEvent((Buttons)buttonIndex);

            if (BUTTONS_DRIVER_EVENT_NONE == event)
            {
                continue;
            }

            // TODO: Будет реализовано позже
//            // BUTTON_1 — перехватывается AppTask (пауза/выход)
//            if (BUTTON_1 == (Buttons)buttonIndex)
//            {
//                AppTask_HandleExitButton(event);
//                continue;
//            }

            // Остальные — в текущий экран
            if ((NULL != currentScreen) && (NULL != currentScreen->OnButton))
            {
                AppState nextState = currentScreen->OnButton((Buttons)buttonIndex, event);

                if (nextState != currentState)
                {
                    ChangeState(nextState);
                }
            }
        }

        // Обновление текущего экрана
        if ((NULL != currentScreen) && (NULL != currentScreen->Update))
        {
            AppState nextState = currentScreen->Update(APP_TASK_PERIOD_MS);

            if (nextState != currentState)
            {
                ChangeState(nextState);
            }
        }

        // Обновление LED-модулей
        LedsEffects_Update();
        SyncPeriphery_Update();

        // Отрисовка экрана
        if ((NULL != currentScreen) && (NULL != currentScreen->Render))
        {
            currentScreen->Render();
        }

        // Применение к ленте (только при активности)
        uint8_t activity = 0u;

        if (0u != SyncPeriphery_HasActiveFlashes())
        {
            activity = 1u;
        }

        if (0u == LedsEffects_IsFinished())
        {
            activity = 1u;
        }

        if ((0u != activity) || (0u != previousActivity))
        {
            LedsDriver_Show();
        }

        previousActivity = activity;

        // Задержка до следующего тика
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(APP_TASK_PERIOD_MS));
    }
}

////! \brief Обработка BUTTON_1 (Esc/пауза)
////! \param[in] event Событие кнопки
//static void AppTask_HandleExitButton(ButtonsDriverEvent event)
//{
//    // Реагируем только на SHORT и LONG
//    if ((BUTTONS_DRIVER_EVENT_SHORT != event) && (BUTTONS_DRIVER_EVENT_LONG != event))
//    {
//        return;
//    }
//
//    switch (currentState)
//    {
//        case APP_STATE_MENU:
//        {
//            // Главное меню — ничего (позже — сон по таймауту)
//            break;
//        }
//
//        case APP_STATE_GAME_SELECT:
//        case APP_STATE_SETTINGS:
//        case APP_STATE_RECORDS:
//        {
//            // Вспомогательные экраны → главное меню
//            ChangeState(APP_STATE_MENU);
//            break;
//        }
//
//        case APP_STATE_PAUSE:
//        {
//            // В паузе — продолжить игру (вернуться к предыдущему состоянию)
//            ChangeState(previousGameState);
//            break;
//        }
//
//        case APP_STATE_GAME_SIMON:
//        case APP_STATE_GAME_LIGHTS:
//        case APP_STATE_GAME_SONG:
//        case APP_STATE_GAME_TIMER:
//        case APP_STATE_GAME_MEMORY:
//        case APP_STATE_GAME_NOTES:
//        {
//            if (BUTTONS_DRIVER_EVENT_SHORT == event)
//            {
//                // Короткое нажатие — пауза
//                previousGameState = currentState;
//                ChangeState(APP_STATE_PAUSE);
//            }
//            else
//            {
//                // Долгое нажатие — выход в выбор игры
//                ChangeState(APP_STATE_GAME_SELECT);
//            }
//
//            break;
//        }
//
//        default:
//        {
//            break;
//        }
//    }
//}

//! \brief Инициализация состояний работы приложения
static void ScreenTableInit(void)
{
    screenTable[APP_STATE_MENU]        = MainMenu_GetMenuStructPointer();               //!< Главное меню
    screenTable[APP_STATE_RECORDS]     = Records_GetRecordsStructPointer();             //!< Меню рекордов
    screenTable[APP_STATE_GAME_SELECT] = GameSelection_GetGameSelectionStructPointer(); //!< Меню выбора игр
    screenTable[APP_STATE_SETTINGS]    = SettingsMenu_GetSettingsMenuStructPointer();   //!< Меню параметров
}

//! \brief Создание задачи работы приложения
//! \retval Статус создания задачи работы приложения:
//!         pdPASS - задача успешно создана,
//!         pdFALSE - ошибка создания задачи
BaseType_t AppTask_CreateTask(void)
{
    // Инициализация состояний работы приложения
    ScreenTableInit();

    // Установка базовой яркости светодиодов
    LedsDriver_SetBrightness(BASE_LEDS_BRIGHTNESS);

    BaseType_t result = xTaskCreate(AppTask_Task, "AppTask",
                                    APP_TASK_STACK_SIZE, NULL,
                                    APP_TASK_PRIORITY, NULL);

    return result;
}

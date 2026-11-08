#include "AppSettingClick.h"
#include "AppTask.h"
#include "Boot.h"
#include "ButtonsDriver.h"
#include "GameSelection.h"
#include "Info.h"
#include "LedsDriver.h"
#include "LedsEffects.h"
#include "MainMenu.h"
#include "Records.h"
#include "SettingsMenu.h"
#include "SyncPeriphery.h"

#define BASE_LEDS_BRIGHTNESS    3                                   //!< Базовая яркость светодиодов, %

#define APP_TASK_PRIORITY       (tskIDLE_PRIORITY + 2u)             //!< Приоритет задачи работы приложения
#define APP_TASK_STACK_SIZE     512u                                //!< Стек для задачи работы приложения

static const AppScreen * screenTable[APP_STATES_QUANTITY] = { 0 };  //!< Возможные состояния работы приложения
static AppState currentState = APP_STATE_BOOT;                      //!< Текущее состояние работы приложения
static const AppScreen *currentScreen = NULL;                       //!< Указатель на текущее состояние работы приложения
static uint8_t previousActivity = 0u;                               //!< Флаг предыдущей активности ленты

//! \brief Смена экрана
//! \param[in] pNewScreen - указатель на структуру с новым экраном
//! \param[in] previousState - состояние, из которого выполняется переход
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

    // Вызов функции Init нового экрана с передачей контекста
    if (NULL != currentScreen->Init)
    {
        currentScreen->Init(previousState);
    }
}

//! \brief Смена состояния работы приложения
//! \param[in] newAppState - новое состояние работы приложения
static void ChangeState(AppState newAppState)
{
    if (newAppState >= APP_STATES_QUANTITY)
    {
        return;
    }

    const AppScreen *pNewAppScreen = screenTable[newAppState];

    if (NULL == pNewAppScreen)
    {
        return;
    }

    // Остановка световых эффектов при выходе из меню в игру
    if ((MENU_STATE == AppTaskCommon_IsMenuState(currentState)) &&
        (NOT_MENU_STATE == AppTaskCommon_IsMenuState(newAppState)))
    {
        LedsEffects_Stop();
    }

    // Сохранение предыдущего состояния для передачи в контекст
    AppState previousState = currentState;

    // Вызов функции смены экрана
    SwitchScreen(pNewAppScreen, previousState);

    // Обновление текущего состояния
    currentState = newAppState;
}

//! \brief Задача приложения
//! \param[in] pvParameters - параметры задачи
static void AppTask_Task(void *pvParameters)
{
    (void)pvParameters;

    TickType_t lastWakeTime = xTaskGetTickCount();

    // Стартовое состояние — экран загрузки
    ChangeState(APP_STATE_BOOT);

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

//! \brief Инициализация состояний работы приложения
static void ScreenTableInit(void)
{
    screenTable[APP_STATE_MENU]          = MainMenu_GetMenuStructPointer();                 //!< Главное меню
    screenTable[APP_STATE_RECORDS]       = Records_GetRecordsStructPointer();               //!< Меню рекордов
    screenTable[APP_STATE_GAME_SELECT]   = GameSelection_GetGameSelectionStructPointer();   //!< Меню выбора игр
    screenTable[APP_STATE_SETTINGS]      = SettingsMenu_GetSettingsMenuStructPointer();     //!< Меню параметров
    screenTable[APP_STATE_SETTING_CLICK] = AppSettingClick_GetSettingClickStructPointer();  //!< Меню настройки звука при нажатии на кнопки в меню
    screenTable[APP_STATE_BOOT]          = Boot_GetBootStructPointer();                     //!< Экран загрузки
    screenTable[APP_STATE_INFO]          = Info_GetInfoStructPointer();                     //!< Информация об устройстве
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

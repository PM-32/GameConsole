#include "AppSettingBacklight.h"
#include "AppSettingBrightness.h"
#include "AppSettingClick.h"
#include "AppSettingDifficulty.h"
#include "AppTask.h"
#include "Boot.h"
#include "ButtonsDriver.h"
#include "GamesCommon.h"
#include "GameSelection.h"
#include "Info.h"
#include "LastGameState.h"
#include "LedsDriver.h"
#include "LedsEffects.h"
#include "MainMenu.h"
#include "Pause.h"
#include "Records.h"
#include "RepeatGame.h"
#include "SettingsMenu.h"
#include "SyncPeriphery.h"

#define BASE_LEDS_BRIGHTNESS    3                                   //!< Базовая яркость светодиодов, %

#define APP_TASK_PRIORITY       (tskIDLE_PRIORITY + 2u)             //!< Приоритет задачи работы приложения
#define APP_TASK_STACK_SIZE     512u                                //!< Стек для задачи работы приложения

static const AppScreen * screenTable[APP_STATES_QUANTITY] = { 0 };  //!< Возможные состояния работы приложения
static AppState currentState = APP_STATE_BOOT;                      //!< Текущее состояние работы приложения
static const AppScreen *currentScreen = NULL;                       //!< Указатель на текущее состояние работы приложения
static uint8_t previousActivity = 0u;                               //!< Флаг предыдущей активности ленты

static uint8_t gamesDifficultyBitMask = 0;   //!< Временная маска сложности игр (для отладки). Позже будет читаться из настроек.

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

            // Если нажата кнопка ESC
            if (ESC_BUTTON == (Buttons)buttonIndex)
            {
                // Если текущее состояние приложения - любая игра
                if (GAME_STATE == AppTaskCommon_IsGameState(currentState))
                {
                    // Сохранение последней запущенной игры
                    LastGameState_SetLastGameState(currentState);

                    SyncPeriphery_Click(EFFECT_OFF);

                    // Переход в меню паузы
                    ChangeState(APP_STATE_PAUSE);

                    continue; // Нажатие кнопки не передается в игру
                }
            }

            // Остальные — в текущий экран
            if ((NULL != currentScreen) && (NULL != currentScreen->OnButton))
            {
                // Обработка нажатий на кнопки в текущем состоянии приложения
                AppState nextState = currentScreen->OnButton((Buttons)buttonIndex, event);

                // Смена состояния приложения (при необходимости)
                if (nextState != currentState)
                {
                    ChangeState(nextState);
                }
            }
        }

        // Обновление текущего экрана
        if ((NULL != currentScreen) && (NULL != currentScreen->Update))
        {
            // Обновление состояния приложения
            AppState nextState = currentScreen->Update(APP_TASK_PERIOD_MS);

            // Смена состояния приложения (при необходимости)
            if (nextState != currentState)
            {
                ChangeState(nextState);
            }
        }

        // Обновление LED-модулей
        if ((NULL != currentScreen) && (0u == currentScreen->ownsLeds))
        {
            LedsEffects_Update();
            SyncPeriphery_Update();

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
        }
        else
        {
            // Экран сам управляет LED (ledsState не трогаем),
            // но гарантируем применение буфера к ленте:
            // повторяем Show() каждый тик, чтобы не потерять
            // цвет, если предыдущая передача была занята.
            LedsDriver_Show();
        }

        // Отрисовка экрана
        if ((NULL != currentScreen) && (NULL != currentScreen->Render))
        {
            currentScreen->Render();
        }

        // Задержка до следующего тика
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(APP_TASK_PERIOD_MS));
    }
}

//! \brief Инициализация состояний работы приложения
static void ScreenTableInit(void)
{
    screenTable[APP_STATE_MENU]               = MainMenu_GetMenuStructPointer();                          //!< Главное меню
    screenTable[APP_STATE_RECORDS]            = Records_GetRecordsStructPointer();                        //!< Меню рекордов
    screenTable[APP_STATE_GAME_SELECT]        = GameSelection_GetGameSelectionStructPointer();            //!< Меню выбора игр
    screenTable[APP_STATE_SETTINGS]           = SettingsMenu_GetSettingsMenuStructPointer();              //!< Меню параметров
    screenTable[APP_STATE_SETTING_CLICK]      = AppSettingClick_GetSettingClickStructPointer();           //!< Меню настройки звука
    screenTable[APP_STATE_BOOT]               = Boot_GetBootStructPointer();                              //!< Экран загрузки
    screenTable[APP_STATE_INFO]               = Info_GetInfoStructPointer();                              //!< Информация об устройстве
    screenTable[APP_STATE_SETTING_BACKLIGHT]  = AppSettingBacklight_GetSettingBacklightStructPointer();   //!< Меню настройки подсветки
    screenTable[APP_STATE_SETTING_BRIGHTNESS] = AppSettingBrightness_GetSettingBrightnessStructPointer(); //!< Меню настройки яркости светодиодов
    screenTable[APP_STATE_SETTING_DIFFICULTY] = AppSettingDiffuculty_GetSettingDiffucultyStructPointer(); //!< Меню настройки сложности игр
    screenTable[APP_STATE_PAUSE]              = Pause_GetPauseStructPointer();                            //!< Пауза
    screenTable[APP_STATE_GAME_REPEAT]        = RepeatGame_GetRepeatGameStructPointer();                  //!< Игра "Повтор"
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

//! \brief Получение временной маски сложности игр
//! \return Битовая маска сложности (биты из GamesCommon.h)
uint8_t AppTask_GetGamesDifficultyBitMask(void)
{
    return gamesDifficultyBitMask;
}

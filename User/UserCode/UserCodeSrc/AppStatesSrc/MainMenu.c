#include <stdint.h>

#include "ButtonsDriver.h"
#include "Lcd1602Driver.h"
#include "LedsEffects.h"
#include "MainMenu.h"
#include "MenuWidget.h"
#include "SyncPeriphery.h"

//! \brief Пункты главного меню
typedef enum
{
    MAIN_MENU_ITEM_START = 0,       //!< Старт (выбор игры)
    MAIN_MENU_ITEM_PARAMETERS,      //!< Параметры (настройки)
    MAIN_MENU_ITEM_RECORDS,         //!< Рекорды игр
    MAIN_MENU_ITEMS_QUANTITY        //!< Количество пунктов главного меню
} MainMenuItems;

//! \brief Названия пукнтов основного меню
static const char *mainMenuItemNames[MAIN_MENU_ITEMS_QUANTITY] =
{
    "СТАРТ",
    "ПАРАМЕТРЫ",
    "РЕКОРДЫ"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея
static int8_t selectedItemIndex = 0;        //!< Индекс выбранного пункта главного меню

//! \brief Инициализация главного меню
//! \param[in] previousState - предыдущее состояние приложения
static void MenuInit(AppState previousState)
{
    isNeedDisplayRendering = 1;

    // Если предыдущее состояние
    // приложения - загрузка приложения
    if (APP_STATE_BOOT == previousState)
    {
        selectedItemIndex = 0;
    }

    // Настройка параметров светового эффекта
    LedsEffectsParams ledsEffectsParams = { 0 };

    ledsEffectsParams.type       = LEDS_EFFECTS_RAINBOW;
    ledsEffectsParams.priority   = LEDS_EFFECTS_PRIORITY_LOW;
    ledsEffectsParams.colorMode  = LEDS_EFFECTS_COLOR_SOLID;
    ledsEffectsParams.durationMs = 0u;
    ledsEffectsParams.periodMs   = LEDS_EFFECTS_DEFAULT_RAINBOW_PERIOD_MS;
    ledsEffectsParams.count      = 0u;

    // Запуск световых эффектов
    LedsEffects_Start(&ledsEffectsParams);

    Lcd1602Driver_Clear();
}

//! \brief Сброс главного меню
static void MenuDeInit(void)
{
    // Остановка световых эффектов
    LedsEffects_Stop();
}

//! \brief Обновление меню
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState MenuUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_MENU;
}

//! \brief Обработка нажатий на кнопку в главном меню
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState MenuButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_MENU;

    if (event != BUTTONS_DRIVER_EVENT_SHORT)
    {
        return nextState;
    }

    switch (button)
    {
        case UP_BUTTON:
        {
            // Переключение на предыдущий пункт меню

            selectedItemIndex--;

            if (selectedItemIndex < 0)
            {
                selectedItemIndex = MAIN_MENU_ITEMS_QUANTITY - 1;
            }

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            selectedItemIndex++;

            if (selectedItemIndex >= MAIN_MENU_ITEMS_QUANTITY)
            {
                selectedItemIndex = 0;
            }

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case ENTER_BUTTON:
        {
            // Выбор пункта (переход в следующее меню)

            SyncPeriphery_Click(EFFECT_OFF);

            switch ((MainMenuItems)selectedItemIndex)
            {
                // Старт (выбор игры)
                case MAIN_MENU_ITEM_START:
                {
                    nextState = APP_STATE_GAME_SELECT;

                    break;
                }

                // Параметры (настройки)
                case MAIN_MENU_ITEM_PARAMETERS:
                {
                    nextState = APP_STATE_SETTINGS;

                    break;
                }

                // Рекорды игр
                case MAIN_MENU_ITEM_RECORDS:
                {
                    nextState = APP_STATE_RECORDS;

                    break;
                }

                default:
                {
                    break;
                }
            }

            break;
        }

        default:
        {
            break;
        }
    }

    return nextState;
}

//! \brief Отрисовка текущего состояния меню на дисплее
static void RenderMenu(void)
{
    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   MAIN_MENU_ITEMS_QUANTITY, mainMenuItemNames);
}

//! \brief Структура из указателей на функции для работы с меню
const AppScreen mainMenuScreen =
{
    .Init = MenuInit,                   //!< Инициализация меню
    .Update = MenuUpdate,               //!< Обновление меню
    .Render = RenderMenu,               //!< Отрисовка меню
    .DeInit = MenuDeInit,               //!< Сброс меню
    .OnButton = MenuButtonsProcessing   //!< Обработка нажатий на кнопки в меню
};

//! \brief Получение адреса структуры
//!        указателей на функции для работы с меню
//! \return Адрес структуры указателей на функции для работы с меню
const AppScreen * MainMenu_GetMenuStructPointer(void)
{
    return &mainMenuScreen;
}

#include <stdint.h>

#include "ButtonsDriver.h"
#include "Lcd1602Driver.h"
#include "LedsEffects.h"
#include "MenuWidget.h"
#include "SettingsMenu.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню параметров
typedef enum
{
    SETTINGS_MENU_ITEM_CLICK = 0,       //!< Управление звуковым эффектом при нажатии на кнопки в меню
    SETTINGS_MENU_ITEM_BACKLIGHT,       //!< Управление эффектом "Радуга" в меню
    SETTINGS_MENU_ITEM_BRIGHTNESS,      //!< Яркость светодиодов
    SETTINGS_MENU_ITEM_RECORDS_RESET,   //!< Сброс рекордов
    SETTINGS_MENU_ITEM_EXIT,            //!< Выход
    SETTINGS_MENU_ITEMS_QUANTITY        //!< Количество пунктов меню параметров
} SettingsMenuItems;

static const char *settingsMenuItemNames[SETTINGS_MENU_ITEMS_QUANTITY] =
{
    "КЛИК",
    "ПОДСВЕТКА",
    "ЯРКОСТЬ",
    "РЕСЕТ РЕКОРДОВ",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея
static int8_t selectedItemIndex = 0;        //!< Индекс выбранного пункта меню параметров

//! \brief Инициализация меню параметров
//! \param[in] previousState - предыдущее состояние приложения
static void SettingsMenuInit(AppState previousState)
{
    isNeedDisplayRendering = 1;

    // Если предыдущее состояние
    // приложения - главное меню
    if (APP_STATE_MENU == previousState)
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

//! \brief Обновление меню параметров
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState SettingsMenuUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_SETTINGS;
}

//! \brief Отрисовка меню параметров
static void RenderSettingsMenu(void)
{
    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   SETTINGS_MENU_ITEMS_QUANTITY, settingsMenuItemNames);
}

//! \brief Сброс меню параметров
static void SettingsMenuDeInit(void)
{
    // Остановка световых эффектов
    LedsEffects_Stop();
}

//! \brief Обработка нажатий на кнопки в меню параметров
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState SettingsMenuButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_SETTINGS;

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
                selectedItemIndex = SETTINGS_MENU_ITEMS_QUANTITY - 1;
            }

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            selectedItemIndex++;

            if (selectedItemIndex >= SETTINGS_MENU_ITEMS_QUANTITY)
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

            switch ((SettingsMenuItems)selectedItemIndex)
            {
                case SETTINGS_MENU_ITEM_EXIT:
                {
                    nextState = APP_STATE_MENU;

                    break;
                }

                default:
                {
                    break;
                }
            }

            break;
        }

        case ESC_BUTTON:
        {
            // Выход (подъем на уровень выше в меню)

            SyncPeriphery_Click(EFFECT_OFF);

            nextState = APP_STATE_MENU;

            break;
        }

        default:
        {
            break;
        }
    }

    return nextState;
}

//! \brief Структура из указателей на
//!        функции для работы с меню параметров
const AppScreen settingsMenuScreen =
{
    .Init = SettingsMenuInit,                   //!< Инициализация меню
    .Update = SettingsMenuUpdate,               //!< Обновление меню
    .Render = RenderSettingsMenu,               //!< Отрисовка меню
    .DeInit = SettingsMenuDeInit,               //!< Сброс меню
    .OnButton = SettingsMenuButtonsProcessing   //!< Обработка нажатий на кнопки в меню
};

//! \brief Получение адреса структуры указателей
//!        на функции для работы с меню параметров
//! \return Адрес структуры указателей на функции для работы с меню параметров
const AppScreen * SettingsMenu_GetSettingsMenuStructPointer(void)
{
    return &settingsMenuScreen;
}

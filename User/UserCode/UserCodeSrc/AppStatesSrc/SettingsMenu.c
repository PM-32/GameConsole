#include <stdint.h>

#include "ButtonsDriver.h"
#include "Lcd1602Driver.h"
#include "LedsMenuSettings.h"
#include "MenuWidget.h"
#include "Navigator.h"
#include "SettingsMenu.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню параметров
typedef enum
{
    SETTINGS_MENU_ITEM_CLICK = 0,       //!< Управление звуковым эффектом при нажатии на кнопки в меню
    SETTINGS_MENU_ITEM_BACKLIGHT,       //!< Управление световыми эффектами в меню
    SETTINGS_MENU_ITEM_BRIGHTNESS,      //!< Яркость светодиодов
    SETTINGS_MENU_ITEM_DIFFICULTY,      //!< Сложность игр (постоянная / динамическая)
    SETTINGS_MENU_ITEM_RECORDS_RESET,   //!< Сброс рекордов
    SETTINGS_MENU_ITEM_EXIT,            //!< Выход
    SETTINGS_MENU_ITEMS_QUANTITY        //!< Количество пунктов меню параметров
} SettingsMenuItems;

//! \brief Названия пунктов меню параметров
static const char *settingsMenuItemNames[SETTINGS_MENU_ITEMS_QUANTITY] =
{
    "КЛИК",
    "ПОДСВЕТКА",
    "ЯРКОСТЬ",
    "ТРУДНОСТЬ",
    "РЕСЕТ РЕКОРДОВ",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея

//! \brief Инициализация меню параметров
//! \param[in] previousState - предыдущее состояние приложения
static void SettingsMenuInit(AppState previousState)
{
   isNeedDisplayRendering = 1;

    // Если предыдущее состояние
    // приложения - главное меню
    if (APP_STATE_MENU == previousState)
    {
        Navigator_Init(NAVIGATOR_SETTINGS, SETTINGS_MENU_ITEMS_QUANTITY);
    }

    MenuState menuState = AppTaskCommon_IsMenuState(previousState);

    if (NOT_MENU_STATE == menuState)
    {
        LedsMenuSettings_LedsEffectInMenuInit();
    }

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
    // Получение индекса выбранного пункта меню
    int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTINGS);

    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   SETTINGS_MENU_ITEMS_QUANTITY, settingsMenuItemNames);
}

//! \brief Сброс меню параметров
static void SettingsMenuDeInit(void)
{
    // Пусто. Управлением LedsEffects занимается AppTask.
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

            Navigator_Up(NAVIGATOR_SETTINGS);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            Navigator_Down(NAVIGATOR_SETTINGS);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case ENTER_BUTTON:
        {
            // Выбор пункта (переход в следующее меню)

            SyncPeriphery_Click(EFFECT_OFF);

            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTINGS);

            switch ((SettingsMenuItems)selectedItemIndex)
            {
                case SETTINGS_MENU_ITEM_CLICK:
                {
                    nextState = APP_STATE_SETTING_CLICK;

                    break;
                }

                case SETTINGS_MENU_ITEM_BACKLIGHT:
                {
                    nextState = APP_STATE_SETTING_BACKLIGHT;

                    break;
                }

                case SETTINGS_MENU_ITEM_BRIGHTNESS:
                {
                    nextState = APP_STATE_SETTING_BRIGHTNESS;

                    break;
                }

                case SETTINGS_MENU_ITEM_DIFFICULTY:
                {
                    nextState = APP_STATE_SETTING_DIFFICULTY;

                    break;
                }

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

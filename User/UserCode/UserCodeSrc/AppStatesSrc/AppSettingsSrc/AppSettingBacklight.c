#include <stdint.h>

#include "AppSettingBacklight.h"
#include "ButtonsDriver.h"
#include "Lcd1602Driver.h"
#include "LedsMenuSettings.h"
#include "MenuWidget.h"
#include "Navigator.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню
typedef enum
{
    SETTING_BACKLIGHT_ITEM_RAINBOW = 0,     //!< Радуга
    SETTING_BACKLIGHT_ITEM_COLOR_CYCLE,     //!< Циклическая смена цвета
    SETTING_BACKLIGHT_ITEM_KNIGHT_RIDER,    //!< Бегущий огонек
    SETTING_BACKLIGHT_ITEM_CHASE,           //!< Погоня с хвостом
    SETTING_BACKLIGHT_ITEM_SPARKLE,         //!< Случайные вспышки
    SETTING_BACKLIGHT_ITEM_EFFECT_OFF,      //!< Эффект выключен
    SETTING_BACKLIGHT_ITEM_EXIT,            //!< Выход
    SETTING_BACKLIGHT_ITEMS_QUANTITY        //!< Количество пунктов меню
} SettingBacklightItems;

//! \brief Названия пунктов меню
static const char *settingBacklightItemsNames[SETTING_BACKLIGHT_ITEMS_QUANTITY] =
{
    "СПЕКТР",
    "ПЕРЕЛИВЫ",
    "МАЯТНИК",
    "КОМЕТА",
    "ИСКРЫ",
    "ВЫКЛ",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея

//! \brief Инициализация меню настройки подсветки
//! \param[in] previousState - предыдущее состояние приложения
static void SettingBacklightInit(AppState previousState)
{
    isNeedDisplayRendering = 1;

    Navigator_Init(NAVIGATOR_SETTING_BACKLIGHT, SETTING_BACKLIGHT_ITEMS_QUANTITY);

    MenuState menuState = AppTaskCommon_IsMenuState(previousState);

    if (NOT_MENU_STATE == menuState)
    {
        LedsMenuSettings_LedsEffectInMenuInit();
    }

    Lcd1602Driver_Clear();
}

//! \brief Обновление меню настройки подсветки
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState SettingBacklightUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_SETTING_BACKLIGHT;
}

//! \brief Отрисовка меню настройки подсветки
static void RenderSettingBacklight(void)
{
    // Получение индекса выбранного пункта меню
    int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTING_BACKLIGHT);

    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   SETTING_BACKLIGHT_ITEMS_QUANTITY, settingBacklightItemsNames);
}

//! \brief Сброс меню настройки подсветки
static void SettingBacklightDeInit(void)
{
    // Пусто. Управлением LedsEffects занимается AppTask.
}

//! \brief Обработка нажатий на кнопки в меню настройки подсветки
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState SettingBacklightButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_SETTING_BACKLIGHT;

    if (event != BUTTONS_DRIVER_EVENT_SHORT)
    {
        return nextState;
    }

    switch (button)
    {
        case UP_BUTTON:
        {
            // Переключение на предыдущий пункт меню

            Navigator_Up(NAVIGATOR_SETTING_BACKLIGHT);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            Navigator_Down(NAVIGATOR_SETTING_BACKLIGHT);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case ENTER_BUTTON:
        {
            // Выбор пункта (переход в следующее меню)

            SyncPeriphery_Click(EFFECT_OFF);

            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTING_BACKLIGHT);

            switch ((SettingBacklightItems)selectedItemIndex)
            {
                case SETTING_BACKLIGHT_ITEM_EXIT:
                {
                    nextState = APP_STATE_SETTINGS;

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

            nextState = APP_STATE_SETTINGS;

            break;
        }

        default:
        {
            break;
        }
    }

    return nextState;
}

//! \brief Структура из указателей на функции для работы с меню настройки подсветки
const AppScreen settingBacklightScreen =
{
    .Init = SettingBacklightInit,                    //!< Инициализация меню
    .Update = SettingBacklightUpdate,                //!< Обновление меню
    .Render = RenderSettingBacklight,                //!< Отрисовка меню
    .DeInit = SettingBacklightDeInit,                //!< Сброс меню
    .OnButton = SettingBacklightButtonsProcessing    //!< Обработка нажатий на кнопки в меню
};

//! \brief Получение адреса структуры указателей на
//!        функции для работы с меню настройки подсветки
//! \return Адрес структуры указателей на функции
//!         для работы с меню настройки подсветки
const AppScreen * AppSettingBacklight_GetSettingBacklightStructPointer(void)
{
    return &settingBacklightScreen;
}

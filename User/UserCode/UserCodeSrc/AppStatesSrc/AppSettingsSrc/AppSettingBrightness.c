#include <stdint.h>

#include "AppSettingBrightness.h"
#include "ButtonsDriver.h"
#include "Lcd1602Driver.h"
#include "LedsMenuSettings.h"
#include "MenuWidget.h"
#include "Navigator.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню
typedef enum
{
    SETTING_BRIGHTNESS_ITEM_BRIGHTNESS = 0,     //!< Настройка яркости светодиодиов
    SETTING_BRIGHTNESS_ITEM_EXIT,               //!< Выход
    SETTING_BRIGHTNESS_ITEMS_QUANTITY           //!< Количество пунктов меню
} SettingBrightnessItems;

//! \brief Названия пунктов меню
static const char *settingBrightnessItemsNames[SETTING_BRIGHTNESS_ITEMS_QUANTITY] =
{
    "ЯРКОСТЬ:",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея

//! \brief Инициализация меню
//! \param[in] previousState - предыдущее состояние приложения
static void SettingBrightnessInit(AppState previousState)
{
    isNeedDisplayRendering = 1;

    Navigator_Init(NAVIGATOR_SETTING_BRIGHTNESS, SETTING_BRIGHTNESS_ITEMS_QUANTITY);

    MenuState menuState = AppTaskCommon_IsMenuState(previousState);

    if (NOT_MENU_STATE == menuState)
    {
        LedsMenuSettings_LedsEffectInMenuInit();
    }

    Lcd1602Driver_Clear();
}

//! \brief Обновление меню
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState SettingBrightnessUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_SETTING_BRIGHTNESS;
}

//! \brief Отрисовка меню
static void RenderSettingBrightness(void)
{
    // Получение индекса выбранного пункта меню
    int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTING_BRIGHTNESS);

    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   SETTING_BRIGHTNESS_ITEMS_QUANTITY, settingBrightnessItemsNames);
}

//! \brief Сброс меню
static void SettingBrightnessDeInit(void)
{
    // Пусто. Управлением LedsEffects занимается AppTask.
}

//! \brief Обработка нажатий на кнопки в меню
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState SettingBrightnessButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_SETTING_BRIGHTNESS;

    if (event != BUTTONS_DRIVER_EVENT_SHORT)
    {
        return nextState;
    }

    switch (button)
    {
        case UP_BUTTON:
        {
            // Переключение на предыдущий пункт меню

            Navigator_Up(NAVIGATOR_SETTING_BRIGHTNESS);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            Navigator_Down(NAVIGATOR_SETTING_BRIGHTNESS);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case ENTER_BUTTON:
        {
            // Выбор пункта (переход в следующее меню)

            SyncPeriphery_Click(EFFECT_OFF);

            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTING_BRIGHTNESS);

            switch ((SettingBrightnessItems)selectedItemIndex)
            {
                case SETTING_BRIGHTNESS_ITEM_EXIT:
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

//! \brief Структура из указателей на функции для работы с меню
const AppScreen settingBrightnessScreen =
{
    .Init = SettingBrightnessInit,                    //!< Инициализация меню
    .Update = SettingBrightnessUpdate,                //!< Обновление меню
    .Render = RenderSettingBrightness,                //!< Отрисовка меню
    .DeInit = SettingBrightnessDeInit,                //!< Сброс меню
    .OnButton = SettingBrightnessButtonsProcessing    //!< Обработка нажатий на кнопки в меню
};

//! \brief Получение адреса структуры указателей на функции
//!        для работы с меню настройки яркости светодиодов
//! \return Адрес структуры указателей на функции для работы
//!         с меню настройки яркости светодиодов
const AppScreen * AppSettingBrightness_GetSettingBrightnessStructPointer(void)
{
    return &settingBrightnessScreen;
}

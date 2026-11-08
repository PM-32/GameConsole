#include <stdint.h>

#include "AppSettingClick.h"
#include "ButtonsDriver.h"
#include "Lcd1602Driver.h"
#include "LedsMenuSettings.h"
#include "MenuWidget.h"
#include "Navigator.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню
typedef enum
{
    SETTING_CLICK_ITEM_SOUND_ON = 0,    //!< Звуковой сигнал при нажатии на кнопки включен
    SETTING_CLICK_ITEM_SOUND_OFF,       //!< Звуковой сигнал при нажатии на кнопки выключен
    SETTING_CLICK_ITEM_EXIT,            //!< Выход
    SETTING_CLICK_ITEMS_QUANTITY        //!< Количество пунктов меню
} SettingClickItems;

//! \brief Названия пунктов меню
static const char *settingClickItemsNames[SETTING_CLICK_ITEMS_QUANTITY] =
{
    "ВКЛ",
    "ВЫКЛ",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея

//! \brief Инициализация меню
//! \param[in] previousState - предыдущее состояние приложения
static void SettingClickInit(AppState previousState)
{
    isNeedDisplayRendering = 1;

    Navigator_Init(NAVIGATOR_SETTING_CLICK, SETTING_CLICK_ITEMS_QUANTITY);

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
static AppState SettingClickUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_SETTING_CLICK;
}

//! \brief Отрисовка меню
static void RenderSettingClick(void)
{
    // Получение индекса выбранного пункта меню
    int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTING_CLICK);

    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   SETTING_CLICK_ITEMS_QUANTITY, settingClickItemsNames);
}

//! \brief Сброс меню
static void SettingClickDeInit(void)
{
    // Пусто. Управлением LedsEffects занимается AppTask.
}

//! \brief Обработка нажатий на кнопки в меню
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState SettingClickButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_SETTING_CLICK;

    if (event != BUTTONS_DRIVER_EVENT_SHORT)
    {
        return nextState;
    }

    switch (button)
    {
        case UP_BUTTON:
        {
            // Переключение на предыдущий пункт меню

            Navigator_Up(NAVIGATOR_SETTING_CLICK);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            Navigator_Down(NAVIGATOR_SETTING_CLICK);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case ENTER_BUTTON:
        {
            // Выбор пункта (переход в следующее меню)

            SyncPeriphery_Click(EFFECT_OFF);

            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTING_CLICK);

            switch ((SettingClickItems)selectedItemIndex)
            {
                case SETTING_CLICK_ITEM_EXIT:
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
const AppScreen settingClickScreen =
{
    .Init = SettingClickInit,                    //!< Инициализация меню рекордов
    .Update = SettingClickUpdate,                //!< Обновление меню рекордов
    .Render = RenderSettingClick,                //!< Отрисовка меню рекордов
    .DeInit = SettingClickDeInit,                //!< Сброс меню рекордов
    .OnButton = SettingClickButtonsProcessing    //!< Обработка нажатий на кнопки в меню
};

//! \brief Получение адреса структуры указателей на функции
//!        для работы с меню настройки звука при нажатии на кнопки
//! \return Адрес структуры указателей на функции для работы
//!         с меню настройки звука при нажатии на кнопки
const AppScreen * AppSettingClick_GetSettingClickStructPointer(void)
{
    return &settingClickScreen;
}

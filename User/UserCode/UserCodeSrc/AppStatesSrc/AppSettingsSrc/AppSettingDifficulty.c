#include <stdint.h>

#include "AppSettingDifficulty.h"
#include "ButtonsDriver.h"
#include "Lcd1602Driver.h"
#include "LedsMenuSettings.h"
#include "MenuWidget.h"
#include "Navigator.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню
typedef enum
{
    SETTING_DIFFICULTY_ITEM_CONSTANT = 0,   //!< Постоянная сложность игр
    SETTING_DIFFICULTY_ITEM_DYNAMIC,        //!< Динамическая сложность игр
    SETTING_DIFFICULTY_ITEM_EXIT,           //!< Выход
    SETTING_DIFFICULTY_ITEMS_QUANTITY       //!< Количество пунктов меню
} SettingDiffcultyItems;

//! \brief Названия пунктов меню
static const char *settingDiffcultyItemsNames[SETTING_DIFFICULTY_ITEMS_QUANTITY] =
{
    "ПОСТОЯН.",
    "ДИНАМ.",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея

//! \brief Инициализация меню
//! \param[in] previousState - предыдущее состояние приложения
static void SettingDiffcultyInit(AppState previousState)
{
    isNeedDisplayRendering = 1;

    Navigator_Init(NAVIGATOR_SETTING_DIFFICULTY, SETTING_DIFFICULTY_ITEMS_QUANTITY);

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
static AppState SettingDiffcultyUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_SETTING_DIFFICULTY;
}

//! \brief Отрисовка меню
static void RenderSettingDiffculty(void)
{
    // Получение индекса выбранного пункта меню
    int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTING_DIFFICULTY);

    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   SETTING_DIFFICULTY_ITEMS_QUANTITY, settingDiffcultyItemsNames);
}

//! \brief Сброс меню
static void SettingDiffcultyDeInit(void)
{
    // Пусто. Управлением LedsEffects занимается AppTask.
}

//! \brief Обработка нажатий на кнопки в меню
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState SettingDiffcultyButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_SETTING_DIFFICULTY;

    if (event != BUTTONS_DRIVER_EVENT_SHORT)
    {
        return nextState;
    }

    switch (button)
    {
        case UP_BUTTON:
        {
            // Переключение на предыдущий пункт меню

            Navigator_Up(NAVIGATOR_SETTING_DIFFICULTY);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            Navigator_Down(NAVIGATOR_SETTING_DIFFICULTY);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case ENTER_BUTTON:
        {
            // Выбор пункта (переход в следующее меню)

            SyncPeriphery_Click(EFFECT_OFF);

            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_SETTING_DIFFICULTY);

            switch ((SettingDiffcultyItems)selectedItemIndex)
            {
                case SETTING_DIFFICULTY_ITEM_EXIT:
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
const AppScreen settingDiffcultyScreen =
{
    .Init = SettingDiffcultyInit,                    //!< Инициализация меню
    .Update = SettingDiffcultyUpdate,                //!< Обновление меню
    .Render = RenderSettingDiffculty,                //!< Отрисовка меню
    .DeInit = SettingDiffcultyDeInit,                //!< Сброс меню
    .OnButton = SettingDiffcultyButtonsProcessing    //!< Обработка нажатий на кнопки в меню
};

//! \brief Получение адреса структуры указателей на функции
//!        для работы с меню настройки сложности игр
//! \return Адрес структуры указателей на функции для работы
//!         с меню настройки сложности игр
const AppScreen * AppSettingDiffuculty_GetSettingDiffucultyStructPointer(void)
{
    return &settingDiffcultyScreen;
}

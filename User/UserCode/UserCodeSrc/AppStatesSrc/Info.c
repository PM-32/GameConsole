#include <stdint.h>

#include "ButtonsDriver.h"
#include "Info.h"
#include "Lcd1602Driver.h"
#include "LedsMenuSettings.h"
#include "MenuWidget.h"
#include "Navigator.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню инфо
typedef enum
{
    INFO_ITEM_AUTHOR = 0,   //!< Автор
    INFO_ITEM_VERSION,      //!< Версия ПО
    INFO_ITEM_EXIT,         //!< Выход
    INFO_ITEMS_QUANTITY     //!< Количество пунктов меню инфо
} InfoItems;

//! \brief Названия пунктов меню инфо
static const char *infoItemNames[INFO_ITEMS_QUANTITY] =
{
    "АВТОР:",
    "ВЕРСИЯ ПО:",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея

//! \brief Инициализация меню инфо
//! \param[in] previousState - предыдущее состояние приложения
static void InfoInit(AppState previousState)
{
    isNeedDisplayRendering = 1;

    // Инициализация навигатора под меню инфо
    Navigator_Init(NAVIGATOR_INFO, INFO_ITEMS_QUANTITY);

    MenuState menuState = AppTaskCommon_IsMenuState(previousState);

    if (NOT_MENU_STATE == menuState)
    {
        LedsMenuSettings_LedsEffectInMenuInit();
    }

    Lcd1602Driver_Clear();
}

//! \brief Обновление меню инфо
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState InfoUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_INFO;
}

//! \brief Отрисовка текущего состояния меню инфо на дисплее
static void RenderInfo(void)
{
    // Получение индекса выбранного пункта меню
    int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_INFO);

    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   INFO_ITEMS_QUANTITY, infoItemNames);
}

//! \brief Сброс меню инфо
static void InfoDeInit(void)
{
    // Пусто. Управлением LedsEffects занимается AppTask.
}

//! \brief Обработка нажатий на кнопку в меню инфо
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState InfoButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_INFO;

    if (event != BUTTONS_DRIVER_EVENT_SHORT)
    {
        return nextState;
    }

    switch (button)
    {
        case UP_BUTTON:
        {
            // Переключение на предыдущий пункт меню

            Navigator_Up(NAVIGATOR_INFO);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            Navigator_Down(NAVIGATOR_INFO);

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case ENTER_BUTTON:
        {
            // Выбор пункта (переход в следующее меню)

            SyncPeriphery_Click(EFFECT_OFF);

            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_INFO);

            switch ((InfoItems)selectedItemIndex)
            {
                case INFO_ITEM_EXIT:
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


//! \brief Структура из указателей на функции для работы с меню инфо
const AppScreen infoScreen =
{
    .Init = InfoInit,                   //!< Инициализация меню
    .Update = InfoUpdate,               //!< Обновление меню
    .Render = RenderInfo,               //!< Отрисовка меню
    .DeInit = InfoDeInit,               //!< Сброс меню
    .OnButton = InfoButtonsProcessing   //!< Обработка нажатий на кнопки в меню
};

//! \brief Получение адреса структуры
//!        указателей на функции для работы с меню инфо
//! \return Адрес структуры указателей на функции для работы с меню инфо
const AppScreen * Info_GetInfoStructPointer(void)
{
    return &infoScreen;
}

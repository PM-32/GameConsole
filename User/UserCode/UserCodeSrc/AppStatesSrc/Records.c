#include <stdint.h>

#include "ButtonsDriver.h"
#include "Lcd1602Driver.h"
#include "LedsEffects.h"
#include "MenuWidget.h"
#include "Records.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню рекордов
typedef enum
{
    RECORDS_ITEM_REPEAT = 0,    //!< Рекорд игры "Повтор"
    RECORDS_ITEM_FIREFLIES,     //!< Рекорд игры "Светляки"
    RECORDS_ITEM_MELODY,        //!< Рекорд игры "Мелодия"
    RECORDS_ITEM_INTERVAL,      //!< Рекорд игры "Интервал"
    RECORDS_ITEM_MEMORY,        //!< Рекорд игры "Память"
    RECORDS_ITEM_EXIT,          //!< Выход
    RECORDS_ITEMS_QUANTITY      //!< Количество пунктов меню рекордов
} RecordsItems;

static const char *recordsItemsNames[RECORDS_ITEMS_QUANTITY] =
{
    "ПОВТОР:",
    "СВЕТЛЯКИ:",
    "МЕЛОДИЯ:",
    "ИНТЕРВАЛ:",
    "ПАМЯТЬ:",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея
static int8_t selectedItemIndex = 0;        //!< Индекс выбранного пункта главного меню

//! \brief Инициализация меню рекордов
//! \param[in] previousState - предыдущее состояние приложения
static void RecordsMenuInit(AppState previousState)
{
    (void)previousState;

    isNeedDisplayRendering = 1;
    selectedItemIndex = 0;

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

//! \brief Обновление меню рекордов
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState RecordsMenuUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_RECORDS;
}

//! \brief Отрисовка меню рекордов
static void RenderRecordsMenu(void)
{
    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   RECORDS_ITEMS_QUANTITY, recordsItemsNames);
}

//! \brief Сброс меню рекордов
static void RecordsMenuDeInit(void)
{
    // Остановка световых эффектов
    LedsEffects_Stop();
}

//! \brief Обработка нажатий на кнопки в меню рекордов
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState RecordsMenuButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_RECORDS;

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
                selectedItemIndex = RECORDS_ITEMS_QUANTITY - 1;
            }

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            selectedItemIndex++;

            if (selectedItemIndex >= RECORDS_ITEMS_QUANTITY)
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

            switch ((RecordsItems)selectedItemIndex)
            {
                case RECORDS_ITEM_EXIT:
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

//! \brief Структура из указателей на функции для работы с меню
const AppScreen recordsMenuScreen =
{
    .Init = RecordsMenuInit,                    //!< Инициализация меню рекордов
    .Update = RecordsMenuUpdate,                //!< Обновление меню рекордов
    .Render = RenderRecordsMenu,                //!< Отрисовка меню рекордов
    .DeInit = RecordsMenuDeInit,                //!< Сброс меню рекордов
    .OnButton = RecordsMenuButtonsProcessing    //!< Обработка нажатий на кнопки в меню рекордов
};

//! \brief Получение адреса структуры
//!        указателей на функции для работы с рекордами
//! \return Адрес структуры указателей на функции для работы с рекордами
const AppScreen * Records_GetRecordsStructPointer(void)
{
    return &recordsMenuScreen;
}

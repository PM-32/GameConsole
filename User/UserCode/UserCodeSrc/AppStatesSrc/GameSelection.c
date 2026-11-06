#include <stdint.h>

#include "ButtonsDriver.h"
#include "GameSelection.h"
#include "Lcd1602Driver.h"
#include "LedsEffects.h"
#include "MenuWidget.h"
#include "SyncPeriphery.h"

//! \brief Пункты меню выбора игр
typedef enum
{
    GAME_SELECTION_ITEM_REPEAT = 0,     //!< Игра "Повтор"
    GAME_SELECTION_ITEM_FIREFLIES,      //!< Игра "Светляки"
    GAME_SELECTION_ITEM_MELODY,         //!< Игра "Мелодия"
    GAME_SELECTION_ITEM_INTERVAL,       //!< Игра "Интервал"
    GAME_SELECTION_ITEM_MEMORY,         //!< Игра "Память"
    GAME_SELECTION_ITEM_NOTES,          //!< Игра "Ноты"
    GAME_SELECTION_ITEM_EXIT,           //!< Выход
    GAME_SELECTION_ITEMS_QUANTITY       //!< Количество пунктов меню выбора игр
} GameSelectionItems;

//! \brief Названия пунктов меню выбора игр
static const char *gameSelectionItemNames[GAME_SELECTION_ITEMS_QUANTITY] =
{
    "ПОВТОР",
    "СВЕТЛЯКИ",
    "МЕЛОДИЯ",
    "ИНТЕРВАЛ",
    "ПАМЯТЬ",
    "НОТЫ",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея
static int8_t selectedItemIndex = 0;        //!< Индекс выбранного пункта меню выбора игр

//! \brief Инициализация меню выбора игр
//! \param[in] previousState - предыдущее состояние приложения
static void GameSelectionInit(AppState previousState)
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

//! \brief Обновление меню выбора игр
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState GameSelectionUpdate(uint32_t deltaMs)
{
    (void)deltaMs;

    return APP_STATE_GAME_SELECT;
}

//! \brief Отрисовка меню выбора игр
static void RenderGameSelection(void)
{
    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, selectedItemIndex,
                                                   GAME_SELECTION_ITEMS_QUANTITY, gameSelectionItemNames);
}

//! \brief Сброс меню выбора игр
static void GameSelectionDeInit(void)
{
    // Остановка световых эффектов
    LedsEffects_Stop();
}

//! \brief Обработка нажатий на кнопки в меню рекордов
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState GameSelectionButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_GAME_SELECT;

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
                selectedItemIndex = GAME_SELECTION_ITEMS_QUANTITY - 1;
            }

            SyncPeriphery_Click(EFFECT_OFF);

            isNeedDisplayRendering = 1;

            break;
        }

        case DOWN_BUTTON:
        {
            // Переключение на следующий пункт меню

            selectedItemIndex++;

            if (selectedItemIndex >= GAME_SELECTION_ITEMS_QUANTITY)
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

            switch ((GameSelectionItems)selectedItemIndex)
            {
                case GAME_SELECTION_ITEM_EXIT:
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
//!        функции для работы с меню выбора игр
const AppScreen gameSelectionScreen =
{
    .Init = GameSelectionInit,                   //!< Инициализация меню
    .Update = GameSelectionUpdate,               //!< Обновление меню
    .Render = RenderGameSelection,               //!< Отрисовка меню
    .DeInit = GameSelectionDeInit,               //!< Сброс меню
    .OnButton = GameSelectionButtonsProcessing   //!< Обработка нажатий на кнопки в меню
};

//! \brief Получение адреса структуры
//!        указателей на функции для работы с меню выбора игр
//! \return Адрес структуры указателей на функции для работы с меню выбора игр
const AppScreen * GameSelection_GetGameSelectionStructPointer(void)
{
    return &gameSelectionScreen;
}

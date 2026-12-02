#include <stdint.h>

#include "ButtonsDriver.h"
#include "LastGameState.h"
#include "Lcd1602Driver.h"
#include "LedsDriver.h"
#include "LedsEffects.h"
#include "LedsMenuSettings.h"
#include "MenuWidget.h"
#include "Navigator.h"
#include "Pause.h"
#include "SyncPeriphery.h"

//! \brief Параметры светового эффекта паузы
#define PAUSE_EFFECT_PERIOD_MS      1500u   //!< Период "дыхания" на паузе, мс
#define PAUSE_EFFECT_RED            0u      //!< Красная компонента цвета паузы
#define PAUSE_EFFECT_GREEN          128u    //!< Зелёная компонента цвета паузы
#define PAUSE_EFFECT_BLUE           255u    //!< Синяя компонента цвета паузы

//! \brief Пункты меню
typedef enum
{
    PAUSE_ITEM_GO = 0,      //!< Продолжение игры
    PAUSE_ITEM_EXIT,        //!< Выход в меню
    PAUSE_ITEMS_QUANTITY    //!< Количество пунктов меню
} PauseItems;

//! \brief Названия пунктов меню
static const char *pauseItemsNames[] =
{
    " ОСТАНОВКА",    // Заголовок (не входит в меню, пробелы для выравнивания)
    "ИДТИ",
    "ВЫХОД"
};

static uint8_t isNeedDisplayRendering = 0;  //!< Флаг необходимости отрисовки дисплея

//! \brief Инициализация меню
//! \param[in] previousState - предыдущее состояние приложения
static void PauseInit(AppState previousState)
{
    (void)previousState;

    isNeedDisplayRendering = 1;

    // Инициализация навигатора на 2 пункта
    Navigator_Init(NAVIGATOR_PAUSE, PAUSE_ITEMS_QUANTITY);

    // Запуск светового эффекта "дыхание" на паузе
    LedsEffectsParams params = { 0 };

    params.type       = LEDS_EFFECTS_PULSE;
    params.priority   = LEDS_EFFECTS_PRIORITY_NORMAL;
    params.colorMode  = LEDS_EFFECTS_COLOR_SOLID;
    params.red1       = PAUSE_EFFECT_RED;
    params.green1     = PAUSE_EFFECT_GREEN;
    params.blue1      = PAUSE_EFFECT_BLUE;
    params.durationMs = 0u;
    params.periodMs   = PAUSE_EFFECT_PERIOD_MS;
    params.count      = 0u;

    LedsEffects_Start(&params);
}

//! \brief Отрисовка меню
static void RenderPause(void)
{
    if (0 == isNeedDisplayRendering)
    {
        return;
    }

    // Получение индекса выбранного пункта меню
    int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_PAUSE);

    // Сдвиг курсора, чтобы курсор не попал на заголовок
    // (заголовок в составе меню, но его нельзя выбрать как пункт меню)
    int8_t widgetCursorIndex = selectedItemIndex + 1;

    // Фактическое количество пунктов меню
    uint8_t pauseItemsNamesQuantity = (uint8_t)(sizeof(pauseItemsNames) / sizeof(pauseItemsNames[0]));

    isNeedDisplayRendering = MenuWidget_RenderList(isNeedDisplayRendering, widgetCursorIndex,
                                                   pauseItemsNamesQuantity, pauseItemsNames);
}

//! \brief Сброс меню паузы
static void PauseDeInit(void)
{
    // Остановка эффекта "дыхания" и сброс LED
    LedsEffects_StopAll();

    LedsDriver_Clear();
    LedsDriver_Show();
}

//! \brief Обработка нажатий на кнопки в меню
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState PauseButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    AppState nextState = APP_STATE_PAUSE; // Остаемся на паузе по умолчанию

    if (event != BUTTONS_DRIVER_EVENT_SHORT)
    {
        return nextState;
    }

    switch (button)
    {
        case UP_BUTTON:
        {
            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_PAUSE);

            // Ограничитель меню на пункте ИДТИ
            if (selectedItemIndex > 0)
            {
                Navigator_Up(NAVIGATOR_PAUSE);

                SyncPeriphery_Click(EFFECT_OFF);

                isNeedDisplayRendering = 1;
            }

            break;
        }

        case DOWN_BUTTON:
        {
            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_PAUSE);

            // Ограничитель меню на пункте меню ВЫХОД
            if (selectedItemIndex < (PAUSE_ITEMS_QUANTITY - 1))
            {
                Navigator_Down(NAVIGATOR_PAUSE);

                SyncPeriphery_Click(EFFECT_OFF);

                isNeedDisplayRendering = 1;
            }

            break;
        }

        case ENTER_BUTTON:
        {
            SyncPeriphery_Click(EFFECT_OFF);

            // Получение индекса выбранного пункта меню
            int8_t selectedItemIndex = Navigator_GetSelectedIndex(NAVIGATOR_PAUSE);

            if (PAUSE_ITEM_GO == selectedItemIndex)
            {
                // Возвращение в последнюю запущенную игру
                nextState = LastGameState_GetLastGameState();
            }
            else if (PAUSE_ITEM_EXIT == selectedItemIndex)
            {
                // Возвращение в меню выбора игр
                nextState = APP_STATE_GAME_SELECT;
            }

            break;
        }

        case ESC_BUTTON:
        {
            SyncPeriphery_Click(EFFECT_OFF);

            // Возвращение в последнюю запущенную игру
            nextState = LastGameState_GetLastGameState();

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
const AppScreen pauseScreen =
{
    .Init = PauseInit,                  //!< Инициализация меню
    .Update = NULL,                     //!< Обновление меню
    .Render = RenderPause,              //!< Отрисовка меню
    .DeInit = PauseDeInit,              //!< Сброс меню
    .OnButton = PauseButtonsProcessing, //!< Обработка нажатий на кнопки в меню
    .ownsLeds = 0u                      //!< LED управляет AppTask (эффект "дыхания" тикается там)
};

//! \brief Получение адреса структуры указателей на функции
//!        для работы с меню паузы
//! \return Адрес структуры указателей на функции для работы
//!         с меню паузы
const AppScreen * Pause_GetPauseStructPointer(void)
{
    return &pauseScreen;
}

#include <stdint.h>

#include "Boot.h"
#include "Lcd1602Driver.h"
#include "LedsEffects.h"

#define GAME_CONSOLE_NAME       "WizardBoard"   //!< Название игровой консоли
#define BASE_NAME_POSITION      2               //!< Сдвиг от начала строки для выравнивания названия консоли по центру
#define BASE_LOADING_POSITION   4               //!< Сдвиг от начала строки для выравнивания надписи о загрузке по центру
#define BOOT_TIME_IN_MS         2000            //!< Время загрузки устройства, мс

static uint32_t bootCounterMs = 0;              //!< Счетчик для отсчета времени загрузки устройства

//! \brief Инициализация экрана загрузки
//! \param[in] previousState - предыдущее состояние приложения
static void BootInit(AppState previousState)
{
    (void)previousState;

    // Очистка экрана
    Lcd1602Driver_Clear();

    // Вывод текста на экране загрузки
    Lcd1602Driver_PrintAt(LCD1602_ROW_1, BASE_NAME_POSITION, GAME_CONSOLE_NAME);
    Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_2, BASE_LOADING_POSITION, "ПУСК...");

    // Настройка эффекта заполнения (PROGRESS)
    LedsEffectsParams params = { 0 };

    params.type       = LEDS_EFFECTS_PROGRESS;
    params.priority   = LEDS_EFFECTS_PRIORITY_HIGH;
    params.colorMode  = LEDS_EFFECTS_COLOR_SOLID;
    params.red1       = 0u;
    params.green1     = 255u;   // Зеленый цвет
    params.blue1      = 0u;
    params.durationMs = 1500u;  // 1.5 секунды на заполнение
    params.periodMs   = 0u;
    params.count      = 0u;

    LedsEffects_Start(&params);

    bootCounterMs = 0;
}

//! \brief Обновление экрана загрузки
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState BootUpdate(uint32_t deltaMs)
{
    // Увеличение счетчика для отсчета времени загрузки
    bootCounterMs += deltaMs;

    // Через BOOT_TIME_IN_MS мс переход в главное меню
    if (bootCounterMs >= BOOT_TIME_IN_MS)
    {
        return APP_STATE_MENU;
    }

    return APP_STATE_BOOT;
}

//! \brief Отрисовка экрана загрузки
static void BootRender(void)
{
    // Пусто. Вся логика в BootInit.
}

//! \brief Сброс экрана загрузки
static void BootDeInit(void)
{
    // Выключение светового эффекта светодиодов
    LedsEffects_Stop();
}

//! \brief Структура из указателей на функции для работы с экраном загрузки
const AppScreen bootScreen =
{
    .Init = BootInit,       // Инициализация экрана загрузки
    .Update = BootUpdate,   // Обновление экрана загрузки
    .Render = BootRender,   // Отрисовка экрана загрузки
    .DeInit = BootDeInit,   // Сброс экрана загрузки
    .OnButton = NULL        // При загрузке нажатия кнопок не обрабатываются
};

//! \brief Получение адреса структуры
//!        указателей на функции для работы с экрана загрузки
//! \return Адрес структуры указателей на функции для работы с экрана загрузки
const AppScreen * Boot_GetBootStructPointer(void)
{
    return &bootScreen;
}

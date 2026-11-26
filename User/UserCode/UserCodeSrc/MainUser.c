#include "FreeRTOS.h"
#include "task.h"

#include "AdcMeasurements.h"
#include "ButtonsDriver.h"
#include "BuzzersDriver.h"
#include "CommonFreeRTOS.h"
#include "DwtTimer.h"
#include "Hardware.h"
#include "InterruptsPriorities.h"
#include "Lcd1602Driver.h"
#include "LedsDriver.h"
#include "LedsEffects.h"
#include "MainUser.h"
#include "RandomGenerator.h"
#include "SyncPeriphery.h"
#include "UserTimer.h"

//! \brief Основная функция, задающая логику работы программы
void MainUser(void)
{
    // Установка приоритетов прерываний
    // для корректной работы FreeRTOS
    InterruptsPriorities_SetPriorities();

    // Запуск таймера для отсчета временных интервалов
    HAL_TIM_Base_Start_IT(&TIM_INTERVAL_HTIM);

    // Инициализизация драйвера светодиодов WS2812B
    LedsDriver_Init();

    // Инициализация модуля световых эффектов
    LedsEffects_Init();

    // Инициализация драйвера зуммеров
    BuzzersDriver_Init();

    // Инициализация драйвера кнопок
    ButtonsDriver_Init();

    // Инициализация модуля синхронных откликов
    SyncPeriphery_Init();

    // Инициализация DWT-таймера
    DwtTimer_Init();

    // Инициализация драйвера LCD1602
    if (LCD1602_OK != Lcd1602Driver_Init())
    {
        while (1)
        {
            // Критическая ошибка. Не удалось инициализировать LCD1602
        }
    }

    // Калибровка АЦП2
    HAL_ADCEx_Calibration_Start(&ADC_NOISE_SOURCE);

    // Однократное измерение шума на канале АЦП2
    uint16_t noiseValue = AdcMeasurements_NoiseMeasurement();

    // Формирование начального состояния
    // для работы генератора случайных чисел
    uint32_t initSeed = RandomGenerator_MakeSeed(noiseValue);

    // Инициализация генератора случайных чисел
    RandomGenerator_Init(initSeed);

    // Статус создания задач FreeRTOS
    BaseType_t taskCreationResult = CommonFreeRTOS_CreateTasks();

    // Если любая задача FreeRTOS не создана
    if (pdFALSE == taskCreationResult)
    {
        while (1)
        {
            // Критическая ошибка. Ошибка создания задач FreeRTOS
        }
    }

    // Запуск планировщика задач
    vTaskStartScheduler();
}

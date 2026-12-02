#include "stm32f1xx_hal.h"

#include "FreeRTOS.h"
#include "task.h"

#include "DwtTimer.h"
#include "RandomGenerator.h"

#define RANDOM_GENERATOR_DEFAULT_SEED        0x9E3779B9u    //!< Запасной seed на случай нуля
#define RANDOM_GENERATOR_WARMUP_ITERATIONS   4              //!< Число "прогревающих" итераций
#define RANDOM_GENERATOR_SHIFT_LEFT_13       13             //!< Первый сдвиг xorshift32
#define RANDOM_GENERATOR_SHIFT_RIGHT_17      17             //!< Второй сдвиг xorshift32
#define RANDOM_GENERATOR_SHIFT_LEFT_5        5              //!< Третий сдвиг xorshift32

#define RANDOM_GENERATOR_SEED_SHIFT_8        8              //!< Сдвиг DWT-энтропии в seed
#define RANDOM_GENERATOR_SEED_SHIFT_16       16             //!< Сдвиг тиков FreeRTOS в seed

static uint32_t randomGeneratorState = 0;    //!< Внутреннее состояние генератора

//! \brief  Один шаг xorshift32
//! \return Очередное 32-битное псевдослучайное число
//! \note   Состояние не должно быть равно 0 (иначе генератор "застрянет").
static uint32_t RandomGeneratorStep(void)
{
    uint32_t value = randomGeneratorState;

    value ^= value << RANDOM_GENERATOR_SHIFT_LEFT_13;
    value ^= value >> RANDOM_GENERATOR_SHIFT_RIGHT_17;
    value ^= value << RANDOM_GENERATOR_SHIFT_LEFT_5;

    randomGeneratorState = value;

    return value;
}

//! \brief     Сбор начального значения (seed) для генератора
//! \param[in] externalNoise - внешний шум (например, показание АЦП); 0, если шума нет
//! \return    Значение seed, гарантированно не равное 0
//! \note      Требует, чтобы счётчик DWT->CYCCNT был уже включён.
uint32_t RandomGenerator_MakeSeed(uint16_t externalNoise)
{
    // 1. Уникальный идентификатор кристалла (константа для платы)
    uint32_t uid = HAL_GetUIDw0() ^ HAL_GetUIDw1() ^ HAL_GetUIDw2();

    // 2. Счётчик тактов ядра DWT и тики FreeRTOS
    uint32_t cycles = DwtTimer_GetValue();
    uint32_t ticks = (uint32_t)xTaskGetTickCount();

    // 3. Адрес локальной переменной — "ASLR-подобный" шум стека
    uint32_t stackNoise = (uint32_t)(uintptr_t)&uid;

    // Смешиваем все источники энтропии, включая внешний шум
    uint32_t seed = uid ^ (cycles << RANDOM_GENERATOR_SEED_SHIFT_8) ^
                    (ticks << RANDOM_GENERATOR_SEED_SHIFT_16) ^
                    stackNoise ^
                    (uint32_t)externalNoise;

    // xorshift32 не переносит нулевого состояния
    if (0u == seed)
    {
        seed = RANDOM_GENERATOR_DEFAULT_SEED;
    }

    return seed;
}

//! \brief     Инициализация генератора
//! \param[in] seed - начальное значение (любое, кроме 0)
//! \note      Состояние хранится внутри модуля. При вызове из нескольких задач
//!            одновременно нужен внешний мьютекс.
void RandomGenerator_Init(uint32_t seed)
{
    // xorshift32 вырождается в ноль из состояния 0 — подменяем запасным seed
    if (0u == seed)
    {
        randomGeneratorState = RANDOM_GENERATOR_DEFAULT_SEED;
    }
    else
    {
        randomGeneratorState = seed;
    }

    // Прогреваем генератор: первые значения xorshift32 слабо зависят от seed
    for (uint8_t iteration = 0; iteration < RANDOM_GENERATOR_WARMUP_ITERATIONS; iteration++)
    {
        (void)RandomGeneratorStep();
    }
}

//! \brief  Получение очередного 32-битного псевдослучайного числа
//! \return Псевдослучайное число во всём диапазоне uint32_t
uint32_t RandomGenerator_GetUint32(void)
{
    return RandomGeneratorStep();
}

//! \brief     Получение целого числа в диапазоне [min, max] включительно
//! \param[in] min - нижняя граница диапазона
//! \param[in] max - верхняя граница диапазона
//! \return    Псевдослучайное число в диапазоне [min, max]
//! \note      Если min > max, границы меняются местами.
int32_t RandomGenerator_GetRange(int32_t min, int32_t max)
{
    // Меняем местами, если пользователь передал границы наоборот
    if (min > max)
    {
        int32_t temp = min;

        min = max;
        max = temp;
    }

    // Размер диапазона в беззнаковом типе — защита от переполнения
    uint32_t range = (uint32_t)max - (uint32_t)min + 1u;

    // Защита от переполнения: диапазон ровно 2^32
    if (0u == range)
    {
        return (int32_t)RandomGenerator_GetUint32();
    }

    // Случайное смещение внутри диапазона: 0..range-1
    uint32_t randomOffset = RandomGenerator_GetUint32() % range;

    // Прибавляем смещение к нижней границе, работая в беззнаковом типе
    uint32_t resultUnsigned = (uint32_t)min + randomOffset;

    // Приводим результат обратно к знаковому типу
    int32_t result = (int32_t)resultUnsigned;

    return result;
}

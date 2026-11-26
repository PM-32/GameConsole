#ifndef INC_RANDOM_GENERATOR_H_
#define INC_RANDOM_GENERATOR_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief     Сбор начального значения (seed) для генератора
//! \param[in] externalNoise - внешний шум (например, показание АЦП); 0, если шума нет
//! \return    Значение seed, гарантированно не равное 0
//! \note      Требует, чтобы счётчик DWT->CYCCNT был уже включён.
uint32_t RandomGenerator_MakeSeed(uint16_t externalNoise);

//! \brief     Инициализация генератора
//! \param[in] seed - начальное значение (любое, кроме 0)
//! \note      Состояние хранится внутри модуля. При вызове из нескольких задач
//!            одновременно нужен внешний мьютекс.
void RandomGenerator_Init(uint32_t seed);

//! \brief  Получение очередного 32-битного псевдослучайного числа
//! \return Псевдослучайное число во всём диапазоне uint32_t
uint32_t RandomGenerator_GetUint32(void);

//! \brief     Получение целого числа в диапазоне [min, max] включительно
//! \param[in] min - нижняя граница диапазона
//! \param[in] max - верхняя граница диапазона
//! \return    Псевдослучайное число в диапазоне [min, max]
//! \note      Если min > max, границы меняются местами.
int32_t RandomGenerator_GetRange(int32_t min, int32_t max);

#ifdef __cplusplus
}
#endif

#endif // INC_RANDOM_GENERATOR_H_

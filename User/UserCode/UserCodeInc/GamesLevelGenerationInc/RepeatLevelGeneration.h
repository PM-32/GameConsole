#ifndef INC_REPEAT_LEVEL_GENERATION_H_
#define INC_REPEAT_LEVEL_GENERATION_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Инициализация параметров для
//!        генерации последовательностей игры
void RepeatLevelGeneration_Init(void);

//! \brief Расчёт длины последовательности для уровня игры
//!        (динамическая сложность)
//! \param[in] levelNumber - номер уровня игры
//! \return Длина последовательности
uint8_t RepeatLevelGeneration_CalculateSequenceLength(uint8_t levelNumber);

//! \brief Генерация последовательности заданной длины
//! \param[in] sequenceLength - длина последовательности
//! \return Указатель на массив с последовательностью
uint8_t * RepeatLevelGeneration_GenerateLevel(uint8_t sequenceLength);

#ifdef __cplusplus
}
#endif

#endif // INC_REPEAT_LEVEL_GENERATION_H_

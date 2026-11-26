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

//! \brief Генерация последовательности для уровня игры "Повтор"
//! \param[in] levelNumber - номер уровня игры
//! \param[in,out] pSequenceLenght - указатель на переменную для хранения длины последовательности
//! \return Указатель на массив с последовательностью для уровня игры
uint8_t * RepeatLevelGeneration_GenerateLevel(uint8_t levelNumber, uint8_t *pSequenceLenght);

#ifdef __cplusplus
}
#endif

#endif // INC_REPEAT_LEVEL_GENERATION_H_

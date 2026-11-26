#include <string.h>

#include "GameGenerationCommon.h"
#include "LedsDriver.h"
#include "RandomGenerator.h"
#include "RepeatLevelGeneration.h"

#define LEVELS_FOR_DIFFICULTY_CHANGE_STEP   10  //!< Значение определяющее, сколько уровней подряд будет сохраняться текущая сложность игры
#define SEQUENCE_INCREASE_STEP              1   //!< Шаг увеличения последовательности при повышении уровня сложности
#define MIN_SEQUENCE_LENGHT                 1   //!< Минимальная длина последовательности игры
#define MAX_SEQUENCE_LENGHT (LEDS_QUANTITY + (SEQUENCE_INCREASE_STEP * DIFFICULTY_LEVELS_QUANTITY_MINUS_ONE))  //!< Максимальная длина последовательности игры

static uint8_t gameDifficultyLevelBoundary[DIFFICULTY_LEVELS_QUANTITY_MINUS_ONE] = { 0 };   //!< Границы переходов между уровнями сложности в уровнях
static uint8_t gameSequencySizeForDifficulties[DIFFICULTY_LEVELS_QUANTITY] = { 0 };         //!< Длины последовательностей для разных уровней сложности игры
static uint8_t gameSequence[MAX_SEQUENCE_LENGHT] = { 0 };                                   //!< Последовательность для текущего уровня игры

//! \brief Инициализация параметров для
//!        генерации последовательностей игры
void RepeatLevelGeneration_Init(void)
{
    gameSequencySizeForDifficulties[EASY_DIFFICULTY] = MIN_SEQUENCE_LENGHT;
    gameDifficultyLevelBoundary[EASY_DIFFICULTY] = LEDS_QUANTITY;

    for (uint8_t difficultyIndex = LOW_DIFFICULTY; difficultyIndex < DIFFICULTY_LEVELS_QUANTITY; difficultyIndex++)
    {
        gameSequencySizeForDifficulties[difficultyIndex] = LEDS_QUANTITY + (SEQUENCE_INCREASE_STEP * difficultyIndex);
    }

    for (uint8_t difficultyIndex = LOW_DIFFICULTY; difficultyIndex < DIFFICULTY_LEVELS_QUANTITY_MINUS_ONE; difficultyIndex++)
    {
        gameDifficultyLevelBoundary[difficultyIndex] = LEDS_QUANTITY + (LEVELS_FOR_DIFFICULTY_CHANGE_STEP * difficultyIndex);
    }
}

//! \brief Определение длины последовательности для уровня игры
//! \param[in] levelNumber - номер уровня игры
//! \return Длина последовательности для уровня игры
static uint8_t CalculateSequenceLenght(uint8_t levelNumber)
{
    // EASY: уровни 1..LEDS_QUANTITY, длина = номер уровня
    if (levelNumber <= gameDifficultyLevelBoundary[EASY_DIFFICULTY])
    {
        return levelNumber;
    }

    // LOW..HARD: gameDifficultyLevelBoundary[] хранит верхние границы
    for (uint8_t difficultyIndex = LOW_DIFFICULTY; difficultyIndex < DIFFICULTY_LEVELS_QUANTITY_MINUS_ONE; difficultyIndex++)
    {
        if (levelNumber <= gameDifficultyLevelBoundary[difficultyIndex])
        {
            return gameSequencySizeForDifficulties[difficultyIndex];
        }
    }

    // VERY_HARD и выше — максимальная длина
    return gameSequencySizeForDifficulties[DIFFICULTY_LEVELS_QUANTITY_MINUS_ONE];
}

//! \brief Генерация последовательности для уровня игры "Повтор"
//! \param[in] levelNumber - номер уровня игры
//! \param[in,out] pSequenceLenght - указатель на переменную для хранения длины последовательности
//! \return Указатель на массив с последовательностью для уровня игры
uint8_t * RepeatLevelGeneration_GenerateLevel(uint8_t levelNumber, uint8_t *pSequenceLenght)
{
    // Очистка последовательности для игры
    memset(gameSequence, 0, sizeof(gameSequence));

    // Определение длины последовательности для уровня игры
    uint8_t sequenceLenght = CalculateSequenceLenght(levelNumber);

    // Сохранение длины последовательности для игры
    *pSequenceLenght = sequenceLenght;

    for (uint8_t sequenceElementIndex = 0; sequenceElementIndex < sequenceLenght; sequenceElementIndex++)
    {
        // Генерация случайного числа в диапазоне от 0 до LEDS_QUANTITY - 1
        int32_t randomNumber = RandomGenerator_GetRange(0, LEDS_QUANTITY - 1);

        // Добавление числа в последовательность
        // (формирование последовательности)
        gameSequence[sequenceElementIndex] = (uint8_t)randomNumber;
    }

//    *pSequenceLenght = 1;
//
//    // Генерация случайного числа в диапазоне от 0 до LEDS_QUANTITY - 1
//    int32_t randomNumber = RandomGenerator_GetRange(0, LEDS_QUANTITY - 1);
//
//    // Добавление числа в последовательность
//    // (формирование последовательности)
//    gameSequence[0] = (uint8_t)randomNumber;

    return gameSequence;
}

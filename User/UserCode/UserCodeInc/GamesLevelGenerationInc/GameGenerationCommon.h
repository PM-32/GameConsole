#ifndef INC_GAME_GENERATION_COMMON_H_
#define INC_GAME_GENERATION_COMMON_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

#define MAX_GAME_LEVEL                          100         //!< Максимальный уровень игры
#define DIFFICULTY_LEVELS_QUANTITY_MINUS_ONE    (DIFFICULTY_LEVELS_QUANTITY - 1)    //!< Количество уровней сложности минус 1

//! \brief Уровень сложности игры
typedef enum
{
    EASY_DIFFICULTY = 0,        //!< Легкая сложность
    LOW_DIFFICULTY,             //!< Низкая сложность
    MEDIUM_DIFFICULTY,          //!< Средняя сложность
    HARD_DIFFICULTY,            //!< Высокая сложность
    VERY_HARD_DIFFICULTY,       //!< Очень высокая сложность
    DIFFICULTY_LEVELS_QUANTITY  //!< Количество уровней сложности
} DifficultyLevel;

#ifdef __cplusplus
}
#endif

#endif // INC_GAME_GENERATION_COMMON_H_

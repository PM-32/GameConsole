#ifndef INC_RESUME_GAME_H_
#define INC_RESUME_GAME_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Состояние обратного отсчета
typedef enum
{
    COUNTDOWN_ONE_SECOND = 1,   //!< Одна секунда
    COUNTDOWN_TWO_SECONDS,      //!< Две секунды
    COUNTDOWN_THREE_SECONDS     //!< Три секунды
} CoundownStatus;

//! \brief Отрисовка экрана перед возобновлением игры
//! \param[in] countdownInSeconds - секунды до возобновления игры (1-3)
void ResumeGame_RenderScreen(CoundownStatus countdownInSeconds);

#ifdef __cplusplus
}
#endif

#endif // INC_RESUME_GAME_H_

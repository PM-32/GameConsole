#ifndef INC_GAMES_COMPLETED_WIDGET_H_
#define INC_GAMES_COMPLETED_WIDGET_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Отрисовка экрана при прохождении всех уровней игры
//! \param[in] selectedItemIndex - выбранный пункт меню (0 или 1)
void GameCompletedWidget_RenderScreen(uint8_t selectedItemIndex);

#ifdef __cplusplus
}
#endif

#endif // INC_GAMES_COMPLETED_WIDGET_H_

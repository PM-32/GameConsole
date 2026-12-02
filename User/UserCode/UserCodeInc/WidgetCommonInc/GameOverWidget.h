#ifndef INC_GAME_OVER_WIDGET_H_
#define INC_GAME_OVER_WIDGET_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Отрисовка экрана при проигрыше в игре
//! \param[in] selectedItemIndex - выбранный пункт меню (0 или 1)
//! \param[in] level - уровень игры (1...MAX_LEVEL)
void GameOverWidget_RenderScreen(uint8_t selectedItemIndex, uint8_t level);

#ifdef __cplusplus
}
#endif

#endif // INC_GAME_OVER_WIDGET_H_

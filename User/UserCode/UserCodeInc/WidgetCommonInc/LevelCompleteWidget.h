#ifndef INC_LEVEL_COMPLETE_WIDGET_H_
#define INC_LEVEL_COMPLETE_WIDGET_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Отрисовка экрана при завершения уровня в игре
//! \param[in] nextLevel - номер следующего уровня игры
void LevelCompleteWidget_RenderScreen(uint8_t nextLevel);

#ifdef __cplusplus
}
#endif

#endif // INC_LEVEL_COMPLETE_WIDGET_H_

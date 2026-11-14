#include "Lcd1602Driver.h"
#include "LevelCompleteWidget.h"

//! \brief Пункты меню на экране
static const char *levelCompleteItemsNames[] =
{
    "МИССИЯ ВЫПОЛНЕНА",     // Заголовок (не входит в меню)
    "ОК"
};

//! \brief Отрисовка экрана при завершения уровня в игре
void LevelCompleteWidget_RenderScreen(void)
{
    Lcd1602Driver_Clear();

    Lcd1602Driver_RenderLine(LCD1602_ROW_1, levelCompleteItemsNames[0], NO_CURSOR_RENDER);
    Lcd1602Driver_RenderLine(LCD1602_ROW_2, levelCompleteItemsNames[1], CURSOR_RENDER);
}

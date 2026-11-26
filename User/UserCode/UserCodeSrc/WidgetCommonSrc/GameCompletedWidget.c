#include "GameCompletedWidget.h"
#include "Lcd1602Driver.h"

//! \brief Пункты меню на экранах
static const char *gameCompletedItemsNames[] =
{
    " ТЫ СПРАВИЛСЯ!!!",    // Заголовок (не входит в меню, пробелы для выравнивания)
    "РЕСТАРТ",
    "ВЫХОД"
};

//! \brief Отрисовка экрана при прохождении всех уровней игры
//! \param[in] selectedItemIndex - выбранный пункт меню (0 или 1)
void GameCompletedWidget_RenderScreen(uint8_t selectedItemIndex)
{
    Lcd1602Driver_Clear();

    if (0 == selectedItemIndex)
    {
        // Отрисовка экрана при выборе первого пункта меню

        Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_1, 0, gameCompletedItemsNames[0]);

        Lcd1602Driver_RenderLine(LCD1602_ROW_2, gameCompletedItemsNames[1], CURSOR_RENDER);
    }
    else if (1 == selectedItemIndex)
    {
        // Отрисовка экрана при выборе второго пункта меню

        Lcd1602Driver_RenderLine(LCD1602_ROW_1, gameCompletedItemsNames[2], CURSOR_RENDER);
        Lcd1602Driver_RenderLine(LCD1602_ROW_2, " ", NO_CURSOR_RENDER);
    }
}

#include "GameOverWidget.h"
#include "Lcd1602Driver.h"

//! \brief Пункты меню на экранах
static const char *gameOverItemsNames[] =
{
    "     ПРОВАЛ",    // Заголовок (не входит в меню, пробелы для выравнивания)
    "РЕСТАРТ",
    "ВЫХОД"
};

//! \brief Отрисовка экрана при проигрыше в игре
//! \param[in] selectedItemIndex - выбранный пункт меню (0 или 1)
void GameOverWidget_RenderScreen(uint8_t selectedItemIndex)
{
    Lcd1602Driver_Clear();

    if (0 == selectedItemIndex)
    {
        // Отрисовка экрана при выборе первого пункта меню

        Lcd1602Driver_RenderLine(LCD1602_ROW_1, gameOverItemsNames[0], NO_CURSOR_RENDER);
        Lcd1602Driver_RenderLine(LCD1602_ROW_2, gameOverItemsNames[1], CURSOR_RENDER);
    }
    else if (1 == selectedItemIndex)
    {
        // Отрисовка экрана при выборе второго пункта меню

        Lcd1602Driver_RenderLine(LCD1602_ROW_1, gameOverItemsNames[2], CURSOR_RENDER);
        Lcd1602Driver_RenderLine(LCD1602_ROW_2, " ", NO_CURSOR_RENDER);
    }
}

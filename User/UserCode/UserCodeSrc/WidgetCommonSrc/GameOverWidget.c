#include "GameOverWidget.h"
#include "Lcd1602Driver.h"

//! \brief Пункты меню на экранах
static const char *gameOverItemsNames[] =
{
    " ПРОВАЛ (УР.",    // Заголовок (не входит в меню, пробелы для выравнивания)
    "РЕСТАРТ",
    "ВЫХОД"
};

//! \brief Отрисовка экрана при проигрыше в игре
//! \param[in] selectedItemIndex - выбранный пункт меню (0 или 1)
//! \param[in] level - уровень игры (1...MAX_GAME_LEVEL)
void GameOverWidget_RenderScreen(uint8_t selectedItemIndex, uint8_t level)
{
    Lcd1602Driver_Clear();

    if (0 == selectedItemIndex)
    {
        // Отрисовка экрана при выборе первого пункта меню

        Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_1, 0, gameOverItemsNames[0]);

        // Размер строки "ПРОВАЛ..."
        const uint8_t sizeOfFail = Lcd1602Driver_GetDisplayLength(gameOverItemsNames[0]);

        // Вывод уровня игры, на котором завершилась игра

        Lcd1602Driver_SetCursor(LCD1602_ROW_1, sizeOfFail);
        Lcd1602Driver_PrintNumber((int32_t)level);

        // Определение количества символов,
        // необходимых для отрисовки номера уровня
        uint8_t shiftForLevel = 1;

        // Определение размера сдвига
        // в зависимости от уровня игры
        if ((level / 10) > 0)
        {
            if ((level / 100) > 0)
            {
                shiftForLevel = 3;
            }
            else
            {
                shiftForLevel = 2;
            }
        }
        else
        {
            shiftForLevel = 1;
        }

        Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_1, sizeOfFail + shiftForLevel, ")");
        Lcd1602Driver_RenderLine(LCD1602_ROW_2, gameOverItemsNames[1], CURSOR_RENDER);
    }
    else if (1 == selectedItemIndex)
    {
        // Отрисовка экрана при выборе второго пункта меню

        Lcd1602Driver_RenderLine(LCD1602_ROW_1, gameOverItemsNames[2], CURSOR_RENDER);
        Lcd1602Driver_RenderLine(LCD1602_ROW_2, " ", NO_CURSOR_RENDER);
    }
}

#include "Lcd1602Driver.h"
#include "LevelCompleteWidget.h"

//! \brief Пункты меню на экране
static const char *levelCompleteItemsNames[] =
{
    "МИССИЯ ВЫПОЛНЕНА",     // Заголовок (не входит в меню)
    "> ОК (УР."
};

//! \brief Отрисовка экрана при завершения уровня в игре
//! \param[in] nextLevel - номер следующего уровня игры
void LevelCompleteWidget_RenderScreen(uint8_t nextLevel)
{
    Lcd1602Driver_Clear();

    Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_1, 0, levelCompleteItemsNames[0]);
    Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_2, 0, levelCompleteItemsNames[1]);

    // Размер строки "ОК" с курсором
    const uint8_t sizeOfOk = Lcd1602Driver_GetDisplayLength(levelCompleteItemsNames[1]);

    Lcd1602Driver_SetCursor(LCD1602_ROW_2, sizeOfOk);
    Lcd1602Driver_PrintNumber((int32_t)nextLevel);

    // Определение количества символов,
    // необходимых для отрисовки номера уровня
    uint8_t shiftForLevel = 1;

    // Определение размера сдвига
    // в зависимости от уровня игры
    if ((nextLevel / 10) > 0)
    {
        if ((nextLevel / 100) > 0)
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

    Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_2, sizeOfOk + shiftForLevel, ")");
}

#include "Lcd1602Driver.h"
#include "ResumeGame.h"

//! \brief Текст для вывода обратного отсчета (строка 2)
static const char *countdownText[] =
{
    "    3",
    "    3, 2",
    "    3, 2, 1"
};

//! \brief Отрисовка экрана перед возобновлением игры
//! \param[in] countdownInSeconds - секунды до возобновления игры (1-3)
void ResumeGame_RenderScreen(CoundownStatus countdownInSeconds)
{
    Lcd1602Driver_Clear();

    Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_1, 0, "     СТАРТ:");

    if (COUNTDOWN_THREE_SECONDS == countdownInSeconds)
    {
        Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_2, 0, countdownText[0]);
    }
    else if (COUNTDOWN_TWO_SECONDS == countdownInSeconds)
    {
        Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_2, 0, countdownText[1]);
    }
    else if (COUNTDOWN_ONE_SECOND == countdownInSeconds)
    {
        Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_2, 0, countdownText[2]);
    }
}

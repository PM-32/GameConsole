#include "ActionCompletedWidget.h"
#include "Lcd1602Driver.h"

//! \brief Возможные пункты меню на экране
static const char *actionCompletedItemsNames[] =
{
    "   ВЫПОЛНЕНО",         // Заголовок (не входит в меню)
    "  НЕ ВЫПОЛНЕНО",       // Заголовок (не входит в меню)
    "ОК"
};

//! \brief Отрисовка экрана при успешном выполнении действия
//! \param[in] status - статус выполнения действия
void ActionCompletedWidget_RenderScreen(ActionCompletedStatus status)
{
    Lcd1602Driver_Clear();

    if (ACTION_COMPLETED_SUCCESS == status)
    {
        Lcd1602Driver_RenderLine(LCD1602_ROW_1, actionCompletedItemsNames[0], NO_CURSOR_RENDER);
    }
    else if (ACTION_COMPLETED_ERROR == status)
    {
        Lcd1602Driver_RenderLine(LCD1602_ROW_1, actionCompletedItemsNames[1], NO_CURSOR_RENDER);
    }

    Lcd1602Driver_RenderLine(LCD1602_ROW_2, actionCompletedItemsNames[2], CURSOR_RENDER);
}

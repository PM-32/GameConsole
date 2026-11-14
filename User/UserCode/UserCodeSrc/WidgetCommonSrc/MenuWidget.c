#include "Lcd1602Driver.h"
#include "MenuWidget.h"

//! \brief Отрисовка текущего меню приложения на дисплее LCD1602
//! \param[in] isNeedRenderDisplay - флаг необходимости отрисовки дисплея
//! \param[in] currentItemIndex - индекс выбранного пункта меню
//! \param[in] itemsQuantity - количество пунктов меню
//! \param[in] itemsNames - указатель на указатель массива строк с названиями пунктов меню
//! \return Состояние флага необходимости отрисовки дисплея
uint8_t MenuWidget_RenderList(uint8_t isNeedRenderDisplay, int8_t currentItemIndex,
                              uint8_t itemsQuantity, const char * const *pItemsNames)
{
    // Экран отрисовывается только при
    // изменениях (при нажатии на кнопки)
    if (0 == isNeedRenderDisplay)
    {
        return 0;
    }

    // Остаток от деления индекса выбранного
    // пункта меню на количество строк дисплея
    uint8_t currentItemIndexModRows = (uint8_t)(currentItemIndex % LCD1602_ROWS);

    // Определение индекса пункта меню, который
    // будет отрисован на верхней строке дисплея
    uint8_t topItemIndex = (uint8_t)(currentItemIndex - currentItemIndexModRows);

    // Если общее количество пунктов меню нечетное
    // и выбран последний пункт меню
    if (((itemsQuantity % LCD1602_ROWS) > 0) &&
        ((itemsQuantity - 1) == topItemIndex))
    {
        // Отрисовывается дополнительная пустая строка

        Lcd1602Driver_RenderLine(LCD1602_ROW_1, pItemsNames[topItemIndex], CURSOR_RENDER);
        Lcd1602Driver_RenderLine(LCD1602_ROW_2, " ", NO_CURSOR_RENDER);
    }
    else
    {
        if (LCD1602_ROW_1 == currentItemIndexModRows)
        {
            Lcd1602Driver_RenderLine(LCD1602_ROW_1, pItemsNames[topItemIndex], CURSOR_RENDER);
            Lcd1602Driver_RenderLine(LCD1602_ROW_2, pItemsNames[topItemIndex + 1], NO_CURSOR_RENDER);
        }
        else
        {
            Lcd1602Driver_RenderLine(LCD1602_ROW_1, pItemsNames[topItemIndex], NO_CURSOR_RENDER);
            Lcd1602Driver_RenderLine(LCD1602_ROW_2, pItemsNames[topItemIndex + 1], CURSOR_RENDER);
        }
    }

    return 0;
}

#ifndef INC_MENU_WIDGET_H_
#define INC_MENU_WIDGET_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Отрисовка текущего меню дисплея LCD1602
//! \param[in] isNeedRenderDisplay - флаг необходимости отрисовки дисплея
//! \param[in] currentItemIndex - индекс выбранного пункта меню
//! \param[in] itemsQuantity - количество пунктов меню
//! \param[in] itemsNames - указатель на указатель массива строк с названиями пунктов меню
//! \return Состояние флага необходимости отрисовки дисплея
uint8_t MenuWidget_RenderList(uint8_t isNeedRenderDisplay, int8_t currentItemIndex,
                              uint8_t itemsQuantity, const char * const *pItemsNames);

#ifdef __cplusplus
}
#endif

#endif // INC_MENU_WIDGET_H_

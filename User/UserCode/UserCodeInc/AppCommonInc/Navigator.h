#ifndef INC_NAVIGATOR_H_
#define INC_NAVIGATOR_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Инициализация навигатора
//! \param[in] itemsQuantity - количество пунктов в меню
void Navigator_Init(uint8_t itemsQuantity);

//! \brief Перемещение вверх по пунктам меню
void Navigator_Up(void);

//! \brief Перемещение вниз по пунктам меню
void Navigator_Down(void);

//! \brief Получение текущего индекса выбранного пункта
//! \return Индекс выбранного пункта меню
int8_t Navigator_GetSelectedIndex(void);

//! \brief Получение количества пунктов меню
//! \return Количество пунктов меню
uint8_t Navigator_GetItemsQuantity(void);

#ifdef __cplusplus
}
#endif

#endif // INC_NAVIGATOR_H_

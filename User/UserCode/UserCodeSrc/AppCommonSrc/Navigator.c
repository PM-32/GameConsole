#include "Navigator.h"

static int8_t  currentItemIndex = 0;    //!< Индекс текущего выбранного пункта меню
static uint8_t totalItems = 0;          //!< Общее количество пунктов меню

//! \brief Инициализация навигатора
//! \param[in] itemsQuantity - количество пунктов в меню
void Navigator_Init(uint8_t itemsQuantity)
{
    totalItems = itemsQuantity;

    currentItemIndex = 0;
}

//! \brief Перемещение вверх по пунктам меню
void Navigator_Up(void)
{
    if (0 == totalItems)
    {
        return;
    }

    currentItemIndex--;

    if (currentItemIndex < 0)
    {
        currentItemIndex = totalItems - 1;
    }
}

//! \brief Перемещение вниз по пунктам меню
void Navigator_Down(void)
{
    if (0 == totalItems)
    {
        return;
    }

    currentItemIndex++;

    if (currentItemIndex >= totalItems)
    {
        currentItemIndex = 0;
    }
}

//! \brief Получение текущего индекса выбранного пункта
//! \return Индекс выбранного пункта меню
int8_t Navigator_GetSelectedIndex(void)
{
    return currentItemIndex;
}

//! \brief Получение количества пунктов меню
//! \return Количество пунктов меню
uint8_t Navigator_GetItemsQuantity(void)
{
    return totalItems;
}

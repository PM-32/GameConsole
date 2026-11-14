#include "Navigator.h"

//! \brief Контекст одного навигатора
typedef struct
{
    int8_t  currentIndex;   //!< Текущий выбранный индекс
    uint8_t totalItems;     //!< Общее количество пунктов
} NavigatorContext;

//! Массив контекстов для всех навигаторов
static NavigatorContext navigators[NAVIGATOR_COUNT] = { 0 };

//! \brief Инициализация конкретного навигатора
//! \param[in] id - идентификатор навигатора
//! \param[in] itemsQuantity - количество пунктов в меню
void Navigator_Init(NavigatorId id, uint8_t itemsQuantity)
{
    if (id >= NAVIGATOR_COUNT)
    {
        return;
    }

    navigators[id].currentIndex = 0;
    navigators[id].totalItems   = itemsQuantity;
}

//! \brief Перемещение вверх (с зацикливанием)
//! \param[in] id - идентификатор навигатора
void Navigator_Up(NavigatorId id)
{
    if (id >= NAVIGATOR_COUNT)
    {
        return;
    }

    if (navigators[id].totalItems == 0u)
    {
        return;
    }

    navigators[id].currentIndex--;

    if (navigators[id].currentIndex < 0)
    {
        navigators[id].currentIndex = navigators[id].totalItems - 1;
    }
}

//! \brief Перемещение вниз (с зацикливанием)
//! \param[in] id - идентификатор навигатора
void Navigator_Down(NavigatorId id)
{
    if (id >= NAVIGATOR_COUNT)
    {
        return;
    }

    if (navigators[id].totalItems == 0u)
    {
        return;
    }

    navigators[id].currentIndex++;

    if (navigators[id].currentIndex >= navigators[id].totalItems)
    {
        navigators[id].currentIndex = 0;
    }
}

//! \brief Получение текущего индекса выбранного пункта
//! \param[in] id - идентификатор навигатора
//! \return Индекс (0 .. itemsQuantity - 1)
int8_t Navigator_GetSelectedIndex(NavigatorId id)
{
    if (id >= NAVIGATOR_COUNT)
    {
        return 0;
    }

    return navigators[id].currentIndex;
}

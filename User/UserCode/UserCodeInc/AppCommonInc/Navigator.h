#ifndef INC_NAVIGATOR_H_
#define INC_NAVIGATOR_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Идентификаторы навигаторов для разных меню
typedef enum
{
    NAVIGATOR_MAIN_MENU = 0,        //!< Главное меню
    NAVIGATOR_PAUSE,                //!< Пауза
    NAVIGATOR_GAME_SELECT,          //!< Меню выбора игр
    NAVIGATOR_SETTINGS,             //!< Меню параметров
    NAVIGATOR_RECORDS,              //!< Меню рекордов
    NAVIGATOR_SETTING_CLICK,        //!< Меню настройки клика
    NAVIGATOR_SETTING_BACKLIGHT,    //!< Меню настройки подсветки
    NAVIGATOR_SETTING_BRIGHTNESS,   //!< Меню настройки яркости
    NAVIGATOR_SETTING_DIFFICULTY,   //!< Меню настройки сложности игр
    NAVIGATOR_INFO,                 //!< Информация об устройстве
    NAVIGATOR_COUNT                 //!< Количество навигаторов (маркер)
} NavigatorId;

//! \brief Инициализация конкретного навигатора (сброс на первый пункт)
//! \param[in] id - идентификатор навигатора
//! \param[in] itemsQuantity - количество пунктов в меню
void Navigator_Init(NavigatorId id, uint8_t itemsQuantity);

//! \brief Перемещение вверх (с зацикливанием)
//! \param[in] id - идентификатор навигатора
void Navigator_Up(NavigatorId id);

//! \brief Перемещение вниз (с зацикливанием)
//! \param[in] id - идентификатор навигатора
void Navigator_Down(NavigatorId id);

//! \brief Получение текущего индекса выбранного пункта
//! \param[in] id - идентификатор навигатора
//! \return Индекс (0 .. itemsQuantity - 1)
int8_t Navigator_GetSelectedIndex(NavigatorId id);

#ifdef __cplusplus
}
#endif

#endif // INC_NAVIGATOR_H_

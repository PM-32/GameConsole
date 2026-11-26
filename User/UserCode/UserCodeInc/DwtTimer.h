#ifndef INC_DWT_TIMER_H_
#define INC_DWT_TIMER_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Инициализация DWT-таймера
void DwtTimer_Init(void);

//! \brief Получение значения счетчика DWT-таймера
//! \return Значение счетчика DWT-таймера
uint32_t DwtTimer_GetValue(void);

#ifdef __cplusplus
}
#endif

#endif // INC_DWT_TIMER_H_

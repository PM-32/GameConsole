#include "stm32f1xx_hal.h"

#include "DwtTimer.h"

//! \brief Инициализация DWT-таймера
void DwtTimer_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

//! \brief Получение значения счетчика DWT-таймера
//! \return Значение счетчика DWT-таймера
uint32_t DwtTimer_GetValue(void)
{
    uint32_t dwtCounter = DWT->CYCCNT;

    return dwtCounter;
}

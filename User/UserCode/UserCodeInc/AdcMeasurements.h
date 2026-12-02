#ifndef INC_ADC_MEASUREMENTS_H_
#define INC_ADC_MEASUREMENTS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Измерение шума
//! \return Результат измерения в отсчетах АЦП
uint16_t AdcMeasurements_NoiseMeasurement(void);

#ifdef __cplusplus
}
#endif

#endif // INC_ADC_MEASUREMENTS_H_

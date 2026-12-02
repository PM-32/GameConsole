#include "adc.h"

#include "AdcMeasurements.h"
#include "Hardware.h"

#define ADC_CONVERSION_TIMEOUT_IN_MS    10      //!< Таймаут выполнения преобразования АЦП, мс

//! \brief Измерение шума
//! \return Результат измерения в отсчетах АЦП
uint16_t AdcMeasurements_NoiseMeasurement(void)
{
    // Запуск АЦП
    HAL_ADC_Start(&ADC_NOISE_SOURCE);

    // Выполнение одного измерения АЦП
    HAL_StatusTypeDef status = HAL_ADC_PollForConversion(&ADC_NOISE_SOURCE, ADC_CONVERSION_TIMEOUT_IN_MS);

    // Измеренный шум в отсчетах АЦП
    uint16_t noiseAdcValue = 0;

    if (HAL_OK == status)
    {
        // Чтение результата преобразования
        noiseAdcValue = HAL_ADC_GetValue(&ADC_NOISE_SOURCE);
    }

    // Остановка АЦП
    HAL_ADC_Stop(&ADC_NOISE_SOURCE);

    return noiseAdcValue;
}

/**
 * @file bat.c
 * @brief Obsługa pomiaru napięcia baterii.
 */

#include "bat.h"
#define SQUARE(x) ((x) * (x))

static volatile uint16_t raw_bat;

/**
 * @brief Inicjalizuje pomiar napięcia baterii.
 */
void bat_measure_init(void)
{
  HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
  HAL_ADC_Start_DMA(&hadc1, (uint32_t *)&raw_bat, 1);
}

/**
 * @brief Zwraca poziom napięcia baterii w woltach.
 * @return Napięcie baterii [V]
 */
float bat_get_level(void)
{
  float voltage = 3.3f * raw_bat / 4096.0f;
  return voltage * 12.0f;
}
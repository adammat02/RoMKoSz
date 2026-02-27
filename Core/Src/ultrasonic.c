#include "ultrasonic.h"

// Struktura konfiguracji czujnika ultradźwiękowego
typedef struct
{
  TIM_HandleTypeDef *htim;
  uint32_t trigger_channel;
  uint32_t echo_start_channel;
  uint32_t echo_stop_channel;
  uint32_t echo_start_active_channel;
  uint32_t echo_stop_active_channel;
} UltrasonicConfig;

// Globalna konfiguracja czujnika
UltrasonicConfig ultrasonic_config = {
    .htim = &htim8,
    .trigger_channel = TIM_CHANNEL_3,
    .echo_start_channel = TIM_CHANNEL_1,
    .echo_stop_channel = TIM_CHANNEL_2,
    .echo_start_active_channel = HAL_TIM_ACTIVE_CHANNEL_1,
    .echo_stop_active_channel = HAL_TIM_ACTIVE_CHANNEL_2,
};

// Stała filtru dolnoprzepustowego (0 < ALPHA < 1)
#define ALPHA 1.0f

static uint32_t start, stop;
static float distance;
static float filtered_distance = 0.0f; // Dodano zmienną na przefiltrowaną odległość

/**
 * @brief Inicjalizuje czujnik ultradźwiękowy na podstawie globalnej konfiguracji.
 * Uruchamia PWM dla kanału wyzwalającego oraz przechwytywanie wejść dla kanałów echa.
 */
void Ultrasonic_Init()
{
  // Inicjalizacja czujnika ultradźwiękowego na podstawie konfiguracji
  __HAL_TIM_SetCompare(ultrasonic_config.htim, ultrasonic_config.trigger_channel, 1);
  HAL_TIM_PWM_Start(ultrasonic_config.htim, ultrasonic_config.trigger_channel);
  HAL_TIM_IC_Start_IT(ultrasonic_config.htim, ultrasonic_config.echo_start_channel);
  HAL_TIM_IC_Start_IT(ultrasonic_config.htim, ultrasonic_config.echo_stop_channel);
}

/**
 * @brief Obsługuje przerwanie przechwytywania dla czujnika ultradźwiękowego.
 * Zapisuje czas początkowy i końcowy sygnału echa, a następnie oblicza odległość.
 *
 * @param htim Wskaźnik do struktury obsługującej timer.
 */
void Ultrasonic_HandleCapture(TIM_HandleTypeDef *htim)
{
  if (htim == ultrasonic_config.htim)
  {
    if (htim->Channel == ultrasonic_config.echo_start_active_channel)
    {
      start = HAL_TIM_ReadCapturedValue(ultrasonic_config.htim, ultrasonic_config.echo_start_channel);
    }
    else if (htim->Channel == ultrasonic_config.echo_stop_active_channel)
    {
      stop = HAL_TIM_ReadCapturedValue(ultrasonic_config.htim, ultrasonic_config.echo_stop_channel);
      distance = (stop - start) / 5.8f;
      // Filtr dolnoprzepustowy
      filtered_distance = ALPHA * distance + (1.0f - ALPHA) * filtered_distance;
    }
  }
}

/**
 * @brief Zwraca ostatnio zmierzoną odległość w centymetrach. Maksymalna wartość to 50 cm.
 *
 * @return float Odległość w centymetrach.
 */
float Ultrasonic_GetDistance()
{
  float result = filtered_distance; // Zwracamy przefiltrowaną wartość
  if (result >= 50)
  {
    return 50.0;
  }
  else if (result <= 0)
  {
    return 0.0;
  }
  else
  {
    return result;
  }
}

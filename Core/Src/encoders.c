#include "encoders.h"

/**
 * @brief Inicjalizuje enkoder sprzętowy (TIM).
 *
 * @param encoder Wskaźnik na strukturę Encoder.
 * @param htim Wskaźnik na timer obsługujący enkoder.
 */
void Encoder_Init(Encoder *encoder, TIM_HandleTypeDef *htim)
{
  encoder->htim = htim;
  // Inicjalizacja enkodera
  HAL_TIM_Encoder_Start(htim, TIM_CHANNEL_ALL); // Poprawiono przekazywanie wskaźnika
  __HAL_TIM_SET_COUNTER(htim, 0);               // Reset licznika
  encoder->fullRotations = 0;                   // Inicjalizacja liczby pełnych obrotów
}

/**
 * @brief Pobiera aktualną wartość licznika enkodera sprzętowego.
 *
 * @param encoder Wskaźnik na strukturę Encoder.
 * @return int32_t Aktualna wartość licznika enkodera.
 */
int32_t Get_Encoder_Value(Encoder *encoder)
{
  return __HAL_TIM_GET_COUNTER(encoder->htim);
}

/**
 * @brief Oblicza liczbę pełnych obrotów na podstawie wartości enkodera sprzętowego.
 *
 * @param encoder Wskaźnik na strukturę Encoder.
 * @return float Liczba pełnych obrotów.
 */
float Get_Rotations(Encoder *encoder)
{
  int16_t currentValue = __HAL_TIM_GET_COUNTER(encoder->htim);

  // Sprawdzenie, czy nastąpiło przepełnienie
  if (currentValue >= 1940)
  {
    encoder->fullRotations++;
    __HAL_TIM_SET_COUNTER(encoder->htim, currentValue % 1940); // Reset licznika
  }
  else if (currentValue < 0) // Obsługa przepełnienia w dół (np. enkoder wsteczny)
  {
    encoder->fullRotations--;
    __HAL_TIM_SET_COUNTER(encoder->htim, 1940 + (currentValue % 1940)); // Reset licznika
  }

  return encoder->fullRotations + (__HAL_TIM_GET_COUNTER(encoder->htim) / 1945.0f);
}

/**
 * @brief Inicjalizuje enkoder GPIO.
 *
 * @param encoder Wskaźnik na strukturę GPIO_Encoder.
 * @param portA Port pierwszego pinu enkodera.
 * @param pinA Numer pierwszego pinu enkodera.
 * @param portB Port drugiego pinu enkodera.
 * @param pinB Numer drugiego pinu enkodera.
 */
void GPIO_Encoder_Init(GPIO_Encoder *encoder, GPIO_TypeDef *portA, uint16_t pinA, GPIO_TypeDef *portB, uint16_t pinB)
{
  encoder->portA = portA;
  encoder->pinA = pinA;
  encoder->portB = portB;
  encoder->pinB = pinB;
  encoder->position = 0;
  encoder->fullRotations = 0;
}

/**
 * @brief Aktualizuje pozycję enkodera GPIO na podstawie stanu pinów.
 *
 * @param encoder Wskaźnik na strukturę GPIO_Encoder.
 */
void GPIO_Encoder_Update(GPIO_Encoder *encoder)
{
  uint8_t stateA = (encoder->portA->IDR & encoder->pinA) ? 1 : 0;
  uint8_t stateB = (encoder->portB->IDR & encoder->pinB) ? 1 : 0;

  if (stateA && !stateB)
  {
    encoder->position++;
  }
  else if (!stateA && stateB)
  {
    encoder->position--;
  }
}

/**
 * @brief Obsługuje przerwania GPIO dla enkoderów.
 *
 * @param GPIO_Pin Numer pinu, który wywołał przerwanie.
 */
void GPIO_Encoder_Callback(GPIO_Encoder *encoder, uint16_t GPIO_Pin)
{
  if (GPIO_Pin == encoder->pinA || GPIO_Pin == encoder->pinB)
  {
    GPIO_Encoder_Update(encoder); // Aktualizacja pozycji enkodera
  }
}

/**
 * @brief Oblicza liczbę pełnych obrotów na podstawie pozycji enkodera GPIO.
 *
 * @param encoder Wskaźnik na strukturę GPIO_Encoder.
 * @return float Liczba pełnych obrotów.
 */
float Get_Rotations_GPIO(GPIO_Encoder *encoder)
{
  int16_t currentPosition = encoder->position;

  // Oblicz ile pełnych obrotów zostało przekroczonych
  int16_t full = currentPosition / 970;
  encoder->fullRotations += full;
  encoder->position = currentPosition % 970;

  // Obsługa ujemnych pozycji (np. -1 % 970 = -1, więc dodaj 970)
  if (encoder->position < 0) {
    encoder->position += 970;
    encoder->fullRotations--;
  }

  return encoder->fullRotations + (encoder->position / 970.0f);
}
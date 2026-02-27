#ifndef ENCODERS_H
#define ENCODERS_H

#include "main.h"
#include "tim.h"

/**
 * @brief Struktura reprezentująca enkoder sprzętowy (TIM).
 */
typedef struct
{
  TIM_HandleTypeDef *htim; ///< Wskaźnik na timer obsługujący enkoder.
  int16_t fullRotations; ///< Liczba pełnych obrotów.
} Encoder;

/**
 * @brief Struktura reprezentująca enkoder obsługiwany przez GPIO.
 */
typedef struct
{
  GPIO_TypeDef *portA; ///< Port pierwszego pinu enkodera.
  uint16_t pinA;       ///< Pin A enkodera.
  GPIO_TypeDef *portB; ///< Port drugiego pinu enkodera.
  uint16_t pinB;       ///< Pin B enkodera.
  int16_t position;    ///< Aktualna pozycja enkodera.
  int16_t fullRotations; ///< Liczba pełnych obrotów.
} GPIO_Encoder;

/**
 * @brief Inicjalizuje enkoder sprzętowy (TIM).
 *
 * @param encoder Wskaźnik na strukturę Encoder.
 * @param htim Wskaźnik na timer obsługujący enkoder.
 */
void Encoder_Init(Encoder *encoder, TIM_HandleTypeDef *htim);

/**
 * @brief Pobiera aktualną wartość licznika enkodera sprzętowego.
 *
 * @param encoder Wskaźnik na strukturę Encoder.
 * @return int32_t Aktualna wartość licznika enkodera.
 */
int32_t Get_Encoder_Value(Encoder *encoder);

/**
 * @brief Oblicza liczbę pełnych obrotów na podstawie wartości enkodera sprzętowego.
 *
 * @param encoder Wskaźnik na strukturę Encoder.
 * @return float Liczba pełnych obrotów.
 */
float Get_Rotations(Encoder *encoder);

/**
 * @brief Inicjalizuje enkoder GPIO.
 *
 * @param encoder Wskaźnik na strukturę GPIO_Encoder.
 * @param portA Port pierwszego pinu enkodera.
 * @param pinA Numer pierwszego pinu enkodera.
 * @param portB Port drugiego pinu enkodera.
 * @param pinB Numer drugiego pinu enkodera.
 */
void GPIO_Encoder_Init(GPIO_Encoder *encoder, GPIO_TypeDef *portA, uint16_t pinA, GPIO_TypeDef *portB, uint16_t pinB);

/**
 * @brief Aktualizuje pozycję enkodera GPIO na podstawie stanu pinów.
 *
 * @param encoder Wskaźnik na strukturę GPIO_Encoder.
 */
void GPIO_Encoder_Update(GPIO_Encoder *encoder);

/**
 * @brief Obsługuje przerwania GPIO dla enkoderów.
 *
 * @param GPIO_Pin Numer pinu, który wywołał przerwanie.
 */
void GPIO_Encoder_Callback(GPIO_Encoder *encoder, uint16_t GPIO_Pin);

/**
 * @brief Oblicza liczbę pełnych obrotów na podstawie pozycji enkodera GPIO.
 *
 * @param encoder Wskaźnik na strukturę GPIO_Encoder.
 * @return float Liczba pełnych obrotów.
 */
float Get_Rotations_GPIO(GPIO_Encoder *encoder);

#endif // ENCODERS_H
#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "tim.h"

/**
 * @brief Inicjalizuje czujnik ultradźwiękowy.
 */
void Ultrasonic_Init();

/**
 * @brief Obsługuje przerwanie przechwytywania dla czujnika ultradźwiękowego.
 *
 * @param htim Wskaźnik do struktury obsługującej timer.
 */
void Ultrasonic_HandleCapture(TIM_HandleTypeDef *htim);

/**
 * @brief Zwraca ostatnio zmierzoną odległość w centymetrach.
 *
 * @return float Odległość w centymetrach.
 */
float Ultrasonic_GetDistance();

#endif // ULTRASONIC_H

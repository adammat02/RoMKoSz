/**
 * @file bat.h
 * @brief Deklaracje funkcji do obsługi pomiaru napięcia baterii.
 */

#ifndef BAT_H
#define BAT_H

#include "adc.h"

/**
 * @brief Inicjalizuje pomiar napięcia baterii.
 */
void bat_measure_init(void);

/**
 * @brief Zwraca poziom napięcia baterii w woltach.
 * @return Napięcie baterii [V]
 */
float bat_get_level(void);

#endif
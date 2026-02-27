/*
 * lis3mdl.h
 *
 *  Created on: Apr 25, 2025
 *      Author: aveng
 *
 *  Opis:
 *  Ten plik nagłówkowy definiuje rejestry czujnika LIS3MDL oraz deklaruje funkcje
 *  do jego obsługi. Funkcje umożliwiają inicjalizację czujnika oraz odczyt danych
 *  z magnetometru.
 */

#ifndef INC_LIS3MDL_H_
#define INC_LIS3MDL_H_

#include "stm32l4xx.h"

// Adresy rejestrów czujnika LIS3MDL
#define LIS3MDL_ADDR 0x38       // Adres urządzenia
#define LIS3MDL_WHO_AM_I 0x0F   // Rejestr identyfikacji urządzenia
#define LIS3MDL_CTRL_REG1 0x20  // Rejestr sterujący 1
#define LIS3MDL_CTRL_REG2 0x21  // Rejestr sterujący 2
#define LIS3MDL_CTRL_REG3 0x22  // Rejestr sterujący 3
#define LIS3MDL_CTRL_REG4 0x23  // Rejestr sterujący 4
#define LIS3MDL_CTRL_REG5 0x24  // Rejestr sterujący 5
#define LIS3MDL_STATUS_REG 0x27 // Rejestr statusu
#define LIS3MDL_OUT_X_L 0x28    // Rejestr wyjściowy osi X (niski bajt)
#define LIS3MDL_OUT_X_H 0x29    // Rejestr wyjściowy osi X (wysoki bajt)
#define LIS3MDL_OUT_Y_L 0x2A    // Rejestr wyjściowy osi Y (niski bajt)
#define LIS3MDL_OUT_Y_H 0x2B    // Rejestr wyjściowy osi Y (wysoki bajt)
#define LIS3MDL_OUT_Z_L 0x2C    // Rejestr wyjściowy osi Z (niski bajt)
#define LIS3MDL_OUT_Z_H 0x2D    // Rejestr wyjściowy osi Z (wysoki bajt)
#define LIS3MDL_TEMP_OUT_L 0x2E // Rejestr wyjściowy temperatury (niski bajt)
#define LIS3MDL_TEMP_OUT_H 0x2F // Rejestr wyjściowy temperatury (wysoki bajt)
#define LIS3MDL_INT_CFG 0x30    // Konfiguracja przerwań
#define LIS3MDL_INT_SRC 0x31    // Źródło przerwań
#define LIS3MDL_INT_THS_L 0x32  // Próg przerwań (niski bajt)
#define LIS3MDL_INT_THS_H 0x33  // Próg przerwań (wysoki bajt)

#define TIMEOUT 100 // Timeout dla operacji I2C

/*
 * lis3mdl_init
 * ------------
 * Inicjalizuje czujnik LIS3MDL, ustawiając odpowiednie rejestry.
 *
 * Parametry:
 * - hi2c: wskaźnik na uchwyt I2C.
 *
 * Zwraca:
 * - HAL_OK: jeśli inicjalizacja zakończyła się sukcesem.
 * - HAL_ERROR: jeśli wystąpił błąd podczas inicjalizacji.
 */
HAL_StatusTypeDef lis3mdl_init(I2C_HandleTypeDef *hi2c);

/*
 * lis3mdl_read_mag
 * -----------------
 * Odczytuje dane z magnetometru i przelicza je na jednostki fizyczne (gauss).
 *
 * Parametry:
 * - x, y, z: wskaźniki na zmienne, w których zostaną zapisane dane.
 *
 * Uwagi:
 * - Funkcja wykorzystuje skalę 6842.0 do przeliczenia wartości surowych na gaussy.
 * - W przypadku błędów komunikacji wywoływana jest funkcja Error_Handler().
 */
void lis3mdl_read_mag(float *x, float *y, float *z);

#endif /* INC_LIS3MDL_H_ */

/*
 * lsm6ds3tr.h
 *
 *  Created on: Apr 25, 2025
 *      Author: aveng
 *
 *  Opis:
 *  Ten plik nagłówkowy definiuje rejestry czujnika LSM6DS3TR oraz deklaruje funkcje
 *  do jego obsługi. Funkcje umożliwiają inicjalizację czujnika, odczyt danych
 *  z akcelerometru i żyroskopu oraz ich kalibrację.
 */

#ifndef INC_LSM6DS3TR_H_
#define INC_LSM6DS3TR_H_

#include "stm32l4xx.h"

// Adresy rejestrów czujnika LSM6DS3TR
#define LSM6DS3TR_ADDR 0xD4      // Adres urządzenia
#define LSM6DS3TR_WHO_AM_I 0x0F  // Rejestr identyfikacji urządzenia
#define LSM6DS3TR_CTRL1_XL 0x10  // Rejestr sterujący akcelerometrem
#define LSM6DS3TR_CTRL2_G 0x11   // Rejestr sterujący żyroskopem
#define LSM6DS3TR_CTRL6_C 0x15   // Rejestr konfiguracji LPF1
#define LSM6DS3TR_OUTX_L_XL 0x28 // Rejestr wyjściowy osi X akcelerometru (niski bajt)
#define LSM6DS3TR_OUTX_H_XL 0x29 // Rejestr wyjściowy osi X akcelerometru (wysoki bajt)
#define LSM6DS3TR_OUTY_L_XL 0x2A // Rejestr wyjściowy osi Y akcelerometru (niski bajt)
#define LSM6DS3TR_OUTY_H_XL 0x2B // Rejestr wyjściowy osi Y akcelerometru (wysoki bajt)
#define LSM6DS3TR_OUTZ_L_XL 0x2C // Rejestr wyjściowy osi Z akcelerometru (niski bajt)
#define LSM6DS3TR_OUTZ_H_XL 0x2D // Rejestr wyjściowy osi Z akcelerometru (wysoki bajt)
#define LSM6DS3TR_OUTX_L_G 0x22  // Rejestr wyjściowy osi X żyroskopu (niski bajt)
#define LSM6DS3TR_OUTX_H_G 0x23  // Rejestr wyjściowy osi X żyroskopu (wysoki bajt)
#define LSM6DS3TR_OUTY_L_G 0x24  // Rejestr wyjściowy osi Y żyroskopu (niski bajt)
#define LSM6DS3TR_OUTY_H_G 0x25  // Rejestr wyjściowy osi Y żyroskopu (wysoki bajt)
#define LSM6DS3TR_OUTZ_L_G 0x26  // Rejestr wyjściowy osi Z żyroskopu (niski bajt)
#define LSM6DS3TR_OUTZ_H_G 0x27  // Rejestr wyjściowy osi Z żyroskopu (wysoki bajt)

#define TIMEOUT 100  // Timeout dla operacji I2C
#define SAMPLES 1000 // Liczba próbek do kalibracji

/*
 * lsm6ds3tr_init
 * --------------
 * Inicjalizuje czujnik LSM6DS3TR, ustawiając odpowiednie rejestry.
 *
 * Parametry:
 * - hi2c: wskaźnik na uchwyt I2C.
 *
 * Zwraca:
 * - HAL_OK: jeśli inicjalizacja zakończyła się sukcesem.
 * - HAL_ERROR: jeśli wystąpił błąd podczas inicjalizacji.
 */
HAL_StatusTypeDef lsm6ds3tr_init(I2C_HandleTypeDef *hi2c);

/*
 * lsm6ds3tr_read_ac
 * -----------------
 * Odczytuje dane z akcelerometru i przelicza je na jednostki fizyczne (g).
 *
 * Parametry:
 * - x, y, z: wskaźniki na zmienne, w których zostaną zapisane dane.
 */
void lsm6ds3tr_read_ac(float *x, float *y, float *z);

/*
 * lsm6ds3tr_read_gy
 * -----------------
 * Odczytuje dane z żyroskopu i przelicza je na jednostki fizyczne (dps).
 *
 * Parametry:
 * - x, y, z: wskaźniki na zmienne, w których zostaną zapisane dane.
 */
void lsm6ds3tr_read_gy(float *x, float *y, float *z);

/*
 * lsm6ds3tr_ac_calibrate
 * ----------------------
 * Kalibruje akcelerometr, obliczając offsety na podstawie średnich wartości
 * z wielu próbek.
 */
void lsm6ds3tr_ac_calibrate(void);

/*
 * lsm6ds3tr_gy_calibrate
 * ----------------------
 * Kalibruje żyroskop, obliczając offsety na podstawie średnich wartości
 * z wielu próbek.
 */
void lsm6ds3tr_gy_calibrate(void);

#endif /* INC_LSM6DS3TR_H_ */

/*
 * lis3mdl.c
 *
 *  Created on: Apr 25, 2025
 *      Author: aveng
 *
 *  Opis:
 *  Ten plik zawiera implementację funkcji obsługujących czujnik LIS3MDL.
 *  Funkcje umożliwiają inicjalizację czujnika oraz odczyt danych z magnetometru.
 */

#include "lis3mdl.h"
#include "i2c.h"

static I2C_HandleTypeDef i2c;

static uint8_t lis_read_reg(uint8_t reg)
{
	uint8_t value = 0;
	HAL_I2C_Mem_Read(&i2c, LIS3MDL_ADDR, reg, 1, &value, sizeof(value), TIMEOUT);

	return value;
}

static void lis_write_reg(uint8_t reg, uint8_t value)
{
	HAL_I2C_Mem_Write(&i2c, LIS3MDL_ADDR, reg, 1, &value, sizeof(value), TIMEOUT);
}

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
HAL_StatusTypeDef lis3mdl_init(I2C_HandleTypeDef *hi2c)
{
	i2c = *hi2c;
	if (lis_read_reg(LIS3MDL_WHO_AM_I) != 0x3D)
	{
		return HAL_ERROR;
	}
	lis_write_reg(LIS3MDL_CTRL_REG1, 0x7C); // 80Hz, UHP mode
	lis_write_reg(LIS3MDL_CTRL_REG2, 0x00); // 4 gauss
	lis_write_reg(LIS3MDL_CTRL_REG3, 0x00); // continuous mode
	lis_write_reg(LIS3MDL_CTRL_REG4, 0x0C); // Z axis UHP mode
	return HAL_OK;
}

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
void lis3mdl_read_mag(float *x, float *y, float *z)
{
	int16_t xmag;
	int16_t ymag;
	int16_t zmag;

	float scale = 6842.0;

	if (HAL_I2C_Mem_Read(&i2c, LIS3MDL_ADDR, LIS3MDL_OUT_X_L | 0x80, 1, (uint8_t *)&xmag, sizeof(xmag), TIMEOUT) != HAL_OK)
	{
		Error_Handler();
	}
	if (HAL_I2C_Mem_Read(&i2c, LIS3MDL_ADDR, LIS3MDL_OUT_Y_L | 0x80, 1, (uint8_t *)&ymag, sizeof(xmag), TIMEOUT) != HAL_OK)
	{
		Error_Handler();
	}
	if (HAL_I2C_Mem_Read(&i2c, LIS3MDL_ADDR, LIS3MDL_OUT_Z_L | 0x80, 1, (uint8_t *)&zmag, sizeof(zmag), TIMEOUT) != HAL_OK)
	{
		Error_Handler();
	}

	*x = xmag / scale;
	*y = ymag / scale;
	*z = zmag / scale;
}

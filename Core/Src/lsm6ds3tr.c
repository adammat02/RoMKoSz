/*
 * lsm6ds3tr.c
 *
 *  Created on: Apr 25, 2025
 *      Author: aveng
 *
 *  Opis:
 *  Ten plik zawiera implementację funkcji obsługujących czujnik LSM6DS3TR.
 *  Funkcje umożliwiają inicjalizację czujnika, odczyt danych z akcelerometru
 *  i żyroskopu, a także kalibrację tych sensorów.
 */
#include "lsm6ds3tr.h"
#include "i2c.h"

static I2C_HandleTypeDef i2c;

float ax_offset;
float ay_offset;
float az_offset;

float gx_offset;
float gy_offset;
float gz_offset;

static uint8_t lsm_read_reg(uint8_t reg)
{
	uint8_t value = 0;
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, reg, 1, &value, sizeof(value), TIMEOUT);

	return value;
}

static void lsm_write_reg(uint8_t reg, uint8_t value)
{
	HAL_I2C_Mem_Write(&i2c, LSM6DS3TR_ADDR, reg, 1, &value, sizeof(value), TIMEOUT);
}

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
HAL_StatusTypeDef lsm6ds3tr_init(I2C_HandleTypeDef *hi2c)
{
	i2c = *hi2c;
	ax_offset = 0;
	ay_offset = 0;
	az_offset = 0;
	gx_offset = 0;
	gy_offset = 0;
	gz_offset = 0;

	if (lsm_read_reg(LSM6DS3TR_WHO_AM_I) != 0x6A)
	{
		return HAL_ERROR;
	}
	lsm_write_reg(LSM6DS3TR_CTRL1_XL, 0x40); // 0x40 = 104Hz, 2g
	lsm_write_reg(LSM6DS3TR_CTRL2_G, 0x40);	 // 0x40 = 104Hz, 250dps

	// Ustawienie LPF1 na żyroskopie
	uint8_t reg;
	reg = lsm_read_reg(LSM6DS3TR_CTRL6_C);
	reg &= ~(0x03); // wyczyść FTYPE
	reg |= (0x02);	// ustaw FTYPE = 10
	lsm_write_reg(LSM6DS3TR_CTRL6_C, reg);

	return HAL_OK;
}

/*
 * lsm6ds3tr_read_ac
 * -----------------
 * Odczytuje dane z akcelerometru i przelicza je na jednostki fizyczne (g).
 *
 * Parametry:
 * - x, y, z: wskaźniki na zmienne, w których zostaną zapisane dane.
 */
void lsm6ds3tr_read_ac(float *x, float *y, float *z)
{
	int16_t xac;
	int16_t yac;
	int16_t zac;

	uint8_t h;
	uint8_t l;
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTX_L_XL, 1, (uint8_t *)&l, sizeof(l), TIMEOUT);
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTX_H_XL, 1, (uint8_t *)&h, sizeof(h), TIMEOUT);
	xac = (int16_t)((h << 8) | l);

	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTY_L_XL, 1, (uint8_t *)&l, sizeof(l), TIMEOUT);
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTY_H_XL, 1, (uint8_t *)&h, sizeof(h), TIMEOUT);
	yac = (int16_t)((h << 8) | l);

	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTZ_L_XL, 1, (uint8_t *)&l, sizeof(l), TIMEOUT);
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTZ_H_XL, 1, (uint8_t *)&h, sizeof(h), TIMEOUT);
	zac = (int16_t)((h << 8) | l);

	*x = -xac * 0.061f / 1000.0f + ax_offset;
	*y = -yac * 0.061f / 1000.0f + ay_offset;
	*z = -zac * 0.061f / 1000.0f + az_offset;
}

/*
 * lsm6ds3tr_read_gy
 * -----------------
 * Odczytuje dane z żyroskopu i przelicza je na jednostki fizyczne (dps).
 *
 * Parametry:
 * - x, y, z: wskaźniki na zmienne, w których zostaną zapisane dane.
 */
void lsm6ds3tr_read_gy(float *x, float *y, float *z)
{
	int16_t xgy;
	int16_t ygy;
	int16_t zgy;

	uint8_t h;
	uint8_t l;
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTX_L_G, 1, (uint8_t *)&l, sizeof(l), TIMEOUT);
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTX_H_G, 1, (uint8_t *)&h, sizeof(h), TIMEOUT);
	xgy = (int16_t)((h << 8) | l);

	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTY_L_G, 1, (uint8_t *)&l, sizeof(l), TIMEOUT);
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTY_H_G, 1, (uint8_t *)&h, sizeof(h), TIMEOUT);
	ygy = (int16_t)((h << 8) | l);

	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTZ_L_G, 1, (uint8_t *)&l, sizeof(l), TIMEOUT);
	HAL_I2C_Mem_Read(&i2c, LSM6DS3TR_ADDR, LSM6DS3TR_OUTZ_H_G, 1, (uint8_t *)&h, sizeof(h), TIMEOUT);
	zgy = (int16_t)((h << 8) | l);

	*x = xgy * 8.575f / 1000.0f + gx_offset;
	*y = ygy * 8.575f / 1000.0f + gy_offset;
	*z = zgy * 8.575f / 1000.0f + gz_offset;
}

/*
 * lsm6ds3tr_ac_calibrate
 * ----------------------
 * Kalibruje akcelerometr, obliczając offsety na podstawie średnich wartości
 * z wielu próbek.
 */
void lsm6ds3tr_ac_calibrate(void)
{
	float x, y, z;
	float x_sum = 0;
	float y_sum = 0;
	float z_sum = 0;

	for (int i = 0; i < SAMPLES; i++)
	{
		lsm6ds3tr_read_ac(&x, &y, &z);
		x_sum += x;
		y_sum += y;
		z_sum += z;
		HAL_Delay(10);
	}

	ax_offset = -x_sum / SAMPLES;
	ay_offset = -y_sum / SAMPLES;
	az_offset = -z_sum / SAMPLES - 1.0f;
}

/*
 * lsm6ds3tr_gy_calibrate
 * ----------------------
 * Kalibruje żyroskop, obliczając offsety na podstawie średnich wartości
 * z wielu próbek.
 */
void lsm6ds3tr_gy_calibrate(void)
{
	float x, y, z;
	float x_sum = 0;
	float y_sum = 0;
	float z_sum = 0;

	for (int i = 0; i < SAMPLES; i++)
	{
		lsm6ds3tr_read_gy(&x, &y, &z);
		x_sum += x;
		y_sum += y;
		z_sum += z;
		HAL_Delay(10);
	}

	gx_offset = -x_sum / SAMPLES;
	gy_offset = -y_sum / SAMPLES;
	gz_offset = -z_sum / SAMPLES;
}

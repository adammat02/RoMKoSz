/*
 * quad_motor.c
 *
 *  Created on: Mar 30, 2025
 *      Author: aveng
 *
 *  Opis:
 *  Ten plik zawiera implementację funkcji obsługujących sterowanie czterema silnikami.
 *  Funkcje umożliwiają inicjalizację silników, ustawianie ich prędkości oraz zatrzymywanie.
 */

#include "quad_motor.h"

motor_t motor1 = {&htim1, TIM_CHANNEL_3, M1_DIR_GPIO_Port, M1_DIR_Pin};
motor_t motor2 = {&htim1, TIM_CHANNEL_4, M2_DIR_GPIO_Port, M2_DIR_Pin};
motor_t motor3 = {&htim15, TIM_CHANNEL_1, M3_DIR_GPIO_Port, M3_DIR_Pin};
motor_t motor4 = {&htim15, TIM_CHANNEL_2, M4_DIR_GPIO_Port, M4_DIR_Pin};

/*
 * quad_motor_init
 * ---------------
 * Inicjalizuje silniki, uruchamiając PWM i ustawiając wartość porównania na 0.
 *
 * Szczegóły:
 * - Funkcja uruchamia PWM dla wszystkich czterech silników.
 * - Ustawia wartość porównania na 0, co zatrzymuje silniki.
 */
void quad_motor_init()
{
	HAL_TIM_PWM_Start(motor1.htim, motor1.channel);
	HAL_TIM_PWM_Start(motor2.htim, motor2.channel);
	HAL_TIM_PWM_Start(motor3.htim, motor3.channel);
	HAL_TIM_PWM_Start(motor4.htim, motor4.channel);

	__HAL_TIM_SetCompare(motor1.htim, motor1.channel, 0);
	__HAL_TIM_SetCompare(motor2.htim, motor2.channel, 0);
	__HAL_TIM_SetCompare(motor3.htim, motor3.channel, 0);
	__HAL_TIM_SetCompare(motor4.htim, motor4.channel, 0);
}

/*
 * quad_motor_set_speed
 * ---------------------
 * Ustawia prędkość i kierunek obrotu dla wybranego silnika.
 *
 * Parametry:
 * - motor: struktura `motor_t` reprezentująca wybrany silnik.
 * - speed: prędkość obrotowa silnika (wartość dodatnia dla jednego kierunku,
 *          wartość ujemna dla kierunku przeciwnego).
 *
 * Szczegóły:
 * - Funkcja ustawia kierunek obrotu na podstawie znaku parametru `speed`.
 * - Wartość PWM jest proporcjonalna do wartości bezwzględnej `speed`.
 */

void quad_motor_set_speed(motor_t motor, int16_t speed)
{
	if (speed > 0)
	{
		if (motor.dir_pin == motor1.dir_pin || motor.dir_pin == motor3.dir_pin)
		{
			HAL_GPIO_WritePin(motor.dir_port, motor.dir_pin, GPIO_PIN_RESET);
		}
		else
		{
			HAL_GPIO_WritePin(motor.dir_port, motor.dir_pin, GPIO_PIN_SET);
		}
	}
	else
	{
		if (motor.dir_pin == motor1.dir_pin || motor.dir_pin == motor3.dir_pin)
		{
			HAL_GPIO_WritePin(motor.dir_port, motor.dir_pin, GPIO_PIN_SET);
		}
		else
		{
			HAL_GPIO_WritePin(motor.dir_port, motor.dir_pin, GPIO_PIN_RESET);
		}

		speed = -speed;
	}

	__HAL_TIM_SetCompare(motor.htim, motor.channel, speed);
}

/*
 * quad_motor_stop
 * ----------------
 * Zatrzymuje wybrany silnik, ustawiając jego prędkość na 0.
 *
 * Parametry:
 * - motor: struktura `motor_t` reprezentująca wybrany silnik.
 */

void quad_motor_stop(motor_t motor)
{
	__HAL_TIM_SetCompare(motor.htim, motor.channel, 0);
}

/*
 * quad_motor_stop_all
 * --------------------
 * Zatrzymuje wszystkie cztery silniki, ustawiając ich prędkość na 0.
 *
 * Szczegóły:
 * - Funkcja ustawia wartość porównania na 0 dla wszystkich silników.
 */
void quad_motor_stop_all(void)
{
	__HAL_TIM_SetCompare(motor1.htim, motor1.channel, 0);
	__HAL_TIM_SetCompare(motor2.htim, motor2.channel, 0);
	__HAL_TIM_SetCompare(motor3.htim, motor3.channel, 0);
	__HAL_TIM_SetCompare(motor4.htim, motor4.channel, 0);
}

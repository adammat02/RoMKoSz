/*
 * quad_motor.h
 *
 *  Created on: Mar 30, 2025
 *      Author: aveng
 *
 *  Opis:
 *  Ten plik nagłówkowy definiuje strukturę `motor_t` oraz deklaruje funkcje
 *  do obsługi czterech silników. Funkcje umożliwiają inicjalizację silników,
 *  ustawianie ich prędkości oraz zatrzymywanie.
 */

#ifndef INC_QUAD_MOTOR_H_
#define INC_QUAD_MOTOR_H_

#include "tim.h"
#include "gpio.h"

/*
 * Struktura motor_t
 * -----------------
 * Reprezentuje pojedynczy silnik.
 *
 * Pola:
 * - htim: wskaźnik na strukturę `TIM_HandleTypeDef` używaną do sterowania PWM.
 * - channel: kanał PWM używany przez silnik.
 * - dir_port: port GPIO używany do ustawiania kierunku obrotu.
 * - dir_pin: pin GPIO używany do ustawiania kierunku obrotu.
 */
typedef struct
{
	TIM_HandleTypeDef *htim;
	uint32_t channel;
	GPIO_TypeDef *dir_port;
	uint16_t dir_pin;
} motor_t;

// Deklaracje globalnych zmiennych reprezentujących cztery silniki
extern motor_t motor1;
extern motor_t motor2;
extern motor_t motor3;
extern motor_t motor4;

/*
 * quad_motor_init
 * ----------------
 * Inicjalizuje wszystkie cztery silniki, uruchamiając PWM i ustawiając prędkość na 0.
 */
void quad_motor_init(void);

/*
 * quad_motor_set_speed
 * ---------------------
 * Ustawia prędkość i kierunek obrotu dla wybranego silnika.
 *
 * Parametry:
 * - motor: struktura `motor_t` reprezentująca wybrany silnik.
 * - speed: prędkość obrotowa silnika (wartość dodatnia dla jednego kierunku,
 *          wartość ujemna dla kierunku przeciwnego).
 */
void quad_motor_set_speed(motor_t motor, int16_t speed);

/*
 * quad_motor_stop
 * ----------------
 * Zatrzymuje wybrany silnik, ustawiając jego prędkość na 0.
 *
 * Parametry:
 * - motor: struktura `motor_t` reprezentująca wybrany silnik.
 */
void quad_motor_stop(motor_t motor);

/*
 * quad_motor_stop_all
 * --------------------
 * Zatrzymuje wszystkie cztery silniki, ustawiając ich prędkość na 0.
 */
void quad_motor_stop_all(void);

#endif /* INC_QUAD_MOTOR_H_ */

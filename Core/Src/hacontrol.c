/**
 * @file hacontrol.c
 * @brief Implementacja funkcji do sterowania ruchem robota oraz odczytu czujników.
 */

#include "hacontrol.h"
#include "tof_vl53l0x.h"
#include "ultrasonic.h"
#include "mecanum.h"
#include "encoders.h"
#include "math.h"

extern VL53L0X_Handler tof1; // in main.c
extern VL53L0X_Handler tof2; // in main.c
extern Encoder encoder1;     // in main.c
extern Encoder encoder4;     // in main.c
extern Encoder encoder2;     // in main.c
extern Encoder encoder3;     // in main.c
extern float RADIUS;         // in main.c
extern float LENGTH;         // in main.c
extern float WIDTH;          // in main.c

/**
 * @brief Zwraca odległość do przeszkody z przodu [cm].
 */
float Get_Dis_Forward()
{
    return Ultrasonic_GetDistance();
}

/**
 * @brief Zwraca odległość do przeszkody z lewej [cm].
 */
float Get_Dis_Left()
{
    int val = (int)VL53L0X_GetDistance(&tof2);
    return val / 10.0;
}

/**
 * @brief Zwraca odległość do przeszkody z prawej [cm].
 */
float Get_Dis_Right()
{
    int val = (int)VL53L0X_GetDistance(&tof1);
    return val / 10.0;
}

/**
 * @brief Zwraca liczbę pełnych obrotów koła FL.
 */
float Get_Rot_FL()
{
    return Get_Rotations(&encoder1);
}

/**
 * @brief Zwraca liczbę pełnych obrotów koła FR.
 */
float Get_Rot_FR()
{
    return Get_Rotations(&encoder4);
}
/**
 * @brief Zwraca liczbę pełnych obrotów koła RL.
 */
float Get_Rot_RL()
{
    return Get_Rotations(&encoder2);
}
/**
 * @brief Zwraca liczbę pełnych obrotów koła RR.
 */
float Get_Rot_RR()
{
    return Get_Rotations(&encoder3);
}

/**
 * @brief Jedzie do tyłu na zadaną odległość.
 * @param speed Prędkość jazdy.
 * @param dis Odległość w metrach.
 * @return 0 po zakończeniu ruchu.
 */
int Go_Back(float speed, float dis)
{

    float start_rot = Get_Rot_FL();
    setWheelsSpeed(-speed, 0, 0);

    while ((Get_Rot_FL() - start_rot) * RADIUS * 2 * M_PI > -dis)
    {
        HAL_Delay(100);
    }

    setWheelsSpeed(0, 0, 0);

    return 0;
}

/**
 * @brief Jedzie do przodu na zadaną odległość.
 * @param speed Prędkość jazdy.
 * @param dis Odległość w metrach.
 * @return 0 po zakończeniu ruchu.
 */
int Go_Forward(float speed, float dis)
{
    float start_rot = Get_Rot_FL();
    setWheelsSpeed(speed, 0, 0);

    while ((Get_Rot_FL() - start_rot) * RADIUS * 2 * M_PI < dis)
    {
        HAL_Delay(100);
    }

    setWheelsSpeed(0, 0, 0);

    return 0;
}

/**
 * @brief Obraca robota o zadany kąt.
 * @param speed Prędkość obrotu.
 * @param angle Kąt w radianach.
 * @return 0 po zakończeniu obrotu.
 */
int Rotate(float speed, float angle)
{
    float start_rot = Get_Rot_FL();
    float dis = angle * sqrt(LENGTH * LENGTH / 4.0 + WIDTH * WIDTH / 4.0);

    setWheelsSpeed(0, 0, speed);

    while ((Get_Rot_FL() - start_rot) * RADIUS * 2 * M_PI > -dis)
    {
        HAL_Delay(100);
    }

    setWheelsSpeed(0, 0, 0);
}
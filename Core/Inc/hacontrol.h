/**
 * @file hacontrol.h
 * @brief Deklaracje funkcji do sterowania ruchem robota oraz odczytu czujników.
 */

#ifndef HACONTROL_H
#define HACONTROL_H

/**
 * @brief Jedzie do tyłu na zadaną odległość.
 * @param speed Prędkość jazdy.
 * @param dis Odległość w metrach.
 * @return 0 po zakończeniu ruchu.
 */
int Go_Back(float speed, float dis);

/**
 * @brief Jedzie do przodu na zadaną odległość.
 * @param speed Prędkość jazdy.
 * @param dis Odległość w metrach.
 * @return 0 po zakończeniu ruchu.
 */
int Go_Forward(float speed, float dis);

/**
 * @brief Obraca robota o zadany kąt.
 * @param speed Prędkość obrotu.
 * @param angle Kąt w radianach.
 * @return 0 po zakończeniu obrotu.
 */
int Rotate(float speed, float angle);

/**
 * @brief Zwraca odległość do przeszkody z przodu [cm].
 */
float Get_Dis_Forward();

/**
 * @brief Zwraca odległość do przeszkody z lewej [cm].
 */
float Get_Dis_Left();

/**
 * @brief Zwraca odległość do przeszkody z prawej [cm].
 */
float Get_Dis_Right();

/**
 * @brief Zwraca liczbę pełnych obrotów koła FL.
 */
float Get_Rot_FL();

/**
 * @brief Zwraca liczbę pełnych obrotów koła FR.
 */
float Get_Rot_FR();

/**
 * @brief Zwraca liczbę pełnych obrotów koła RL.
 */
float Get_Rot_RL();

/**
 * @brief Zwraca liczbę pełnych obrotów koła RR.
 */
float Get_Rot_RR();

#endif
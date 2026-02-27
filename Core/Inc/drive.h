/**
 * @file drive.h
 * @brief Deklaracje funkcji do sterowania ruchem robota i omijania przeszkód.
 */

#ifndef DRIVE_H
#define DRIVE_H

#include <stdint.h>

/**
 * @brief Normalizuje kąt do zakresu [-180, 180] stopni.
 * @param angle Kąt wejściowy w stopniach.
 * @return Znormalizowany kąt.
 */
float normalize_angle(float angle);

/**
 * @brief Oblicza prędkość obrotową na podstawie zadanych i aktualnych kątów.
 * @param set_angle Kąt zadany.
 * @param current_angle Kąt aktualny.
 * @return Prędkość obrotowa.
 */
float calc_rotation_speed(float set_angle, float current_angle);

/**
 * @brief Oblicza prędkość translacji na podstawie zadanej i aktualnej pozycji.
 * @param set_position Pozycja zadana.
 * @param current_position Pozycja aktualna.
 * @return Prędkość translacji.
 */
float calc_translation_speed(float set_position, float current_position);

/**
 * @brief Prosta funkcja omijania przeszkód na podstawie odległości z czujników.
 * @param front_distance Odległość do przeszkody z przodu.
 * @param left_distance Odległość do przeszkody z lewej.
 * @param right_distance Odległość do przeszkody z prawej.
 * @param pow_x Wskaźnik na moc X.
 * @param pow_y Wskaźnik na moc Y.
 */
void obstacle_avoidance(
    float front_distance, float left_distance, float right_distance, int8_t *pow_x, int8_t *pow_y);

/**
 * @brief Podstawowy algorytm jazdy do punktu.
 * @return 1 jeśli osiągnięto punkt, 0 w przeciwnym razie.
 */
uint8_t go_to_point(
    float des_x, float des_y,
    float *actual_x, float *actual_y, float *actual_fi,
    float *set_rot_speed, float *set_x_loc_speed,
    int32_t *x_out, int32_t *rot_out);

/**
 * @brief Algorytm jazdy do punktu z omijaniem przeszkód metodą Bug.
 * @return 1 jeśli osiągnięto punkt, 0 w przeciwnym razie.
 */
uint8_t go_to_point_bug(
    float des_x, float des_y,
    float *actual_x, float *actual_y, float *actual_fi,
    float *set_rot_speed, float *set_x_loc_speed,
    int32_t *x_out, int32_t *rot_out,
    float dist_front, float dist_left, float dist_right);

/**
 * @brief Tryb jazdy autonomicznej "taxi" (najpierw X, potem Y).
 */
void autonomous_drive_taxi(
    float des_x, float des_y,
    float *odom_x, float *odom_y, float *odom_fi,
    float *set_rot_speed, float *set_x_loc_speed,
    int32_t *x_out, int32_t *rot_out,
    float dist_front);

#endif // DRIVE_H

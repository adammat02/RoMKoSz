/**
 * @file mecanum.h
 * @brief Deklaracje funkcji i struktur do sterowania napędem Mecanum.
 */

#ifndef MECANUM_H
#define MECANUM_H

#include "quad_motor.h"

#define POWER_LIMIT 160 ///< Maksymalna moc silników

/**
 * @brief Struktura przechowująca stan odometrii robota.
 */
typedef struct
{
  float x;           ///< Pozycja X
  float y;           ///< Pozycja Y
  float fi;          ///< Kąt orientacji
  float prev_rot_FL; ///< Poprzednia liczba obrotów FL
  float prev_rot_FR; ///< Poprzednia liczba obrotów FR
  float prev_rot_RL; ///< Poprzednia liczba obrotów RL
  float prev_rot_RR; ///< Poprzednia liczba obrotów RR
} OdometryState;


/**
 * @brief Ustawia prędkości kół na podstawie zadanych prędkości x, y, r.
 * @param x Prędkość w osi X.
 * @param y Prędkość w osi Y.
 * @param r Prędkość obrotowa.
 */
void setWheelsSpeed(int x, int y, int r);

/**
 * @brief Ustawia prędkości kół z użyciem regulatorów PID.
 */
void setWheelsSpeedPid(int x, int y, int r);

/**
 * @brief Aktualizuje globalną pozycję robota na podstawie obrotów kół.
 */
void update_global_position(OdometryState *odom, float rot_FL, float rot_FR, float rot_RL, float rot_RR);

#endif // MECANUM_H
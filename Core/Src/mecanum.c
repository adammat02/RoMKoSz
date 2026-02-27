/**
 * @file mecanum.c
 * @brief Implementacja funkcji do sterowania napędem Mecanum oraz odometrii.
 */

#include "mecanum.h"
#include <stdlib.h>
#include <math.h>
#include "pid.h"
#include "hacontrol.h"

static float r = 0.04;  // promień koła
static float L = 0.086; // polowa długości robota wzdłuż osi x
static float W = 0.102; // polowa długości robota wzdłuż osi y

static int powerInLimit(int power)
{
  if (power > 100)
  {
    return 100;
  }
  else if (power < -100)
  {
    return -100;
  }
  return power;
}

/**
 * @brief Ustawia prędkości kół na podstawie zadanych prędkości x, y, r.
 * @param x Prędkość w osi X.
 * @param y Prędkość w osi Y.
 * @param r Prędkość obrotowa.
 */
void setWheelsSpeed(int x, int y, int r)
{

  x = powerInLimit(x) * POWER_LIMIT / 100;
  y = powerInLimit(y) * POWER_LIMIT / 100;
  r = powerInLimit(r) * POWER_LIMIT / 100;

  int16_t FL = x - y - r;
  int16_t RL = x + y - r;
  int16_t RR = x - y + r;
  int16_t FR = x + y + r;

  // Normalizacja prędkości, jeśli maksymalna prędkość przekracza limit mocy
  int maxSpeed = fmax(fmax(abs(FL), abs(FR)), fmax(abs(RL), abs(RR)));

  if (maxSpeed > POWER_LIMIT)
  {

    FL = (FL * POWER_LIMIT) / maxSpeed;
    RL = (RL * POWER_LIMIT) / maxSpeed;
    RR = (RR * POWER_LIMIT) / maxSpeed;
    FR = (FR * POWER_LIMIT) / maxSpeed;
  }
  quad_motor_set_speed(motor1, FL);
  quad_motor_set_speed(motor2, RL);
  quad_motor_set_speed(motor3, RR);
  quad_motor_set_speed(motor4, FR);
}

/**
 * @brief Aktualizuje globalną pozycję robota na podstawie obrotów kół.
 * @param odom Wskaźnik na strukturę odometrii.
 * @param rot_FL Obroty koła FL.
 * @param rot_FR Obroty koła FR.
 * @param rot_RL Obroty koła RL.
 * @param rot_RR Obroty koła RR.
 */
void update_global_position(OdometryState *odom, float rot_FL, float rot_FR, float rot_RL, float rot_RR)
{
  float delta_FL = rot_FL - odom->prev_rot_FL;
  float delta_FR = rot_FR - odom->prev_rot_FR;
  float delta_RL = rot_RL - odom->prev_rot_RL;
  float delta_RR = rot_RR - odom->prev_rot_RR;

  odom->prev_rot_FL = rot_FL;
  odom->prev_rot_FR = rot_FR;
  odom->prev_rot_RL = rot_RL;
  odom->prev_rot_RR = rot_RR;

  float ds_FL = 2 * M_PI * r * delta_FL; // droga przebyta przez koło 1
  float ds_FR = 2 * M_PI * r * delta_FR; // droga przebyta przez koło 2
  float ds_RL = 2 * M_PI * r * delta_RL; // droga przebyta przez koło 3
  float ds_RR = 2 * M_PI * r * delta_RR; // droga przebyta przez koło 4

  float d_x = (ds_FL + ds_FR + ds_RL + ds_RR) / 4;               // pozycja x robota
  float d_y = (-ds_FL + ds_FR + ds_RL - ds_RR) / 4;              // pozycja y robota
  float d_fi = (-ds_FL + ds_FR - ds_RL + ds_RR) / (4 * (L + W)); // kąt obrotu robota

  odom->x += d_x * cos(odom->fi) - d_y * sin(odom->fi);
  odom->y += d_x * sin(odom->fi) + d_y * cos(odom->fi);
  odom->fi += d_fi;
}
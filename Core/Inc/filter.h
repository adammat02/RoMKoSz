/**
 * @file filter.h
 * @brief Deklaracje filtrów i struktur do przetwarzania danych z czujników robota.
 */

#ifndef FILTER_H
#define FILTER_H

#include "encoders.h"
#include "robotstate.h"

/**
 * @brief Struktura przechowująca dane z IMU.
 */
typedef struct
{
  float ax; ///< Akceleracja X
  float ay; ///< Akceleracja Y
  float az; ///< Akceleracja Z
  float gx; ///< Prędkość kątowa X
  float gy; ///< Prędkość kątowa Y
  float gz; ///< Prędkość kątowa Z
} IMU_t;

/**
 * @brief Struktura filtru do fuzji danych z czujników.
 */
typedef struct
{
  RobotState imu_state;  ///< Stan robota na podstawie danych z IMU
  RobotState enc_state;  ///< Stan robota na podstawie danych z enkoderów
  RobotState comp_state; ///< Stan komplementarny robota
  RobotState imu_weight; ///< Wagi IMU
  RobotState enc_weight; ///< Wagi enkoderów

  int f;           ///< Częstotliwość zbierania danych w Hz
  int last_update; ///< Czas ostatniego pomiaru w tickach
  float dt;        ///< Okres próbkowania

  // Czujniki
  Encoder *enc1;
  Encoder *enc2;
  GPIO_Encoder *enc3;
  GPIO_Encoder *enc4;

  // Dane z żyroskopu
  float gz;
  // Dane z akcelerometru
  float ax;
  float ay;

  // Dane z enkoderów
  float wfl;
  float wfr;
  float wrl;
  float wrr;

  float vx;
  float vy;
  float dtheta;
} Filter;

/**
 * @brief Inicjalizuje filtr.
 * @param f Wskaźnik na strukturę filtru.
 * @param fr Częstotliwość próbkowania.
 */
void Filter_Init(Filter *f, float fr);

int Update_Gyr_Sam(Filter *f);
int Update_Acc_Sam(Filter *f);
int Update_Enc_Sam(Filter *f);
int Update_Vel_Sam(Filter *f);
int Update_Sam(Filter *f);
int Update_Imu_State(Filter *f);
int Update_Enc_State(Filter *f);
int Update_Comp_State(Filter *f);
int Update(Filter *f);

#endif
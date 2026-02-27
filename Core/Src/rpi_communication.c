/**
 * @file rpi_communication.c
 * @brief Obsługa komunikacji SPI z Raspberry Pi.
 */

#include "rpi_communication.h"
#include <stdio.h>
#include <math.h>

// Definicje zmiennych
static volatile int8_t rx_buffer[FRAME_SIZE];
static volatile int8_t tx_buffer[FRAME_SIZE];

int8_t tx2_buffer[FRAME_SIZE];

/**
 * @brief Inicjalizuje komunikację SPI z Raspberry Pi.
 */
void RPI_Comm_Init()
{
  // Inicjalizacja SPI
  HAL_SPI_Init(&hspi3);

  // Rozpoczęcie transmisji
  Rpi_Comm_Start_TxRx();
}

/**
 * @brief Rozpoczyna transmisję i odbiór danych przez SPI.
 */
void Rpi_Comm_Start_TxRx()
{
  HAL_SPI_TransmitReceive_DMA(&hspi3, (uint8_t *)tx_buffer, (uint8_t *)rx_buffer, FRAME_SIZE);
}

/**
 * @brief Obsługuje odebrane dane SPI i przygotowuje dane do wysłania.
 * @param hspi Wskaźnik do struktury SPI_HandleTypeDef.
 * @param data Wskaźnik do struktury DataRx_t na odebrane dane.
 */
void Rpi_Comm_Handler(SPI_HandleTypeDef *hspi, DataRx_t *data)
{
  if (hspi == &hspi3)
  {
    // Odbieranie danych
    data->pow_x = rx_buffer[0];
    data->pow_y = rx_buffer[1];
    data->pow_r = rx_buffer[2];
    data->autonomic = rx_buffer[3];
    data->des_x = rx_buffer[4] * (5.0f / 100.0f);
    data->des_y = rx_buffer[5] * (5.0f / 100.0f);

    // Aktualizacja danych do wyslania
    for (int i = 0; i < FRAME_SIZE; i++)
    {
      tx_buffer[i] = tx2_buffer[i];
    }
    // Restart DMA na kolejną ramkę
    Rpi_Comm_Start_TxRx();
  }
}

/**
 * @brief Aktualizuje dane do wysłania przez SPI.
 * @param odd_x Pozycja X robota.
 * @param odd_y Pozycja Y robota.
 * @param odd_fi Kąt orientacji robota.
 * @param imu_ax Akceleracja X z IMU.
 * @param imu_ay Akceleracja Y z IMU.
 * @param imu_az Akceleracja Z z IMU.
 * @param imu_gz Prędkość kątowa Z z IMU.
 * @param dis_tof1 Odległość z czujnika TOF1.
 * @param dis_tof2 Odległość z czujnika TOF2.
 * @param dis_us Odległość z czujnika ultradźwiękowego.
 * @param enk_speed_RL Prędkość enkodera lewej strony.
 * @param enk_speed_RR Prędkość enkodera prawej strony.
 * @param bat_lev Poziom napięcia baterii.
 */
void Rpi_Comm_Update_TxData(
    float odd_x, float odd_y, float odd_fi,
    float imu_ax, float imu_ay, float imu_az, float imu_gz,
    float dis_tof1, float dis_tof2, float dis_us,
    float enk_speed_RL, float enk_speed_RR,
    float bat_lev)
{

  // Normalizacja kąta odd_fi do zakresu 0–2π
  if (odd_fi < 0)
  {
    odd_fi += 2 * M_PI; // Dodaj 2π, aby przesunąć ujemne wartości do zakresu dodatniego
  }

  // Przekształcenie wartości na odpowiednie jednostki
  tx2_buffer[0] = (int8_t)(odd_x / 5.0f * 100);                    // [0-5 m] -> [0-100] (dm)
  tx2_buffer[1] = (int8_t)(odd_y / 5.0f * 100);                    // [0-5 m] -> [0-100] (dm)
  tx2_buffer[2] = (uint8_t)((odd_fi * 180 / M_PI) / 360.0f * 240); // [0-360 deg] -> [0-240]
  tx2_buffer[3] = (int8_t)(imu_ax / 2.0f * 127);                   // [-2g, 2g] -> [-127, 127]
  tx2_buffer[4] = (int8_t)(imu_ay / 2.0f * 127);                   // [-2g, 2g] -> [-127, 127]
  tx2_buffer[5] = (int8_t)(imu_az / 2.0f * 127);                   // [-2g, 2g] -> [-127, 127]
  tx2_buffer[6] = (int8_t)(imu_gz / 250.0f * 127);                 // [-250, 250 deg/s] -> [-127, 127]
  tx2_buffer[7] = (uint8_t)(dis_tof1 / 50.0f * 250);               // [0-50 cm] -> [0-250]
  tx2_buffer[8] = (uint8_t)(dis_tof2 / 50.0f * 250);               // [0-50 cm] -> [0-250]
  tx2_buffer[9] = (uint8_t)(dis_us / 50.0f * 250);                 // [0-50 cm] -> [0-250]
  tx2_buffer[10] = (int8_t)(enk_speed_RL / 160.0f * 127);          // [-160, 160 obr/min] -> [-127, 127]
  tx2_buffer[11] = (int8_t)(enk_speed_RR / 160.0f * 127);          // [-160, 160 obr/min] -> [-127, 127]
  tx2_buffer[12] = (uint8_t)(bat_lev / 10.0f * 250);               // [0-10 V] -> [0-250] -> 100% to 8.4V
}
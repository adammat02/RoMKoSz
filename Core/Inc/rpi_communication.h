/**
 * @file rpi_communication.h
 * @brief Deklaracje funkcji i struktur do komunikacji SPI z Raspberry Pi.
 */

#ifndef RPI_COMMUNICATION_H
#define RPI_COMMUNICATION_H

#define FRAME_SIZE 13

#include "spi.h"
#include "usart.h"
#include <stdint.h>

/**
 * @brief Struktura przechowująca dane odebrane z Raspberry Pi.
 */
typedef struct
{
  int8_t pow_x;     /**< Moc na X */
  int8_t pow_y;     /**< Moc na Y */
  int8_t pow_r;     /**< Moc obrotu */
  int8_t autonomic; /**< Tryb autonomiczny */
  float des_x;      /**< Żądana pozycja X */
  float des_y;      /**< Żądana pozycja Y */
} DataRx_t;

// Deklaracje funkcji

/**
 * @brief Inicjalizuje komunikację SPI z Raspberry Pi.
 */
void RPI_Comm_Init(void);

/**
 * @brief Rozpoczyna transmisję i odbiór danych przez SPI.
 */
void Rpi_Comm_Start_TxRx(void);

/**
 * @brief Obsługuje odebrane dane SPI i przygotowuje dane do wysłania.
 * @param hspi Wskaźnik do struktury SPI_HandleTypeDef.
 * @param data Wskaźnik do struktury DataRx_t na odebrane dane.
 */
void Rpi_Comm_Handler(SPI_HandleTypeDef *hspi, DataRx_t *data);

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
    float bat_lev);

#endif // RPI_COMMUNICATION_H
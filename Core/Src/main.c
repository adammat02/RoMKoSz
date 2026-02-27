/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "tof_vl53l0x.h"
#include "quad_motor.h"
#include "lis3mdl.h"
#include "lsm6ds3tr.h"
#include "ultrasonic.h"
#include "encoders.h"
#include "mecanum.h"
#include "filter.h"
#include "pid.h"
#include "rpi_communication.h"
#include "hacontrol.h"
#include "bat.h"
#include "drive.h" // Dodano - nowy plik nagłówkowy
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile int pid_flag = 0;
int32_t tim6_ms = 10;

cpid_t pid_rot;
cpid_t pid_trans_x;

DataRx_t dataRx = {0, 0, 0, 0, 0.0f, 0.0f}; // zmienna do komunikacji z Raspberry Pi

Encoder encoder2; // Enkoder na M2 RL
Encoder encoder3; // Enkoder na M3 RR
Encoder encoder1; // Enkoder na M1 FL
Encoder encoder4; // Enkoder na M4 FR

VL53L0X_Handler tof1; // czujnik tof prawy
VL53L0X_Handler tof2; // czujnik tof lewy

OdometryState odom;

float RADIUS; // of wheel
float LENGTH; // between axis
float WIDTH;  // between wheels
float MASS;   // robot

IMU_t IMU;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int _write(int file, char *ptr, int len)
{
  UNUSED(file);
  HAL_UART_Transmit(&huart2, (uint8_t *)ptr, len, 100);
  return len;
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
  Ultrasonic_HandleCapture(htim);
}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
  Rpi_Comm_Handler(hspi, &dataRx);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == &htim6)
  {
    pid_flag = 1; // Flaga do PID
  }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_I2C3_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_TIM8_Init();
  MX_SPI3_Init();
  MX_TIM6_Init();
  MX_TIM1_Init();
  MX_TIM15_Init();
  /* USER CODE BEGIN 2 */

  // Inicjalizacja silnikow
  quad_motor_init();

  // Inicjalizacja enkoderow
  Encoder_Init(&encoder2, &htim4);
  Encoder_Init(&encoder3, &htim5);
  Encoder_Init(&encoder1, &htim3);
  Encoder_Init(&encoder4, &htim2);

  // Inicjalizacja czujnika IMU
  lsm6ds3tr_init(&hi2c1);

  // Inicjalizacja czujnikow tof

  // Reset czujnikow tof
  HAL_GPIO_WritePin(TOF1_RESET_GPIO_Port, TOF1_RESET_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(TOF2_RESET_GPIO_Port, TOF2_RESET_Pin, GPIO_PIN_RESET);
  HAL_Delay(10);
  HAL_GPIO_WritePin(TOF1_RESET_GPIO_Port, TOF1_RESET_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(TOF2_RESET_GPIO_Port, TOF2_RESET_Pin, GPIO_PIN_SET);
  HAL_Delay(10);


  VL53L0X_Init(&tof1, &hi2c2, 0x52);
  VL53L0X_Init(&tof2, &hi2c3, 0x52);

  VL53L0X_Start(&tof1);
  VL53L0X_Start(&tof2);

  // Inicjalizacja pomiaru napiecia baterii
  bat_measure_init();

  // Inicjalizacja czujnika ultradzwiekowego
  Ultrasonic_Init();

  // Inicjalizacja filtra
  // Filter_Init(&f, 120, 100, 50, 1);

  // Inicjalizacja komunikacji z Raspberry Pi
  RPI_Comm_Init();

  // Timer do odswierzania PID
  HAL_TIM_Base_Start_IT(&htim6);

  // Inicjalizacja PID

  // Pid do rotacji
  pid_init(&pid_rot, 1.0f, 0.0f, 0.0f, 1, tim6_ms);
  pid_rot.p_max = pid_scale(&pid_rot, 4095);
  pid_rot.p_min = pid_scale(&pid_rot, -4095);
  pid_rot.i_max = pid_scale(&pid_rot, 4095);
  pid_rot.i_min = pid_scale(&pid_rot, -4095);
  pid_rot.d_max = pid_scale(&pid_rot, 4095);
  pid_rot.d_min = pid_scale(&pid_rot, -4095);
  pid_rot.total_max = pid_scale(&pid_rot, 100);
  pid_rot.total_min = pid_scale(&pid_rot, -100);

  // Pid do translacji
  pid_init(&pid_trans_x, 1.0f, 0.0f, 0.0f, 1, tim6_ms);
  pid_trans_x.p_max = pid_scale(&pid_trans_x, 4095);
  pid_trans_x.p_min = pid_scale(&pid_trans_x, -4095);
  pid_trans_x.i_max = pid_scale(&pid_trans_x, 4095);
  pid_trans_x.i_min = pid_scale(&pid_trans_x, -4095);
  pid_trans_x.d_max = pid_scale(&pid_trans_x, 4095);
  pid_trans_x.d_min = pid_scale(&pid_trans_x, -4095);
  pid_trans_x.total_max = pid_scale(&pid_trans_x, 100);
  pid_trans_x.total_min = pid_scale(&pid_trans_x, -100);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  // Zmienne lokalne tylko dla main
  uint32_t time = HAL_GetTick();
  uint32_t time2 = HAL_GetTick();
  uint32_t dt_sensors = 100;
  uint32_t dt = 20;

  int8_t pow_x = 0;
  int8_t pow_y = 0;
  int8_t pow_r = 0;

  float ax = 0, ay = 0, az = 0;
  float gx = 0, gy = 0, gz = 0;
  float front_distance = 0.0f;
  float left_distance = 0.0f;
  float right_distance = 0.0f;
  float bat_level = 0.0f;

  float rot_FL = 0.0f;
  float rot_FR = 0.0f;
  float rot_RL = 0.0f;
  float rot_RR = 0.0f;

  float speed_RL = 0.0f;
  float speed_RR = 0.0f;
  float prev_RL = 0;
  float prev_RR = 0;

  float set_rot_speed = 0.0f;
  float rot_speed = 0.0f;
  float last_fi = 0.0f;
  int32_t rot_out = 0;
  float fi = 0.0f;

  float set_x_loc_speed = 0.0f;
  float x_loc_speed = 0.0f;
  float last_x_loc = 0.0f;
  int32_t x_out = 0;
  float x_loc = 0.0f;

  while (1)
  {
    if (pid_flag == 1)
    {
      // Odczyt enkoderow
      rot_FL = Get_Rot_FL();
      rot_FR = Get_Rot_FR();
      rot_RL = Get_Rot_RL();
      rot_RR = Get_Rot_RR();

      // Atualizacja pozycji globalnej
      update_global_position(&odom, rot_FL, rot_FR, rot_RL, rot_RR);

      // Obliczenie pozycji
      fi = odom.fi * 180.0f / M_PI;
      x_loc = odom.x * cosf(odom.fi) + odom.y * sinf(odom.fi);

      // Obliczenie predkosci rotacji i translacji
      rot_speed = (fi - last_fi) / (tim6_ms / 1000.0f);
      x_loc_speed = (x_loc - last_x_loc) / (tim6_ms / 1000.0f);
      last_fi = fi;
      last_x_loc = x_loc;

      // Obliczanie predkosci kol
      speed_RL = (rot_RL - prev_RL) / (tim6_ms / 1000.f) * 60;
      speed_RR = (rot_RR - prev_RR) / (tim6_ms / 1000.f) * 60;
      prev_RL = rot_RL;
      prev_RR = rot_RR;

      // Pidowanie
      rot_out = pid_calc(&pid_rot, rot_speed, set_rot_speed);
      x_out = pid_calc(&pid_trans_x, x_loc_speed * 100, set_x_loc_speed * 100);

      pid_flag = 0; // Reset flag
    }

    if(HAL_GetTick() - time2 > dt_sensors)
    {
      // odczyt czujnikow
      front_distance = Get_Dis_Forward();
      left_distance = Get_Dis_Left();
      right_distance = Get_Dis_Right();
      bat_level = bat_get_level();

      time2 = HAL_GetTick();
    }

    if (HAL_GetTick() - time > dt)
    {
      // Odczyt imu
      lsm6ds3tr_read_ac(&ax, &ay, &az);
      lsm6ds3tr_read_gy(&gx, &gy, &gz);

      // aktualizacja danych do wyslania
      Rpi_Comm_Update_TxData(
          odom.x, odom.y, odom.fi,
          ax, ay, az, gz,
          left_distance, right_distance, front_distance,
          speed_RL, speed_RR,
          bat_level);

      if (dataRx.autonomic)
      {
        // przejazd do punktu z omijaniem przeszkod
        go_to_point_bug(
            dataRx.des_x, dataRx.des_y,
            &odom.x, &odom.y, &odom.fi,
            &set_rot_speed, &set_x_loc_speed,
            &x_out, &rot_out,
            front_distance, left_distance, right_distance);

        setWheelsSpeed(x_out, 0.0f, rot_out);
      }
      else
      {
        // odczyt z kontrolera w trybie manualnym
        pow_x = dataRx.pow_x * 0.8f;
        pow_y = dataRx.pow_y * 0.8f;
        pow_r = dataRx.pow_r * 0.7f;

        // Blokowanie predkosci przy przeszkodach
        obstacle_avoidance(front_distance, left_distance, right_distance, &pow_x, &pow_y);

        // Zadawanie predkosci kol
        setWheelsSpeed(pow_x, pow_y, pow_r);
      }

      time = HAL_GetTick();
    }

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  setWheelsSpeed(0, 0, 0);
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

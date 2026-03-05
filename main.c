/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdint.h"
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
TIM_HandleTypeDef htim6;
TIM_HandleTypeDef htim7;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
//START:
uint8_t ST = 0x00;
volatile uint8_t STDB = 0x01;
volatile uint8_t STDBT6 = 0x00;
volatile uint8_t DB_START = 0;

//BUTTON 01:
uint8_t CNT01 = 0;
volatile uint8_t BTN01_DB = 0x01;
volatile uint8_t BTN01_DBT6 = 0x00;
volatile uint8_t DB_01 = 0;

//BUTTON 02:
uint8_t CNT02 = 0;
volatile uint8_t BTN02_DB = 0x01;
volatile uint8_t BTN02_DBT6 = 0x00;
volatile uint8_t DB_02 = 0;

//GENERAL:
uint8_t CNT = 0;
volatile uint8_t SCNT = 0x00;
uint8_t WN = 0;
volatile uint8_t RLS = 0x00;
volatile uint8_t CLR = 0x00;
volatile uint8_t debounce_active = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM6_Init(void);
static void MX_TIM7_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_USART2_UART_Init();
  MX_TIM6_Init();
  MX_TIM7_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim6);
  HAL_TIM_Base_Start_IT(&htim7);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if(CLR){
		  CLR = 0x00;
		  HAL_GPIO_WritePin(LED_P01_01_GPIO_Port, LED_P01_01_Pin, 0);
		  HAL_GPIO_WritePin(LED_P01_02_GPIO_Port, LED_P01_02_Pin, 0);
		  HAL_GPIO_WritePin(LED_P01_03_GPIO_Port, LED_P01_03_Pin, 0);
		  HAL_GPIO_WritePin(LED_P01_04_GPIO_Port, LED_P01_04_Pin, 0);
		  HAL_GPIO_WritePin(LED_P02_01_GPIO_Port, LED_P02_01_Pin, 0);
		  HAL_GPIO_WritePin(LED_P02_02_GPIO_Port, LED_P02_02_Pin, 0);
		  HAL_GPIO_WritePin(LED_P02_03_GPIO_Port, LED_P02_03_Pin, 0);
		  HAL_GPIO_WritePin(LED_P02_04_GPIO_Port, LED_P02_04_Pin, 0);
	  }
	  if(WN == 0x01){
	  			  HAL_GPIO_WritePin(LED_P01_01_GPIO_Port, LED_P01_01_Pin, 1);
	  			  HAL_GPIO_WritePin(LED_P01_02_GPIO_Port, LED_P01_02_Pin, 1);
	  			  HAL_GPIO_WritePin(LED_P01_03_GPIO_Port, LED_P01_03_Pin, 1);
	  			  HAL_GPIO_WritePin(LED_P01_04_GPIO_Port, LED_P01_04_Pin, 1);
	  			  HAL_GPIO_WritePin(LED_P02_01_GPIO_Port, LED_P02_01_Pin, 0);
	  			  HAL_GPIO_WritePin(LED_P02_02_GPIO_Port, LED_P02_02_Pin, 0);
	  			  HAL_GPIO_WritePin(LED_P02_03_GPIO_Port, LED_P02_03_Pin, 0);
	  			  HAL_GPIO_WritePin(LED_P02_04_GPIO_Port, LED_P02_04_Pin, 0);

	  			  //1:
	  			  HAL_GPIO_WritePin(SSD_A_GPIO_Port, SSD_A_Pin, 0);
	  			  HAL_GPIO_WritePin(SSD_B_GPIO_Port, SSD_B_Pin, 1);
	  			  HAL_GPIO_WritePin(SSD_C_GPIO_Port, SSD_C_Pin, 1);
	  			  HAL_GPIO_WritePin(SSD_D_GPIO_Port, SSD_D_Pin, 0);
	  			  HAL_GPIO_WritePin(SSD_E_GPIO_Port, SSD_E_Pin, 0);
	  			  HAL_GPIO_WritePin(SSD_F_GPIO_Port, SSD_F_Pin, 0);
	  			  HAL_GPIO_WritePin(SSD_G_GPIO_Port, SSD_G_Pin, 0);
	  			  HAL_GPIO_WritePin(SSD_DP_GPIO_Port, SSD_DP_Pin, 0);
	  	}
	  	if(WN == 0x02){
	  			  HAL_GPIO_WritePin(LED_P01_01_GPIO_Port, LED_P01_01_Pin, 0);
	  			  HAL_GPIO_WritePin(LED_P01_02_GPIO_Port, LED_P01_02_Pin, 0);
	  			  HAL_GPIO_WritePin(LED_P01_03_GPIO_Port, LED_P01_03_Pin, 0);
	  			  HAL_GPIO_WritePin(LED_P01_04_GPIO_Port, LED_P01_04_Pin, 0);
	  			  HAL_GPIO_WritePin(LED_P02_01_GPIO_Port, LED_P02_01_Pin, 1);
	  			  HAL_GPIO_WritePin(LED_P02_02_GPIO_Port, LED_P02_02_Pin, 1);
	  			  HAL_GPIO_WritePin(LED_P02_03_GPIO_Port, LED_P02_03_Pin, 1);
	  			  HAL_GPIO_WritePin(LED_P02_04_GPIO_Port, LED_P02_04_Pin, 1);

	  			  //2:
	  			  HAL_GPIO_WritePin(SSD_A_GPIO_Port, SSD_A_Pin, 1);
	  			  HAL_GPIO_WritePin(SSD_B_GPIO_Port, SSD_B_Pin, 1);
	  			  HAL_GPIO_WritePin(SSD_C_GPIO_Port, SSD_C_Pin, 0);
	  			  HAL_GPIO_WritePin(SSD_D_GPIO_Port, SSD_D_Pin, 1);
	  			  HAL_GPIO_WritePin(SSD_E_GPIO_Port, SSD_E_Pin, 1);
	  			  HAL_GPIO_WritePin(SSD_F_GPIO_Port, SSD_F_Pin, 0);
	  			  HAL_GPIO_WritePin(SSD_G_GPIO_Port, SSD_G_Pin, 1);
	  			  HAL_GPIO_WritePin(SSD_DP_GPIO_Port, SSD_DP_Pin, 0);

	  }
	  if(RLS == 0x01){
		  //Case:
		  switch(CNT01){
			  case 0x01:
				  HAL_GPIO_WritePin(LED_P01_01_GPIO_Port, LED_P01_01_Pin, 1);
				  HAL_GPIO_WritePin(LED_P01_02_GPIO_Port, LED_P01_02_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_03_GPIO_Port, LED_P01_03_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_03_GPIO_Port, LED_P01_04_Pin, 0);
			  break;

			  case 0x02:
				  HAL_GPIO_WritePin(LED_P01_01_GPIO_Port, LED_P01_01_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_02_GPIO_Port, LED_P01_02_Pin, 1);
				  HAL_GPIO_WritePin(LED_P01_03_GPIO_Port, LED_P01_03_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_04_GPIO_Port, LED_P01_04_Pin, 0);
			  break;
			  case 0x03:
				  HAL_GPIO_WritePin(LED_P01_01_GPIO_Port, LED_P01_01_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_02_GPIO_Port, LED_P01_02_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_03_GPIO_Port, LED_P01_03_Pin, 1);
				  HAL_GPIO_WritePin(LED_P01_04_GPIO_Port, LED_P01_04_Pin, 0);
			  break;
			  case 0x04:
				  HAL_GPIO_WritePin(LED_P01_01_GPIO_Port, LED_P01_01_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_02_GPIO_Port, LED_P01_02_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_03_GPIO_Port, LED_P01_03_Pin, 0);
				  HAL_GPIO_WritePin(LED_P01_04_GPIO_Port, LED_P01_04_Pin, 1);
			  break;
		  }

		  switch(CNT02){
		  	  case 0x01:
		  				  HAL_GPIO_WritePin(LED_P02_01_GPIO_Port, LED_P02_01_Pin, 1);
		  				  HAL_GPIO_WritePin(LED_P02_02_GPIO_Port, LED_P02_02_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_03_GPIO_Port, LED_P02_03_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_03_GPIO_Port, LED_P02_04_Pin, 0);
		  			  break;

		  			  case 0x02:
		  				  HAL_GPIO_WritePin(LED_P02_01_GPIO_Port, LED_P02_01_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_02_GPIO_Port, LED_P02_02_Pin, 1);
		  				  HAL_GPIO_WritePin(LED_P02_03_GPIO_Port, LED_P02_03_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_04_GPIO_Port, LED_P02_04_Pin, 0);
		  			  break;
		  			  case 0x03:
		  				  HAL_GPIO_WritePin(LED_P02_01_GPIO_Port, LED_P02_01_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_02_GPIO_Port, LED_P02_02_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_03_GPIO_Port, LED_P02_03_Pin, 1);
		  				  HAL_GPIO_WritePin(LED_P02_04_GPIO_Port, LED_P02_04_Pin, 0);
		  			  break;
		  			  case 0x04:
		  				  HAL_GPIO_WritePin(LED_P02_01_GPIO_Port, LED_P02_01_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_02_GPIO_Port, LED_P02_02_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_03_GPIO_Port, LED_P02_03_Pin, 0);
		  				  HAL_GPIO_WritePin(LED_P02_04_GPIO_Port, LED_P02_04_Pin, 1);
		  			  break;


		  }

	  }


	  if(ST == 0x02){
		  switch(SCNT){

		  				case 0x00:
		  						//A,B,C,D,E,F.
		  						HAL_GPIO_WritePin(SSD_A_GPIO_Port, SSD_A_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_B_GPIO_Port, SSD_B_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_C_GPIO_Port, SSD_C_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_D_GPIO_Port, SSD_D_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_E_GPIO_Port, SSD_E_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_F_GPIO_Port, SSD_F_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_G_GPIO_Port, SSD_G_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_DP_GPIO_Port, SSD_DP_Pin, 0);
		  				break;

		  				case 0x01:
		  						//B, C.
		  						HAL_GPIO_WritePin(SSD_A_GPIO_Port, SSD_A_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_B_GPIO_Port, SSD_B_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_C_GPIO_Port, SSD_C_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_D_GPIO_Port, SSD_D_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_E_GPIO_Port, SSD_E_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_F_GPIO_Port, SSD_F_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_G_GPIO_Port, SSD_G_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_DP_GPIO_Port, SSD_DP_Pin, 0);
		  				break;

		  				case 0x02:
		  						//A,B,G,E,D.
		  						HAL_GPIO_WritePin(SSD_A_GPIO_Port, SSD_A_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_B_GPIO_Port, SSD_B_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_C_GPIO_Port, SSD_C_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_D_GPIO_Port, SSD_D_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_E_GPIO_Port, SSD_E_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_F_GPIO_Port, SSD_F_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_G_GPIO_Port, SSD_G_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_DP_GPIO_Port, SSD_DP_Pin, 0);
		  				break;

		  				case 0x03:
		  						//A,B,G,C,D.
		  						HAL_GPIO_WritePin(SSD_A_GPIO_Port, SSD_A_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_B_GPIO_Port, SSD_B_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_C_GPIO_Port, SSD_C_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_D_GPIO_Port, SSD_D_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_E_GPIO_Port, SSD_E_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_F_GPIO_Port, SSD_F_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_G_GPIO_Port, SSD_G_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_DP_GPIO_Port, SSD_DP_Pin, 0);
		  				break;

		  				case 0x04:
		  						//F, B, G, C.
		  						HAL_GPIO_WritePin(SSD_A_GPIO_Port, SSD_A_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_B_GPIO_Port, SSD_B_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_C_GPIO_Port, SSD_C_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_D_GPIO_Port, SSD_D_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_E_GPIO_Port, SSD_E_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_F_GPIO_Port, SSD_F_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_G_GPIO_Port, SSD_G_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_DP_GPIO_Port, SSD_DP_Pin, 0);
		  				break;

		  				case 0x05:
		  						//A, F, G, C, D.
		  						HAL_GPIO_WritePin(SSD_A_GPIO_Port, SSD_A_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_B_GPIO_Port, SSD_B_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_C_GPIO_Port, SSD_C_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_D_GPIO_Port, SSD_D_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_E_GPIO_Port, SSD_E_Pin, 0);
		  						HAL_GPIO_WritePin(SSD_F_GPIO_Port, SSD_F_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_G_GPIO_Port, SSD_G_Pin, 1);
		  						HAL_GPIO_WritePin(SSD_DP_GPIO_Port, SSD_DP_Pin, 0);
		  				break;

		  			}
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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 64;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV8;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 15;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 9410;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/**
  * @brief TIM7 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM7_Init(void)
{

  /* USER CODE BEGIN TIM7_Init 0 */

  /* USER CODE END TIM7_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM7_Init 1 */

  /* USER CODE END TIM7_Init 1 */
  htim7.Instance = TIM7;
  htim7.Init.Prescaler = 1599;
  htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim7.Init.Period = 9992;
  htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim7) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM7_Init 2 */

  /* USER CODE END TIM7_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, SSD_A_Pin|SSD_B_Pin|SSD_C_Pin|SSD_D_Pin
                          |SSD_E_Pin|SSD_F_Pin|SSD_G_Pin|SSD_DP_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LD2_Pin|LED_P02_01_Pin|LED_P02_02_Pin|LED_P02_03_Pin
                          |LED_P02_04_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LED_P01_01_Pin|LED_P01_02_Pin|LED_P01_03_Pin|LED_P01_04_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : SSD_A_Pin SSD_B_Pin SSD_C_Pin SSD_D_Pin
                           SSD_E_Pin SSD_F_Pin SSD_G_Pin SSD_DP_Pin */
  GPIO_InitStruct.Pin = SSD_A_Pin|SSD_B_Pin|SSD_C_Pin|SSD_D_Pin
                          |SSD_E_Pin|SSD_F_Pin|SSD_G_Pin|SSD_DP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : BTN_01_Pin BTN_02_Pin BTN_START_Pin */
  GPIO_InitStruct.Pin = BTN_01_Pin|BTN_02_Pin|BTN_START_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LD2_Pin LED_P02_01_Pin LED_P02_02_Pin LED_P02_03_Pin
                           LED_P02_04_Pin */
  GPIO_InitStruct.Pin = LD2_Pin|LED_P02_01_Pin|LED_P02_02_Pin|LED_P02_03_Pin
                          |LED_P02_04_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_P01_01_Pin LED_P01_02_Pin LED_P01_03_Pin LED_P01_04_Pin */
  GPIO_InitStruct.Pin = LED_P01_01_Pin|LED_P01_02_Pin|LED_P01_03_Pin|LED_P01_04_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin == BTN_START_Pin){
		if(DB_START == 0){
			STDB++;
			STDBT6 = STDB;
			DB_START = 0x01;
		}
	}

	if(GPIO_Pin == BTN_01_Pin){
		if(DB_01 == 0){
			BTN01_DB++;
			BTN01_DBT6 = BTN01_DB;
			DB_01 = 0x01;
		}
	}

	if(GPIO_Pin == BTN_02_Pin){
		if(DB_02 == 0){
			BTN02_DB++;
			BTN02_DBT6 = BTN02_DB;
			DB_02 = 0x01;
		}
	}
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim == &htim6){
		//10ms:
		if(DB_START == 0x01){
			if(STDB == STDBT6){
				if(HAL_GPIO_ReadPin(BTN_START_GPIO_Port, BTN_START_Pin) == GPIO_PIN_RESET){
					//START:
					ST = 0x01;
					CNT01 = 0x00;
					CNT02 = 0x00;
					WN = 0x00;
					CLR = 0x01;
				}
				//Deactivate debounce:
				DB_START = 0x00;
			}
		}

		//BUTTON 01:
		if(DB_01 == 0x01){
			if(BTN01_DB == BTN01_DBT6){
				if(HAL_GPIO_ReadPin(BTN_01_GPIO_Port, BTN_01_Pin) == GPIO_PIN_RESET){
					//BUTTON 01:
					if(RLS == 0x01){
						CNT01++;
						if(CNT01 == 0x04){
							WN = 0x01;
							RLS = 0x00;
						}
					}

				}
				//Deactivate debounce:
				DB_01 = 0x00;
			}
			DB_01 = 0x00;
		}

		//BUTTON 02:
		if(DB_02 == 0x01){
			if(BTN02_DB == BTN02_DBT6){
				if(HAL_GPIO_ReadPin(BTN_02_GPIO_Port, BTN_02_Pin) == GPIO_PIN_RESET){
					//BUTTON 01:
					if(RLS == 0x01){
						CNT02++;
						if(CNT02 == 0x04){
							WN = 0x02;
							RLS = 0x00;
						}
					}
				}
				//Deactivate debounce:
				DB_02 = 0x00;
			}
			DB_02 = 0x00;
		}
	}

	if(htim == &htim7){
		//1s:
		if(ST == 0x01){
			RLS = 0x00;
			ST++;
			SCNT = 0x00;
		}

		else if(ST == 0x02){

			//New first second:
			switch(SCNT){

				case 0x00:
						SCNT++;
				break;

				case 0x01:
						SCNT++;
				break;

				case 0x02:
						SCNT++;
				break;

				case 0x03:
						SCNT++;
				break;

				case 0x04:
						SCNT++;
				break;

				case 0x05:
						ST = 0x00;
						SCNT = 0x00;
						RLS = 0x01;
				break;

			}
		}
	}
}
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
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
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

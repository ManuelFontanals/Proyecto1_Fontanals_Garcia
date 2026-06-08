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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdbool.h> // variable booleanas

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* Private defines -----------------------------------------------------------*/

#define BOTON3_Pin GPIO_PIN_5
#define BOTON3_GPIO_Port GPIOA

#define BOTON2_Pin GPIO_PIN_4
#define BOTON2_GPIO_Port GPIOA

#define BOTON1_Pin GPIO_PIN_2
#define BOTON1_GPIO_Port GPIOA


#define LUZROJA_Pin GPIO_PIN_8
#define LUZROJA_GPIO_Port GPIOD
#define LUZVERDE_Pin GPIO_PIN_9
#define LUZVERDE_GPIO_Port GPIOD
#define LUZAMARILLA_Pin GPIO_PIN_11
#define LUZAMARILLA_GPIO_Port GPIOD
#define LUZROJAB_Pin GPIO_PIN_13
#define LUZROJAB_GPIO_Port GPIOD
#define LUZVERDEB_Pin GPIO_PIN_12
#define LUZVERDEB_GPIO_Port GPIOD
#define LUZAMARILLAB_Pin GPIO_PIN_15
#define LUZAMARILLAB_GPIO_Port GPIOD


// EL TIEMPO FINAL DEPENDE DEL DUTY CYCLE
#define VELALTA 40 // Ciclos de TIM14 para cambio en ms
#define VELMEDIA 400 // Ciclos de TIM14 Para cambio en ms
#define VELBAJA 4000 // Ciclos de TIM14 para cambio en ms

#define UMBRAL 10	// cantidad de ciclos de 1 ms donde se asume boton estable

#define DUTYALTO 90		//duty cycle de 75%
#define DUTYMEDIO 50	//duty cycle de 50%
#define DUTYBAJO 15		//duty cycle de 25%

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim14;

/* USER CODE BEGIN PV */


bool ON_OFF = 0;
uint32_t contador = 0;				// Maquina de estados
uint8_t contador_estable = 0;		// checkea cantidad de pulsaciones por lectura de
uint32_t velocidad = VELALTA;
uint8_t DutyCycle = DUTYALTO;
uint16_t velocidadTOT;

// Defino estructura para botones del antirrebote
typedef struct
{
	GPIO_PinState ultimo_raw;
	GPIO_PinState estado_filtrado;
	uint8_t contador;
} Debounce_t;

// inicializo las estructuras creadas para cada boton
Debounce_t btn1 = {
		.ultimo_raw = GPIO_PIN_SET,
		.estado_filtrado = GPIO_PIN_SET,
		.contador = 0
};

Debounce_t btn2 = {
		.ultimo_raw = GPIO_PIN_SET,
		.estado_filtrado = GPIO_PIN_SET,
		.contador = 0
};

Debounce_t btn3 = {
		.ultimo_raw = GPIO_PIN_SET,
		.estado_filtrado = GPIO_PIN_SET,
		.contador = 0
};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM14_Init(void);
/* USER CODE BEGIN PFP */
void loop_usuario(void);
bool VerificarBoton(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, Debounce_t *btn);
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
  MX_TIM14_Init();
  /* USER CODE BEGIN 2 */


	// Nos aseguramos de apagar todas las luces excepto la rojaA
	HAL_GPIO_WritePin(LUZAMARILLA_GPIO_Port, LUZAMARILLA_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LUZVERDE_GPIO_Port, LUZVERDE_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LUZROJA_GPIO_Port, LUZROJA_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(LUZAMARILLAB_GPIO_Port, LUZAMARILLAB_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LUZVERDEB_GPIO_Port, LUZVERDEB_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LUZROJAB_GPIO_Port, LUZROJAB_Pin, GPIO_PIN_RESET);

	// Iniciamos el Timer 14
	HAL_TIM_Base_Start_IT(&htim14);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1)
	{

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		// vel total modif por duty cycle
		velocidadTOT = velocidad*DutyCycle/100;
		if (DutyCycle == DUTYALTO) {
			HAL_GPIO_WritePin(LUZROJAB_GPIO_Port, LUZROJAB_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(LUZAMARILLAB_GPIO_Port, LUZAMARILLAB_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(LUZVERDEB_GPIO_Port, LUZVERDEB_Pin, GPIO_PIN_RESET);
		}
		else if (DutyCycle == DUTYMEDIO) {
			HAL_GPIO_WritePin(LUZROJAB_GPIO_Port, LUZROJAB_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(LUZAMARILLAB_GPIO_Port, LUZAMARILLAB_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(LUZVERDEB_GPIO_Port, LUZVERDEB_Pin, GPIO_PIN_RESET);
		}
		else {
			HAL_GPIO_WritePin(LUZROJAB_GPIO_Port, LUZROJAB_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(LUZAMARILLAB_GPIO_Port, LUZAMARILLAB_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(LUZVERDEB_GPIO_Port, LUZVERDEB_Pin, GPIO_PIN_SET);
		}

		if (ON_OFF == 0)
			HAL_GPIO_WritePin(LUZVERDE_GPIO_Port, LUZVERDE_Pin, GPIO_PIN_SET);
		else HAL_GPIO_WritePin(LUZVERDE_GPIO_Port, LUZVERDE_Pin, GPIO_PIN_RESET);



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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 50;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM14 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM14_Init(void)
{

  /* USER CODE BEGIN TIM14_Init 0 */

  /* USER CODE END TIM14_Init 0 */

  /* USER CODE BEGIN TIM14_Init 1 */

  /* USER CODE END TIM14_Init 1 */
  htim14.Instance = TIM14;
  htim14.Init.Prescaler = 24999;
  htim14.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim14.Init.Period = 1;
  htim14.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim14) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM14_Init 2 */

  /* USER CODE END TIM14_Init 2 */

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
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CS_I2C_SPI_GPIO_Port, CS_I2C_SPI_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(OTG_FS_PowerSwitchOn_GPIO_Port, OTG_FS_PowerSwitchOn_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, LedARojo_Pin|LedAVerde_Pin|LedAAmarillo_Pin|LedBVerde_Pin
                          |LedBRojo_Pin|LD5_Pin|LedBAmarillo_Pin|Audio_RST_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : CS_I2C_SPI_Pin */
  GPIO_InitStruct.Pin = CS_I2C_SPI_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(CS_I2C_SPI_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : OTG_FS_PowerSwitchOn_Pin */
  GPIO_InitStruct.Pin = OTG_FS_PowerSwitchOn_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(OTG_FS_PowerSwitchOn_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PDM_OUT_Pin */
  GPIO_InitStruct.Pin = PDM_OUT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
  HAL_GPIO_Init(PDM_OUT_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : boton1_Pin boton2_Pin boton3_Pin */
  GPIO_InitStruct.Pin = boton1_Pin|boton2_Pin|boton3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : SPI1_MISO_Pin SPI1_MOSI_Pin */
  GPIO_InitStruct.Pin = SPI1_MISO_Pin|SPI1_MOSI_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BOOT1_Pin */
  GPIO_InitStruct.Pin = BOOT1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BOOT1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : CLK_IN_Pin */
  GPIO_InitStruct.Pin = CLK_IN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
  HAL_GPIO_Init(CLK_IN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LedARojo_Pin LedAVerde_Pin LedAAmarillo_Pin LedBVerde_Pin
                           LedBRojo_Pin LD5_Pin LedBAmarillo_Pin Audio_RST_Pin */
  GPIO_InitStruct.Pin = LedARojo_Pin|LedAVerde_Pin|LedAAmarillo_Pin|LedBVerde_Pin
                          |LedBRojo_Pin|LD5_Pin|LedBAmarillo_Pin|Audio_RST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : I2S3_MCK_Pin I2S3_SCK_Pin I2S3_SD_Pin */
  GPIO_InitStruct.Pin = I2S3_MCK_Pin|I2S3_SCK_Pin|I2S3_SD_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF6_SPI3;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : VBUS_FS_Pin */
  GPIO_InitStruct.Pin = VBUS_FS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(VBUS_FS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : OTG_FS_ID_Pin OTG_FS_DM_Pin OTG_FS_DP_Pin */
  GPIO_InitStruct.Pin = OTG_FS_ID_Pin|OTG_FS_DM_Pin|OTG_FS_DP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF10_OTG_FS;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : OTG_FS_OverCurrent_Pin */
  GPIO_InitStruct.Pin = OTG_FS_OverCurrent_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(OTG_FS_OverCurrent_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : Audio_SCL_Pin Audio_SDA_Pin */
  GPIO_InitStruct.Pin = Audio_SCL_Pin|Audio_SDA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF4_I2C1;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : MEMS_INT2_Pin */
  GPIO_InitStruct.Pin = MEMS_INT2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(MEMS_INT2_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


// Verificación con antirrebote para cualquier botón
bool VerificarBoton(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, Debounce_t *btn)
{
	// Lectura "anterior"
	GPIO_PinState lectura = HAL_GPIO_ReadPin(GPIOx, GPIO_Pin);

	// Chequeo si lectura anterior != lectura actual
	if (lectura != btn->ultimo_raw)
	{
		btn->contador = 0;
		btn->ultimo_raw = lectura;
	}
	else
	{
		if (btn->contador < UMBRAL)
			btn->contador++;
	}

	// si contador pasa el umbral y si significa boton apretado entonces acciona
	if (btn->contador >= UMBRAL)
	{
		if (btn->estado_filtrado != lectura)
		{
			btn->estado_filtrado = lectura;

			// flanco de bajada
			if (lectura == GPIO_PIN_RESET)
			{
				return true;
			}
		}
	}
	return false;
}


// Rutina de atención a la interrupción del temporizador 14
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {

	// Checkea estado boton SW1
	if (VerificarBoton(BOTON1_GPIO_Port, BOTON1_Pin, &btn1)) ON_OFF= !ON_OFF;


	// Checkea estado boton SW2
	if (VerificarBoton(BOTON2_GPIO_Port, BOTON2_Pin, &btn2)){
		if (velocidad == VELALTA) velocidad = VELMEDIA;
		else if (velocidad == VELMEDIA) velocidad = VELBAJA;
		else velocidad = VELALTA;
	}

	// Checkea estado boton SW3
	if (VerificarBoton(BOTON3_GPIO_Port, BOTON3_Pin, &btn3)){
		if (DutyCycle == DUTYALTO) DutyCycle = DUTYMEDIO;
		else if (DutyCycle == DUTYMEDIO) DutyCycle = DUTYBAJO;
		else DutyCycle = DUTYALTO;
	}


	// SOlo accede si ON_OFF = ON (avalo que ejecute cambios por cantidad de ciclos)
	if (ON_OFF){
		if (htim->Instance == TIM14) {
			contador++;
			if ( contador < velocidadTOT ) HAL_GPIO_WritePin(LUZROJA_GPIO_Port, LUZROJA_Pin, GPIO_PIN_SET);
			else if (contador >= velocidadTOT && contador < velocidad )
				HAL_GPIO_WritePin(LUZROJA_GPIO_Port, LUZROJA_Pin, GPIO_PIN_RESET);
			else contador = 0;

		}

	} else contador = 0;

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

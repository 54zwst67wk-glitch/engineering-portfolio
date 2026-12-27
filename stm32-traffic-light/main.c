/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Traffic Light + Pedestrian Light State Machine
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

typedef enum
{
    STATE_GREEN,
    STATE_YELLOW,
    STATE_RED,
    STATE_PED_GREEN,
    STATE_PED_RED
} TrafficState_t;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define TIMER_FLAG   (1U << 0)
#define BUTTON_FLAG  (1U << 1)

#define GREEN_TIME        30U
#define YELLOW_TIME       10U
#define RED_TIME          30U
#define PED_GREEN_TIME    20U
#define PED_RED_TIME       1U

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim2;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */

volatile TrafficState_t currentState = STATE_GREEN;
volatile uint8_t pedestrianRequest = 0;
volatile uint32_t stateSeconds = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */

void Traffic_Green(void);
void Traffic_Yellow(void);
void Traffic_Red(void);
void Pedestrian_Green(void);
void Pedestrian_Red(void);
void ChangeState(TrafficState_t newState);
void ResetStateTimer(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void Traffic_Green(void)
{
    HAL_GPIO_WritePin(GPIOC, traffic_a_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC, traffic_b_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, traffic_c_Pin, GPIO_PIN_RESET);
}

void Traffic_Yellow(void)
{
    HAL_GPIO_WritePin(GPIOC, traffic_a_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, traffic_b_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC, traffic_c_Pin, GPIO_PIN_RESET);
}

void Traffic_Red(void)
{
    HAL_GPIO_WritePin(GPIOC, traffic_a_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, traffic_b_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, traffic_c_Pin, GPIO_PIN_SET);
}

void Pedestrian_Green(void)
{
    /* Using corrected pedestrian_f_Pin (PC5) and pedestrain_g_Pin (PC6) */
    HAL_GPIO_WritePin(GPIOC, pedestrian_f_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC, pedestrain_g_Pin, GPIO_PIN_RESET);
}

void Pedestrian_Red(void)
{
    HAL_GPIO_WritePin(GPIOC, pedestrian_f_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, pedestrain_g_Pin, GPIO_PIN_SET);
}

void ResetStateTimer(void)
{
    stateSeconds = 0;
}

void ChangeState(TrafficState_t newState)
{
    currentState = newState;
    ResetStateTimer();

    switch (newState)
    {
        case STATE_GREEN:
            Traffic_Green();
            Pedestrian_Red();
            break;

        case STATE_YELLOW:
            Traffic_Yellow();
            Pedestrian_Red();
            break;

        case STATE_RED:
            Traffic_Red();
            Pedestrian_Red();
            break;

        case STATE_PED_GREEN:
            Traffic_Red();
            Pedestrian_Green();
            pedestrianRequest = 0;
            break;

        case STATE_PED_RED:
            Traffic_Red();
            Pedestrian_Red();
            break;

        default:
            ChangeState(STATE_GREEN);
            break;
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
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{
  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 47999;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 999; /* 1 Hz (1-second tick) */
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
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
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, traffic_a_Pin|traffic_b_Pin|traffic_c_Pin|pedestrian_f_Pin
                          |pedestrain_g_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : traffic_a_Pin traffic_b_Pin traffic_c_Pin pedestrian_f_Pin
                           pedestrain_g_Pin */
  GPIO_InitStruct.Pin = traffic_a_Pin|traffic_b_Pin|traffic_c_Pin|pedestrian_f_Pin
                          |pedestrain_g_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : switch_0_Pin */
  GPIO_InitStruct.Pin = switch_0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(switch_0_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 6, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == switch_0_Pin)
    {
        if (defaultTaskHandle != NULL)
        {
            osThreadFlagsSet(defaultTaskHandle, BUTTON_FLAG);
        }
    }
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  uint32_t flags;

  ChangeState(STATE_GREEN);
  HAL_TIM_Base_Start_IT(&htim2);

  for(;;)
  {
      flags = osThreadFlagsWait(TIMER_FLAG | BUTTON_FLAG, osFlagsWaitAny, osWaitForever);

      if ((flags & BUTTON_FLAG) != 0U)
      {
          pedestrianRequest = 1U;
      }

      if ((flags & TIMER_FLAG) != 0U)
      {
          stateSeconds++;

          switch (currentState)
          {
              case STATE_GREEN:
                  if (stateSeconds >= GREEN_TIME) { ChangeState(STATE_YELLOW); }
                  break;

              case STATE_YELLOW:
                  if (stateSeconds >= YELLOW_TIME) { ChangeState(STATE_RED); }
                  break;

              case STATE_RED:
                  if (stateSeconds >= RED_TIME)
                  {
                      if (pedestrianRequest != 0U) { ChangeState(STATE_PED_GREEN); }
                      else { ChangeState(STATE_GREEN); }
                  }
                  break;

              case STATE_PED_GREEN:
                  if (stateSeconds >= PED_GREEN_TIME) { ChangeState(STATE_PED_RED); }
                  break;

              case STATE_PED_RED:
                  if (stateSeconds >= PED_RED_TIME) { ChangeState(STATE_GREEN); }
                  break;

              default:
                  ChangeState(STATE_GREEN);
                  break;
          }
      }
  }
  /* USER CODE END 5 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called when TIM11 or TIM2 interrupts take place.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM11)
  {
    HAL_IncTick();
  }

  /* USER CODE BEGIN Callback 1 */
  if (htim->Instance == TIM2)
  {
      if (defaultTaskHandle != NULL)
      {
          osThreadFlagsSet(defaultTaskHandle, TIMER_FLAG);
      }
  }
  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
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
  (void)file;
  (void)line;
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

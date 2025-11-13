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
RNG_HandleTypeDef hrng;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_RNG_Init(void);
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
  MX_RNG_Init();
  /* USER CODE BEGIN 2 */
 const char *default_responses[] = {
    "Please tell me more.",
    "How does that make you feel?",
    "Why do you say that?",
    "Interesting. Can you elaborate?",
    "I'm not sure I understand you fully.",
    "Go on...",
    "Can you clarify that?",
    "Do you often feel that way?",
    "What do you think that means?",
    "Is that important to you?",
    "How does that relate to your current situation?",
    "What do you want to achieve?",
    "What are your thoughts on that?",
    "How do you feel about that?",
    "What would you like to change?",
    "What is your main concern?",
    "What do you hope to accomplish?",
    "What is your biggest challenge right now?"
};

typedef struct {
    const char *keyword;
    const char *response;
} ElizaRule;

const ElizaRule rules[] = {
    {"sad", "Why do you feel sad?"},
    {"happy", "What makes you feel happy?"},
    {"angry", "Do you often feel angry?"},
    {"mother", "Tell me more about your family."},
    {"father", "How is your relationship with your father?"},
    {"parent", "What do you think about your parents?"},
    {"sibling", "Tell me more about your siblings."},
    {"friend", "What do you value in a friendship?"},
    {"work", "How do you feel about your job?"},
    {"school", "What was your experience in school?"},
    {"relationship", "How is your current relationship?"},
    {"love", "What does love mean to you?"},
    {"life", "What is the meaning of life for you?"},
    {"death", "How do you feel about death?"},
    {"future", "What are your hopes for the future?"},
    {"past", "How does your past affect you today?"},
    {"stress", "How do you cope with stress?"},
    {"anxiety", "What makes you feel anxious?"},
    {"depression", "Have you been feeling depressed for a long time?"},
    {"I feel", "Why do you feel that way?"},
    {"I am", "How long have you felt this way?"},
    {"you", "We're talking about you, not me."}
    ,{"me", "Why do you want to talk about me?"},
    {"my", "What does that mean to you?"},
    {"your", "Let's focus on you, not me."},
    {"think", "Why do you think that?"},
    {"believe", "What makes you believe that?"},
    {"like", "What do you like about it?"},
    {"hate", "What do you hate about it?"},
    {"love", "What does love mean to you?"},
    {"fear", "What are you afraid of?"}
    ,{"worry", "What worries you the most?"},
    {"stress", "How do you cope with stress?"},
    {"anxious", "What makes you feel anxious?"},
    {"depressed", "Have you been feeling depressed for a long time?"},
    {"confused", "What is confusing you?"},
    {"lost", "Do you often feel lost in life?"},
    {"future", "What are your hopes for the future?"},
    {"past", "How does your past affect you today?"}
    ,{"present", "What do you think about the present moment?"},
    {"life", "What does life mean to you?"},
    {"death", "How do you feel about death?"},
    {"change", "Are you afraid of change?"},
    {"growth", "What does personal growth mean to you?"},
    {"goal", "What are your goals in life?"},
    {"dream", "What is your biggest dream?"}
    ,{"question", "What is your question about that?"},
    {"problem", "What problem are you facing?"},
    {"solution", "Have you found any solutions?"},
    {"help", "How can I help you?"},
    {"support", "What kind of support do you need?"},
    {"advice", "What advice are you looking for?"},
    {"opinion", "What is your opinion on that matter?"}
    ,{"suggestion", "What suggestions do you have?"},
    {"idea", "What is your idea about it?"},
    {"thought", "What are your thoughts on this?"},
    {"feeling", "How does that make you feel?"},
    {"emotion", "What emotions are you experiencing?"}
    ,{"reaction", "What was your reaction to that?"},
    {"response", "How do you respond to that?"}
};

typedef struct {
    const char *synonym;
    const char *base;
} Synonym;

const Synonym synonyms[] = {
    {"unhappy", "sad"},
    {"upset", "sad"},
    {"depressed", "sad"},
    {"joyful", "happy"},
    {"elated", "happy"},
    {"excited", "happy"},
    {"content", "happy"},
    {"pleased", "happy"},
    {"glad", "happy"},
    {"mad", "angry"},
    {"furious", "angry"},
    {"enraged", "angry"},
    {"irritated", "angry"},
    {"frustrated", "angry"},
    {"displeased", "angry"},
    {"furious", "angry"},
    {"livid", "angry"},
    {"infuriated", "angry"},
    {"annoyed", "angry"},
    {"pissed off", "angry"},
    {"fuming", "angry"},
    {"irate", "angry"},
    {"incensed", "angry"},
    {"exasperated", "angry"},
    {"enraged", "angry"},
    {"mad", "angry"},
    {"furious", "angry"},
    {"excited", "happy"},
    {"joyous", "happy"},
    {"elated", "happy"},
    {"content", "happy"},
    {"pleased", "happy"},
    {"glad", "happy"},
    {"joyful", "happy"},
    {"mum", "mother"},
    {"mommy", "mother"},
    {"daddy", "father"},
    {"papa", "father"},
    {"mama", "mother"},
    {"parent", "mother"},
    {"guardian", "mother"},
    {"brother", "sibling"},
    {"sister", "sibling"},
    {"son", "child"},
    {"daughter", "child"},
    {"relative", "family"},
    {"buddy", "friend"},
    {"pal", "friend"},
    {"mate", "friend"},
    {"colleague", "coworker"},
    {"workmate", "coworker"},
    {"associate", "coworker"},
    {"mom", "mother"},
    {"dad", "father"},
    {"pops", "father"},
    {"i'm", "I am"},
    {"feel", "I feel"},

};


char user_input[100];
HAL_UART_Transmit(&huart2, (uint8_t *)"How are you feeling today?\n", 28, HAL_MAX_DELAY);

// Read input char-by-char
char c;
int i = 0;


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
   
   while (1) {
    HAL_UART_Receive(&huart2, (uint8_t *)&c, 1, HAL_MAX_DELAY);

    // Handle backspace (ASCII 8 or 127)
    if ((c == '\b' || c == 127) && i > 0) {
        i--; // Remove last char
        user_input[i] = '\0';

        // Erase char on terminal: backspace, space, backspace
        char erase_seq[] = "\b \b";
        HAL_UART_Transmit(&huart2, (uint8_t *)erase_seq, strlen(erase_seq), HAL_MAX_DELAY);
        continue;
    }

    // Handle Enter key (newline or carriage return)
    if (c == '\r' || c == '\n') {
        user_input[i] = '\0';
        HAL_UART_Transmit(&huart2, (uint8_t *)"\r\n", 2, HAL_MAX_DELAY);
        break;
    }

    // Store typed char if not overflowing
    if (i < sizeof(user_input) - 1 && c >= 32 && c <= 126) {
        user_input[i++] = c;
        HAL_UART_Transmit(&huart2, (uint8_t *)&c, 1, HAL_MAX_DELAY); // echo typed char
    }
  }
    HAL_UART_Transmit(&huart2, (uint8_t *)"\n", 1, HAL_MAX_DELAY);

      for (int s = 0; s < sizeof(synonyms) / sizeof(synonyms[0]); s++) {
    char *pos = strstr(user_input, synonyms[s].synonym);
    if (pos) {
        
        int offset = pos - user_input;
        char new_input[100] = {0};

        strncpy(new_input, user_input, offset);
        strcat(new_input, synonyms[s].base);
        strcat(new_input, pos + strlen(synonyms[s].synonym));

        strcpy(user_input, new_input);
    }
  }
    const char *matched_responses[10]; 
    int match_count = 0;
    const char *response = NULL;

    // Match input to a rule
    for (int r = 0; r < sizeof(rules) / sizeof(rules[0]); r++) {
      if (strstr(user_input, rules[r].keyword)) {
          if (match_count < 10) {
              matched_responses[match_count++] = rules[r].response;
          }
      }
    }
    // If multiple matches, pick one at random
    if (match_count > 0) {
    uint32_t rand_num;
    HAL_RNG_GenerateRandomNumber(&hrng, &rand_num);
    int pick = rand_num % match_count;
    response = matched_responses[pick];
    } else {
    // Fallback: pick generic default
    uint32_t random_number;
    HAL_RNG_GenerateRandomNumber(&hrng, &random_number);
    int idx = random_number % (sizeof(default_responses) / sizeof(default_responses[0]));
    response = default_responses[idx];
    }


    // Pick random generic fallback if no keyword match
    if (response == NULL) {
        uint32_t random_number;
        HAL_RNG_GenerateRandomNumber(&hrng, &random_number);
        int idx = random_number % (sizeof(default_responses) / sizeof(default_responses[0]));
        response = default_responses[idx];
    }

    // Send response
    HAL_UART_Transmit(&huart2, (uint8_t *)response, strlen(response), HAL_MAX_DELAY);
    HAL_UART_Transmit(&huart2, (uint8_t *)"\n\n", 2, HAL_MAX_DELAY);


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

/**
  * @brief RNG Initialization Function
  * @param None
  * @retval None
  */
static void MX_RNG_Init(void)
{

  /* USER CODE BEGIN RNG_Init 0 */

  /* USER CODE END RNG_Init 0 */

  /* USER CODE BEGIN RNG_Init 1 */

  /* USER CODE END RNG_Init 1 */
  hrng.Instance = RNG;
  if (HAL_RNG_Init(&hrng) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RNG_Init 2 */

  /* USER CODE END RNG_Init 2 */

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
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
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
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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

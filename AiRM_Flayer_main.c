// Só criando pra tentar organizar as ideias 

/* USER CODE BEGIN Header */
/* Cabeçalho do arquivo (opcional) */
/* USER CODE END Header */

#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* Seus #include extras (ex.: <stdint.h>, <stdbool.h>, <stdio.h>, LCD, etc.) */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* Seus structs, enums e typedefs */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* Seus #define e macros (ex.: pinos, limites, passos, NUM_RECEITAS) */
/* USER CODE END PD */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
/* Suas variáveis globais (ex.: lista de receitas, estado atual) */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
/* Protótipos das suas funções (ex.: Escolhe_Receita, Tempo_Manual, etc.) */
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* Implementação das suas funções */
/* USER CODE END 0 */

int main(void)
{
  /* USER CODE BEGIN 1 */
  /* Variáveis locais antes de iniciar a HAL */
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  /* USER CODE BEGIN Init */
  /* Código extra logo após HAL_Init() */
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
  /* USER CODE BEGIN SysInit */
  /* Código extra após configurar o clock */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */
  /* Inicialização do seu projeto: LCD, botões, mensagem inicial, etc. */
  // Ter um "AiRM Flayer" quando ligar???
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    //Ligar o sistema, tem que ver essa questão do botão ter tempo 
    
    //Exibir no LCD 


    
    /* Fluxo principal da aplicação (menus, leitura de botões, controle) */
  }
  /* USER CODE END 3 */
}

/* SystemClock_Config e MX_GPIO_Init ficam aqui embaixo, gerados pelo CubeMX */

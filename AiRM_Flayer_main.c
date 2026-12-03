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
  uint8_t estado_mais = 0, estado_menos = 0, estado_rec =0; // variaveis para varificação do botão no menu inical
  unit8_t funcao = 4; //inicializei com um valor que não é pra acontecer nada
  uint8_t Pos_Receita = 0,  n_incremento = 0; 
  uint16_t ventilador_pct = 0; 
  uint32_t tempo_com_alt_qtg = 0; 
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
    /* Fluxo principal da aplicação (menus, leitura de botões, controle) */
    // Fiz esse while para ficar no menu de funções até ter uma resposta esperada 
    while (1){
      LCD_Clear();
      LCD_SetCursor(0, 0);      // Linha 0, coluna 0
      LCD_Print("Ajuste Manual");
      LCD_SetCursor(1, 0);      // Linha 1, coluna 0
      LCD_Print("Descongelar");

      // Pensei só pela posição que ele da na interface dele la, que seria a gente escolhendo conforme a posição 
      if (btn_click(BTN_MAIS, &estado_mais) == 1) {
          funcao =0; 
          break; 
        }
      if (btn_click(BTN_MENOS, &estado_menos) == 1) {
          funcao = 1;
          break; 
        }
      if (btn_click(BTN_RECEITA, &estado_rec) == 1) {
          funcao = 2; 
          break; 
        }
    }

    switch (fucao){ 
      case 0 :
        //Funções ajuste manual ou fazer uma grande função que englobe as outras 
        tempo_manual = Tempo_Manual();
        temp_manual = Temperatura_Manual();
        //Continuar com as funções de processo 

        break; 
      case 1: 
        //Funções Descongelar 

        break; 
      case 2:
        //Funções Receitas ou fazer uma grande função só pra englobar essas, que retorne  
        Pos_Receita = Escolhe_Receita();
        n_incremento = Altera_Quantidade (Dados_da_Receita[Pos_Receita][COL_QUANTIDADE]);
        tempo_com_alt_qtg = Soma_tempo(Dados_da_Reeceitas[Pos_Receita][COL_TEMPO], n_incremento);
        ventilador_pct = Soma_velocidade(Dados_da_Reeceitas[Pos_Receita][COL_VELOCIDADE], n_incremento);

        break; 
      default: 
        //Deu errado fodeu
        LCD_Clear();
        LCD_SetCursor(0, 0);      // Linha 0, coluna 0
        LCD_Print("Opção invalida!");
        break;
    }
    //Da para fazer funções de Pré aquecimento, ventilador e cozimento generica que de pra usar nas três funções e fazer mais um switch case pra 
    //colocar os parametros "calculados" conforme a função ja definida antes 
    //Aparentemente eu amo um switch case ...


    
  }
  /* USER CODE END 3 */
}

/* SystemClock_Config e MX_GPIO_Init ficam aqui embaixo, gerados pelo CubeMX */

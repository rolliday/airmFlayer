// So criando pra tentar organizar as ideias 

/* USER CODE BEGIN Header */
/* Cabecalho do arquivo (opcional) */
/* USER CODE END Header */

#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* Seus #include extras (ex.: <stdint.h>, <stdbool.h>, <stdio.h>, LCD, etc.) */
#include <stdint.h>
#include "airm_flayer.h"   // defines, dados das receitas e prototipos comuns
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* Seus structs, enums e typedefs */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* Os #define do projeto ficam em airm_flayer.h */
/* USER CODE END PD */

/* Private variables ---------------------------------------------------------*/
// Gerado pelo CubeMX ao habilitar o I2C1 (usado pelo LCD.c)
I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN PV */
/* Suas variaveis globais (ex.: lista de receitas, estado atual) */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);   // Gerado pelo CubeMX ao habilitar o I2C1
/* USER CODE BEGIN PFP */
/* Prototipos das suas funcoes (ex.: Escolhe_Receita, Tempo_Manual, etc.) */
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* Implementacao das suas funcoes */
/* USER CODE END 0 */

int main(void)
{
  /* USER CODE BEGIN 1 */
  uint8_t estado_mais = 0, estado_menos = 0, estado_rec =0; // variaveis para varificacao do botao no menu inical
  uint8_t funcao = 4; //inicializei com um valor que nao e pra acontecer nada
  uint8_t Pos_Receita = 0, flag_virar =0;
  int8_t n_incremento = 0; // pode ser negativo se a quantidade diminuir
  uint16_t Vel_ventilador = 0, Temperatura =0; 
  uint32_t Tempo = 0; 
  /* Variaveis locais antes de iniciar a HAL */
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  /* USER CODE BEGIN Init */
  /* Codigo extra logo apos HAL_Init() */
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
  /* USER CODE BEGIN SysInit */
  /* Codigo extra apos configurar o clock */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
  /* Inicializacao do seu projeto: LCD, botoes, mensagem inicial, etc. */
  btn_init();
  LCD_Init();
  // Ter um "AiRM Flayer" quando ligar???
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
   while (1)
  {
    /* USER CODE END WHILE */
    /* USER CODE BEGIN 3 */
    /* Fluxo principal da aplicacao (menus, leitura de botoes, controle) */
    
    LCD_Clear();
    LCD_SetCursor(0, 0);      // Linha 0, coluna 0
    LCD_Print("Ajuste Manual");
    LCD_SetCursor(1, 0);      // Linha 1, coluna 0
    LCD_Print("Descongelar");
    
    // Fiz esse while para ficar no menu de funcoes ate ter uma resposta esperada 
    while (1){
      // Pensei so pela posicao que ele da na interface dele la, que seria a gente escolhendo conforme a posicao 
      if (btn_click(BTN_MAIS, &estado_mais) == 1){
          funcao =0; 
          break; 
        }
      if (btn_click(BTN_MENOS, &estado_menos) == 1){
          funcao = 1;
          break; 
        }
      if (btn_click(BTN_RECEITA, &estado_rec) == 1){
          funcao = 2; 
          break; 
        }
    }

    // Switch case para determinacao dos paramtros que vao ser usados a seguir 
    switch (funcao){ 
      case 0 :
        //Funcoes ajuste manual  
        Tempo = Tempo_Manual();
        Temperatura = Temperatura_Manual();
        Vel_ventilador = VENT_PADRAO ; 
        //Continuar com as funcoes de processo 

        break; 
      case 1: 
        //Funcoes Descongelar
        Temperatura = TEMP_DESC;
        Vel_ventilador = VENT_DESC;
        Tempo = ALERTA_DESC; 

        break; 
      case 2:
        //Funcoes Receitas 
        Pos_Receita = Escolhe_Receita();
        n_incremento = Altera_Quantidade (Dados_da_Receita[Pos_Receita][COL_QUANTIDADE]);
        Tempo = Soma_tempo(Dados_da_Receita[Pos_Receita][COL_TEMPO], n_incremento);
        Temperatura = Dados_da_Receita[Pos_Receita][COL_TEMPERATURA]; 
        // Eu nao sei se o limite do ventilador e 100%, mas nos slides dele o "calculo" de exemplo ta errado 
        Vel_ventilador = Soma_velocidade(Dados_da_Receita[Pos_Receita][COL_VELOCIDADE], n_incremento);
        flag_virar = Dados_da_Receita[Pos_Receita][COL_VIRAR];

        break; 
      default: 
        //Deu errado fodeu
        LCD_Clear();
        LCD_SetCursor(0, 0);      // Linha 0, coluna 0
        LCD_Print("Opcao invalida!");
        break;
    }
    //Da para fazer funcoes de Pre aquecimento, ventilador e cozimento generica que de pra usar nas tres funcoes
    //Fazer uma condicional para entrar na funcao de Pre aquecimento, ja que descongelar nao entra nesse processo 
    // Eu nao sei como fazer pra aceitar o potenciometro como uma possibilidade de variacao de temperatura ...
    // Eu não sei se entendi, mas pra mim a velocidade é a potencia do ventilador, que é o duty cycle 


    
  }
  /* USER CODE END 3 */
}

/* SystemClock_Config, MX_GPIO_Init e MX_I2C1_Init ficam aqui embaixo, gerados pelo CubeMX */

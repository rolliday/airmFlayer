// Só criando pra tentar organizar as ideias 

/* USER CODE BEGIN Header */
/* Cabeçalho do arquivo (opcional) */
/* USER CODE END Header */

#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* Seus #include extras (ex.: <stdint.h>, <stdbool.h>, <stdio.h>, LCD, etc.) */
#include "stm32f10x.h"
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* Seus structs, enums e typedefs */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* Seus #define e macros (ex.: pinos, limites, passos, NUM_RECEITAS) */
#define NUM_RECEITAS     7
#define NUM_COLUNAS      5

// Não sei se tem ventilação minima, mas duvido que chegue (em %)  
#define VENT_MAX         100  
#define VENT_PASSO       5 

// Parametros de quantidade 
#define QTD_MAX         1500
#define QTD_MIN         100
#define QTD_PASSO       100

// Parametros de temperatura 
#define TEMP_MIN        20
#define TEMP_MAX        220
#define TEMP_PASSO      5

// Parametros de tempo 
#define TEMPO_MAX      7200   // 2h em segundos 
#define TEMPO_MIN      30
#define TEMPO_PASSO    30

#define VENT_PADRAO     80

// Parametros da função descongelar 
#define TEMP_DESC       50
#define VENT_DESC       40 
#define ALERTA_DESC     120 // 2 mins 

// Índices das colunas 
#define COL_QUANTIDADE  0   
#define COL_TEMPO       1 
#define COL_VIRAR       2   
#define COL_TEMPERATURA 3   
#define COL_VELOCIDADE  4 

// 1 = botão liga ao GND (pull-up interno)
// 0 = botão liga ao 3,3 V (pull-down interno)
#define BTN_ACTIVE_LOW  1

#define BTN_LIGAR        (1u << 5)    // PB5
#define BTN_MAIS_TEMP    (1u << 6)    // PB6
#define BTN_MENOS_TEMP   (1u << 7)    // PB7
#define BTN_MAIS         (1u << 8)    // PB8
#define BTN_MENOS        (1u << 9)    // PB9
#define BTN_RECEITA      (1u << 10)   // PB10
#define BTN_MASK    (BTN_LIGAR |  BTN_MAIS_TEMP | BTN_MENOS_TEMP | BTN_MAIS | BTN_MENOS | BTN_RECEITA)

// Do LCD 
#define LCD_I2C_ADDR      (0x27 << 1)
#define LCD_BACKLIGHT     0x08
#define LCD_ENABLE        0x04
#define LCD_RS_CMD        0x00
#define LCD_RS_DATA       0x01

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
  uint8_t Pos_Receita = 0,  n_incremento = 0, flag_virar =0; 
  uint16_t Vel_ventilador = 0, Temperatura =0; 
  uint32_t Tempo = 0; 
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
    
    LCD_Clear();
    LCD_SetCursor(0, 0);      // Linha 0, coluna 0
    LCD_Print("Ajuste Manual");
    LCD_SetCursor(1, 0);      // Linha 1, coluna 0
    LCD_Print("Descongelar");
    
    // Fiz esse while para ficar no menu de funções até ter uma resposta esperada 
    while (1){
      // Pensei só pela posição que ele da na interface dele la, que seria a gente escolhendo conforme a posição 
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

    // Switch case para determinação dos paramtros que vao ser usados a seguir 
    switch (funcao){ 
      case 0 :
        //Funções ajuste manual  
        Tempo = Tempo_Manual();
        Temperatura = Temperatura_Manual();
        Vel_ventilador = VENT_PADRAO ; 
        //Continuar com as funções de processo 

        break; 
      case 1: 
        //Funções Descongelar
        Temperatura = TEMP_DESC;
        Vel_ventilador = VENT_DESC;  

        break; 
      case 2:
        //Funções Receitas 
        Pos_Receita = Escolhe_Receita();
        n_incremento = Altera_Quantidade (Dados_da_Receita[Pos_Receita][COL_QUANTIDADE]);
        Tempo = Soma_tempo(Dados_da_Receitas[Pos_Receita][COL_TEMPO], n_incremento);
        Temperatura = Dados_da_Receitas[Pos_Receita][COL_TEMPERATURA]; 
        // Eu não sei se o limite do ventilador é 100%, mas nos slides dele o "calculo" de exemplo ta errado 
        Vel_ventilador = Soma_velocidade(Dados_da_Receitas[Pos_Receita][COL_VELOCIDADE], n_incremento);
        flag_virar = Dados_da_Receitas[Pos_Receita][COL_VIRAR];

        break; 
      default: 
        //Deu errado fodeu
        LCD_Clear();
        LCD_SetCursor(0, 0);      // Linha 0, coluna 0
        LCD_Print("Opção invalida!");
        break;
    }
    //Da para fazer funções de Pré aquecimento, ventilador e cozimento generica que de pra usar nas três funções
    //Fazer uma condicional para entrar na função de Pré aquecimento, já que descongelar não entra nesse processo 
    // Eu não sei como fazer pra aceitar o potenciometro como uma possibilidade de variação de temperatura ...
    


    
  }
  /* USER CODE END 3 */
}

/* SystemClock_Config e MX_GPIO_Init ficam aqui embaixo, gerados pelo CubeMX */

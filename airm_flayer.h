// Header comum do projeto AiRM Flayer
// Todos os #define e prototipos compartilhados ficam aqui, para nao duplicar entre os .c

#ifndef AIRM_FLAYER_H
#define AIRM_FLAYER_H

#include "main.h"   // HAL (gerado pelo CubeMX)
#include <stdint.h>

/* ---------------------------------------------------------------------------
 * Receitas
 * ------------------------------------------------------------------------- */
#define NUM_RECEITAS     7
#define NUM_COLUNAS      5

// Indices das colunas da tabela de receitas
#define COL_QUANTIDADE  0
#define COL_TEMPO       1
#define COL_VIRAR       2
#define COL_TEMPERATURA 3
#define COL_VELOCIDADE  4

/* ---------------------------------------------------------------------------
 * Ventilacao (em %)
 * ------------------------------------------------------------------------- */
#define VENT_MAX         100
#define VENT_PASSO       5
#define VENT_PADRAO      80

/* ---------------------------------------------------------------------------
 * Quantidade (em g)
 * ------------------------------------------------------------------------- */
#define QTD_MAX         1500
#define QTD_PASSO       100

/* ---------------------------------------------------------------------------
 * Temperatura (em C)
 * ------------------------------------------------------------------------- */
#define TEMP_MIN        20     // PDF pag. 7: temperatura minima e 20 C
#define TEMP_MAX        220
#define TEMP_PASSO      5

/* ---------------------------------------------------------------------------
 * Tempo (em s)
 * ------------------------------------------------------------------------- */
#define TEMPO_MIN      0      // PDF: tempo minimo e 0 s
#define TEMPO_MAX      7200   // 2h em segundos
#define TEMPO_PASSO    30

/* ---------------------------------------------------------------------------
 * Funcao descongelar
 * ------------------------------------------------------------------------- */
#define TEMP_DESC       50
#define VENT_DESC       40
#define ALERTA_DESC     120   // 2 min

/* ---------------------------------------------------------------------------
 * Mapa de pinos - Blue Pill (STM32F103C8T6)
 * ---------------------------------------------------------------------------
 *  Item                       Pino         CubeMX
 *  -------------------------  -----------  ---------------------------------
 *  Botao 1 LIGAR/DESLIGAR     PB5          GPIO_Input (pull-up)
 *  Botao 2 TEMP+              PB12         GPIO_Input (pull-up)
 *  Botao 3 TEMP-              PB13         GPIO_Input (pull-up)
 *  Botao 4 TEMPO+             PB14         GPIO_Input (pull-up)
 *  Botao 5 TEMPO-             PB15         GPIO_Input (pull-up)
 *  Botao 6 RECEITAS           PB10         GPIO_Input (pull-up)
 *  LCD SCL / SDA (PCF8574)    PB6 / PB7    I2C1
 *  Maquete: potenciometro     PA0          ADC1_IN0
 *  Maquete: motor (fan)       PA6          TIM3_CH1 (PWM 8 ms)
 *  Maquete: botao da porta    PB11         GPIO_Input
 *  Aquecedor (osciloscopio)   PA7          TIM3_CH2 (PWM 8 ms)
 *  LED de alerta (+330 ohm)   PA1          GPIO_Output (acende em nivel ALTO)
 *  LED "ligado" (da placa)    PC13         GPIO_Output (acende em nivel BAIXO)
 *  Maquete: 3V3 / GND         3.3 / GND    -
 *
 *  Reservados / evitar:
 *  PA13 / PA14  -> SWDIO / SWCLK (gravacao) - deixar "Serial Wire" no CubeMX
 *  PB3 / PB4 / PA15 -> JTAG | PA11 / PA12 -> USB | PB2 -> BOOT1
 *  PC14 / PC15  -> cristal de 32 kHz
 * ------------------------------------------------------------------------- */

/* ---------------------------------------------------------------------------
 * Botoes (GPIOB)
 * ------------------------------------------------------------------------- */
// 1 = botao liga ao GND (pull-up interno)
// 0 = botao liga ao 3,3 V (pull-down interno)
#define BTN_ACTIVE_LOW  1

// Todos no GPIOB. PB6/PB7 ficam livres para o I2C1 do LCD.
#define BTN_LIGAR        (1u << 5)    // PB5
#define BTN_MAIS_TEMP    (1u << 12)   // PB12
#define BTN_MENOS_TEMP   (1u << 13)   // PB13
#define BTN_MAIS         (1u << 14)   // PB14
#define BTN_MENOS        (1u << 15)   // PB15
#define BTN_RECEITA      (1u << 10)   // PB10
#define BTN_MASK    (BTN_LIGAR | BTN_MAIS_TEMP | BTN_MENOS_TEMP | BTN_MAIS | BTN_MENOS | BTN_RECEITA)

/* ---------------------------------------------------------------------------
 * Tecla LIGAR/DESLIGAR (PDF pag. 5 e 6) - tempos em ms
 * ------------------------------------------------------------------------- */
#define LIGAR_T_DEBOUNCE  30     // menos que isso e ruido do botao
#define LIGAR_T_TOQUE     1000   // soltou antes disso = toque (inicia/pausa/retoma)
#define LIGAR_T_LIGA      2000   // segurar 2 s liga
#define LIGAR_T_DESLIGA   3000   // segurar 3 s desliga (cancela o programa)

// Eventos devolvidos por btn_ligar_evento()
#define LIGAR_NADA        0
#define LIGAR_TOQUE       1
#define LIGAR_SEGURA_2S   2
#define LIGAR_SEGURA_3S   3

/* ---------------------------------------------------------------------------
 * Sensor de porta (botao da maquete)
 * ------------------------------------------------------------------------- */
#define PORTA_PORT       GPIOB
#define PORTA_PIN        GPIO_PIN_11
// Medir com multimetro e ajustar:
// 1 = botao liga o pino ao GND (usar pull-up)
// 0 = botao liga o pino ao 3V3 (usar pull-down)
#define PORTA_ACTIVE_LOW 1
// Testar na maquete e ajustar:
// 1 = botao acionado significa porta FECHADA
// 0 = botao acionado significa porta ABERTA
#define PORTA_FECHADA_ACIONADO 1
#define PORTA_T_DEBOUNCE 30    // ms que a leitura tem que ficar estavel

/* ---------------------------------------------------------------------------
 * LEDs
 * ------------------------------------------------------------------------- */
#define LED_ALERTA_PORT  GPIOA
#define LED_ALERTA_PIN   GPIO_PIN_1     // acende em nivel ALTO
#define LED_LIGADO_PORT  GPIOC
#define LED_LIGADO_PIN   GPIO_PIN_13    // LED da placa, acende em nivel BAIXO
#define LED_T_PISCA      250            // ms entre piscadas do alerta (fim do ciclo)
#define LED_T_PISCA_DESC 500            // ms entre piscadas no alerta do descongelar (mais lento)
#define LED_T_PISCA_VIRAR 100           // ms entre piscadas no alerta de virar (mais rapido)

// Tempo que a mensagem "Ajuste bloqueado" fica na tela (ms)
#define AVISO_T_MS       1500

/* ---------------------------------------------------------------------------
 * Sensor de temperatura (potenciometro da maquete) - PA0 / ADC1_IN0
 * 0 V = 20 C | 3,3 V = 220 C (PDF pag. 15)
 * ------------------------------------------------------------------------- */
#define POT_ADC_CANAL    ADC_CHANNEL_0
#define POT_TEMP_MIN     20
#define POT_TEMP_MAX     220
#define ADC_MAX          4095           // ADC de 12 bits

/* ---------------------------------------------------------------------------
 * PWM - TIM3, periodo de 8 ms (PDF pag. 12 e 13)
 * 72 MHz / (71 + 1) = 1 MHz -> 8000 contagens = 8 ms
 * ------------------------------------------------------------------------- */
#define PWM_PRESCALER    71
#define PWM_PERIODO      7999           // ARR (Counter Period no CubeMX)
#define PWM_CANAL_FAN    TIM_CHANNEL_1  // PA6 -> motor da maquete
#define PWM_CANAL_AQUEC  TIM_CHANNEL_2  // PA7 -> osciloscopio

// Controle do aquecedor: duty = AQ_DUTY_MANTER + (alvo - atual) * AQ_GANHO_X10 / 10
// Com 30 e 35: 100% quando falta 20 C ou mais, 30% no alvo, 0% quando passa ~9 C
#define AQ_DUTY_MANTER   30             // % no alvo
#define AQ_GANHO_X10     35             // 3,5 % por grau C
#define AQ_PASSO_QTD     5              // +5 % do duty a cada 100 g acima da receita

/* ---------------------------------------------------------------------------
 * Pre-aquecimento (PDF pag. 10)
 * ------------------------------------------------------------------------- */
#define PREAQ_T_MIN_MS   20000          // rampa minima de 20 s

/* ---------------------------------------------------------------------------
 * Perifericos definidos no main.c (CubeMX)
 * ------------------------------------------------------------------------- */
extern I2C_HandleTypeDef hi2c1;   // LCD
extern ADC_HandleTypeDef hadc1;   // potenciometro (habilitar ADC1 IN0 no CubeMX)
extern TIM_HandleTypeDef htim3;   // PWM fan + aquecedor (habilitar TIM3 CH1/CH2 no CubeMX)

/* ---------------------------------------------------------------------------
 * Dados das receitas (Altera_Quantidade.c)
 * ------------------------------------------------------------------------- */
extern const uint16_t Dados_da_Receita[NUM_RECEITAS][NUM_COLUNAS];
extern const char *const Nome_da_Receita[NUM_RECEITAS];

/* ---------------------------------------------------------------------------
 * Prototipos
 * ------------------------------------------------------------------------- */
// Botoes_Ajuste_Manual.c
void     btn_init(void);
uint8_t  btn_pressed(uint16_t pin);
uint8_t  btn_click(uint16_t pin, uint8_t *ant);
uint8_t  btn_ajuste_click(void);
uint8_t  btn_ligar_evento(void);
void     btn_ligar_consumir(void);
uint8_t  Verifica_Desligar(void);
extern uint8_t Pedido_Desligar;   // 1 = usuario segurou LIGAR 3 s dentro de um menu
void     porta_init(void);
uint8_t  porta_fechada(void);     // 1 = porta fechada (ja com debounce)
void     Exibir_Ajuste_Manual (uint16_t Quantidade, uint8_t Tipo); 
uint16_t Tempo_Manual(void);
uint16_t Temperatura_Manual(void);

// Altera_Quantidade.c
uint32_t Soma_tempo(uint16_t tempo_s, int8_t min_acrescidos);
uint16_t Soma_velocidade(uint16_t velocidade, int8_t acrescimo);
void     Exibir_Quantidade_Atual(uint16_t Quantidade);
int8_t   Altera_Quantidade(uint16_t Quantidade_Fixa);
void     Exibir_Menu_Receitas(uint8_t pos);
uint8_t  Escolhe_Receita(void);

// Sensor_Temperatura.c
uint16_t ADC_Ler_Pot(void);
uint16_t ADC_Para_Temperatura(uint16_t adc);
uint16_t Le_Temperatura(void);

// Atuadores_PWM.c
void     PWM_Init(void);
void     PWM_Fan(uint8_t pct);
void     PWM_Aquecedor(uint8_t pct);
uint8_t  Duty_Aquecedor(uint16_t atual, uint16_t alvo);
uint8_t  Duty_Com_Quantidade(uint8_t duty, int8_t n_incremento);
uint16_t Alvo_Rampa(uint16_t t0, uint16_t tf, uint32_t ms);
void     LED_Init(void);
void     LED_Alerta(uint8_t ligar);
void     LED_Ligado(uint8_t ligar);

// LCD.c
void LCD_Init(void);
void LCD_Clear(void);
void LCD_Home(void);
void LCD_SetCursor(uint8_t lin, uint8_t col);
void LCD_Print(const char *str);
void LCD_Backlight(uint8_t ligar);

#endif /* AIRM_FLAYER_H */

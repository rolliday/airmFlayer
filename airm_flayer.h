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
#define QTD_MIN         100
#define QTD_PASSO       100

/* ---------------------------------------------------------------------------
 * Temperatura (em C)
 * ------------------------------------------------------------------------- */
#define TEMP_MIN        20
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
 *  PB6  / PB7   -> I2C1 SCL / SDA (LCD com modulo PCF8574) - NAO usar p/ botoes
 *  PA13 / PA14  -> SWDIO / SWCLK (gravacao/debug) - deixar "Serial Wire" no CubeMX
 *  PC13         -> LED da placa (acende com nivel BAIXO)
 *  PB3 / PB4    -> pinos de JTAG por padrao - evitar
 *
 *  Botoes (GPIOB, entrada):
 *  PB5  LIGAR | PB12 TEMP+ | PB13 TEMP- | PB14 TEMPO+ | PB15 TEMPO- | PB10 RECEITA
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
 * Perifericos definidos no main.c (CubeMX)
 * ------------------------------------------------------------------------- */
extern I2C_HandleTypeDef hi2c1;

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

// LCD.c
void LCD_Init(void);
void LCD_Clear(void);
void LCD_Home(void);
void LCD_SetCursor(uint8_t lin, uint8_t col);
void LCD_Print(const char *str);

#endif /* AIRM_FLAYER_H */

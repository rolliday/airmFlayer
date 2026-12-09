// Inicializar os botoes

#include <stdint.h>
#include <stdio.h>    // sprintf
#include "airm_flayer.h"   // HAL, defines dos botoes e limites de tempo/temperatura

// Assumo que nao sei o que ta acontecendo, pois essa STM32CubeIDE e uma desgraca 
void btn_init(void){
    GPIO_InitTypeDef g = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    g.Pin  = BTN_MASK;
    g.Mode = GPIO_MODE_INPUT;
    #if BTN_ACTIVE_LOW
        g.Pull = GPIO_PULLUP;
    #else
        g.Pull = GPIO_PULLDOWN;
    #endif
    HAL_GPIO_Init(GPIOB, &g);
}

uint8_t btn_pressed(uint16_t pin){
    GPIO_PinState nivel = HAL_GPIO_ReadPin(GPIOB, pin);
    #if BTN_ACTIVE_LOW
        return (nivel == GPIO_PIN_RESET);
    #else
        return (nivel == GPIO_PIN_SET);
    #endif
}

/* retorna 1 uma unica vez por clique (borda + debounce) */
uint8_t btn_click(uint16_t pin, uint8_t *ant){
    uint8_t agora = btn_pressed(pin), clique = 0;
    if (agora && !*ant) {
        HAL_Delay(20);
        if (btn_pressed(pin)) clique = 1;
    }
    *ant = agora;
    return clique;
}

/* ---------------------------------------------------------------------------
 * Tecla LIGAR/DESLIGAR
 * Diferencia toque, segurar 2 s e segurar 3 s usando HAL_GetTick().
 * Nao trava o programa: tem que ser chamada a cada volta do loop.
 * ------------------------------------------------------------------------- */
static uint8_t  ligar_preso = 0;       // botao esta apertado agora?
static uint8_t  ligar_consumido = 0;   // evento ja foi usado: ignora ate soltar
static uint8_t  ligar_avisou_2s = 0;
static uint8_t  ligar_avisou_3s = 0;
static uint32_t ligar_inicio = 0;      // tick (ms) em que comecou a apertar

uint8_t btn_ligar_evento(void){
    uint32_t agora = HAL_GetTick();
    uint32_t duracao;
    uint8_t evento = LIGAR_NADA;

    if (btn_pressed(BTN_LIGAR)) {
        if (!ligar_preso) {            // acabou de apertar
            ligar_preso = 1;
            ligar_inicio = agora;
            ligar_avisou_2s = 0;
            ligar_avisou_3s = 0;
        }
        duracao = agora - ligar_inicio;
        if (!ligar_consumido) {
            if (duracao >= LIGAR_T_DESLIGA && !ligar_avisou_3s) {
                ligar_avisou_3s = 1;
                evento = LIGAR_SEGURA_3S;
            } else if (duracao >= LIGAR_T_LIGA && !ligar_avisou_2s) {
                ligar_avisou_2s = 1;
                evento = LIGAR_SEGURA_2S;
            }
        }
    } else if (ligar_preso) {          // acabou de soltar
        duracao = agora - ligar_inicio;
        ligar_preso = 0;
        if (!ligar_consumido && duracao >= LIGAR_T_DEBOUNCE && duracao < LIGAR_T_TOQUE) {
            evento = LIGAR_TOQUE;
        }
        ligar_consumido = 0;
    }
    return evento;
}

// Chamar depois de agir num evento de segurar, para o mesmo aperto nao gerar outro
// (ex.: ligou com 2 s e o dedo continua ate 3 s -> nao pode desligar)
void btn_ligar_consumir(void){
    ligar_consumido = 1;
}

// Usada dentro dos menus que travam (Tempo_Manual, Escolhe_Receita...):
// se o usuario segurar LIGAR 3 s, marca o pedido e o menu sai do loop
uint8_t Pedido_Desligar = 0;

uint8_t Verifica_Desligar(void){
    if (btn_ligar_evento() == LIGAR_SEGURA_3S) {
        btn_ligar_consumir();
        Pedido_Desligar = 1;
    }
    return Pedido_Desligar;
}

// Devolve 1 se algum botao de ajuste (TEMP+-, TEMPO+-, RECEITAS) foi clicado.
// Usada durante o preparo so para avisar que os ajustes estao bloqueados (PDF pag. 7 e 8).
uint8_t btn_ajuste_click(void){
    static uint8_t ant[5] = {1, 1, 1, 1, 1};   // 1 = so conta clique depois de soltar
    uint8_t clique = 0;

    if (btn_click(BTN_MAIS_TEMP,  &ant[0])) clique = 1;
    if (btn_click(BTN_MENOS_TEMP, &ant[1])) clique = 1;
    if (btn_click(BTN_MAIS,       &ant[2])) clique = 1;
    if (btn_click(BTN_MENOS,      &ant[3])) clique = 1;
    if (btn_click(BTN_RECEITA,    &ant[4])) clique = 1;
    return clique;
}

/* ---------------------------------------------------------------------------
 * Sensor de porta (botao da maquete, PB11) - PDF pag. 9
 * ------------------------------------------------------------------------- */
void porta_init(void){
    GPIO_InitTypeDef g = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    g.Pin  = PORTA_PIN;
    g.Mode = GPIO_MODE_INPUT;
    #if PORTA_ACTIVE_LOW
        g.Pull = GPIO_PULLUP;
    #else
        g.Pull = GPIO_PULLDOWN;
    #endif
    HAL_GPIO_Init(PORTA_PORT, &g);
}

// Debounce sem travar: so muda o resultado depois de PORTA_T_DEBOUNCE ms estavel.
// Comeca como "aberta" por seguranca.
static uint8_t  porta_estavel = 0;
static uint8_t  porta_lida = 0;
static uint32_t porta_t = 0;

uint8_t porta_fechada(void){
    uint32_t agora = HAL_GetTick();
    uint8_t acionado, fechada;

    #if PORTA_ACTIVE_LOW
        acionado = (HAL_GPIO_ReadPin(PORTA_PORT, PORTA_PIN) == GPIO_PIN_RESET);
    #else
        acionado = (HAL_GPIO_ReadPin(PORTA_PORT, PORTA_PIN) == GPIO_PIN_SET);
    #endif
    #if PORTA_FECHADA_ACIONADO
        fechada = acionado;
    #else
        fechada = !acionado;
    #endif

    if (fechada != porta_lida) {       // mudou: recomeca a contar
        porta_lida = fechada;
        porta_t = agora;
    } else if (agora - porta_t >= PORTA_T_DEBOUNCE) {
        porta_estavel = fechada;
    }
    return porta_estavel;
}

// Pretendo fazer as funcoes que acrescem ou descrescem temp e tempo
// Tem que desenvolver o botao de "ok", se vai ser o ligar ou se vai ser o receitas
// Botei o receita por comodismo de nao ter que cuidar tempo apertado 

// Fiz uma só pras duas pq ela tem o msm formato, usei como base a que foi mexida anterirmente 
void Exibir_Ajuste_Manual (uint16_t Quantidade, uint8_t Tipo ) {
    LCD_Clear();
    LCD_SetCursor(0, 0);
    char texto[17];   // 16 colunas + '\0'

    if ( Tipo == 0){
        // Mostra mm:ss, porque o passo e de 30 s (so minutos mostraria 0:30 como "0")
        LCD_Print("Tempo (mm:ss):");

        sprintf(texto, " %u:%02u", (unsigned)(Quantidade / 60), (unsigned)(Quantidade % 60));

        LCD_SetCursor(1, 0);   // (linha, coluna)
        LCD_Print(texto);

    }else if (Tipo ==1){
        // 0xDF e o simbolo de grau na tabela de caracteres do LCD (HD44780);
        // o "°" do arquivo-fonte vira 2 bytes errados. Texto com 15 colunas (cabe em 16)
        LCD_Print("Temperatura \xDF" "C:");

        sprintf(texto, " %u", (unsigned)Quantidade);
    
        LCD_SetCursor(1, 0);   // (linha, coluna)
        LCD_Print(texto);
    }
}

uint16_t Tempo_Manual(void) {
     uint8_t tempo_mais = 1, tempo_menos = 1, verif = 1; // 1 = so conta clique depois de soltar
     uint16_t tempo_manual_s = TEMPO_MIN;
     uint8_t atualizar = 1;

     while (1) {
          if (Verifica_Desligar()) break; // segurou LIGAR 3 s
          if (atualizar) {
              Exibir_Ajuste_Manual (tempo_manual_s, 0); 
              atualizar = 0;
          }
          if (btn_click(BTN_MAIS, &tempo_mais) == 1) {
               if (tempo_manual_s + TEMPO_PASSO <= TEMPO_MAX) {
                    tempo_manual_s += TEMPO_PASSO;
                    atualizar = 1;
               }else{
                   tempo_manual_s = TEMPO_MAX;
                   atualizar = 1;
                   
               }
          }
          if (btn_click(BTN_MENOS, &tempo_menos) == 1) {
               if (tempo_manual_s >= (uint16_t)(TEMPO_MIN + TEMPO_PASSO)) {
                    tempo_manual_s -= TEMPO_PASSO;
                    atualizar = 1;
               }else{
                   tempo_manual_s = TEMPO_MIN;
                   atualizar = 1;
                   
               }
          }
          if (btn_click(BTN_RECEITA, &verif) == 1) {
               break; // confirmou: sai do loop
          }
     }
     return tempo_manual_s;
}

uint16_t Temperatura_Manual(void) {
     uint8_t temp_mais = 1, temp_menos = 1, verif = 1;  // 1 = so conta clique depois de soltar
     uint16_t temp_manual_c = TEMP_MIN;
     uint8_t atualizar = 1;

     while (1) {
          if (Verifica_Desligar()) break; // segurou LIGAR 3 s
          if (atualizar) {
               Exibir_Ajuste_Manual (temp_manual_c, 1); 
               atualizar = 0;
          }
          if (btn_click(BTN_MAIS_TEMP, &temp_mais) == 1) {
               if (temp_manual_c + TEMP_PASSO <= TEMP_MAX) {
                    temp_manual_c += TEMP_PASSO;
                    atualizar = 1;
               }else{
                   temp_manual_c = TEMP_MAX;
                   atualizar = 1;
               }
          }
          if (btn_click(BTN_MENOS_TEMP, &temp_menos) == 1) {
               if (temp_manual_c >= (uint16_t)(TEMP_MIN + TEMP_PASSO)) {
                    temp_manual_c -= TEMP_PASSO;
                    atualizar = 1;
               }else{
                   temp_manual_c = TEMP_MIN;
                   atualizar = 1;
               }
          }
          if (btn_click(BTN_RECEITA, &verif) == 1) {
               break; // confirmou: sai do loop
          }
     }
     return temp_manual_c;
}

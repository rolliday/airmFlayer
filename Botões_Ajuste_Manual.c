// Inicializar os botões

#include "stm32f10x.h"
     
// 1 = botão liga ao GND (pull-up interno)
// 0 = botão liga ao 3,3 V (pull-down interno)
#define BTN_ACTIVE_LOW  1

#define BTN_LIGAR        (1u << 5)    // PB5
#define BTN_MAIS_TEMP    (1u << 6)    // PB6
#define BTN_MENOS_TEMP   (1u << 7)    // PB7
#define BTN_MAIS_TEMPO   (1u << 8)    // PB8
#define BTN_MENOS_TEMPO  (1u << 9)    // PB9
#define BTN_RECEITA      (1u << 10)   // PB10
#define BTN_MASK    (BTN_LIGAR |  BTN_MAIS_TEMP | BTN_MENOS_TEMP | BTN_MAIS_TEMPO | BTN_MENOS_TEMPO | BTN_RECEITA)

// Já defini os parametros do ajuste manual 
#define TEMP_MIN      20
#define TEMP_MAX      220
#define TEMP_PASSO    5

#define TEMPO_MIN      0
#define TEMPO_MAX      7200   // 2h em segundos 
#define TEMPO_PASSO    30

#define VENT_PADRAO   80

// Assumo que não sei o que ta acontecendo, pois essa STM32CubeIDE é uma desgraça 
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

/* retorna 1 uma única vez por clique (borda + debounce) */
uint8_t btn_click(uint16_t pin, uint8_t *ant){
    uint8_t agora = btn_pressed(pin), clique = 0;
    if (agora && !*ant) {
        HAL_Delay(20);
        if (btn_pressed(pin)) clique = 1;
    }
    *ant = agora;
    return clique;
}

// Pretendo fazer as funções que acrescem ou descrescem temp e tempo 
// Tem que desenvolver o botão de "ok", se vai ser o ligar ou se vai ser o receitas
// Botei o receita por comodismo de não ter que cuidar tempo apertado 
uint16_t Tempo_Manual(void){
     uint8_t tempo_mais = 0, tempo_menos = 0, verif = 0; // estado anterior de cada botão
     uint16_t tempo_manual_s = TEMPO_MIN, tempo_manual_min = TEMPO_MIN;
     // mostrar no display "Tempo escolhido: /nXX min", mostrar o tempo em minutos na interface

     while (1)
     {
          if (btn_click(BTN_MAIS_TEMPO, &tempo_mais) == 1 ) {
               if (tempo_manual_s + TEMPO_PASSO <= TEMPO_MAX) 
                    tempo_manual_s += TEMPO_PASSO;
                    // tempo_manual_min = tempo_manual_s / 60; 
                    // não da pra usar isso pq não tem ponto flutuante
                    // aqui você pode atualizar o display com o novo valor
          }
          if (btn_click(BTN_MENOS_TEMPO, &tempo_menos) == 1 ) {
               if (tempo_manual_s >= TEMPO_MIN + TEMPO_PASSO)
                    tempo_manual_s -= TEMPO_PASSO;
                    
                    // aqui também
          }
          if (btn_click(BTN_RECEITA, &verif) == 1 )  
               break;                         // confirmou: sai do loop
    }
     
     return tempo_manual_s;
}

uint16_t Temperatura_Manual(void){
     uint8_t temp_mais = 0, temp_menos = 0, verif = 0; // estado anterior de cada botão
     uint16_t temp_manual_c = TEMP_MIN;
     // mostrar no display "Temperatura escolhidoa: /nXX C"
     
     while (1)
     {
          if (btn_click(BTN_MAIS_TEMP, &temp_mais) == 1) {
               if (temp_manual_c + TEMP_PASSO <= TEMP_MAX)
                    temp_manual_c += TEMP_PASSO;
                    // aqui você pode atualizar o display com o novo valor
          }
          
          if (btn_click(BTN_MENOS_TEMP, &temp_menos) == 1){
               if (temp_manual_c >= TEMP_MIN + TEMP_PASSO)
                    temp_manual_c -= TEMP_PASSO;
                    // aqui também
          }
          
          if ((btn_click(BTN_RECEITA, &verif) == 1 ) 
               break;                         // confirmou: sai do loop
     }
     
     return temp_manual_c;
}

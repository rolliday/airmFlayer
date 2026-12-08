// Inicializar os botoes

#include <stdint.h>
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

// Pretendo fazer as funcoes que acrescem ou descrescem temp e tempo 
// Tem que desenvolver o botao de "ok", se vai ser o ligar ou se vai ser o receitas
// Botei o receita por comodismo de nao ter que cuidar tempo apertado 

// Fiz uma só pras duas pq ela tem o msm formato, usei como base a que foi mexida anterirmente 
void Exibir_Ajuste_Manual (uint16_t Quantidade, uint8_t Tipo ) {
    LCD_Clear();
    LCD_SetCursor(0, 0);
    char texto[17];   // 16 colunas + '\0'

    if ( Tipo == 0){ 
        Quantidade = Quantidade / 60; //tem que ver se o tempo for quebrado 
        LCD_Print("Tempo (min):");

        sprintf(texto, " %u", (unsigned)Quantidade);
    
        LCD_SetCursor(1, 0);   // (linha, coluna)
        LCD_Print(texto);
        
    }else if (Tipo ==1){  
        LCD_Print("Temperatura (°C):");

        sprintf(texto, " %u", (unsigned)Quantidade);
    
        LCD_SetCursor(1, 0);   // (linha, coluna)
        LCD_Print(texto);
    }
}

uint16_t Tempo_Manual(void) {
     uint8_t tempo_mais = 0, tempo_menos = 0, verif = 0;
     uint16_t tempo_manual_s = TEMPO_MIN;
     uint8_t atualizar = 1;

     while (1) {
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
     uint8_t temp_mais = 0, temp_menos = 0, verif = 0;
     uint16_t temp_manual_c = TEMP_MIN;
     uint8_t atualizar = 1;

     while (1) {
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

// PWM do ventilador e do aquecedor (PDF pag. 12 e 13)
// TIM3, periodo de 8 ms:  CH1 = PA6 -> motor da maquete | CH2 = PA7 -> aquecedor (osciloscopio)

#include <stdint.h>
#include "airm_flayer.h"   // HAL, extern htim3, PWM_* e AQ_*

// Converte % em valor do registrador de comparacao (CCR)
// 100% -> 8000 (> ARR = 7999): saida fica sempre em nivel alto
static uint32_t pct_para_ccr(uint8_t pct){
    if (pct > 100) pct = 100;
    return ((uint32_t)(PWM_PERIODO + 1) * pct) / 100;
}

// Liga os dois canais com duty 0 (chamar uma vez na inicializacao)
void PWM_Init(void){
    __HAL_TIM_SET_COMPARE(&htim3, PWM_CANAL_FAN, 0);
    __HAL_TIM_SET_COMPARE(&htim3, PWM_CANAL_AQUEC, 0);
    HAL_TIM_PWM_Start(&htim3, PWM_CANAL_FAN);
    HAL_TIM_PWM_Start(&htim3, PWM_CANAL_AQUEC);
}

void PWM_Fan(uint8_t pct){
    __HAL_TIM_SET_COMPARE(&htim3, PWM_CANAL_FAN, pct_para_ccr(pct));
}

void PWM_Aquecedor(uint8_t pct){
    __HAL_TIM_SET_COMPARE(&htim3, PWM_CANAL_AQUEC, pct_para_ccr(pct));
}

// Duty do aquecedor conforme a distancia ate a temperatura alvo (controle proporcional)
//   muito abaixo do alvo  -> 100%
//   no alvo               -> AQ_DUTY_MANTER (so repoe o calor perdido)
//   acima do alvo         -> diminui ate 0%
uint8_t Duty_Aquecedor(uint16_t atual, uint16_t alvo){
    int32_t erro = (int32_t)alvo - (int32_t)atual;            // positivo = falta calor
    int32_t duty = AQ_DUTY_MANTER + erro * AQ_GANHO_X10 / 10;

    if (duty > 100) duty = 100;
    if (duty < 0)   duty = 0;
    return (uint8_t)duty;
}

// Quantidade acima da receita aumenta a potencia do aquecedor (PDF pag. 18).
// O PDF nao da o valor; usamos a mesma regra da ventilacao:
// +AQ_PASSO_QTD % do duty calculado a cada 100 g acima (a temperatura alvo nao muda)
uint8_t Duty_Com_Quantidade(uint8_t duty, int8_t n_incremento){
    int32_t total = (int32_t)duty + (int32_t)duty * n_incremento * AQ_PASSO_QTD / 100;

    if (total > 100) total = 100;
    if (total < 0)   total = 0;
    return (uint8_t)total;
}

/* ---------------------------------------------------------------------------
 * LEDs - alerta (PA1, acende em nivel ALTO) e ligado (PC13, LED da placa, acende em nivel BAIXO)
 * ------------------------------------------------------------------------- */
void LED_Init(void){
    GPIO_InitTypeDef g = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    g.Mode  = GPIO_MODE_OUTPUT_PP;
    g.Pull  = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;

    g.Pin = LED_ALERTA_PIN;
    HAL_GPIO_Init(LED_ALERTA_PORT, &g);
    g.Pin = LED_LIGADO_PIN;
    HAL_GPIO_Init(LED_LIGADO_PORT, &g);

    LED_Alerta(0);
    LED_Ligado(0);
}

void LED_Alerta(uint8_t ligar){
    HAL_GPIO_WritePin(LED_ALERTA_PORT, LED_ALERTA_PIN, ligar ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void LED_Ligado(uint8_t ligar){
    HAL_GPIO_WritePin(LED_LIGADO_PORT, LED_LIGADO_PIN, ligar ? GPIO_PIN_RESET : GPIO_PIN_SET); // invertido
}

// Alvo do pre-aquecimento ao longo da rampa (PDF pag. 10):
// sobe em linha reta de t0 (temperatura ao iniciar) ate tf em PREAQ_T_MIN_MS
uint16_t Alvo_Rampa(uint16_t t0, uint16_t tf, uint32_t ms){
    if (t0 >= tf || ms >= PREAQ_T_MIN_MS) return tf;
    return (uint16_t)(t0 + (uint32_t)(tf - t0) * ms / PREAQ_T_MIN_MS);
}

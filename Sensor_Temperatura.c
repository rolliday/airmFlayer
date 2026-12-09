// Sensor de temperatura simulado pelo potenciometro da maquete (PDF pag. 15)
// PA0 / ADC1_IN0:  0 V = 20 C  |  3,3 V = 220 C

#include <stdint.h>
#include "airm_flayer.h"   // HAL, extern hadc1, POT_TEMP_MIN/MAX, ADC_MAX

#define ADC_AMOSTRAS  16   // media de varias leituras para o valor nao ficar pulando

// Faz uma conversao do ADC e devolve o valor bruto (0 a 4095)
uint16_t ADC_Ler_Pot(void){
    uint16_t valor = 0;

    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
        valor = (uint16_t)HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);
    return valor;
}

// Converte o valor do ADC para graus C (reta entre os dois pontos de calibracao)
uint16_t ADC_Para_Temperatura(uint16_t adc){
    uint32_t faixa = POT_TEMP_MAX - POT_TEMP_MIN;                  // 200 C
    uint32_t temp  = ((uint32_t)adc * faixa + ADC_MAX / 2) / ADC_MAX; // + metade = arredonda
    return (uint16_t)(POT_TEMP_MIN + temp);
}

// Le a temperatura atual em graus C (media de ADC_AMOSTRAS leituras)
uint16_t Le_Temperatura(void){
    uint32_t soma = 0;
    uint8_t i;

    for (i = 0; i < ADC_AMOSTRAS; i++) {
        soma += ADC_Ler_Pot();
    }
    return ADC_Para_Temperatura((uint16_t)(soma / ADC_AMOSTRAS));
}

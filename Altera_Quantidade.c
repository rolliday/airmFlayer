#include <stdint.h>

#define NUM_RECEITAS 7
#define NUM_COLUNAS  5

// %
#define VENT_MAX  100  
#define VENT_PASSO 5 
#define QTG_PASSO 100

// Índices das colunas 
#define COL_QUANTIDADE  0   
#define COL_TEMPO       1 
#define COL_VIRAR       2   
#define COL_TEMPERATURA 3   
#define COL_VELOCIDADE  4  

// Índices das linhas (receitas)
#define REC_BATATA   0
#define REC_COXINHA  1
#define REC_PEIXE    2
#define REC_CARNE    3
#define REC_PIZZA    4
#define REC_VEGETAIS 5
#define REC_BOLO     6

const uint16_t Dados_da_Reeceita[NUM_RECEITAS][NUM_COLUNAS] = {
    /* g    s  virar  °C   ar% */
    { 400,   240,   1,    200,  90 },   
    { 600,   300,   1,    200,  90 },   
    { 300,   150,   0,    180,  80 },  
    { 600,   300,   1,    180,  80 },   
    { 300,    60,   0,    180,  80 },   
    { 500,   180,   1,    180,  80 },   
    { 500,   300,   0,    160,  60 },   
};

// Os nomes ficam de fora pois são textos, conseguir usar no LCD 
const char *const Nome_da_Receita[NUM_RECEITAS] = {
    "Batata palito", 
    "Coxinha frango", 
    "Peixe", 
    "Carne",
    "Pizza", 
    "Vegetais", 
    "Bolo"
};

// Funções de mudança de tempo com a alteração da quantidade 
// Retorna en s para ajudar no timer
// Estou fazendo as funções pra ser bonito, mas da pra usar só as o que ta dentro 
uint32_t Soma_tempo(uint16_t tempo_s, uint16_t min_acrescidos) {
    return tempo_s + min_acrescidos * 60;
}

uint16_t Soma_velocidade(uint8_t velocidade, uint8_t acrescimo) {
    uint16_t vel_total = velocidade + acrescimo * 5;  

    if (vel_total > VENT_MAX)
        vel_total = VENT_MAX;

    return vel_total;
}

// Sendo n o numero de vezes que foi aumentado ou diminuido a quantidade 
uint32_t tempo_com_alt_qtg = Soma_tempo(Lista_de_Reeceitas[sel][COL_TEMPO], n_incremento); 

uint16_t ventilador_pct = Soma_velocidade(Lista_de_Reeceitas[sel][COL_VELOCIDADE], n_incremento);

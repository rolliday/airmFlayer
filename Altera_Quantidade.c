#include <stdint.h>
#include <stdio.h>   // sprintf
#include "airm_flayer.h"

const uint16_t Dados_da_Receita[NUM_RECEITAS][NUM_COLUNAS] = {
    /* g    s  virar  C   ar% */
    { 400,   240,   1,    200,  90 },   // Batata palito
    { 600,   300,   1,    200,  90 },   // Coxinha de frango
    { 300,   180,   0,    180,  80 },   // Peixe
    { 600,   300,   1,    180,  80 },   // Carne
    { 300,    60,   0,    180,  80 },   // Pizza
    { 500,   180,   1,    180,  80 },   // Vegetais
    { 500,   300,   0,    160,  60 },   // Bolo
};

// Os nomes ficam de fora pois sao textos, conseguir usar no LCD 
const char *const Nome_da_Receita[NUM_RECEITAS] = {
    "Batata palito", 
    "Coxinha frango", 
    "Peixe", 
    "Carne",
    "Pizza", 
    "Vegetais", 
    "Bolo"
};

// Funcoes de mudanca de tempo com a alteracao da quantidade 
// Retorna en s para ajudar no timer
// Estou fazendo as funcoes pra ser bonito, mas da pra usar so as o que ta dentro 
uint32_t Soma_tempo(uint16_t tempo_s, int8_t min_acrescidos) {
    int32_t total = (int32_t)tempo_s + (int32_t)min_acrescidos * 60;

    if (total < 0)   // evita "dar a volta" quando a quantidade diminui
        total = 0;

    return (uint32_t)total;
}

uint16_t Soma_velocidade(uint16_t velocidade, int8_t acrescimo) {
    int32_t vel_total = (int32_t)velocidade + (int32_t)velocidade * (int32_t)acrescimo * VENT_PASSO / 100;

    if (vel_total > VENT_MAX)
        vel_total = VENT_MAX;
    if (vel_total < 0)
        vel_total = 0;

    return (uint16_t)vel_total;
}

// Funcao de alterar qauntidade, tal qual os botoes do ajuste manual 
// Ainda nao tenho certeza se ela funciona, pois ela e utilizando a funcao de inicializacao de IA 
void Exibir_Quantidade_Atual (uint16_t Quantidade) {
    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_Print("Quantidade em g:");

    char texto[17];   // 16 colunas + '\0'
    sprintf(texto, " %u", (unsigned)Quantidade);

    LCD_SetCursor(1, 0);   // (linha, coluna)
    LCD_Print(texto);
}
// Funcao para alterar a quantidade 
// Eu acho que nao precisa guardar a info da quantidade feita e retorna somente o incremento ou decremento 
int8_t Altera_Quantidade (uint16_t Quantidade_Fixa){
    uint8_t estado_mais = 1, estado_menos = 1, verif = 1; // 1 = so conta clique depois de soltar
    int8_t variado = 0; 
    uint8_t atualizar = 1;
    uint16_t Quantidade_Atual = Quantidade_Fixa; 

    while(1){
        if (Verifica_Desligar()) break; // segurou LIGAR 3 s
        if (atualizar){
            Exibir_Quantidade_Atual(Quantidade_Atual); 
            atualizar = 0; 
        }
        if (btn_click(BTN_MAIS, &estado_mais) == 1 ){
            if (Quantidade_Atual + QTD_PASSO <= QTD_MAX){ 
                Quantidade_Atual += QTD_PASSO;
                variado ++;  
                atualizar = 1;
            }
        }
        if (btn_click(BTN_MENOS, &estado_menos) == 1){
            // Nao deixa ficar abaixo da quantidade da receita: o PDF (pag. 18) so define
            // o que fazer ACIMA dela, entao variado nunca fica negativo
            if (Quantidade_Atual >= Quantidade_Fixa + QTD_PASSO){
                Quantidade_Atual -= QTD_PASSO; 
                variado --;
                atualizar = 1;
            }  
        }
        if (btn_click(BTN_RECEITA, &verif) == 1)
               break; // confirmou: sai do loop
    }
    return variado; 
}

// O claude me deu essa funcao pra complementar a que fiz, mas nao fiz nada de incializacao do LCD
// Ainda nao tenho certeza se ela funciona, pois ela e utilizando a funcao de inicializacao de IA 
void Exibir_Menu_Receitas(uint8_t pos) {
    uint8_t prox = (pos + 1 < NUM_RECEITAS) ? (pos + 1) : 0;

    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_Print(">");
    LCD_Print(Nome_da_Receita[pos]);

    LCD_SetCursor(1, 0);   // (linha, coluna)
    LCD_Print(" ");
    LCD_Print(Nome_da_Receita[prox]);
}

// Funcao que retorna a posicao da receita escolhida na lista de nome de receitas, para utilizar na busca das infos 
uint8_t Escolhe_Receita (void) {
    uint8_t estado_sobe = 1, estado_desce = 1, verif = 1; // Para verificacao de estado do botao 
    uint8_t pos = 0; 
    uint8_t atualizar = 1; 

    while (1){
        if (Verifica_Desligar()) break; // segurou LIGAR 3 s
        if (atualizar) {
            Exibir_Menu_Receitas(pos);
            atualizar = 0;
        }
        if (btn_click(BTN_MENOS, &estado_desce) == 1 ){
            pos ++; 
             if (pos >= NUM_RECEITAS){
                pos = 0; // Retorna pra primeira receita 
            }
            atualizar = 1; 
        }
        if (btn_click(BTN_MAIS, &estado_sobe) == 1){
           if (pos == 0) {
                pos = NUM_RECEITAS - 1; // Retorna pra ultima receita
            } else {
                pos--;
            }
            atualizar = 1;
        }
        if (btn_click(BTN_RECEITA, &verif) == 1 ) 
               break;                         // confirmou: sai do loop
    }
    return pos; 
}

//Falta as funcoes de timer para aplicar a variacao do tempo e do duty cycle do ventilador

#include <stdint.h>

#define NUM_RECEITAS 7
#define NUM_COLUNAS  5

// %
#define VENT_MAX  100  
#define VENT_PASSO 5 
#define QTD_MAX 1500
#define QTD_MIN 100
#define QTD_PASSO 100

// Índices das colunas 
#define COL_QUANTIDADE  0   
#define COL_TEMPO       1 
#define COL_VIRAR       2   
#define COL_TEMPERATURA 3   
#define COL_VELOCIDADE  4  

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

uint16_t Soma_velocidade(uint16_t velocidade, uint16_t acrescimo) {
    uint16_t vel_total = velocidade + acrescimo * 5;  

    if (vel_total > VENT_MAX)
        vel_total = VENT_MAX;

    return vel_total;
}

// Função de alterar qauntidade, tal qual os botões do ajuste manual 
// Ainda não tenho certeza se ela funciona, pois ela é utilizando a função de inicialização de IA 
void Exibir_Quantidade_Atual (uint16_t Quantidade) {
    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_Print("Quantidade em g:");

    LCD_SetCursor(0, 1);
    LCD_Print(" ");
    LCD_Print(Quantidade);
}
// Função para alterar a quantidade 
// Eu acho que não precisa guardar a info da quantidade feita e retorna somente o incremento ou decremento 
int8_t Altera_Quantidade (uint16_t Quantidade_Fixa){
    uint8_t estado_mais = 0, estado_menos = 0, verif = 0;
    int8_t variado = 0; 
    uint8_t atualizar = 1;
    uint16_t Quantidade_Atual = Quantidade_Fixa; 

    while(1){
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
            if (Quantidade_Atual >= QTD_PASSO + QTD_MIN){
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

// O claude me deu essa função pra complementar a que fiz, mas não fiz nada de incialização do LCD
// Ainda não tenho certeza se ela funciona, pois ela é utilizando a função de inicialização de IA 
void Exibir_Menu_Receitas(uint8_t pos) {
    uint8_t prox = (pos + 1 < NUM_RECEITAS) ? (pos + 1) : 0;

    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_Print(">");
    LCD_Print(Nome_da_Receita[pos]);

    LCD_SetCursor(0, 1);
    LCD_Print(" ");
    LCD_Print(Nome_da_Receita[prox]);
}

// Função que retorna a posição da receita escolhida na lista de nome de receitas, para utilizar na busca das infos 
uint8_t Escolhe_Receita (void) {
    uint8_t estado_sobe = 0, estado_desce = 0, verif = 0; // Para verificação de estado do botão 
    uint8_t pos = 0; 
    uint8_t atualizar = 1; 

    while (1){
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
                pos = NUM_RECEITAS - 1; // Retorna pra última receita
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

//Falta as funções de timer para aplicar a variação do tempo e do duty cycle do ventilador

//Como implementar as funções 
uint8_t Pos_Receita = Escolhe_Receita(); 

uint32_t tempo_com_alt_qtg = Soma_tempo(Dados_da_Reeceitas[Pos_Receita][COL_TEMPO], n_incremento); 

uint16_t ventilador_pct = Soma_velocidade(Dados_da_Reeceitas[Pos_Receita][COL_VELOCIDADE], n_incremento);

int8_t n_incremento = Altera_Quantidade (Dados_da_Receita[Pos_Receita][COL_QUANTIDADE]); 



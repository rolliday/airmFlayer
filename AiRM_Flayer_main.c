// So criando pra tentar organizar as ideias

/* USER CODE BEGIN Header */
/* Cabecalho do arquivo (opcional) */
/* USER CODE END Header */

#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* Seus #include extras (ex.: <stdint.h>, <stdbool.h>, <stdio.h>, LCD, etc.) */
#include <stdint.h>
#include <stdio.h>         // sprintf
#include "airm_flayer.h"   // defines, dados das receitas e prototipos comuns
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
// Estados da maquina (PDF pag. 5, 6 e 9)
typedef enum {
  EST_DESLIGADO,     // tela apagada, espera segurar LIGAR 2 s
  EST_MENU,          // escolhe manual / descongelar / receitas
  EST_PRONTO,        // programa escolhido, espera toque em LIGAR para iniciar
  EST_PREAQUEC,      // so aquecedor ate chegar na temperatura
  EST_COZINHANDO,    // ventilador + aquecedor, contando o tempo
  EST_PAUSADO,       // tudo desligado, toque em LIGAR retoma
  EST_FIM            // terminou, alerta e volta pro menu
} Estado;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* Os #define do projeto ficam em airm_flayer.h */
// Funcoes escolhidas no menu
#define FUNC_NENHUMA      0
#define FUNC_MANUAL       1
#define FUNC_DESCONGELAR  2
#define FUNC_RECEITA      3
/* USER CODE END PD */

/* Private variables ---------------------------------------------------------*/
// Gerado pelo CubeMX ao habilitar o I2C1 (usado pelo LCD.c)
I2C_HandleTypeDef hi2c1;
// Gerado pelo CubeMX ao habilitar o ADC1 IN0 (usado pelo Sensor_Temperatura.c)
ADC_HandleTypeDef hadc1;
// Gerado pelo CubeMX ao habilitar o TIM3 CH1/CH2 em PWM (usado pelo Atuadores_PWM.c)
TIM_HandleTypeDef htim3;

/* USER CODE BEGIN PV */
/* Suas variaveis globais (ex.: lista de receitas, estado atual) */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);   // Gerado pelo CubeMX ao habilitar o I2C1
static void MX_ADC1_Init(void);   // Gerado pelo CubeMX ao habilitar o ADC1
static void MX_TIM3_Init(void);   // Gerado pelo CubeMX ao habilitar o TIM3
/* USER CODE BEGIN PFP */
static void Atuadores_Desligar(void);
static void Exibir_Tela(const char *linha0, const char *linha1);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

// Desliga ventilador e aquecedor (pausa, desligar, fim)
static void Atuadores_Desligar(void){
  PWM_Fan(0);
  PWM_Aquecedor(0);
  LED_Alerta(0);
}

// Limpa o LCD e escreve as duas linhas
static void Exibir_Tela(const char *linha0, const char *linha1){
  LCD_Clear();
  LCD_SetCursor(0, 0);
  LCD_Print(linha0);
  LCD_SetCursor(1, 0);
  LCD_Print(linha1);
}

/* USER CODE END 0 */

int main(void)
{
  /* USER CODE BEGIN 1 */
  uint8_t estado_mais = 1, estado_menos = 1, estado_rec = 1; // botoes do menu inicial
  uint8_t funcao = FUNC_NENHUMA;
  uint8_t Pos_Receita = 0, flag_virar = 0;
  int8_t n_incremento = 0; // pode ser negativo se a quantidade diminuir
  uint16_t Vel_ventilador = 0, Temperatura = 0;
  uint32_t Tempo = 0;

  Estado estado = EST_DESLIGADO;
  Estado estado_antes_pausa = EST_DESLIGADO; // para onde voltar ao retomar
  uint8_t entrar = 1;   // 1 = acabou de entrar no estado (desenhar tela uma vez)
  uint8_t ev;           // evento da tecla LIGAR nesta volta do loop
  uint8_t porta = 0, porta_ant = 0; // 1 = porta fechada
  uint16_t temp_atual = POT_TEMP_MIN;  // temperatura lida do potenciometro (C)
  uint16_t temp_tela = 0;              // ultimo valor escrito no LCD
  uint32_t t_leitura = 0;              // tick da ultima leitura do ADC
  uint16_t temp_inicial = 0;           // temperatura ao iniciar o pre-aquecimento (inicio da rampa)
  uint32_t preaq_ms = 0;               // tempo de pre-aquecimento ja passado (nao conta pausa)
  uint32_t coz_ms = 0;                 // tempo de cozimento ja passado (nao conta pausa)
  uint32_t mostrar_s;                  // segundos mostrados no LCD (restante ou decorrido)
  uint32_t t_ult = 0;                  // tick da volta anterior do loop (para somar tempo)
  uint32_t seg_tela = 0;               // segundos ja escritos no LCD
  uint32_t agora;
  uint32_t t_pisca = 0;                // tick da ultima troca do LED de alerta
  uint8_t  led_aceso = 0;
  uint8_t  aviso = 0;                  // 1 = "Ajuste bloqueado" esta na linha 1 do LCD
  uint32_t t_aviso = 0;                // tick em que o aviso apareceu
  uint8_t  desc_pergunta = 0;          // 1 = descongelar perguntando se continua (alerta ativo)
  uint8_t  desc_rec = 1;               // estado anterior do RECEITAS na pergunta
  uint32_t desc_prox_ms = 0;           // coz_ms em que sai o proximo alerta do descongelar
  uint8_t  virar_avisado = 0;          // 1 = alerta de virar ja saiu neste programa
  uint8_t  virar_alerta = 0;           // 1 = alerta de virar ativo agora
  char texto[32];       // 16 colunas + folga (o sprintf nao estoura se um valor vier maior)
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  /* USER CODE BEGIN Init */
  /* Codigo extra logo apos HAL_Init() */
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
  /* USER CODE BEGIN SysInit */
  /* Codigo extra apos configurar o clock */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
  HAL_ADCEx_Calibration_Start(&hadc1);   // calibra o ADC uma vez ao ligar (STM32F1)
  PWM_Init();                            // TIM3 CH1/CH2 rodando com duty 0
  btn_init();
  porta_init();
  LED_Init();
  LCD_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    /* USER CODE BEGIN 3 */
    ev = btn_ligar_evento();

    // Segurar LIGAR 3 s desliga (e cancela o programa) de qualquer estado ligado
    if (estado != EST_DESLIGADO && ev == LIGAR_SEGURA_3S) {
      btn_ligar_consumir();
      estado = EST_DESLIGADO;
      entrar = 1;
    }

    // PDF pag. 9: nenhuma etapa roda com a porta aberta -> abrir a porta pausa
    porta = porta_fechada();
    if ((estado == EST_PREAQUEC || estado == EST_COZINHANDO) && !porta) {
      estado_antes_pausa = estado;
      estado = EST_PAUSADO;
      entrar = 1;
      virar_alerta = 0;   // abriu a porta para virar: o alerta de virar ja cumpriu o papel
    }
    // Nas telas que mostram o estado da porta, redesenha quando ela muda
    if ((estado == EST_PRONTO || estado == EST_PAUSADO) && porta != porta_ant) {
      entrar = 1;
    }
    porta_ant = porta;

    // PDF pag. 7 e 8: ajustes so funcionam sem produto em preparo.
    // Os ajustes so sao lidos no MENU; aqui so avisa que estao bloqueados.
    // (durante a pergunta do descongelar o RECEITAS e a resposta, e durante o alerta
    //  de virar a linha 1 esta ocupada, entao nao entra aqui)
    if ((estado == EST_PREAQUEC || estado == EST_COZINHANDO || estado == EST_PAUSADO)
        && !desc_pergunta && !virar_alerta && btn_ajuste_click()) {
      LCD_SetCursor(1, 0);
      LCD_Print("Ajuste bloqueado");
      aviso = 1;
      t_aviso = HAL_GetTick();
    }
    if (aviso && HAL_GetTick() - t_aviso >= AVISO_T_MS) {   // tempo do aviso acabou
      aviso = 0;
      temp_tela = 0xFFFF;               // pre-aquec./cozinhando: reescreve a temperatura
      if (estado == EST_PAUSADO) entrar = 1;   // pausado: redesenha a tela
    }

    // Le a temperatura (potenciometro) a cada 100 ms
    if (HAL_GetTick() - t_leitura >= 100) {
      t_leitura = HAL_GetTick();
      temp_atual = Le_Temperatura();
    }

    switch (estado) {

      case EST_DESLIGADO:
        if (entrar) {
          Atuadores_Desligar();
          LED_Ligado(0);                  // LED de estado "ligado" apaga
          LCD_Clear();
          LCD_Backlight(0);
          entrar = 0;
        }
        if (ev == LIGAR_SEGURA_2S) {      // segurar 2 s liga
          btn_ligar_consumir();
          LED_Ligado(1);                  // LED de estado "ligado" (PC13) acende
          LCD_Backlight(1);
          Exibir_Tela("   AiRM Flyer", "");
          HAL_Delay(1000);
          estado = EST_MENU;
          entrar = 1;
        }
        break;

      case EST_MENU:
        if (entrar) {
          Exibir_Tela("+ Ajuste Manual", "- Descongelar");
          estado_mais = estado_menos = estado_rec = 1; // so conta clique depois de soltar
          entrar = 0;
        }
        // Escolha pela posicao na tela: TEMPO+ = manual, TEMPO- = descongelar, RECEITAS = receitas
        funcao = FUNC_NENHUMA;
        if (btn_click(BTN_MAIS, &estado_mais) == 1)    funcao = FUNC_MANUAL;
        if (btn_click(BTN_MENOS, &estado_menos) == 1)  funcao = FUNC_DESCONGELAR;
        if (btn_click(BTN_RECEITA, &estado_rec) == 1)  funcao = FUNC_RECEITA;
        if (funcao == FUNC_NENHUMA) break;

        // Os menus abaixo travam ate confirmar; segurar LIGAR 3 s sai deles (Pedido_Desligar)
        Pedido_Desligar = 0;
        flag_virar = 0;
        n_incremento = 0;     // manual e descongelar nao tem quantidade (nao herda da receita anterior)
        switch (funcao) {
          case FUNC_MANUAL:
            Tempo = Tempo_Manual();
            if (!Pedido_Desligar) Temperatura = Temperatura_Manual();
            Vel_ventilador = VENT_PADRAO;   // PDF pag. 7: ventilador padrao 80%
            break;
          case FUNC_DESCONGELAR:
            Temperatura = TEMP_DESC;
            Vel_ventilador = VENT_DESC;
            Tempo = ALERTA_DESC;            // intervalo entre alertas, nao tem fim definido
            break;
          case FUNC_RECEITA:
            Pos_Receita = Escolhe_Receita();
            if (Pedido_Desligar) break;
            n_incremento = Altera_Quantidade(Dados_da_Receita[Pos_Receita][COL_QUANTIDADE]);
            Tempo = Soma_tempo(Dados_da_Receita[Pos_Receita][COL_TEMPO], n_incremento);
            Temperatura = Dados_da_Receita[Pos_Receita][COL_TEMPERATURA];
            Vel_ventilador = Soma_velocidade(Dados_da_Receita[Pos_Receita][COL_VELOCIDADE], n_incremento);
            flag_virar = Dados_da_Receita[Pos_Receita][COL_VIRAR];
            break;
        }

        if (Pedido_Desligar) {
          Pedido_Desligar = 0;
          estado = EST_DESLIGADO;
        } else {
          estado = EST_PRONTO;
        }
        entrar = 1;
        break;

      case EST_PRONTO:
        if (entrar) {
          if (funcao == FUNC_DESCONGELAR) {
            sprintf(texto, "Descongelar %uC", (unsigned)Temperatura);
          } else {
            sprintf(texto, "%uC  %02lu:%02lu", (unsigned)Temperatura,
                    (unsigned long)(Tempo / 60), (unsigned long)(Tempo % 60));
          }
          Exibir_Tela(texto, porta ? "LIGAR p/ iniciar" : "Feche a porta!");
          entrar = 0;
        }
        if (ev == LIGAR_TOQUE && porta) { // PDF pag. 6: toque em LIGAR inicia o programa
          // Contadores zerados aqui (e nao no "entrar" dos estados),
          // senao reiniciariam toda vez que retomar da pausa
          preaq_ms = 0;
          temp_inicial = temp_atual;
          coz_ms = 0;
          desc_pergunta = 0;
          desc_prox_ms = (uint32_t)ALERTA_DESC * 1000;   // primeiro alerta do descongelar aos 2 min
          virar_avisado = 0;
          virar_alerta = 0;
          // Descongelar nao tem pre-aquecimento (PDF pag. 17)
          estado = (funcao == FUNC_DESCONGELAR) ? EST_COZINHANDO : EST_PREAQUEC;
          entrar = 1;
        }
        break;

      case EST_PREAQUEC:
        agora = HAL_GetTick();
        if (entrar) {
          Exibir_Tela("", "");
          temp_tela = 0xFFFF;             // forca escrever a temperatura
          seg_tela = 0xFFFFFFFF;          // forca escrever os segundos
          t_ult = agora;                  // ao retomar da pausa, nao conta o tempo parado
          entrar = 0;
        }
        preaq_ms += agora - t_ult;        // soma so o tempo que passou neste estado
        t_ult = agora;

        if (preaq_ms / 1000 != seg_tela) {   // linha 0: segundos de pre-aquecimento
          seg_tela = preaq_ms / 1000;
          sprintf(texto, "Pre-aquec. %3lus", (unsigned long)seg_tela);
          LCD_SetCursor(0, 0);
          LCD_Print(texto);
        }
        if (!aviso && temp_atual != temp_tela) {    // linha 1: temperatura atual e alvo final
          sprintf(texto, "%3uC  alvo %3uC ", (unsigned)temp_atual, (unsigned)Temperatura);
          LCD_SetCursor(1, 0);
          LCD_Print(texto);
          temp_tela = temp_atual;
        }

        // PDF pag. 10: so o aquecedor ligado; o alvo sobe em rampa de 20 s
        PWM_Fan(0);
        PWM_Aquecedor(Duty_Com_Quantidade(
            Duty_Aquecedor(temp_atual, Alvo_Rampa(temp_inicial, Temperatura, preaq_ms)), n_incremento));

        // Terminou: passou a rampa minima E chegou na temperatura desejada
        if (preaq_ms >= PREAQ_T_MIN_MS && temp_atual >= Temperatura) {
          estado = EST_COZINHANDO;
          entrar = 1;
          break;
        }
        if (ev == LIGAR_TOQUE) {          // PDF pag. 6: toque pausa
          estado_antes_pausa = estado;
          estado = EST_PAUSADO;
          entrar = 1;
        }
        break;

      case EST_COZINHANDO:
        agora = HAL_GetTick();
        if (entrar) {
          Exibir_Tela("", desc_pergunta ? "LIGAR=s RECEIT=n" : "");
          temp_tela = 0xFFFF;
          seg_tela = 0xFFFFFFFF;
          t_ult = agora;                  // ao retomar da pausa, nao conta o tempo parado
          entrar = 0;
        }
        // PDF pag. 11: o tempo efetivo so conta depois do pre-aquecimento
        coz_ms += agora - t_ult;
        t_ult = agora;

        // Tempo acabou -> fim (descongelar nao tem fim: o operador decide quando parar)
        if (funcao != FUNC_DESCONGELAR && coz_ms >= Tempo * 1000) {
          estado = EST_FIM;
          entrar = 1;
          break;
        }

        // PDF pag. 17: no descongelar, a cada 2 min pede para o operador avaliar o alimento.
        // Alerta luminoso (LED PA1 piscando devagar); fan e aquecedor continuam ligados.
        if (funcao == FUNC_DESCONGELAR && !desc_pergunta && coz_ms >= desc_prox_ms) {
          desc_pergunta = 1;
          desc_rec = 1;                   // so conta RECEITAS depois de soltar
          Exibir_Tela("", "LIGAR=s RECEIT=n");
          seg_tela = 0xFFFFFFFF;
          led_aceso = 1;
          LED_Alerta(1);
          t_pisca = agora;
        }
        if (desc_pergunta) {
          if (agora - t_pisca >= LED_T_PISCA_DESC) {
            t_pisca = agora;
            led_aceso = !led_aceso;
            LED_Alerta(led_aceso);
          }
          if (ev == LIGAR_TOQUE) {        // continuar: proximo alerta daqui a 2 min
            ev = LIGAR_NADA;              // o toque foi a resposta, nao pausa
            desc_pergunta = 0;
            LED_Alerta(0);
            desc_prox_ms = coz_ms + (uint32_t)ALERTA_DESC * 1000;
            Exibir_Tela("", "");
            temp_tela = 0xFFFF;
            seg_tela = 0xFFFFFFFF;
          } else if (btn_click(BTN_RECEITA, &desc_rec) == 1) {   // finalizar por decisao do operador
            desc_pergunta = 0;
            Atuadores_Desligar();
            estado = EST_MENU;
            entrar = 1;
            break;
          }
        }

        // Linha 0: tempo restante (ou decorrido no descongelar), mm:ss
        if (funcao == FUNC_DESCONGELAR) {
          mostrar_s = coz_ms / 1000;                         // conta pra cima
        } else {
          mostrar_s = (Tempo * 1000 - coz_ms + 999) / 1000;  // conta pra baixo, arredonda pra cima
        }
        if (mostrar_s != seg_tela) {
          seg_tela = mostrar_s;
          sprintf(texto, "%s%3lu:%02lu",
                  desc_pergunta ? "Continuar?" : (funcao == FUNC_DESCONGELAR) ? "Descongel." : "Cozinhando",
                  (unsigned long)(mostrar_s / 60), (unsigned long)(mostrar_s % 60));
          LCD_SetCursor(0, 0);
          LCD_Print(texto);
        }
        // PDF pag. 16: receitas com "virar na metade" dao alerta luminoso na metade do tempo.
        // O cozimento continua; o alerta acaba com um toque em LIGAR (ok) ou abrindo a porta.
        if (flag_virar && !virar_avisado && coz_ms * 2 >= Tempo * 1000) {
          virar_avisado = 1;
          virar_alerta = 1;
          LCD_SetCursor(1, 0);
          LCD_Print("Vire o alimento!");
          led_aceso = 1;
          LED_Alerta(1);
          t_pisca = agora;
        }
        if (virar_alerta) {
          if (agora - t_pisca >= LED_T_PISCA_VIRAR) {
            t_pisca = agora;
            led_aceso = !led_aceso;
            LED_Alerta(led_aceso);
          }
          if (ev == LIGAR_TOQUE) {        // ok do operador: nao pausa
            ev = LIGAR_NADA;
            virar_alerta = 0;
            LED_Alerta(0);
            temp_tela = 0xFFFF;           // volta a mostrar a temperatura
          }
        }

        if (!aviso && !desc_pergunta && !virar_alerta && temp_atual != temp_tela) {
          sprintf(texto, "%3uC  alvo %3uC ", (unsigned)temp_atual, (unsigned)Temperatura);
          LCD_SetCursor(1, 0);
          LCD_Print(texto);
          temp_tela = temp_atual;
        }
        // PDF pag. 12 e 13: ventilador e aquecedor por PWM
        PWM_Fan((uint8_t)Vel_ventilador);
        // PDF pag. 18: quantidade acima da receita aumenta a potencia (alvo nao muda)
        PWM_Aquecedor(Duty_Com_Quantidade(Duty_Aquecedor(temp_atual, Temperatura), n_incremento));
        if (ev == LIGAR_TOQUE) {
          estado_antes_pausa = estado;
          estado = EST_PAUSADO;
          entrar = 1;
        }
        break;

      case EST_PAUSADO:
        if (entrar) {
          Atuadores_Desligar();           // PDF pag. 6: pausa desliga ventilador e aquecedor
          if (porta) Exibir_Tela("Pausado", "LIGAR p/ retomar");
          else       Exibir_Tela("Porta aberta!", "Feche a porta");
          entrar = 0;
        }
        if (ev == LIGAR_TOQUE && porta) { // retoma de onde parou (so com a porta fechada)
          estado = estado_antes_pausa;
          entrar = 1;
        }
        break;

      case EST_FIM:
        agora = HAL_GetTick();
        if (entrar) {
          Atuadores_Desligar();           // desliga fan e aquecedor
          Exibir_Tela("Pronto!", "LIGAR p/ menu");
          led_aceso = 1;
          LED_Alerta(1);
          t_pisca = agora;
          entrar = 0;
        }
        // Alerta luminoso: pisca o LED ate o operador tocar em LIGAR
        if (agora - t_pisca >= LED_T_PISCA) {
          t_pisca = agora;
          led_aceso = !led_aceso;
          LED_Alerta(led_aceso);
        }
        if (ev == LIGAR_TOQUE) {
          LED_Alerta(0);
          estado = EST_MENU;
          entrar = 1;
        }
        break;
    }

  }
  /* USER CODE END 3 */
}

/* SystemClock_Config, MX_GPIO_Init e MX_I2C1_Init ficam aqui embaixo, gerados pelo CubeMX */

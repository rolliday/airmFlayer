# TODO — AiRM Flayer (Parte geral + Opção A)

## 1. Erros que impedem compilar

- [x] `AiRM_Flayer_main.c:102` — trocar `unit8_t` por `uint8_t`
- [x] Unificar o nome da tabela de receitas (hoje aparece como `Dados_da_Reeceita`, `Dados_da_Receita` e `Dados_da_Receitas`)
- [x] `Altera_Quantidade.c:152-158` — apagar o código executável que está fora de função
- [x] `LCD.c:55` — parâmetro `rlin` deve ser `lin`
- [x] `LCD.c` — adicionar `#include "main.h"` e `extern I2C_HandleTypeDef hi2c1;`
- [x] `Altera_Quantidade.c:67` — `LCD_Print(Quantidade)` recebe número; converter para texto com `sprintf`
- [x] Corrigir ordem dos argumentos de `LCD_SetCursor(linha, coluna)` em `Exibir_Quantidade_Atual` e `Exibir_Menu_Receitas` (`(0, 1)` → `(1, 0)`)
- [x] Remover `stm32f10x.h` (biblioteca SPL) e usar só `main.h` (HAL)
- [x] Criar um `.h` comum com os `#define` e os protótipos das funções (hoje estão duplicados entre arquivos)
- [x] `n_incremento`: é `uint8_t` no main, mas `Altera_Quantidade` devolve `int8_t`; ajustar também os parâmetros de `Soma_tempo` e `Soma_velocidade` para aceitar valor negativo
- [x] Chamar `LCD_Init()`, `btn_init()` e `MX_I2C1_Init()` na inicialização

## 2. Erros de lógica (Opção A)

- [x] Peixe: tempo está `150` s, deve ser `180` s (3 min) — já estava 180 s; tabela inteira conferida com a pág. 16
- [x] `Soma_velocidade`: usar 5% **do valor inicial** por 100 g (`vel + n * vel * 5 / 100`); ex.: carne 900 g → 80 + 3×4 = 92%  — conferido: carne 900 g dá 8 min e 92%
- [x] Decidir o comportamento quando a quantidade fica abaixo da padrão (ignorar ou reduzir) e tratar o caso negativo — decidido: não deixa baixar da quantidade da receita
- [x] Quantidade também deve afetar a potência do aquecedor (duty do PWM) — +5% do duty a cada 100 g (mesma regra da ventilação; o PDF não dá o valor)
- [x] Descongelar: definir `Tempo` (hoje fica o valor do ciclo anterior) — `Tempo = ALERTA_DESC` (intervalo dos alertas); não tem fim, o operador encerra
- [x] Descongelar: laço de alerta luminoso (LED PA1) a cada 2 min perguntando se continua ou finaliza — LIGAR continua, RECEITAS finaliza
- [x] Virar na metade: usar `flag_virar` para dar alerta luminoso (LED PA1) na metade do tempo — LED rápido + "Vire o alimento!"; LIGAR ou abrir a porta encerra
- [x] `Tempo_Manual` e `Temperatura_Manual`: mostrar o valor no LCD — tempo em mm:ss e símbolo de grau do LCD
- [x] Unificar `TEMPO_MIN` (main = 30, `Botoes_Ajuste_Manual.c` = 0); o PDF pede 0 — ficou 0 em `airm_flayer.h`

## 3. Parte geral que falta

- [x] **Liga/desliga** (máquina de estados: DESLIGADO → MENU → PRONTO → PRÉ-AQUECIMENTO → COZINHANDO ⇄ PAUSADO → FIM)
  - [x] Segurar 2 s para ligar
  - [x] Segurar 3 s para desligar
  - [x] Toque inicia o programa selecionado
  - [x] Toque durante o cozimento pausa (desliga ventilador e aquecedor); novo toque retoma
  - [x] Cancelar programa em andamento
- [x] **Sensor de porta** (entrada GPIO): nenhuma etapa roda com a porta aberta; abrir a porta pausa o ciclo
- [x] **ADC do potenciômetro**: `T = 20 + adc * 200 / 4095` (0 V = 20 °C, 3,3 V = 220 °C)
- [x] **PWM de 8 ms (125 Hz)** via timer
  - [x] Ventilador: duty = velocidade da receita (80% no manual)
  - [x] Aquecedor: duty controlado pelo programa (ex.: 100% abaixo do alvo, menor perto dele)
- [x] **Pré-aquecimento**: só aquecedor ligado até atingir a temperatura alvo, rampa mínima de 20 s (descongelar pula esta etapa)
- [x] **Contagem do tempo** com `HAL_GetTick()` ou interrupção de timer (sem `HAL_Delay`), iniciando só após o pré-aquecimento
- [x] **Tela durante o cozimento**: tempo restante (mm:ss), temperatura atual/alvo e etapa
- [x] **Fim do ciclo**: desligar tudo e alerta com o LED (PA1)
- [x] **LEDs de estado**: ligado = PC13 (LED da placa), alerta = PA1; aquecedor visto no osciloscópio (PA7) e ventilador na maquete (PA6)
- [x] Bloquear ajustes de tempo/temperatura enquanto houver alimento em preparo (mostra "Ajuste bloqueado")

## Ordem sugerida

1. ~~Erros de compilação + `.h` comum~~ ✅
2. ~~Máquina de estados + liga/desliga~~ ✅ (falta testar na placa)
3. ~~ADC + PWM + timer~~ ✅ (falta testar na placa)
4. ~~Detalhes da Opção A (virar, descongelar, potência)~~ ✅ (falta testar na placa)

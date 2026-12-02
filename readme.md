# AiRM Flayer

## Arquitetura ARM Cortex

### Hardware

- Teclado, LEDs e LCD 16x2

## Interface

![Interface da AiRM Flayer](interface.png)

1. Liga/Desliga
2. Ajuste de Temperatura (+)
3. Ajuste de Temperatura (−)
4. Ajuste de Tempo (+)
5. Ajuste de Tempo (−)
6. Receitas

### Ligar/Desligar

- Pressionar por 2 s para ligar
- Pressionar por 3 s para desligar
- Caso esteja funcionando, o equipamento entra em repouso
  - Pausa temporariamente (desliga aquecedor e ventilador)
  - Se reiniciar o processo, retomará a gerência de tempo e temperatura

### Ajuste de temperatura

- (+) incrementa 5 °C, com máximo de 220 °C
- (−) decrementa 5 °C, com mínimo de 20 °C
- Só funciona quando não está em operação

### Ajuste de tempo

- (+) incrementa 30 s, com máximo de 2 h
- (−) decrementa 30 s, com mínimo de 0 s
- Só funciona quando não está em operação

## Operação

Só pode ocorrer com a AiRM Flayer fechada (sensor de porta).

### Ciclo de operação

1. **Pré-aquecimento**
   - Chegar na temperatura desejada (Tf)
   - Apenas o aquecedor acionado
   - Rampa mínima de 20 s entre T0 e Tf, porém pode depender
2. **Ventilação**
   - Tempo efetivo se inicia após o pré-aquecimento
   - Ventilador acionado
   - O tempo depende do tipo e do volume de alimento
   - Acionado por PWM com período de 8 ms, com duty cycle controlável
3. **Cozimento**
   - Acionamento do aquecedor por PWM com período de 8 ms, com duty cycle controlável

## Simulação física

Maquete que simula:

- Visualização do giro do ventilador
- Previsão de dados de temperatura
- Sinalizador da porta

## Sensor de temperatura

Potenciômetro:

| Temperatura | Tensão |
|-------------|--------|
| 20 °C       | 0 V    |
| 220 °C      | 3,3 V  |

## Opção A

### Tipos de receitas

| Alimento               | Quantidade (g) | Tempo (min) | Virar na metade do tempo? | Temperatura (°C) | Velocidade do ar (%) |
|------------------------|---------------:|------------:|:-------------------------:|-----------------:|---------------------:|
| Batata palito congelada | 400 | 4 | Sim | 200 | 90 |
| Coxinhas de frango     | 600 | 5 | Sim | 200 | 90 |
| Peixe                  | 300 | 3 | Não | 180 | 80 |
| Carne                  | 600 | 5 | Sim | 180 | 80 |
| Pizza                  | 300 | 1 | Não | 180 | 80 |
| Vegetais               | 500 | 3 | Sim | 180 | 80 |
| Bolo                   | 500 | 5 | Não | 160 | 60 |

- Virar requer sinal visível ou sonoro de indicação

### Função descongelar

- Sem pré-aquecimento
- 50 °C com ventilação de 40%
- A cada 2 minutos, um sinal para verificação do operador
- O operador define quando finalizar

### Alterar quantidade

- Altera a quantidade que vai ser preparada
- Impacta no tempo de circulação e na potência do aquecedor
- A cada 100 g aumenta: 1 minuto no tempo de preparo e 5% na velocidade de circulação inicial

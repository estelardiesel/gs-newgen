# GS-NEWGEN — requisito de consumo da GS e hipóteses de projeto

## Dado fornecido pelo responsável
Consumo total observado da GS em perfeito funcionamento: 90 a 110 mA.

Unidade confirmada: mA (miliampères).

## Interpretação de engenharia
Este valor é tratado como corrente de alimentação/consumo global do módulo GS em condição normal. Não é a corrente disponível em cada pino de sinal, não define a impedância de saída dos pinos e não autoriza drenar corrente dos sinais nessa magnitude.

O front-end de medição deve ser de alta impedância e causar perturbação mínima. O limite de corrente de entrada por canal permanece TBD até caracterização elétrica específica.

## Consequências para o desenvolvimento
1. Registrar 90–110 mA como faixa de referência do consumo normal do módulo GS.
2. Não usar esse valor para dimensionar divisores resistivos de entrada ou proteção de sinal.
3. Dimensionar a alimentação do GS-NEWGEN separadamente, considerando ESP32, display TFT, ADCs, reguladores, perdas, margem térmica e corrente de partida.
4. A alimentação da placa piloto continua independente por fontes reguladas de bancada.
5. Se futuramente a GS-NEWGEN alimentar a própria GS, essa será uma função separada e exigirá orçamento de potência, proteção, limite de corrente e validação explícita.
6. Para os sinais de medição, manter corrente drenada mínima e caracterizar a impedância de saída de cada pino GS antes de fixar os resistores do front-end.

## Cenários de simulação
O modelo de entrada deve ser simulado com fontes equivalentes de diferentes impedâncias de saída (baixa, média e alta), sem assumir um valor real para a GS. Avaliar erro de ganho, offset, corrente de carga, settling e proteção para sinais DC de 0–28 V.

## Status
Requisito de consumo normal registrado. Impedância de saída, corrente de carga admissível por pino e envelope de transientes permanecem desconhecidos. Nenhum valor de resistor de entrada é liberado com base apenas no consumo total de 90–110 mA.

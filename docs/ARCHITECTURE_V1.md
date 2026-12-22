# Arquitetura do sistema — V1

## Diagrama funcional
Jack DC 8–30 V -> proteção de entrada -> conversor regulado 24 V -> proteção/limitação de corrente em hardware -> linhas ECU 30 e 15; retorno GND.

Cada ponto de sinal -> proteção individual -> condicionamento/atenuação -> ADC externo -> ESP32-WROOM-32 -> TFT 3,5".

## Aquisição
O ADS8688 (8 canais, 16 bits, SPI) é candidato para avaliação, não componente fechado. Cinco unidades oferecem 40 entradas de conversão para 36 posições, mas o front-end deve considerar a impedância de entrada, tempo de acomodação, multiplexação, referência e erros.

Estratégia inicial a estudar: faixa fixa por canal de 0–28 V mapeada para a faixa ADC 0–5,12 V. Divisor ilustrativo 1:6 produziria 4,667 V com 28 V na entrada. O divisor final não está dimensionado: a carga do ADC, proteção, corrente de fuga e buffer devem ser calculados.

## Classes de conexão
- Linhas de alimentação 30/15: fornecidas pelo testador e monitoradas separadamente.
- GND/retornos: validar topologia e quedas; não unir retornos de sensores sem evidência.
- Sinais restantes: medir tensão DC com front-end individual.
- CAN-H/CAN-L: apenas medição passiva DC na V1, sem MCP2515, sem transceptor e sem comunicação ativa.
- Solenoides: monitoramento passivo de tensão; não acionar cargas.

## Alimentação
A entrada Jack aceita nominalmente 8–30 V. A ECU recebe 24 V regulados. A topologia de conversão depende de a entrada estar acima ou abaixo da saída, portanto precisa de buck-boost apropriado. Limite de corrente global preliminar 200 mA, sujeito a ensaio de partida e margem.

## Regras de segurança
1. Nunca aplicar tensão da ECU diretamente a GPIO ou ADC.
2. MRD068A é somente adaptador de bornes, não circuito de proteção.
3. Sobre corrente deve ser cortada por hardware independente do ESP32.
4. Validar circuito com fonte limitada, carga de teste e instrumentos antes de conectar ECU.
5. Confirmar sinais e referência de terra do CSV em bancada.
6. Não usar limites de aprovação até obter amostras repetidas de ECUs funcionais.

## Interface
TFT 3,5" pretendida, referência ILI9488 SPI 480x320, lógica 3,3 V a confirmar no módulo comprado. Três botões: TEST, FAULT e VERSION. O driver e o pinout final dependem do módulo exato.

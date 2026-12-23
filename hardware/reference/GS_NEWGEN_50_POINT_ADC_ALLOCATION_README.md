# GS-NEWGEN — proposta de alocação lógica dos 50 canais aos ADS8688 (Rev A)

## Capacidade
Sete ADS8688 oferecem 56 entradas físicas. Para 50 pontos, a distribuição lógica inicial é:
- ADC1–ADC6: 8 entradas cada (48 slots);
- ADC7: AIN0 e AIN1 ocupados por AUX_A e AUX_B;
- ADC7 AIN2–AIN7 permanecem como reserva (6 entradas).
A alocação é uma proposta de organização e não uma aprovação do front-end ou do chicote.

## Preservação do requisito
- 46 pontos principais (P01–P46);
- CAN_H e CAN_L como pontos extras independentes;
- AUX_A e AUX_B como dois canais adicionais independentes;
- total de 50 pontos.

## Limite da fonte atual
O CSV de referência GS-PRO-1.0 fornece 36 pinos documentados, dos quais A1 e A4 são CAN_H/CAN_L. Restam 34 identificações para o grupo principal de 46. P35–P46 permanecem sem pino físico conhecido. AUX_A/B também aguardam identificação física. Não foram inventados nomes ou números de pinos.

## Alocação ADC
Os índices ADC1–ADC7 e AIN0–AIN7 são slots lógicos para planejamento. A alocação física será revisada após definir classes elétricas, topologia do chicote, distribuição de sinais, layout e estratégia de CS. Não assumir que sinais de diferentes classes podem compartilhar uma mesma célula de entrada.

## Regras de segurança
- Alimentações de 24 V: front-end de tensão dedicado e não carregar a linha.
- CAN-H/L: entradas de medição de alta impedância dedicadas, uma por fio, com retorno de referência validado; esta medição analógica não substitui transceiver CAN nem decodifica frames.
- Solenoides: transientes/PWM exigem front-end, proteção e largura de banda apropriados; o valor médio DC pode não descrever o comando.
- K-line/tacógrafo/sinais de rotação: classificar e proteger separadamente.
- Terras: não ligar indiscriminadamente a AIN_GND; medir diferença de potencial e definir retorno.
- Sensores: caracterizar faixa e impedância antes de atribuir divisor.
- Canais pendentes permanecem bloqueados para fabricação e ligação.

## Estado
Proposta de alocação lógica Rev A. Nenhuma atribuição representa um chicote validado nem libera conexão à GS. A contagem de 50 e a distribuição 46+2+2 devem ser confirmadas com a documentação/foto original do equipamento de referência.

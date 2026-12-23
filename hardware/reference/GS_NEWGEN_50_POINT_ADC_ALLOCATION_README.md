# GS-NEWGEN — proposta de alocação lógica dos 50 canais aos ADS8688 (Rev B)

## Capacidade e slots
Sete ADS8688 oferecem 56 entradas físicas. A organização lógica sequencial proposta é:
- ADC1–ADC5: 8 slots cada (40 slots);
- ADC6: 8 slots (slots principais 41–46 e CAN-H/CAN-L);
- ADC7: AUX_A e AUX_B em AIN0/AIN1;
- ADC7 AIN2–AIN7: seis entradas de reserva.

A tabela define endereços lógicos, não a ordem física dos conectores GS.

## Regra de contagem
- 46 slots principais requeridos pelo projeto;
- CAN-H e CAN-L como dois pontos adicionais separados;
- AUX_A e AUX_B como dois canais adicionais separados;
- total: 50 pontos.

## Proveniência e nomenclatura
O CSV de referência GS-PRO-1.0 fornece 36 posições externas documentadas, das quais A1 e A4 são CAN-H/CAN-L. As outras 34 linhas foram renomeadas REF01–REF34 para indicar apenas linhas de referência importadas. Elas NÃO são declaradas como os pontos MAIN_01–MAIN_34 da especificação original, pois a ordem/seleção dos 46 pontos ainda não foi reconciliada.

MAIN_SLOT_01–MAIN_SLOT_12 são os doze slots principais sem identificação física. AUX_A e AUX_B também aguardam pinos físicos. Nenhum pino foi inventado.

## Convenção de endereço
- CSV usa ADC1…ADC7 e AIN0…AIN7 para leitura humana.
- Firmware usa device index zero-based 0…6 e channel 0…7.
- O mapeamento aritmético logicalIndex / 8 e logicalIndex % 8 apenas converte slot lógico em endereço do ADC. Não converte nome de pino GS em canal sem a tabela física validada.

## Classificação elétrica e restrições
- Alimentações 24 V: front-end dedicado e não carregar a linha.
- CAN-H/L: dois canais independentes, alta impedância, proteção automotiva e referência validada; medição de tensão não decodifica frames.
- Solenoides: caracterizar PWM/transientes antes de definir filtro e taxa de amostragem.
- K-line/tacógrafo/rotação: interface e largura de banda específicas.
- Terras: não unir indiscriminadamente a AIN_GND ou GND digital.
- Sensores: caracterizar faixa, impedância e retorno.
- Canais sem identificação permanecem bloqueados para chicote e fabricação.

## Estado
Rev B corrige a nomenclatura que poderia sugerir incorretamente que REF01–REF34 já eram os primeiros 34 pontos da lista física principal. A alocação eletrônica permanece proposta, não é chicote validado nem autorização de conexão à ECU.

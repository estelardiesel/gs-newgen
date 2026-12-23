# GS-NEWGEN — alocação lógica dos 50 canais aos ADS8688 (Rev C)

## Capacidade e distribuição
Sete ADS8688 oferecem 56 entradas. A distribuição lógica sequencial proposta é:
- ADC1–ADC5: 8 pontos principais cada (MAIN_01–MAIN_40);
- ADC6: MAIN_41–MAIN_46 em AIN0–AIN5, CAN-H em AIN6 e CAN-L em AIN7;
- ADC7: AUX_A e AUX_B em AIN0/AIN1;
- ADC7 AIN2–AIN7: seis entradas de reserva.

## Regra de contagem
46 pontos principais + CAN-H/CAN-L como pontos extras separados + AUX_A/AUX_B como pontos extras separados = 50 pontos.

## Separação obrigatória entre lógica e pinagem física
O CSV de alocação contém 50 slots lógicos. Para MAIN_01–MAIN_46, os campos de conector/pino físico permanecem TBD. Isso é intencional: ainda não foi demonstrada a correspondência entre a lista original dos 46 pontos escolhidos pelo projeto e as 34 linhas não-CAN do CSV de referência GS-PRO-1.0.

O arquivo GS1_EXTERNAL_PIN_REFERENCE.csv preserva os 36 pontos documentados no projeto anterior (incluindo CAN-H e CAN-L). Esses pontos são uma fonte de referência independente e NÃO devem ser automaticamente associados a MAIN_01–MAIN_34. Precisamos reconciliar função, conector, pino e medições do equipamento de referência antes de preencher a matriz física.

CAN-H e CAN-L aparecem como A1 e A4 na referência, mas seus valores antigos de 6,0 V e 18,1 V são registros históricos que precisam ser confirmados quanto à referência de medição, estado do barramento e possível erro de transcrição. Não dimensionar o front-end com esses valores.

AUX_A e AUX_B permanecem canais independentes; a identificação física ainda está pendente.

## Convenção de endereço
- CSV usa ADC1–ADC7 e AIN0–AIN7 para leitura humana.
- Firmware usa device index zero-based 0–6 e channel 0–7.
- O cálculo de endereço converte apenas logicalIndex em slot do ADC. Ele não identifica o pino físico da GS.

## Restrições elétricas
- Alimentações 24 V: front-end dedicado; não carregar a linha.
- CAN-H/L: entradas independentes de alta impedância, proteção automotiva e referência validada; leitura de tensão não decodifica frames.
- Solenoides: caracterizar PWM/transientes antes de escolher filtro e taxa de amostragem.
- K-line, tacógrafo e rotação: avaliar interface e largura de banda próprias.
- Terras: não unir indiscriminadamente a AIN_GND ou GND digital.
- Sensores: caracterizar faixa, impedância e retorno.
- Pontos físicos não reconciliados permanecem bloqueados para chicote e fabricação.

## Estado
Rev C corrige a associação indevida entre linhas da referência GS1 e a lista de 46 pontos principais. A alocação de ADC é lógica e provisória; não é pinout de chicote nem autorização para conectar à ECU.

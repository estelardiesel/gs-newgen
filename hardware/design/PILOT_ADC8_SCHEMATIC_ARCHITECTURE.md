# PILOT-ADC8 — arquitetura do esquemático elétrico (Rev B, sem valores liberados)

## Escopo
Define blocos e nomes de redes para o esquemático KiCad. Não é um esquemático pronto para fabricação: valores de resistores, capacitores, TVS e reguladores permanecem bloqueados até fechar requisitos de fonte, impedância e transientes.

## Conector e canais
J1 recebe oito sinais independentes e um retorno comum GS_GND_REF:
- IN01 -> AIN0P
- IN02 -> AIN1P
- IN03 -> AIN2P
- IN04 -> AIN3P
- IN05 -> AIN4P
- IN06 -> AIN5P
- IN07 -> AIN6P
- IN08 -> AIN7P

O mapeamento acima é lógico; confirmar a correspondência com os oito pinos físicos selecionados da GS no chicote.

## Célula analógica por canal
GS_SIG_n -> proteção e limitação -> atenuação dimensionada para 0–28 V -> filtro/settling -> ADS8688 AIN_nP.
O respectivo AIN_nGND será conectado à referência analógica comum de acordo com a topologia TI, com impedância equivalente ao caminho do sinal quando necessário para reduzir offset. Não deixar AIN_nGND flutuando.

## Condição elétrica
- Faixa contínua nominal: 0–28 V DC.
- Resolução de apresentação: 0,1 V; exatidão é requisito separado.
- Não aplicar 28 V diretamente ao ADS8688.
- O ADS8688 tem ranges programáveis até ±10,24 V; limite de proteção interna não substitui front-end externo nem proteção automotiva.
- Oito canais são multiplexados e lidos sequencialmente.

## ADS8688
U1 = ADS8688IDBT, TSSOP-38.
- AVDD e DVDD são alimentações separadas; usar nomes de pinos corretos.
- Referência interna somente conforme circuito recomendado TI.
- SPI: SCLK, SDI, SDO, CS.
- REFGND/REFCAP/REFIO e capacitores conforme datasheet.
- Desacoplamento conforme seção 10 e layout TI.
- DNC permanece sem conexão.

## Alimentação piloto
J2 recebe +5VA, DVDD/+3V3 e GND de fontes de bancada reguladas. A entrada 24 V/DC-DC será desenvolvida separadamente na placa principal.

## SPI e controle
J3: SPI_SCLK, SPI_MOSI, SPI_MISO, ADC_CS_N, ADC_RESET_N, DGND.
A placa piloto usa CS dedicado, sem 74HC138.

## Pontos de teste
TP para +5VA, DVDD, GND, REFIO, REFCAP, SCLK, MOSI, MISO, CS_N, RESET_N e nós de entrada condicionados.

## Liberação de valores
Antes de calcular redes:
1. Confirmar tensão máxima contínua e transientes.
2. Caracterizar impedância de saída de cada pino GS e corrente de carga permitida.
3. Definir erro máximo em volts, além de resolução 0,1 V.
4. Definir menor tensão de interesse.
5. Definir matching de resistência entre AIN_nP e AIN_nGND.
6. Confirmar settling e varredura de oito canais.

## Montagem
100% SMD. BGA/CSP/WLCSP/LGA/QFN/DFN proibidos. Preferir 0805 e gull-wing SOIC/TSSOP. Conferir land pattern oficial do ADS8688IDBT antes de fabricação.

## Status
Arquitetura Rev B. Nenhum valor analógico, MPN de proteção, footprint final ou Gerber liberado.

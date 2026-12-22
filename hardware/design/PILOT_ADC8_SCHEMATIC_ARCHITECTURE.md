# PILOT-ADC8 — arquitetura do esquemático elétrico (Rev A, sem valores liberados)

## Escopo
Esta revisão define blocos e nomes de redes para o esquemático KiCad. Não é ainda um esquemático pronto para fabricação: valores de resistores, capacitores, TVS e reguladores permanecem bloqueados até fechar requisitos de fonte, impedância e transientes.

## Conector e canais
J1 recebe oito sinais independentes e GND de referência do equipamento de ensaio. Cada entrada deve ter caminho individual até seu canal ADS8688:
- IN01 -> CH1
- IN02 -> CH2
- IN03 -> CH3
- IN04 -> CH4
- IN05 -> CH5
- IN06 -> CH6
- IN07 -> CH7
- IN08 -> CH8

Nenhuma entrada será unida a outra no front-end. O compartilhamento de GND será definido no plano de retorno, não por curto entre sinais.

## Célula analógica repetida por canal
J1.INn -> RIN_n (série, valor TBD) -> nó PROT_n -> rede de proteção/clamp DPROT_n (MPN TBD) -> divisor/atenuador de precisão RHI_n/RLO_n (valores TBD) -> nó ADC_IN_n -> filtro RF/anti-alias Cn (TBD) -> ADS8688 AIN_n.

A ordem exata entre proteção, divisor e filtro deve ser validada por análise de falha e corrente de surto. Não selecionar TVS apenas pela tensão nominal: conferir VRWM, tensão de clamp na corrente prevista, energia, capacitância e fuga. Para sinais abaixo de 5 V, fuga e capacitância podem dominar o erro.

## Condição elétrica de entrada
- Sinal contínuo nominal: 0 a 28 V DC.
- Exatidão de apresentação: resolução 0,1 V (não confundir resolução com exatidão).
- A entrada máxima de 28 V não pode ser conectada diretamente ao ADS8688.
- O ADS8688 tem faixas de medição configuráveis até ±10,24 V; proteção de entrada indicada pela TI até ±20 V. O valor de proteção não é faixa normal de medição nem garantia de imunidade a transientes.
- O ADC apresenta impedância resistiva de entrada nominal de 1 MΩ; o divisor externo deve ser calculado considerando essa carga e o comportamento dinâmico do AFE.
- O ADC é multiplexado: oito canais lidos sequencialmente.

## Bloco ADS8688
U1 = ADS8688IDBT, TSSOP-38 (DBT), terminais gull-wing expostos.
- AVDD = +5VA dentro da faixa de datasheet.
- IOVDD = +3V3.
- REF: começar com referência interna de 4,096 V; configurar e validar conforme datasheet.
- SPI: SCLK, SDI/MOSI, SDO/MISO, CS_N.
- RESET_N e sinais de estado conforme circuito recomendado TI.
- Colocar desacoplamento local em cada pino de alimentação, conforme datasheet/layout guide.
- Conectar os pinos não utilizados exatamente como recomenda o datasheet; não deixar entradas analógicas flutuando.

## Alimentação piloto
J2 fornece +5V_IN, +3V3_IN e GND a partir de fontes de bancada reguladas durante a primeira revisão. Não desenhar ainda jack 24 V/DC-DC na placa piloto ADC8. A conversão 24 V para trilhos internos será desenvolvida e validada separadamente na placa de alimentação principal.
- +5VA: alimentação analógica do ADS8688.
- +3V3: I/O digital.
- GND: referência comum com estratégia de retorno definida no layout.
- TP: +5VA, +3V3, GND, REF, RESET_N.

## SPI e controle
J3:
- SPI_SCLK
- SPI_MOSI
- SPI_MISO
- ADC_CS_N
- ADC_RESET_N
- DGND
A placa piloto usa CS dedicado; não usar decodificador 74HC138 nesta primeira placa. Isso reduz variáveis durante a validação inicial.

## Pontos de teste
TP1 +5VA; TP2 +3V3; TP3 GND; TP4 REF; TP5 SCLK; TP6 MOSI; TP7 MISO; TP8 CS_N; TP9 RESET_N; TP10..TP17 ADC_IN_1..8 (preferir pads acessíveis e protegidos).

## Critérios para liberar valores
Antes de calcular RIN, RHI/RLO, C e DPROT:
1. Medir/confirmar impedância máxima da fonte/pino GS.
2. Confirmar se 28 V é máximo contínuo absoluto ou margem de projeto.
3. Definir tensão negativa/transientes possíveis e ambiente de conexão.
4. Definir erro máximo permitido em volts, além da resolução 0,1 V.
5. Definir faixa mínima de tensão a medir com precisão.
6. Definir corrente máxima aceitável retirada de cada pino.
7. Definir tempo de assentamento após troca de canal e estratégia de descarte/espera de conversão.

## Montagem manual
100% SMD. Proibidos BGA, CSP, WLCSP, LGA, QFN e DFN. Preferir passivos 0805 e CIs gull-wing. O ADS8688IDBT tem pitch 0,5 mm; montagem manual cuidadosa com fluxo, lupa/microscópio e inspeção é necessária. Reservar espaço para ferro/pinça e pads grandes.

## Status
Arquitetura de esquemático definida. Nenhum valor analógico, MPN de proteção, footprint ou arquivo Gerber liberado para fabricação.


## Referência de pinagem validada
Usar `hardware/design/ADS8688IDBT_PINOUT_VERIFIED.md` como fonte de trabalho para o símbolo do ADS8688IDBT. A arquitetura foi complementada por `hardware/design/ADS8688_FRONT_END_CORRECTION.md`: cada canal deve considerar o par AIN_nP/AIN_nGND; AUX_IN/AUX_GND é auxiliar; pino 35 DNC; AVDD e DVDD são redes distintas. Não assumir ligação direta dos retornos de canal ao GND digital. Confirmar cada conexão com o datasheet TI antes de gerar o esquemático de fabricação.

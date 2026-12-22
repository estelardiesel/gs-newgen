# GS-NEWGEN — placa piloto de aquisição 8 canais (PILOT-ADC8)

## Objetivo
Construir primeiro uma placa piloto SMD de 8 canais baseada em um ADS8688, para validar montagem manual, front-end, aquisição SPI, calibração e ruído antes de replicar o bloco sete vezes na placa de 50 canais.

## Componente ADC
- TI ADS8688IDBT, TSSOP-38 (DBT), 0,5 mm pitch, terminais gull-wing expostos.
- Sem BGA, QFN, DFN, CSP, WLCSP ou LGA.
- O package code e o footprint devem ser conferidos com o datasheet TI e o MPN comprado antes de liberar a biblioteca KiCad.
- O ADS8688 contém multiplexador de oito canais; os oito canais são amostrados sequencialmente, não simultaneamente.

## Blocos por canal
1. Conector/entrada de sinal.
2. Proteção de transiente e limitação de corrente dimensionadas para o ambiente.
3. Rede de condicionamento/atenuação para mapear o sinal máximo do sistema ao range ADC escolhido.
4. Filtro analógico conforme análise de settling e aquisição SAR.
5. Entrada correspondente do ADS8688.
6. Ponto de teste acessível.

Não conectar diretamente uma entrada de até 28 V ao ADS8688. O ADS8688 tem ranges de entrada configuráveis até ±10,24 V e proteção de entrada especificada pelo fabricante até ±20 V; 28 V exige front-end externo devidamente dimensionado. A proteção integrada não substitui proteção automotiva contra transientes.

## Alimentação e digital
- Trilho analógico de 5 V dentro da faixa especificada pelo datasheet.
- Trilho digital IOVDD compatível com ESP32 de 3,3 V.
- Referência interna de 4,096 V na primeira revisão, salvo necessidade demonstrada de referência externa.
- SPI com CS dedicado na placa piloto.
- Desacoplamento local por pino e retorno conforme recomendações TI.
- Test points SMD para AVDD, IOVDD, GND, SCLK, MOSI, MISO, CS, RESET e referência.

## Encapsulamentos e montagem
- Passivos preferencialmente 0805; 0603 somente quando necessário.
- ADC TSSOP-38; demais CIs em SOIC/TSSOP/SOT-23/SOT-223 ou DPAK conforme função e dissipação.
- Proibidos: BGA, CSP, WLCSP, LGA, QFN e DFN.
- Conectores com terminais acessíveis e ancoragem mecânica.
- Espaçamento de montagem manual; serigrafia clara, pin 1 e polaridade marcados.

## Ensaios da placa piloto
1. Inspeção visual e continuidade antes de energizar.
2. Alimentar sem ECU; verificar 5 V e IOVDD.
3. Verificar reset e comunicação SPI.
4. Configurar e ler cada canal com fonte de tensão conhecida.
5. Ensaiar pontos representativos em toda a faixa operacional após dimensionamento do front-end.
6. Comparar com multímetro de referência.
7. Determinar erro, repetibilidade, ruído, settling e calibração individual.
8. Testar varredura de oito canais e tempo total.
9. Só depois aprovar replicação do bloco.

## Critério de saída
A placa piloto só será base para o projeto de 50 canais após esquemático revisado, BOM com MPNs reais, footprints validados, medições documentadas e revisão de segurança elétrica.

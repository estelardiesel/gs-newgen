# PILOT-ADC8 — célula analógica de entrada (CHx, Rev A)

## Objetivo
Definir uma célula repetível de entrada para cada um dos oito canais do ADS8688. Esta revisão é topológica: não contém valores de componentes nem libera fabricação.

## Caminho funcional
J1.SIG_x
  -> proteção de conexão/transiente (DTVS_x, MPN TBD)
  -> resistor limitador de falha (RIN_x, TBD)
  -> rede de atenuação (RHI_x / RLO_x, TBD)
  -> filtro de entrada (CF_x, TBD)
  -> U1.AIN_xP

U1.AIN_xGND
  -> rede de referência analógica de baixa impedância
  -> AGND / GS_GND_REF conforme revisão de aterramento.

A rede de proteção deve ser posicionada próxima ao conector; a atenuação/filtro próximos ao ADC, com retorno curto e controlado. A ordem exata e a conexão do clamp dependem do cálculo de falha e do componente selecionado.

## Condições de projeto
- Sinal de medição: DC, nominal 0–28 V.
- Sinais típicos abaixo de 5 V devem manter erro absoluto pequeno.
- Apresentação: resolução 0,1 V; requisito de exatidão ainda precisa ser definido.
- AIN_nP nunca pode ultrapassar condições de operação/abs max do ADS8688.
- Proteção integrada de ±20 V não protege o dispositivo de uma aplicação contínua de 28 V nem de transientes automotivos.
- Entrada do ADS8688: 1 MΩ resistiva constante. A carga efetiva vista pelo divisor precisa ser incluída no cálculo.
- Resistência equivalente externa no caminho AIN_nGND deve ser considerada para casar com a impedância externa vista em AIN_nP e reduzir offset.

## Equações de trabalho
Definir divisor equivalente:
- RTH = RHI || RLO
- K ideal = RLO / (RHI + RLO)
- VADC ideal = VGS × K

A análise final precisa incluir:
- carga de entrada do ADC (1 MΩ);
- impedância de saída da GS;
- resistência série de proteção;
- fuga e capacitância do TVS;
- tolerância e TCR de resistores;
- resistência equivalente do caminho AIN_nGND;
- corrente retirada do pino GS;
- erro de ganho/offset e settling.

Não usar K ideal para declarar valores finais sem resolver a rede carregada. A faixa ADC selecionada por software precisa manter margem abaixo do full-scale em todas as tolerâncias e condições.

## Requisitos SMD/manuais
- Todos os componentes SMD.
- Passivos 0805 preferenciais; 0603 só se justificado.
- Proteção em encapsulamento com terminais expostos (SMA/SMB/SOD-123 conforme potência).
- Sem BGA, CSP, WLCSP, LGA, QFN ou DFN.
- Pads de teste acessíveis em entrada, nó atenuado e GND.
- Espaço para ferro, pinça e inspeção ampliada.

## Test points por canal
TP_IN_x: após conector e antes da proteção, somente para sondagem segura.
TP_PROT_x: nó protegido/limitado.
TP_ADC_x: nó condicionado imediatamente antes de AIN_xP.
TP_GND_x: referência AGND local.
Os test points não podem comprometer distância de escoamento, proteção ou acessibilidade mecânica.

## Critério de aprovação da célula
1. Simulação SPICE com modelo equivalente da fonte GS e carga do ADC.
2. Verificação de sobrecarga contínua e falhas previsíveis.
3. Análise de transientes e dissipação.
4. Medição de corrente de entrada.
5. Erro e linearidade em 0, 1, 3, 5, 12, 24 e 28 V.
6. Resposta térmica, settling e ruído.
7. Aprovação documentada antes de replicar oito vezes.

## Status
Topologia funcional aprovada para desenvolvimento. Valores, MPNs, footprint, netlist e layout permanecem pendentes.

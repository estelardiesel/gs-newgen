# GS-NEWGEN — projeto detalhado do buck principal 24–30 V → 5 V (Rev C)

## Escopo
Revisão do conversor principal baseada no exemplo oficial de 5 V do TPS54360B, adaptado ao VIN contínuo 24–30 V do GS-NEWGEN. A referência TI é um ponto de partida, não substitui cálculo, simulação e ensaio na placa.

## CI escolhido para protótipo
TI TPS54360B, HSOIC-8 DDA com PowerPAD:
- VIN recomendado: 4,5–60 V; absoluto 65 V.
- Corrente de saída máxima anunciada: 3,5 A, condicionada a layout e térmica.
- Frequência ajustável; RT=200 kΩ dá aproximadamente 500 kHz.
- Tem soft-start, limite ciclo a ciclo e desligamento térmico.
- O PowerPAD inferior deve ser conectado ao GND e requer cobre/vias térmicas. Terminais laterais são acessíveis, mas a montagem manual do pad exige pasta e pré-aquecimento/hot-air/hotplate; se a regra for ferro de ponta apenas, reavaliar outro CI.

Fonte: https://www.ti.com/lit/ds/symlink/tps54360b.pdf — figura 32 e seção 8.2.

## Topologia correta do buck assíncrono
- U1 TPS54360B com MOSFET high-side integrado.
- D1 catch/freewheel entre GND (ânodo) e SW (cátodo). Não confundir D1 com o diodo série de proteção contra polaridade reversa na entrada.
- L1 entre SW e +5V.
- COUT entre +5V e GND.
- CBOOT entre BOOT e SW.
- Divisor FB entre +5V e GND, ponto médio ao FB.
- Rede de compensação COMP e resistor RT conforme datasheet/WEBENCH.
- PowerPAD e pino GND ao plano de terra com caminho térmico curto.

## Candidatos de componentes para protótipo
| Ref | Candidato | Papel | Observações |
|---|---|---|---|
| U1 | TPS54360B DDA | Buck 5 V | HSOIC-8 PowerPAD; não QFN/DFN |
| L1 | 8,2 µH, Isat ≥5,5 A, Irms ≥3,5 A | Indutor | DCR baixo; referência TI Würth 7447797820 |
| D1 | STPS5H100-Y | Catch diode | 100 V, 5 A, DPAK, AEC-Q101; dimensionar dissipação e cobre |
| RT | 200 kΩ | ~500 kHz | Confirmar frequência real e tolerância |
| CBOOT | 100 nF | Bootstrap | Posicionar junto a BOOT/SW |
| COUT | 2 × 47 µF, 10 V, X7R | Saída | Usar capacitância efetiva após DC bias; TI usa dois 47 µF no exemplo |
| CIN | Cerâmicos locais + bulk | Entrada | Tensão nominal deve suportar o pico de clamp; preferir 100 V até TVS/layout serem validados |
| RFB | 53,6 kΩ / 10,2 kΩ | 5 V | Relação do exemplo TI; conferir referência e tolerâncias |
| COMP | Rede Type 2A | Estabilidade | Valores do exemplo TI são apenas ponto de partida; recalcular para VIN e COUT reais |

Fontes:
- TPS54360B: https://www.ti.com/lit/ds/symlink/tps54360b.pdf
- STPS5H100-Y: https://www.st.com/resource/en/datasheet/stps5h100-y.pdf
- Indutor de referência: https://www.we-online.com/

## Verificação do indutor
A 500 kHz, VOUT=5 V, VIN=30 V e L=8,2 µH:
ΔIL ≈ VOUT × (VIN−VOUT) / (VIN × L × fSW)
ΔIL ≈ 5 × 25 / (30 × 8,2 µH × 500 kHz) ≈ 1,016 A pico-a-pico.
A 3 A de carga, IL_peak ≈ 3 + 1,016/2 = 3,508 A.
A especificação do TPS54360B informa limite mínimo de corrente de pico do indutor de 4,5 A. O pico calculado no exemplo de 3 A / 8,2 µH é aproximadamente 3,51 A, abaixo desse limite mínimo, mas a margem deve considerar tolerâncias, ripple, degraus de carga e slope compensation. Manter Isat ≥5,5 A como meta conservadora para o componente; não descrever 5,5 A como limite de corrente do CI. Confirmar as condições exatas no datasheet.

## Verificação do catch diode
Em buck assíncrono, a corrente média aproximada no catch diode em CCM é:
ID_avg ≈ (1−D) × IOUT.
A 24 V, D≈5/24=0,208; com 3 A, ID_avg≈2,38 A.
A 30 V, D≈0,167; ID_avg≈2,50 A.
Com VF aproximado de 0,55–0,7 V, dissipação média pode ficar na ordem de 1,3–1,75 W. O DPAK exige área de cobre térmica e validação de temperatura. O STPS5H100-Y tem VRRM 100 V e IF(AV) 5 A; sua corrente e dissipação na placa precisam ser verificadas. O DPAK é SMD com terminais acessíveis, compatível com montagem manual.

## Coordenação de transientes
TVS candidato de entrada SMBJ33A tem VRWM 33 V e VCL máx 53,3 V a 11,8 A. O TPS54360B opera até 60 V (65 V absoluto). A margem nominal entre clamp máximo publicado e limite de operação é apenas 6,7 V, antes de overshoot parasita. Portanto:
- TVS deve ficar junto ao conector e com loop de retorno mínimo.
- Medir VIN diretamente nos pinos do CI com sonda apropriada.
- Adicionar impedância série controlada apenas após medir o pulso e verificar queda/perdas.
- Se o pico no CI exceder margem, mudar para TVS/arranjo mais robusto ou conversor de maior tensão; não aprovar com base apenas em VRWM.
- CIN deve ser escolhido com rating e DC-bias compatíveis com a tensão de clamp esperada.

## Compensação e capacitor de saída
A TI fornece no exemplo 5 V/3,5 A uma rede Type 2A e 2×47 µF cerâmicos. O exemplo usa 8,2 µH e frequência de 600 kHz. Para nosso projeto, a frequência proposta é 500 kHz, logo a rede COMP deve ser recalculada ou validada em WEBENCH/TINA com o VIN 24–30 V, carga e capacitores efetivos do GS-NEWGEN. Não copiar valores de compensação sem validação.
O divisor FB do exemplo é 53,6 kΩ/10,2 kΩ para 5 V, referência 0,8 V. Pode ser usado como ponto inicial, considerando tolerância e layout Kelvin do FB.

## Perdas e térmica
A corrente máxima contínua de projeto do rail 5 V será inicialmente 3 A (não significa que o consumo real seja 3 A). Avaliar:
- perdas de condução do MOSFET integrado;
- perdas de comutação;
- dissipação do catch diode;
- DCR do indutor;
- ESR e ripple dos capacitores;
- dissipação do PowerPAD e temperatura ambiente.
A capacidade anunciada de 3,5 A não garante 3,5 A contínuos em qualquer PCB.

## Esquemático funcional — conexões obrigatórias
VIN_PROT → U1.VIN e CIN.
U1.BOOT ↔ CBOOT ↔ U1.SW.
U1.SW → D1 cathode e L1 input.
GND → D1 anode, U1.GND e PowerPAD.
L1 output → +5V.
+5V → COUT, divisor FB e carga.
FB → ponto médio do divisor.
COMP → rede Type 2A dimensionada.
RT/CLK → resistor de frequência para GND.
EN → rede de UVLO/enable que mantenha o buck desligado abaixo da tensão mínima definida e evite partida indefinida.
Power-good externo ou monitor de 5 V → supervisor/ESP32.

## Critérios de teste
- VIN 24, 27 e 30 V.
- Carga 0,1 A, 0,5 A, 1 A, 2 A e 3 A.
- Ripple 5 V com sonda de mola; alvo preliminar ≤50 mVpp, confirmar com sistema.
- Overshoot/undershoot em degrau de carga; manter rail dentro das tolerâncias de todos os circuitos.
- Temperatura de U1, D1 e L1 após 30 min a 3 A e pior VIN/ambiente.
- Startup, shutdown, curto de saída limitado e recuperação.
- Captura de VIN do CI durante ensaio de transiente de entrada; não exceder limites.
- Repetir com TFT/backlight e todos os ADCs conectados.

## Estado
TPS54360B + L1 8,2 µH + STPS5H100-Y formam uma solução candidata de protótipo, não uma BOM liberada. O catch diode foi explicitamente incluído nesta revisão para evitar confusão com a proteção de polaridade da entrada. A rede de compensação, CIN, COUT efetivo, TVS e térmica devem ser validados antes da fabricação da placa principal.


## Correction based on the exact TI reference design
The TI TPS54360B datasheet Figure 32 / Section 8.2 uses 600 kHz, RT=162 kΩ, L=8.2 µH, COUT=2×47 µF, RFB=53.6 kΩ/10.2 kΩ, CBOOT=100 nF, COMP network 13.0 kΩ + 6.8 nF and 39 pF, and catch diode B560C. The frequency calculation in the datasheet gives RT≈161 kΩ for 600 kHz.
For this project, use RT=162 kΩ and 600 kHz as the first reference point. Keep the 8.2 µH inductor candidate. At our maximum continuous VIN=30 V, 5 V output and 600 kHz, ripple is approximately 0.847 A p-p and peak current at 3 A load approximately 3.424 A. Select Isat ≥5.5 A as conservative target, preferably the TI example inductor WE 7447797820 (Isat 5.8 A, Irms 5.05 A), subject to availability and footprint.
Use TI example COMP values only as initial population candidates, not final values: 13.0 kΩ, 6.8 nF and 39 pF. Validate loop response with actual VIN range, output capacitor effective value, load and PCB parasitics. The TI datasheet itself requires application validation.
Source: TI TPS54360B datasheet ZHCSJ43, Figure 32 and Sections 8.2.2.2–8.2.2.5.

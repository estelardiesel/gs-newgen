# GS-NEWGEN — especificação de conectividade do esquemático de alimentação (Power Schematic Rev A)

## 1. Objetivo
Este documento traduz a arquitetura de alimentação em uma lista de nets, componentes e conexões que deve ser implementada no KiCad. Não é um arquivo .kicad_sch e não autoriza fabricação. Atribuição de símbolos, footprints e pads deverá ser verificada contra datasheets e modelos mecânicos.

## 2. Nomes de redes
| Net | Descrição |
|---|---|
| VIN_JACK | Positivo do jack após J1 |
| GND | Terra comum da placa |
| VIN_FUSED | Saída do fusível |
| VIN_PROT | Após proteção reversa; entrada protegida |
| +5V_SYS | Saída do buck principal |
| +5V_A | Ramal de AVDD dos ADS8688 |
| +3V3_SYS | Saída do buck secundário |
| PWR_EN_N | Sinal supervisor que pode bloquear a habilitação |
| PGOOD_5V | Estado válido do rail de 5 V |
| PGOOD_3V3 | Estado válido do rail de 3,3 V |
| MCU_RESET_N | Reset ativo baixo do ESP32 |
| ADC_RESET_N | Reset ativo baixo do conjunto ADS8688 |

## 3. Entrada e proteção
### J1 — entrada DC
- Pino positivo → VIN_JACK.
- Pino negativo → GND.
- O conector físico final ainda deve ser escolhido. Preferir jack SMD com abas mecânicas e corrente nominal adequada; se nenhum modelo atender à retenção mecânica, propor footprint alternativo e registrar formalmente antes de mudar a regra 100% SMD.

### F1 — fusível
- VIN_JACK → F1 → VIN_FUSED.
- Fusível SMD retardado 1,5 A é candidato de estudo, não aprovado.
- Verificar tensão DC nominal, breaking capacity, I²t, curva tempo-corrente e inrush.

### DREV — diodo série
- Ânodo → VIN_FUSED.
- Cátodo → VIN_PROT.
- Candidato STPS5H100-Y DPAK; verificar Vf, derating térmico, leakage e footprint.
- A queda do diodo deve ser incluída no cálculo de VIN mínimo no U1.

### TVS1
- Cátodo → VIN_PROT.
- Ânodo → GND.
- Candidato SMBJ33A.
- Posicionar junto ao conector e com retorno de baixa indutância.
- Não considerar coordenação aprovada com U1 até ensaio de surto e captura no pino VIN.

### C_IN
- Capacitor bulk + cerâmicos entre VIN_PROT e GND, próximos ao U1.
- Selecionar rating acima da tensão transitória medida com margem. Enquanto o clamp não estiver validado, não congelar capacitor de 50 V no nó VIN_PROT.
- Footprints e valores devem ser derivados do cálculo e da estabilidade do buck, não apenas da referência visual.

## 4. U1 — TPS54360B, DDA HSOIC-8 + PowerPAD
Pinagem conforme datasheet TI SNVSB93:
| Pino | Nome | Net / conexão |
|---:|---|---|
| 1 | BOOT | CBOOT_U1 100 nF entre BOOT e SW |
| 2 | VIN | VIN_PROT; CIN_U1 local para GND |
| 3 | EN | Rede de UVLO/enable calculada; nunca deixar ambígua |
| 4 | RT/CLK | RRT 200 kΩ para GND para alvo nominal de 500 kHz |
| 5 | FB | Divisor de feedback a partir de +5V_SYS |
| 6 | COMP | Rede de compensação calculada/simulada |
| 7 | GND | Retorno de potência/controle |
| 8 | SW | Nó SW_U1; conectar D1 cátodo e L1 entrada |
| 9 | PowerPAD | GND, conexão elétrica obrigatória; vias térmicas conforme land pattern TI |

### Estágio de potência U1
- D1 catch diode: ânodo GND, cátodo SW_U1. É distinto de DREV.
- L1: SW_U1 → +5V_SYS.
- COUT_U1: +5V_SYS → GND.
- RFB_TOP: +5V_SYS → FB.
- RFB_BOTTOM: FB → GND.
- CBOOT_U1: BOOT → SW_U1.
- RRT: RT/CLK → GND.
- COMP: rede RC para GND, valores somente após WEBENCH/TINA e medição.
- EN/UVLO: definir limiar e histerese para bloquear abaixo da entrada válida; incluir estado seguro durante power-up.
- Não ligar o nó SW a plano de cobre amplo; manter pequeno e afastado dos ADCs e front-end.

## 5. U2 — TPS54202H, DDC SOT-23-6
Pinagem conforme datasheet TI SLVSDG7A:
| Pino | Nome | Net / conexão |
|---:|---|---|
| 1 | GND | GND; retorno local e ponto Kelvin do FB |
| 2 | SW | SW_U2 → L2 entrada |
| 3 | VIN | +5V_SYS; CIN_U2 local para GND |
| 4 | FB | Nó central do divisor de +3V3_SYS |
| 5 | EN | Pull-up de aproximadamente 511 kΩ a VIN conforme TI; supervisor open-drain pode bloquear puxando a GND |
| 6 | BOOT | CBOOT_U2 100 nF entre BOOT e SW_U2 |

### Estágio de potência U2
- L2: SW_U2 → +3V3_SYS.
- COUT_U2: +3V3_SYS → GND; referência TI para 3,3 V é 44 µF; meta preliminar ≥44 µF efetivos após DC bias, confirmar transiente e estabilidade.
- RFB_TOP: +3V3_SYS → FB, 100 kΩ candidato.
- RFB_BOTTOM: FB → GND, 22,1 kΩ candidato; cálculo nominal ~3,29 V com Vref 0,596 V.
- CFF_U2: 56 pF em paralelo com RFB_TOP como ponto inicial da tabela TI para 3,3 V; confirmar posição e resposta transitória.
- CBOOT_U2: BOOT → SW_U2, 100 nF.
- CIN_U2: 10 µF X7R + 100 nF próximos ao pino VIN.
- L2 candidato preferencial 10 µH conforme tabela TI para saída 3,3 V, Isat ≥2,2 A, Irms ≥1,8 A; 6,8 µH fica como alternativa após validação de ripple/EMI.

## 6. Distribuição dos rails
### +5V_SYS
- Alimenta VIN de U2.
- Alimenta TFT/backlight apenas após confirmação do módulo e da corrente.
- Fornece entrada ao ramal +5V_A.

### +5V_A
- Alimenta AVDD dos sete ADS8688.
- Ramal filtrado/roteado de +5V_SYS, com possibilidade de ferrite ou filtro apenas após análise de DCR, corrente, ressonância e ruído medido.
- Cada ADS8688: capacitores locais AVDD 10 µF + 1 µF para AGND conforme datasheet.
- Não passar corrente de backlight ou de comutação pelo retorno local dos ADCs.

### +3V3_SYS
- Alimenta ESP32-WROOM-32E.
- Alimenta DVDD dos sete ADS8688 (faixa permitida pelo ADS8688: 1,65–5,25 V).
- Alimenta buffers, decoder CS, mux SDO e lógica da TFT, conforme MPN.
- Cada ADS8688: mínimo 10 µF próximo ao DVDD, conforme TI.
- Confirmar compatibilidade de nível lógico de todos os periféricos.

## 7. Supervisão e reset
- U1 PGOOD não existe como pino dedicado no TPS54360B; portanto PGOOD_5V deve vir de supervisor externo ou comparador, não de uma conexão fictícia no U1.
- PGOOD_5V válido libera U2 EN por estágio open-drain/enable dimensionado.
- PGOOD_3V3 válido libera MCU_RESET_N e ADC_RESET_N por supervisor com limiar adequado a 3,3 V, ou por circuito sequenciador.
- ESP32 não deve ser responsável por manter seu próprio reset seguro durante a partida.
- Se o supervisor externo não for incluído nesta revisão, usar reset supervisor dedicado como requisito antes de liberar a PCB; não substituir por GPIO do MCU.

## 8. Medição e test points
TPs:
- TP_VIN_JACK
- TP_VIN_PROT
- TP_GND
- TP_5V_SYS
- TP_5V_A (próximo à carga ADC)
- TP_3V3_SYS (próximo ao ESP32)
- TP_SW_U1 e TP_SW_U2 apenas como pontos de sonda especializados e com cuidado de segurança/ruído
- TP_MCU_RESET_N
- TP_ADC_RESET_N
- TP_PGOOD_5V
- TP_PGOOD_3V3

Prever links 0 Ω ou jumpers SMD grandes nos ramais +5V_A e +3V3_SYS para inserir shunt de medição durante caracterização. Não deixar o shunt de bancada como elemento permanente sem análise de queda.

## 9. Footprints e montagem
- U1: HSOIC-8 DDA com PowerPAD conforme land pattern TI; confirmar se a oficina dispõe de hotplate/hot-air para soldar o pad inferior. Se a montagem for somente ferro, reavaliar U1.
- U2: SOT-23-6 DDC; terminais visíveis, pitch fino; footprint com máscara e espaço para drag-solder.
- DREV: DPAK/TO-252 ou encapsulamento alternativo com footprint confirmado.
- D1: DPAK/SMC conforme corrente e dissipação reais.
- TVS1: SMB.
- Passivos de sinal: 0805 sempre que possível.
- Capacitores de bulk podem exigir 1206/1210; isso continua SMD e manualmente soldável.
- Jack: verificar ancoragem mecânica; não aprovar apenas pela disponibilidade de um footprint genérico.

## 10. Revisões obrigatórias antes de fabricar
1. Simular U1 no VIN=24/30 V, carga 0–3 A, L/C reais e compensação.
2. Simular U2 em VIN=4,75–5,25 V, carga 0–1,5 A, COUT efetivo e degraus.
3. Calcular perdas de U1, D1, DREV, L1, U2 e L2.
4. Revisar limite de corrente e saturação de indutores.
5. Qualificar o clamp do TVS com pulso definido e medir o pico diretamente em VIN_U1.
6. Verificar queda de DREV no VIN mínimo.
7. Medir corrente do backlight e do módulo TFT.
8. Confirmar que 5V_SYS e 3V3_SYS têm margem com todos os blocos ligados.
9. Conferir símbolos e footprints contra os desenhos mecânicos oficiais.
10. Fazer ERC no KiCad e revisão manual das nets críticas.
11. Testar primeiro sem ADC/ESP32; depois integrar cada carga por etapas.
12. Não conectar ECU real até a validação completa da alimentação e dos front-ends.

## 11. Estado
A conectividade lógica está definida como especificação de entrada para o esquemático. Não foi criado nem aprovado arquivo KiCad nesta etapa. U1, U2, TVS, fusível, diodos, indutores e capacitores permanecem candidatos. A prioridade seguinte é verificar os modelos de simulação, fechar os passivos de U2, validar a compensação de U1 e então gerar o esquemático nativo.

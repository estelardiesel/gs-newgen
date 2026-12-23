# GS-NEWGEN — regulador secundário 5 V → 3,3 V (Power Rev A)

## 1. Função e orçamento
O rail 3V3 alimenta:
- ESP32-WROOM-32E (Wi-Fi/Bluetooth desabilitados no firmware V1; ainda reservar margem para transientes de corrente do MCU).
- DVDD dos sete ADS8688, após confirmação final da tensão digital e consumo.
- Buffers SPI, decoder CS e mux SDO.
- Lógica da TFT, somente se o módulo aceitar 3,3 V.
- Botões, supervisão e sinalização.

Backlight da TFT não deve ser alimentado automaticamente por 3V3_SYS: confirmar o módulo e seu circuito de backlight. Se a placa TFT tiver LED backlight que exige corrente elevada, manter no rail 5V_SYS com transistor/driver e PWM apropriado.

Orçamento preliminar para projeto: 1,0 A contínuo esperado como alvo de carga; 1,5 A de capacidade de projeto. Não é consumo medido. O ESP32 pode apresentar picos rápidos mesmo com rádio desabilitado.

## 2. CI candidato
TI TPS54202H:
- Entrada operacional 4,5–28 V; portanto 5V_SYS é adequado desde que não caia abaixo de 4,5 V nos piores degraus.
- Saída contínua até 2 A, conforme condições elétricas e térmicas.
- Conversor síncrono, MOSFETs integrados, 500 kHz fixos.
- Soft-start de 5 ms, hiccup em sobrecorrente, OVP e desligamento térmico.
- Encapsulamento SOT-23-6 DDC, 2,9 × 1,6 mm; terminais laterais acessíveis, mas pequeno. É soldável manualmente com fluxo e ponta fina/drag solder, porém não é tão confortável quanto SOIC/TSSOP. Não usa BGA/QFN/DFN nem pad térmico inferior.
- RθJA publicado 89,2 °C/W na placa de teste TI; temperatura real depende fortemente do cobre/área e ventilação.

Fonte primária: https://www.ti.com/lit/ds/symlink/tps54202h.pdf, revisão A (2021), seções 6, 8 e 10.

## 3. Topologia
5V_SYS → CIN (10 µF X7R + 100 nF junto a VIN) → U2 TPS54202H.
- BOOT (pino 6) para capacitor cerâmico 100 nF ligado entre BOOT e SW.
- SW (pino 2) para L2.
- L2 para 3V3_SYS.
- COUT entre 3V3_SYS e GND.
- FB (pino 4) recebe divisor resistivo de saída.
- EN (pino 5) com pull-up para VIN conforme exemplo TI; usar resistor de 510 kΩ como ponto de partida, ou circuito de enable/UVLO aprovado.
- GND (pino 1) ligado ao retorno de CIN/COUT com loop de potência compacto.

## 4. Divisor de feedback
A referência típica do FB é 0,596 V. A TI recomenda Rupper = 100 kΩ como ponto inicial.
Rlower = Rupper × VFB / (VOUT − VFB)
Rlower = 100 kΩ × 0,596 / (3,3 − 0,596) ≈ 22,04 kΩ.
Candidato E96: Rupper 100 kΩ, Rlower 22,1 kΩ.
VOUT aproximada = 0,596 × (1 + 100/22,1) ≈ 3,292 V.
A tolerância do resistor e referência do CI deve ser considerada; o valor final será verificado em bancada.

## 5. Indutor
A TI sugere ripple de corrente K_IND ≈ 0,3 para capacitores cerâmicos. Dimensionamento conservador em VIN máximo 5,25 V, VOUT 3,3 V, IOUT 1,5 A, fSW=500 kHz:
Lmin = VOUT × (VINmax − VOUT) / (VINmax × K_IND × IOUT × fSW)
Lmin ≈ 3,3 × 1,95 / (5,25 × 0,3 × 1,5 × 500k)
Lmin ≈ 5,43 µH.
A tabela de aplicação da TI para 3,3 V recomenda L=10 µH, COUT nominal 44 µF, Rupper=100 kΩ, Rlower=22,1 kΩ e CFF=56 pF. Adotar 10 µH como candidato preferencial, por reduzir ripple e pico em comparação com 6,8 µH.
Com VIN=5,25 V, VOUT=3,3 V, fSW=500 kHz e L=10 µH:
ΔIL ≈ 3,3×1,95/(5,25×10µH×500k) ≈ 0,245 A p-p.
IL_peak ≈ 1,5 + 0,245/2 ≈ 1,623 A.
Selecionar indutor com Isat ≥2,2 A e Irms ≥1,8 A, DCR baixo, blindado, footprint SMD com terminais soldáveis. Confirmar corrente de saturação na temperatura máxima. 6,8 µH permanece alternativa somente após ripple e EMI serem testados.

## 6. Capacitores
A aplicação de referência TI do TPS54202H usa 10 µF + 0,1 µF na entrada, 0,1 µF bootstrap e dois capacitores de 22 µF na saída no exemplo 5 V/2 A. Para 3,3 V/1,5 A:
- CIN: 10 µF X7R, tensão nominal ≥10 V, mais 100 nF, próximos ao CI.
- CBOOT: 100 nF X7R entre BOOT e SW, trilha mínima.
- COUT: iniciar com 2 × 47 µF X7R, nominal 10 V (ou arranjo equivalente), medir/consultar capacitância efetiva após DC bias; meta ≥44 µF efetivos no rail 3V3. Reservar footprint para capacitor adicional. A tabela TI para 3,3 V indica 44 µF e 10 µH; os 2 × 47 µF são uma escolha de margem, não uma exigência do fabricante.
- Reservar footprints alternativos para capacitância adicional, não popular sem teste.
- Capacitores de saída devem ficar próximos ao retorno de potência; evitar que a corrente pulsante atravesse a região de referência/AFE.

A aplicação TI demonstra um projeto de 5 V/2 A com 10 µF + 0,1 µF de entrada, 15 µH, 2 × 22 µF de saída e 100 nF bootstrap. Para 3,3 V, o indutor foi recalculado acima; valores finais precisam ser conferidos no procedimento da TI.

## 7. Verificação de potência e térmica
A 3,3 V e 1,5 A, POUT=4,95 W. Para eficiência hipotética de 90%, PIN≈5,50 W e perdas≈0,55 W. Isso é um cenário de cálculo, não eficiência garantida. Se a eficiência cair a 85%, perdas≈0,87 W. A temperatura de junção não pode ser aprovada apenas por RθJA; medir temperatura da placa e estimar Tj com método adequado.
- Testar 0,1 / 0,5 / 1,0 / 1,5 A.
- Testar degrau rápido de 0,2 A para 1,2 A para simular atividade do ESP32.
- Medir 3V3 no pino do módulo ESP32, não apenas na saída do regulador.
- Testar com TFT e sete ADCs ligados.
- Garantir que o rail 3V3 não cause brownout nem glitch na lógica SPI.

## 8. Limites e ressalvas
- A tensão mínima operacional de 4,5 V exige que o rail 5V_SYS permaneça acima desse limite em todos os degraus. Definir alvo de 5,0 V ±5% (mínimo 4,75 V) dá margem.
- O TPS54202H SOT-23-6 é pequeno para soldagem manual; avaliar disponibilidade de uma alternativa SOIC/TSSOP antes de congelar a BOM. O usuário prioriza terminais acessíveis e montagem manual; SOT-23-6 é permitido, mas não preferencial.
- O módulo TFT não foi identificado: tensão lógica, corrente de backlight e presença de regulador onboard permanecem TBD.
- Não alimentar o backlight diretamente do GPIO do ESP32.
- Wi-Fi/Bluetooth ficam desabilitados no firmware V1, mas a capacidade de corrente deve manter margem para picos do MCU.
- O rail 3V3 é digital; AVDD dos ADS8688 continua no rail 5V_A, com desacoplamento individual.

## 9. Plano de ensaio
1. Alimentar U2 com fonte de 5,0 V limitada em corrente.
2. Verificar partida, desligamento, EN e soft-start.
3. Medir saída sem carga e com 0,1–1,5 A.
4. Medir ripple com sonda de mola e banda limitada de osciloscópio.
5. Aplicar degraus de carga e registrar undershoot/overshoot e recuperação.
6. Medir temperatura após 30 min a 1,5 A.
7. Repetir com 5V_SYS no mínimo de 4,75 V.
8. Repetir com ESP32 executando varredura SPI e TFT atualizando.
9. Aprovar somente se 3V3 permanecer dentro da faixa dos componentes, sem reset, falha de SPI ou aquecimento excessivo.

## Estado
TPS54202H é candidato funcional para 3V3_SYS, não componente aprovado. A capacidade-alvo é 1,5 A; o consumo real será medido com a TFT selecionada. Indutor 6,8 µH, divisor 100 kΩ/22,1 kΩ, CIN 10 µF + 100 nF, CBOOT 100 nF e COUT 2 × 22 µF são valores preliminares baseados no datasheet TI e precisam ser validados por ensaio.


## 10. Revisão de dimensionamento do capacitor de saída
Para o cenário de degrau de carga de 0 a 1,5 A e limite transitório de queda de 5% em 3,3 V (ΔV=0,165 V), a estimativa TI de resposta antes de o controle reagir por dois ciclos é:
Cmin ≈ ΔIOUT × (2/fSW) / ΔV
Cmin ≈ 1,5 × (2/500 kHz) / 0,165 ≈ 36,4 µF efetivos.
Assim, dois capacitores nominais de 22 µF não garantem margem após DC bias, tolerância e temperatura. Adotar como ponto inicial 2 × 47 µF X7R 10 V, com capacitância efetiva total verificada ≥47 µF a 3,3 V, ou três capacitores equivalentes. Confirmar resposta real em degrau e estabilidade; não considerar a conta simplificada como substituta da medição.
Fonte: datasheet TI TPS54202H, seção 8.2.3.5.2, que dimensiona COUT para degrau de carga e ripple.

## 11. Pinagem física confirmada — TPS54202H DDC
| Pino | Nome | Conexão funcional |
|---:|---|---|
| 1 | GND | Retorno local de potência; ponto Kelvin de referência do divisor FB |
| 2 | SW | Nó de comutação → entrada de L2 |
| 3 | VIN | 5V_SYS; CIN local para GND |
| 4 | FB | Ponto médio do divisor de 100 kΩ / 22,1 kΩ |
| 5 | EN | Habilitação; pull-up de aproximadamente 511 kΩ a VIN conforme TI, podendo supervisor open-drain puxar para GND |
| 6 | BOOT | CBOOT 100 nF entre BOOT e SW |

A pinagem deve ser copiada para símbolo KiCad a partir do datasheet e verificada pelo footprint DDC real antes de atribuir pads. Não confiar em símbolo comunitário sem inspeção.


## 12. Confronto com tabela de aplicação oficial TI
A tabela 8-2 do datasheet TPS54202H (Rev. A, abril/2021) recomenda para 3,3 V: L=10 µH, COUT=44 µF, Rupper=100 kΩ, Rlower=22,1 kΩ e CFF=56 pF. Esta combinação passa a ser a referência preferencial de protótipo. O dimensionamento anterior de 6,8 µH foi um cálculo independente de ripple, mas não é mais a primeira escolha porque não seguia a tabela específica de aplicação do fabricante.
O datasheet também estabelece:
- entrada de desacoplamento cerâmica acima de 10 µF, mais 100 nF opcional;
- CBOOT de 100 nF entre BOOT e SW;
- pull-up de EN típico de 511 kΩ entre VIN e EN;
- controle interno compensado, com CFF opcional para melhorar a margem de fase com capacitores cerâmicos.
Referência: TI TPS54202H datasheet SLVSDG7A, seções 7.3.9–7.3.11 e 8.2.3.1–8.2.3.5, tabela 8-2.

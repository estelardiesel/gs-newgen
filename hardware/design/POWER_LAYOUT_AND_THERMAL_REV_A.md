# GS-NEWGEN — layout e térmica da alimentação (Power Layout Rev A)

## 1. Regras gerais da PCB
- PCB 100% SMD, sem BGA/CSP/WLCSP/LGA/QFN/DFN.
- Preferir passivos 0805; capacitores de energia podem usar 1206/1210 ou encapsulamento SMD maior.
- CIs com terminais laterais acessíveis. PowerPAD só é permitido se existir método de soldagem e inspeção compatível com a oficina.
- Não liberar layout antes de confirmar package drawing, land pattern, pin-1 e courtyard de cada MPN exato.
- Manter plano GND contínuo como referência; separar caminhos de corrente por posicionamento/roteamento, não criando GND analógico isolado sem análise.

## 2. Zona de entrada
Ordem física aproximada, da borda para dentro:
J1 → F1 → DREV → nó VIN_PROT/TVS1 → capacitores de entrada U1 → U1.
- F1 perto do conector, trilha sem gargalos.
- TVS1 tão perto quanto possível de J1 e do retorno GND, loop de surto curto e largo.
- O caminho J1+ → F1 → DREV → VIN_PROT deve suportar corrente contínua e pulso sem aquecimento excessivo.
- TVS deve retornar ao plano GND perto do conector, sem atravessar retorno de ADC/REF.
- C_IN cerâmicos devem ficar encostados aos pinos VIN/PGND de U1; bulk perto da zona, sem aumentar o loop de comutação.

## 3. Zona U1 — TPS54360B
- U1, CIN, D1, L1 e COUT formam a célula de potência e devem ficar compactos.
- Minimizar loop pulsante CIN → MOSFET interno → SW → D1 → PGND → CIN.
- D1 ânodo ao GND de potência e cátodo ao SW; trilha SW curta e cobre mínimo necessário.
- L1 próximo ao pino SW; COUT junto ao lado de saída do indutor e retorno ao plano.
- FB deve ser roteado por trilha Kelvin a partir de COUT positivo, afastada de SW/BOOT/L1.
- COMP e RT/CLK curtos e longe de SW.
- PowerPAD conectado a GND com cobre e vias térmicas segundo land pattern TI. Não colocar vias abertas sem avaliar absorção de solda; preferir vias preenchidas/tentadas ou layout aprovado pelo fabricante.
- O nó SW não deve passar sob ESP32, ADS8688, referência ou entradas analógicas.

## 4. Zona U2 — TPS54202H
- U2, CIN_U2, CBOOT_U2, L2 e COUT_U2 próximos entre si.
- SW_U2 deve ser uma ilha curta entre pino 2 e L2; não expandir plano de SW.
- CBOOT_U2 100 nF diretamente entre BOOT (pino 6) e SW (pino 2).
- CIN_U2 >10 µF efetivos próximo a VIN (pino 3) e GND (pino 1); 100 nF adicional local.
- COUT_U2 próximo ao indutor e retorno GND.
- Feedback deve ser tomado no ponto de saída de 3V3, com retorno inferior do divisor ao GND do CI em Kelvin.
- CFF de 56 pF, se usado, em paralelo ao resistor superior conforme topologia do datasheet, trilhas extremamente curtas.
- Manter a zona U2 afastada dos pares AINxP/AINxGND e da referência ADC.

## 5. Distribuição de 5V_A e 3V3_SYS
- 5V_A sai de 5V_SYS por ramal dedicado. Reservar footprint de 0 Ω e posição para bead/filtro alternativo; não popular bead sem análise de DCR/ressonância.
- Colocar desacoplamento AVDD e DVDD junto a cada ADS8688 conforme datasheet.
- Backlight da TFT deve ter ramal próprio e retorno de corrente fora da região de referência ADC.
- 3V3_SYS alimenta ESP32 e lógica; prever bulk local próximo ao módulo ESP32 e cerâmicos junto a cada CI.
- Corrente de retorno do display/backlight não deve circular sob o AFE analógico nem pelo caminho Kelvin de referência.

## 6. Estimativa térmica — alvos de projeto
### DREV
P≈VF×IIN. Com VF=0,5 V e IIN=0,7 A, P≈0,35 W. Medir VF real e temperatura do DPAK; dimensionar cobre conforme curva térmica do datasheet.

### D1 catch diode U1
Em CCM, ID_AVG≈(1−D)×IOUT. Para VOUT=5 V, VIN=24–30 V e IOUT=3 A, corrente média aproximada no diodo fica 2,38–2,50 A. Com VF de 0,55–0,7 V, perda estimada 1,3–1,75 W. Este é um dos principais pontos térmicos. O footprint DPAK precisa de área de cobre e teste térmico; se a temperatura não ficar aceitável, avaliar diodo de menor Vf/maior pacote ou reduzir a corrente máxima contínua declarada.

### U2
A dissipação não pode ser inferida apenas pela corrente nominal. Medir eficiência e temperatura no pior caso de carga, entrada mínima do 5V_SYS e temperatura ambiente. O pacote SOT-23-6 tem RθJA de referência 89,2 °C/W na placa de teste TI; layout real pode ser pior ou melhor. Se a perda for 0,5 W, elevação simplificada θJA×P ≈44,6 °C, antes de considerar condições reais. Portanto 1,5 A contínuos não ficam aprovados até ensaio térmico.

### U1
Verificar perdas de MOSFET, comutação, diodo, indutor e PowerPAD. A capacidade nominal de 3,5 A do CI não garante 3 A contínuos na PCB final. Testar em câmara/ambiente quente ou aplicar derating definido.

## 7. Instrumentação e pontos de teste
- TP_VIN_JACK, TP_VIN_PROT, TP_5V_SYS, TP_5V_A, TP_3V3_SYS e GND próximos às cargas.
- TPs para EN, FB (somente sonda de alta impedância), PGOOD e RESET.
- Não criar test point grande no nó SW por padrão; se necessário, reservar pad minúsculo para sonda diferencial/terra de mola, com aviso de switching node.
- Prever shunt removível/0 Ω para medir corrente dos rails sem cortar trilhas.
- Para ripple, medir com mola de terra curta ou coaxial; ponta de jacaré longa falseia ringing.

## 8. Plano térmico e elétrico de protótipo
1. Inspecionar solda e continuidade de GND/PowerPAD.
2. Energizar sem carga com fonte limitada; observar VIN, 5V e 3V3.
3. Aumentar carga em passos de 10%, 25%, 50%, 75%, 100%.
4. Registrar ripple e temperatura de U1, D1, DREV, L1, U2 e L2.
5. Manter carga máxima por 30–60 min até estabilização térmica.
6. Repetir VIN=24 V e VIN=30 V.
7. Repetir com display/backlight e sete ADS8688.
8. Executar degraus de carga e partida/desligamento.
9. Aprovar com margem térmica em relação aos limites dos datasheets, não apenas sem desligamento térmico.

## 9. Estado
Regras de posicionamento e ensaio registradas. O projeto ainda não contém esquemático KiCad de alimentação nem layout PCB validado. Os limites de 3 A no 5V e 1,5 A no 3V3 são metas de projeto pendentes de ensaio térmico. A corrente contínua real pode ser reduzida se a temperatura ou a carga do TFT exigirem.

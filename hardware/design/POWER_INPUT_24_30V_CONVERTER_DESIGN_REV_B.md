# GS-NEWGEN — entrada 24–30 V e conversão principal (Power Rev B)

## 1. Especificação congelada
- Fonte externa: fonte DC estabilizada nominal de 24 V.
- Faixa contínua admitida no jack: 24–30 V DC.
- A faixa de 0–28/30 V refere-se às entradas de medição da ECU, não à fonte do instrumento.
- Não se pretende ligação direta do jack a bateria de caminhão nem a barramento automotivo sem nova qualificação.
- Transientes rápidos, ESD, conexão/desconexão e indutância do cabo continuam a exigir proteção.

## 2. Arquitetura de entrada proposta
J1 (+VIN/GND)
→ F1 fusível retardado SMD (corrente final após medir inrush e carga)
→ DREV proteção de polaridade (diodo Schottky série como solução simples de protótipo; alternativa MOSFET ideal após análise de falha)
→ TVS1 unidirecional entre VIN_PROT e GND, colocado junto à entrada e com retorno curto
→ Cbulk + cerâmicos de entrada
→ U1 buck 5 V
→ U2 buck 3,3 V para lógica/ESP32.

A ordem exata de DREV e TVS deve ser refletida no esquemático e analisada para polaridade reversa. A solução preferida para protótipo é proteger o TVS contra ligação invertida, evitando que ele fique diretamente polarizado pela fonte reversa.

## 3. TVS candidato e ressalva de coordenação
Candidato inicial de bancada: ST SMBJ33A, unidirecional, encapsulamento SMB:
- VRWM = 33 V, acima do máximo contínuo de 30 V.
- VBR min 36,7 V, typ 38,6 V, max 42,2 V.
- VCL max 53,3 V em IPP de 11,8 A para pulso 10/1000 µs.
- Potência de pulso nominal 600 W (10/1000 µs).
Fonte: ST datasheet DS1283 Rev 13, outubro 2024: https://www.st.com/resource/en/datasheet/smbj33a.pdf

Importante: SMBJ33A é candidato, não proteção já validada. O valor de clamp depende da corrente do surto. O buck TPS54360B proposto abaixo suporta 60 V de operação e 65 V absoluto; a diferença entre 53,3 V e 60 V é pequena e parasitas/layout podem elevar o pico no CI. O circuito deve ser testado com o pulso definido e pode exigir impedância série, TVS de maior capacidade/encapsulamento ou buck de maior tensão nominal. Não assumir proteção segura só comparando VRWM.

## 4. Proteção de polaridade e fusível
- Não congelar MPN/valor do fusível antes de medir inrush, corrente máxima e comportamento com falhas.
- Orçamento preliminar de entrada em potência máxima: se o rail de 5 V consumir 15 W e a eficiência global for 88%, corrente de entrada ≈ 15/(24×0,88)=0,71 A a 24 V; a 30 V ≈0,57 A.
- Considerar corrente de partida e tolerância da fonte; fusível retardado nominal preliminar 1,5 A é apenas ponto de partida para avaliação, não seleção final.
- Um Schottky série simplifica o protótipo e é fácil de soldar em SMB/SMC, mas dissipa aproximadamente Vf × Iin. Com 0,7 A e Vf de 0,45 V, cerca de 0,32 W; medir temperatura e queda real.
- Alternativa MOSFET de polaridade reversa reduz perda, mas requer componente, proteção VGS e comportamento de falha analisados. Não selecionar MOSFET de 40 V para uma entrada de 30 V mais transientes.

## 5. Conversor principal candidato
TI TPS54360B:
- Vin operacional 4,5–60 V; abs max 65 V.
- Saída até 3,5 A conforme condições térmicas e layout.
- HSOIC-8 com PowerPAD; terminais laterais acessíveis, mas o pad térmico inferior requer footprint com cobre/vias e processo de soldagem apropriado (pasta + pré-aquecimento/ar quente ou placa aquecida). Não é tão simples quanto SOIC sem pad.
- Proteções internas: soft-start, limite ciclo a ciclo, thermal shutdown, OVP/frequency foldback.
Fonte: TI product page e datasheet TPS54360B: https://www.ti.com/product/TPS54360B ; https://www.ti.com/lit/ds/symlink/tps54360b.pdf

Decisão de arquitetura: usar 5 V como rail primário, capacidade-alvo de até 3 A para manter margem. Não significa consumo contínuo de 3 A; o orçamento real da TFT/backlight, ADCs e lógica será medido.

## 6. Cálculo inicial do buck 24–30 V para 5 V
Usar frequência inicial de projeto em torno de 400–500 kHz, sujeita à escolha de indutor, perdas, EMI e recomendação do datasheet. Para exemplo de dimensionamento, adotar 500 kHz, Vout=5 V, Iout(max)=3 A.

Duty ideal:
- em 24 V: D≈5/24=0,208.
- em 30 V: D≈5/30=0,167.

Escolha preliminar de ripple do indutor em 30% da corrente máxima: ΔIL≈0,9 A.
L≈Vout×(Vin−Vout)/(Vin×ΔIL×fSW).
- Vin=24 V: L≈8,8 µH.
- Vin=30 V: L≈7,7 µH.
Candidato normalizado: 8,2 µH, com Isat maior que corrente de pico estimada (3 A + 0,45 A = 3,45 A), margem térmica e DCR baixo. Especificar Isat recomendado ≥4,5–5 A após validar corrente limite e transientes.

O cálculo é idealizado e deve ser recalculado com a frequência e equações exatas do datasheet, incluindo mínimo on-time, ripple real, saturação, tolerância, temperatura e perdas.

## 7. Capacitores de entrada e saída
- Capacitores de entrada próximos ao pino VIN/PGND do buck: cerâmicos X7R com tensão nominal adequada (mínimo 50 V recomendado para rail de entrada até 30 V e transientes limitados; confirmar DC bias) em paralelo com bulk de baixa ESR.
- Posição de footprint para bulk eletrolítico/polímero SMD, dimensionado por ripple e inrush.
- Capacitores de saída conforme estabilidade/compensação exigida pelo datasheet; não selecionar apenas por capacitância nominal.
- Manter o loop VIN–switch–GND curto; nó SW pequeno e distante dos AFE e da referência.
- O valor final de C será fechado com a ferramenta/equações de projeto do TPS54360B e medição de ripple/overshoot.

## 8. Regulador 3,3 V
- Rail 3V3 deve alimentar ESP32 e lógica digital.
- Reservar preliminarmente 1,0–1,5 A de capacidade, sujeito à medição do pico de Wi-Fi (não usado nesta V1, mas o ESP32 pode ter picos de rádio se rádio não estiver desabilitado) e periféricos; a operação V1 será offline e firmware deve manter Wi-Fi/Bluetooth desabilitados.
- Preferir buck de 5 V para 3,3 V em vez de LDO linear se a corrente for elevada, para evitar dissipação P=(5−3,3)×I.
- A 0,8 A, um LDO dissiparia 1,36 W; isso é excessivo para encapsulamento pequeno sem análise térmica.
- Selecionar regulador de 3,3 V em encapsulamento SMD soldável manualmente e com corrente/transiente adequados. MPN ainda não aprovado.

## 9. Distribuição dos rails
- 5V_A: AVDD dos sete ADS8688, distribuição com ramais curtos e desacoplamento local.
- 5V_SYS: TFT/backlight somente conforme especificação do módulo e demais cargas 5 V.
- 3V3_SYS: ESP32, TFT lógica e buffers.
- DVDD dos ADS8688: 3,3 V é candidato, confirmar faixa do datasheet e compatibilidade.
- Não criar GND analógico e digital isolados sem plano de união. TI recomenda plano de terra único dedicado/contínuo e layout que mantenha analógico/ref afastados do ruído digital.
- O backlight pode precisar de driver separado, conforme a placa TFT.

## 10. Pontos de teste e telemetria
TPs obrigatórios: VIN_JACK, VIN_PROT, 5V_A, 5V_SYS, 3V3_SYS, GND, PGOOD_5V, RESET_MCU.
Adicionar footprint para medir corrente de entrada (jumper 0 Ω substituível por shunt durante ensaio) e pontos para observar ripple.
Firmware deve ler POWER_GOOD e impedir medições válidas enquanto rails estiverem fora de faixa.

## 11. Plano de ensaio
1. Fonte de bancada limitada em corrente, iniciar em 24 V e depois 30 V.
2. Medir polaridade correta/invertida sem carga destrutiva; validar bloqueio reverso.
3. Medir inrush e corrente de entrada com TFT apagada e backlight no máximo.
4. Testar 5 V com carga eletrônica de 0 a 3 A, degraus de carga, ripple e overshoot.
5. Testar 3,3 V com degraus até a carga de projeto; observar brownout.
6. Repetir com sete ADS8688 e TFT ativos.
7. Medir temperatura de buck, diodo, indutor, TVS e conectores em pior caso.
8. Aplicar ESD/surto somente com gerador e procedimento apropriados; verificar tensão máxima no VIN do buck.
9. Aprovar apenas se VIN do TPS54360B permanecer abaixo de 60 V recomendado em operação e abaixo dos limites absolutos em qualquer ensaio permitido, sem reset ou corrupção de leitura.

## 12. Estado
Entrada contínua 24–30 V congelada. SMBJ33A e TPS54360B são candidatos para avaliação, não BOM final. O ponto crítico é coordenar o clamp do TVS com a margem de tensão do buck, a impedância da fonte e a indutância do layout. Frequência, indutor, capacitores, diodo de polaridade, fusível e regulador 3,3 V permanecem abertos até fechar orçamento de carga e simular/ensaiar.

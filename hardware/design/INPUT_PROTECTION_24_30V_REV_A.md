# GS-NEWGEN — proteção de entrada 24–30 V DC estabilizados (Input Protection Rev A)

## 1. Requisitos congelados
- Fonte externa estabilizada de 24 V nominal.
- Faixa contínua de operação permitida: 24–30 V DC no jack.
- Não ligar diretamente a bateria de veículo nem a rede automotiva.
- O conjunto deve tolerar conexão/desconexão normal, inversão acidental de polaridade e transientes moderados compatíveis com uma fonte DC regulada e cabo de bancada.
- Não declarar imunidade a ISO 7637, load dump, jump-start ou ensaios automotivos. Esses perfis não fazem parte da especificação atual.

## 2. Sequência elétrica proposta
J1+ → F1 → DREV (Schottky série) → VIN_PROT.
- TVS1 unidirecional: cátodo em VIN_PROT, ânodo em GND, fisicamente junto a J1 e com retorno curto.
- C_IN bulk e cerâmicos entre VIN_PROT e GND, junto ao estágio buck.
- VIN_PROT alimenta U1 TPS54360B.
- J1 GND retorna ao plano GND de potência por caminho curto e largo.

Essa posição de DREV antes de TVS1 evita que a TVS unidirecional fique diretamente polarizada quando a fonte é conectada invertida. A corrente de surto positiva flui pelo DREV e é desviada pelo TVS no nó VIN_PROT.

## 3. Fusível F1
- Corrente de entrada calculada no cenário máximo hipotético: Pout=15 W, eficiência global 88%, VIN=24 V → Iin≈0,71 A.
- Considerar perdas no Schottky, corrente de partida dos capacitores e tolerância da fonte.
- Candidato inicial para avaliação: fusível SMD retardado de 1,5 A, tensão nominal DC ≥32 V (preferir 60 V DC ou maior), capacidade de interrupção apropriada à fonte.
- Não congelar o valor antes de medir inrush e corrente máxima real.
- Confirmar curva tempo-corrente, I²t, corrente de interrupção e temperatura de operação no datasheet do fusível selecionado.
- O fusível deve ficar próximo ao jack, antes dos elementos de proteção.

## 4. Proteção contra polaridade invertida DREV
Solução simples para primeiro protótipo:
- Schottky de potência em série, encapsulamento DPAK/TO-252 ou SMB/SMC com dissipação compatível.
- Requisitos de seleção: VRRM com margem sobre tensão de entrada/transientes, IF(AV) acima da corrente de entrada e corrente de surto, Vf baixo, curva térmica e footprint soldável manualmente.
- Candidato de estudo: STPS5H100-Y (100 V, 5 A, DPAK). Não é escolha final; verificar Vf real na corrente de 0,5–1 A, temperatura, leakage reverso e curva de derating.
- Estimativa de perda: a 0,7 A e Vf=0,5 V, P≈0,35 W. A queda reduz VIN_PROT; validar que o buck parte e regula a 24 V de entrada no pior caso.
- DPAK precisa de cobre suficiente para dissipação, mas mantém terminais e aba acessíveis à montagem manual.

Alternativa futura: MOSFET P-channel ou controlador de ideal diode com MOSFET N-channel. Só migrar se a queda do Schottky for termicamente ou energeticamente inaceitável. Para MOSFET, dimensionar VDS com margem, VGS máximo, RDS(on) a VGS real, SOA, avalanche e proteção de gate. Não escolher apenas por baixa resistência.

## 5. TVS1 — coordenação
Candidato de estudo: ST SMBJ33A unidirecional, SMB.
- VRWM=33 V, portanto acima do limite contínuo de 30 V.
- VBR min 36,7 V / typ 38,6 V / max 42,2 V.
- VCL max 53,3 V a IPP=11,8 A no pulso 10/1000 µs.
- Potência de pico nominal 600 W para a forma de onda especificada.
Fonte: https://www.st.com/resource/en/datasheet/smbj33a.pdf

Interpretação:
- O TVS não regula a tensão em 33 V; VRWM é a tensão de trabalho contínua.
- Em 30 V contínuos, não deve entrar em avalanche conforme especificação, mas verificar corrente de fuga máxima a quente.
- O clamp máximo de 53,3 V vale na corrente de ensaio publicada; a tensão real depende da corrente do surto.
- TPS54360B aceita VIN operacional até 60 V e tem absoluto de 65 V. A margem entre clamp publicado e 60 V é pequena, então não considerar coordenação automaticamente aprovada.
- O circuito não foi projetado para load dump automotivo nem para surto de energia elevada.
- Manter o TVS junto ao conector, trilhas curtas e largas e loop mínimo de retorno.
- Medir o pico no pino VIN do U1 com sonda de baixa indutância durante ensaio apropriado.

## 6. Filtro e capacitores de entrada
- Não usar indutor série grande ou filtro LC sem estudar estabilidade e amortecimento com o conversor buck.
- Primeira placa: usar capacitores cerâmicos locais e bulk conforme referência TI do TPS54360B, com rating de tensão suficiente para o clamp observado.
- Para VIN contínuo 30 V e possível clamp até cerca de 53 V, não usar capacitor cerâmico de 35/50 V sem prova de que a tensão máxima nos terminais fica abaixo da classificação com margem. Considerar X7R 100 V no nó protegido, verificando capacitância efetiva e disponibilidade em 0805/1206.
- O bulk eletrolítico/polímero SMD deve ter tensão nominal adequada (por exemplo 63 V) e ESR/ripple compatíveis; conferir inrush e temperatura.
- O capacitor de entrada do buck deve ficar junto ao loop VIN–PGND; minimizar área de comutação.

## 7. Proteção complementar e monitoramento
- O TPS54360B possui UVLO ajustável via EN; definir divisor para não iniciar abaixo da tensão mínima efetiva após a queda do Schottky.
- Evitar sobretensão contínua acima de 30 V por erro da fonte: pode-se incluir comparador/supervisor de sobretensão com latch ou enable, mas isso é uma camada distinta do TVS.
- Definir limite de desligamento por sobretensão acima de 30 V depois de conhecer tolerância e ripple da fonte. Exemplo de alvo de engenharia: bloquear em 31–32 V com histerese, mas não congelar sem tolerância do fornecedor da fonte.
- Adicionar test points VIN_JACK, VIN_PROT e GND.
- Um divisor de monitoramento ao ESP32 deve ser de alta impedância, protegido e não conectado ao ADC do MCU sem dimensionamento.

## 8. Estimativa preliminar do fusível e entrada
Pout máximo assumido 15 W:
- η=88%, VIN=24 V: Iin=15/(0,88×24)=0,71 A.
- η=85%, VIN=24 V: Iin=0,74 A.
- Considerar ainda o pico de carga dos capacitores e o consumo real.
O fusível de 1,5 A retardado é apenas candidato de ensaio. A curva deve suportar o inrush normal e abrir com falha antes que trilhas, jack ou semicondutores atinjam condição perigosa.

## 9. Ensaios de bancada
1. Confirmar polaridade do jack e marcação mecânica.
2. Fonte limitada em corrente, inicialmente 24 V.
3. Teste de inversão com fonte limitada e sem cargas downstream danificáveis; verificar corrente reversa e tensão em VIN_PROT.
4. Testar 24 V e 30 V contínuos, verificar que TVS não conduz significativamente e medir fuga/temperatura.
5. Medir queda e temperatura de DREV em carga máxima.
6. Medir inrush com osciloscópio e resistor/shunt de corrente adequado.
7. Testar resposta a transientes positivos e negativos com gerador de pulso apropriado e energia limitada; nunca usar a ECU real como fonte de surto.
8. Medir tensão diretamente no pino VIN do TPS54360B, com sonda de mola ou coaxial curto.
9. Verificar se o pico fica abaixo da faixa operacional com margem de engenharia; não usar o absoluto de 65 V como alvo normal.
10. Repetir com TFT/backlight, ESP32 e sete ADCs ativos.
11. Medir temperatura de F1, DREV, TVS, jack, buck e trilhas após estabilização térmica.

## 10. Critérios de aprovação
- 24–30 V contínuos sem condução relevante do TVS nem aquecimento anormal.
- Polaridade invertida bloqueada sem dano.
- Fusível não abre durante partidas normais e interrompe falha conforme curva/coordenação.
- Queda em DREV não impede regulação do buck.
- Transientes definidos no plano de ensaio não levam VIN do U1 além do limite operacional com margem.
- Nenhum reset do ESP32 nem corrupção de aquisição.
- Temperatura de todos os componentes dentro do derating.
- Nenhuma alegação de imunidade automotiva sem ensaios específicos.

## 11. Estado
Topologia de entrada Rev A definida para protótipo: F1 → Schottky série → nó VIN_PROT com TVS para GND. SMBJ33A, STPS5H100-Y e fusível retardado 1,5 A são candidatos, não BOM aprovada. A compatibilidade do TVS com o TPS54360B requer ensaio de surto medido. O instrumento permanece especificado apenas para fonte DC estabilizada 24–30 V, não para ligação direta à bateria ou chicote do veículo.

# GS-NEWGEN — revisão técnica de MOSFETs e sensoriamento de corrente (Rev D)

## 1. Correções aplicadas à Rev C
Esta revisão complementa a Rev C com requisitos de seleção e fecha detalhes que não podem ficar implícitos:
- O LTC3789 usa dois sistemas distintos: RSENSE para corrente do indutor/controle em modo corrente e RSENSE2 para limitação programável da corrente média de entrada ou saída. Não confundir as duas funções.
- O loop IOSENSE não é uma chave de corte independente nem um latch. É um loop analógico que atua no ITH e limita/regula a corrente; a resposta a curto e sobrecarga prolongada deve ser ensaiada.
- O filtro do loop de corrente não pode ser omitido: ADI recomenda filtro RF/CF; com os resistores típicos de 100Ω, CF de 1µF a 2,2µF. O loop de corrente deve ter resposta semelhante ao loop de tensão, crossover aproximadamente 1/10 da frequência de chaveamento e ganho decrescente a 20dB/década.
- O estudo Rev C tinha uma frase final com LTC3789EGN#PBF; o candidato de temperatura industrial permanece LTC3789IGN#PBF, SSOP-28 GN.
Datasheet: https://www.analog.com/media/en/technical-documentation/data-sheets/3789fc.pdf, seções Programming Input/Output Current Limit e Power MOSFET Selection.

## 2. LTC3789 — arquitetura de quatro MOSFETs
O controlador usa quatro N-MOSFETs:
- QA: chave superior do lado de entrada (switch A).
- QB: chave inferior do lado de entrada (switch B).
- QC: chave inferior do lado de saída (switch C).
- QD: chave superior do lado de saída (switch D).
Confirmar correspondência exata com a Figura 1 e o esquemático de aplicação escolhido antes de atribuir referências no símbolo.
A alimentação INTVCC é nominalmente 5,5V; a seleção deve considerar RDS(on) especificado a VGS real (4,5V é referência razoável, mas conferir a curva/condição exata) e não apenas VGS(th).

## 3. Envelope de seleção para QA–QD
Sem MPN congelado nesta revisão.
- VDS: não inferior a 60V como ponto de partida, condicionado à proteção de entrada, overshoot dos nós SW e medição. Considerar 80V se a perda de condução e carga de gate permanecerem aceitáveis.
- RDS(on): preferir ≤30mΩ a VGS=4,5V e temperatura especificada; calcular perda com RDS(on) corrigido para temperatura de junção (ADI usa fator de normalização térmica; aproximadamente 1,5 a 125°C é estimativa inicial).
- Qg/Qgd: não escolher por limite isolado. Calcular carga total dos quatro gates e corrente média/instantânea de drive, frequência, perdas de comutação e margem térmica. Alvo exploratório Qg ≤20–25nC é filtro de busca, não requisito universal.
- SOA, avalanche, Coss, Crss, recuperação do diodo intrínseco, capacitâncias, VGS(max), resistência térmica e cobre de dissipação devem ser comparados.
- Pacote: SO-8 convencional com terminais gull-wing laterais; rejeitar DFN, QFN, PowerPAK, LFPAK, LGA e variantes com pad inferior que exijam processo não disponível.
- O headline ID não é critério suficiente. Corrente admissível depende de Rθ, cobre, temperatura ambiente, duty e SOA.
- É permitido usar o mesmo MPN em QA–QD para simplificar montagem apenas se as perdas individuais calculadas forem aceitáveis.

## 4. LTC4367 — par de MOSFETs de proteção de entrada
Candidato de controlador permanece LTC4367IMS8#PBF (MSOP-8), confirmado no catálogo ADI como variante de encapsulamento MSOP, não DFN.
- O LTC4367 controla dois N-MOSFETs back-to-back para bloquear polaridade reversa e desconectar entrada fora da janela UV/OV.
- A bomba de carga fornece drive de gate elevado, até aproximadamente 13,1V acima de VOUT sob as condições do datasheet; verificar VGS(max) e clamp gate-source.
- A corrente de pull-up do GATE é pequena (aprox. 35µA); fuga total do gate dos MOSFETs deve ser baixa. ADI alerta que para reproduzir as curvas de drive, fuga total no GATE não deve exceder 1µA. Não escolher MOSFET de alta fuga.
- O MOSFET precisa suportar a maior diferença VIN–VOUT prevista nos eventos de falha, além de corrente e SOA durante a comutação. A tensão VDS não é definida apenas pelos 30V nominais da fonte.
- Dois MOSFETs discretos SO-8 convencionais são permitidos; evitar dual MOSFET em PowerPAK/DFN se não for soldável/inspecionável manualmente.
- RDS(on) deve ser calculado com VGS disponível real e temperatura; gate charge e leakage também são críticos.
- LTC4367 tem versões MSOP-8 e DFN; somente MSOP-8 é aceita. Catálogo oficial lista LTC4367IMS8#PBF e versão -1.
Fontes:
https://www.analog.com/media/en/technical-documentation/data-sheets/ltc4367.pdf
https://www.analog.com/en/products/ltc4367.html

## 5. Corrente média de saída — revisão do resistor e filtro
Para a opção ILIM=SGND, o limiar nominal é 50mV. Um shunt de 0,10Ω produz nominalmente 0,5A:
I_LIMIT,NOM = 50mV / 0,10Ω = 0,5A.
Dissipação nominal a 0,5A:
P = I²R = 0,025W.
Usar shunt de baixa indutância, preferencialmente 2512, com potência nominal e derating adequados; 0,5W é uma classe inicial confortável, mas tolerância e pulsos ainda precisam ser avaliados.
O filtro recomendado pelo datasheet deve ser implementado conforme as Figuras 7/8:
- RF na ordem de 100Ω em cada entrada IOSENSE, seguindo topologia exata do desenho.
- CF de 1µF a 2,2µF com os resistores de 100Ω típicos.
- R_SENSE2 entre capacitor bulk de saída e capacitor(es) de desacoplamento/carga, conforme Figura 7; os pinos IOSENSE devem medir o shunt em Kelvin.
- A topologia, sentido do shunt e posição dos capacitores devem ser reproduzidos exatamente a partir da figura de aplicação, não inferidos só pelo nome do pino.
- Se corrente limite for 0,5A, o limite real deve ser calculado com limiar min/max de ILIM e tolerância do shunt. Confirmar no datasheet o erro devido às correntes de polarização em IOSENSE; acima de ~3,2V, os pinos têm correntes de fonte diferentes, que podem exigir compensação dos resistores RF.
- O loop de corrente deve ser compensado para crossover ~fSW/10 e inclinação de −20dB/dec; verificar estabilidade com carga, capacitância e cabos reais.
- O circuito não substitui uma proteção de curto-circuito independente se a análise de risco exigir corte latched. Pode ser necessário latch externo.

## 6. RSENSE do indutor
A fórmula de buck da ADI é:
IOUT(MAX,BUCK) = 90mV/RSENSE + ΔIL/2.
A fórmula de boost inclui 140mV/RSENSE e fator VIN/VOUT; usar a expressão oficial para o pior caso da faixa. O valor de 0,15Ω da Rev C é apenas estimativa para buck mode, não limite global aprovado.
A Rev C calculou ΔIL=0,12A apenas no modo buck em VIN=30V, VOUT=24V, 400kHz, L=100µH. Não extrapolar esse ripple para VIN=24V, transição buck-boost.
Dimensionar RSENSE com margem de 20–30% abaixo do máximo calculado para as regiões aplicáveis, segundo ADI; confirmar corrente máxima em boost/transição e limite de pico em falha antes de fixar.

## 7. Proteção da entrada LTC4367 — thresholds e MOSFETs
A janela UV/OV deve ser definida a partir da fonte real:
- VIN contínuo permitido: 24–30V.
- UV threshold: abaixo da menor tensão real da fonte sob carga, mas acima da região em que conversores podem perder regulação; ainda não definido.
- OV threshold: acima do pior 30V contínuo + tolerância/ripple, mas abaixo do limite de estresse escolhido para o estágio a jusante. Não adotar 32–34V sem calcular os piores casos de divisor, comparador e overshoot.
- O LTC4367 desliga MOSFETs; não limita linearmente o VIN nem absorve energia de surto. O MOSFET deve suportar a tensão transitória enquanto bloqueia.
- O datasheet mostra exemplos com MOSFETs de 100V e exige avaliar tensão VDS máxima e SOA. Como o projeto atual é fonte de bancada 24–30V, não reivindicar proteção contra load dump/ISO 7637.
- O atraso padrão de recuperação é 32ms; LTC4367-1 é 500µs. Escolher variante após definir recuperação aceitável para o instrumento. O padrão 32ms pode ser desejável para evitar repetição de partida em fonte instável.
- O resistor divider UV/OV/SHDN deve ser calculado a partir da topologia oficial e limites min/max dos comparadores; não preencher valores por estimativa simples de divisor sem verificar o esquema completo.

## 8. Layout e montagem manual
- LTC3789 SSOP-28 GN e LTC4367 MSOP-8.
- QA–QD em SO-8 convencional, com espaço entre componentes para ferro e inspeção.
- Shunts 2512 com terminais acessíveis, pads Kelvin independentes.
- Resistores/capacitores de sinal 0805; bulk 1206/1210 ou pacote SMD maior.
- Evitar trilhas de sense sob ou paralelas a SW1/SW2 e gates.
- Minimizar loops de comutação; manter cobre SW estritamente necessário.
- Planejar dissipação por áreas de cobre sem exigir pad inferior em CI.
- Test points: VIN_PROT, VOUT_ECU, GND, PGOOD, RUN, ITH (sonda alta impedância), IOSENSE+/- e SENSE+/-.
- Adicionar pontos para medir VGS e VDS dos MOSFETs com loops de sonda curtos.
- Não colocar test points que aumentem parasitas nos nós de alta dv/dt.

## 9. Gate de aprovação antes de congelar BOM
1. Fechar perfil de fonte 24–30V e transientes admissíveis.
2. Calcular divisores UV/OV do LTC4367 com tolerâncias.
3. Selecionar MOSFETs de entrada e provar leakage ≤1µA total no GATE.
4. Selecionar QA–QD por perdas e SOA, não por ID headline.
5. Calcular RSENSE em buck, crossover e boost.
6. Fechar loop IOSENSE com RF/CF e análise de estabilidade.
7. Rodar simulação (LTspice ou ferramenta equivalente) e revisar worst-case.
8. Gerar esquemático e executar ERC.
9. Construir placa de teste de potência separada.
10. Testar em fonte programável e carga eletrônica; ECU real desconectada.
11. Medir temperatura por 30–60 min e validar margem.
12. Só depois liberar BOM/PCB.

## Status
LTC3789IGN#PBF em SSOP-28 e LTC4367IMS8#PBF em MSOP-8 permanecem candidatos preferenciais. Nenhum MOSFET MPN foi congelado. A Rev C não deve ser usada isoladamente para compra/fabricação; esta Rev D adiciona as condições necessárias para fechar o estágio. A PCB integralmente SMD, sem BGA/CSP/LGA/QFN/DFN e montável manualmente continua obrigatória.

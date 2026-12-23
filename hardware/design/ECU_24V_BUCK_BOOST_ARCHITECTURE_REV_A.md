# GS-NEWGEN — arquitetura corrigida da alimentação da ECU (24V Buck-Boost Rev A)

## 1. Correção arquitetural obrigatória
O jack do instrumento recebe fonte DC estabilizada de 24 V nominal, com faixa contínua admitida de 24–30 V. O módulo GS/ECU deve receber 24 V regulados em toda essa faixa.
Um buck simples não atende: com VIN=24 V não tem margem para regular 24 V; com VIN=30 V não pode entregar 30 V diretamente à ECU. É necessário conversor não inversor buck-boost capaz de operar com VIN menor, igual e maior que VOUT.
Esta saída é independente dos rails auxiliares 5V_SYS e 3V3_SYS.

## 2. Arquitetura de potência corrigida
J1 24–30 V
→ proteção geral de entrada (F1, proteção reversa, TVS coordenado)
→ barramento VIN_PROT
→ três ramais independentes:
A. U_ECU buck-boost não inversor → 24V_ECU_REG → proteção eletrônica de saída / limite de corrente fixo → J_ECU.
B. U_5V buck → 5V_SYS → 5V_A para AVDD dos ADS8688 e cargas 5V autorizadas.
C. U_3V3 buck → 3V3_SYS para ESP32, DVDD dos ADS8688 e lógica.

Não derivar a alimentação ECU a partir do 5V_SYS. Não conectar VIN_JACK diretamente ao conector ECU.

## 3. Requisito de saída ECU
- VOUT nominal regulada: 24,0 V.
- Deve permanecer regulada quando VIN=24 V, 27 V e 30 V.
- Corrente observada anteriormente no módulo: aproximadamente 140 mA (registro de observação, não corrente máxima garantida).
- Envelope de projeto provisório para o conversor: 0,5 A contínuos a 24 V (12 W), sujeito a medir inrush, corrente de repouso, corrente em funcionamento, estados de falha e tolerância entre unidades.
- A limitação fixa de corrente na saída é requisito independente do firmware. Valor de trip final não deve ser escolhido até medir inrush e carga real. Deve ficar acima do inrush normal, abaixo da corrente perigosa para chicote/módulo e ter resposta apropriada.
- Saída deve ter habilitação por hardware, estado OFF seguro durante power-up e descarga/tempo de desligamento avaliado.
- A saída ECU deve ser desabilitada quando qualquer rail de controle estiver em falha ou o operador não tiver iniciado o teste.

## 4. Controlador buck-boost candidato para avaliação
Analog Devices LTC3780:
- Controlador síncrono de quatro chaves externas, não inversor, um indutor.
- VIN operacional 4–36 V; VOUT programável 0,8–30 V; permite VIN acima, abaixo ou igual a VOUT.
- Frequência 200–400 kHz.
- PGOOD, soft-start, foldback current limit e OVP.
- Encapsulamento 24-lead SSOP (gull-wing, sem pad térmico exposto) ou 32-lead QFN. A versão SSOP-24 é a única considerada para a montagem manual.
- Exige quatro MOSFETs N-channel externos, drivers bootstrap, indutor, sense resistor, capacitores e rede de compensação. Não é um módulo integrado simples.
Fontes:
https://www.analog.com/en/products/ltc3780.html
https://www.analog.com/media/en/technical-documentation/data-sheets/LTC3780.pdf
https://www.analog.com/en/products/ltc3780.html (SSOP-24 product/package information)

O LTC3780 é candidato forte para estudo, não selecionado/liberado. Confirmar distribuição, disponibilidade da variante LTC3780EG#PBF (SSOP-24), errata e design files antes da BOM.

## 5. Razão para não usar LTM4607 / TPS2662 como solução direta
- LTM4607 é um buck-boost μModule com LGA; proibido pela regra de montagem manual/sem LGA.
- TPS2662 é eFuse em VSON 3×3 mm; pacote proibido. Não utilizar no protótipo manual.
- LTC4368 é um controlador de proteção MSOP-10 com MOSFETs externos, mas seu datasheet alerta que VOUT não pode ser hot-swapped com fontes acima de 24 V. Como o trilho nominal da ECU é 24 V e o circuito terá comutação/conexão de carga, não adotá-lo sem análise específica desse limite e sequência; procurar solução de proteção alternativa ou demonstrar condições seguras.
- Não confundir um controlador de proteção/eFuse com o conversor buck-boost: são funções distintas.

## 6. Dimensionamento inicial de potência
Com envelope provisório 24 V × 0,5 A = 12 W:
- Para eficiência hipotética de 90%, P_IN≈13,33 W.
- I_IN a 24 V ≈0,556 A; a 30 V ≈0,444 A.
- Para a carga observada de 140 mA, P_OUT≈3,36 W; a 90% de eficiência, I_IN≈0,156 A a 24 V.
- O conversor e os MOSFETs devem ser dimensionados para o envelope de 0,5 A e condições térmicas, não apenas para o valor observado de 140 mA.
- O caso VIN=VOUT=24 V é a condição de transição buck/boost e precisa ser ensaiado; não assumir que a corrente de ripple ou eficiência seja igual ao modo buck.
- Calcular o indutor e o sense resistor usando a topologia e fórmulas específicas do LTC3780, depois de definir frequência, MOSFETs, corrente limite e ripple alvo. Não escolher indutor genérico antes da análise.
- Saída regulada de 24 V exige divisor FB com referência de 0,8 V; calcular resistor superior/inferior e corrente de divisor conforme datasheet.

## 7. Proteção eletrônica de saída
Requisitos funcionais:
- Limite de corrente fixo por hardware, independente do ESP32.
- Proteção contra curto-circuito e sobrecarga sustentada.
- Desligamento comandado por hardware/MCU, com pull-down/pull-up seguro para manter ECU OFF durante reset.
- Detecção de corrente e fault report ao ESP32.
- Evitar backfeed da ECU para a fonte ou para outros rails quando desligado.
- Dimensionar FETs, shunt, dissipação e SOA.
Não selecionar MPN de eFuse enquanto os candidatos disponíveis forem somente VSON/QFN/DFN. Avaliar solução com controlador em SOIC/MSOP e MOSFETs gull-wing discretos, ou circuito discreto de limite com comparador e latch.

## 8. Sequência e intertravamentos
1. VIN válido (24–30 V).
2. 5V_SYS e 3V3_SYS estabilizados.
3. ESP32 inicializado e autodiagnóstico concluído.
4. Operador confirma conexão e inicia teste.
5. Hardware ECU_EN libera o conversor buck-boost e o estágio de proteção de saída.
6. PGOOD 24V_ECU_REG válido e corrente dentro do limite.
7. Firmware inicia aquisição; se falha de alimentação, desliga ECU_EN e invalida dados.
8. Reset, watchdog, brownout ou falha de software devem resultar em ECU_EN=OFF por hardware.

## 9. Plano de validação sem ECU real
- Primeiro usar carga eletrônica/resistiva de 24 V.
- Testar VIN=24, 27 e 30 V.
- Testar VOUT sem carga, 140 mA, 250 mA e 500 mA.
- Degraus de carga e inrush controlado.
- Curto-circuito por fixture de ensaio com limitação de energia, sem conectar ECU.
- Medir ripple, overshoot, undershoot, PGOOD, corrente, eficiência e temperaturas.
- Testar falha de MCU/reset/watchdog e confirmar que ECU_EN cai.
- Testar backfeed e desligamento.
- Só conectar módulo GS real após validação de saída, proteção, limite e sequência.

## 10. Decisões pendentes
1. Confirmar se o valor observado de 140 mA é em funcionamento normal, com quais cargas/estados e se inclui pico de inicialização.
2. Medir corrente de inrush e máximo em todas as condições previstas.
3. Definir envelope final (0,5 A provisório).
4. Estudar LTC3780 SSOP-24: MOSFETs, indutor, Rsense, compensação, frequência e perdas.
5. Selecionar proteção eletrônica de saída compatível com montagem manual.
6. Coordenar proteção geral de entrada com o ramo ECU e com os rails auxiliares.
7. Atualizar árvore de potência e BOM após cálculos.

## Estado
Correção arquitetural obrigatória registrada. O projeto anterior que tratava apenas dos rails 5 V/3,3 V estava incompleto para alimentar a ECU com 24 V regulados. O buck-boost 24 V passa a ser um terceiro ramo primário e prioritário. LTC3780 SSOP-24 é candidato de pesquisa, não decisão final. Não fabricar nem conectar ECU com a arquitetura antiga.

# GS-NEWGEN — arquitetura e orçamento preliminar de alimentação (Power Rev A)

## 1. Requisitos fixos e itens ainda abertos

### Requisitos fixos do projeto
- Entrada de alimentação pelo jack: mínimo de 24 V DC.
- Alimentação do instrumento independente da ECU GS.
- Operação offline.
- Sete ADS8688.
- ESP32-WROOM-32E.
- TFT 3,5 pol.; backlight e pinout do módulo ainda precisam ser confirmados.
- PCB 100% SMD, soldável manualmente; sem BGA/CSP/WLCSP/LGA/QFN/DFN.
- Medição funcional de sinais DC até 28–30 V é requisito do front-end, não especificação automática da entrada de alimentação do instrumento.

### Decisões pendentes que bloqueiam a seleção final do conversor
- Tensão máxima contínua admitida no jack.
- Tensão máxima transitória e perfil de transientes na fonte externa.
- Fonte de 24 V regulada de bancada ou fonte veicular/bateria.
- MPN exato da TFT e corrente do backlight.
- MPN/variante exata do ESP32-WROOM-32E e periféricos.
- Temperatura ambiente máxima de projeto.

Não confundir a faixa de medição dos pinos da GS (0–28/30 V) com a faixa de entrada do jack que alimenta o próprio instrumento.

## 2. Orçamento preliminar de cargas

### ADS8688
TI informa consumo típico de 65 mW por dispositivo, com AVDD nominal de 5 V:
- 7 × 65 mW = 455 mW.
- Corrente equivalente de potência a 5 V: 455 mW / 5 V = 91 mA.

Esse valor é estimativa típica de potência do ADC, não orçamento total da placa nem corrente máxima garantida.

### Outras cargas
| Bloco | Alimentação planejada | Orçamento inicial |
|---|---|---|
| 7 × ADS8688 AVDD | 5 V | 91 mA equivalentes típicos |
| ESP32-WROOM-32E | 3,3 V | Reservar até 600 mA para dimensionamento inicial; confirmar pico real e módulo |
| TFT lógica | 3,3 V | Confirmar pelo módulo |
| TFT backlight | 5 V ou rail do módulo | TBD; medir/consultar MPN |
| ADS8688 DVDD ×7 | 3,3 V candidato | TBD; calcular com dados elétricos e medir |
| Buffers/decoder/mux | 3,3 V candidato | TBD; depende dos MPN |
| Botões e sinalização | 3,3 V | Baixo, TBD |

### Reserva de dimensionamento
- Conversor primário 24 V → 5 V: alvo preliminar de 2 A contínuos, sujeito à confirmação térmica, corrente de backlight e eficiência.
- Regulador 5 V → 3,3 V: alvo preliminar de 1 A contínuo, sujeito a dissipação e picos do ESP32.
- Esses valores são metas de capacidade da arquitetura, não corrente já medida nem aprovação de BOM.
- Se o backlight exigir corrente alta, avaliar alimentação/driver próprio para ele e não somar a corrente do LED ao rail de lógica sem verificar o módulo.

## 3. Árvore de alimentação proposta

JACK DC (VIN >= 24 V; VIN_MAX ainda não especificado)
→ proteção de entrada e filtro EMI
→ conversor buck principal 5 V / 2 A (alvo preliminar)
→ 5V_A: AVDD dos sete ADS8688, com distribuição em estrela/ramais curtos e desacoplamento local
→ 5V_SYS: entrada do regulador 3,3 V
→ 3V3_SYS: ESP32, lógica TFT e circuitos digitais, conforme compatibilidade dos MPN
→ 3V3_ADC: opcionalmente regulador dedicado de baixo ruído para DVDD dos ADS8688, caso teste de ruído/PSRR demonstre benefício; não duplicar rails sem necessidade.

A separação 5V_A/5V_SYS deve ser implementada por topologia de distribuição, filtragem e retorno controlado; não criar terras separados sem estratégia de ligação. A TI recomenda um plano de terra dedicado contínuo, mantendo sinais analógicos afastados das linhas digitais.

## 4. Proteção de entrada
Arquitetura funcional, sem valores ainda congelados:
1. Jack com polaridade mecânica definida e footprint SMD/reforçado conforme esforço.
2. Fusível ou PTC dimensionado para corrente de entrada, inrush, corrente de partida e falha.
3. Proteção de polaridade reversa por MOSFET em configuração apropriada ou solução equivalente.
4. TVS selecionado somente depois de definir VIN_MAX e perfil transitório; tensão de standoff acima da máxima contínua, clamp abaixo do limite absoluto do conversor.
5. Filtro de entrada com amortecimento e estabilidade verificados; evitar LC sem análise de interação com o conversor.
6. Proteção contra subtensão/sobretensão e power-good conforme necessidade.
7. Soft-start/inrush controlado para não reiniciar o instrumento ao conectar.

Não selecionar TVS, fusível, MOSFET ou buck por uma suposição de 24 V nominal. Se o jack puder receber bateria veicular ou uma fonte não regulada, a qualificação de transientes muda substancialmente.

## 5. ADS8688 — requisitos de desacoplamento e referência
Conforme TI ADS8684/ADS8688 datasheet SBAS582C:
- AVDD: 4,75–5,25 V; nominal 5 V.
- DVDD: faixa digital permitida conforme tabela de características; 3,3 V é candidato compatível com ESP32, a confirmar no projeto.
- AVDD: desacoplamento mínimo local de 10 µF e 1 µF por dispositivo, com o capacitor de 1 µF muito próximo ao pino.
- DVDD: mínimo 10 µF próximo ao dispositivo, além de desacoplamento local de alta frequência conforme layout.
- Referência interna 4,096 V: REFCAP requer capacitores indicados pela TI (1 µF e 22 µF) com conexões curtas e sem vias entre pino e capacitores; REFIO requer 10 µF quando referência interna é usada.
- Confirmar todos os capacitores, dielétrico, tensão nominal, DC bias e encapsulamento no esquemático final.
- O projeto deve seguir a figura de layout recomendada pela TI: manter entradas e referência afastadas de linhas digitais; plano de terra único contínuo e retornos curtos.

Fonte primária: https://www.ti.com/lit/ds/symlink/ads8688.pdf — datasheet SBAS582C, características elétricas e seção 10.

## 6. Distribuição e integridade
- Usar ramais curtos para AVDD e capacitores junto a cada TSSOP-38.
- Evitar que corrente pulsante do backlight ou do ESP32 retorne pela região analógica.
- Manter retorno digital e analógico em plano contínuo, controlando caminhos de corrente pelo posicionamento e roteamento; não dividir o plano sem justificativa.
- Separar fisicamente buck, indutor e nó SW das entradas analógicas e referência.
- Prever test points: VIN, 5V_A, 5V_SYS, 3V3_SYS, 3V3_ADC (se existir), GND, RESET e POWER_GOOD.
- Prever pontos de medição de ripple com loop de sonda curto.

## 7. Ensaios de bancada necessários
1. Medir VIN mínimo/máximo e transientes da fonte escolhida antes de conectar a placa.
2. Testar proteção de polaridade e limite de corrente com fonte limitada.
3. Medir partida/inrush, corrente estacionária e queda de VIN.
4. Testar 5 V com carga eletrônica de 0–2 A; medir ripple, overshoot, resposta a degrau e temperatura.
5. Testar 3,3 V com carga eletrônica e degraus simulando picos do ESP32.
6. Repetir com TFT/backlight desligado e ligado em brilho máximo.
7. Repetir com aquisição SPI ativa em todos os sete ADS8688.
8. Medir ripple nos pinos AVDD/DVDD e ruído nos canais com entradas em curto/referência estável.
9. Verificar reset indevido do ESP32 e integridade das amostras durante variações de carga.
10. Ensaiar operação térmica no pior caso definido.

## 8. Critérios de aprovação preliminares
- 5 V permanece dentro de 4,75–5,25 V em cada ADS8688, incluindo degraus e temperatura.
- 3,3 V permanece dentro da faixa de todos os componentes e sem brownout do ESP32.
- Sem reset ou corrupção de aquisição durante varredura e atualização TFT.
- Ripple e ruído compatíveis com a precisão de apresentação desejada (0,1 V), a definir por orçamento de erro.
- Proteções não conduzem nem limitam em operação normal.
- Temperaturas dentro dos limites dos componentes e margens de derating.
- Ensaios documentados com instrumentos, condições, revisão e resultados.

## 9. Estado
Arquitetura de alimentação preliminar Rev A. A topologia 5 V + 3,3 V é recomendada para prosseguir no esquemático, mas nenhum MPN/valor de proteção foi aprovado. VIN máximo é uma pendência crítica. Não conectar uma fonte veicular ou bateria ao jack antes de definir a faixa e qualificar a proteção.

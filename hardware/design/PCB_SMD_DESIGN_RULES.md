# GS-NEWGEN — diretriz de projeto PCB 100% SMD

## Requisito obrigatório do projeto
Toda a placa eletrônica do GS-NEWGEN deve utilizar componentes de montagem em superfície (SMD). Não planejar resistores, capacitores, diodos, transistores, circuitos integrados ou componentes passivos PTH/through-hole na PCB.

A diretriz vale para:
- Front-end de medição dos 50 canais.
- Sete ADS8688 e circuitos de referência/alimentação.
- Proteção de entrada e condicionamento analógico.
- Reguladores DC/DC e proteção da entrada de alimentação.
- Decodificador de chip-select e lógica digital.
- ESP32-WROOM-32 (módulo SMD, não DevKit soldado na placa final).
- Drivers, buffers, conectores e componentes de interface quando houver versões SMD adequadas.

## Conectores e montagem mecânica
Preferir conectores SMD com retenção mecânica e especificação de corrente/tensão compatível. Para conectores sujeitos a esforço de cabo, avaliar reforço mecânico no gabinete, ancoragem e alívio de tração. Não adotar PTH automaticamente: qualquer exceção exigirá aprovação explícita antes de liberar a PCB.

## Regras de footprint
- Usar footprints oficiais/checados do fabricante ou biblioteca KiCad validada.
- Conferir dimensões, pitch, orientação, pin 1, courtyard, altura e keepout.
- Não escolher footprint apenas pelo nome genérico.
- Para componentes críticos, vincular fabricante + MPN + encapsulamento na BOM.
- Incluir test points SMD para alimentação, GND, SPI, CS e nós de calibração; posicioná-los para acesso com pogo pins.
- Marcar claramente polaridade e pin 1 na serigrafia.

## Diretrizes de fabricação e montagem
- Preferir encapsulamentos compatíveis com montagem SMT industrial e retrabalho: resistores/capacitores 0603 como padrão inicial; 0402 somente quando necessário e aprovado.
- CIs em TSSOP/QFN/LQFP conforme disponibilidade, dissipação, precisão e capacidade de montagem.
- Evitar BGA na V1.
- Prever fiduciais globais e locais, tooling holes fora da área elétrica, painelização conforme fabricante.
- Separar zonas analógica, digital e potência; definir retorno de GND sem criar loops.
- Posicionar desacoplamento junto aos pinos de alimentação de cada CI.
- Proteções de entrada junto aos conectores, com caminho de corrente e dissipação dimensionados.
- Revisar largura de trilhas, clearances, creepage, cobre, vias térmicas e aquecimento.

## Critérios especiais do instrumento
- As 50 entradas devem permanecer eletricamente independentes no front-end, sem multiplexador analógico comum antes da proteção/ADC.
- Cada entrada deve ter proteção e impedância compatíveis com a faixa 0–28 V DC e com a precisão de 0,1 V pretendida.
- O circuito de entrada não pode aplicar tensão da ECU ao ESP32.
- Separar alimentação da ECU (30/15/GND) da alimentação interna da eletrônica, com proteção e supervisão próprias.
- A faixa 0–28 V DC não equivale a imunidade a transientes automotivos; proteção contra surtos e inversão deve ser especificada e testada.
- Não liberar PCB antes de análise de erro, calibração por canal, tolerância dos resistores, referência ADC, faixa configurada e dissipação.

## Entregáveis antes da fabricação
1. Esquemático KiCad completo.
2. PCB KiCad com DRC sem erros não aprovados.
3. BOM com MPN, fabricante, encapsulamento, quantidade e alternativa aprovada.
4. Arquivos Gerber, furação e posição de componentes (Pick & Place).
5. Desenho de montagem e orientação dos componentes.
6. Plano de testes elétricos e calibração.
7. Revisão independente de alimentação, proteção e isolamento funcional.

## Estado
Esta é uma diretriz obrigatória de projeto. Ainda não é uma PCB liberada para fabricação. O circuito, footprints e BOM devem ser concluídos e revisados antes de gerar os arquivos de produção.

# Front-end analógico V2 — 36 canais sequenciais

## Requisitos confirmados
- 36 posições físicas mapeadas.
- Aquisição DC sequencial: um canal por vez, em varredura automática.
- Faixa funcional de medição por canal: 0–28 V DC.
- Maioria dos sinais esperada abaixo de 5 V.
- Valores CAN-H = 6,0 V e CAN-L = 18,1 V são medições de bancada informadas pelo responsável técnico e devem ser preservadas no perfil, ainda sem limites de aprovação.
- Alimentação ECU 24 V nominal; entrada externa do equipamento 8–30 V.
- Não realizar transmissão CAN nem acionamento de solenoides na V1.

## Topologia candidata por canal
Conector/chicote -> proteção primária de transientes e polaridade -> resistor de limitação -> divisor de tensão -> filtro RC -> buffer de alta impedância (se necessário após orçamento de erro) -> entrada ADC.

A topologia e os componentes ainda não são liberados para fabricação. A seleção de TVS, resistores, capacitor, amplificador e layout depende da tensão de falha, transientes esperados, impedância admissível do circuito testado e ensaios.

## ADS8688 — candidato, não BOM fechado
O ADS8688 tem 8 canais, 16 bits, multiplexador com varredura manual/automática, SPI e faixas unipolares até 0–10,24 V. A impedância de entrada especificada é 1 MΩ e a proteção interna indicada é até ±20 V.
- 5 unidades dariam 40 entradas ADC para 36 posições.
- O ADC não aceita diretamente os 28 V máximos do projeto.
- A proteção interna ±20 V não deve ser usada como proteção primária.
- Cada canal precisa de atenuação externa e proteção dimensionada.
- A impedância de 1 MΩ carrega o divisor; calcular a razão real ou inserir buffer adequado.
- Cinco ADCs compartilham SCLK/MOSI/MISO, com seleção individual de chip-select, ou topologia de cadeia se a análise de firmware/temporização justificar.
- A varredura dos 36 canais será sequencial no firmware; o multiplexador interno de cada ADC pode reduzir a comutação externa.

## Exemplo matemático, não circuito aprovado
Um divisor ideal 1:6 mapeia 28 V para 4,667 V, dentro da faixa 0–5,12 V do ADS8688. Resolução ideal: 5,12/65536 = 78,125 µV no ADC, equivalente a 0,469 mV na entrada com razão 1:6.
Esse cálculo ignora carga do ADC, tolerâncias, offset, ruído, proteção, fuga, buffer, temperatura e calibração. Portanto não representa precisão garantida nem valores finais dos resistores.

## Canais que não devem ser tratados como sinais comuns
As linhas de alimentação 30/15 e os terras do módulo precisam de monitoramento e topologia próprios. Não devem ser conectados ao banco de 36 entradas de sinal sem revisão do mapeamento e do esquema de aterramento. CAN-H e CAN-L serão medidos passivamente em DC, sem transceptor ativo na V1.

## Plano de validação
1. Simular divisor com a impedância de entrada real do ADC e buffer.
2. Simular filtro e resposta a transientes/limitação de corrente.
3. Verificar carga introduzida no circuito sob teste.
4. Calibrar em 0,5; 1; 2; 3,3; 5; 6; 12; 18,1; 24 e 28 V com fonte de referência e multímetro calibrado.
5. Testar todos os canais e crosstalk durante varredura.
6. Testar perda SPI, canal aberto, curto à referência e sobretensão controlada, sem ECU conectada.
7. Só então ensaiar com ECU funcional e limites de aprovação derivados de várias unidades/medições.

## Fontes técnicas
Texas Instruments, ADS8684/ADS8688 datasheet, SBAS582C:
https://www.ti.com/lit/ds/symlink/ads8688.pdf

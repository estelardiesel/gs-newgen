# GS-NEWGEN — integração dos rails 5V/3V3, sequência e orçamento (Rev A)

## 1. Árvore consolidada
J1 24–30 V DC estabilizados
→ F1 + proteção de polaridade + TVS coordenado + filtro
→ U1 TPS54360B candidato, 5V_SYS (capacidade-alvo 3 A)
→ U2 TPS54202H candidato, 3V3_SYS (capacidade-alvo de projeto 1,5 A)
→ distribuição:
- 5V_A: AVDD dos sete ADS8688.
- 5V_SYS: entrada de U2 e TFT/backlight apenas se módulo aceitar.
- 3V3_SYS: ESP32, DVDD dos ADS8688, buffers/decoder/mux e lógica TFT conforme especificações.

A nomenclatura 5V_SYS representa saída principal antes da distribuição; 5V_A deve ser um ramal filtrado/roteado para ADCs, não uma fonte isolada nem um GND separado. Se necessário, adicionar bead/RC ou regulador pós-buck após medições de ruído e queda de tensão. Não adicionar ferrite sem avaliar corrente, DCR, ressonância e resposta transitória.

## 2. Orçamento de potência preliminar
- Rail 5V máximo de projeto: 3 A = 15 W.
- Rail 3V3 a 1,5 A: 4,95 W de saída.
- Com eficiência hipotética de 90%, U2 retira aproximadamente 5,5 W de 5V, isto é, 1,10 A.
- Restariam cerca de 1,90 A no rail 5V para AVDD dos ADCs, backlight, TFT e margem, se 3 A realmente estiver disponível em regime térmico.
- Sete ADS8688: estimativa típica agregada de 455 mW para o dado de potência citado no datasheet, mas verificar o que inclui e acrescentar DVDD, referência e demais consumos conforme tabela elétrica.
- O rail 5V não pode ser fechado sem corrente real do módulo TFT/backlight e medição do consumo da placa com todos os ADCs.
- 3V3 de 1,5 A é capacidade-alvo, não afirmação de consumo.

## 3. Estratégia de retorno e ruído
- Um plano GND contínuo e bem definido.
- Região de comutação de U1 e U2 compacta e afastada do front-end analógico, REFCAP/REFIO e entradas.
- Correntes pulsantes de backlight e buck não devem atravessar o retorno de referência dos ADCs.
- Retorno de cada ADS8688 e seus capacitores locais devem ter conexão curta ao plano.
- Roteamento Kelvin do feedback dos reguladores, longe de SW.
- Não passar SCLK, MOSI, CS ou sinais de display sob a região de alta impedância analógica.
- Test points de cada rail próximos às cargas, além de junto aos reguladores.

## 4. Sequência de partida e supervisão
1. VIN dentro da faixa contínua e polaridade correta.
2. U1 gera 5V_SYS.
3. Supervisor confirma 5V_SYS dentro da janela; então libera U2 EN.
4. U2 gera 3V3_SYS.
5. Supervisor confirma 3V3_SYS; então libera RESET do ESP32 e dos ADCs conforme a sequência definida.
6. Firmware espera tempo de estabilização da referência e inicialização de cada ADC antes de marcar amostras válidas.

Não usar GPIO diretamente para segurar RESET de hardware se o MCU ainda não estiver alimentado. Usar pull resistors e supervisor com saídas em estado seguro durante power-up. A lógica final do reset dos ADS8688 será documentada no bloco de aquisição.

## 5. Supervisão e estados de falha
- VIN_UV: fonte abaixo do limite definido; bloquear aquisição.
- 5V_UV/OV: desligar ou manter reset de cargas sensíveis.
- 3V3_UV/OV: manter ESP32/ADC em reset.
- PGOOD: sinal lógico ao ESP32 somente após nível compatível com 3,3 V.
- Brownout durante aquisição: invalidar amostras do ciclo e reinicializar driver; nunca exibir valores antigos como atuais.
- Curto/overload: reguladores entram em proteção; firmware informa falha de alimentação após reinicialização.

## 6. Pontos de teste
TP1 VIN_JACK; TP2 VIN_PROTECTED; TP3 5V_SYS; TP4 5V_A; TP5 3V3_SYS; TP6 GND; TP7 5V_PGOOD; TP8 3V3_PGOOD; TP9 ADC_RESET; TP10 MCU_RESET.
Prever footprint de 0 Ω para medição de corrente de cada ramal de alimentação e opção de shunt durante validação.

## 7. Matriz de validação integrada
| Teste | Condição | Critério |
|---|---|---|
| PWR-01 | VIN=24 V, sem carga | Partida sem oscilação |
| PWR-02 | VIN=30 V, sem carga | Rails dentro da faixa |
| PWR-03 | 5V_SYS 0–3 A | Sem overshoot/queda fora da tolerância; térmica aprovada |
| PWR-04 | 3V3_SYS 0–1,5 A | Sem brownout; térmica aprovada |
| PWR-05 | Degrau de 3V3 0,2→1,2 A | Sem reset do ESP32 |
| PWR-06 | TFT/backlight máximo | Rails dentro da faixa |
| PWR-07 | 7 ADCs ativos e SPI em varredura | Sem amostras corrompidas |
| PWR-08 | Fonte no limite 24 V | Operação contínua |
| PWR-09 | Fonte em 30 V | Operação contínua |
| PWR-10 | Partida/desligamento repetidos | Sem latch-up, back-power ou estado inseguro |
| PWR-11 | Medição ripple no AVDD/DVDD | Ruído compatível com orçamento de erro |
| PWR-12 | Térmica 30 min em carga | Tj estimada dentro do derating definido |

## 8. Estado e bloqueios
Arquitetura integrada Rev A registrada para orientar o esquemático. U1 TPS54360B e U2 TPS54202H continuam candidatos, não BOM liberada. Bloqueios antes de fechar esquemático:
1. MPN e esquema da TFT de 3,5".
2. Corrente real de backlight e nível lógico da TFT.
3. Consumo medido de ESP32 + 7 ADCs + buffers.
4. Perfil de transientes da fonte e cabo, para TVS/entrada.
5. Verificação térmica dos dois reguladores na PCB com cobre real.
6. Verificação de compatibilidade dos níveis DVDD e digitais dos ADS8688.

# GS-NEWGEN — mapa preliminar de GPIO para ESP32-WROOM-32E (Pin Plan Rev A)

## Escopo e status
Este é um mapa de alocação preliminar para análise de recursos, assumindo módulo ESP32-WROOM-32E sem PSRAM externa. Não é pinout liberado para PCB. A variante exata do módulo, módulo TFT físico e revisão da placa devem ser confirmados antes de congelar o esquema.

A referência WROOM-32E informa GPIO34/35/36/39 como somente entrada, e recomenda não utilizar GPIO6–11 ligados à flash. WROOM-32E com PSRAM pode ocupar GPIO16; confirmar MPN para não selecionar variante incompatível.
Fonte: https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32e_esp32-wroom-32ue_datasheet_en.pdf

## TFT MSP3521 / ILI9488 — SPI de display (barramento dedicado)
| Sinal | GPIO candidato | Observação |
|---|---:|---|
| TFT_SCLK | 18 | SPI display |
| TFT_MISO/SDO | 19 | Opcional; não conectar se módulo não precisar |
| TFT_MOSI/SDI | 23 | SPI display |
| TFT_CS | 27 | Chip select exclusivo |
| TFT_DC | 26 | Data/command |
| TFT_RST | 25 | Reset |
| TFT_BL_PWM | 4 | Somente via transistor/driver se corrente exigir |

O pinout é compatível com o alvo de demonstração atual no TFT_eSPI, mas o módulo físico ainda não foi recebido/validado. Conferir a função LED/backlight e níveis antes de conectar.

## ADS8688 — SPI de aquisição separado
| Sinal | GPIO candidato | Observação |
|---|---:|---|
| ADC_SCLK | 14 | HSPI remapeado |
| ADC_MOSI/SDI | 13 | HSPI remapeado |
| ADC_MISO/SDO | 21 | Entrada do ESP32; compartilhar somente após confirmar SDO tri-state quando CS inativo |
| ADC_CS_A | 16 | A0 do decodificador |
| ADC_CS_B | 17 | A1 do decodificador |
| ADC_CS_C | 22 | A2 do decodificador |
| ADC_CS_ENABLE | 32 | G1/enable do decodificador, active-high; conflito com plano inicial de botão: resolver abaixo |

## Correção de alocação — botões e enable
Para não conflitar, reservar:
- GPIO33 = BUTTON_BACK (entrada)
- GPIO34 = BUTTON_NEXT (entrada-only; pull-up externo)
- GPIO35 = BUTTON_CONFIRM (entrada-only; pull-up externo)
- GPIO36 = BUTTON_START_TEST (entrada-only; pull-up externo)
- GPIO32 = ADC_CS_ENABLE (saída; pull-down externo para manter todos os CS inativos durante boot)

GPIO34/35/36 não possuem saída e os botões devem usar pull-ups externos; GPIO36 é input-only. Botões devem ser ligados a GND com resistor pull-up externo e debounce no firmware. GPIO32 não deve ser botão nesta revisão.

## Decodificador de chip-select
Avaliar 74HC138 em SOIC-16 (SMD, terminais expostos) para gerar sete chip-selects ativos em nível baixo a partir de três linhas de endereço. A entrada enable deve manter todos os outputs inativos durante reset/boot por resistor de pull-down adequado. Saída Y0–Y6 para sete ADS8688; Y7 reservado.

Antes de aprovar:
- conferir níveis VIH/VIL com VCC=3,3 V e ADS8688 IOVDD=3,3 V;
- verificar tempo de propagação e glitches na troca de endereço;
- manter enable inativo durante atualização de endereço;
- conferir que SDO de cada ADS8688 fica em alta impedância com CS alto, conforme datasheet;
- testar contenção MISO com osciloscópio/analisador lógico.
Se o requisito de tri-state não for satisfeito, não compartilhar MISO; usar buffers tri-state individuais ou topologia SPI separada.

## Outros sinais
| Função | GPIO candidato | Observação |
|---|---:|---|
| POWER_GOOD | 39 | Input-only; nível condicionado a 3,3 V |
| UART0 TX/RX | 1 / 3 | Manter acessível para programação e log de serviço |
| BOOT | 0 | Botão/strap de programação, manter circuito padrão Espressif |
| EN | EN | Reset do módulo conforme referência Espressif |

## Riscos e verificações
1. A seleção de GPIO é provisória; não transferir para PCB sem revisão esquemática completa.
2. Não usar GPIO6–11.
3. Evitar strapping pins GPIO0, 2, 5, 12, 15 para CS, botões ou sinais que possam alterar boot.
4. Confirmar que GPIO16 está disponível na variante escolhida (não usar variante com PSRAM conectada a GPIO16).
5. O TFT deve operar com lógica 3,3 V; não presumir tolerância 5 V.
6. Não compartilhar barramento físico TFT/ADC nesta proposta; cada interface tem SPI separado.
7. Confirmar compatibilidade elétrica, timing, biblioteca e pinout real do módulo antes de atualizar platformio.ini.

## Estado
Mapa preliminar criado para revisão. Nenhum GPIO é considerado congelado para fabricação.

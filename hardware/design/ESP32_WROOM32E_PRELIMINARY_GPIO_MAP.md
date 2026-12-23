# GS-NEWGEN — mapa preliminar de GPIO para ESP32-WROOM-32E (Pin Plan Rev B)

## Escopo
Mapa de recursos para ESP32-WROOM-32E sem PSRAM externa. Não liberar PCB até confirmar MPN do módulo e pinout da TFT. Fonte: https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32e_esp32-wroom-32ue_datasheet_en.pdf

## TFT ILI9488 — SPI de display dedicado
| Sinal | GPIO | Observação |
|---|---:|---|
| TFT_SCLK | 18 | SPI display |
| TFT_MISO | 19 | Opcional, depende do módulo |
| TFT_MOSI | 23 | SPI display |
| TFT_CS | 27 | Exclusivo |
| TFT_DC | 26 | Data/command |
| TFT_RST | 25 | Reset |
| TFT_BL_PWM | 4 | Driver/transistor se necessário |

## ADS8688 — SPI de aquisição dedicado
| Sinal | GPIO | Observação |
|---|---:|---|
| ADC_SCLK | 14 | Sai do ESP32 para buffer de distribuição |
| ADC_MOSI/SDI | 13 | Sai do ESP32 para buffer de distribuição |
| ADC_MISO | 21 | Recebe a saída do mux 8:1 de SDO |
| ADC_ADDR_A | 16 | Decoder CS e mux SDO |
| ADC_ADDR_B | 17 | Decoder CS e mux SDO |
| ADC_ADDR_C | 22 | Decoder CS e mux SDO |
| ADC_CS_ENABLE | 32 | Enable do decoder; pull-down externo mantém desabilitado no boot |

## Lógica externa proposta
- Decoder 3:8 gera CS ativo baixo para ADC1–ADC7; Y7 reservado.
- Mux 8:1 seleciona o SDO individual do ADC escolhido para GPIO21.
- Buffer digital segmenta SCLK e SDI em dois bancos (ADC1–ADC4 e ADC5–ADC7).
- A sequência firmware desabilita CS, altera endereço, seleciona MISO e só então habilita o ADC.
- MPNs e níveis lógicos devem ser validados antes do esquemático final.

## Botões e status
| Função | GPIO | Observação |
|---|---:|---|
| BACK | 33 | Entrada |
| NEXT | 34 | Somente entrada; pull-up externo |
| CONFIRM | 35 | Somente entrada; pull-up externo |
| START_TEST | 36 | Somente entrada; pull-up externo |
| POWER_GOOD | 39 | Somente entrada; sinal condicionado a 3,3 V |
| UART0 TX/RX | 1 / 3 | Programação e log |
| BOOT | 0 | Manter circuito de boot padrão |

## Ressalvas
- GPIO34/35/36/39 são input-only e não possuem pull-ups internos.
- Não usar GPIO6–11 (flash).
- Evitar GPIO0, 2, 5, 12 e 15 para sinais externos que possam alterar o boot.
- Confirmar GPIO16 disponível na variante exata do módulo.
- Não presumir tolerância de 5 V em GPIOs.
- TFT e ADC permanecem em SPI separados.
- Reset/PD dos ADS8688 não foi alocado nesta revisão; definir com supervisor/reset de hardware ou rever mapa de GPIO. Não deixar RST/PD flutuando.
- Mapa é preliminar e não está congelado.

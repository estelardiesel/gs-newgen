# GS-NEWGEN — orçamento de pinos MCU e interfaces (não atribuído)

## Objetivo
Fechar o mapa de recursos do ESP32 sem atribuir GPIOs antes de congelar o módulo TFT e o esquema completo.

## Recursos que precisam de alocação
- SPI de aquisição compartilhado: SCLK, MOSI/SDI, MISO/SDO.
- Seleção independente de cada um dos sete ADS8688: 7 sinais CS (ou expansor/decodificador de seleção validado).
- Sinais BUSY/RESET/CONVST quando exigidos pela estratégia de aquisição e datasheet.
- Interface da TFT: SPI ou barramento paralelo conforme módulo real; não assumir que TFT compartilha o barramento do ADC sem análise de integridade e seleção.
- Quatro entradas para botões físicos.
- Sinal de power-good/monitor de alimentação.
- UART de serviço/programação e sinais de boot/reset do ESP32.
- Eventuais sinais de backlight e buzzer, se aprovados.

## Restrições
- Evitar GPIOs de strapping/boot para botões ou sinais externos que possam forçar níveis indevidos na partida.
- Reservar UART/programação e EN/BOOT para manutenção.
- Conferir capacidade elétrica, níveis lógicos, pinos input-only e periféricos internos do módulo escolhido.
- Considerar a antena do módulo ESP32 e seu keepout.
- O chip select de cada ADC deve permanecer inativo durante transações de outros dispositivos.
- Se houver barramento SPI compartilhado com TFT, validar modo, clock, CS, MISO tri-state e ruído; preferir barramentos separados se a pinagem permitir.
- Os sete ADCs e a TFT não podem causar contenção de MISO.

## Próxima ação de engenharia
Criar matriz de pinos com função, direção, boot constraint, periférico, conector e teste. Só atribuir GPIO após escolher o módulo TFT/controller e congelar o ESP32 exato.

## Estado
Matriz de recursos definida; GPIOs intencionalmente não atribuídos.

# Orçamento de GPIO — display e botões (provisório)

## Premissas
- ESP32-WROOM-32 DevKit.
- TFT SPI ILI9488 candidata.
- TFT_eSPI no firmware atual.
- ADCs SPI previstos; compartilhar barramento SPI somente com chip-select independente e drivers que liberem MISO corretamente.

## Pinagem já presente em platformio.ini (provisória)
- SCLK GPIO18
- MISO GPIO19
- MOSI GPIO23
- TFT CS GPIO27
- TFT DC GPIO26
- TFT RESET GPIO25

Não alterar nem considerar definitiva até validar módulo TFT real, placa DevKit e arquitetura final dos ADCs.

## Botões
Reservar quatro entradas digitais para START, STOP, PREV e NEXT. GPIOs exatos ainda não atribuídos. Evitar pinos de strapping e pinos já usados por SPI/ADC/UART. GPIO34–39 são somente entrada e não possuem pull-up/pull-down interno; se usados, instalar resistores externos. Conferir o pinout físico da placa antes de atribuir.

## Cuidados
- Backlight pode exigir transistor/driver; não alimentar diretamente de GPIO sem cálculo de corrente.
- Verificar nível lógico do display; ESP32 é 3,3 V.
- ADC e TFT no mesmo SPI precisam de CS separados, sem sobreposição de transações.
- Considerar velocidade SPI e integridade de sinal com cabos e trilhas.
- Reservar UART0 para programação/log serial.
- Não usar ADC1/ADC2 do próprio ESP32 como aquisição dos 50 sinais de 0–28 V.

## Próxima decisão
Selecionar o módulo TFT exato e confirmar datasheet/pinout. Só então consolidar mapa de GPIO e alterar platformio.ini.

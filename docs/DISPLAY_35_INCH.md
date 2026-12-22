# TFT 3,5" — especificação preliminar

- Resolução alvo: 480x320 em paisagem.
- Controlador de referência: ILI9488.
- Interface preferida: SPI.
- Lógica: 3,3 V compatível, a confirmar no módulo físico.
- Operação por três botões físicos; touch não é necessário na V1.

## GPIO preliminar ESP32
- SCK GPIO18
- MISO GPIO19
- MOSI GPIO23
- TFT_CS GPIO27
- TFT_DC GPIO26
- TFT_RST GPIO25
- TEST GPIO32
- FAULT GPIO33
- VERSION GPIO4

Confirmar continuidade e disponibilidade dos GPIOs na revisão real da DevKit/MRD068A antes de montagem. Revisar GPIO4 como pino de strap/boot conforme placa e circuito externo.

## Telas
1. HOME: perfil GS1, estado de alimentação, corrente e estado de prontidão.
2. TEST: tabela de pino, tensão medida, referência e resultado.
3. FAULT: apenas pinos divergentes ou leitura inválida.
4. VERSION: revisão de hardware, firmware e perfil.

## Aviso
A demonstração visual não representa leitura real. Valores fictícios devem estar identificados como SIMULAÇÃO até integração dos ADCs.

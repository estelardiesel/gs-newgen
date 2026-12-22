# GS-NEWGEN — GS PRO 1.0

Repositório privado de desenvolvimento do analisador automático de tensões DC para módulos Mercedes-Benz GS.

## Escopo V1
- ESP32-WROOM-32 como controlador inicial.
- TFT colorida de 3,5" como interface.
- 36 posições físicas de chicote, com caminhos de medição individualizados.
- Medição passiva de tensão contínua (DC), faixa funcional planejada de 0 a 28 V.
- Maioria dos sinais esperada abaixo de 5 V.
- Alimentação da ECU em 24 V nominal, a partir de entrada externa Jack 8–30 V.
- Linhas 30, 15 e GND conforme pinagem validada.
- Diagnóstico automático; sem injeção de sinais, acionamento de solenoides ou comunicação CAN ativa na V1.
- CAN-H e CAN-L serão apenas monitorados passivamente.

## Hardware já disponível
- ESP32-WROOM-32 DevKit.
- Adaptador de bornes MRD068A.
- Módulo MCP2515 existente no laboratório, mas fora da arquitetura V1.

## Decisões de engenharia
- Não conectar sinais da ECU diretamente ao ESP32, MRD068A ou ADC.
- Alimentação/terra da ECU não devem ser confundidos com os 31 pontos restantes de sinal.
- A proteção de sobrecorrente deve ser implementada em hardware, independente do firmware.
- Corrente de consumo observada em bancada: aproximadamente 140 mA; limite preliminar de 200 mA ainda depende de ensaio de partida/inrush.
- Valores do mapa de pinos são referências documentais, não limites de aprovação. Tolerâncias precisam ser validadas em bancada com módulos funcionais.
- A faixa 0–28 V é faixa funcional DC, não imunidade a transientes automotivos.

## Estrutura
- `firmware/`: firmware ESP32.
- `hardware/kicad/`: esquemáticos e PCB.
- `simulation/`: simulações eletrônicas.
- `display/`: interface e configuração da TFT.
- `docs/`: decisões e documentação.
- `bom/`: lista de materiais.
- `tests/`: procedimentos e resultados de bancada.

## Estado atual
Inicialização do repositório e documentação de arquitetura. Firmware de interface é demonstrativo e ainda não lê ADC/ECU reais. Não conectar uma ECU real com base apenas neste protótipo de interface.

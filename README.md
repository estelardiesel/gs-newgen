# GS-NEWGEN — GS PRO 1.0

Repositório privado de desenvolvimento do analisador automático de tensões DC para módulos Mercedes-Benz GS.

## Escopo V1
- ESP32-WROOM-32 como controlador inicial.
- TFT colorida de 3,5" como interface.
- **50 entradas físicas independentes:** 46 pinos numerados (01–46) mais CH, CL, A e B.
- Aquisição automática sequencial, um canal por vez; sem exigência de simultaneidade.
- Medição passiva de tensão contínua (DC), faixa funcional planejada de 0 a 28 V.
- Maioria dos sinais esperada abaixo de 5 V.
- Alimentação da ECU em 24 V nominal, a partir de entrada externa Jack 8–30 V.
- Linhas 30, 15 e GND conforme pinagem validada.
- Diagnóstico automático; sem injeção de sinais, acionamento de solenoides ou comunicação CAN ativa na V1.
- CH e CL são entradas independentes para observação passiva dos pontos identificados como comunicação; A e B também são entradas separadas.

## Hardware já disponível
- ESP32-WROOM-32 DevKit.
- Adaptador de bornes MRD068A.
- Módulo MCP2515 existente no laboratório, fora da arquitetura V1.

## Decisões de engenharia
- Não conectar sinais da ECU diretamente ao ESP32, MRD068A ou ADC.
- Alimentação/terra da ECU não devem ser confundidos com entradas de sinal.
- Proteção de sobrecorrente implementada em hardware, independente do firmware.
- Corrente observada em bancada: aproximadamente 140 mA; limite preliminar de 200 mA depende de ensaio de partida/inrush.
- Valores do mapa e medições de bancada são referências, não limites automáticos de aprovação. Tolerâncias precisam ser validadas.
- A faixa 0–28 V é faixa funcional DC, não imunidade a transientes automotivos.

## Requisito obrigatório da PCB\n- PCB final 100% SMD; componentes PTH não serão utilizados sem aprovação explícita. Ver `hardware/design/PCB_SMD_DESIGN_RULES.md`.\n\n## Requisito obrigatório da PCB\n- PCB final 100% SMD, preparada para soldagem manual. BGA/CSP/WLCSP/LGA/QFN/DFN proibidos na V1; preferir SOIC/TSSOP e passivos 0805. Ver `hardware/design/PCB_SMD_DESIGN_RULES.md` e `hardware/design/MANUAL_SMT_ASSEMBLY_PLAN.md`.\n\n## Estrutura
- `firmware/`: firmware ESP32.
- `hardware/kicad/`: esquemáticos e PCB.
- `simulation/`: simulações eletrônicas.
- `display/`: interface e configuração da TFT.
- `docs/`: decisões e documentação.
- `bom/`: lista de materiais.
- `tests/`: procedimentos e resultados de bancada.

## Estado atual
Firmware de interface e painel web são protótipos; ainda não há aquisição real integrada. Não conectar ECU real antes da revisão e validação do front-end e da alimentação.

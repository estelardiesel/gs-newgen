# GS1 — referências de tensão observadas em bancada

Este documento preserva os valores do mapa original e as confirmações do responsável técnico. Eles são valores observados/referências nominais de bancada, não limites min/max de aprovação.

| Posição externa | Pino interno | Valor de referência/medido (V) | Observação |
|---|---:|---:|---|
| A1 | 37 | 6,0 | CAN-H; medido em bancada pelo responsável |
| A4 | 38 | 18,1 | CAN-L; medido em bancada pelo responsável |
| A8 | 34 | 24,0 | Linha 30; alimentação |
| A11 | 35 | 24,0 | Linha 30; alimentação |
| A14 | 36 | 24,0 | Linha 15; alimentação |

Os demais valores e funções permanecem no arquivo hardware/pinout/gs1_pin_mapping.csv.

## Condições de teste a registrar
- Número de série/revisão da ECU, quando disponível.
- Alimentação real das linhas 30 e 15.
- Ponto de referência do multímetro e ligação de GND.
- Estado de repouso/condição do módulo.
- Instrumento, escala, precisão e data.
- Repetição em mais de uma ECU funcional antes de definir tolerâncias.

## Regra de diagnóstico
Não classificar automaticamente como aprovado/reprovado com base em um único valor de referência. Até estabelecer intervalos min/max por pino, o firmware deve apresentar "REFERÊNCIA REGISTRADA — LIMITE NÃO VALIDADO".

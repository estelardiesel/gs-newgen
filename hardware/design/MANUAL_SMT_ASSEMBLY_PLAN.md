# Plano de montagem manual — primeiras PCBs GS-NEWGEN

## Objetivo
Montagem manual das primeiras unidades, com PCB 100% SMD, sem BGA e sem terminais ocultos.

## Ferramentas
- Ferro de solda com controle de temperatura e pontas adequadas.
- Estanho fino, fluxo e malha dessoldadora.
- Pinças ESD, lupa ou microscópio.
- Multímetro e fonte de bancada com limite de corrente ajustável.
- Álcool isopropílico e escova compatível para limpeza.

## Sequência de montagem
1. Conferir MPN, footprint, orientação e polaridade.
2. Medir resistência entre cada trilho e GND antes da montagem dos CIs.
3. Montar passivos 0805/0603.
4. Montar CIs SOIC/TSSOP com fluxo e inspeção visual ampliada.
5. Montar módulo ESP32-WROOM-32 e conectores.
6. Inspecionar juntas e testar continuidade.
7. Energizar primeiro somente a alimentação, com limite de corrente conservador e sem ECU.
8. Validar tensões dos trilhos e aquecimento.
9. Validar SPI e cada ADC individualmente.
10. Testar um canal com fonte de referência calibrada e depois repetir por canal.
11. Calibrar e validar a varredura completa.
12. Conectar uma GS real somente após revisão elétrica e aprovação do ensaio de bancada.

## Critérios de aceitação
Não conectar ECU se houver curto, trilho fora da tolerância, aquecimento anormal, comunicação instável, canal sem calibração ou proteção ainda não validada.

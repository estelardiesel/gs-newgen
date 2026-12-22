# BOM de engenharia — placa piloto ADC8

| Ref. | Função | Seleção/encapsulamento | Estado |
|---|---|---|---|
| U1 | ADC 8 canais | TI ADS8688IDBT, TSSOP-38 DBT | MPN/package identificados; validar disponibilidade |
| U2 | Regulador 5 V analógico | SOIC/SOT-223 conforme cálculo térmico | A selecionar após orçamento de potência |
| U3 | Regulador 3,3 V I/O | SOIC/SOT-23/SOT-223 | A selecionar conforme corrente e dissipação |
| J1 | Entrada 8 canais | Conector SMD com ancoragem | A selecionar conforme cabos e pinagem |
| J2 | SPI/controle | Conector SMD acessível | A selecionar |
| R* | Divisores/condicionamento | 0805 precisão/TCR definidos por erro | Valores não definidos sem front-end |
| C* | Desacoplamento/filtros | 0805 X7R/C0G conforme função | Valores conforme datasheet e estabilidade |
| D* | Proteção de entrada | TVS/ESD SMD | MPN após análise de tensão/transiente/capacitância |
| TP* | Pontos de teste | Pads SMD amplos | Obrigatórios |

## Notas de seleção
- ADS8688IDBT é o MPN de referência; TI lista TSSOP-38 (DBT), 0,5 mm pitch. Conferir datasheet oficial.
- Não inventar valores de divisor, TVS, filtro ou regulador. Definir após requisitos de impedância, tensão máxima contínua, transientes, corrente de fuga, erro admissível e dissipação.
- Todos os footprints devem ser ligados ao MPN e ao desenho mecânico oficial.
- A BOM ainda não está liberada para compra.

# PILOT-ADC8 — cálculo preliminar de divisor carregado (AFE Rev D)

## Objetivo
Registrar um exemplo numérico para comparar a topologia passiva, sem liberar componentes para fabricação. Limite de entrada pretendido do instrumento: 28 V DC. Para margem de avaliação, também calcular o comportamento a 30 V como cenário de engenharia; isso não altera o requisito de que os sinais medidos da GS precisam ser caracterizados.

## Modelo simplificado
Para análise DC inicial:
- R_H = 330 kΩ, candidato E96.
- R_L = 100 kΩ, candidato E96.
- R_IN = 1 MΩ, impedância resistiva nominal de entrada do ADS8688.
- R_EQ = R_L || R_IN = 90,909 kΩ.
- V_AIN = V_IN × R_EQ / (R_H + R_EQ).
- I_IN ≈ V_IN / (R_H + R_EQ).

## Resultados nominais calculados
| Entrada | V_AIN estimada | Corrente retirada estimada |
|---:|---:|---:|
| 0 V | 0 V | 0 µA |
| 1 V | 0,216 V | 2,38 µA |
| 3 V | 0,649 V | 7,13 µA |
| 5 V | 1,081 V | 11,88 µA |
| 12 V | 2,595 V | 28,51 µA |
| 24 V | 5,189 V | 57,02 µA |
| 28 V | 6,054 V | 66,52 µA |
| 30 V | 6,486 V | 71,27 µA |

A razão nominal carregada é aproximadamente 0,2162. Em 28 V, o nó ADC fica aproximadamente em 6,05 V, abaixo do range unipolar de 10,24 V, com margem nominal. Esta margem não é uma certificação de segurança contra transientes.

## Limitações críticas
1. O modelo considera a impedância de entrada como um resistor de 1 MΩ e não substitui a simulação do circuito completo nem o modelo analógico detalhado da TI.
2. A rede AIN_nGND também tem impedância interna; a recomendação TI de casar a resistência externa entre AIN_nP e AIN_nGND deve ser analisada no esquemático.
3. Ainda não foram incluídos tolerância e TCR dos resistores, fuga/capacitância de proteção, filtro, corrente de entrada do conector, diferenças de retorno, transientes, falhas de componente e comportamento com ADC desligado.
4. A impedância de saída do divisor é relativamente alta; confirmar settling e erro após multiplexação, e considerar buffer apenas se os ensaios exigirem.
5. O limite de 28 V é requisito pretendido, não máximo medido confirmado nos pinos GS.

## Requisitos para simulação e validação
- Usar resistores de precisão 0,1% como hipótese inicial de simulação, TCR a selecionar.
- Executar análise de pior caso com R_H/R_L ± tolerância e temperatura.
- Incluir entrada ADS8688 e resistências equivalentes AIN_nGND.
- Incluir modelo/fuga do circuito de proteção escolhido.
- Verificar corrente de entrada e potência em cada resistor para 28 V contínuos e falhas previstas.
- Simular abertura/curto de R_H e R_L, sobretensão e alimentação ADC desligada.
- Medir settling e erro com fonte de bancada em 0, 1, 3, 5, 12, 24 e 28 V.
- Comparar a leitura com multímetro de referência e registrar calibração por canal.

## Estado
330 kΩ / 100 kΩ é somente um par candidato para análise e protótipo de bancada com fonte limitada. Não está aprovado para montagem definitiva, conexão à GS ou fabricação. O circuito de proteção, a rede AIN_nGND e o modelo completo do ADC precisam ser revisados primeiro.

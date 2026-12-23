# GS-NEWGEN — requisito de aquisição analógica CAN-H / CAN-L (Rev A)

## Objetivo
Atender ao requisito de apresentar as tensões de CAN-H e CAN-L como dois pontos separados, sem prometer decodificação de frames CAN nesta etapa. A medição deve ser passiva e não perturbar o barramento.

## Arquitetura funcional
- Um canal de aquisição dedicado para CAN-H.
- Um canal de aquisição dedicado para CAN-L.
- Ambos amostrados em sequência curta ou, preferencialmente, de forma simultânea caso a arquitetura futura exija cálculo confiável de tensão diferencial.
- Referência comum somente após confirmar o esquema de terra e a diferença de potencial admissível.
- Entrada de alta impedância e proteção própria para transientes automotivos.
- Sem resistor de terminação de 120 Ω e sem transmitir dados ao barramento.
- A leitura analógica dos dois fios não substitui um transceiver CAN nem fornece interpretação de mensagens.

## O que o firmware poderá mostrar
- CAN-H (V)
- CAN-L (V)
- Delta calculado = CAN-H − CAN-L, apenas quando as duas amostras forem temporalmente próximas e válidas.
- Estado da amostra: válida, fora da faixa, timeout ou referência inválida.

Não declarar barramento OK/FAIL apenas com base em uma tensão DC média. CAN é sinal diferencial com estados recessivo/dominante e bordas rápidas; a média depende do tráfego, taxa, topologia e ponto de medição.

## Observação sobre os valores legados
A referência GS-PRO-1.0 registra 6,0 V para A1/CAN-H e 18,1 V para A4/CAN-L. Esses números são preservados como valores históricos, mas não são aceitos como níveis típicos CAN nem como limites elétricos. Precisam ser re-medidos e confirmados quanto a escala, referência, estado do barramento e possível erro de transcrição. Não dimensionar o circuito a partir deles.

## Requisitos do front-end
- Definir tensão contínua e transiente máxima no conector.
- Definir proteção ESD/transientes automotivos e sua capacitância/fuga.
- Verificar tensão de modo comum em relação ao GND do instrumento.
- Manter impedância alta o suficiente para não alterar o barramento.
- Verificar erro e banda passante do divisor/filtro; evitar filtro excessivamente lento.
- Garantir que a tensão no ADS8688 permaneça dentro da faixa de operação e limites absolutos em todas as falhas previsíveis.
- Considerar que o ADS8688 tem faixa de entrada e proteção próprias; não aplicar diretamente o fio CAN ao ADC sem condicionamento e proteção calculados.

## Ensaios de validação
1. Com a ECU desligada, verificar ausência de curto/terminação adicionada pelo instrumento.
2. Com equipamento de bancada CAN conhecido, verificar CAN-H e CAN-L em repouso e durante tráfego.
3. Comparar com osciloscópio diferencial/probe adequada; não conectar o terra de um osciloscópio aterrado de modo que provoque curto entre referências.
4. Medir influência do instrumento no barramento, comparando forma de onda e comunicação com e sem o instrumento.
5. Verificar amplitude, offset, delta e sincronismo das amostras.
6. Só então testar na GS específica, em procedimento controlado.

## Estado
Requisito funcional e plano de ensaio. Valores de componentes, topologia de proteção, faixa e footprint não aprovados. Medição analógica passiva apenas; interface CAN digital permanece fora do escopo atual.

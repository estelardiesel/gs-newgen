# GS-NEWGEN — estudo paramétrico do divisor e impedância do front-end (AFE Rev B)

## Escopo
A tensão de 28 V ainda não foi confirmada como maior tensão observada nos pinos GS; por enquanto é o limite de projeto pretendido para a entrada do instrumento. Este documento estabelece o método de cálculo, sem liberar valores de componentes.

## Faixa do ADC
Para o ADS8688, considerar inicialmente a faixa unipolar de 0–10,24 V, se a polaridade e o retorno dos sinais GS confirmarem comportamento não negativo. O nó AIN deve permanecer abaixo do full-scale em pior caso, reservando margem para tolerância, erro de referência e transientes residuais. Não projetar 28 V para resultar exatamente em 10,24 V.

## Relação do divisor
Para um divisor simples com R_H entre entrada e nó de medição e R_L entre nó e retorno:
- R_EQ = R_L || Z_IN, onde Z_IN representa a impedância efetiva vista na entrada do ADC/front-end.
- V_NODE = V_IN × R_EQ / (R_H + R_EQ).
- A corrente retirada da fonte GS é aproximadamente I_IN = V_IN / (R_H + R_EQ), desconsiderando correntes adicionais de proteção.
- A impedância de entrada vista pela GS é aproximadamente R_H + R_EQ.

Se for utilizado buffer após o divisor, Z_IN passa a incluir a impedância de entrada do amplificador e a corrente de bias; o buffer reduz o carregamento do ADC sobre o divisor, mas não elimina a corrente drenada pelo próprio divisor.

## Condições de pior caso
Calcular V_NODE_MAX usando V_IN_MAX, R_H mínimo, R_L máximo, impedância de entrada mínima e tolerâncias/temperatura. Calcular também V_NODE_MIN, corrente máxima drenada e potência dissipada em cada resistor. Considerar tolerância e coeficiente térmico dos resistores, fuga do TVS/clamp, corrente de bias do buffer e offset.

## Opções a comparar por simulação
A. Divisor resistivo direto ao ADC: menor número de componentes, mas o carregamento efetivo do ADC e settling precisam ser verificados com o modelo recomendado pela TI.
B. Divisor seguido de buffer: desacopla a rede resistiva da entrada do ADC, mas adiciona offset, bias, ruído, alimentação e estabilidade capacitiva.
C. Atenuador/proteção integrado: só considerar componente com fuga, faixa, precisão e encapsulamento adequados; não presumir que um array comum seja apropriado.

## Critérios de decisão
Comparar as opções por: corrente drenada da GS; erro total de ganho/offset; settling após multiplexação; ruído; fuga de proteção; comportamento em falha; custo e disponibilidade; facilidade de soldagem manual. A opção escolhida precisa preservar medição estável sem carregar indevidamente os pinos da GS.

## Proteção
A proteção externa precisa limitar a tensão e a corrente no nó ADC em falhas e transientes. TVS na entrada pode ter capacitância/fuga que altera o sinal; clamp após divisor pode injetar corrente no trilho. Definir a topologia somente após conhecer envelope transitório e coordenar resistor série, clamp, retorno e capacidade de dissipação. Verificar o caminho de corrente em condição de alimentação desligada para evitar back-powering dos trilhos.

## Dados que permanecem abertos
- Confirmar se 28 V é máximo efetivamente medido ou limite pretendido.
- Confirmar se qualquer ponto pode ficar abaixo do retorno GS.
- Caracterizar impedância/fonte e carga admissível dos pinos.
- Definir erro máximo admissível da leitura.
- Definir envelope de transientes e eventos de conexão.

## Estado
Estudo paramétrico registrado. Nenhum valor de resistor, amplificador, TVS ou capacitor está aprovado para compra/fabricação. A revisão AFE Rev A continua sendo a especificação funcional base.

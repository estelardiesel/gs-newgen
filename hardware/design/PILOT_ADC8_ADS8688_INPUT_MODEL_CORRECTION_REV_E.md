# GS-NEWGEN — revisão do modelo de entrada ADS8688 e cálculo do divisor (AFE Rev E)

## Motivo da revisão
A revisão Rev D usou o valor nominal de 1 MΩ como uma resistência simples em paralelo com R_L. O datasheet da TI confirma impedância resistiva de entrada de 1 MΩ por canal, mas também mostra a estrutura interna com caminhos separados AIN_nP e AIN_nGND, cada um com resistor interno e proteção. A TI recomenda casar a impedância externa da fonte em AIN_nP com uma resistência equivalente em AIN_nGND para reduzir erro de offset. Portanto, o cálculo Rev D é apenas uma aproximação DC e não deve ser tratado como modelo suficiente para congelar o divisor.

## Fonte primária
Texas Instruments, ADS8684/ADS8688 datasheet SBAS582C, Rev. C, seção 8.3.1–8.3.2, Figura 51:
https://www.ti.com/lit/ds/symlink/ads8688.pdf
A página de produto confirma 16 bits, 500 kSPS, 8 canais, entrada 1 MΩ, faixas unipolares até 10,24 V, proteção até ±20 V e alimentação analógica 4,75–5,25 V:
https://www.ti.com/product/ADS8688

## O que está confirmado
- O ADC mede AIN_nP menos AIN_nGND.
- AIN_nGND aceita apenas ±0,1 V de faixa em relação ao GND do dispositivo.
- A TI recomenda fios separados de AIN_nGND ao terra do sensor/bloco de condicionamento quando houver diferença de potencial.
- A impedância resistiva de entrada é 1 MΩ, constante em relação à taxa de amostragem, frequência e range.
- A proteção interna é especificada até ±20 V; não permite aplicar 28 V diretamente nem substitui proteção externa.
- O range unipolar 0–10,24 V é uma opção configurável; o nó de entrada deve permanecer dentro da faixa operacional e com margem.

## Correção de status do cálculo Rev D
Os valores 330 kΩ / 100 kΩ e os números de tensão/corrente anteriormente calculados são somente um exemplo de modelo DC simplificado. Não são valores aprovados. A expressão R_L || 1 MΩ pode representar uma primeira aproximação apenas se a topologia real e o retorno AIN_nGND confirmarem essa equivalência no circuito montado. Não usar os resultados como base de compra, montagem ou conexão à GS.

## Próximo método de cálculo obrigatório
1. Desenhar explicitamente a rede de entrada diferencial do canal: entrada GS, resistor superior, nó AIN_nP, retorno AIN_nGND, divisor inferior e quaisquer elementos de proteção.
2. Aplicar o modelo diferencial de 1 MΩ do ADC entre AIN_nP e AIN_nGND e o circuito interno mostrado na Figura 51.
3. Incluir a resistência externa equivalente do caminho AIN_nGND e aplicar a recomendação de matching da TI.
4. Calcular pior caso com tolerâncias, TCR, fuga e capacitância dos componentes de proteção, temperatura e tensões de entrada.
5. Calcular corrente drenada de cada pino GS e demonstrar que não altera o ponto medido.
6. Confirmar se os sinais são sempre positivos em relação ao retorno. Se houver negativos, rever faixa e topologia.
7. Definir envelope de transientes e condição de conexão/desconexão.
8. Validar com fonte de bancada limitada em corrente, nunca com GS real nesta fase.

## Arquitetura provisória da célula
- Conector de sinal e retorno claramente separados.
- Proteção coordenada na entrada, ainda sem MPN.
- Atenuador resistivo de precisão, ainda sem valores aprovados.
- Filtro RC somente após análise de settling e impedância.
- Conexões AIN_nP e AIN_nGND roteadas de acordo com a topologia e recomendação TI.
- Test points para entrada, nó condicionado, retorno e rails.
- PCB 100% SMD, sem BGA/CSP/WLCSP/LGA/QFN/DFN; preferir resistores 0805 e CI TSSOP/SOIC com terminais expostos.

## Nota de projeto
O ADS8688 integra proteção, PGA, filtro passa-baixas e driver ADC; não assumir necessidade de buffer externo. O buffer só será avaliado se medições demonstrarem erro de settling, carregamento ou exigência de isolamento.

## Estado
Rev E corrige a interpretação do modelo de entrada e mantém o divisor 330 kΩ/100 kΩ como exemplo não aprovado. Nenhum componente/valor está liberado para fabricação ou conexão à ECU.

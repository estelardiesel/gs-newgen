# PILOT-ADC8 — folha de cálculo do front-end 0–28 V (sem valores liberados)

## Objetivo
Converter cada sinal GS de 0–28 V DC para uma faixa unipolar válida do ADS8688, preservando alta impedância vista pela GS, erro baixo e proteção contra falhas/transientes.

## Faixas ADC disponíveis
Com VREF interno nominal de 4,096 V, o ADS8688 oferece faixas unipolares até 0–10,24 V e 0–5,12 V, além de faixas bipolares. A seleção deve ser programada e validada por canal.

## Equação inicial de atenuação
Para um condicionador ideal sem carga:
V_ADC = V_GS × K
K <= V_ADC_FS / V_GS_MAX

Para 28 V máximo e faixa ADC 0–10,24 V:
K <= 10,24 / 28 = 0,365714.
Isso é apenas limite matemático ideal; não define os valores dos resistores nem considera tolerâncias, transientes ou carga.

Para faixa 0–5,12 V:
K <= 5,12 / 28 = 0,182857.
A escolha final compara resolução útil, margem de sobrecarga, erro e comportamento em baixas tensões.

## Carga do ADC — ponto crítico
A entrada ADS8688 apresenta impedância resistiva nominal de 1 MΩ. Um divisor de alta resistência pode ser significativamente carregado por essa impedância. Portanto:
- calcular o equivalente de Thévenin do divisor;
- incluir a carga de 1 MΩ do ADC;
- calcular o caminho equivalente de AIN_nGND;
- avaliar matching de resistência para reduzir offset;
- incluir tolerância, TCR, fuga de proteção e corrente de entrada;
- verificar a constante de tempo e settling.

Não usar a razão simples do divisor como se o ADC fosse uma entrada infinita.

## Corrente drenada da GS
Para um divisor R_HI/R_LO ideal:
I_GS ≈ V_GS / (R_HI + R_LO)
Mas a impedância real da fonte GS, a carga paralela do ADC, a proteção e o filtro alteram o circuito. Definir uma corrente máxima de carga permitida antes de selecionar resistores.

## Proteção
A rede deve considerar:
- tensão contínua máxima real;
- transientes positivos e negativos;
- inversão e curto acidental;
- corrente de falha limitada;
- tensão de clamp efetiva no pino ADC;
- fuga/capacitância dos dispositivos de proteção;
- dissipação de resistores em falha.

A proteção interna do ADC até ±20 V não autoriza 28 V diretamente no pino e não substitui proteção automotiva.

## Dados ainda necessários
1. Impedância de saída máxima dos pinos GS (ou caracterização por bancada).
2. Corrente máxima que se pode retirar de cada pino.
3. 28 V é máximo contínuo absoluto ou margem de projeto?
4. Tensão mínima de interesse e erro máximo permitido em volts.
5. Envelope de transientes e conexão/desconexão.
6. Comprimento do chicote e ambiente elétrico.

## Teste da primeira célula
- Injetar 0 V, 1 V, 3 V, 5 V, 12 V, 24 V e 28 V com fonte limitada.
- Medir simultaneamente no ponto de entrada e no ADC com instrumento adequado.
- Verificar linearidade, offset, ganho, histerese, settling e temperatura.
- Repetir após ciclos de conexão e desconexão.
- Calibrar por canal e documentar incerteza.

## Estado
Folha de cálculo conceitual. Não contém valores de componentes nem autoriza fabricação. Valores serão definidos após caracterização da saída GS e análise de proteção.

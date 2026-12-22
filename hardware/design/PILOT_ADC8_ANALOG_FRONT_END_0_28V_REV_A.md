# PILOT-ADC8 — especificação do front-end analógico 0–28 V (AFE Rev A)

## Objetivo e escopo
Desenvolver oito canais independentes para medir tensões DC dos pontos da GS, com faixa externa pretendida de 0 a 28 V. O front-end deve adaptar cada entrada ao ADS8688 sem ultrapassar seus limites operacionais ou absolutos. Esta revisão define arquitetura e critérios; não libera valores, MPNs ou fabricação.

## Referência do conversor
ADS8688: alimentação analógica 4,75–5,25 V; I/O digital 1,65–5,25 V; faixas programáveis unipolares 0–5,12 V e 0–10,24 V e bipolares ±2,56 V, ±5,12 V e ±10,24 V; impedância resistiva de entrada especificada em 1 MΩ; proteção integrada anunciada até ±20 V. A proteção integrada não autoriza aplicar 28 V diretamente nem substitui proteção externa. Referência: https://www.ti.com/lit/ds/symlink/ads8688.pdf

## Topologia por canal
Jx.SIGNAL -> proteção primária coordenada -> resistor de limitação de corrente -> rede de atenuação dimensionada -> filtro RC de baixa fuga -> AINxP.
Jx.GS_RETURN -> conexão de referência definida na revisão de aterramento -> AINxGND.
Prever pontos de teste no sinal de entrada, nó protegido, nó ADC e retorno analógico.

A topologia final da proteção (TVS, clamp, resistor série, fusível/elemento rearmável ou combinação) será escolhida após conhecer a impedância da fonte GS, a energia/transiente possível e a tensão máxima real. Não conectar TVS de forma arbitrária no nó ADC: a corrente de clamp e a fuga podem alterar a medição e exceder limites.

## Faixa e headroom
- Faixa de serviço desejada: 0–28 V DC.
- A faixa do ADS8688 deve ser selecionada com margem para tolerância do divisor, erro de referência, overshoot e transientes residuais.
- Avaliar inicialmente a faixa unipolar 0–10,24 V após atenuação, desde que todos os cálculos de pior caso mantenham o sinal abaixo do full-scale e dentro dos limites absolutos.
- Não dimensionar para 28 V produzir exatamente 10,24 V; reservar headroom.
- Se os pontos GS puderem ser negativos em relação ao retorno, a faixa bipolar e a topologia diferencial devem ser avaliadas explicitamente.

## Carga e impedância
O ADS8688 tem impedância de entrada especificada em 1 MΩ. A rede externa deve ser calculada com o modelo de entrada recomendado pela TI, incluindo ambos os terminais AINxP/AINxGND, e não apenas com a fórmula ideal de divisor. A impedância do pino GS e a corrente máxima que pode ser retirada de cada ponto ainda precisam ser conhecidas. O divisor não deve carregar indevidamente a ECU nem alterar a tensão medida.

## Exatidão
A resolução de apresentação de 0,1 V não define a exatidão. Antes de congelar resistores e proteção, definir erro máximo admissível em toda a faixa e temperatura. O orçamento de erro deve incluir ADC, referência, tolerância/TCR dos resistores, carga de entrada, fuga de proteção, ruído, aterramento, offset, ganho e calibração por canal.

## Componentes e montagem
- PCB 100% SMD.
- Proibidos BGA, CSP, WLCSP, LGA, QFN e DFN.
- Preferir resistores 0805 de precisão e capacitores 0805/1210 quando a capacitância efetiva permitir.
- Dispositivos de proteção com terminais visíveis e footprint soldável manualmente (seleção MPN pendente).
- Pads de teste acessíveis; espaçamento e courtyard adequados para ferro, pinça e inspeção.
- Manter caminho de entrada/proteção próximo ao conector e nó de alta impedância/ADC curto.

## Ensaios antes de ligar a GS
1. Revisar cálculo de pior caso e limites absolutos.
2. Simular divisor carregado e proteção, com tolerâncias e temperatura.
3. Medir corrente de entrada para cada ponto de ensaio.
4. Testar 0, 1, 3, 5, 12, 24 e 28 V com fonte de bancada limitada em corrente.
5. Verificar linearidade, repetibilidade, ruído, settling e erro por canal.
6. Testar falhas e transientes com gerador apropriado e procedimento controlado.
7. Confirmar que o front-end não injeta tensão ou corrente perigosa na ECU.

## Dados ainda necessários para liberar o circuito
- Tensão máxima real de cada classe de pino (incluindo CAN-H/L e A/B medidos individualmente).
- Impedância de saída/fonte dos pinos ou limite de carga admissível.
- Referência de retorno/terra e diferença de potencial entre GS e instrumento.
- Transientes observados na bancada e condições de conexão/desconexão.
- Exatidão máxima pretendida (por exemplo, tolerância em volts ou percentual).

## Estado
Arquitetura do front-end registrada. Nenhum valor de divisor, TVS, resistor série, capacitor, MPN ou footprint está aprovado para produção. Não conectar uma GS real antes de concluir análise e testes do front-end.

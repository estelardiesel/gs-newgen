# PILOT-ADC8 — decisão de arquitetura do front-end: divisor passivo primeiro (AFE Rev C)

## Revisão fundamentada no datasheet TI
A documentação oficial do ADS8688 confirma:
- Entrada analógica por canal com impedância resistiva constante de 1 MΩ.
- AFE integrado por canal: proteção de entrada, PGA, filtro passa-baixas de segunda ordem e driver ADC.
- Faixas programáveis unipolares 0–5,12 V e 0–10,24 V; bipolares ±2,56 V, ±5,12 V e ±10,24 V.
- Proteção integrada de entrada especificada até ±20 V; isso não permite exceder faixa operacional nem aplicar 28 V diretamente.
- O ADC mede AIN_nP em relação a AIN_nGND. A TI permite ±0,1 V em AIN_nGND e recomenda retorno separado ao terra da fonte/sensor quando houver diferença de potencial.
Fonte: https://www.ti.com/lit/ds/symlink/ads8688.pdf, seção 8.3.1–8.3.2, figura 51.

## Decisão de engenharia para a PILOT-ADC8
A primeira opção a prototipar será um divisor resistivo passivo de precisão por canal, seguido apenas do filtro/limitação/proteção necessários e calculados. Não adicionar amplificador operacional por padrão.

Justificativa:
1. O ADS8688 já integra PGA, filtro e driver de conversão.
2. A entrada de 1 MΩ reduz o carregamento, mas deve ser incluída no cálculo real do divisor.
3. Evitar amplificador reduz consumo, componentes, fontes auxiliares, offset, ruído e complexidade de estabilidade.
4. Buffer permanece como alternativa se ensaios demonstrarem erro/settling excessivo, fonte GS de impedância elevada ou exigência de isolamento/condicionamento adicional.

## Método de cálculo obrigatório
Para R_H entre entrada e nó ADC e R_L entre nó ADC e retorno, incluindo entrada ADS8688 R_IN = 1 MΩ:
R_BOTTOM_EQ = R_L || R_IN
V_ADC = V_GS × R_BOTTOM_EQ / (R_H + R_BOTTOM_EQ)
I_GS ≈ V_GS / (R_H + R_BOTTOM_EQ)
Z_IN_FRONTEND ≈ R_H + R_BOTTOM_EQ

Essas expressões são um modelo inicial DC. O cálculo final deve incluir o modelo de entrada recomendado pela TI, resistência equivalente no caminho AIN_nGND, proteção, fugas, tolerâncias e temperatura. A TI recomenda casar a impedância externa em AIN_nP com resistência equivalente em AIN_nGND para reduzir erro de offset causado pela resistência externa.

## Faixa de projeto
28 V é atualmente o limite pretendido para o instrumento, não confirmado como máximo efetivamente observado nos pinos GS. Para uma entrada máxima de 28 V, a razão do divisor deve ser escolhida para manter V_ADC abaixo do full-scale selecionado, com margem definida por análise de pior caso. Não dimensionar para 28 V = 10,24 V exatos. Considerar inicialmente a faixa 0–10,24 V somente se a polaridade do sinal e retorno forem comprovadamente não negativos.

## AIN_nGND e referência
Não presumir que todos os retornos dos sinais GS podem ser unidos indiscriminadamente ao GND digital/analógico do equipamento. O arranjo de AIN_nGND deve respeitar o esquema recomendado pela TI e a referência elétrica medida no chicote GS. Cada ponto pode exigir retorno dedicado/roteamento Kelvin ao ADC ou rede equivalente, conforme revisão de aterramento. A diferença de potencial permitida em AIN_nGND é limitada; não usar como entrada diferencial ampla.

## Proteção
A proteção integrada de ±20 V do ADC é um recurso de robustez, não uma solução para 28 V. O circuito externo deve limitar corrente e tensão em condições contínuas, transientes, conexão invertida e equipamento desligado. Selecionar TVS/clamp somente após caracterizar energia e impedância da fonte; controlar fuga e capacitância para não alterar leitura.

## Critérios para adicionar buffer
Adicionar buffer apenas se a validação demonstrar pelo menos um:
- erro de ganho/offset acima do orçamento;
- settling após troca de canal insuficiente;
- impedância da fonte GS alta e variável;
- necessidade de filtro ativo ou isolamento funcional.
Se necessário, selecionar amplificador RRIO adequado à alimentação disponível, baixo offset/bias, estabilidade com carga capacitiva e encapsulamento SMD com terminais expostos (SOIC/TSSOP). Não usar QFN/DFN.

## Ensaios comparativos
1. Simular divisor carregado com R_IN=1 MΩ e tolerâncias.
2. Medir corrente drenada da fonte para cada faixa.
3. Testar linearidade 0, 1, 3, 5, 12, 24, 28 V com fonte limitada.
4. Comparar erro e settling do divisor direto com versão bufferizada apenas se necessário.
5. Medir ruído e acoplamento entre canais.
6. Confirmar retorno AIN_nGND e queda de terra em chicote.
7. Repetir com TFT ativa e aquisição de oito canais.
8. Só conectar GS real após revisão elétrica e validação de proteção.

## Estado
Divisor passivo definido como primeira topologia de protótipo, não como circuito final aprovado. Valores de resistores, proteção, filtro e MPNs permanecem pendentes. Sem autorização de fabricação ou conexão à ECU até concluir os ensaios.

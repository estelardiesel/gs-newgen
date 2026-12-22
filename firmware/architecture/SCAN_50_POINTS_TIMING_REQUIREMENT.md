# GS-NEWGEN — requisito e plano de validação da varredura de 50 pontos

## Meta
Completar uma varredura de todos os pontos de medição ativos em no máximo 2,0 segundos.

## Organização
- Sete ADS8688 oferecem até 56 entradas físicas; a atribuição final deve seguir a pinagem GS revisada. Não assumir que todas as entradas serão utilizadas.
- O firmware usa uma tabela de mapeamento com: ID lógico, pino físico GS, classe (sinal, CAN-H, CAN-L, A/B), ADC, canal ADC, faixa configurada, calibração e limites de avaliação.
- CAN-H e CAN-L são pontos de tensão medidos individualmente; o protótipo V1 não decodifica tráfego CAN, salvo escopo futuro explicitamente aprovado.
- Os dois pontos A/B permanecem como entradas distintas no mapeamento.

## Orçamento temporal
A meta de 2 s corresponde a 0,04 s por ponto para 50 pontos em uma sequência simples. Isso é apenas orçamento médio: a agenda real inclui comandos SPI, conversão, settling após multiplexação, leituras de status, cálculos e atualização da interface.
A arquitetura deve usar medição sequencial determinística e evitar redesenho completo da TFT a cada amostra.

## Método de medição
- Configurar ranges ADC com margem sobre a tensão máxima do front-end.
- Respeitar tempo de aquisição/settling e sequência recomendada pelo datasheet ADS8688.
- Descartar conversões após troca de canal quando análise de settling indicar necessidade.
- Não prometer simultaneidade: ADS8688 é multiplexado.
- Carimbar cada amostra com timestamp monotônico.
- Manter precisão interna superior à resolução de apresentação 0,1 V.

## Critério de aceitação
Em placa final, realizar pelo menos 100 varreduras consecutivas sob alimentação nominal e condição térmica definida:
- cada varredura completa <= 2,0 s;
- nenhuma amostra ausente ou antiga apresentada como atual;
- erro e repetibilidade dentro da especificação de exatidão que ainda será definida;
- TFT ativa sem causar perda de aquisição;
- falhas SPI/ADC reportadas explicitamente.

## Observação
A meta de varredura não substitui a definição de exatidão. A resolução de tela de 0,1 V não implica erro máximo de ±0,1 V.
